#include "client/cockpit.h"
#include "shared/industry.h"

#include "shared/organizations.h"
#include "shared/loadout.h"
#include "shared/ships.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace helion::client {
namespace {
constexpr FontColor white{0.83f, 0.89f, 0.90f, 1.0f};
constexpr FontColor muted{0.42f, 0.57f, 0.61f, 1.0f};
constexpr FontColor teal{0.25f, 0.88f, 0.76f, 1.0f};
constexpr FontColor amber{1.0f, 0.67f, 0.29f, 1.0f};
constexpr FontColor red{1.0f, 0.24f, 0.24f, 1.0f};

void appendLine(CockpitTextBatch& batch, const HudLayout& layout, float x, float y,
                float scale, FontColor color, std::string_view value, float width,
                std::size_t maxCharacters = 160) {
  if (batch.vertices.size() >= kMaxTextVertices) return;
  const auto normalized = normalizeText(value, maxCharacters);
  auto vertices = buildTextVertices(normalized, layout.originX + x * layout.scale,
    layout.originY + y * layout.scale, scale * layout.scale, color, maxCharacters, width * layout.scale);
  const std::size_t available = kMaxTextVertices - batch.vertices.size();
  if (vertices.size() > available) vertices.resize(available - available % 6);
  batch.vertices.insert(batch.vertices.end(), vertices.begin(), vertices.end());
  batch.glyphs += vertices.size() / 6;
}

void appendUiLine(CockpitTextBatch& batch, const HudLayout& layout, float y,
                 bool selected, std::string_view value, FontColor color = white,
                 float width = 900) {
  appendLine(batch, layout, 34, y, 1.35f, selected ? amber : color,
    std::string(selected ? "> " : "  ") + std::string(value), width, 150);
}

std::string boundedResult(std::string value, std::size_t limit) {
  constexpr std::string_view suffix = " / H DETAILS";
  if (value.size() <= limit) return value;
  std::size_t count = limit - suffix.size();
  const auto space = value.rfind(' ', count);
  if (space != std::string::npos && space > 0) count = space;
  value.resize(count);
  return value + std::string(suffix);
}

bool ownsModule(const UiState& state, std::string_view id) {
  return std::find(state.ownedModules.begin(), state.ownedModules.end(), id) != state.ownedModules.end();
}

bool fittedModule(const UiState& state, helion::loadout::Slot slot, std::string_view id) {
  return state.fittedModules[helion::loadout::slotIndex(slot)] == id;
}

std::string shipyardHardpoints(std::string_view hullId) {
  const auto* hull = ships::find(hullId);
  if (!hull || hull->hardpoints.empty()) return "HARDPOINTS NONE";
  std::array<int, 4> counts{};
  for (const auto& hardpoint : hull->hardpoints)
    ++counts[static_cast<std::size_t>(hardpoint.size) - 1];
  std::string result = "HARDPOINTS";
  for (std::size_t i = 0; i < counts.size(); ++i)
    if (counts[i]) result += " " + std::to_string(counts[i]) + "xS" + std::to_string(i + 1);
  return result;
}

std::string oneDecimal(double value) {
  std::ostringstream stream;
  stream << std::fixed << std::setprecision(1) << value;
  return stream.str();
}

void buildUiScreenText(CockpitTextBatch& batch, const HudLayout& layout,
                       const PresentationSnapshot& snapshot) {
  const auto& ui = snapshot.ui;
  appendLine(batch, layout, 24, 18, 2.0f, white, "HELION / " + uiScreenTitle(ui), 900, 80);
  const bool connectionDetails = ui.screen == UiScreen::account || ui.screen == UiScreen::graphics || ui.screen == UiScreen::error;
  appendLine(batch, layout, 24, 44, 1.15f, muted,
    connectionDetails ? ui.connectionStatus : !snapshot.connected ? "LINK OFFLINE" :
    snapshot.authenticated ? "LINK ONLINE / AUTHENTICATED" : "LINK ONLINE / SIGN IN", 900, 100);
  appendLine(batch, layout, 24, 76, 1.05f, teal,
    "F1 STATION  F2 PROFILE  F3 OPTIONS  F4 MARKET  F5 MISSION  F6 OUTFIT  F7 UNINET  F8 GRAPHICS  ESC BACK", 900, 150);

  if (ui.screen == UiScreen::account) {
    appendUiLine(batch, layout, 114, false, "WELCOME TO KEPLER / SECURE COMMANDER ACCESS", teal);
    appendUiLine(batch, layout, 158, false, "ACCOUNT / " + ui.accountName);
    appendUiLine(batch, layout, 208, false, "PASSWORD / " + ui.passwordMask);
    appendUiLine(batch, layout, 258, false, "DISPLAY NAME / " + ui.accountDisplay);
    appendUiLine(batch, layout, 296, false, "PASSWORD: 12-128 CHARACTERS / NEVER SHOWN OR LOGGED", muted);
    appendUiLine(batch, layout, 392, false, "TAB CHANGE FIELD / ENTER LOGIN / SHIFT+ENTER CREATE", muted);
    appendUiLine(batch, layout, 426, false, "NEW PILOT? CREATE A COMMANDER TO BEGIN YOUR KEPLER CAREER.", teal);
  } else if (ui.screen == UiScreen::station) {
    const int selected = std::clamp(ui.selected, 0, 10);
    const std::array<std::string_view, 11> items = {"MARKET / BUY OR SELL", "CAREER / KEPLER", "OUTFITTING / MODULES",
      "SHIPYARD / HULLS AND OWNED FLEET", "PROFILE / REPUTATION", "UNINET / NEWS", "OPTIONS / CONTROLS", "GRAPHICS / DIAGNOSTICS",
      "LAUNCH INTO KEPLER", "REPAIR SHIP", "REFUEL SHIP"};
    appendUiLine(batch, layout, 124, false, snapshot.stationContext + " / DOCKED SERVICES", teal);
    appendUiLine(batch, layout, 150, false, std::to_string(snapshot.credits) + " GSC / HULL " +
      std::to_string(snapshot.player.hull) + "/" + std::to_string(snapshot.player.maxHull) + " / FUEL " +
      std::to_string(static_cast<int>(std::ceil(snapshot.player.fuel))) + "/" +
      std::to_string(static_cast<int>(std::ceil(snapshot.player.maxFuel))));
    for (std::size_t i = 0; i < items.size(); ++i)
      appendUiLine(batch, layout, 184 + static_cast<float>(i) * 25, selected == static_cast<int>(i), items[i]);
    appendUiLine(batch, layout, 478, false, "UP/DOWN SELECT  ENTER CONFIRM  ESC BACK", muted);
  } else if (ui.screen == UiScreen::market) {
    const int station = std::clamp(snapshot.player.station, 0, static_cast<int>(flight::kStations.size()) - 1);
    const auto& prices = flight::kStations[static_cast<std::size_t>(station)];
    appendUiLine(batch, layout, 124, false, snapshot.stationContext + " / PRICES IN GSC / SERVER-VALIDATED", teal);
    appendUiLine(batch, layout, 154, false, "GSC " + std::to_string(snapshot.credits) + " / HOLD " +
      std::to_string(ui.inventoryKnown ? ui.cargoUsed : flight::cargoUsed(snapshot.player)) + "/" + std::to_string(ui.cargoCapacity));
    const std::array<std::string, 3> rows = {"FOOD / BUY " + std::to_string(prices.foodBuy) + " / SELL " +
      std::to_string(prices.foodSell) + " / OWNED " + std::to_string(snapshot.player.food),
      "PARTS / BUY " + std::to_string(prices.partsBuy) + " / SELL " + std::to_string(prices.partsSell) +
      " / OWNED " + std::to_string(snapshot.player.parts),
      "ORE / SELL " + std::to_string(prices.oreSell) + " / OWNED " + std::to_string(snapshot.player.cargo)};
    for (std::size_t i = 0; i < rows.size(); ++i)
      appendUiLine(batch, layout, 204 + static_cast<float>(i) * 36, static_cast<int>(i) == ui.selected, rows[i]);
    appendUiLine(batch, layout, 330, false, "QTY " + std::to_string(ui.quantity), muted, 350);
    appendUiLine(batch, layout, 370, false, "DOCKING RETAINS ORE / SELECT ORE AND SELL QUANTITY OR ALL", muted);
    appendUiLine(batch, layout, 398, false, ui.inventoryKnown ? "SERVER VALIDATES STOCK, MARKET BUDGET AND ONCE-ONLY PAYMENT" :
      "G2 SERVER REQUIRED FOR EXPLICIT ORE SALES / STORAGE", muted);
  } else if (ui.screen == UiScreen::mission) {
    const int choice = std::clamp(ui.missionSelected, 0, 2);
    const int stage = choice == 0 ? ui.missionStage : choice == 1 ? ui.career.supply : ui.career.response;
    const bool unlocked = choice == 0 || (ui.missionStage == 2 && (choice == 1 || ui.career.supply == 2));
    const char* titles[] = {"FIRST ORE", "KEPLER SUPPLY", "RED WAKE RESPONSE"};
    for (int i = 0; i < 3; ++i) appendLine(batch, layout, 30 + i * 310, 128, 1.35f,
      i == choice ? amber : white, titles[i], 280);
    appendUiLine(batch, layout, 178, false, std::string("STATUS / ") +
      (!unlocked ? "LOCKED / COMPLETE PREVIOUS CONTRACT" : stage == 0 ? "AVAILABLE" : stage == 1 ? "ACCEPTED" : "COMPLETED / PAID"), teal);
    appendUiLine(batch, layout, 210, false, choice == 0 ? "ISSUER / ORION EXTRACTION GROUP" : "ISSUER / KEPLER AUTHORITY");
    appendUiLine(batch, layout, 238, false, "JURISDICTION / KEPLER AUTHORITY");
    appendUiLine(batch, layout, 270, false, choice == 0 ? "ACCEPT / MINE / DOCK AT KEPLER / SELL ORE / TURN IN" :
      choice == 1 ? "BUY 2 PARTS AT CINDER (650, 0) / DELIVER TO KEPLER (0, 0)" :
      "FIT PULSE LASER / LAUNCH / DEFEAT A RED WAKE RAIDER");
    appendUiLine(batch, layout, 300, false, choice == 0 ? "REWARD / 250 GSC / 25 XP / ORION +10 / KEPLER +5" :
      choice == 1 ? "REWARD / 250 GSC / 30 XP / KEPLER +10 / CONSUMES 2 PARTS" :
      "KILL REWARD / 100 GSC / 25 XP / 1 SALVAGE / KEPLER +5 / RED WAKE -10");
    appendUiLine(batch, layout, 334, false, choice == 0 ?
      std::string("ORE MINED / ") + (ui.missionOreMined ? "YES" : "NO") + " / DELIVERY " + (ui.oreDelivered ? "RECORDED" : "SELL AT KEPLER") :
      choice == 1 ? "CINDER PURCHASES / " + std::to_string(ui.career.purchased) + "/2 / PARTS IN HOLD " + std::to_string(snapshot.player.parts) :
      "PULSE LASER / 650 GSC / RANGE 240 / DAMAGE 25 / RECHARGE 1 SECOND");
    appendUiLine(batch, layout, 370, false, "UP/DOWN OR CLICK CONTRACT / ENTER ACCEPT OR TURN IN", muted);
  } else if (ui.screen == UiScreen::outfitting && ui.industryPanel) {
    const char* tabs[] = {"1 RECIPES","2 BLUEPRINTS","3 JOBS","4 MATERIALS","5 RESEARCH"};
    for (int n = 0; n < 5; ++n) appendLine(batch,layout,30+n*184,130,1.4f,n == ui.industryTab ? teal : muted,tabs[n],164);
    appendUiLine(batch,layout,158,false,"KEPLER INDUSTRY / " + std::string(ui.industryLoading ? "LOADING" : "SERVER-VALIDATED") + " / ONE ACTIVE + ONE QUEUED",muted);
    const int last = std::min(industryRowCount(ui),ui.scrollOffset+kIndustryVisibleRows);
    for (int row = ui.scrollOffset; row < last; ++row) appendUiLine(batch,layout,182+(row-ui.scrollOffset)*27,ui.selected == row,industryRowLabel(ui,row));
    const auto shortId = [](const std::string& id) { return id.empty() ? std::string("SELECT OWN BLUEPRINT") : id.substr(id.size() > 24 ? id.size()-24 : 0); };
    const auto selectedBlueprint=std::find_if(ui.industryView.blueprints.begin(),ui.industryView.blueprints.end(),[&](const auto& b){return b.id==ui.industryBlueprint;});
    if (ui.industryTab == 0 && ui.selected >= 0 && ui.selected < static_cast<int>(industry::recipes().size())) {
      const auto& r = industry::recipes()[static_cast<std::size_t>(ui.selected)];
      std::vector<std::string> inputs;
      for (std::size_t n = 0; n < industry::kItemCount; ++n) if (r.inputs[n]) inputs.push_back(std::to_string(r.inputs[n]) + " " + industry::items()[n].name);
      for (int row = 0; row < 2; ++row) {
        std::string line = row == 0 ? "INPUT / " : "        ";
        for (std::size_t n = static_cast<std::size_t>(row * 3); n < std::min(inputs.size(), static_cast<std::size_t>(row * 3 + 3)); ++n) line += inputs[n] + "  ";
        appendLine(batch,layout,30,340+row*19,1.15f,muted,line,900);
      }
      std::string output = r.product == industry::Recipe::Product::laser ? "1 PULSE LASER" : r.product == industry::Recipe::Product::copy ? "1 SINGLE-RUN BLUEPRINT" : "";
      for (std::size_t n = 0; n < industry::kItemCount; ++n) if (r.outputs[n]) output += std::to_string(r.outputs[n]) + " " + industry::items()[n].name;
      appendLine(batch,layout,30,378,1.15f,teal,"OUTPUT / " + output,900);
    }
    if (ui.industryTab == 3) appendLine(batch,layout,30,355,1.2f,teal,"VEINS / FERROUS -240,-160 / COPPER -280,-80 / SILICATE -280,0",900);
    if (ui.industryTab == 1) {
      appendLine(batch,layout,30,347,1.15f,muted,"VENDOR ORIGINAL 15000 GSC / LEVEL-ZERO COPY 50 GSC / COPY JOB 50 GSC, 60 S",900);
      if(selectedBlueprint!=ui.industryView.blueprints.end()) {
        appendLine(batch,layout,30,368,1.15f,teal,"TIME LEVEL "+std::to_string(selectedBlueprint->researchLevel)+" / ASSEMBLY "+std::to_string(industry::assemblyDurationMs(720000,selectedBlueprint->researchLevel)/1000)+" S / "+(industry::blueprintLocked(ui.industryView,selectedBlueprint->id)?"LOCKED BY JOB":"AVAILABLE"),900);
      }
    }
    if (ui.industryTab == 2) {
      const auto j=std::find_if(ui.industryView.jobs.begin(),ui.industryView.jobs.end(),[&](const auto& job){return job.id==ui.industryJob;});
      if(j!=ui.industryView.jobs.end()) {
        appendLine(batch,layout,30,347,1.15f,teal,"PINNED / TIME LEVEL "+std::to_string(j->researchLevel)+" / "+std::to_string(j->durationMs/1000)+" PRODUCTIVE S / FEE "+std::to_string(j->fee)+" GSC",900);
        const bool research=j->nextLevel>0;
        const std::string status=j->phase=="ready"?(research?"READY / CLAIM UPGRADE ONCE / ORIGINAL REMAINS LOCKED":"READY / CLAIM OUTPUT ONCE / NO CANCEL REFUND"):
          j->phase=="queued"?"QUEUED / CANCEL RELEASES RESERVATIONS AND REFUNDS RESERVED FEE":
          j->phase=="active"?(research?"ACTIVE / CANCEL FORFEITS FEE / NO LEVEL GAIN":"ACTIVE / CANCEL FORFEITS CONSUMED INPUTS, FEE AND RUN"):
          j->phase=="claimed"?"CLAIMED / NO SECOND DELIVERY OR UPGRADE":"CANCELLED / NO OUTPUT OR UPGRADE";
        appendLine(batch,layout,30,369,1.1f,muted,status,900);
      } else appendLine(batch,layout,30,355,1.2f,muted,"SELECT A JOB / CLAIM READY WORK / CANCEL QUEUED OR ACTIVE WORK",900);
    }
    if(ui.industryTab==4) {
      if(selectedBlueprint!=ui.industryView.blueprints.end()) {
        const auto& b=*selectedBlueprint;
        appendLine(batch,layout,30,340,1.15f,teal,"CURRENT / TIME LEVEL "+std::to_string(b.researchLevel)+" / TOTAL REDUCTION "+std::to_string(b.researchLevel*5)+"% / ASSEMBLY "+std::to_string(industry::assemblyDurationMs(720000,b.researchLevel)/1000)+" S",900);
        if(b.researchLevel<industry::kMaxResearchLevel) {
          const auto next=b.researchLevel+1;
          appendLine(batch,layout,30,361,1.15f,white,"NEXT / LEVEL "+std::to_string(next)+" / "+std::to_string(industry::researchFee(next))+" GSC / "+std::to_string(industry::researchDurationMs(next)/60000)+" PRODUCTIVE MIN / ASSEMBLY "+std::to_string(industry::assemblyDurationMs(720000,next)/1000)+" S",900);
        } else appendLine(batch,layout,30,361,1.15f,white,"LEVEL THREE CAP / NO FURTHER UPGRADE",900);
      }
      const auto reason=industryResearchBlockedReason(ui);
      appendLine(batch,layout,30,386,1.1f,reason.empty()?teal:amber,reason.empty()?"READY / ORIGINAL LOCKED UNTIL CLAIM OR CANCELLATION":reason,900);
      appendLine(batch,layout,30,461,1.0f,muted,"BLUEPRINT / "+shortId(ui.industryBlueprint)+" / COPIES KEEP THEIR ACCEPTED LEVEL FOREVER",900);
    } else {
      appendUiLine(batch,layout,397,false,"BLUEPRINT / " + shortId(ui.industryBlueprint),muted);
      appendUiLine(batch,layout,463,false,"SERVER DOWNTIME PAUSES WORK / FEES CONSUMED AT START / CLAIM ONCE",muted);
    }
  } else if (ui.screen == UiScreen::outfitting && ui.inventoryPanel) {
    const char* resources[] = {"ORE", "FOOD", "PARTS"};
    for (int r = 0; r < 3; ++r)
      appendUiLine(batch, layout, 138 + r * 29, ui.selected == r, std::string(resources[r]) + " / CARGO " +
        std::to_string(ui.cargoResources[r]) + " / " + ui.inventoryStation + " STORAGE " + std::to_string(ui.stationResources[r]), teal);
    appendUiLine(batch, layout, 219, false, "EQUIPMENT / INDIVIDUAL ASSETS / 1 CARGO UNIT WHEN CARRIED", muted);
    for (std::size_t n = 0; n < ui.inventoryAssets.size(); ++n) {
      const auto& a = ui.inventoryAssets[n];
      const auto shortId = a.id.size() <= 12 ? a.id : ".." + a.id.substr(a.id.size() - 10);
      std::string location = a.location == "station" ? a.station + " STORAGE" :
        a.ship == ui.activeShipInstance ? a.location : "OTHER SHIP / " + a.location;
      if (a.location == "fit") location = (a.ship == ui.activeShipInstance ? "" : "OTHER SHIP / ") +
        uiSlotDisplayName(a.slot) + (a.effective ? " ACTIVE" : " STANDBY");
      appendUiLine(batch, layout, 238 + n * 23, ui.selected == static_cast<int>(n) + 3,
        shortId + " / " + uiModuleDisplayName(a.definition) + " / " + location);
    }
    appendUiLine(batch, layout, 463, false, "TARGET / " + uiSlotDisplayName(uiInventoryAddress(ui)), muted, 400);
    appendLine(batch, layout, 720, 463, 1.35f, muted, "QTY " + std::to_string(ui.quantity), 105);
  } else if (ui.screen == UiScreen::outfitting) {
    appendUiLine(batch, layout, 124, false, "MODULE CATALOGUE / OWNERSHIP AND FITTING ARE SERVER-VALIDATED", teal);
    const std::size_t maxRows = std::min<std::size_t>(7, helion::loadout::kCatalogue.size());
    for (std::size_t i = 0; i < maxRows; ++i) {
      const auto& module = helion::loadout::kCatalogue[i];
      const bool owned = ownsModule(ui, module.id);
      const bool fitted = fittedModule(ui, module.slot, module.id);
      const char* slotLabel = module.slotType == loadout::SlotType::weaponHardpoint ? "HARDPOINT" :
        module.slotType == loadout::SlotType::coreInternal ? "CORE" :
        module.slotType == loadout::SlotType::optionalInternal ? "OPTIONAL" : "UTILITY";
      const std::string row = std::string(module.displayName) + " / " + slotLabel +
        " / SIZE " + std::to_string(static_cast<int>(module.size)) + " / " +
        (owned ? (fitted ? "FITTED" : "OWNED") : std::to_string(module.purchasePrice) + " GSC");
      appendUiLine(batch, layout, 158 + static_cast<float>(i) * 35, static_cast<int>(i) == ui.selected, row, white, 680);
    }
    const auto& selected = helion::loadout::kCatalogue[static_cast<std::size_t>(
      std::clamp(ui.selected, 0, static_cast<int>(maxRows) - 1))];
    const auto* activeHull = helion::ships::find(ui.activeHullId);
    const auto fit = activeHull ? helion::loadout::compatibility(selected, *activeHull) :
      helion::loadout::FitCompatibility{};
    appendUiLine(batch, layout, 408, false, std::string("SELECTED / ") + selected.displayName + " / " +
      uiModuleEffectLabel(selected.id) + " / " +
      (fit.compatible ? "COMPATIBLE" : std::string("INCOMPATIBLE / ") + uiActivityMessage(helion::loadout::fitIssueName(fit.issue))), muted);
    appendUiLine(batch, layout, 430, false, "B BUY  F FIT  R REMOVE SLOT  ENTER FIT/BUY / SERVER VALIDATES", muted);
    appendLine(batch, layout, 34, 560, 1.0f, muted, std::string("TECHNICAL ID / ") + selected.id +
      " / SLOT TYPE " + loadout::slotTypeName(selected.slotType), 880, 150);
  } else if (ui.screen == UiScreen::shipyard) {
    appendUiLine(batch, layout, 112, false, snapshot.stationContext + " / SERVER-AUTHORIZED INVENTORY", teal);
    if (ui.shipyardRows.empty()) appendUiLine(batch, layout, 160, false, "NO HULLS OR OWNED SHIPS REPORTED", muted);
    else {
      constexpr int visible = 6;
      const int first = std::clamp(ui.scrollOffset, 0, std::max(0, static_cast<int>(ui.shipyardRows.size()) - visible));
      const int last = std::min(static_cast<int>(ui.shipyardRows.size()), first + visible);
      for (int i = first; i < last; ++i) {
        const auto& row = ui.shipyardRows[static_cast<std::size_t>(i)];
        const std::string summary = (row.owned ? "OWNED / " + row.state : std::to_string(row.price) + " GSC") +
          " / " + row.displayName + " / " + row.shipClass + " / " + row.padSize;
        appendUiLine(batch, layout, 148 + static_cast<float>(i - first) * 38, i == ui.selected, summary);
      }
      const auto& selectedRow = ui.shipyardRows[static_cast<std::size_t>(std::clamp(ui.selected, 0,
        static_cast<int>(ui.shipyardRows.size()) - 1))];
      appendUiLine(batch, layout, 362, false, selectedRow.manufacturer + " / " + selectedRow.operatorName +
        " / " + selectedRow.role, teal);
      appendUiLine(batch, layout, 388, false, "SPD " + std::to_string(selectedRow.speed) + " / BOOST " +
        std::to_string(selectedRow.boost) + " / HANDLING " + std::to_string(selectedRow.handling) + "/10 / HULL " +
        std::to_string(selectedRow.hull) + " / SHIELDS " + std::to_string(selectedRow.shields) + " / CARGO " +
        std::to_string(selectedRow.cargo) + " T / RANGE " + oneDecimal(selectedRow.jumpRange) + " LY", muted);
      appendUiLine(batch, layout, 414, false, shipyardHardpoints(selectedRow.hullId) +
        " / " + selectedRow.padSize + " PAD", muted);
    }
  } else if (ui.screen == UiScreen::profile) {
    appendUiLine(batch, layout, 124, false, "COMMANDER / " + snapshot.commanderName, teal);
    appendUiLine(batch, layout, 154, false, std::to_string(snapshot.credits) + " GSC / " + std::to_string(snapshot.experience) + " XP");
    appendUiLine(batch, layout, 184, false, "SALVAGE " + std::to_string(ui.salvage) + " / ENGINE LEVEL " + std::to_string(ui.engineLevel));
    appendUiLine(batch, layout, 214, false, "HULL LEVEL " + std::to_string(ui.hullLevel) + " / CARGO " +
      std::to_string(ui.inventoryKnown ? ui.cargoUsed : flight::cargoUsed(snapshot.player)) + "/" + std::to_string(ui.cargoCapacity));
    appendUiLine(batch, layout, 262, false, standingText(snapshot, "authority.kepler"));
    appendUiLine(batch, layout, 292, false, standingText(snapshot, "corp.orion"));
    appendUiLine(batch, layout, 322, false, standingText(snapshot, "criminal.red_wake"));
    appendUiLine(batch, layout, 352, false, standingText(snapshot, "criminal.vanta"));
    appendUiLine(batch, layout, 382, false, standingText(snapshot, "faction.commonwealth"));
  } else if (ui.screen == UiScreen::galnet) {
    appendUiLine(batch, layout, 124, false, "PERSISTED EVENTS / OPENING THIS VIEW DOES NOT CREATE EVENTS", teal);
    if (ui.galnet.empty()) appendUiLine(batch, layout, 166, false, "NO UNINET EVENTS AVAILABLE", muted);
    else {
      constexpr std::size_t visible = 9;
      const std::size_t maxOffset = ui.galnet.size() > visible ? ui.galnet.size() - visible : 0;
      const std::size_t first = std::min<std::size_t>(ui.scrollOffset, maxOffset);
      const std::size_t last = std::min(ui.galnet.size(), first + visible);
      for (std::size_t i = first; i < last; ++i) {
        appendUiLine(batch, layout, 164 + static_cast<float>(i - first) * 34,
          static_cast<int>(i - first) == ui.selected, ui.galnet[i].headline);
      }
      appendUiLine(batch, layout, 478, false,
        "SCROLL / WHEEL OR PAGE UP DOWN / " + std::to_string(first + 1) + "-" + std::to_string(last) +
        " OF " + std::to_string(ui.galnet.size()), muted);
    }
  } else if (ui.screen == UiScreen::options) {
    appendUiLine(batch, layout, 124, false, "INPUT / KEYBOARD NAVIGATION", teal);
    appendUiLine(batch, layout, 158, false, "F3 TELEMETRY / " + std::string(snapshot.ui.telemetryEnabled ? "ON" : "OFF"));
    appendUiLine(batch, layout, 192, false, "W/A/D/S FLIGHT CONTROLS REMAIN OUTSIDE MENUS");
    appendUiLine(batch, layout, 226, false, "ENTER CONFIRM / ESC BACK / UP DOWN SELECT");
    appendUiLine(batch, layout, 260, false, "AUDIO / EXISTING NATIVE AUDIO SETTINGS UNCHANGED", muted);
  } else if (ui.screen == UiScreen::graphics) {
    appendUiLine(batch, layout, 124, false, "RENDERER MODE / CORE (RESTART TO CHANGE)", teal);
    if (ui.graphicsReport.empty()) appendUiLine(batch, layout, 158, false, "GRAPHICS REPORT / UNAVAILABLE");
    else {
      std::string_view remaining(ui.graphicsReport);
      for (int line = 0; line < 4 && !remaining.empty(); ++line) {
        std::size_t count = std::min<std::size_t>(remaining.size(), 68);
        if (count < remaining.size()) {
          const auto space = remaining.rfind(' ', count);
          if (space != std::string_view::npos && space > 0) count = space;
        }
        appendUiLine(batch, layout, 158 + line * 30.0f, false, remaining.substr(0, count), white, 880);
        remaining.remove_prefix(count);
        while (!remaining.empty() && remaining.front() == ' ') remaining.remove_prefix(1);
      }
    }
    appendUiLine(batch, layout, 294, false, "OPENGL 3.3 CORE / FIXED-FUNCTION CALLS DISABLED");
    appendUiLine(batch, layout, 328, false, "AUTO PREFERS HARDWARE CORE / FALLS BACK TO LEGACY", muted);
    appendUiLine(batch, layout, 362, false, "RAW PROTOCOL / --terminal OR LEGACY COMMAND CONSOLE", muted);
  } else if (ui.screen == UiScreen::help) {
    const std::array<const char*, 10> guide{{
      "KEPLER NEEDS PILOTS. ORION NEEDS ORE. RED WAKE THREATENS THE SUPPLY ROUTE.",
      "1 / F5 CONTRACTS: FIRST ORE, CINDER SUPPLIES, THEN RED WAKE RESPONSE.",
      "2 / F1 STATION: LAUNCH, REPAIR AND REFUEL. EVERY REWARD SAVES AUTOMATICALLY.",
      "3 / W THRUST / A LEFT / D RIGHT / S BRAKE. RELEASE THRUST TO SAVE FUEL.",
      "4 / ORE FIELD AT (0,280). BRAKE WITHIN 85 M AND PRESS E TO MINE.",
      "5 / RETURN WITHIN 85 M OF A STATION, SPEED BELOW 35. F TO DOCK.",
      "6 / F4 MARKET: SELL RETAINED ORE AT KEPLER, THEN TURN IN FIRST ORE.",
      "7 / F6 OUTFIT: I OPENS STORAGE / ASSETS. PRIMARY LASER FIRES; OTHERS STANDBY.",
      "8 / DESTROYED? R RECOVERS AT YOUR LAST STATION. CARRIED ORE IS LOST.",
      "9 / F7 UNINET / F2 PROFILE / F8 GRAPHICS / F9 REOPEN THIS GUIDE."
    }};
    for (std::size_t i = 0; i < guide.size(); ++i)
      appendUiLine(batch, layout, 126 + i * 30, false, guide[i], i == 0 ? teal : white);
    appendUiLine(batch, layout, 438, false, ui.career.complete ? "CAREER COMPLETE / THE FRONTIER REMAINS OPEN" :
      ui.missionStage < 2 ? "NEXT / ACCEPT FIRST ORE IN CONTRACTS" :
      ui.career.supply < 2 ? "NEXT / COMPLETE THE CINDER SUPPLY DELIVERY" : "NEXT / EQUIP A LASER AND ANSWER RED WAKE", amber);
  } else if (ui.screen == UiScreen::completion) {
    appendUiLine(batch, layout, 136, false, "KEPLER AUTHORITY / ESTABLISHED PILOT RECOGNITION", teal);
    appendUiLine(batch, layout, 184, false, "YOU SUPPLIED ORION, RESTORED KEPLER SUPPLIES AND ANSWERED RED WAKE.");
    appendUiLine(batch, layout, 222, false, "YOUR THREE CONTRACTS ARE COMPLETE. YOUR COMMANDER IS SAVED.");
    appendUiLine(batch, layout, 270, false, std::to_string(snapshot.credits) + " GSC / " +
      std::to_string(snapshot.experience) + " XP / SALVAGE " + std::to_string(ui.salvage), amber);
    appendUiLine(batch, layout, 310, false, standingText(snapshot, "authority.kepler"));
    appendUiLine(batch, layout, 354, false, "THE FRONTIER REMAINS ACTIVE. MINE, TRADE, REFIT AND PATROL.");
    appendUiLine(batch, layout, 386, false, "RECONNECT ANY TIME / YOUR RECOGNITION AND PROGRESSION REMAIN.", muted);
  } else if (ui.screen == UiScreen::error) {
    appendUiLine(batch, layout, 124, false, !ui.connected && !ui.authenticated ?
      (ui.reconnectAvailable ? "COMMAND LINK LOST / CONTROLS DISABLED" : "CLIENT ERROR / CONTROLS DISABLED") :
      "ACTION RESULT / NO AUTHORITATIVE STATE CHANGE", amber);
    appendUiLine(batch, layout, 164, false, ui.statusMessage.empty() ? "NO ERROR DETAILS" : ui.statusMessage, white, 880);
  }
  for (const auto& control : buildUiControls(ui)) {
    const auto label = uiButtonLabel(control.id);
    if (label.empty()) continue;
    appendLine(batch, layout, control.rect.x + 8, control.rect.y + 12, 1.35f,
      control.enabled ? white : muted, label, control.rect.width - 16, 64);
  }
  // Keep the station footer complete at the minimum viewport. Wrap the bounded
  // result across two lines instead of silently truncating its final words.
  std::string remaining = uiActivityMessage(ui.statusMessage);
  for (int row = 0; row < 2 && !remaining.empty(); ++row) {
    std::size_t count = std::min<std::size_t>(remaining.size(), 120);
    if (count < remaining.size()) {
      const auto space = remaining.rfind(' ', count);
      if (space != std::string::npos && space > 0 && remaining.size() - space - 1 <= 120) count = space;
    }
    appendLine(batch, layout, 34, 520 + row * 18, 1.15f, amber, remaining.substr(0, count), 880, 120);
    remaining.erase(0, count);
    while (!remaining.empty() && remaining.front() == ' ') remaining.erase(0, 1);
  }
  if (ui.screen == UiScreen::outfitting && ui.inventoryPanel && !ui.industryPanel && ui.selected >= 3 &&
      ui.selected - 3 < static_cast<int>(ui.inventoryAssets.size())) {
    const auto& asset = ui.inventoryAssets[static_cast<std::size_t>(ui.selected - 3)];
    appendLine(batch, layout, 34, 560, 1.0f, muted, "TECHNICAL ID / " + asset.definition + " / SLOT " + asset.slot, 880, 150);
    appendLine(batch, layout, 34, 578, 1.0f, muted, "ASSET / " + asset.id, 880, 150);
  }
}

const PresentationContact* selectedTarget(const PresentationSnapshot& snapshot) {
  for (const auto& contact : snapshot.contacts)
    if (contact.selected && contact.hostile) return &contact;
  return nullptr;
}

std::string stateText(const PresentationSnapshot& snapshot) {
  if (!snapshot.connected) return "COMMAND LINK / OFFLINE";
  if (!snapshot.authenticated) return "COMMANDER ACCESS / SIGN IN";
  if (snapshot.player.destroyed) return "SHIP DISABLED / RECOVERY REQUIRED";
  if (snapshot.player.docked) return "DOCKED / STATION SERVICES AVAILABLE";
  if (snapshot.miningActive) return "MINING BEAM ACTIVE / EXTRACTION IN PROGRESS";
  if (snapshot.weaponFired) return "PULSE LASER FIRED / IMPACT CONFIRMED";
  return "FREE FLIGHT / COMMAND LINK ONLINE";
}
}

