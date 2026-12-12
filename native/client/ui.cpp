#include "client/ui.h"
#include "shared/industry.h"

#include "shared/loadout.h"
#include "shared/inventory.h"
#include <charconv>
#include <map>
#include <sstream>
#include <iomanip>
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

namespace {
std::string readableToken(std::string_view token) {
  std::string result(token.substr(0, 220));
  for (std::size_t i = 0; i < result.size(); ++i) {
    auto& c = result[i];
    if (c == '_' || c == '=' || (c == '-' && i > 0 && i + 1 < result.size() &&
        std::isalpha(static_cast<unsigned char>(result[i-1])) &&
        std::isalpha(static_cast<unsigned char>(result[i+1])))) c = ' ';
  }
  return result;
}
}

std::string uiScreenTitle(const UiState& state) {
  if (state.screen == UiScreen::outfitting && state.industryPanel) return "INDUSTRY / KEPLER";
  if (state.screen == UiScreen::outfitting && state.inventoryPanel) return "OUTFITTING / STORAGE";
  return uiScreenName(state.screen);
}

std::string uiModuleDisplayName(std::string_view id) {
  const auto* module = loadout::find(id);
  return module ? module->displayName : readableToken(id);
}

std::string uiModuleEffectLabel(std::string_view id) {
  const auto* module = loadout::find(id);
  if (!module) return {};
  const auto number = [](double value) {
    std::ostringstream out; out << std::fixed << std::setprecision(2) << value;
    auto text = out.str();
    while (text.size() > 1 && text.back() == '0') text.pop_back();
    if (text.back() == '.') text.pop_back();
    return text;
  };
  if (module->miningCooldownMultiplier < 1.0) return "MINING RECHARGE x" + number(module->miningCooldownMultiplier);
  if (module->fuelConsumptionMultiplier < 1.0) return "FUEL USE x" + number(module->fuelConsumptionMultiplier);
  if (module->hullBonus > 0) return "MAXIMUM HULL +" + std::to_string(module->hullBonus);
  if (module->weaponDamage > 0) return "RANGE " + number(module->weaponRange) + " M / DAMAGE " +
    std::to_string(module->weaponDamage) + " / RECHARGE " + number(module->weaponCooldown) + " S";
  return "BASELINE";
}

std::string uiSlotDisplayName(std::string_view address) {
  if (address.rfind("hardpoint.", 0) == 0) return "Hardpoint " + std::string(address.substr(10, 8));
  if (address.rfind("optional.", 0) == 0) return "Optional bay " + std::string(address.substr(9, 8));
  if (address == "core.thrusters") return "Core thrusters";
  if (address == "mining") return "Mining bay";
  if (address == "engine") return "Drive";
  if (address == "defense") return "Plating bay";
  if (address == "weapon") return "Weapon hardpoint";
  if (address == "none" || address.empty()) return "No slot";
  return readableToken(address);
}

