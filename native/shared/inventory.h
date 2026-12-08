#pragma once

#include "shared/owned_ship.h"
#include "shared/industry_types.h"

#include <array>
#include <cstdint>
#include <deque>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace helion::inventory {
inline constexpr int kStationCapacity = 10000;
inline constexpr std::size_t kEquipmentLimit = 256;
inline constexpr std::size_t kReceiptLimit = 128;
struct ItemDefinition {
  std::string_view id;
  bool stackable;
  int cargoUnits;
  const loadout::ModuleDefinition* equipment;
};
std::vector<ItemDefinition> definitions();
const char* stationId(int station);
int stationIndex(std::string_view id);
int resourceIndex(std::string_view id);
int& quantity(flight::State& cargo, int resource);
int quantity(const flight::State& cargo, int resource);

// Owner is the containing commander. A location is exactly one of cargo, fit,
// station; station identity and physical slot addresses are never inferred on load.
struct Equipment {
  std::string id, definition, location, ship, station, slot;
};
struct Receipt { std::uint64_t sequence; std::string command, result; };
struct State {
  std::uint64_t nextEquipment = 1;
  std::uint64_t nextOperation = 1;
  bool oreDelivered = false;
  std::vector<Equipment> equipment;
  std::map<std::string, std::array<int, 3>> stations;
  std::deque<Receipt> receipts;
  industry::State industry;
};
struct Relocation { std::string ship, definition, asset, destination; };

// These functions throw on invalid state; callers mutate a candidate under the
// authoritative lock and publish it only after the native persistence commit.
void importLegacy(State&, std::string_view owner, const std::vector<ships::OwnedShip>&,
                  std::vector<Relocation>&);
void addShip(State&, std::string_view owner, const ships::OwnedShip&);
void project(const State&, std::vector<ships::OwnedShip>&);
void validate(const State&, std::string_view owner, const std::vector<ships::OwnedShip>&);
std::string allocate(State&, std::string_view owner);
Equipment& asset(State&, std::string_view id);
const Equipment& asset(const State&, std::string_view id);
int cargoUsed(const State&, const ships::OwnedShip&);
int stationUsed(const State&, std::string_view station);
bool compatible(const loadout::ModuleDefinition&, const ships::Definition&, std::string_view address);
std::string legacyAddress(loadout::Slot);
void fit(State&, std::vector<ships::OwnedShip>&, std::string_view active, std::string_view asset,
         std::string_view address);
void unfit(State&, std::vector<ships::OwnedShip>&, std::string_view active, std::string_view address);
void moveEquipment(State&, const std::vector<ships::OwnedShip>&, std::string_view active,
                   std::string_view asset, bool toStation);
void moveResource(State&, std::vector<ships::OwnedShip>&, std::string_view active,
                  std::string_view resource, int amount, bool toStation);
const Receipt* replay(const State&, std::uint64_t sequence, std::string_view command);
void remember(State&, std::uint64_t sequence, std::string command, std::string result);
} // namespace helion::inventory