HudLayout hudLayout(int width, int height) {
  const float safeWidth = static_cast<float>(std::max(width, 1));
  const float safeHeight = static_cast<float>(std::max(height, 1));
  const float scale = std::max(0.25f, std::min(safeWidth / 960.0f, safeHeight / 600.0f));
  return {(safeWidth - 960.0f * scale) * 0.5f,
          (safeHeight - 600.0f * scale) * 0.5f, scale, safeWidth, safeHeight};
}

std::string flightWarning(const PresentationSnapshot& snapshot) {
  if (snapshot.player.destroyed) return "SHIP DISABLED / R RECOVER";
  if (snapshot.incomingDamage) return "INCOMING DAMAGE";
  if (snapshot.player.hull <= snapshot.player.maxHull / 4) return "LOW HULL / DOCK FOR REPAIR";
  if (snapshot.player.fuel <= snapshot.player.maxFuel * .2) return "LOW FUEL / RETURN TO STATION";
  if (snapshot.ui.statusMessage.rfind("ERR ", 0) == 0)
    return boundedResult(uiActivityMessage(snapshot.ui.statusMessage), 38);
  return {};
}

std::string flightStatusText(const PresentationSnapshot& snapshot) {
  if (!snapshot.connected || !snapshot.authenticated || snapshot.player.destroyed ||
      snapshot.miningActive || snapshot.weaponFired) return stateText(snapshot);
  const auto result = uiActivityMessage(snapshot.ui.statusMessage);
  if (!result.empty()) return boundedResult(std::string(snapshot.player.docked ? "DOCKED / " : "FLIGHT / ") + result, 75);
  return stateText(snapshot);
}