std::string uiActivityMessage(std::string_view response) {
  // This is a display filter, never a wire parser. Keep raw responses for the
  // terminal/legacy console while excluding snapshots and handshake chatter.
  constexpr std::string_view routine[] = {
    "CONTACT ", "CONTACTS ", "PROFILE ", "CAREER ", "LOADOUT ", "ACTIVE SHIP ",
    "SHIPDEF ", "OWNEDSHIP ", "SHIPYARD ", "FLIGHT ", "FUEL ", "STATE ", "GALNET ",
    "HELION GRAPHICS ", "INFO ", "WELCOME ", "HELLO ", "PROTOCOL ", "TLS VERIFIED /", "TLS verified /", "GRAPHICS ",
    "INVENTORY ", "INDUSTRY ", "MODULE ", "COMBAT STATUS ", "> ", "OK PROTOCOL ", "OK LOGIN", "OK CREATED", "OK INPUT",
    "OK BYE", "OK COMPANION AUTH ", "OK INDUSTRY CAPABILITY "
  };
  for (const auto prefix : routine) if (response.rfind(prefix, 0) == 0) return {};
  if (response.rfind("UNINET / ", 0) == 0) return std::string(response.substr(0, 220));
  if (response.rfind("ERR ", 0) == 0) return "ACTION FAILED / " + readableToken(response.substr(4));
  if (response.rfind("OK ", 0) == 0) response.remove_prefix(3);
  // Label known response fields without changing the actual response or IDs.
  // Opaque asset/job/blueprint identities stay in secondary details and raw logs.
  std::istringstream input{std::string(response.substr(0, 220))};
  std::string token, result;
  while (input >> token) {
    std::string label;
    const auto split = token.find('=');
    if (split == std::string::npos) label = readableToken(token);
    else {
      const auto key = token.substr(0, split), value = token.substr(split + 1);
      if (key == "capability") continue; // Receipt compatibility is diagnostic metadata.
      if (key == "module" || key == "definition") label = uiModuleDisplayName(value);
      else if (key == "slot") label = uiSlotDisplayName(value);
      else if (key == "asset" || key == "job" || key == "blueprint" || key == "instance") label = readableToken(key);
      else if (key == "resource" && industry::itemIndex(value) >= 0)
        label = industry::items()[static_cast<std::size_t>(industry::itemIndex(value))].name;
      else if (key == "credits" || key == "cost" || key == "price" || key == "fee" || key == "unit-price" ||
               key == "total" || key == "earned" || key == "spent") label = readableToken(key) + " " + value + " GSC";
      else label = readableToken(token);
    }
    if (!result.empty()) result += ' ';
    result += label;
  }
  return result.substr(0, 240);
}

