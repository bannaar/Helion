#include "client/acceptance_driver.h"

#include <SDL2/SDL.h>
#include <filesystem>
#include <iostream>
#include <unistd.h>

int main() {
  using namespace helion::client;
  if (SDL_Init(SDL_INIT_EVENTS) != 0) return 1;
  const auto directory = std::filesystem::temp_directory_path() /
    ("helion-driver-unit-" + std::to_string(getpid()));
  AcceptanceDriver driver(AcceptanceDriver::Phase::journey, directory.string());
  View view;
  view.commandReady = view.authenticated = true;
  view.ui.connected = view.ui.authenticated = view.ui.docked = true;
  view.ui.screen = UiScreen::account;
  double now = 1;
  const auto tick = [&] {
    driver.tick(view, 960, 600, now++);
    driver.consumeCapture();
    int clicks = 0;
    SDL_Event event{};
    while (SDL_PollEvent(&event)) clicks += event.type == SDL_MOUSEBUTTONDOWN;
    return clicks;
  };
  int failures = 0;
  const auto check = [&](bool condition, const char* message) {
    if (!condition) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
  };
  tick(); // create
  view.ui.screen = UiScreen::help;
  tick(); tick(); // capture, dismiss
  view.ui.career.introDismissed = true;
  view.ui.screen = UiScreen::station;
  tick(); // mission navigation
  view.ui.screen = UiScreen::mission;
  tick(); // accept
  view.ui.missionStage = 1;
  tick(); tick(); // capture, station navigation
  view.ui.screen = UiScreen::station;
  tick(); // launch
  view.ship.docked = false; view.ship.cargo = 1;
  tick(); tick(); // mining capture, return leg
  view.ship.docked = true;
  tick(); // inventory navigation; docking alone is not delivery
  view.ui.screen = UiScreen::outfitting; view.ui.inventoryKnown = true;
  tick(); // toggle storage
  view.ui.inventoryPanel = true; view.ui.cargoResources[0] = 1;
  tick(); tick(); // capture, store
  view.ui.cargoResources[0] = 0; view.ui.stationResources[0] = 1;
  tick(); tick(); // capture, withdraw
  view.ui.cargoResources[0] = 1; view.ui.stationResources[0] = 0;
  tick(); tick(); // capture, toggle catalogue
  view.ui.inventoryPanel = false; tick(); // market navigation
  view.ui.screen = UiScreen::market; view.ui.inventoryKnown = true;
  view.ui.commandPending = true;
  check(tick() == 0, "pending metadata blocks the explicit ore sale");
  view.ui.commandPending = false;
  check(tick() == 2, "ore selection and sell-all happen once");
  for (int i = 0; i < 3; ++i) check(tick() == 0, "sale ACK gap never repeats the sale");
  view.ship.cargo = 0; view.ui.oreDelivered = true;
  tick(); // committed sale allows mission navigation
  view.ui.screen = UiScreen::mission;
  view.ui.commandPending = true;
  check(tick() == 0, "pending UI action prevents initial turn-in");
  view.ui.commandPending = false;
  check(tick() == 2, "ready turn-in clicks row and action once");
  // ACK has arrived but the separately requested authoritative metadata is
  // delayed. This is a semantic sequence, not a wall-clock timing test.
  for (int i = 0; i < 5; ++i)
    check(tick() == 0, "ACK-to-refresh gap must not replay turn-in");
  view.ui.missionStage = 2;
  check(tick() == 0, "completion captured before next action");
  check(tick() == 2, "fresh completion allows the next contract");
  view.ui.career.supply = 1;
  tick(); tick(); // supply capture, station navigation
  view.ui.screen = UiScreen::station;
  tick(); // launch toward Cinder
  view.ship.station = 1;
  tick(); // docked Cinder -> market
  view.ui.screen = UiScreen::market;
  tick(); // buy parts
  view.ship.parts = 2; view.ui.career.purchased = 2;
  tick(); tick(); // capture, station navigation
  view.ui.screen = UiScreen::station;
  tick(); // launch toward Kepler
  view.ship.station = 0;
  tick(); // docked Kepler -> mission
  view.ui.screen = UiScreen::mission; view.ui.missionSelected = 1;
  tick(); // turn in supply
  view.ui.career.supply = 2;
  tick(); // station navigation
  view.ui.screen = UiScreen::station;
  tick(); // outfitting navigation
  view.ui.screen = UiScreen::outfitting;
  tick(); // buy laser
  view.ui.ownedModules.push_back("pulse-laser");
  tick(); // fit laser
  view.ui.fittedModules[3] = "pulse-laser";
  tick(); tick(); // capture, mission navigation
  view.ui.screen = UiScreen::mission;
  view.ui.commandPending = true; // F5's CAREER request is still outstanding
  check(tick() == 0, "mission navigation refresh prevents disabled contract activation");
  view.ui.commandPending = false;
  check(tick() == 2, "response contract is activated once its navigation gate opens");
  check(tick() == 0, "contract activation awaits authoritative state without replay");
  view.ui.career.response = 1;
  tick(); // authoritative acceptance -> station navigation
  check(!driver.failed(), "driver remains valid throughout delayed refresh");
  std::filesystem::remove_all(directory);
  SDL_Quit();
  return failures ? 1 : 0;
}