std::string flightSystemsText(const PresentationSnapshot& snapshot) {
  return std::string(snapshot.player.docked ? "DOCKED" : "FLIGHT") +
    (snapshot.player.weaponCooldown > 0 ? " / LASER RECHARGING" : " / LASER READY") +
    (snapshot.ui.showGrid ? " / B GRID ON" : " / B GRID OFF");
}

std::vector<UiRect> coreFlightPanels(const PresentationSnapshot& snapshot) {
  std::vector<UiRect> panels{{8, 8, 944, 48}, {8, 514, 944, 78}};
  if (selectedTarget(snapshot)) panels.push_back({600, 72, 352, 44});
  if (!flightWarning(snapshot).empty()) panels.push_back({280, 68, 300, 30});
  if (snapshot.ui.flightDetails) panels.push_back({8, 128, 944, 368});
  return panels;
}

std::string standingText(const PresentationSnapshot& snapshot, std::string_view id) {
  const auto* definition = helion::organizations::find(id);
  const auto found = snapshot.reputation.find(std::string(id));
  const int value = found == snapshot.reputation.end() ? 0 : found->second;
  return std::string(definition ? definition->displayName : id) + " / " +
    helion::organizations::standingLabel(value) + " / " + std::to_string(value);
}

std::string targetText(const PresentationSnapshot& snapshot) {
  const auto* target = selectedTarget(snapshot);
  if (!target) return "TARGET / NO HOSTILE CONTACT";
  const int range = static_cast<int>(std::hypot(target->x - snapshot.player.x, target->y - snapshot.player.y));
  return "TARGET / " + target->id + " / " + target->affiliationName +
    " / HULL " + std::to_string(target->hull) + "/" + std::to_string(target->maxHull) +
    " / RANGE " + std::to_string(range) + " M";
}

