#include "shared/inventory.h"
#include "shared/industry.h"

#include <algorithm>
#include <charconv>
#include <limits>
#include <set>
#include <stdexcept>

namespace helion::inventory {
namespace {
void require(bool ok, const std::string& why) { if (!ok) throw std::runtime_error(why); }
std::string prefix(std::string_view owner) {
  constexpr char hex[] = "0123456789abcdef";
  std::string p = "eq-";
  for (unsigned char c : owner) { p += hex[c >> 4]; p += hex[c & 15]; }
  return p + '-';
}
ships::OwnedShip& ship(std::vector<ships::OwnedShip>& fleet, std::string_view id) {
  auto it = std::find_if(fleet.begin(), fleet.end(), [&](const auto& s) { return s.instanceId == id; });
  require(it != fleet.end(), "unknown-ship"); return *it;
}
const ships::OwnedShip& ship(const std::vector<ships::OwnedShip>& fleet, std::string_view id) {
  auto it = std::find_if(fleet.begin(), fleet.end(), [&](const auto& s) { return s.instanceId == id; });
  require(it != fleet.end(), "unknown-ship"); return *it;
}
std::string dock(const ships::OwnedShip& s) {
  require(s.flight.docked && !s.flight.destroyed, "dock-required");
  const char* id = stationId(s.flight.station); require(id, "invalid-station"); return id;
}
bool available(const Equipment& e, const ships::OwnedShip& s) {
  return (e.location == "cargo" && e.ship == s.instanceId) ||
    (e.location == "station" && e.station == stationId(s.flight.station));
}
int position(std::string_view address, std::string_view group) {
  if (address.substr(0, group.size()) != group) return -1;
  auto tail = address.substr(group.size()); int n = 0;
  auto p = std::from_chars(tail.data(), tail.data() + tail.size(), n);
  if (p.ec != std::errc{} || p.ptr != tail.data() + tail.size() || n < 1 ||
      std::to_string(n) != tail) return -1;
  return n - 1;
}
void capacity(const State& s, const std::vector<ships::OwnedShip>& fleet) {
  require(s.equipment.size() + static_cast<std::size_t>(industry::equipmentReservations(s.industry)) <= kEquipmentLimit, "equipment-limit");
  for (const auto& f : fleet) require(cargoUsed(s, f) <= ships::cargoCapacity(f), "cargo-full ship=" + f.instanceId);
  for (const char* id : {"KEPLER", "CINDER"}) require(stationUsed(s, id) <= kStationCapacity, "station-full station=" + std::string(id));
}
}

std::vector<ItemDefinition> definitions() {
  std::vector<ItemDefinition> d{{"ore", true, 1, nullptr}, {"food", true, 1, nullptr}, {"parts", true, 1, nullptr}};
  for (const auto& m : loadout::kCatalogue) d.push_back({m.id, false, 1, &m});
  for (const auto& item : industry::items()) d.push_back({item.id, true, 1, nullptr});
  return d;
}
const char* stationId(int n) { return n == 0 ? "KEPLER" : n == 1 ? "CINDER" : nullptr; }
int stationIndex(std::string_view id) { return id == "KEPLER" ? 0 : id == "CINDER" ? 1 : -1; }
int resourceIndex(std::string_view id) { return id == "ore" ? 0 : id == "food" ? 1 : id == "parts" ? 2 : -1; }
int& quantity(flight::State& s, int r) {
  require(r >= 0 && r < 3, "unknown-resource"); return r == 0 ? s.cargo : r == 1 ? s.food : s.parts;
}
int quantity(const flight::State& s, int r) {
  require(r >= 0 && r < 3, "unknown-resource"); return r == 0 ? s.cargo : r == 1 ? s.food : s.parts;
}
std::string allocate(State& s, std::string_view owner) {
  require(!owner.empty() && owner.size() <= 32 && s.nextEquipment > 0 &&
    s.nextEquipment < std::numeric_limits<std::uint64_t>::max(), "identity-exhausted");
  require(s.equipment.size() + static_cast<std::size_t>(industry::equipmentReservations(s.industry)) < kEquipmentLimit, "equipment-limit current=" + std::to_string(s.equipment.size()) + " requested=1 limit=" + std::to_string(kEquipmentLimit));
  return prefix(owner) + std::to_string(s.nextEquipment++);
}
Equipment& asset(State& s, std::string_view id) {
  auto it = std::find_if(s.equipment.begin(), s.equipment.end(), [&](const auto& e) { return e.id == id; });
  require(it != s.equipment.end(), "asset-not-owned"); return *it;
}
const Equipment& asset(const State& s, std::string_view id) {
  auto it = std::find_if(s.equipment.begin(), s.equipment.end(), [&](const auto& e) { return e.id == id; });
  require(it != s.equipment.end(), "asset-not-owned"); return *it;
}
int cargoUsed(const State& s, const ships::OwnedShip& f) {
  long long count = industry::cargoUnits(s.industry, f.instanceId);
  for (int r = 0; r < 3; ++r) { int n = quantity(f.flight, r); require(n >= 0, "invalid-count"); count += n; }
  for (const auto& e : s.equipment) if (e.location == "cargo" && e.ship == f.instanceId) ++count;
  require(count <= std::numeric_limits<int>::max(), "count-overflow"); return static_cast<int>(count);
}
int stationUsed(const State& s, std::string_view id) {
  long long count = industry::stationUnits(s.industry, id); auto it = s.stations.find(std::string(id));
  if (it != s.stations.end()) for (int n : it->second) { require(n >= 0, "invalid-count"); count += n; }
  for (const auto& e : s.equipment) if (e.location == "station" && e.station == id) ++count;
  require(count <= std::numeric_limits<int>::max(), "count-overflow"); return static_cast<int>(count);
}
std::string legacyAddress(loadout::Slot slot) {
  switch (slot) {
    case loadout::Slot::mining: return "optional.1";
    case loadout::Slot::engine: return "core.thrusters";
    case loadout::Slot::defense: return "optional.2";
    case loadout::Slot::weapon: return "hardpoint.1";
  }
  throw std::runtime_error("invalid-slot");
}
bool compatible(const loadout::ModuleDefinition& m, const ships::Definition& h, std::string_view a) {
  if (m.slotType == loadout::SlotType::coreInternal)
    return a == "core.thrusters" && m.coreSystem == loadout::CoreSystem::thrusters &&
      h.coreSlots.size() > 1 && h.coreSlots[1] >= m.size;
  int n = position(a, m.slotType == loadout::SlotType::weaponHardpoint ? "hardpoint." : "optional.");
  if (n < 0) return false;
  if (m.slotType == loadout::SlotType::weaponHardpoint)
    return static_cast<std::size_t>(n) < h.hardpoints.size() && h.hardpoints[n].size >= m.size;
  return m.slotType == loadout::SlotType::optionalInternal &&
    static_cast<std::size_t>(n) < h.optionalSlots.size() && h.optionalSlots[n] >= m.size;
}
void importLegacy(State& state, std::string_view owner, const std::vector<ships::OwnedShip>& fleet,
                  std::vector<Relocation>& report) {
  State next; std::vector<Relocation> moves;
  std::vector<ships::OwnedShip> sorted = fleet;
  std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { return a.instanceId < b.instanceId; });
  for (const auto& f : sorted) {
    require(!f.instanceId.empty() && f.instanceId.size() <= 64 &&
      std::all_of(f.instanceId.begin(), f.instanceId.end(), [](unsigned char c) { return c > 32 && c < 127; }),
      "migration-unsafe-ship-identity");
    require(stationId(f.flight.station), "migration-invalid-station ship=" + f.instanceId);
    std::set<std::string> seen;
    auto definitions = f.ownedModules;
    std::sort(definitions.begin(), definitions.end());
    for (const auto& id : definitions) {
      const auto* m = loadout::find(id);
      require(m && seen.insert(id).second, "migration-invalid-module ship=" + f.instanceId + " module=" + id);
      require(next.equipment.size() < kEquipmentLimit, "migration-equipment-limit ship=" + f.instanceId +
        " module=" + id + " current=" + std::to_string(next.equipment.size()) + " requested=1 limit=" + std::to_string(kEquipmentLimit));
      Equipment e{allocate(next, owner), id, "station", "", stationId(f.flight.station), ""};
      for (std::size_t i = 0; i < f.fittedModules.size(); ++i) if (f.fittedModules[i] == id) {
        require(i == loadout::slotIndex(m->slot), "migration-wrong-category ship=" + f.instanceId + " module=" + id);
        e.location = "fit"; e.ship = f.instanceId; e.station.clear(); e.slot = legacyAddress(m->slot);
        require(compatible(*m, ships::definition(f), e.slot),
          "migration-incompatible ship=" + f.instanceId + " module=" + id + " slot=" + e.slot);
      }
      if (e.location == "station") moves.push_back({f.instanceId, id, e.id, e.station});
      next.equipment.push_back(std::move(e));
    }
    for (const auto& id : f.fittedModules) require(id.empty() || seen.count(id), "migration-fitted-not-owned ship=" + f.instanceId);
  }
  validate(next, owner, fleet); state = std::move(next); report = std::move(moves);
}
void addShip(State& s, std::string_view owner, const ships::OwnedShip& f) {
  State added; std::vector<Relocation> report; importLegacy(added, owner, {f}, report);
  State next = s;
  for (auto e : added.equipment) { e.id = allocate(next, owner); next.equipment.push_back(std::move(e)); }
  s = std::move(next);
}
void project(const State& s, std::vector<ships::OwnedShip>& fleet) {
  for (auto& f : fleet) {
    f.ownedModules.clear(); f.fittedModules.fill(""); std::set<std::string> owned;
    for (const auto& e : s.equipment) {
      if ((e.ship == f.instanceId && (e.location == "fit" || e.location == "cargo")) ||
          (f.flight.docked && e.location == "station" && e.station == stationId(f.flight.station))) owned.insert(e.definition);
      if (e.location != "fit" || e.ship != f.instanceId) continue;
      const auto* m = loadout::find(e.definition); require(m, "unknown-module");
      if (m->slot != loadout::Slot::weapon || e.slot == "hardpoint.1") f.fittedModules[loadout::slotIndex(m->slot)] = e.definition;
    }
    f.ownedModules.assign(owned.begin(), owned.end());
    const auto* defense = loadout::find(f.fittedModules[loadout::slotIndex(loadout::Slot::defense)]);
    ships::refreshDerivedState(f, defense ? defense->hullBonus : 0);
  }
}
void validate(const State& s, std::string_view owner, const std::vector<ships::OwnedShip>& fleet) {
  require(s.nextEquipment > 0 && s.nextOperation > 0, "invalid-sequence");
  std::set<std::string> ids, positions, categories;
  std::set<std::string> shipIds;
  for (const auto& f : fleet) {
    require(!f.instanceId.empty() && f.instanceId.size() <= 64 &&
      std::all_of(f.instanceId.begin(), f.instanceId.end(), [](unsigned char c) { return c > 32 && c < 127; }) &&
      shipIds.insert(f.instanceId).second, "unsafe-or-duplicate-ship-identity");
    require(stationId(f.flight.station), "invalid-recorded-station ship=" + f.instanceId);
  }
  for (const auto& [station, counts] : s.stations) {
    require(stationIndex(station) >= 0, "invalid-station");
    for (int n : counts) require(n >= 0 && n <= kStationCapacity, "invalid-count");
  }
  const auto p = prefix(owner);
  for (const auto& e : s.equipment) {
    const auto* m = loadout::find(e.definition); require(m && ids.insert(e.id).second, "duplicate-or-invalid-asset");
    require(e.id.substr(0, p.size()) == p && e.id.size() < 128, "foreign-asset-identity");
    std::uint64_t sequence = 0; auto tail = std::string_view(e.id).substr(p.size());
    auto parsed = std::from_chars(tail.data(), tail.data() + tail.size(), sequence);
    require(parsed.ec == std::errc{} && parsed.ptr == tail.data() + tail.size() && sequence > 0 && sequence < s.nextEquipment && std::to_string(sequence) == tail, "invalid-asset-sequence");
    if (e.location == "station") {
      require(e.ship.empty() && e.slot.empty() && stationIndex(e.station) >= 0, "invalid-asset-location");
    } else {
      const auto& f = ship(fleet, e.ship);
      require(e.station.empty(), "multiple-asset-locations");
      if (e.location == "cargo") require(e.slot.empty(), "invalid-cargo-slot");
      else {
        require(e.location == "fit" && compatible(*m, ships::definition(f), e.slot), "incompatible-slot asset=" + e.id);
        require(positions.insert(e.ship + ':' + e.slot).second, "occupied-slot");
        if (m->slot != loadout::Slot::weapon) require(categories.insert(e.ship + ':' + loadout::slotName(m->slot)).second, "category-already-fitted");
      }
    }
  }
  industry::validate(s.industry, s, owner, fleet);
  capacity(s, fleet);
  require(s.receipts.size() <= kReceiptLimit, "receipt-limit");
  auto expected = s.nextOperation - std::min<std::uint64_t>(s.nextOperation - 1, kReceiptLimit);
  for (const auto& r : s.receipts) {
    require(r.sequence == expected++ && r.command.size() <= 512 && !r.command.empty() &&
      r.result.size() <= 512 && !r.result.empty(), "invalid-operation-receipt");
  }
  require(expected == s.nextOperation, "missing-operation-receipt");
}
void fit(State& s, std::vector<ships::OwnedShip>& fleet, std::string_view active, std::string_view id, std::string_view address) {
  auto& f = ship(fleet, active); const auto station = dock(f); auto& e = asset(s, id);
  require(available(e, f), "asset-location-unavailable");
  require(compatible(*loadout::find(e.definition), ships::definition(f), address), "incompatible-slot");
  for (auto& other : s.equipment) if (other.location == "fit" && other.ship == active && other.slot == address) {
    other.location = "station"; other.station = station; other.ship.clear(); other.slot.clear();
  }
  e.location = "fit"; e.ship = active; e.station.clear(); e.slot = address;
  project(s, fleet); capacity(s, fleet);
}
void unfit(State& s, std::vector<ships::OwnedShip>& fleet, std::string_view active, std::string_view address) {
  auto& f = ship(fleet, active); const auto station = dock(f); bool found = false;
  for (auto& e : s.equipment) if (e.location == "fit" && e.ship == active && e.slot == address) {
    e.location = "station"; e.station = station; e.ship.clear(); e.slot.clear(); found = true;
  }
  require(found, "slot-empty"); project(s, fleet); capacity(s, fleet);
}
void moveEquipment(State& s, const std::vector<ships::OwnedShip>& fleet, std::string_view active, std::string_view id, bool toStation) {
  const auto& f = ship(fleet, active); const auto station = dock(f); auto& e = asset(s, id);
  require(toStation ? (e.location == "cargo" && e.ship == active) : (e.location == "station" && e.station == station), "asset-location-unavailable");
  e.location = toStation ? "station" : "cargo"; e.ship = toStation ? "" : std::string(active); e.station = toStation ? station : "";
  capacity(s, fleet);
}
void moveResource(State& s, std::vector<ships::OwnedShip>& fleet, std::string_view active, std::string_view resource, int amount, bool toStation) {
  auto& f = ship(fleet, active); const auto station = dock(f); int r = resourceIndex(resource);
  require(r >= 0 && amount > 0 && amount <= kStationCapacity, "invalid-quantity");
  auto& carried = quantity(f.flight, r); auto& stored = s.stations[station][r];
  int& from = toStation ? carried : stored; int& to = toStation ? stored : carried;
  require(from >= amount && to <= std::numeric_limits<int>::max() - amount, "insufficient-stock-or-overflow");
  from -= amount; to += amount; capacity(s, fleet);
}
const Receipt* replay(const State& s, std::uint64_t seq, std::string_view command) {
  require(seq > 0 && seq <= s.nextOperation, "operation-sequence-conflict");
  if (seq == s.nextOperation) return nullptr;
  for (const auto& r : s.receipts) if (r.sequence == seq) {
    require(r.command == command, "operation-id-reused"); return &r;
  }
  throw std::runtime_error("operation-expired-no-replay");
}
void remember(State& s, std::uint64_t seq, std::string command, std::string result) {
  require(seq == s.nextOperation && seq < std::numeric_limits<std::uint64_t>::max(), "operation-sequence-conflict");
  s.receipts.push_back({seq, std::move(command), std::move(result)}); ++s.nextOperation;
  if (s.receipts.size() > kReceiptLimit) s.receipts.pop_front();
}
} // namespace helion::inventory
