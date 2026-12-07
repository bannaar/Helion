#include "client/ui.h"

#include "shared/loadout.h"
#include "shared/inventory.h"
#include <charconv>
#include <map>
#include <sstream>
#include "shared/organizations.h"

#include <algorithm>
#include <cctype>

namespace helion::client {
std::string uiScreenName(UiScreen screen) {
  switch (screen) {
    case UiScreen::account: return "ACCOUNT / CONNECTION";
    case UiScreen::flight: return "FLIGHT / KEPLER REACH";
    case UiScreen::station: return "STATION / SERVICES";
    case UiScreen::market: return "MARKET / COMMODITIES";
    case UiScreen::mission: return "MISSION / CONTRACTS";
    case UiScreen::outfitting: return "OUTFITTING / LOADOUT";
    case UiScreen::shipyard: return "SHIPYARD / FLEET";
    case UiScreen::profile: return "PROFILE / PROGRESSION";
    case UiScreen::galnet: return "UNINET / NEWS";
    case UiScreen::options: return "OPTIONS / CONTROLS";
    case UiScreen::graphics: return "GRAPHICS / DIAGNOSTICS";
    case UiScreen::error: return "STATUS / CONFIRMATION";
    case UiScreen::help: return "KEPLER / PILOT GUIDE";
    case UiScreen::completion: return "KEPLER / ESTABLISHED PILOT";
  }
  return "HELION";
}

std::string uiControlName(UiControlId control) {
  switch (control) {
    case UiControlId::none: return "none";
    case UiControlId::accountInput: return "account-input";
    case UiControlId::stationMarket: return "station-market";
    case UiControlId::stationMission: return "station-mission";
    case UiControlId::stationOutfitting: return "station-outfitting";
    case UiControlId::stationShipyard: return "station-shipyard";
    case UiControlId::stationProfile: return "station-profile";
    case UiControlId::stationGalnet: return "station-galnet";
    case UiControlId::stationOptions: return "station-options";
    case UiControlId::stationGraphics: return "station-graphics";
    case UiControlId::stationLaunch: return "station-launch";
    case UiControlId::stationRepair: return "station-repair";
    case UiControlId::stationRefuel: return "station-refuel";
    case UiControlId::marketFood: return "market-food";
    case UiControlId::marketParts: return "market-parts";
    case UiControlId::marketBuy: return "market-buy";
    case UiControlId::marketSell: return "market-sell";
    case UiControlId::marketQuantityDown: return "market-quantity-down";
    case UiControlId::marketQuantityUp: return "market-quantity-up";
    case UiControlId::missionAccept: return "mission-accept";
    case UiControlId::missionTurnIn: return "mission-turn-in";
    case UiControlId::outfitRow: return "outfit-row";
    case UiControlId::outfitBuy: return "outfit-buy";
    case UiControlId::outfitFit: return "outfit-fit";
    case UiControlId::outfitRemove: return "outfit-remove";
    case UiControlId::shipyardRow: return "shipyard-row";
    case UiControlId::shipyardBuy: return "shipyard-buy";
    case UiControlId::shipyardSwitch: return "shipyard-switch";
    case UiControlId::galnetEntry: return "galnet-entry";
    case UiControlId::optionsTelemetry: return "options-telemetry";
    case UiControlId::dismiss: return "dismiss";
    case UiControlId::help: return "help";
    case UiControlId::introDismiss: return "intro-dismiss";
    case UiControlId::accountName: return "account-name";
    case UiControlId::accountPassword: return "account-password";
    case UiControlId::accountDisplay: return "account-display";
    case UiControlId::accountLogin: return "account-login";
    case UiControlId::accountCreate: return "account-create";
    case UiControlId::missionRow: return "mission-row";
    case UiControlId::mine: return "mine";
    case UiControlId::dock: return "dock";
    case UiControlId::target: return "target";
    case UiControlId::fire: return "fire";
    case UiControlId::recover: return "recover";
    case UiControlId::upgradeEngine: return "upgrade-engine";
    case UiControlId::upgradeHull: return "upgrade-hull";
    case UiControlId::quit: return "quit";
    case UiControlId::reconnect: return "reconnect";
    case UiControlId::marketOre: return "market-ore";
    case UiControlId::marketSellAll: return "market-sell-all";
    case UiControlId::inventoryToggle: return "inventory-toggle";
    case UiControlId::inventoryRow: return "inventory-row";
    case UiControlId::inventoryStore: return "inventory-store";
    case UiControlId::inventoryWithdraw: return "inventory-withdraw";
    case UiControlId::inventoryFit: return "inventory-fit";
    case UiControlId::inventoryUnfit: return "inventory-unfit";
    case UiControlId::inventoryPrevious: return "inventory-previous";
    case UiControlId::inventoryNext: return "inventory-next";
    case UiControlId::inventorySlotPrevious: return "inventory-slot-previous";
    case UiControlId::inventorySlotNext: return "inventory-slot-next";
  }
  return "none";
}

std::string uiStandingLabel(int value) {
  return helion::organizations::standingLabel(value);
}

std::string uiButtonLabel(UiControlId control) {
  switch (control) {
    case UiControlId::marketOre: return {}; // The commodity row already draws its label.
    case UiControlId::marketSellAll: return "SELL ALL";
    case UiControlId::inventoryToggle: return "STORAGE / ASSETS / CATALOGUE";
    case UiControlId::inventoryStore: return "TO STORAGE";
    case UiControlId::inventoryWithdraw: return "TO CARGO";
    case UiControlId::inventoryFit: return "FIT ASSET";
    case UiControlId::inventoryUnfit: return "UNFIT ASSET";
    case UiControlId::inventoryPrevious: return "PREV PAGE";
    case UiControlId::inventoryNext: return "NEXT PAGE";
    case UiControlId::inventorySlotPrevious: return "< SLOT";
    case UiControlId::inventorySlotNext: return "SLOT >";
    case UiControlId::marketBuy: return "BUY";
    case UiControlId::marketSell: return "SELL";
    case UiControlId::marketQuantityDown: return "-";
    case UiControlId::marketQuantityUp: return "+";
    case UiControlId::missionAccept: return "ACCEPT";
    case UiControlId::missionTurnIn: return "TURN IN";
    case UiControlId::outfitBuy: return "BUY";
    case UiControlId::outfitFit: return "FIT";
    case UiControlId::outfitRemove: return "REMOVE";
    case UiControlId::shipyardBuy: return "PURCHASE";
    case UiControlId::shipyardSwitch: return "MAKE ACTIVE";
    case UiControlId::dismiss: return "BACK / ENTER OR ESC";
    case UiControlId::help: return "HELP / F9";
    case UiControlId::introDismiss: return "CONTINUE / SKIP INTRO";
    case UiControlId::accountLogin: return "LOG IN";
    case UiControlId::accountCreate: return "CREATE COMMANDER";
    case UiControlId::mine: return "MINE / E";
    case UiControlId::dock: return "DOCK / F";
    case UiControlId::target: return "TARGET / TAB";
    case UiControlId::fire: return "FIRE / SPACE";
    case UiControlId::recover: return "RECOVER / R";
    case UiControlId::upgradeEngine: return "ENGINE +";
    case UiControlId::upgradeHull: return "HULL +";
    case UiControlId::quit: return "EXIT / SAVED";
    case UiControlId::reconnect: return "RECONNECT / ENTER OR R";
    default: return {};
  }
}

std::string maskedCommand(std::string_view command) {
  std::string result(command);
  std::string normalized(command);
  std::transform(normalized.begin(), normalized.end(), normalized.begin(),
    [](unsigned char character) { return static_cast<char>(std::toupper(character)); });
  const auto start = normalized.find_first_not_of(" /\t");
  if (start == std::string::npos) return result;
  const auto end = normalized.find_first_of(" \t", start);
  const auto verb = normalized.substr(start, end - start);
  if (verb == "COMPANION") {
    const auto actionStart = normalized.find_first_not_of(" \t", end);
    if (actionStart == std::string::npos) return result;
    const auto actionEnd = normalized.find_first_of(" \t", actionStart);
    if (normalized.substr(actionStart, actionEnd - actionStart) != "AUTH") return result;
    const auto tokenStart = normalized.find_first_not_of(" \t", actionEnd);
    if (tokenStart == std::string::npos) return result;
    const auto tokenEnd = normalized.find_first_of(" \t", tokenStart);
    result.replace(tokenStart, tokenEnd == std::string::npos ? result.size() - tokenStart : tokenEnd - tokenStart,
                   "********");
    return result;
  }
  if (verb != "LOGIN" && verb != "CREATE") return result;
  const auto user = normalized.find_first_not_of(" \t", end);
  if (user == std::string::npos) return result;
  const auto userEnd = normalized.find_first_of(" \t", user);
  const auto password = normalized.find_first_not_of(" \t", userEnd);
  if (password == std::string::npos) return result;
  const auto passwordEnd = normalized.find_first_of(" \t", password);
  result.replace(password, passwordEnd == std::string::npos ? result.size() - password : passwordEnd - password, "********");
  return result;
}

namespace {
void addControl(std::vector<UiControl>& controls, UiControlId id, float x, float y,
                float width, float height, int index, bool enabled) {
  controls.push_back({id, {x, y, width, height}, index, enabled});
}

bool actionEnabled(const UiState& state) {
  return state.connected && state.authenticated && state.docked && !state.destroyed &&
    !state.commandPending;
}
}

int uiMaxScroll(const UiState& state) {
  if (state.screen == UiScreen::galnet) {
    constexpr int visible = 9;
    return std::max(0, static_cast<int>(state.galnet.size()) - visible);
  }
  if (state.screen == UiScreen::shipyard) return std::max(0, static_cast<int>(state.shipyardRows.size()) - 6);
  return 0;
}

std::vector<UiControl> buildUiControls(const UiState& state) {
  std::vector<UiControl> controls;
  const bool active = actionEnabled(state);
  switch (state.screen) {
    case UiScreen::account:
      addControl(controls, UiControlId::accountName, 24, 146, 890, 36, 0, true);
      addControl(controls, UiControlId::accountPassword, 24, 196, 890, 36, 1, true);
      addControl(controls, UiControlId::accountDisplay, 24, 246, 890, 36, 2, true);
      addControl(controls, UiControlId::accountLogin, 24, 330, 260, 38, 3,
        state.connected && state.playerLoginAvailable && !state.authenticated && !state.commandPending);
      addControl(controls, UiControlId::accountCreate, 310, 330, 300, 38, 4,
        state.connected && state.playerLoginAvailable && !state.authenticated && !state.commandPending);
      break;
    case UiScreen::station: {
      const std::array<UiControlId, 11> ids = {
        UiControlId::stationMarket, UiControlId::stationMission,
        UiControlId::stationOutfitting, UiControlId::stationShipyard, UiControlId::stationProfile,
        UiControlId::stationGalnet, UiControlId::stationOptions,
        UiControlId::stationGraphics, UiControlId::stationLaunch,
        UiControlId::stationRepair, UiControlId::stationRefuel};
      for (std::size_t i = 0; i < ids.size(); ++i)
        addControl(controls, ids[i], 20, 172 + static_cast<float>(i) * 25, 920, 26,
          static_cast<int>(i), i < 8 ? state.authenticated : active);
      break;
    }
    case UiScreen::market:
      addControl(controls, UiControlId::marketFood, 20, 192, 920, 32, 0, state.authenticated);
      addControl(controls, UiControlId::marketParts, 20, 228, 920, 32, 1, state.authenticated);
      addControl(controls, UiControlId::marketOre, 20, 264, 920, 32, 2, state.inventoryKnown);
      addControl(controls, UiControlId::marketQuantityDown, 420, 316, 42, 32, 0, active);
      addControl(controls, UiControlId::marketQuantityUp, 468, 316, 42, 32, 0, active);
      addControl(controls, UiControlId::marketBuy, 520, 316, 125, 32, 0, active && state.selected != 2);
      addControl(controls, UiControlId::marketSell, 650, 316, 125, 32, 0, active);
      addControl(controls, UiControlId::marketSellAll, 780, 316, 150, 32, 0, active && state.inventoryKnown);
      break;
    case UiScreen::mission:
      for (int i = 0; i < 3; ++i)
        addControl(controls, UiControlId::missionRow, 20 + i * 310, 116, 300, 36, i, state.authenticated);
      {
        const int stage = state.missionSelected == 0 ? state.missionStage :
          state.missionSelected == 1 ? state.career.supply : state.career.response;
        const bool unlocked = state.missionSelected == 0 || (state.missionStage == 2 &&
          (state.missionSelected == 1 || state.career.supply == 2));
        addControl(controls, UiControlId::missionAccept, 20, 400, 300, 34, 0, active && unlocked && stage == 0);
        addControl(controls, UiControlId::missionTurnIn, 330, 400, 300, 34, 0, active && stage == 1 && state.missionSelected != 2);
      }
      break;
    case UiScreen::outfitting: {
      addControl(controls, UiControlId::inventoryToggle, 20, 480, 340, 28, 0, state.inventoryKnown && !state.commandPending);
      if (state.inventoryPanel) {
        for (int r = 0; r < 3; ++r) addControl(controls, UiControlId::inventoryRow, 20, 126 + r * 29, 920, 28, r, state.authenticated);
        for (std::size_t n = 0; n < state.inventoryAssets.size(); ++n)
          addControl(controls, UiControlId::inventoryRow, 20, 226 + n * 23, 920, 22, static_cast<int>(n) + 3, state.authenticated);
        addControl(controls, UiControlId::inventoryStore, 20, 418, 180, 30, 0, active);
        addControl(controls, UiControlId::inventoryWithdraw, 210, 418, 180, 30, 0, active);
        addControl(controls, UiControlId::inventoryFit, 400, 418, 180, 30, 0, active && state.selected >= 3);
        addControl(controls, UiControlId::inventoryUnfit, 590, 418, 180, 30, 0, active && state.selected >= 3);
        addControl(controls, UiControlId::inventorySlotPrevious, 450, 450, 110, 28, 0, active && state.selected >= 3);
        addControl(controls, UiControlId::inventorySlotNext, 570, 450, 110, 28, 0, active && state.selected >= 3);
        addControl(controls, UiControlId::marketQuantityDown, 830, 450, 42, 28, 0, active);
        addControl(controls, UiControlId::marketQuantityUp, 880, 450, 42, 28, 0, active);
        addControl(controls, UiControlId::inventoryPrevious, 370, 480, 110, 28, 0, active && state.inventoryOffset > 0);
        addControl(controls, UiControlId::inventoryNext, 490, 480, 110, 28, 0, active && state.inventoryNext >= 0);
        break;
      }
      const std::size_t maxRows = std::min<std::size_t>(7, loadout::kCatalogue.size());
      for (std::size_t i = 0; i < maxRows; ++i)
        addControl(controls, UiControlId::outfitRow, 20, 146 + static_cast<float>(i) * 35,
          920, 34, static_cast<int>(i), state.authenticated);
      addControl(controls, UiControlId::outfitBuy, 20, 442, 180, 34, 0, active);
      addControl(controls, UiControlId::outfitFit, 215, 442, 180, 34, 0, active);
      addControl(controls, UiControlId::outfitRemove, 410, 442, 220, 34, 0, active);
      addControl(controls, UiControlId::upgradeEngine, 650, 442, 130, 34, 0, active);
      addControl(controls, UiControlId::upgradeHull, 800, 442, 130, 34, 0, active);
      break;
    }
    case UiScreen::shipyard: {
      constexpr int visible = 6;
      const int first = std::clamp(state.scrollOffset, 0, uiMaxScroll(state));
      const int last = std::min(static_cast<int>(state.shipyardRows.size()), first + visible);
      for (int i = first; i < last; ++i)
        addControl(controls, UiControlId::shipyardRow, 20, 136 + static_cast<float>(i - first) * 38,
          920, 36, i, state.authenticated);
      const bool selected = state.selected >= 0 && state.selected < static_cast<int>(state.shipyardRows.size());
      const bool owned = selected && state.shipyardRows[static_cast<std::size_t>(state.selected)].owned;
      const bool activeShip = owned && state.shipyardRows[static_cast<std::size_t>(state.selected)].active;
      addControl(controls, UiControlId::shipyardBuy, 20, 438, 220, 34, 0, active && selected && !owned);
      addControl(controls, UiControlId::shipyardSwitch, 260, 438, 240, 34, 0, active && owned && !activeShip);
      break;
    }
    case UiScreen::galnet: {
      constexpr int visible = 9;
      const int first = std::clamp(state.scrollOffset, 0, uiMaxScroll(state));
      const int last = std::min(static_cast<int>(state.galnet.size()), first + visible);
      for (int i = first; i < last; ++i)
        addControl(controls, UiControlId::galnetEntry, 20,
          154 + static_cast<float>(i - first) * 34, 920, 33, i, state.authenticated);
      break;
    }
    case UiScreen::options:
      addControl(controls, UiControlId::optionsTelemetry, 20, 144, 920, 34, 0, state.authenticated);
      break;
    case UiScreen::error:
      addControl(controls, state.reconnectAvailable ? UiControlId::reconnect : UiControlId::dismiss,
        20, 442, 920, 34, 0, state.reconnectAvailable || state.authenticated);
      break;
    case UiScreen::profile:
    case UiScreen::graphics:
      addControl(controls, UiControlId::dismiss, 20, 442, 920, 34, 0, state.authenticated);
      break;
    case UiScreen::flight:
      if (state.authenticated) {
        addControl(controls, UiControlId::mine, 365, 346, 125, 26, 0, !state.docked && !state.destroyed && !state.commandPending);
        addControl(controls, UiControlId::dock, 505, 346, 125, 26, 0, !state.docked && !state.destroyed && !state.commandPending);
        addControl(controls, UiControlId::target, 645, 346, 125, 26, 0, !state.destroyed);
        addControl(controls, UiControlId::fire, 785, 346, 145, 26, 0, !state.docked && !state.destroyed && !state.commandPending);
        if (state.destroyed) addControl(controls, UiControlId::recover, 365, 544, 230, 30, 0, !state.commandPending);
        if (state.docked) addControl(controls, UiControlId::stationLaunch, 365, 544, 230, 30, 0, active);
      }
      break;
    case UiScreen::help:
      addControl(controls, UiControlId::introDismiss, 24, 470, 340, 34, 0, state.authenticated && !state.commandPending);
      break;
    case UiScreen::completion:
      addControl(controls, UiControlId::dismiss, 24, 440, 420, 34, 0, state.authenticated);
      break;
  }
  if (state.authenticated && state.screen != UiScreen::account && state.screen != UiScreen::help && state.screen != UiScreen::flight)
    addControl(controls, UiControlId::help, 640, 480, 130, 28, -1, true);
  if (state.authenticated && state.screen != UiScreen::account && state.screen != UiScreen::flight && state.screen != UiScreen::completion)
    addControl(controls, UiControlId::dismiss, 780, 480, 150, 28, -1, true);
  if (state.screen == UiScreen::options)
    addControl(controls, UiControlId::quit, 24, 400, 230, 34, 0, true);
  return controls;
}

UiPoint uiPointFromWindow(float windowX, float windowY, int width, int height) {
  const float safeWidth = static_cast<float>(std::max(width, 1));
  const float safeHeight = static_cast<float>(std::max(height, 1));
  const float scale = std::max(0.25f, std::min(safeWidth / 960.0f, safeHeight / 600.0f));
  return {(windowX - (safeWidth - 960.0f * scale) * 0.5f) / scale,
          (windowY - (safeHeight - 600.0f * scale) * 0.5f) / scale};
}

UiHitResult hitTestUi(const UiState& state, UiPoint point, int width, int height) {
  const auto logical = uiPointFromWindow(point.x, point.y, width, height);
  const auto controls = buildUiControls(state);
  for (auto it = controls.rbegin(); it != controls.rend(); ++it) {
    if (it->rect.contains(logical)) return {it->id, it->index, it->enabled};
  }
  return {};
}

std::string uiInventoryAddress(const UiState& state) {
  const int row = state.selected - 3;
  if (row < 0 || row >= static_cast<int>(state.inventoryAssets.size())) return {};
  const auto* module = loadout::find(state.inventoryAssets[row].definition);
  const auto* hull = ships::find(state.activeHullId);
  if (!module || !hull) return {};
  std::vector<std::string> choices;
  if (module->slotType == loadout::SlotType::coreInternal) choices.push_back("core.thrusters");
  else {
    const auto count = module->slotType == loadout::SlotType::weaponHardpoint ? hull->hardpoints.size() : hull->optionalSlots.size();
    for (std::size_t n = 0; n < count; ++n) {
      const std::string address = (module->slotType == loadout::SlotType::weaponHardpoint ? "hardpoint." : "optional.") + std::to_string(n + 1);
      if (inventory::compatible(*module, *hull, address)) choices.push_back(address);
    }
  }
  if (choices.empty()) return {};
  return choices[static_cast<std::size_t>(std::max(0, state.inventorySlot)) % choices.size()];
}

bool readInventoryLine(UiState& state, std::string_view line) {
  std::istringstream input{std::string(line)};
  std::string tag, kind, token; input >> tag >> kind;
  if (tag != "INVENTORY") return false;
  std::map<std::string, std::string> fields;
  while (input >> token) {
    const auto split = token.find('=');
    if (split == std::string::npos || !fields.emplace(token.substr(0, split), token.substr(split + 1)).second) return false;
  }
  auto number = [&](const char* key, std::uint64_t maximum, std::uint64_t& value) {
    auto it = fields.find(key); if (it == fields.end()) return false;
    const auto& text = it->second;
    auto p = std::from_chars(text.data(), text.data() + text.size(), value);
    return !text.empty() && p.ec == std::errc{} && p.ptr == text.data() + text.size() && value <= maximum;
  };
  if (kind == "END") return fields.empty();
  if (kind == "META") {
    std::uint64_t next = 0, offset = 0, total = 0, delivered = 0, used = 0, capacity = 0, page = 0;
    if (!number("next", UINT64_MAX, next) || next == 0 || !number("offset", 256, offset) ||
        !number("equipment", 256, total) || offset > total || !number("delivered", 1, delivered) ||
        !number("cargo-used", 10000, used) || !number("capacity", 10000, capacity) || used > capacity ||
        fields["ship"].empty() || fields["ship"].size() > 64 || inventory::stationIndex(fields["station"]) < 0) return false;
    if (fields["next-page"] != "end" && (!number("next-page", 256, page) || page <= offset || page >= total)) return false;
    if (state.inventoryOffset != static_cast<int>(offset)) state.selected = 0;
    state.inventoryKnown = true; state.inventorySequence = next;
    state.inventoryOffset = static_cast<int>(offset); state.inventoryNext = fields["next-page"] == "end" ? -1 : static_cast<int>(page);
    state.oreDelivered = delivered != 0; state.cargoUsed = static_cast<int>(used);
    state.activeShipInstance = fields["ship"]; state.inventoryStation = fields["station"];
    state.inventoryAssets.clear(); state.cargoResources = {}; state.stationResources = {};
    return true;
  }
  if (!state.inventoryKnown) return false;
  if (kind == "RESOURCE") {
    std::uint64_t count = 0; const int r = inventory::resourceIndex(fields["resource"]);
    if (r < 0 || !number("quantity", 10000, count)) return false;
    if (fields["location"] == "cargo") state.cargoResources[r] = static_cast<int>(count);
    else if (fields["location"] == "station" && fields["station"] == state.inventoryStation)
      state.stationResources[r] = static_cast<int>(count);
    else return false;
    return true;
  }
  if (kind == "ASSET") {
    std::uint64_t effective = 0;
    if (state.inventoryAssets.size() >= 8 || fields["id"].empty() || fields["id"].size() >= 128 ||
        !loadout::find(fields["definition"]) || fields["ship"].empty() || fields["ship"].size() > 64 ||
        !number("effective", 1, effective) ||
        (fields["location"] != "cargo" && fields["location"] != "fit" && fields["location"] != "station") ||
        fields["slot"].size() > 32 || fields["station"].size() > 32) return false;
    state.inventoryAssets.push_back({fields["id"], fields["definition"], fields["location"], fields["ship"],
      fields["station"], fields["slot"], effective != 0});
    return true;
  }
  return false;
}

std::string uiCommandFor(UiControlId control, int index, const UiState& state) {
  const auto operation = [&](std::string action) { return "INVENTORY " + std::to_string(state.inventorySequence) + " " + action; };
  const char* resources[] = {"ore", "food", "parts"};
  switch (control) {
    case UiControlId::inventoryPrevious: return "INVENTORY LIST " + std::to_string(std::max(0, state.inventoryOffset - 8));
    case UiControlId::inventoryNext: return state.inventoryNext < 0 ? "" : "INVENTORY LIST " + std::to_string(state.inventoryNext);
    case UiControlId::inventoryStore: case UiControlId::inventoryWithdraw:
      if (state.selected >= 0 && state.selected < 3)
        return operation(std::string(control == UiControlId::inventoryStore ? "STORE " : "WITHDRAW ") + resources[state.selected] + " " + std::to_string(state.quantity));
      if (state.selected >= 3 && state.selected - 3 < static_cast<int>(state.inventoryAssets.size()))
        return operation(std::string(control == UiControlId::inventoryStore ? "STORE_ASSET " : "WITHDRAW_ASSET ") + state.inventoryAssets[state.selected - 3].id);
      return {};
    case UiControlId::inventoryFit: case UiControlId::inventoryUnfit:
      if (state.selected >= 3 && state.selected - 3 < static_cast<int>(state.inventoryAssets.size())) {
        const auto& asset = state.inventoryAssets[state.selected - 3];
        const auto address = control == UiControlId::inventoryUnfit ? asset.slot : uiInventoryAddress(state);
        if (address.empty() || address == "none") return {};
        return operation(std::string(control == UiControlId::inventoryUnfit ? "UNFIT " : "FIT ") + asset.id + " " + address);
      }
      return {};
    case UiControlId::marketSellAll:
      return state.inventoryKnown ? operation("SELL " + std::string(state.selected == 0 ? "food" : state.selected == 1 ? "parts" : "ore") + " ALL") : "";
    case UiControlId::stationLaunch: return "LAUNCH";
    case UiControlId::stationRepair: return "REPAIR";
    case UiControlId::stationRefuel: return "REFUEL";
    case UiControlId::marketBuy:
      if (state.inventoryKnown) return state.selected == 2 ? "" : operation("BUY_RESOURCE " + std::string(state.selected == 0 ? "food" : "parts") + " " + std::to_string(state.quantity));
      return "BUY " + std::string(state.selected == 0 ? "food" : "parts") + " " + std::to_string(state.quantity);
    case UiControlId::marketSell:
      if (state.inventoryKnown) return operation("SELL " + std::string(state.selected == 0 ? "food" : state.selected == 1 ? "parts" : "ore") + " " + std::to_string(state.quantity));
      return "SELL " + std::string(state.selected == 0 ? "food" : "parts") + " " + std::to_string(state.quantity);
    case UiControlId::missionAccept: return state.missionSelected == 0 ? "ACCEPT" :
      "CAREER ACCEPT " + std::string(state.missionSelected == 1 ? career::kSupply : career::kResponse);
    case UiControlId::missionTurnIn: return state.missionSelected == 0 ? "TURNIN" :
      "CAREER TURNIN " + std::string(career::kSupply);
    case UiControlId::introDismiss: return "CAREER DISMISS";
    case UiControlId::mine: return "MINE";
    case UiControlId::dock: return "DOCK";
    case UiControlId::recover: return "RECOVER";
    case UiControlId::upgradeEngine: return "UPGRADE engine";
    case UiControlId::upgradeHull: return "UPGRADE hull";
    case UiControlId::shipyardBuy:
      if (index >= 0 && index < static_cast<int>(state.shipyardRows.size()) &&
          !state.shipyardRows[static_cast<std::size_t>(index)].owned)
        return "SHIPYARD BUY " + state.shipyardRows[static_cast<std::size_t>(index)].hullId;
      return {};
    case UiControlId::shipyardSwitch:
      if (index >= 0 && index < static_cast<int>(state.shipyardRows.size()) &&
          state.shipyardRows[static_cast<std::size_t>(index)].owned)
        return "SHIPYARD SWITCH " + state.shipyardRows[static_cast<std::size_t>(index)].instanceId;
      return {};
    case UiControlId::outfitBuy:
    case UiControlId::outfitFit:
      if (index >= 0 && index < static_cast<int>(loadout::kCatalogue.size()))
        return state.inventoryKnown && control == UiControlId::outfitBuy ? operation("BUY " + std::string(loadout::kCatalogue[static_cast<std::size_t>(index)].id)) :
          std::string(control == UiControlId::outfitBuy ? "OUTFIT BUY " : "OUTFIT FIT ") + std::string(loadout::kCatalogue[static_cast<std::size_t>(index)].id);
      return {};
    case UiControlId::outfitRemove:
      if (index >= 0 && index < static_cast<int>(loadout::kCatalogue.size()))
        return "OUTFIT REMOVE " + std::string(loadout::slotName(loadout::kCatalogue[static_cast<std::size_t>(index)].slot));
      return {};
    default: return {};
  }
}

void populateUiDerived(UiState& state, const flight::State& ship) {
  state.quantity = std::clamp(state.quantity, 1, std::max(1, state.cargoCapacity));
  state.scrollOffset = std::clamp(state.scrollOffset, 0, uiMaxScroll(state));
  state.docked = ship.docked;
  state.destroyed = ship.destroyed;
  if (state.statusMessage.size() > 220) state.statusMessage.resize(220);
  if (state.graphicsReport.size() > 220) state.graphicsReport.resize(220);
  if (state.ownedModules.size() > helion::loadout::kCatalogue.size())
    state.ownedModules.resize(helion::loadout::kCatalogue.size());
  if (state.galnet.size() > 32) state.galnet.erase(state.galnet.begin(), state.galnet.end() - 32);
  if (state.shipyardRows.size() > 32) state.shipyardRows.resize(32);
  for (auto& entry : state.galnet) {
    if (entry.id.size() > 64) entry.id.resize(64);
    if (entry.headline.size() > 180) entry.headline.resize(180);
  }
}

} // namespace helion::client