CockpitTextBatch buildCockpitText(const PresentationSnapshot& snapshot, int width, int height) {
  const auto layout = hudLayout(width, height);
  CockpitTextBatch batch;
  batch.vertices.reserve(12000);
  if (snapshot.ui.screen != UiScreen::flight) {
    buildUiScreenText(batch, layout, snapshot);
    return batch;
  }
  appendLine(batch, layout, 24, 16, 1.5f, white,
    "HELION / " + snapshot.ui.activeHullName, 590, 80);
  appendLine(batch, layout, 660, 16, 1.4f, amber,
    std::to_string(snapshot.credits) + " GSC", 276, 32);
  appendLine(batch, layout, 24, 39, 1.15f, white,
    "HULL " + std::to_string(snapshot.player.hull) + "/" + std::to_string(snapshot.player.maxHull) +
    "  FUEL " + std::to_string(static_cast<int>(std::ceil(snapshot.player.fuel))) + "/" +
    std::to_string(static_cast<int>(std::ceil(snapshot.player.maxFuel))) + "  HOLD " +
    std::to_string(snapshot.ui.inventoryKnown ? snapshot.ui.cargoUsed : flight::cargoUsed(snapshot.player)) +
    "/" + std::to_string(snapshot.ui.cargoCapacity) + "  SPEED " +
    std::to_string(static_cast<int>(flight::speed(snapshot.player))), 620, 100);
  appendLine(batch, layout, 660, 39, 1.1f, teal, flightSystemsText(snapshot), 276, 48);
  if (const auto* target = selectedTarget(snapshot)) {
    appendLine(batch, layout, 612, 80, 1.1f, target->hostile ? red : teal,
      "TARGET / " + target->id, 328, 64);
    appendLine(batch, layout, 612, 99, 1.1f, white,
      "RANGE " + std::to_string(static_cast<int>(std::hypot(target->x - snapshot.player.x, target->y - snapshot.player.y))) +
      " M / HULL " + std::to_string(target->hull) + "/" + std::to_string(target->maxHull), 328, 64);
  }
  const auto warning = flightWarning(snapshot);
  if (!warning.empty()) appendLine(batch, layout, 292, 78, 1.2f, red, warning, 276, 48);
  appendLine(batch, layout, 24, 518, 1.0f, teal,
    snapshot.ui.commandPending ? "WAIT / COMMAND IN PROGRESS" : flightStatusText(snapshot), 460, 80);
  appendLine(batch, layout, 500, 518, 1.0f, muted,
    snapshot.stationContext + " / POS " + std::to_string(static_cast<int>(snapshot.player.x)) + "," +
    std::to_string(static_cast<int>(snapshot.player.y)), 440, 80);
  if (snapshot.ui.flightDetails) {
    appendLine(batch, layout, 24, 144, 1.25f, teal,
      "COMMANDER / " + snapshot.commanderName, 316, 64);
    appendLine(batch, layout, 24, 172, 1.15f, white,
      std::to_string(snapshot.experience) + " XP / " + snapshot.ui.activeHullName, 316, 64);
    appendLine(batch, layout, 24, 204, 1.25f, teal, "ORGANIZATION STANDINGS", 316, 40);
    appendLine(batch, layout, 24, 232, 1.05f, white, standingText(snapshot, "authority.kepler"), 316, 64);
    appendLine(batch, layout, 24, 256, 1.05f, white, standingText(snapshot, "corp.orion"), 316, 64);
    appendLine(batch, layout, 24, 280, 1.05f, red, standingText(snapshot, "criminal.red_wake"), 316, 64);
    appendLine(batch, layout, 24, 326, 1.15f, teal, "NAVIGATION / " + snapshot.stationContext, 316, 64);
    appendLine(batch, layout, 24, 350, 1.05f, muted, "JURISDICTION / KEPLER AUTHORITY", 316, 64);
    appendLine(batch, layout, 24, 376, 1.05f, white,
      snapshot.miningActive ? "MINING / ACTIVE" : "MINING / INACTIVE", 316, 40);
    appendLine(batch, layout, 24, 408, 1.05f, muted, "W THRUST / A-D TURN / S BRAKE", 316, 64);
    appendLine(batch, layout, 24, 434, 1.05f, muted, "F2 PROFILE / F7 UNINET / F9 HELP", 316, 64);
    appendLine(batch, layout, 368, 144, 1.25f, teal, "MISSION / KEPLER CAREER", 568, 48);
    appendLine(batch, layout, 368, 172, 1.1f, white,
      snapshot.ui.career.complete ? "ESTABLISHED PILOT / FREE PLAY" :
      snapshot.ui.missionStage < 2 ? "FIRST ORE / MINE AT (0,280), RETURN TO KEPLER" :
      snapshot.ui.career.supply < 2 ? "SUPPLY / BUY 2 PARTS AT CINDER, RETURN TO KEPLER" :
      "RED WAKE / FIT LASER, ACCEPT CONTRACT, DEFEAT RAIDER", 568, 86);
    appendLine(batch, layout, 368, 202, 1.05f, muted, targetText(snapshot), 568, 110);
    appendLine(batch, layout, 368, 240, 1.25f, teal, "UNINET / RECENT ACTIVITY", 568, 48);
    const auto count = std::min<std::size_t>(4, snapshot.recentMessages.size());
    if (!count) appendLine(batch, layout, 368, 268, 1.05f, muted, "NO RECENT TRANSMISSIONS", 568, 48);
    for (std::size_t n = 0; n < count; ++n)
      appendLine(batch, layout, 368, 268 + n * 25, 1.05f, muted,
        snapshot.recentMessages[snapshot.recentMessages.size() - count + n], 568, 128);
    // The collapsed result can direct the pilot here without losing the final
    // words of a long server error. Existing panel space holds the full result.
    std::string result = uiActivityMessage(snapshot.ui.statusMessage);
    if (!result.empty()) result = "RESULT / " + result;
    for (int row = 0; row < 3 && !result.empty(); ++row) {
      const auto count = std::min<std::size_t>(90, result.size());
      appendLine(batch, layout, 368, 365 + row * 18, 1.05f, white, result.substr(0, count), 568, 90);
      result.erase(0, count);
    }
    appendLine(batch, layout, 368, 420, 1.05f, muted, "H / ESC CLOSE DETAILS / B GRID ON-OFF", 568, 80);
  }
  for (const auto& control : buildUiControls(snapshot.ui)) {
    const auto label = control.id == UiControlId::flightDetails && snapshot.ui.flightDetails ?
      std::string("CLOSE / H") : control.id == UiControlId::stationOutfitting ? std::string("OUTFIT / F6") : uiButtonLabel(control.id);
    if (!label.empty()) appendLine(batch, layout, control.rect.x + 4, control.rect.y + 9,
      1.05f, control.enabled ? white : muted, label, control.rect.width - 8);
  }
  return batch;
}

} // namespace helion::client
