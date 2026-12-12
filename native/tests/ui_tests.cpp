#include "client/ui.h"
#include "shared/industry.h"

#include <iostream>
#include <algorithm>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
  if (!condition) { std::cerr << "FAIL: " << message << '\n'; ++failures; }
}
}

int main() {
  using namespace helion::client;
  check(UiState{}.activeHullName == "Driftjack", "initial starter presentation uses Driftjack");
  check(uiScreenName(UiScreen::galnet) == "UNINET / NEWS", "news uses UniNet with the existing screen identity");
  check(uiScreenName(UiScreen::market) == "MARKET / COMMODITIES", "screen names are stable");
  UiState industryTitle; industryTitle.screen = UiScreen::outfitting; industryTitle.industryPanel = true;
  check(uiScreenTitle(industryTitle) == "INDUSTRY / KEPLER", "open industry has its own task heading");
  check(uiModuleDisplayName("pulse-laser") == "Pulse Laser" &&
        uiModuleDisplayName("future-module") == "future module", "modules use readable registry names with bounded unknown fallback");
  check(uiModuleEffectLabel("pulse-laser") == "RANGE 240 M / DAMAGE 25 / RECHARGE 1 S" &&
        uiModuleEffectLabel("mining-mk2") == "MINING RECHARGE x0.65" &&
        uiModuleEffectLabel("engine-efficient") == "FUEL USE x0.65" &&
        uiModuleEffectLabel("hull-plating") == "MAXIMUM HULL +25", "module effect presentation retains each numerical value with readable units");
  check(uiSlotDisplayName("hardpoint.2") == "Hardpoint 2" &&
        uiSlotDisplayName("optional.1") == "Optional bay 1", "physical addresses have readable labels");
  check(uiActivityMessage("INFO inventory=g2 industry=g3").empty() &&
        uiActivityMessage("INVENTORY META next=1").empty() &&
        uiActivityMessage("OK INPUT").empty() &&
        uiActivityMessage("OK LOGIN pilot=fixture").empty(), "routine protocol and authentication success stay out of ordinary activity");
  check(!uiActivityMessage("TLS CERTIFICATE FAILURE").empty() &&
        !uiActivityMessage("ERR authentication-failed").empty() &&
        uiActivityMessage("REPUTATION CHANGE value=-10").find("-10") != std::string::npos,
        "security failures and signed action values remain visible");
  check(uiActivityMessage("MODULE id=mining-basic name=Basic_Extractor slot-type=OPTIONAL_INTERNAL").empty() &&
        uiActivityMessage("OK PROTOCOL BINARY 1").empty(), "actual catalogue and protocol response prefixes stay in diagnostics");
  check(uiActivityMessage("OK MODULE BOUGHT module=engine-efficient slot=engine cost=700") ==
        "MODULE BOUGHT Efficient Drive Drive cost 700 GSC", "legacy module results project registry labels and explicit currency");
  check(uiActivityMessage("OK INVENTORY FIT asset=eq-fixture-1 slot=hardpoint.2") == "INVENTORY FIT asset Hardpoint 2" &&
        uiActivityMessage("OK INVENTORY BUY asset=eq-fixture-1 definition=pulse-laser cost=650") ==
        "INVENTORY BUY asset Pulse Laser cost 650 GSC" &&
        uiSlotDisplayName("core.thrusters") == "Core thrusters", "physical module results retain meaning without opaque IDs or raw slot syntax");
  check(uiActivityMessage("OK INVENTORY CLAIM job=job-fixture-1 capability=g4-time1") ==
        uiActivityMessage("OK INVENTORY CLAIM job=job-fixture-1"),
        "G4 receipt capability stays out of ordinary player activity");
  check(uiActivityMessage("OK INVENTORY START job=job-fixture-1").find("job-fixture-1") == std::string::npos,
        "job identities remain secondary details rather than ordinary activity");
  check(uiActivityMessage("ERR insufficient-credits") == "ACTION FAILED / insufficient credits" &&
        uiActivityMessage("OK MINED ore=1") == "MINED ore 1" &&
        uiActivityMessage("UNINET / Security watch") == "UNINET / Security watch", "action feedback and news remain meaningful");
  check(maskedCommand("/login pilot secret-password") == "/login pilot ********",
        "login passwords are masked");
  check(maskedCommand("/create pilot secret-password Pilot One") == "/create pilot ******** Pilot One",
        "create passwords are masked");
  check(maskedCommand("/profile") == "/profile", "non-auth commands remain readable");
  check(maskedCommand("/companion auth hc1.secret") == "/companion auth ********",
        "companion bearer credentials are masked in both renderers and command logs");
  check(maskedCommand("COMPANION\tAuTh\thc1.secret trailing") == "COMPANION\tAuTh\t******** trailing",
        "companion masking handles case and whitespace");
  check(maskedCommand("/companion list") == "/companion list" &&
        maskedCommand("/companion auth") == "/companion auth",
        "metadata and incomplete companion commands remain readable");
  UiState state;
  state.cargoCapacity = 20;
  state.quantity = 99;
  state.statusMessage.assign(300, 'X');
  state.galnet.resize(40);
  for (auto& entry : state.galnet) {
    entry.id.assign(100, 'I');
    entry.headline.assign(300, 'H');
  }
  helion::flight::State ship;
  populateUiDerived(state, ship);
  check(state.quantity == 20 && state.statusMessage.size() == 220,
        "UI values are bounded by the active hull");
  check(state.galnet.size() == 32 && state.galnet.front().id.size() == 64 &&
        state.galnet.front().headline.size() == 180, "GalNet retention and strings are bounded");
  state.connected = true;
  state.authenticated = true;
  state.docked = true;
  state.screen = UiScreen::station;
  const auto stationControls = buildUiControls(state);
  check(!stationControls.empty() && stationControls.front().id == UiControlId::stationMarket,
        "station controls have stable layout-derived hit regions");
  const auto stationHit = hitTestUi(state, {30, 190}, 960, 600);
  check(stationHit.id == UiControlId::stationMarket && stationHit.enabled,
        "station row hit testing selects the rendered control");
  state.screen = UiScreen::market;
  state.quantity = 1;
  const auto buyHit = hitTestUi(state, {550, 330}, 960, 600);
  check(buyHit.id == UiControlId::marketBuy && uiCommandFor(buyHit.id, buyHit.index, state) == "BUY food 1",
        "market hit maps to the existing validated buy command");
  state.commandPending = true;
  check(!hitTestUi(state, {550, 330}, 960, 600).enabled,
        "pending transactions disable the hit region");
  state.commandPending = false;
  check(readInventoryLine(state, "INVENTORY META next=7 equipment=1 offset=0 next-page=end delivered=1 cargo-used=3 capacity=8 ship=ship-fixture station=KEPLER"),
        "G2 metadata restores authoritative sequence and delivery proof");
  check(readInventoryLine(state, "INVENTORY RESOURCE location=cargo resource=ore quantity=2") &&
        readInventoryLine(state, "INVENTORY RESOURCE location=station resource=ore quantity=9 station=KEPLER"),
        "G2 counted cargo and station stock are distinct");
  check(readInventoryLine(state, "INVENTORY ASSET id=eq-fixture-1 definition=pulse-laser location=station ship=none station=KEPLER slot=none effective=0"),
        "individual equipment identity and physical location reach UI");
  state.selected = 2;
  check(uiCommandFor(UiControlId::marketSellAll, 0, state) == "INVENTORY 7 SELL ore ALL" &&
        uiCommandFor(UiControlId::marketBuy, 0, state).empty(), "ore has an explicit receipt-bearing sale and no purchase");
  check(uiButtonLabel(UiControlId::marketOre).empty(), "commodity row must not draw a duplicate ore label");
  state.inventoryPanel = true; state.screen = UiScreen::outfitting; state.selected = 3; state.inventorySlot = 1;
  check(uiInventoryAddress(state) == "hardpoint.2" &&
        uiCommandFor(UiControlId::inventoryFit, 0, state) == "INVENTORY 7 FIT eq-fixture-1 hardpoint.2",
        "independent hardpoint fitting addresses the selected asset");
  state.inventoryAssets[0].location = "fit"; state.inventoryAssets[0].slot = "hardpoint.2";
  check(uiCommandFor(UiControlId::inventoryUnfit, 0, state) == "INVENTORY 7 UNFIT eq-fixture-1 hardpoint.2",
        "unfit carries both identity and address to reject stale/foreign selection");
  check(!readInventoryLine(state, "INVENTORY META next=0 equipment=1 offset=0 next-page=end delivered=0 cargo-used=0 capacity=8 ship=ship-fixture station=KEPLER") &&
        state.inventorySequence == 7, "malformed metadata cannot replace the durable operation sequence");
  check(!readInventoryLine(state, "INVENTORY RESOURCE location=station resource=ore quantity=1 station=CINDER"),
        "foreign station rows are not merged into displayed local storage");
  check(readIndustryLine(state,"INDUSTRY META station=KEPLER offset=0 next-page=end total=3"),"G3 page begins a bounded read model");
  check(readIndustryLine(state,"INDUSTRY BLUEPRINT id=bp-fixture-1 original=0 runs=1 revision=1 origin=supplier"),"G3 copy runs are explicit");
  check(readIndustryLine(state,"INDUSTRY JOB id=job-fixture-1 recipe=pulse-laser revision=1 phase=active remaining-ms=720000 blueprint=bp-fixture-1 output=eq-fixture-2"),"G3 job phase and remaining work parsed");
  check(readIndustryLine(state,"INDUSTRY MATERIAL id=ferrous-ore cargo=2 stored=3") && readIndustryLine(state,"INDUSTRY END"),"G3 typed holdings complete before controls enable");
  check(state.industryKnown && !state.industryLoading && state.industryView.blueprints.size()==1,"complete G3 page is usable");
  check(!readIndustryLine(state,"INDUSTRY END") && state.industryView.blueprints.size()==1,"duplicate END cannot erase the completed industrial model");
  check(!readIndustryLine(state,"INDUSTRY META station=KEPLER offset=0 next-page=0 total=3"),"G3 page cannot loop");
  state.industryAvailable=true;state.industryPanel=true;state.industryTab=0;state.selected=11;state.industryBlueprint="bp-fixture-1";
  check(uiCommandFor(UiControlId::industryStart,0,state)=="INVENTORY 7 START pulse-laser bp-fixture-1","assembly carries selected blueprint and durable operation ID");
  state.industryLoading=true;state.industryStation="KEPLER";
  auto waiting=buildUiControls(state);
  check(std::none_of(waiting.begin(),waiting.end(),[](const auto& c){return c.id==UiControlId::industryStart && c.enabled;}),"incomplete industry refresh cannot start work");
  state.industryTab=2;state.industryView.jobs.resize(18);state.scrollOffset=12;
  check(readIndustryLine(state,"INDUSTRY META station=KEPLER offset=0 next-page=8 total=18"),"next snapshot starts in staging buffer");
  populateUiDerived(state,ship);
  check(state.scrollOffset==12 && state.industryView.jobs.size()==18,"paged refresh retains visible jobs and scroll until complete");
  const auto industryControls=buildUiControls(state);
  check(std::none_of(industryControls.begin(),industryControls.end(),[](const auto& c){return c.id==UiControlId::help || c.id==UiControlId::dismiss;}),"industrial footer has no overlapping global controls; keyboard navigation remains");
  state.industryPanel=false;state.industryLoading=false;
  state.inventoryPanel = false;
  state.screen = UiScreen::galnet;
  state.galnet.resize(20);
  state.scrollOffset = 100;
  populateUiDerived(state, ship);
  check(state.scrollOffset == 11 && uiMaxScroll(state) == 11,
        "GalNet scrolling clamps to the bounded list");
  check(uiPointFromWindow(480, 300, 1280, 720).x > 0 &&
        uiPointFromWindow(480, 300, 1280, 720).y > 0,
        "mouse coordinates convert through the letterboxed layout");
  state.screen = UiScreen::profile;
  const auto profileBack = hitTestUi(state, {30, 455}, 960, 600);
  check(profileBack.id == UiControlId::dismiss && profileBack.enabled,
        "profile screen exposes a layout-aligned mouse back control");
  state.screen = UiScreen::graphics;
  const auto graphicsBack = hitTestUi(state, {30, 455}, 960, 600);
  check(graphicsBack.id == UiControlId::dismiss && graphicsBack.enabled,
        "graphics screen exposes a layout-aligned mouse back control");
  state.screen = UiScreen::mission;
  state.missionSelected = 1;
  state.missionStage = 2;
  state.career.supply = 0;
  const auto supplyControls = buildUiControls(state);
  check(uiCommandFor(UiControlId::missionAccept, 0, state) == "CAREER ACCEPT career.kepler_supply",
        "supply contract maps to the stable career identifier");
  state.career.supply = 1;
  check(uiCommandFor(UiControlId::missionTurnIn, 0, state) == "CAREER TURNIN career.kepler_supply",
        "supply delivery maps to the stable career identifier");
  check(!supplyControls.empty(), "career screen has bounded controls");
  state.screen = UiScreen::shipyard;
  state.selected = 0;
  state.shipyardRows = {{"TITAN_MULE", "", "Titan Forge Mule", "Titan Forge", "Civilian",
    "Shuttle", "Utility Transport", "SMALL", "", 2800, 180, 260, 82, 4, 120, 60, 14, 9.2, false, false}};
  check(uiCommandFor(UiControlId::shipyardBuy, 0, state) == "SHIPYARD BUY TITAN_MULE",
        "shipyard offer maps to authoritative purchase command");
  state.shipyardRows.push_back({"SIDEWINDER", "ship-test-0001", "Sidewinder", "Independent Yards", "Civilian",
    "Scout", "Starter multi-role", "SMALL", "STORED", 0, 200, 260, 130, 6, 100, 0, 8, 6.2, true, false});
  state.selected = 1;
  check(uiCommandFor(UiControlId::shipyardSwitch, 1, state) == "SHIPYARD SWITCH ship-test-0001",
        "owned ship maps to authoritative switch command");
  UiState compact;
  compact.screen = UiScreen::flight; compact.authenticated = true;
  compact.connected = true; compact.industryAvailable = true;
  const auto flightControls = buildUiControls(compact);
  const auto mineControl = std::find_if(flightControls.begin(), flightControls.end(),
    [](const auto& control) { return control.id == UiControlId::mine; });
  check(mineControl != flightControls.end() && mineControl->rect.y >= 530,
        "compact flight actions leave the central world viewport clear");
  check(hitTestUi(compact, {410, 350}, 960, 600).id == UiControlId::none,
        "removed central controls cannot receive hidden clicks");
  for (const auto& size : {std::pair<int,int>{960,600}, {1366,768}, {1920,1080}}) {
    const float scale = std::min(size.first / 960.f, size.second / 600.f);
    const float ox = (size.first - 960 * scale) / 2, oy = (size.second - 600 * scale) / 2;
    for (bool expanded : {false, true}) {
      compact.flightDetails = expanded;
      for (bool docked : {false, true}) for (bool disabled : {false, true}) {
        compact.docked = docked; compact.destroyed = disabled;
        const auto controls = buildUiControls(compact);
        for (std::size_t i = 0; i < controls.size(); ++i) {
          const auto& a = controls[i];
          check(a.rect.x >= 0 && a.rect.y >= 0 && a.rect.x + a.rect.width <= 960 && a.rect.y + a.rect.height <= 600,
                "every compact action stays inside the logical viewport");
          const auto hit = hitTestUi(compact, {ox + (a.rect.x + a.rect.width/2)*scale,
            oy + (a.rect.y + a.rect.height/2)*scale}, size.first, size.second);
          check(hit.id == a.id && hit.enabled == a.enabled,
                "scaled mouse hit regions match drawn actions at supported sizes");
          for (std::size_t j = i + 1; j < controls.size(); ++j) {
            const auto& b = controls[j].rect;
            check(a.rect.x + a.rect.width <= b.x || b.x + b.width <= a.rect.x ||
                  a.rect.y + a.rect.height <= b.y || b.y + b.height <= a.rect.y,
                  "flight action hit regions never overlap");
          }
        }
        if (!docked) check(hitTestUi(compact, {ox + 700*scale, oy + 540*scale}, size.first, size.second).id == UiControlId::none,
                          "hidden docked navigation cannot be clicked in flight");
      }
    }
  }
  compact.docked = false; compact.destroyed = false; compact.commandPending = true;
  check(!hitTestUi(compact, {60,540}, 960,600).enabled,
        "new mine button retains the transactional pending gate");
  check(hitTestUi(compact, {560,540}, 960,600).enabled,
        "local details remain accessible while a command is pending");
  compact.screen = UiScreen::station;
  check(hitTestUi(compact, {30,190}, 960,600).id == UiControlId::stationMarket,
        "station layout and hit regions are unchanged");
  UiState research;
  research.screen=UiScreen::outfitting;research.connected=research.authenticated=research.docked=true;
  research.industryAvailable=research.industryPanel=research.industryResearchAvailable=research.industryResearchNegotiated=true;
  research.industryStation="KEPLER";research.industryCredits=1000;research.industryTab=4;research.industryBlueprint="bp-g4-1";
  check(readIndustryLine(research,"INDUSTRY META station=KEPLER offset=0 next-page=end total=2"),"G4 snapshot starts in staging storage");
  check(readIndustryLine(research,"INDUSTRY BLUEPRINT id=bp-g4-1 original=1 runs=0 revision=1 origin=supplier level=0 policy=1 source-original=bp-g4-1 acquired-event=bp-g4-1 research-events=-,-,- locked=1"),"G4 original exposes level, source and acquisition provenance");
  check(readIndustryLine(research,"INDUSTRY JOB id=job-g4-1 recipe=research-pulse-laser revision=1 phase=ready remaining-ms=0 blueprint=bp-g4-1 output=none level=0 expected-level=0 next-level=1 policy=1 fee=250 duration-ms=600000 source-original=bp-g4-1 acquired-event=bp-g4-1")&&readIndustryLine(research,"INDUSTRY END"),"ready research keeps its exact accepted fee and duration");
  check(research.industryView.jobs[0].durationMs==600000&&research.industryView.jobs[0].nextLevel==1&&industryResearchBlockedReason(research).find("LOCKED")!=std::string::npos,"ready unclaimed research still explains original lock");
  research.industryJob="job-g4-1";research.industryTab=2;
  const auto enabled=[&](UiControlId id){const auto controls=buildUiControls(research);return std::any_of(controls.begin(),controls.end(),[&](const auto& c){return c.id==id&&c.enabled;});};
  check(enabled(UiControlId::industryClaim)&&!enabled(UiControlId::industryCancel),"ready research offers claim without cancellation/refund");
  research.industryView.jobs[0].phase="active";research.industryView.jobs[0].remainingMs=1;
  check(!enabled(UiControlId::industryClaim)&&enabled(UiControlId::industryCancel),"active research offers cancellation but never early claim");
  research.industryView.jobs.clear();research.industryTab=4;
  for(int level=0;level<3;++level){
    research.industryView.blueprints[0].researchLevel=level;
    check(industryResearchBlockedReason(research).empty()&&enabled(UiControlId::industryResearch),"all three sequential research upgrades are accessible");
    check(uiCommandFor(UiControlId::industryResearch,0,research)=="INVENTORY 1 RESEARCH bp-g4-1 "+std::to_string(level)+" "+std::to_string(level+1),"research command pins expected and next level with durable sequence");
  }
  research.industryView.blueprints[0].researchLevel=3;
  check(!enabled(UiControlId::industryResearch)&&industryResearchBlockedReason(research).find("MAXIMUM")!=std::string::npos,"level-three cap has an explicit disabled reason");
  research.industryView.blueprints[0].researchLevel=0;research.industryCredits=249;
  check(!enabled(UiControlId::industryResearch)&&industryResearchBlockedReason(research).find("INSUFFICIENT")!=std::string::npos,"exact next-level fee gates funds");
  research.industryCredits=1000;research.industryView.blueprints[0].original=false;
  check(!enabled(UiControlId::industryResearch)&&industryResearchBlockedReason(research).find("COPIES")!=std::string::npos,"copies cannot be researched");
  research.industryView.blueprints[0].original=true;research.industryStation="CINDER";
  check(industryResearchBlockedReason(research).find("KEPLER")!=std::string::npos,"research location limitation is readable");
  research.industryStation="KEPLER";research.commandPending=true;
  check(!enabled(UiControlId::industryResearch),"research retains existing pending transaction gate");
  research.commandPending=false;research.industryResearchNegotiated=false;
  check(uiCommandFor(UiControlId::industryResearch,0,research).empty(),"unconfirmed G4 capability cannot issue a research write");
  research.industryResearchNegotiated=true;
  check(readIndustryLine(research,"INDUSTRY META station=KEPLER offset=0 next-page=end total=1")&&!readIndustryLine(research,"INDUSTRY BLUEPRINT id=bp-bad original=1 runs=0 revision=1 origin=supplier level=4 policy=1 source-original=bp-bad acquired-event=unknown research-events=-,-,- locked=0"),"out-of-range research level cannot replace visible model");
  check(readIndustryLine(research,"INDUSTRY META station=KEPLER offset=0 next-page=end total=1")&&readIndustryLine(research,"INDUSTRY JOB id=job-l3 recipe=research-pulse-laser revision=1 phase=active remaining-ms=2400000 blueprint=bp-g4-1 output=none level=2 expected-level=2 next-level=3 policy=1 fee=1000 duration-ms=2400000 source-original=bp-g4-1 acquired-event=unknown")&&readIndustryLine(research,"INDUSTRY END"),"full forty-minute level-three work fits the bounded read model");
  check(research.industryView.jobs[0].remainingMs==2400000,"research duration is never truncated to former twelve-minute bound");
  check(readIndustryLine(research,"INDUSTRY META station=KEPLER offset=0 next-page=end total=1")&&!readIndustryLine(research,"INDUSTRY JOB id=job-bad recipe=pulse-laser revision=1 phase=active remaining-ms=720000 blueprint=bp-g4-1 output=eq-one level=1 expected-level=0 next-level=0 policy=1 fee=40 duration-ms=720000 source-original=bp-g4-1 acquired-event=unknown"),"researched manufacturing must expose its correct pinned duration");
  if (!failures) std::cout << "UI model tests passed\n";
  return failures == 0 ? 0 : 1;
}
