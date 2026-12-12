#pragma once

#include "shared/flight.h"
#include "shared/career.h"
#include "shared/industry_types.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace helion::client {

enum class UiScreen {
  account,
  flight,
  station,
  market,
  mission,
  outfitting,
  shipyard,
  profile,
  galnet,
  options,
  graphics,
  error, help, completion
};

enum class UiControlId {
  none,
  accountInput,
  stationMarket,
  stationMission,
  stationOutfitting,
  stationShipyard,
  stationProfile,
  stationGalnet,
  stationOptions,
  stationGraphics,
  stationLaunch,
  stationRepair,
  stationRefuel,
  marketFood,
  marketParts,
  marketBuy,
  marketSell,
  marketQuantityDown,
  marketQuantityUp,
  missionAccept,
  missionTurnIn,
  outfitRow,
  outfitBuy,
  outfitFit,
  outfitRemove,
  shipyardRow,
  shipyardBuy,
  shipyardSwitch,
  galnetEntry,
  optionsTelemetry,
  dismiss, help, introDismiss, accountName, accountPassword, accountDisplay,
  accountLogin, accountCreate, missionRow, mine, dock, target, fire, recover,
  upgradeEngine, upgradeHull, quit, reconnect,
  marketOre, marketSellAll, inventoryToggle, inventoryRow, inventoryStore,
  inventoryWithdraw, inventoryFit, inventoryUnfit, inventoryPrevious,
  inventoryNext, inventorySlotPrevious, inventorySlotNext,
  industryToggle, industryTab, industryRow, industryStart, industryClaim, industryCancel,
  industryBuyOriginal, industryBuyCopy, industryCopy, industryResearch, industryStore, industryWithdraw,
  industryPrevious, industryNext, industryRefresh, extractFerrous, extractCopper, extractSilicate,
  flightDetails, flightStation
};

struct UiPoint {
  float x = 0;
  float y = 0;
};

struct UiRect {
  float x = 0;
  float y = 0;
  float width = 0;
  float height = 0;

  bool contains(UiPoint point) const {
    return point.x >= x && point.y >= y && point.x <= x + width && point.y <= y + height;
  }
};

struct UiControl {
  UiControlId id = UiControlId::none;
  UiRect rect;
  int index = 0;
  bool enabled = false;
};

struct UiHitResult {
  UiControlId id = UiControlId::none;
  int index = -1;
  bool enabled = false;
};

struct UiMarketRow {
  std::string id;
  int buyPrice = 0;
  int sellPrice = 0;
  int owned = 0;
};

struct UiModuleRow {
  std::string id;
  std::string name;
  std::string slot;
  std::string effect;
  int price = 0;
  bool owned = false;
  bool fitted = false;
};

struct UiGalnetEntry {
  std::string id;
  std::string headline;
};

struct UiShipyardRow {
  std::string hullId;
  std::string instanceId;
  std::string displayName;
  std::string manufacturer;
  std::string operatorName;
  std::string shipClass;
  std::string role;
  std::string padSize;
  std::string state;
  int price = 0;
  int speed = 0;
  int boost = 0;
  int acceleration = 0;
  int handling = 0;
  int hull = 0;
  int shields = 0;
  int cargo = 0;
  double jumpRange = 0;
  bool owned = false;
  bool active = false;
};

inline constexpr int kIndustryVisibleRows = 6;
struct UiInventoryAsset { std::string id, definition, location, ship, station, slot; bool effective = false; };
struct UiState {
  // Renderer projection; live transitions are owned by GameStateController.
  std::uint64_t controllerRevision = 0;
  bool reconnectAvailable = false;
  bool playerLoginAvailable = true;
  UiScreen screen = UiScreen::account;
  int selected = 0;
  int quantity = 1;
  int scrollOffset = 0;
  int hoveredIndex = -1;
  UiControlId hoveredControl = UiControlId::none;
  UiControlId focusedControl = UiControlId::none;
  bool connected = false;
  bool authenticated = false;
  bool docked = false;
  bool destroyed = false;
  bool commandPending = false;
  int missionSelected = 0;
  helion::career::State career;
  bool careerKnown = false;
  std::string accountName, accountDisplay, passwordMask;
  bool consoleOpen = true;
  bool telemetryEnabled = true;
  bool showGrid = false; // Local presentation only; normal flight starts with the grid hidden.
  bool flightDetails = false; // Core-only, local presentation; never persisted or sent.
  std::string typed;
  std::string connectionStatus = "CONNECTING / TLS";
  std::string statusMessage;
  std::string graphicsReport;
  int engineLevel = 1;
  int hullLevel = 1;
  int salvage = 0;
  int cargoCapacity = flight::kCargoCapacity;
  std::string activeHullId = "SIDEWINDER";
  std::string activeHullName = "Driftjack";
  int missionStage = 0;
  bool missionOreMined = false;
  std::string missionTitle = "First Ore";
  std::string missionIssuerId = "corp.orion";
  std::string missionIssuer = "Orion Extraction Group";
  std::string missionJurisdictionId = "authority.kepler";
  std::string missionJurisdiction = "Kepler Authority";
  int missionReward = 250;
  std::vector<std::string> ownedModules;
  std::array<std::string, 4> fittedModules{};
  bool inventoryKnown = false, inventoryPanel = false, oreDelivered = false;
  bool industryAvailable = false, industryPanel = false, industryLoading = false, industryKnown = false;
  bool industryResearchAvailable = false, industryResearchNegotiated = false;
  int industryCredits = 0;
  int industryTab = 0, industryOffset = 0, industryNext = -1;
  std::string industryBlueprint, industryJob, industryStation;
  industry::State industryView, industryPendingView;
  std::uint64_t inventorySequence = 1;
  int inventoryOffset = 0, inventoryNext = -1, inventorySlot = 0, cargoUsed = 0;
  std::string activeShipInstance, inventoryStation;
  std::array<int, 3> cargoResources{}, stationResources{};
  std::vector<UiInventoryAsset> inventoryAssets;
  std::vector<UiGalnetEntry> galnet;
  std::vector<UiShipyardRow> shipyardRows;
};

std::string uiScreenName(UiScreen screen);
std::string uiScreenTitle(const UiState& state);
std::string uiModuleDisplayName(std::string_view id);
std::string uiModuleEffectLabel(std::string_view id);
std::string uiSlotDisplayName(std::string_view address);
// Player-facing projection only. Raw responses remain in the diagnostic log.
std::string uiActivityMessage(std::string_view response);
std::string uiControlName(UiControlId control);
std::string uiButtonLabel(UiControlId control);
std::string uiStandingLabel(int value);
std::string maskedCommand(std::string_view command);
std::vector<UiControl> buildUiControls(const UiState& state);
UiPoint uiPointFromWindow(float windowX, float windowY, int width, int height);
UiHitResult hitTestUi(const UiState& state, UiPoint point, int width, int height);
int uiMaxScroll(const UiState& state);
std::string uiCommandFor(UiControlId control, int index, const UiState& state);
std::string uiInventoryAddress(const UiState& state);
bool readInventoryLine(UiState& state, std::string_view line);
int industryRowCount(const UiState&);
std::string industryRowLabel(const UiState&, int row);
std::string industryResearchBlockedReason(const UiState&);
bool readIndustryLine(UiState&, std::string_view);
void populateUiDerived(UiState& state, const flight::State& ship);

} // namespace helion::client
