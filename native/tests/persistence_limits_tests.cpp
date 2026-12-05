#include "server/persistence_limits.h"
#include <cstdlib>
#include <iostream>
#include <new>

// Fault injection belongs only to this unit executable, never the server.
bool failNextAllocation = false;
void* operator new(std::size_t size) {
  if (failNextAllocation) { failNextAllocation = false; throw std::bad_alloc(); }
  if (void* result = std::malloc(size ? size : 1)) return result;
  throw std::bad_alloc();
}
void operator delete(void* memory) noexcept { std::free(memory); }
void operator delete(void* memory, std::size_t) noexcept { std::free(memory); }

void check(bool value, const char* message) {
  if (!value) { std::cerr << message << '\n'; std::exit(1); }
}
int main() {
  using namespace helion::server;
  ChatHistory allocating;
  bool allocationRejected = false;
  for (int i = 0; i < 128; ++i) {
    const auto previousSize = allocating.size();
    failNextAllocation = true;
    try { allocating.append({"u", "t"}); }
    catch (const std::bad_alloc&) { allocationRejected = true; }
    failNextAllocation = false;
    if (!allocationRejected) continue;
    check(allocating.size() == previousSize, "failed insertion leaves history intact");
    // Fill the byte budget exactly. A counter increment before failed deque
    // allocation would evict a previously accepted message here.
    allocating.append({"", std::string(kRetainedChatBytes - previousSize * 2, 'x')});
    check(allocating.size() == previousSize + 1, "failed allocation leaves byte accounting intact");
    break;
  }
  check(allocationRejected, "exercise an actual deque allocation failure");
  ChatHistory history;
  for (int i = 0; i < 300; ++i) history.append({"pilot", std::to_string(i)});
  check(history.size() == 256 && history.begin()->text == "44", "load and append retain latest256");
  const auto before = history;
  history.append({"pilot", "transaction"});
  history = before;
  check(history.begin()->text == "44" && history.size() == 256, "rollback restores evicted messages");
  history.append({"pilot", std::string(kRetainedChatBytes, 'x')});
  check(history.size() == 0, "aggregate byte bound also applies to legacy loaded messages");
  ChatBudget budget;
  const auto now = ChatBudget::Clock::time_point{};
  for (int i = 0; i < 8; ++i) check(budget.allow(now), "bounded burst");
  check(!budget.allow(now), "ninth request denied across account sessions");
  check(!budget.allow(now + std::chrono::milliseconds(999)), "no early refill");
  check(budget.allow(now + std::chrono::seconds(1)), "one token per second");
  check(!budget.allow(now + std::chrono::seconds(1)), "no duplicate refill");
  check(kMaxPersistenceBytes == 64 * 1024 * 1024, "save and backup bound agree");
  SnapshotBuffer buffer(16);
  std::ostream output(&buffer);
  output.exceptions(std::ios::badbit | std::ios::failbit);
  output << "1234567890";
  output << "123456";
  bool rejected = false;
  try { output << '7'; } catch (const std::exception&) { rejected = true; }
  check(rejected && buffer.content() == "1234567890123456", "incremental oversized save rejected without extending buffer");
  SnapshotBuffer largeWrite(4);
  std::ostream bulk(&largeWrite);
  bulk.exceptions(std::ios::badbit | std::ios::failbit);
  rejected = false;
  try { bulk << "oversized"; } catch (const std::exception&) { rejected = true; }
  check(rejected && largeWrite.content().empty(), "bulk overflow cannot allocate an oversized snapshot");
  std::cout << "chat retention/rate/rollback and bounded snapshot tests passed\n";
}
