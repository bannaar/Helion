#pragma once

#include "shared/industry_types.h"
#include "shared/owned_ship.h"
#include <ostream>
#include <string_view>

namespace helion::inventory { struct State; }
namespace helion::industry {
struct Item { const char* id; const char* name; };
const std::array<Item, kItemCount>& items();
int itemIndex(std::string_view);
struct Vein { const char* resource; double x, y; };
const std::array<Vein,3>& veins();
struct Recipe {
  const char* id;
  int revision;
  Counts inputs, outputs;
  int fee;
  std::int64_t durationMs;
  enum class Product { materials, laser, copy, research } product = Product::materials;
};
const std::vector<Recipe>& recipes();
const Recipe& recipe(std::string_view, int revision = 1);
inline constexpr int kMaxResearchLevel = 3;
int researchFee(int nextLevel);
std::int64_t researchDurationMs(int nextLevel);
std::int64_t assemblyDurationMs(std::int64_t baseMs, int level);
bool blueprintLocked(const State&, std::string_view blueprint);
int units(const Counts&);
int cargoUnits(const State&, std::string_view ship);
int stationUnits(const State&, std::string_view station);
int equipmentReservations(const State&);
void validate(const State&, const inventory::State&, std::string_view owner,
              const std::vector<ships::OwnedShip>&);
void transfer(inventory::State&, const std::vector<ships::OwnedShip>&, std::string_view active,
              std::string_view item, int quantity, bool toStation);
void extract(inventory::State&, std::vector<ships::OwnedShip>&, std::string_view active,
             std::string_view resource, double cooldownMultiplier);
std::string buyBlueprint(inventory::State&, int& credits, std::string_view owner, bool original);
std::string enqueue(inventory::State&, int& credits, std::string_view owner,
                    std::string_view recipe, std::string_view blueprint = {});
std::string enqueueResearch(inventory::State&, int& credits, std::string_view owner,
                            std::string_view blueprint, int expectedLevel, int nextLevel);
void cancel(inventory::State&, int& credits, std::string_view job);
void claim(inventory::State&, std::string_view owner, std::string_view job);
// Only a bounded amount of server-running monotonic time is supplied by caller.
// No UTC timestamp or persisted startup deadline can credit offline progress.
bool advance(inventory::State&, std::int64_t elapsedMs);
std::vector<std::string> view(const State&, std::string_view active, std::size_t offset, std::string_view station = "KEPLER", bool researchView = false);
void write(std::ostream&, std::string_view owner, const State&);
struct LoadCounts {
  bool meta = false, end = false;
  std::array<std::size_t, 4> expected{}, seen{};
};
void read(State&, LoadCounts&, const std::vector<std::string>& fields, int schema = 2);
void finishRead(const State&, const LoadCounts&);
} // namespace helion::industry
