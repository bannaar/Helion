#include "client/acceptance_driver.h"

#include "client/cockpit.h"
#include "client/ui.h"
#include "shared/career.h"
#include "shared/industry.h"

#include <SDL2/SDL.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>

namespace helion::client {
namespace {
constexpr const char* kUser = "acceptance_pilot";
constexpr const char* kPassword = "Kepler-Accept-2026";
constexpr double kStageTimeout = 45.0;
constexpr double kSoakStageTimeout = 60.0;

void pushKey(Uint32 type, SDL_Keycode key) {
  SDL_Event event{};
  event.type = type;
  event.key.type = type;
  event.key.state = type == SDL_KEYDOWN ? SDL_PRESSED : SDL_RELEASED;
  event.key.keysym.sym = key;
  event.key.keysym.scancode = SDL_GetScancodeFromKey(key);
  SDL_PushEvent(&event);
}
}

AcceptanceDriver::AcceptanceDriver(Phase phase, std::string captureDirectory, double soakSeconds)
    : phase_(phase), captureDirectory_(std::move(captureDirectory)), soakSeconds_(soakSeconds) {
  if (!captureDirectory_.empty()) std::filesystem::create_directories(captureDirectory_);
}

void AcceptanceDriver::advance(int next, double now) {
  stage_ = next;
  stageStarted_ = now;
  nextAction_ = now + 0.18;
}

void AcceptanceDriver::fail(std::string reason) {
  if (failed_) return;
  failed_ = true;
  failure_ = std::move(reason);
  setFlightKeys(false, false, false, true);
  std::cerr << "ACCEPTANCE FAIL stage=" << stage_ << " reason=" << failure_ << '\n';
}

std::string AcceptanceDriver::consumeCapture() {
  std::string result = std::move(pendingCapture_);
  pendingCapture_.clear();
  return result;
}

bool AcceptanceDriver::capture(std::string name) {
  if (captured_.count(name)) return true;
  if (!pendingCapture_.empty()) return false;
  pendingCapture_ = captureDirectory_ + "/" + name + ".bmp";
  captured_.insert(std::move(name));
  return false;
}

void AcceptanceDriver::click(const UiState& ui, UiControlId id, int index, int width, int height) {
  const auto controls = buildUiControls(ui);
  const auto found = std::find_if(controls.begin(), controls.end(), [=](const UiControl& control) {
    return control.id == id && (index < 0 || control.index == index);
  });
  if (found == controls.end()) { fail("control-not-rendered:" + uiControlName(id)); return; }
  const auto layout = hudLayout(width, height);
  const int x = static_cast<int>(layout.originX + (found->rect.x + found->rect.width * 0.5f) * layout.scale);
  const int y = static_cast<int>(layout.originY + (found->rect.y + found->rect.height * 0.5f) * layout.scale);
  SDL_Event down{};
  down.type = SDL_MOUSEBUTTONDOWN; down.button.button = SDL_BUTTON_LEFT;
  down.button.state = SDL_PRESSED; down.button.x = x; down.button.y = y;
  SDL_Event up = down;
  up.type = SDL_MOUSEBUTTONUP; up.button.type = SDL_MOUSEBUTTONUP; up.button.state = SDL_RELEASED;
  SDL_PushEvent(&down);
  SDL_PushEvent(&up);
}

void AcceptanceDriver::type(std::string_view text) {
  for (std::size_t offset = 0; offset < text.size();) {
    SDL_Event event{};
    event.type = SDL_TEXTINPUT;
    const std::size_t count = std::min<std::size_t>(text.size() - offset, sizeof(event.text.text) - 1);
    std::copy_n(text.data() + offset, count, event.text.text);
    event.text.text[count] = '\0';
    SDL_PushEvent(&event);
    offset += count;
  }
}

void AcceptanceDriver::tap(SDL_Keycode key) {
  pushKey(SDL_KEYDOWN, key);
  pushKey(SDL_KEYUP, key);
}

void AcceptanceDriver::setFlightKeys(bool forward, bool left, bool right, bool brake) {
  const auto update = [](bool desired, bool& current, SDL_Keycode key) {
    if (desired == current) return;
    pushKey(desired ? SDL_KEYDOWN : SDL_KEYUP, key);
    current = desired;
  };
  update(forward, forward_, SDLK_w);
  update(left, left_, SDLK_a);
  update(right, right_, SDLK_d);
  update(brake, brake_, SDLK_s);
}

void AcceptanceDriver::navigate(const View& view, double x, double y) {
  const double dx = x - view.ship.x;
  const double dy = y - view.ship.y;
  const double distance = std::hypot(dx, dy);
  const double desired = std::atan2(-dx, dy);
  const double delta = std::remainder(desired - view.ship.yaw, 2.0 * flight::kPi);
  const bool brake = distance < 58.0 || std::abs(delta) > 0.75;
  const bool thrust = distance > 42.0 && std::abs(delta) < 0.34;
  setFlightKeys(thrust, delta > 0.08, delta < -0.08, brake);
}

void AcceptanceDriver::tick(const View& view, int width, int height, double now) {
  if (!enabled() || done_ || failed_) return;
  // Automation must acquire real SDL focus, never override the production
  // focused/input guards. A busy interactive desktop can take focus away.
  if (now >= nextFocusRequest_) {
    if (auto* window = SDL_GL_GetCurrentWindow(); window &&
        !(SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS)) {
      SDL_RaiseWindow(window);
#if SDL_VERSION_ATLEAST(2, 0, 5)
      SDL_SetWindowInputFocus(window);
#endif
    }
    nextFocusRequest_ = now + 1.0;
  }
  // The production controller releases held controls on menu/dock/loss entry.
  // Keep the test driver's physical-key model in step, so the next flight leg
  // presses keys again rather than relying on a latch that was intentionally cleared.
  if (!view.engine.flightInputAllowed()) setFlightKeys(false, false, false, false);
  else {
    const auto& input = view.engine.input();
    forward_ = forward_ && input.heldForward;
    left_ = left_ && input.heldLeft;
    right_ = right_ && input.heldRight;
    brake_ = brake_ && input.heldBrake;
  }
  if (phase_ == Phase::journey && stage_ == 6 && !focusCycleExercised_ &&
      view.engine.input().heldForward) {
    SDL_Event event{};
    event.type = SDL_WINDOWEVENT;
    event.window.event = SDL_WINDOWEVENT_FOCUS_LOST;
    SDL_PushEvent(&event);
    event.window.event = SDL_WINDOWEVENT_FOCUS_GAINED;
    SDL_PushEvent(&event);
    focusCycleExercised_ = true;
    std::cout << "ACCEPTANCE INPUT focus-cycle=1" << std::endl;
  }
  if (stageStarted_ == 0) stageStarted_ = now;
  const double researchTimeout=stage_==6?660.0:stage_==10?120.0:stage_==14?750.0:kStageTimeout;
  if (now - stageStarted_ > (phase_ == Phase::research ? researchTimeout : phase_ == Phase::industry && stage_ == 11 ? 780.0 : (phase_ == Phase::hud || phase_ == Phase::art || phase_ == Phase::scene) ? soakSeconds_ + 60.0 : phase_ == Phase::soak ? kSoakStageTimeout : kStageTimeout)) {
    fail("stage-timeout:x=" + std::to_string(static_cast<int>(view.ship.x)) +
         ":y=" + std::to_string(static_cast<int>(view.ship.y)) +
         ":speed=" + std::to_string(static_cast<int>(flight::speed(view.ship))) +
         ":hull=" + std::to_string(view.ship.hull) +
         ":destroyed=" + std::to_string(view.ship.destroyed) +
         ":contacts=" + std::to_string(view.contacts.size()) +
         ":target=" + (view.targetId.empty() ? std::string("none") : view.targetId) +
         ":cooldown=" + std::to_string(view.ship.weaponCooldown) +
         ":yaw=" + std::to_string(view.ship.yaw) +
         ":screen=" + std::to_string(static_cast<int>(view.ui.screen)) +
         ":station=" + std::to_string(view.ship.station) +
         ":parts=" + std::to_string(view.ship.parts) +
         ":supply=" + std::to_string(view.ui.career.supply) +
         ":mission-selected=" + std::to_string(view.ui.missionSelected) +
         ":pending=" + std::to_string(view.ui.commandPending) +
         ":engine=" + engineStateName(view.engine.state()) +
         ":held=" + std::to_string(view.engine.input().heldForward) +
           std::to_string(view.engine.input().heldLeft) + std::to_string(view.engine.input().heldRight) +
           std::to_string(view.engine.input().heldBrake) +
         ":driver-held=" + std::to_string(forward_) + std::to_string(left_) +
           std::to_string(right_) + std::to_string(brake_) +
         ":status=" + view.ui.statusMessage.substr(0, 80));
    return;
  }
  // Navigation itself can queue CAREER/OUTFIT/FLIGHT refreshes. A visible new
  // screen is not proof its command gate is open. Wait before injecting any
  // next action; otherwise disabled controls drop a click while the driver
  // advances permanently. The existing stage deadline still bounds this wait.
  if (now < nextAction_ || view.ui.commandPending) return;

  if (phase_ == Phase::hud || phase_ == Phase::art || phase_ == Phase::scene) {
    // Presentation acceptance only: ordinary SDL controls, loopback TLS and a
    // fresh invited synthetic commander. No grants or authoritative fixtures.
    if (view.ship.destroyed) { fail("hud-ship-disabled"); return; }
    if (stage_ >= 12 && view.ship.hull < (phase_ == Phase::scene ? 20 : view.ship.maxHull / 2)) {
      fail("hud-damage-abort"); return;
    }
    const auto resize = [](bool native) {
      if (auto* window = SDL_GL_GetCurrentWindow()) {
        if (SDL_SetWindowFullscreen(window, native ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0)
          return false;
        if (!native) SDL_SetWindowSize(window, 960, 600);
        return true;
      }
      return false;
    };
    const auto screenCapture = [&](const char* name) { return capture(name); };
    if (phase_ == Phase::scene && stage_ >= 17) {
      // This bounded visual route uses only ordinary production SDL controls.
      // View coordinates/hull are observations of server-authoritative snapshots.
      const double stationRange = std::hypot(view.ship.x, view.ship.y);
      const auto& rock = flight::kRocks[0];
      const double rockRange = std::hypot(view.ship.x - rock.x, view.ship.y - rock.y);
      switch (stage_) {
        case 17:
          setFlightKeys(false, false, false, true);
          if (!screenCapture("scene-grid-off-native")) return;
          std::cout << "SCENE VIEWPORT width=" << width << " height=" << height << std::endl;
          tap(SDLK_b); advance(18, now); return;
        case 18:
          if (!screenCapture("scene-grid-on-native")) return;
          tap(SDLK_b);
          if (!resize(false)) { fail("scene-minimum-resize-failed"); return; }
          advance(19, now); nextAction_ = now + .3; return;
        case 19:
          if (!screenCapture("scene-grid-off-min")) return;
          tap(SDLK_b); advance(20, now); return;
        case 20:
          if (!screenCapture("scene-grid-on-min")) return;
          tap(SDLK_b);
          if (!resize(true)) { fail("scene-native-resize-failed"); return; }
          advance(21, now); nextAction_ = now + .3; return;
        case 21:
          // Launch is at100 units, outside the unchanged85-unit docking range.
          if (stationRange <= flight::kDockRange) { fail("scene-launch-range"); return; }
          tap(SDLK_f); advance(22, now); nextAction_ = now + .4; return;
        case 22: {
          const bool rejected = std::any_of(view.log.begin(), view.log.end(), [](const auto& line) {
            return line.find("station-out-of-range") != std::string::npos;
          });
          if (!rejected || view.ship.docked) return;
          if (!screenCapture("scene-dock-range-warning-native")) return;
          std::cout << "SCENE DOCK rejected-outside=1 range=" << stationRange << std::endl;
          advance(23, now); return;
        }
        case 23:
          if (view.time >= view.damageUntil || view.ship.hull >= view.ship.maxHull) return;
          if (!screenCapture("scene-damage-native")) return;
          std::cout << "SCENE DAMAGE natural=1 hull=" << view.ship.hull << " size=native" << std::endl;
          if (!resize(false)) { fail("scene-minimum-resize-failed"); return; }
          advance(24, now); nextAction_ = now + .25; return;
        case 24:
          if (view.time >= view.damageUntil) return;
          if (!screenCapture("scene-damage-min")) return;
          std::cout << "SCENE DAMAGE natural=1 hull=" << view.ship.hull << " size=min" << std::endl;
          if (!resize(true)) { fail("scene-native-resize-failed"); return; }
          advance(25, now); nextAction_ = now + .25; return;
        case 25: {
          navigate(view, rock.x, rock.y);
          if (view.thrust && !screenCapture("scene-thrust-native")) return;
          if (rockRange < 100 && !screenCapture("scene-asteroids-native")) return;
          const double desired = std::atan2(-(rock.x-view.ship.x), rock.y-view.ship.y);
          const double delta = std::remainder(desired - view.ship.yaw, 2 * flight::kPi);
          if (rockRange < 80 && std::abs(delta) < .12)
            setFlightKeys(true, false, false, false);
          if (rockRange <= rock.radius + 12.5) {
            setFlightKeys(false, false, false, true);
            std::cout << "SCENE COLLISION observed=1 range=" << rockRange
                      << " boundary=" << rock.radius + 12 << " hull=" << view.ship.hull << std::endl;
            advance(26, now); return;
          }
          return;
        }
        case 26:
          setFlightKeys(false, false, false, true);
          if (!screenCapture("scene-collision-native")) return;
          if (!resize(false)) { fail("scene-minimum-resize-failed"); return; }
          advance(27, now); nextAction_ = now + .25; return;
        case 27:
          if (!screenCapture("scene-asteroids-min")) return;
          advance(28, now); return;
        case 28:
          navigate(view, 0, 55);
          if (view.thrust && !screenCapture("scene-thrust-min")) return;
          if (stationRange < 180 && stationRange > 85 && !screenCapture("scene-approach-min")) return;
          if (stationRange < 80 && flight::speed(view.ship) < 30) {
            setFlightKeys(false, false, false, true);
            if (!screenCapture("scene-dock-marker-min")) return;
            if (!resize(true)) { fail("scene-native-resize-failed"); return; }
            advance(29, now); nextAction_ = now + .25; return;
          }
          return;
        case 29:
          setFlightKeys(false, false, false, true);
          if (!screenCapture("scene-dock-marker-native")) return;
          if (stationRange > flight::kDockRange) { fail("scene-dock-drifted-outside"); return; }
          std::cout << "SCENE DOCK request-inside=1 range=" << stationRange << std::endl;
          tap(SDLK_f); advance(30, now); return;
        case 30:
          if (!view.ship.docked || view.ship.station != 0) return;
          if (!screenCapture("scene-docked-native")) return;
          std::cout << "SCENE DOCK accepted-inside=1 x=" << view.ship.x << " y=" << view.ship.y << std::endl;
          setFlightKeys(false, false, false, false);
          done_ = true;
          std::cout << "ACCEPTANCE PASS phase=scene" << std::endl; return;
      }
      return;
    }
    switch (stage_) {
      case 0:
        if (view.ui.screen != UiScreen::account || !view.commandReady) return;
        click(view.ui, UiControlId::accountName, -1, width, height); type("hudpilot");
        click(view.ui, UiControlId::accountPassword, -1, width, height); type(kPassword);
        click(view.ui, UiControlId::accountCreate, -1, width, height); advance(1, now); return;
      case 1:
        if (!view.authenticated || view.ui.screen != UiScreen::help) return;
        click(view.ui, UiControlId::introDismiss, -1, width, height); advance(2, now); return;
      case 2:
        if (view.ui.screen != UiScreen::station || !screenCapture("station-min")) return;
        tap(SDLK_F6); advance(3, now); return;
      case 3:
        if (view.ui.screen != UiScreen::outfitting || !view.ui.inventoryKnown || !screenCapture("fitting-min")) return;
        tap(SDLK_i); advance(4, now); return;
      case 4:
        if (!view.ui.inventoryPanel || !screenCapture("inventory-min")) return;
        tap(SDLK_g); advance(5, now); return;
      case 5:
        if (!view.ui.industryPanel || !view.ui.industryKnown || view.ui.industryLoading || !screenCapture("industry-min")) return;
        tap(SDLK_ESCAPE); tap(SDLK_F1); advance(6, now); return;
      case 6:
        if (view.ui.screen != UiScreen::station) return;
        if (!resize(true)) { fail("hud-fullscreen-failed"); return; }
        advance(7, now); nextAction_ = now + .5; return;
      case 7:
        if (!screenCapture("station-native")) return;
        tap(SDLK_F6); advance(8, now); return;
      case 8:
        if (view.ui.screen != UiScreen::outfitting) return;
        if (view.ui.industryPanel) { tap(SDLK_g); nextAction_ = now + .3; return; }
        if (view.ui.inventoryPanel) { tap(SDLK_i); nextAction_ = now + .3; return; }
        if (!screenCapture("fitting-native")) return;
        tap(SDLK_i); advance(9, now); return;
      case 9:
        if (!view.ui.inventoryPanel || !screenCapture("inventory-native")) return;
        tap(SDLK_g); advance(10, now); return;
      case 10:
        if (!view.ui.industryPanel || view.ui.industryLoading || !screenCapture("industry-native")) return;
        tap(SDLK_ESCAPE); tap(SDLK_F1); advance(11, now); return;
      case 11:
        if (view.ui.screen != UiScreen::station) return;
        click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(12, now); return;
      case 12:
        if (view.ship.docked || !screenCapture("flight-native-normal")) return;
        tap(SDLK_TAB); advance(13, now); return;
      case 13:
        if (view.targetId.empty() || !screenCapture("flight-native-target")) return;
        tap(SDLK_h); advance(14, now); return;
      case 14:
        if (!screenCapture("flight-native-details")) return;
        tap(SDLK_h);
        if (!resize(false)) { fail("hud-windowed-failed"); return; }
        advance(15, now); nextAction_ = now + .5; return;
      case 15:
        if (!screenCapture("flight-min-normal")) return;
        tap(SDLK_h); advance(16, now); return;
      case 16:
        if (!screenCapture("flight-min-details")) return;
        tap(SDLK_h);
        if (!resize(true)) { fail("hud-fullscreen-failed"); return; }
        advance(17, now); nextAction_ = now + .5; return;
      case 17: case 18: case 19: {
        if (phase_ == Phase::art && !artDamageSeen_) {
          // Ordinary NPC approach/fire, only in this disposable short route.
          // No damage fixture, save edit or change to the benchmark route.
          setFlightKeys(false, false, false, true);
          if (now - stageStarted_ > 25) { fail("art-no-natural-damage"); return; }
          if (view.time >= view.damageUntil || view.ship.hull >= view.ship.maxHull) return;
          if (!screenCapture("art-damage-native")) return;
          artDamageSeen_ = true;
          std::cout << "ART DAMAGE actual-npc=1 hull=" << view.ship.hull << std::endl;
        }
        const double x[] = {-150, -600, -750};
        const double y[] = {-40, -160, -600};
        const int leg = stage_ - 17;
        navigate(view, x[leg], y[leg]);
        if (phase_ == Phase::art && !artTurnSeen_ && view.thrust && std::abs(view.ship.yaw) > .4) {
          if (!screenCapture("art-thrust-turn-native")) return;
          artTurnSeen_ = true;
          std::cout << "ART TURN yaw=" << view.ship.yaw << " thrust=1" << std::endl;
        }
        if (std::hypot(view.ship.x - x[leg], view.ship.y - y[leg]) < 65) {
          advance(stage_ + 1, now);
          if (stage_ == 20) { soakStarted_ = now + 15; industryVein_ = 0; }
        }
        return;
      }
      case 20: {
        // Stay inside the sector, clear of the known asteroid hulls. Pulse
        // thrust conserves the unchanged starter fuel supply for five minutes.
        const double x[] = {-780, -540, -540, -780};
        const double y[] = {-620, -620, -840, -840};
        if (std::hypot(view.ship.x - x[industryVein_], view.ship.y - y[industryVein_]) < 70)
          industryVein_ = (industryVein_ + 1) % 4;
        navigate(view, x[industryVein_], y[industryVein_]);
        if (std::fmod(now, 4.0) > .9) setFlightKeys(false, left_, right_, brake_);
        if (now < soakStarted_) return;
        if (baselineCredits_ < 0) {
          if (!screenCapture("flight-benchmark-start")) return;
          baselineCredits_ = view.credits;
          std::cout << "HUD BENCHMARK START width=" << width << " height=" << height
                    << " seconds=" << soakSeconds_ << std::endl;
        }
        if (now - industryStarted_ >= 1) {
          std::cout << "HUD FLIGHT t=" << now - soakStarted_ << " x=" << view.ship.x
                    << " y=" << view.ship.y << " hull=" << view.ship.hull
                    << " fuel=" << view.ship.fuel << " speed=" << flight::speed(view.ship) << std::endl;
          industryStarted_ = now;
        }
        if (now - soakStarted_ < soakSeconds_) return;
        if (!screenCapture("flight-benchmark-end")) return;
        std::cout << "HUD BENCHMARK END elapsed=" << now - soakStarted_ << std::endl;
        if (phase_ == Phase::art) {
          if (!artDamageSeen_ || !artTurnSeen_) { fail("art-missing-flight-feedback"); return; }
          if (!resize(false)) { fail("art-minimum-resize-failed"); return; }
          advance(21, now); nextAction_ = now + .5; return;
        }
        setFlightKeys(false, false, false, true);
        done_ = true;
        std::cout << "ACCEPTANCE PASS phase=hud" << std::endl; return;
      }
      case 21:
        navigate(view, -780, -620);
        if (!view.thrust || !screenCapture("art-thrust-min")) return;
        setFlightKeys(false, false, false, true);
        done_ = true;
        std::cout << "ACCEPTANCE PASS phase=art" << std::endl; return;
    }
    return;
  }

  if(phase_==Phase::research || phase_==Phase::researchFixture) {
    // Full-duration G4 route: ordinary SDL actions only. The harness seeds
    // synthetic starting holdings before this process. Only the separately
    // labelled researchFixture branch permits offline progress fixtures.
    const bool fixture=phase_==Phase::researchFixture;
    const int fixtureStep=fixture?static_cast<int>(soakSeconds_):1;
    const auto fixtureDone=[&]{done_=true;std::cout<<"ACCEPTANCE PASS phase=research-fixture step="<<fixtureStep<<" ACCELERATED / OFFLINE REMAINING-TIME FIXTURE ONLY"<<std::endl;};
    const auto tab=[&](int n){if(view.ui.industryTab==n)return true;click(view.ui,UiControlId::industryTab,n,width,height);nextAction_=now+.2;return false;};
    const auto& s=view.ui.industryView;
    const auto latest=[&](std::string_view recipe)->const industry::Job* {for(auto i=s.jobs.rbegin();i!=s.jobs.rend();++i)if(i->recipe==recipe)return &*i;return nullptr;};
    const auto selectJob=[&](const industry::Job& j){
      if(!tab(2))return false;
      for(std::size_t n=0;n<s.jobs.size();++n)if(s.jobs[n].id==j.id){click(view.ui,UiControlId::industryRow,static_cast<int>(n),width,height);return true;}
      return false;
    };
    const auto timedReady=[&](const industry::Job& j,std::int64_t expected){
      if(j.durationMs!=expected){fail("research-pinned-duration");return false;}
      if(j.phase!="ready")return false;
      if(fixture){std::cout<<"RESEARCH FIXTURE ACCELERATED ready="<<j.recipe<<" duration-ms="<<j.durationMs<<std::endl;return true;}
      const double elapsed=now-industryStarted_;
      if(elapsed+.05<expected/1000.0){fail("research-early-completion");return false;}
      std::cout<<"RESEARCH TIMED ready="<<j.recipe<<" elapsed="<<elapsed<<" duration-ms="<<j.durationMs<<std::endl;
      return true;
    };
    if(view.ui.industryLoading)return;
    switch(stage_) {
      case 0:
        if(view.ui.screen!=UiScreen::account||!view.commandReady||!view.ui.industryResearchNegotiated)return;
        click(view.ui,UiControlId::accountName,-1,width,height);type("g4research");
        click(view.ui,UiControlId::accountPassword,-1,width,height);type(kPassword);
        click(view.ui,UiControlId::accountLogin,-1,width,height);advance(1,now);return;
      case 1:
        if(!view.authenticated||!view.ui.careerKnown)return;
        if(!view.ui.career.introDismissed){if(view.ui.screen==UiScreen::help)click(view.ui,UiControlId::introDismiss,-1,width,height);nextAction_=now+.4;return;}
        if((!fixture||fixtureStep==1)&&view.credits!=50000){fail("research-starting-credit-fixture");return;}
        tap(SDLK_F6);advance(2,now);return;
      case 2:
        if(view.ui.screen!=UiScreen::outfitting||!view.ui.industryKnown)return;
        click(view.ui,UiControlId::industryToggle,-1,width,height);advance(fixture&&fixtureStep>1?18:3,now);return;
      case 3:
        if(!tab(1))return;
        click(view.ui,UiControlId::industryBuyOriginal,-1,width,height);advance(4,now);return;
      case 4:
        if(s.blueprints.size()!=1||!s.blueprints[0].original||view.credits!=35000)return;
        researchOriginal_=s.blueprints[0].id;
        click(view.ui,UiControlId::industryRow,0,width,height);advance(5,now);return;
      case 5:
        if(!tab(4)||view.ui.industryBlueprint!=researchOriginal_)return;
        if(!capture("research-original-level-zero"))return;
        click(view.ui,UiControlId::industryResearch,-1,width,height);industryStarted_=now;
        std::cout<<(fixture?"RESEARCH FIXTURE ACCELERATED start=":"RESEARCH TIMED start=")<<"research-pulse-laser at="<<now<<" duration-ms=600000"<<std::endl;advance(6,now);return;
      case 6: {
        const auto* j=latest("research-pulse-laser");if(!j)return;
        if(j->phase=="active"&&!capture("research-active-level-one"))return;
        if(fixture&&fixtureStep==1&&j->phase=="active") {
          if(j->durationMs!=600000||j->expectedLevel!=0||j->nextLevel!=1){fail("research-fixture-accepted-snapshot");return;}
          fixtureDone();return;
        }
        if(j->phase!="ready")return;
        if(!industry::blueprintLocked(s,researchOriginal_)){fail("research-ready-original-unlocked");return;}
        if(!selectJob(*j)||!capture("research-ready-level-one"))return;
        if(!timedReady(*j,600000))return;
        industryJob_=j->id;advance(7,now);return;
      }
      case 7:
        click(view.ui,UiControlId::industryClaim,-1,width,height);advance(8,now);return;
      case 8: {
        const auto* j=latest("research-pulse-laser");if(!j||j->phase!="claimed"||s.blueprints.size()!=1||s.blueprints[0].researchLevel!=1||view.credits!=34750)return;
        if(industry::blueprintLocked(s,researchOriginal_)){fail("research-claim-lock-not-released");return;}
        if(!tab(4)||!capture("research-level-one-claimed"))return;
        advance(9,now);return;
      }
      case 9:
        if(!tab(1))return;
        click(view.ui,UiControlId::industryRow,0,width,height);click(view.ui,UiControlId::industryCopy,-1,width,height);industryStarted_=now;
        std::cout<<(fixture?"RESEARCH FIXTURE ACCELERATED start=":"RESEARCH TIMED start=")<<"copy-pulse-laser at="<<now<<" duration-ms=60000"<<std::endl;advance(10,now);return;
      case 10: {
        const auto* j=latest("copy-pulse-laser");if(!j)return;
        if(fixture&&fixtureStep==2&&j->phase=="active") {
          if(j->durationMs!=60000||j->researchLevel!=1||j->sourceOriginal!=researchOriginal_){fail("research-fixture-copy-snapshot");return;}
          if(!capture("research-fixture-copy-active"))return;
          fixtureDone();return;
        }
        if(j->phase!="ready")return;
        if(j->researchLevel!=1||j->sourceOriginal!=researchOriginal_){fail("research-copy-job-snapshot");return;}
        if(!selectJob(*j)||!capture("research-copy-ready"))return;
        if(!timedReady(*j,60000))return;
        advance(11,now);return;
      }
      case 11:
        click(view.ui,UiControlId::industryClaim,-1,width,height);advance(12,now);return;
      case 12:
        if(s.blueprints.size()!=2||!tab(1))return;
        for(std::size_t n=0;n<s.blueprints.size();++n)if(!s.blueprints[n].original) {
          const auto& b=s.blueprints[n];if(b.researchLevel!=1||b.sourceOriginal!=researchOriginal_||b.runs!=1){fail("research-inherited-copy-snapshot");return;}
          researchCopy_=b.id;click(view.ui,UiControlId::industryRow,static_cast<int>(n),width,height);
          if(!capture("research-inherited-copy"))return;
          advance(13,now);return;
        }return;
      case 13:
        if(!tab(0))return;
        if(view.ui.scrollOffset<6){click(view.ui,UiControlId::industryNext,-1,width,height);nextAction_=now+.2;return;}
        if(view.ui.industryBlueprint!=researchCopy_){fail("research-assembly-copy-selection");return;}
        click(view.ui,UiControlId::industryRow,11,width,height);click(view.ui,UiControlId::industryStart,-1,width,height);industryStarted_=now;
        std::cout<<(fixture?"RESEARCH FIXTURE ACCELERATED start=":"RESEARCH TIMED start=")<<"pulse-laser at="<<now<<" duration-ms=684000"<<std::endl;advance(14,now);return;
      case 14: {
        const auto* j=latest("pulse-laser");if(!j)return;
        if(fixture&&fixtureStep==3&&j->phase=="active") {
          if(j->durationMs!=684000||j->researchLevel!=1||j->blueprint!=researchCopy_||j->sourceOriginal!=researchOriginal_){fail("research-fixture-assembly-snapshot");return;}
          if(!capture("research-fixture-assembly-active"))return;
          fixtureDone();return;
        }
        if(j->phase!="ready")return;
        if(j->researchLevel!=1||j->sourceOriginal!=researchOriginal_||j->blueprint!=researchCopy_){fail("research-assembly-snapshot");return;}
        if(!selectJob(*j)||!capture("research-assembly-ready"))return;
        if(!timedReady(*j,684000))return;
        advance(15,now);return;
      }
      case 15:
        click(view.ui,UiControlId::industryClaim,-1,width,height);advance(16,now);return;
      case 16: {
        const auto* j=latest("pulse-laser");if(!j||j->phase!="claimed"||view.credits!=34660)return;
        if(s.blueprints.size()!=1||!s.blueprints[0].original||s.blueprints[0].researchLevel!=1||s.jobs.size()!=3||std::any_of(s.jobs.begin(),s.jobs.end(),[](const auto& job){return job.phase!="claimed";})){fail("research-final-conservation");return;}
        int lasers=0;for(const auto& e:view.ui.inventoryAssets)if(e.definition=="pulse-laser"){++lasers;if(e.id!=j->output){fail("research-output-identity");return;}}
        if(lasers!=1)return;
        if(!capture("research-laser-claimed"))return;
        if(auto* window=SDL_GL_GetCurrentWindow();!window||SDL_SetWindowFullscreen(window,SDL_WINDOW_FULLSCREEN_DESKTOP)!=0){fail("research-native-resize");return;}
        advance(17,now);nextAction_=now+.4;return;
      }
      case 17:
        if(!capture("research-laser-claimed-native"))return;
        if(fixture){fixtureDone();return;}
        done_=true;std::cout<<"ACCEPTANCE PASS phase=research level=1 research-ms=600000 copy-ms=60000 assembly-ms=684000 credits=34660 viewport="<<width<<"x"<<height<<std::endl;return;
      case 18:
        if(!fixture||!tab(1))return;
        for(std::size_t n=0;n<s.blueprints.size();++n)if(s.blueprints[n].original) {
          researchOriginal_=s.blueprints[n].id;
          click(view.ui,UiControlId::industryRow,static_cast<int>(n),width,height);
          if(fixtureStep==4){const auto* j=latest("pulse-laser");if(!j){fail("research-fixture-resume-missing-assembly");return;}researchCopy_=j->blueprint;}
          advance(fixtureStep==2?6:fixtureStep==3?10:14,now);return;
        }
        fail("research-fixture-resume-missing-original");return;
      default:return;
    }
  }

  if (phase_ == Phase::industryOriginal) {
    // Separate fixture acceptance: each invocation uses a fresh real SDL/TLS
    // connection. The harness accelerates jobs OFFLINE between invocations.
    const int step=static_cast<int>(soakSeconds_);
    const auto finish=[&] {done_=true;std::cout<<"ACCEPTANCE PASS phase=industry-original step="<<step<<std::endl;};
    const auto tab=[&](int n) {if(view.ui.industryTab==n)return true;click(view.ui,UiControlId::industryTab,n,width,height);nextAction_=now+.2;return false;};
    const auto& s=view.ui.industryView;
    if(view.ui.industryLoading)return;
    switch(stage_) {
      case 0:
        if(view.ui.screen!=UiScreen::account || !view.commandReady)return;
        click(view.ui,UiControlId::accountName,-1,width,height);type("g3original");
        click(view.ui,UiControlId::accountPassword,-1,width,height);type(kPassword);
        click(view.ui,UiControlId::accountLogin,-1,width,height);advance(1,now);return;
      case 1:
        if(!view.authenticated || !view.ui.careerKnown)return;
        if(!view.ui.career.introDismissed) {
          if(view.ui.screen==UiScreen::help)click(view.ui,UiControlId::introDismiss,-1,width,height);
          nextAction_=now+.4;return;
        }
        tap(SDLK_F6);advance(2,now);return;
      case 2:
        if(view.ui.screen!=UiScreen::outfitting || !view.ui.industryKnown)return;
        click(view.ui,UiControlId::industryToggle,-1,width,height);advance(step==1?3:10,now);return;
      case 3:
        if(!tab(1))return;
        click(view.ui,UiControlId::industryBuyOriginal,-1,width,height);advance(4,now);return;
      case 4:
        if(s.blueprints.empty() || !s.blueprints[0].original || !tab(1))return;
        click(view.ui,UiControlId::industryRow,0,width,height);
        click(view.ui,UiControlId::industryCopy,-1,width,height);advance(5,now);return;
      case 5:
        if(s.jobs.empty() || s.jobs.back().phase!="active")return;
        if(step==1 && s.jobs.back().recipe!="copy-pulse-laser"){fail("wrong-original-copy-job");return;}
        finish();return;
      case 10:
        if(s.jobs.empty() || s.jobs.back().phase!="ready" || !tab(2))return;
        click(view.ui,UiControlId::industryRow,static_cast<int>(s.jobs.size())-1,width,height);
        click(view.ui,UiControlId::industryClaim,-1,width,height);advance(11,now);return;
      case 11:
        if(s.jobs.empty() || s.jobs.back().phase!="claimed")return;
        if(step==4){advance(20,now);return;}
        if(!tab(1))return;
        if(s.blueprints.size()!=2){fail("original-copy-ownership");return;}
        click(view.ui,UiControlId::industryRow,step==2?0:1,width,height);advance(12,now);return;
      case 12:
        if(!tab(0))return;
        if(view.ui.scrollOffset<6){click(view.ui,UiControlId::industryNext,-1,width,height);nextAction_=now+.2;return;}
        click(view.ui,UiControlId::industryRow,11,width,height);
        click(view.ui,UiControlId::industryStart,-1,width,height);advance(5,now);return;
      case 20:
        if(s.blueprints.size()!=1 || !s.blueprints[0].original){fail("original-reuse-copy-exhaustion");return;}
        if(!capture("industry-original-and-copy"))return;
        click(view.ui,UiControlId::industryToggle,-1,width,height);advance(21,now);return;
      case 21:
        click(view.ui,UiControlId::inventoryToggle,-1,width,height);advance(22,now);return;
      case 22: {
        if(!view.ui.inventoryPanel)return;
        int count=0,index=-1;
        for(std::size_t n=0;n<view.ui.inventoryAssets.size();++n)if(view.ui.inventoryAssets[n].definition=="pulse-laser"){++count;index=static_cast<int>(n);}
        if(count!=2){fail("original-copy-output-count");return;}
        click(view.ui,UiControlId::inventoryRow,index+3,width,height);click(view.ui,UiControlId::inventoryFit,-1,width,height);advance(23,now);return;
      }
      case 23:
        for(const auto& e:view.ui.inventoryAssets)if(e.definition=="pulse-laser" && e.slot=="hardpoint.1") {
          if(!capture("industry-original-copy-fitted"))return;
          finish();return;
        }return;
      default:return;
    }
  }

  if (phase_ == Phase::industryLegacy) {
    const auto emit = [&](const std::string& command) {if(!view.console)tap(SDLK_RETURN);type(command);tap(SDLK_RETURN);};
    const auto operation = [&](const std::string& command) {emit("/inventory " + std::to_string(view.ui.inventorySequence) + " " + command);};
    switch(stage_) {
      case 0:
        if(!view.commandReady)return;
        emit("/login g3legacy Kepler-Accept-2026");advance(1,now);return;
      case 1:
        if(!view.authenticated || !view.ui.industryKnown || !view.ui.inventoryKnown)return;
        tap(SDLK_F1);operation("START refine-alloy");advance(2,now);return;
      case 2:
        if(view.ui.industryView.jobs.empty())return;
        industryJob_=view.ui.industryView.jobs.back().id;
        operation("CANCEL " + industryJob_);advance(3,now);return;
      case 3:
        if(view.ui.industryView.jobs.empty() || view.ui.industryView.jobs.back().phase!="cancelled")return;
        operation("BLUEPRINT COPY");advance(4,now);return;
      case 4:
        if(view.ui.industryView.blueprints.size()!=1 || view.credits!=1449)return;
        if(!capture("industry-legacy-console"))return;
        done_=true;std::cout<<"ACCEPTANCE PASS phase=industry-legacy"<<std::endl;return;
    }
    return;
  }

  if (phase_ == Phase::industry || phase_ == Phase::industryMining) {
    // Real-time acceptance uses production SDL controls and the authoritative
    // read model only. No save edits, duration overrides or local job completion.
    static const char* route[] = {"refine-alloy","refine-alloy","refine-conductive",
      "refine-conductive","refine-conductive","refine-glass","refine-ceramic","refine-silicon",
      "casing","casing","optical-assembly","capacitor","capacitor","control-circuitry",
      "thermal-exchanger","conductive-assembly","conductive-assembly","pulse-laser"};
    const auto tab = [&](int index) {
      if (view.ui.industryTab == index) return true;
      click(view.ui, UiControlId::industryTab,index,width,height); nextAction_ = now + .2; return false;
    };
    const auto row = [&](int index) {
      if (index < view.ui.scrollOffset || index >= view.ui.scrollOffset + kIndustryVisibleRows) {
        click(view.ui, index < view.ui.scrollOffset ? UiControlId::industryPrevious : UiControlId::industryNext,-1,width,height);
        nextAction_ = now + .2; return false;
      }
      click(view.ui,UiControlId::industryRow,index,width,height);return true;
    };
    if (view.ui.screen == UiScreen::error) {fail("industry-server-error:" + view.ui.statusMessage);return;}
    if (stage_ >= 7 && stage_ <= 13 && view.ui.industryLoading) return;
    const auto& state = view.ui.industryView;
    const auto current = std::find_if(state.jobs.begin(),state.jobs.end(),[&](const auto& j){return j.id == industryJob_;});
    switch(stage_) {
      case 0:
        if (view.ui.screen != UiScreen::account || !view.commandReady) return;
        click(view.ui,UiControlId::accountName,-1,width,height);type("g3pilot");
        click(view.ui,UiControlId::accountPassword,-1,width,height);type(kPassword);
        click(view.ui,UiControlId::accountCreate,-1,width,height);advance(1,now);return;
      case 1:
        if (!view.authenticated || view.ui.screen != UiScreen::help) return;
        click(view.ui,UiControlId::introDismiss,-1,width,height);advance(2,now);return;
      case 2:
        if (view.ui.screen != UiScreen::station) return;
        click(view.ui,UiControlId::stationLaunch,-1,width,height);advance(3,now);return;
      case 3: {
        if (view.ship.docked) return;
        if (view.ship.destroyed) {fail("industry-route-destroyed");return;}
        const auto& vein = industry::veins()[static_cast<std::size_t>(industryVein_)];
        navigate(view,vein.x,vein.y);
        const auto cargo = state.cargo.find(view.ui.activeShipInstance);
        const int have = cargo == state.cargo.end() ? 0 : cargo->second[static_cast<std::size_t>(industryVein_)];
        if (have >= (industryVein_ == 0 ? 2 : 3)) {
          if (++industryVein_ == 3) {if (!capture("industry-mined")) {--industryVein_;return;}advance(4,now);}
          else stageStarted_ = now;
          return;
        }
        if (std::hypot(view.ship.x-vein.x,view.ship.y-vein.y) < flight::kMineRange && flight::speed(view.ship) <= flight::kWorkSpeed && view.ship.cooldown <= 0) {
          setFlightKeys(false,false,false,true);
          const UiControlId controls[] = {UiControlId::extractFerrous,UiControlId::extractCopper,UiControlId::extractSilicate};
          click(view.ui,controls[industryVein_],-1,width,height);nextAction_ = now + 1.1;
        }
        return;
      }
      case 4:
        if (view.ship.docked) {setFlightKeys(false,false,false,false);tap(SDLK_F6);advance(5,now);return;}
        navigate(view,0,40);
        if (std::hypot(view.ship.x,view.ship.y) < 80 && flight::speed(view.ship) < 30) {
          setFlightKeys(false,false,false,true);tap(SDLK_f);nextAction_ = now + .5;
        }return;
      case 5:
        if (view.ui.screen != UiScreen::outfitting || !view.ui.industryAvailable || view.ui.industryLoading) return;
        click(view.ui,UiControlId::industryToggle,-1,width,height);advance(7,now);return;
      case 7: {
        if (!view.ui.industryKnown || !tab(3)) return;
        const auto cargo=state.cargo.find(view.ui.activeShipInstance);
        for (int n=0;n<3;++n) if(cargo!=state.cargo.end() && cargo->second[static_cast<std::size_t>(n)]>0) {
          if(row(n)) {click(view.ui,UiControlId::industryStore,-1,width,height);industryVein_=n;advance(71,now);}
          return;
        }
        if (!capture("industry-stored"))return;
        if(phase_==Phase::industryMining) {
          const auto stored=state.stations.find("KEPLER");
          if(stored==state.stations.end() || stored->second[0]!=2 || stored->second[1]!=3 || stored->second[2]!=3 || industry::units(stored->second)!=8 || view.credits!=1500){fail("mining-conservation");return;}
          done_=true;std::cout<<"ACCEPTANCE PASS phase=industry-mining"<<std::endl;return;
        }
        advance(8,now);return;
      }
      case 71: {
        if(view.ui.industryLoading)return;
        const auto cargo=state.cargo.find(view.ui.activeShipInstance);
        if(cargo==state.cargo.end() || cargo->second[static_cast<std::size_t>(industryVein_)]==0)advance(7,now);
        return;
      }
      case 8:
        if (!tab(1))return;
        if (state.blueprints.empty()) {click(view.ui,UiControlId::industryBuyCopy,-1,width,height);advance(81,now);return;}
        advance(9,now);return;
      case 81:
        if (state.blueprints.size()!=1 || view.ui.industryBlueprint.empty())return;
        advance(9,now);return;
      case 9: {
        if (industryRecipe_==18) {advance(13,now);return;}
        if (!tab(0))return;
        const auto& recipes=industry::recipes();
        const auto found=std::find_if(recipes.begin(),recipes.end(),[&](const auto& r){return std::string(r.id)==route[industryRecipe_];});
        if(!row(static_cast<int>(found-recipes.begin())))return;
        click(view.ui,UiControlId::industryStart,-1,width,height);industryStarted_=now;
        std::cout<<"INDUSTRY TIMED start="<<route[industryRecipe_]<<" at="<<now<<std::endl;
        advance(10,now);return;
      }
      case 10:
        for(const auto& j:state.jobs)if(j.recipe==route[industryRecipe_] && (j.phase=="active" || j.phase=="ready")) {
          industryJob_=j.id;advance(11,now);return;
        }return;
      case 11:
        if (current==state.jobs.end() || current->phase!="ready")return;
        {
          const double elapsed=now-industryStarted_;
          if(elapsed+.05 < industry::recipe(current->recipe).durationMs/1000.0) {fail("industry-early-completion");return;}
          std::cout<<"INDUSTRY TIMED ready="<<current->recipe<<" elapsed="<<elapsed<<std::endl;
        }
        if(!tab(2))return;
        if(!row(static_cast<int>(current-state.jobs.begin())))return;
        click(view.ui,UiControlId::industryClaim,-1,width,height);advance(12,now);return;
      case 12:
        if(current==state.jobs.end() || current->phase!="claimed")return;
        if ((industryRecipe_==7 || industryRecipe_==16 || industryRecipe_==17) &&
            !capture(industryRecipe_==7 ? "industry-refined" : industryRecipe_==16 ? "industry-components" : "industry-laser-claimed"))return;
        ++industryRecipe_;industryJob_.clear();advance(9,now);return;
      case 13: {
        auto stock=state.stations.find("KEPLER");
        if(view.credits!=1393 || stock==state.stations.end() || industry::units(stock->second)!=8 || !state.blueprints.empty()) {fail("industry-conservation");return;}
        click(view.ui,UiControlId::industryToggle,-1,width,height);advance(14,now);return;
      }
      case 14:
        if(view.ui.industryPanel)return;
        click(view.ui,UiControlId::inventoryToggle,-1,width,height);advance(15,now);return;
      case 15: {
        if(!view.ui.inventoryPanel)return;
        auto laser=std::find_if(view.ui.inventoryAssets.begin(),view.ui.inventoryAssets.end(),[](const auto& a){return a.definition=="pulse-laser";});
        if(laser==view.ui.inventoryAssets.end())return;
        click(view.ui,UiControlId::inventoryRow,static_cast<int>(laser-view.ui.inventoryAssets.begin())+3,width,height);
        click(view.ui,UiControlId::inventoryFit,-1,width,height);advance(16,now);return;
      }
      case 16:
        for(const auto& a:view.ui.inventoryAssets)if(a.definition=="pulse-laser" && a.slot=="hardpoint.1" && a.effective) {
          if(!capture("industry-laser-fitted"))return;
          done_=true;std::cout<<"ACCEPTANCE PASS phase=industry credits="<<view.credits<<" asset="<<a.id<<std::endl;return;
        }return;
      default:return;
    }
  }

  if (phase_ == Phase::inventoryLegacy) {
    const auto emit = [&](const std::string& command) {
      if (!view.console) tap(SDLK_RETURN);
      type(command); tap(SDLK_RETURN);
    };
    const auto operation = [&](const std::string& command) {
      emit("/inventory " + std::to_string(view.ui.inventorySequence) + " " + command);
    };
    const auto laser = std::find_if(view.ui.inventoryAssets.begin(), view.ui.inventoryAssets.end(),
      [](const auto& a) { return a.definition == "pulse-laser"; });
    if (stage_ > 1 && laser == view.ui.inventoryAssets.end()) return;
    switch (stage_) {
      case 0:
        if (!view.commandReady) return;
        emit("/create g2legacy Kepler-Accept-2026 G2Legacy"); advance(1, now); return;
      case 1:
        if (!view.authenticated || !view.ui.inventoryKnown) return;
        tap(SDLK_F1); operation("BUY pulse-laser"); advance(2, now); return;
      case 2:
        if (view.ui.inventorySequence != 2) return;
        operation("FIT " + laser->id + " hardpoint.2"); advance(3, now); return;
      case 3:
        if (view.ui.inventorySequence != 3 || laser->slot != "hardpoint.2") return;
        if (laser->effective) { fail("secondary-weapon-must-remain-standby"); return; }
        if (!capture("legacy-independent-fitting")) return;
        operation("UNFIT " + laser->id + " hardpoint.2"); advance(4, now); return;
      case 4:
        if (view.ui.inventorySequence != 4) return;
        operation("WITHDRAW_ASSET " + laser->id); advance(5, now); return;
      case 5:
        if (view.ui.inventorySequence != 5 || laser->location != "cargo") return;
        if (!capture("legacy-equipment-cargo")) return;
        operation("STORE_ASSET " + laser->id); advance(6, now); return;
      case 6:
        if (view.ui.inventorySequence != 6) return;
        operation("BUY_RESOURCE food 1"); advance(7, now); return;
      case 7:
        if (view.ui.inventorySequence != 7 || view.ship.food != 1) return;
        operation("STORE food 1"); advance(8, now); return;
      case 8:
        if (view.ui.inventorySequence != 8 || view.ui.stationResources[1] != 1) return;
        if (!capture("legacy-station-storage")) return;
        operation("WITHDRAW food 1"); advance(9, now); return;
      case 9:
        if (view.ui.inventorySequence != 9 || view.ship.food != 1 || view.credits != 830) return;
        done_ = true; std::cout << "ACCEPTANCE PASS phase=inventory-legacy" << std::endl; return;
    }
    return;
  }

  if (phase_ == Phase::lifecycle) {
    switch (stage_) {
      case 0: case 3:
        if (view.engine.state() != GameEngineState::LOGIN) return;
        click(view.ui, UiControlId::accountName, -1, width, height); type(kUser);
        click(view.ui, UiControlId::accountPassword, -1, width, height); type(kPassword);
        click(view.ui, stage_ == 0 ? UiControlId::accountCreate : UiControlId::accountLogin, -1, width, height);
        advance(stage_ == 0 ? 1 : 4, now); return;
      case 1:
        if (!view.engine.authenticated() || view.engine.flightMode() == AuthoritativeFlightMode::unknown) return;
        advance(2, now); return;
      case 2:
        if (view.engine.state() != GameEngineState::DISCONNECTED) return;
        if (!capture("disconnected")) return;
        tap(SDLK_r); // ordinary explicit retry through the production SDL handler
        advance(3, now); return;
      case 4:
        if (!view.engine.authenticated() || view.engine.flightMode() == AuthoritativeFlightMode::unknown) return;
        if (!capture("restored")) return;
        std::cout << "ACCEPTANCE PASS phase=lifecycle state=" << engineStateName(view.engine.state())
                  << " flight=" << static_cast<int>(view.engine.flightMode()) << std::endl;
        done_ = true; return;
      default: return;
    }
  }

  if (phase_ == Phase::soak) {
    if (soakStarted_ > 0 && now - soakStarted_ >= soakSeconds_) {
      setFlightKeys(false, false, false, true);
      done_ = true;
      std::cout << "ACCEPTANCE PASS phase=soak cycles=" << cycles_ << std::endl;
      return;
    }
    switch (stage_) {
      case 0:
        if (view.ui.screen != UiScreen::account || !view.commandReady) return;
        click(view.ui, UiControlId::accountName, -1, width, height); type(kUser);
        click(view.ui, UiControlId::accountPassword, -1, width, height); type(kPassword);
        click(view.ui, UiControlId::accountLogin, -1, width, height); advance(1, now); return;
      case 1:
        if (!view.authenticated || !view.ui.careerKnown) return;
        if (!view.ui.career.complete) { fail("soak-requires-completed-career"); return; }
        soakStarted_ = now; advance(100, now); return;
      case 100:
        if (view.ship.destroyed) { tap(SDLK_r); nextAction_ = now + 1.0; return; }
        if (view.ship.docked) { setFlightKeys(false, false, false, false); tap(SDLK_F1); advance(101, now); return; }
        if (view.ui.screen != UiScreen::flight) tap(SDLK_ESCAPE);
        navigate(view, 0, 0);
        if (std::hypot(view.ship.x, view.ship.y) < 80 && flight::speed(view.ship) < 30) {
          setFlightKeys(false, false, false, true); tap(SDLK_f); nextAction_ = now + 0.5;
        }
        return;
      case 101:
        if (view.ui.screen != UiScreen::station) return;
        click(view.ui, UiControlId::stationMission, -1, width, height); advance(102, now); return;
      case 102:
        if (view.ui.screen != UiScreen::mission) return;
        tap(SDLK_F4); advance(103, now); return;
      case 103:
        if (view.ui.screen != UiScreen::market) return;
        click(view.ui, UiControlId::marketParts, 1, width, height);
        tap(SDLK_F7); advance(104, now); return;
      case 104:
        if (view.ui.screen != UiScreen::galnet) return;
        { SDL_Event wheel{}; wheel.type = SDL_MOUSEWHEEL; wheel.wheel.y = -1; SDL_PushEvent(&wheel); }
        tap(SDLK_F2); advance(105, now); return;
      case 105:
        if (view.ui.screen != UiScreen::profile) return;
        tap(SDLK_F9); advance(106, now); return;
      case 106:
        if (view.ui.screen != UiScreen::help) return;
        tap(SDLK_F8); advance(107, now); return;
      case 107:
        if (view.ui.screen != UiScreen::graphics) return;
        tap(SDLK_F1); advance(108, now); return;
      case 108:
        if (view.ui.screen != UiScreen::station) return;
        click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(109, now); return;
      case 109:
        if (view.ship.docked) {
          setFlightKeys(false, false, false, false);
          if (view.ui.screen != UiScreen::station) tap(SDLK_F1);
          else click(view.ui, UiControlId::stationLaunch, -1, width, height);
          nextAction_ = now + 0.75;
          return;
        }
        if (view.ship.destroyed) { advance(100, now); return; }
        if (view.ui.screen != UiScreen::flight) {
          tap(SDLK_ESCAPE);
          nextAction_ = now + 0.5;
          return;
        }
        navigate(view, 0, 205);
        if (std::hypot(view.ship.x, view.ship.y - 280) < flight::kMineRange &&
            flight::speed(view.ship) < 30 && view.ship.cargo < flight::kCargoCapacity) {
          setFlightKeys(false, false, false, true); tap(SDLK_e);
        }
        if (!view.targetId.empty() && view.ship.weaponCooldown < 0.05) tap(SDLK_SPACE);
        if (now - stageStarted_ >= 3.0) { ++cycles_; advance(100, now); }
        return;
    }
  }

  if (phase_ == Phase::reconnect) {
    switch (stage_) {
      case 0:
        if (view.ui.screen != UiScreen::account || !view.commandReady) return;
        click(view.ui, UiControlId::accountName, -1, width, height); type(kUser);
        click(view.ui, UiControlId::accountPassword, -1, width, height); type(kPassword);
        click(view.ui, UiControlId::accountLogin, -1, width, height); advance(1, now); return;
      case 1:
        if (!view.authenticated || !view.ui.careerKnown) return;
        if (!view.ui.career.complete || view.ui.missionStage != 2 || view.ui.career.supply != 2 || view.ui.career.response != 2) {
          fail("persistent-career-state-missing"); return;
        }
        baselineCredits_ = view.credits;
        tap(SDLK_F2); advance(2, now); return;
      case 2:
        if (view.ui.screen != UiScreen::profile) return;
        if (!capture("reconnected-profile")) return;
        tap(SDLK_F5); advance(3, now); return;
      case 3:
        if (view.ui.screen != UiScreen::mission) return;
        click(view.ui, UiControlId::missionRow, 0, width, height);
        // The completed contract has no enabled turn-in control. Clicking the
        // rendered disabled region must not emit a command or reclaim rewards.
        click(view.ui, UiControlId::missionTurnIn, -1, width, height);
        advance(4, now); return;
      case 4:
        if (view.credits != baselineCredits_) { fail("completed-reward-reclaimed"); return; }
        tap(SDLK_F1); advance(5, now); return;
      case 5:
        if (view.ui.screen != UiScreen::station) return;
        click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(6, now); return;
      case 6:
        if (view.ship.docked) return;
        if (!capture("post-completion-free-play")) return;
        done_ = true;
        std::cout << "ACCEPTANCE PASS phase=reconnect credits=" << view.credits
                  << " xp=" << view.experience << " salvage=" << view.ui.salvage << '\n';
        return;
    }
  }

  const auto recoverForTravel = [&] {
    if (!view.ship.destroyed) return false;
    setFlightKeys(false, false, false, true);
    tap(SDLK_r);
    nextAction_ = now + 1.0;
    return true;
  };
  const auto repairAndRelaunch = [&] {
    setFlightKeys(false, false, false, false);
    if (view.ui.screen != UiScreen::station) {
      tap(SDLK_F1);
      nextAction_ = now + 0.5;
      return;
    }
    const int repairCost = (view.ship.maxHull - view.ship.hull) * 3;
    if (repairCost > 0 && view.credits >= repairCost) {
      click(view.ui, UiControlId::stationRepair, -1, width, height);
    } else {
      click(view.ui, UiControlId::stationLaunch, -1, width, height);
      stageStarted_ = now;
    }
    nextAction_ = now + 1.0;
  };

  switch (stage_) {
    case 0:
      if (view.ui.screen != UiScreen::account || !view.commandReady) return;
      click(view.ui, UiControlId::accountName, -1, width, height); type(kUser);
      click(view.ui, UiControlId::accountPassword, -1, width, height); type(kPassword);
      click(view.ui, UiControlId::accountDisplay, -1, width, height); type("Kepler Pilot");
      click(view.ui, UiControlId::accountCreate, -1, width, height); advance(1, now); return;
    case 1:
      if (!view.authenticated || view.ui.screen != UiScreen::help) return;
      if (!capture("onboarding")) return;
      click(view.ui, UiControlId::introDismiss, -1, width, height); advance(2, now); return;
    case 2:
      if (!view.ui.career.introDismissed || view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationMission, -1, width, height); advance(3, now); return;
    case 3:
      if (view.ui.screen != UiScreen::mission) return;
      click(view.ui, UiControlId::missionRow, 0, width, height);
      click(view.ui, UiControlId::missionAccept, -1, width, height); advance(4, now); return;
    case 4:
      if (view.ui.missionStage != 1) return;
      if (!capture("first-ore-accepted")) return;
      tap(SDLK_F1); advance(5, now); return;
    case 5:
      if (view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(6, now); return;
    case 6:
      if (recoverForTravel()) return;
      if (view.ship.docked) { repairAndRelaunch(); return; }
      navigate(view, 0, 220);
      if (std::hypot(view.ship.x, view.ship.y - 280) < flight::kMineRange && flight::speed(view.ship) < 30) {
        setFlightKeys(false, false, false, true); tap(SDLK_e); nextAction_ = now + 0.6;
      }
      if (view.ship.cargo >= 1 && capture("mining")) advance(7, now);
      return;
    case 7:
      if (view.ship.destroyed) {
        setFlightKeys(false, false, false, true);
        tap(SDLK_r);
        advance(6, now);
        nextAction_ = now + 1.0;
        return;
      }
      navigate(view, 0, 55);
      if (std::hypot(view.ship.x, view.ship.y) < 80 && flight::speed(view.ship) < 30) {
        setFlightKeys(false, false, false, true); tap(SDLK_f); nextAction_ = now + 0.5;
      }
      if (view.ship.docked) { setFlightKeys(false, false, false, false); tap(SDLK_F6); advance(72, now); }
      return;
    case 72:
      if (view.ui.screen != UiScreen::outfitting || !view.ui.inventoryKnown || view.ui.commandPending) return;
      click(view.ui, UiControlId::inventoryToggle, -1, width, height); advance(73, now); return;
    case 73:
      if (!view.ui.inventoryPanel || view.ui.cargoResources[0] < 1 || view.ui.commandPending) return;
      if (!capture("ore-retained-storage")) return;
      click(view.ui, UiControlId::inventoryRow, 0, width, height);
      click(view.ui, UiControlId::inventoryStore, -1, width, height); advance(74, now); return;
    case 74:
      if (view.ui.stationResources[0] != 1 || view.ui.commandPending) return;
      if (!capture("station-storage")) return;
      click(view.ui, UiControlId::inventoryWithdraw, -1, width, height); advance(75, now); return;
    case 75:
      if (view.ui.cargoResources[0] < 1 || view.ui.stationResources[0] != 0 || view.ui.commandPending) return;
      if (!capture("cargo-restored")) return;
      click(view.ui, UiControlId::inventoryToggle, -1, width, height); advance(76, now); return;
    case 76:
      if (view.ui.inventoryPanel || view.ui.commandPending) return;
      tap(SDLK_F4); advance(70, now); return;
    case 70:
      if (view.ui.screen != UiScreen::market || !view.ui.inventoryKnown || view.ui.commandPending) return;
      click(view.ui, UiControlId::marketOre, 2, width, height);
      click(view.ui, UiControlId::marketSellAll, -1, width, height); advance(71, now); return;
    case 71:
      if (view.ship.cargo != 0 || !view.ui.oreDelivered || view.ui.commandPending) return;
      tap(SDLK_F5); advance(8, now); return;
    case 8:
      if (view.ui.screen != UiScreen::mission) return;
      click(view.ui, UiControlId::missionRow, 0, width, height);
      click(view.ui, UiControlId::missionTurnIn, -1, width, height); advance(9, now); return;
    case 9:
      // A successful TURNIN acknowledgement clears commandPending before its
      // separately requested PROFILE/CAREER refresh. Reissuing in that gap
      // produces mission-not-active and an error modal. Await authoritative
      // completion under the existing stage deadline; never replay a mutation.
      if (view.ui.missionStage != 2) return;
      if (!capture("first-ore-complete")) return;
      click(view.ui, UiControlId::missionRow, 1, width, height);
      click(view.ui, UiControlId::missionAccept, -1, width, height); advance(10, now); return;
    case 10:
      if (view.ui.career.supply != 1) return;
      if (!capture("supply-contract")) return;
      tap(SDLK_F1); advance(11, now); return;
    case 11:
      if (view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(12, now); return;
    case 12:
      if (recoverForTravel()) return;
      if (view.ship.docked && view.ship.station == 1) {
        setFlightKeys(false, false, false, false); tap(SDLK_F4); advance(13, now); return;
      }
      if (view.ship.docked) { repairAndRelaunch(); return; }
      // Use the clear southern lane instead of crossing the central asteroid.
      if (view.ship.x < 580) navigate(view, 650, -100);
      else navigate(view, 650, 55);
      if (std::hypot(view.ship.x - 650, view.ship.y) < 80 && flight::speed(view.ship) < 30) {
        setFlightKeys(false, false, false, true); tap(SDLK_f); nextAction_ = now + 0.5;
      }
      return;
    case 13:
      if (view.ui.screen != UiScreen::market) return;
      click(view.ui, UiControlId::marketParts, 1, width, height);
      click(view.ui, UiControlId::marketQuantityUp, -1, width, height);
      click(view.ui, UiControlId::marketBuy, -1, width, height); advance(14, now); return;
    case 14:
      if (view.ship.parts < 2 || view.ui.career.purchased < 2) return;
      if (!capture("market")) return;
      tap(SDLK_F1); advance(15, now); return;
    case 15:
      if (view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(16, now); return;
    case 16:
      if (recoverForTravel()) return;
      if (view.ship.docked && view.ship.station == 0) {
        setFlightKeys(false, false, false, false); tap(SDLK_F5); advance(17, now); return;
      }
      if (view.ship.docked) { repairAndRelaunch(); return; }
      if (view.ship.y > -60) navigate(view, 650, -100);
      else if (view.ship.x > 70) navigate(view, 0, -100);
      else navigate(view, 0, 55);
      if (std::hypot(view.ship.x, view.ship.y) < 80 && flight::speed(view.ship) < 30) {
        setFlightKeys(false, false, false, true); tap(SDLK_f); nextAction_ = now + 0.5;
      }
      return;
    case 17:
      if (view.ui.screen != UiScreen::mission) return;
      click(view.ui, UiControlId::missionRow, 1, width, height);
      click(view.ui, UiControlId::missionTurnIn, -1, width, height); advance(18, now); return;
    case 18:
      if (view.ui.career.supply != 2) return;
      tap(SDLK_F1); advance(19, now); return;
    case 19:
      if (view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationOutfitting, -1, width, height); advance(20, now); return;
    case 20:
      if (view.ui.screen != UiScreen::outfitting) return;
      click(view.ui, UiControlId::outfitRow, 6, width, height);
      click(view.ui, UiControlId::outfitBuy, -1, width, height); advance(21, now); return;
    case 21:
      if (std::find(view.ui.ownedModules.begin(), view.ui.ownedModules.end(), "pulse-laser") == view.ui.ownedModules.end()) return;
      click(view.ui, UiControlId::outfitRow, 6, width, height);
      click(view.ui, UiControlId::outfitFit, -1, width, height); advance(22, now); return;
    case 22:
      if (view.ui.fittedModules[3] != "pulse-laser") return;
      if (!capture("outfitting")) return;
      tap(SDLK_F5); advance(23, now); return;
    case 23:
      if (view.ui.screen != UiScreen::mission) return;
      click(view.ui, UiControlId::missionRow, 2, width, height);
      click(view.ui, UiControlId::missionAccept, -1, width, height); advance(24, now); return;
    case 24:
      if (view.ui.career.response != 1) return;
      tap(SDLK_F1); advance(25, now); return;
    case 25:
      if (view.ui.screen != UiScreen::station) return;
      click(view.ui, UiControlId::stationLaunch, -1, width, height); advance(26, now); return;
    case 26: {
      if (view.ui.career.complete) { setFlightKeys(false, false, false, true); advance(27, now); return; }
      if (view.ship.destroyed) {
        setFlightKeys(false, false, false, true);
        if (!capture("combat-destruction")) return;
        if (now >= nextAction_) { tap(SDLK_r); nextAction_ = now + 1.0; }
        return;
      }
      if (view.ship.docked) {
        if (view.ui.screen == UiScreen::station && now >= nextAction_) {
          click(view.ui, UiControlId::stationLaunch, -1, width, height);
          nextAction_ = now + 1.0;
        }
        return;
      }
      const auto target = std::find_if(view.contacts.begin(), view.contacts.end(), [](const flight::Contact& contact) { return contact.hostile; });
      if (target == view.contacts.end()) return;
      const double distance = std::hypot(target->x - view.ship.x, target->y - view.ship.y);
      if (distance > 220) navigate(view, target->x, target->y - 40);
      else {
        setFlightKeys(false, false, false, true);
        if (view.targetId.empty()) tap(SDLK_TAB);
        if (target->hull == target->maxHull && !capture("red-wake-target")) return;
        if (view.ship.weaponCooldown < 0.05 && now >= nextAction_) {
          std::cout << "ACCEPTANCE combat-fire target=" << view.targetId
                    << " target-hull=" << target->hull << " range=" << static_cast<int>(distance)
                    << " player-hull=" << view.ship.hull << std::endl;
          tap(SDLK_SPACE); nextAction_ = now + 1.05;
        }
        if (target->hull < target->maxHull && !capture("combat")) return;
      }
      return;
    }
    case 27:
      if (view.ui.screen != UiScreen::completion) return;
      if (!capture("career-completion")) return;
      click(view.ui, UiControlId::dismiss, -1, width, height); advance(28, now); return;
    case 28:
      if (recoverForTravel()) return;
      if (view.ship.docked) {
        setFlightKeys(false, false, false, false); tap(SDLK_F7); advance(29, now); return;
      }
      if (view.ui.screen != UiScreen::flight) {
        tap(SDLK_ESCAPE);
        nextAction_ = now + 0.5;
        return;
      }
      navigate(view, 0, 0);
      if (std::hypot(view.ship.x, view.ship.y) < 80 && flight::speed(view.ship) < 30) {
        setFlightKeys(false, false, false, true); tap(SDLK_f); nextAction_ = now + 0.5;
      }
      return;
    case 29:
      if (view.ui.screen != UiScreen::galnet || view.ui.galnet.size() < 7) return;
      if (!capture("galnet-complete")) return;
      done_ = true;
      std::cout << "ACCEPTANCE PASS phase=journey credits=" << view.credits
                << " xp=" << view.experience << " salvage=" << view.ui.salvage << '\n';
      return;
  }
}

} // namespace helion::client
