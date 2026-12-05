#include "server/session_delivery.h"
#include <atomic>
#include <cstdlib>
#include <future>
#include <iostream>
#include <memory>
#include <thread>
#include <unordered_map>

void check(bool value, const char* message) {
  if (!value) { std::cerr << message << '\n'; std::exit(1); }
}
int main() {
  using helion::server::SessionDelivery;
  auto original = std::make_shared<SessionDelivery>();
  std::unordered_map<int, std::shared_ptr<SessionDelivery>> transports{{7, original}};
  check(!original->recipient(), "unauthenticated connection excluded");
  original->player(true);
  const auto captured = original->recipient();
  check(captured.has_value(), "authenticated player selected");
  int delivered = 0;
  auto send = [&] { ++delivered; return true; };
  check(original->publish(*captured, send) && delivered == 1, "player delivery");
  original->player(false);
  check(!original->publish(*captured, send) && delivered == 1, "companion demotion cancels pending delivery");
  original->player(true);
  check(!original->publish(*captured, send), "reauthentication cannot revive old authorization ticket");
  const auto selected = original->recipient();
  original->close([] {});
  transports[7] = std::make_shared<SessionDelivery>(); // OS descriptor reuse.
  check(!original->publish(*selected, send), "captured original transport is retired");
  check(!transports.at(7)->recipient(), "replacement connection has no inherited authority");
  check(!original->write(send) && delivered == 1, "retired transport cannot write through reused fd");

  // Publication and retirement must serialize, with no sleeps or race odds.
  SessionDelivery live;
  live.player(true);
  const auto ticket = live.recipient();
  std::promise<void> entered, release, retiring;
  auto released = release.get_future();
  std::atomic<bool> closed{false};
  std::thread publication([&] {
    check(live.publish(*ticket, [&] {
      entered.set_value(); released.wait();
      check(!closed, "socket cannot close during publication");
      return true;
    }), "in-flight publication completes");
  });
  entered.get_future().wait();
  std::thread retirement([&] { retiring.set_value(); live.close([&] { closed = true; }); });
  retiring.get_future().wait();
  check(!closed, "retirement waits for in-flight write");
  release.set_value();
  publication.join(); retirement.join();
  check(closed && !live.publish(*ticket, send), "retirement prevents all later publication");
  std::cout << "session lifetime, scope generation and serialized close tests passed\n";
}