std::string uiControlName(UiControlId control) {
  switch (control) {
    case UiControlId::none: return "none";
    case UiControlId::flightDetails: return "flight-details";
    case UiControlId::flightStation: return "flight-station";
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
    case UiControlId::industryToggle: return "industry-toggle";
    case UiControlId::industryTab: return "industry-tab";
    case UiControlId::industryRow: return "industry-row";
    case UiControlId::industryStart: return "industry-start";
    case UiControlId::industryClaim: return "industry-claim";
    case UiControlId::industryCancel: return "industry-cancel";
    case UiControlId::industryBuyOriginal: return "industry-buy-original";
    case UiControlId::industryBuyCopy: return "industry-buy-copy";
    case UiControlId::industryCopy: return "industry-copy";
    case UiControlId::industryResearch: return "industry-research";
    case UiControlId::industryStore: return "industry-store";
    case UiControlId::industryWithdraw: return "industry-withdraw";
    case UiControlId::industryPrevious: return "industry-previous";
    case UiControlId::industryNext: return "industry-next";
    case UiControlId::industryRefresh: return "industry-refresh";
    case UiControlId::extractFerrous: return "extract-ferrous";
    case UiControlId::extractCopper: return "extract-copper";
    case UiControlId::extractSilicate: return "extract-silicate";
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
    case UiControlId::industryToggle: return "INDUSTRY / G";
    case UiControlId::industryTab: return "";
    case UiControlId::industryRow: return "";
    case UiControlId::industryStart: return "START SELECTED RECIPE";
    case UiControlId::industryClaim: return "CLAIM ONCE";
    case UiControlId::industryCancel: return "CANCEL JOB";
    case UiControlId::industryBuyOriginal: return "ORIGINAL / 15000 GSC";
    case UiControlId::industryBuyCopy: return "ONE-RUN COPY / 50 GSC";
    case UiControlId::industryCopy: return "COPY SELECTED ORIGINAL";
    case UiControlId::industryResearch: return "RESEARCH NEXT LEVEL / ENTER";
    case UiControlId::industryStore: return "STORE ALL";
    case UiControlId::industryWithdraw: return "WITHDRAW ONE";
    case UiControlId::industryPrevious: return "PREV ROWS";
    case UiControlId::industryNext: return "NEXT ROWS";
    case UiControlId::industryRefresh: return "REFRESH";
    case UiControlId::extractFerrous: return "1 / FERROUS";
    case UiControlId::extractCopper: return "2 / COPPER";
    case UiControlId::extractSilicate: return "3 / SILICATE";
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
    case UiControlId::dismiss: return "BACK / ESC";
    case UiControlId::help: return "HELP / F9";
    case UiControlId::introDismiss: return "CONTINUE / SKIP INTRO";
    case UiControlId::accountLogin: return "LOG IN";
    case UiControlId::accountCreate: return "CREATE COMMANDER";
    case UiControlId::mine: return "MINE / E";
    case UiControlId::dock: return "DOCK / F";
    case UiControlId::flightDetails: return "DETAILS / H";
    case UiControlId::flightStation: return "STATION / F1";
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
  if (state.screen == UiScreen::outfitting && state.industryPanel) return std::max(0, industryRowCount(state) - kIndustryVisibleRows);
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
      addControl(controls, UiControlId::industryToggle, 615, 480, 325, 28, 0, state.industryAvailable && !state.commandPending && !state.industryLoading);
      if (state.industryPanel) {
        for (int tab = 0; tab < 5; ++tab) addControl(controls, UiControlId::industryTab, 20 + tab * 184, 114, 174, 30, tab, state.authenticated);
        const int last = std::min(industryRowCount(state), state.scrollOffset + kIndustryVisibleRows);
        for (int row = state.scrollOffset; row < last; ++row)
          addControl(controls, UiControlId::industryRow, 20, 170 + (row - state.scrollOffset) * 27, 920, 26, row, state.authenticated);
        const bool ready = active && state.industryKnown && !state.industryLoading && state.industryStation == "KEPLER";
        const auto bp = std::find_if(state.industryView.blueprints.begin(),state.industryView.blueprints.end(),[&](const auto& b){return b.id==state.industryBlueprint;});
        const bool unlocked = bp!=state.industryView.blueprints.end() && !industry::blueprintLocked(state.industryView,bp->id);
        const bool queueRoom = std::none_of(state.industryView.jobs.begin(),state.industryView.jobs.end(),[](const auto& j){return j.phase=="queued";});
        const bool bpSupported = bp!=state.industryView.blueprints.end() && (!bp->researchLevel || state.industryResearchNegotiated);
        if (state.industryTab == 0) {
          bool allowed=ready&&queueRoom;
          if(state.selected>=0&&state.selected<static_cast<int>(industry::recipes().size())) {
            const auto& r=industry::recipes()[static_cast<std::size_t>(state.selected)];
            if(r.product!=industry::Recipe::Product::materials)allowed=allowed&&unlocked&&bpSupported&&(r.product!=industry::Recipe::Product::copy||bp->original)&&(bp->original||bp->runs>0);
          } else allowed=false;
          addControl(controls, UiControlId::industryStart, 20, 418, 300, 30, 0, allowed);
        }
        if (state.industryTab == 1) {
          addControl(controls, UiControlId::industryBuyOriginal, 20, 418, 290, 30, 0, ready);
          addControl(controls, UiControlId::industryBuyCopy, 325, 418, 290, 30, 0, ready);
          addControl(controls, UiControlId::industryCopy, 630, 418, 310, 30, 0, ready&&queueRoom&&unlocked&&bpSupported&&bp->original);
        }
        if (state.industryTab == 2) {
          const auto job=std::find_if(state.industryView.jobs.begin(),state.industryView.jobs.end(),[&](const auto& j){return j.id==state.industryJob;});
          const bool selected=job!=state.industryView.jobs.end();
          const bool supported=selected&&((job->researchLevel==0&&job->nextLevel==0)||state.industryResearchNegotiated);
          addControl(controls, UiControlId::industryClaim, 20, 418, 250, 30, 0, ready&&supported&&job->phase=="ready");
          addControl(controls, UiControlId::industryCancel, 290, 418, 250, 30, 0, ready&&supported&&(job->phase=="queued"||job->phase=="active"));
        }
        if (state.industryTab == 3) {
          addControl(controls, UiControlId::industryStore, 20, 418, 250, 30, 0, active && state.industryKnown && !state.industryLoading);
          addControl(controls, UiControlId::industryWithdraw, 290, 418, 250, 30, 0, active && state.industryKnown && !state.industryLoading);
        }
        if (state.industryTab == 4) addControl(controls, UiControlId::industryResearch,20,418,450,30,0,industryResearchBlockedReason(state).empty());
        addControl(controls, UiControlId::industryPrevious, 20, 480, 170, 28, 0, state.scrollOffset > 0);
        addControl(controls, UiControlId::industryNext, 205, 480, 170, 28, 0, state.scrollOffset < uiMaxScroll(state));
        addControl(controls, UiControlId::industryRefresh, 390, 480, 200, 28, 0, !state.commandPending && !state.industryLoading);
        break;
      }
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
      // Only the core renderer/UiInput consume these graphical controls.
      // Legacy retains its separate console, geometry and event routing.
      if (state.authenticated) {
        const bool flying = !state.docked && !state.destroyed && !state.commandPending;
        addControl(controls, UiControlId::mine, 20, 530, 110, 26, 0, flying);
        addControl(controls, UiControlId::dock, 140, 530, 110, 26, 0, flying);
        addControl(controls, UiControlId::target, 260, 530, 110, 26, 0, !state.destroyed);
        addControl(controls, UiControlId::fire, 380, 530, 110, 26, 0, flying);
        addControl(controls, UiControlId::flightDetails, 500, 530, 150, 26, 0, true);
        if (state.docked && !state.destroyed) {
          addControl(controls, UiControlId::flightStation, 660, 530, 135, 26, 0, true);
          addControl(controls, UiControlId::stationOutfitting, 805, 530, 135, 26, 0, true);
          addControl(controls, UiControlId::stationLaunch, 800, 562, 140, 26, 0, active);
        }
        if (state.destroyed)
          addControl(controls, UiControlId::recover, 800, 562, 140, 26, 0, !state.commandPending);
        if (state.industryAvailable) {
          addControl(controls, UiControlId::extractFerrous, 20, 562, 150, 26, 0, flying);
          addControl(controls, UiControlId::extractCopper, 180, 562, 150, 26, 0, flying);
          addControl(controls, UiControlId::extractSilicate, 340, 562, 150, 26, 0, flying);
        }
      }
      break;
    case UiScreen::help:
      addControl(controls, UiControlId::introDismiss, 24, 470, 340, 34, 0, state.authenticated && !state.commandPending);
      break;
    case UiScreen::completion:
      addControl(controls, UiControlId::dismiss, 24, 440, 420, 34, 0, state.authenticated);
      break;
  }
  const bool industryOpen = state.screen == UiScreen::outfitting && state.industryAvailable;
  if (!industryOpen && state.authenticated && state.screen != UiScreen::account && state.screen != UiScreen::help && state.screen != UiScreen::flight)
    addControl(controls, UiControlId::help, 640, 480, 130, 28, -1, true);
  if (!industryOpen && state.authenticated && state.screen != UiScreen::account && state.screen != UiScreen::flight && state.screen != UiScreen::completion)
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

int industryRowCount(const UiState& s) {
  return s.industryTab == 0 ? static_cast<int>(industry::recipes().size()) : (s.industryTab == 1 || s.industryTab == 4) ? static_cast<int>(s.industryView.blueprints.size()) : s.industryTab == 2 ? static_cast<int>(s.industryView.jobs.size()) : static_cast<int>(industry::kItemCount);
}
std::string industryResearchBlockedReason(const UiState& s) {
  if(!s.industryResearchAvailable)return "SERVER DOES NOT SUPPORT G4 RESEARCH";
  if(!s.industryResearchNegotiated)return "G4 CAPABILITY NOT YET CONFIRMED";
  if(!s.authenticated)return "SIGN IN TO RESEARCH";
  if(!s.connected||s.destroyed)return "RESTORE THE SHIP CONNECTION BEFORE RESEARCH";
  if(!s.docked || s.industryStation!="KEPLER")return "DOCK AT KEPLER TO RESEARCH";
  if(s.commandPending)return "WAIT / COMMAND IN PROGRESS";
  if(s.industryLoading || !s.industryKnown)return "WAIT / INDUSTRY SNAPSHOT LOADING";
  const auto b=std::find_if(s.industryView.blueprints.begin(),s.industryView.blueprints.end(),[&](const auto& x){return x.id==s.industryBlueprint;});
  if(b==s.industryView.blueprints.end())return "SELECT AN OWNED PULSE LASER ORIGINAL";
  if(!b->original)return "COPIES CANNOT BE RESEARCHED OR COPIED";
  if(industry::blueprintLocked(s.industryView,b->id))return "ORIGINAL LOCKED / CLAIM OR CANCEL ITS CONFLICTING JOB";
  if(b->researchLevel>=industry::kMaxResearchLevel)return "MAXIMUM TIME RESEARCH LEVEL THREE";
  if(std::any_of(s.industryView.jobs.begin(),s.industryView.jobs.end(),[](const auto& j){return j.phase=="queued";}))return "QUEUE FULL / ONE ACTIVE + ONE QUEUED";
  if(s.industryCredits<industry::researchFee(b->researchLevel+1))return "INSUFFICIENT GSC FOR THE NEXT UPGRADE";
  return {};
}
std::string industryRowLabel(const UiState& s, int row) {
  if (row < 0 || row >= industryRowCount(s)) return {};
  const auto n = static_cast<std::size_t>(row);
  if (s.industryTab == 0) { const auto& r = industry::recipes()[n];auto duration=r.durationMs;for(const auto& b:s.industryView.blueprints)if(b.id==s.industryBlueprint&&r.product==industry::Recipe::Product::laser)duration=industry::assemblyDurationMs(duration,b.researchLevel);return readableToken(r.id) + " / " + std::to_string(r.fee) + " GSC / " + std::to_string(duration / 1000) + " S"; }
  if (s.industryTab == 1 || s.industryTab == 4) { const auto& b = s.industryView.blueprints[n]; return b.id.substr(b.id.size() > 18 ? b.id.size() - 18 : 0) + (b.original ? " / ORIGINAL / REUSABLE" : " / COPY / RUNS " + std::to_string(b.runs)) + " / TIME L" + std::to_string(b.researchLevel) + (industry::blueprintLocked(s.industryView,b.id)?" / LOCKED":""); }
  if (s.industryTab == 2) { const auto& j = s.industryView.jobs[n]; return j.id.substr(j.id.size() > 14 ? j.id.size() - 14 : 0) + " / " + readableToken(j.recipe) + " / " + j.phase + " / " + std::to_string((j.remainingMs + 999) / 1000) + " S"; }
  auto c = s.industryView.cargo.find(s.activeShipInstance), st = s.industryView.stations.find(s.industryStation);
  return std::string(industry::items()[n].name) + " / CARGO " + std::to_string(c == s.industryView.cargo.end() ? 0 : c->second[n]) + " / STORAGE " + std::to_string(st == s.industryView.stations.end() ? 0 : st->second[n]);
}
bool readIndustryLine(UiState& s, std::string_view line) {
  std::istringstream input{std::string(line)}; std::string tag, kind, token; input >> tag >> kind;
  if (tag != "INDUSTRY") return false;
  std::map<std::string,std::string> f;
  while (input >> token) { auto p = token.find('='); if (p == std::string::npos || !f.emplace(token.substr(0,p),token.substr(p+1)).second) return false; }
  auto number = [&](const char* key, std::uint64_t max, std::uint64_t& value) {
    auto i = f.find(key); if (i == f.end() || i->second.empty()) return false;
    auto r = std::from_chars(i->second.data(),i->second.data()+i->second.size(),value);
    return r.ec == std::errc{} && r.ptr == i->second.data()+i->second.size() && value <= max && std::to_string(value) == i->second;
  };
  if (kind == "META") {
    std::uint64_t offset=0,total=0,next=0;
    if (!number("offset",128,offset) || !number("total",128,total) || offset > total || !f.count("station") || !f.count("next-page")) return false;
    if (f["next-page"] != "end" && (!number("next-page",128,next) || next <= offset || next > total)) return false;
    if (f["station"] != "none" && f["station"] != "KEPLER" && f["station"] != "CINDER") return false;
    if (offset == 0) { s.industryPendingView = {}; s.industryLoading = true; }
    s.industryOffset=static_cast<int>(offset);s.industryNext=f["next-page"]=="end"?-1:static_cast<int>(next);s.industryStation=f["station"];return true;
  }
  if (kind == "END") { if (!f.empty() || !s.industryLoading) return false; if (s.industryNext < 0) { s.industryView=std::move(s.industryPendingView);s.industryLoading=false;s.industryKnown=true; } return true; }
  if (!s.industryLoading) return false;
  const auto bounded = [&](const char* key) { return f.count(key) && !f[key].empty() && f[key].size() < 128; };
  if (kind == "MATERIAL") {
    auto index=industry::itemIndex(f["id"]);std::uint64_t carried=0,stored=0;
    if(index<0||!number("cargo",512,carried)||!number("stored",10000,stored))return false;
    s.industryPendingView.cargo[s.activeShipInstance][static_cast<std::size_t>(index)]=static_cast<int>(carried);
    s.industryPendingView.stations[s.industryStation][static_cast<std::size_t>(index)]=static_cast<int>(stored);return true;
  }
  if (kind == "BLUEPRINT") {
    std::uint64_t original=0,runs=0,revision=0;
    if (!bounded("id")||!bounded("origin")||!number("original",1,original)||!number("runs",1,runs)||!number("revision",1,revision)||revision!=1||s.industryPendingView.blueprints.size()>=industry::kBlueprintLimit)return false;
    if(std::any_of(s.industryPendingView.blueprints.begin(),s.industryPendingView.blueprints.end(),[&](const auto& b){return b.id==f["id"];}))return false;
    industry::Blueprint b;b.id=f["id"];b.original=original==1;b.runs=static_cast<int>(runs);b.revision=1;b.origin=f["origin"];
    if(f.count("level")) {
      std::uint64_t level=0,policy=0,locked=0;
      if(!number("level",3,level)||!number("policy",1,policy)||policy!=1||!number("locked",1,locked)||!bounded("source-original")||!bounded("acquired-event")||!f.count("research-events"))return false;
      b.researchLevel=static_cast<int>(level);b.policyRevision=static_cast<int>(policy);b.sourceOriginal=f["source-original"]=="none"?"":f["source-original"];b.acquiredEvent=f["acquired-event"];
      std::istringstream events(f["research-events"]);std::string event;
      for(std::size_t n=0;n<3;++n){if(!std::getline(events,event,',')||event.empty()||event.size()>=128)return false;b.researchEvents[n]=event=="-"?"":event;}
      if(std::getline(events,event,',')||f["research-events"].back()==',')return false;
    } else if(s.industryResearchNegotiated)return false;
    s.industryPendingView.blueprints.push_back(std::move(b));return true;
  }
  if (kind == "JOB") {
    std::uint64_t revision=0,remaining=0;
    if(!bounded("id")||!bounded("recipe")||!bounded("phase")||!bounded("blueprint")||!bounded("output")||!number("revision",1,revision)||revision!=1||!number("remaining-ms",2400000,remaining)||s.industryPendingView.jobs.size()>=industry::kJobLimit)return false;
    if (f["phase"]!="queued"&&f["phase"]!="active"&&f["phase"]!="ready"&&f["phase"]!="claimed"&&f["phase"]!="cancelled")return false;
    if(std::any_of(s.industryPendingView.jobs.begin(),s.industryPendingView.jobs.end(),[&](const auto& j){return j.id==f["id"];}))return false;
    industry::Job j;j.id=f["id"];j.recipe=f["recipe"];j.phase=f["phase"];j.remainingMs=static_cast<std::int64_t>(remaining);j.blueprint=f["blueprint"]=="none"?"":f["blueprint"];j.output=f["output"]=="none"?"":f["output"];
    try {
      const auto& r=industry::recipe(j.recipe);j.durationMs=r.durationMs;j.fee=r.fee;
      if(f.count("level")) {
        std::uint64_t level=0,expected=0,next=0,policy=0,fee=0,duration=0;
        if(!number("level",3,level)||!number("expected-level",3,expected)||!number("next-level",3,next)||!number("policy",1,policy)||policy!=1||!number("fee",1000,fee)||!number("duration-ms",2400000,duration)||duration==0||!bounded("source-original")||!bounded("acquired-event"))return false;
        j.researchLevel=static_cast<int>(level);j.expectedLevel=static_cast<int>(expected);j.nextLevel=static_cast<int>(next);j.policyRevision=static_cast<int>(policy);j.fee=static_cast<int>(fee);j.durationMs=static_cast<std::int64_t>(duration);j.sourceOriginal=f["source-original"]=="none"?"":f["source-original"];j.blueprintAcquiredEvent=f["acquired-event"];
        if(r.product==industry::Recipe::Product::research){if(next!=expected+1||next==0||level!=expected||j.durationMs!=industry::researchDurationMs(j.nextLevel)||j.fee!=industry::researchFee(j.nextLevel))return false;}
        else if(expected||next||j.fee!=r.fee||j.durationMs!=(r.product==industry::Recipe::Product::laser?industry::assemblyDurationMs(r.durationMs,j.researchLevel):r.durationMs))return false;
      } else if(s.industryResearchNegotiated||r.product==industry::Recipe::Product::research)return false;
      if(remaining>static_cast<std::uint64_t>(j.durationMs))return false;
    } catch (...) {return false;}
    s.industryPendingView.jobs.push_back(std::move(j));return true;
  }
  return false;
}

std::string uiCommandFor(UiControlId control, int index, const UiState& state) {
  const auto operation = [&](std::string action) { return "INVENTORY " + std::to_string(state.inventorySequence) + " " + action; };
  const char* resources[] = {"ore", "food", "parts"};
  switch (control) {
    case UiControlId::extractFerrous: return operation("EXTRACT ferrous-ore");
    case UiControlId::extractCopper: return operation("EXTRACT copper-ore");
    case UiControlId::extractSilicate: return operation("EXTRACT silicate-ore");
    case UiControlId::industryBuyOriginal: return operation("BLUEPRINT ORIGINAL");
    case UiControlId::industryBuyCopy: return operation("BLUEPRINT COPY");
    case UiControlId::industryCopy: return state.industryBlueprint.empty() ? "" : operation("START copy-pulse-laser " + state.industryBlueprint);
    case UiControlId::industryResearch:
      if(!industryResearchBlockedReason(state).empty())return {};
      for(const auto& b:state.industryView.blueprints)if(b.id==state.industryBlueprint)return operation("RESEARCH "+b.id+" "+std::to_string(b.researchLevel)+" "+std::to_string(b.researchLevel+1));
      return {};
    case UiControlId::industryClaim: return state.industryJob.empty() ? "" : operation("CLAIM " + state.industryJob);
    case UiControlId::industryCancel: return state.industryJob.empty() ? "" : operation("CANCEL " + state.industryJob);
    case UiControlId::industryRefresh: return "INDUSTRY LIST 0";
    case UiControlId::industryStart:
      if (state.selected >= 0 && state.selected < static_cast<int>(industry::recipes().size())) {
        const auto& r = industry::recipes()[static_cast<std::size_t>(state.selected)];
        return operation("START " + std::string(r.id) + (r.product == industry::Recipe::Product::materials ? "" : " " + state.industryBlueprint));
      } return {};
    case UiControlId::industryStore: case UiControlId::industryWithdraw:
      if (state.selected >= 0 && state.selected < static_cast<int>(industry::kItemCount))
        return operation(std::string(control == UiControlId::industryStore ? "STORE_MATERIAL " : "WITHDRAW_MATERIAL ") + industry::items()[static_cast<std::size_t>(state.selected)].id + (control == UiControlId::industryStore ? " ALL" : " 1"));
      return {};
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
