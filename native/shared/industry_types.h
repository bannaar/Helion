#pragma once

#include <array>
#include <cstdint>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace helion::industry {
inline constexpr std::size_t kItemCount = 14;
inline constexpr std::size_t kBlueprintLimit = 64;
inline constexpr std::size_t kJobLimit = 32;
using Counts = std::array<int, kItemCount>;
struct Blueprint {
  std::string id;
  bool original = false;
  int runs = 1;
  int revision = 1;
  std::string origin = "supplier";
  int researchLevel = 0, policyRevision = 1;
  std::string sourceOriginal = {}, acquiredEvent = "unknown";
  std::array<std::string, 3> researchEvents{};
};
struct Job {
  std::string id, recipe, phase = "queued", blueprint, output;
  int revision = 1;
  std::int64_t remainingMs = 0;
  bool started = false;
  // Immutable acceptance facts; remainingMs alone is productive progress.
  int researchLevel = 0, expectedLevel = 0, nextLevel = 0, policyRevision = 1;
  int fee = 0;
  std::int64_t durationMs = 0;
  std::string sourceOriginal = {}, blueprintAcquiredEvent = "unknown";
};
struct State {
  // Keep nested ledger container lifecycle code out of the large server
  // translation unit. Copies still own independent transactional candidates.
  State();
  ~State();
  State(const State&);
  State& operator=(const State&);
  State(State&&);
  State& operator=(State&&);
  std::uint64_t nextBlueprint = 1, nextJob = 1, currencySunk = 0;
  std::array<std::uint64_t, 3> extracted{};
  std::map<std::string, Counts> cargo, stations;
  std::vector<Blueprint> blueprints;
  std::deque<Job> jobs;
};
} // namespace helion::industry
