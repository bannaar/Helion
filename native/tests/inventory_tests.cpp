#include "shared/inventory.h"
#include <cassert>
#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <set>

using namespace helion;
namespace {
void rejects(const std::function<void()>& work) {
  bool failed = false; try { work(); } catch (const std::exception&) { failed = true; }
  assert(failed);
}
}
int main() {
  assert(inventory::definitions().size() == 24);
  for (const auto& item : inventory::definitions()) assert(item.cargoUnits == 1);
  for (const auto& hull : ships::registry()) {
    for (const auto& module : loadout::kCatalogue) {
      const bool fit = inventory::compatible(module, hull, inventory::legacyAddress(module.slot));
      assert(fit == (module.slot != loadout::Slot::weapon || !hull.hardpoints.empty()));
    }
    assert(!inventory::compatible(loadout::kCatalogue[0], hull, "optional.999"));
    assert(!inventory::compatible(loadout::kCatalogue[0], hull, "optional.01"));
  }
  auto starter = ships::makeStarterShip("alice");
  starter.ownedModules.push_back("engine-efficient");
  starter.flight.docked = false; // Recorded last station, not an invented destination.
  std::vector<ships::OwnedShip> fleet{starter};
  inventory::State s; std::vector<inventory::Relocation> moves;
  inventory::importLegacy(s, "alice", fleet, moves);
  assert(s.equipment.size() == 4 && moves.size() == 1 && moves[0].ship == starter.instanceId);
  assert(moves[0].definition == "engine-efficient" && moves[0].destination == "KEPLER");
  const auto firstIds = s.equipment;
  inventory::State repeated; std::vector<inventory::Relocation> again;
  inventory::importLegacy(repeated, "alice", fleet, again);
  for (std::size_t n = 0; n < firstIds.size(); ++n) assert(firstIds[n].id == repeated.equipment[n].id);
  auto permuted = fleet; std::reverse(permuted[0].ownedModules.begin(), permuted[0].ownedModules.end());
  inventory::State reordered; std::vector<inventory::Relocation> reorderedMoves;
  inventory::importLegacy(reordered, "alice", permuted, reorderedMoves);
  for (std::size_t n = 0; n < firstIds.size(); ++n)
    assert(firstIds[n].id == reordered.equipment[n].id && firstIds[n].definition == reordered.equipment[n].definition);
  fleet[0].flight.docked = true;
  inventory::project(s, fleet);
  inventory::fit(s, fleet, starter.instanceId, moves[0].asset, "core.thrusters");
  assert(fleet[0].fittedModules[1] == "engine-efficient");
  assert(inventory::cargoUsed(s, fleet[0]) == 0);
  auto pulse = [&](std::string address) {
    const auto id = inventory::allocate(s, "alice");
    s.equipment.push_back({id, "pulse-laser", "station", "", "KEPLER", ""});
    inventory::fit(s, fleet, starter.instanceId, id, address); return id;
  };
  auto a = pulse("hardpoint.1"), b = pulse("hardpoint.2"); assert(a != b);
  assert(fleet[0].fittedModules[3] == "pulse-laser");
  inventory::validate(s, "alice", fleet);
  rejects([&] { inventory::validate(s, "bob", fleet); });
  auto invalid = s; invalid.equipment.back().slot = "hardpoint.1";
  rejects([&] { inventory::validate(invalid, "alice", fleet); });
  invalid = s; invalid.equipment.back().id = invalid.equipment.front().id;
  rejects([&] { inventory::validate(invalid, "alice", fleet); });
  inventory::unfit(s, fleet, starter.instanceId, "hardpoint.2");
  inventory::moveEquipment(s, fleet, starter.instanceId, b, false);
  assert(inventory::cargoUsed(s, fleet[0]) == 1);
  fleet[0].flight.cargo = 7;
  inventory::validate(s, "alice", fleet);
  auto over = fleet; over[0].flight.food = 1;
  rejects([&] { inventory::validate(s, "alice", over); });
  inventory::moveResource(s, fleet, starter.instanceId, "ore", 7, true);
  assert(fleet[0].flight.cargo == 0 && s.stations.at("KEPLER")[0] == 7);
  inventory::moveResource(s, fleet, starter.instanceId, "ore", 7, false);
  rejects([&] { auto candidate = s; auto copy = fleet; inventory::moveResource(candidate, copy, starter.instanceId, "ore", -1, true); });
  invalid = s; invalid.stations["KEPLER"][0] = 10000;
  rejects([&] { inventory::validate(invalid, "alice", fleet); }); // Stored loose equipment counts too.
  invalid = s; invalid.stations["INVALID"] = {};
  rejects([&] { inventory::validate(invalid, "alice", fleet); });
  for (std::uint64_t n = 1; n <= 140; ++n) {
    assert(!inventory::replay(s, n, "SELL ore 1"));
    inventory::remember(s, n, "SELL ore 1", "OK");
    assert(inventory::replay(s, n, "SELL ore 1")->result == "OK");
  }
  inventory::validate(s, "alice", fleet);
  rejects([&] { inventory::replay(s, 1, "SELL ore 1"); }); // Expired never becomes a fresh payment.
  rejects([&] { inventory::replay(s, 140, "SELL ore 2"); });
  rejects([&] { inventory::replay(s, 142, "SELL ore 1"); });
  auto brokenFleet = fleet; brokenFleet[0].flight.station = -1;
  const auto unchanged = repeated.equipment.front().id;
  rejects([&] { inventory::importLegacy(repeated, "alice", brokenFleet, again); });
  assert(repeated.equipment.front().id == unchanged);
  auto mule = ships::makePurchasedShip("mule", *ships::find("TITAN_MULE"), 1);
  mule.ownedModules.push_back("pulse-laser"); mule.fittedModules[3] = "pulse-laser";
  rejects([&] { inventory::importLegacy(repeated, "alice", {mule}, again); });
  mule.fittedModules[3].clear(); inventory::importLegacy(repeated, "alice", {mule}, again);
  assert(again.size() == 1 && again[0].destination == "CINDER");
  auto raptor = ships::makePurchasedShip("raptor", *ships::find("ASTER_RAPTOR"), 0);
  raptor.ownedModules.push_back("pulse-laser");
  inventory::importLegacy(repeated, "alice", {raptor}, again);
  assert(ships::cargoCapacity(raptor) == 0 && again.size() == 1 && again[0].destination == "KEPLER");
  std::vector<ships::OwnedShip> oversized;
  for (unsigned n = 0; n < 100; ++n) {
    auto f = ships::makeStarterShip("alice"); f.instanceId = "legacy-" + std::to_string(n); oversized.push_back(f);
  }
  const auto retained = repeated.nextEquipment;
  rejects([&] { inventory::importLegacy(repeated, "alice", oversized, again); });
  assert(repeated.nextEquipment == retained); // Whole candidate rejected; no truncation.
  std::cout << "PASS inventory ownership, units, all hull maps, identity/replay, conservation and migration conflicts\n";
}
