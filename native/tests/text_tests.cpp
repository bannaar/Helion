#include "client/cockpit.h"
#include "client/font.h"
#include "client/text_renderer.h"

#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
int failures = 0;
void check(bool condition, const char* message) {
  if (!condition) { std::cerr << "FAIL: " << message << '\n'; ++failures; }
}
}

int main() {
  using namespace helion::client;
  check(glyphSupported('A') && glyphSupported('z') && glyphSupported('%') && glyphSupported('('),
        "font covers letters and required punctuation");
  check(!glyphSupported('\x01'), "unsupported control character is rejected");
  check(normalizeText("A\x01z", 8) == "A?z", "unsupported characters use bounded fallback");
  check(measureText("AB", 2.0f) == 24.0f, "text measurement uses fixed glyph advance");
  const auto vertices = buildTextVertices("HELION 330", 10, 20, 2.0f, {1, 1, 1, 1}, 32, 200);
  check(!vertices.empty() && vertices.size() % 6 == 0 && vertices.size() <= kMaxTextVertices,
        "glyph quads are bounded triangles");
  check(vertices.size() == visibleGlyphCount("HELION 330", 2.0f, 32, 200) * 6,
        "text uses exactly one six-vertex quad per visible glyph");
  const auto uv = glyphUv('A');
  check(!glyphUv('\n').visible && !glyphUv(' ').visible, "layout-only characters have no atlas access");
  for (int byte = 0; byte <= 255; ++byte) {
    const auto cell = glyphUv(static_cast<char>(byte));
    check(!cell.visible || (cell.u0 >= 0 && cell.u1 <= 1 && cell.v1 >= 0 && cell.v0 <= 1),
          "all byte values produce bounded UVs or no geometry");
  }
  check(uv.visible && uv.u0 < uv.u1 && uv.v0 > uv.v1 && uv.u1 - uv.u0 < 0.06f,
        "glyph UVs stay inside one padded atlas cell");
  check(buildTextVertices("A B", 0, 0, 1, {1, 1, 1, 1}).size() == 12,
        "spaces advance layout without creating geometry");
  check(normalizeText(std::string("A\xE2\x98\x83") + "B", 8) == "A?B",
        "unsupported UTF-8 sequences use one safe fallback glyph");
  check(glyphQuadVertexCount(7) == 42 && textComponentCount(3) == 24 &&
        textBufferBytes(3) == 3 * sizeof(FontVertex),
        "text telemetry units are stable");
  check(buildTextVertices("THIS LINE IS TOO LONG", 0, 0, 2, {1, 1, 1, 1}, 128, 20).size() <
        buildTextVertices("THIS LINE IS TOO LONG", 0, 0, 2, {1, 1, 1, 1}, 128).size(),
        "maximum width truncates glyph generation");

  const auto small = hudLayout(320, 200);
  const auto large = hudLayout(1920, 1200);
  check(small.scale >= 0.25f && small.originX >= -0.01f && small.originY >= -0.01f,
        "small cockpit layout remains visible");
  check(large.scale > small.scale && large.originX >= 0 && large.originY >= 0,
        "large cockpit layout scales and centers");

  PresentationSnapshot snapshot;
  snapshot.reputation["authority.kepler"] = 25;
  snapshot.reputation["corp.orion"] = 75;
  snapshot.reputation["criminal.red_wake"] = -75;
  check(standingText(snapshot, "authority.kepler").find("Friendly") != std::string::npos &&
        standingText(snapshot, "corp.orion").find("Allied") != std::string::npos &&
        standingText(snapshot, "criminal.red_wake").find("Hostile") != std::string::npos,
        "cockpit reputation strings use canonical labels");
  snapshot.recentMessages = {"UNINET / Red Wake activity", "OK MINED cargo=1"};
  const auto cockpit = buildCockpitText(snapshot, 960, 600);
  check(!cockpit.vertices.empty() && cockpit.glyphs > 0,
        "snapshot produces readable cockpit text");
  snapshot.ui.screen = UiScreen::flight;
  snapshot.player = helion::flight::State{};
  snapshot.ui.authenticated = true;
  const auto area = [](const auto& panels) {
    double result = 0;
    for (const auto& p : panels) result += p.width * p.height;
    return result;
  };
  check(area(coreFlightPanels(snapshot)) == 118944,
        "normal opaque panels use exactly 20.65 percent of the logical viewport");
  snapshot.contacts.push_back({}); snapshot.contacts.back().id = "target";
  snapshot.contacts.back().selected = snapshot.contacts.back().hostile = true;
  snapshot.selectedTarget = "target";
  check(area(coreFlightPanels(snapshot)) == 134432,
        "target card keeps collapsed coverage below 24 percent");
  snapshot.incomingDamage = true;
  check(area(coreFlightPanels(snapshot)) == 143432 &&
        area(coreFlightPanels(snapshot)) < 960.0 * 600 * .25,
        "target and critical warning together remain below 25 percent opaque coverage");
  for (const auto& p : coreFlightPanels(snapshot))
    check(p.x + p.width <= 240 || p.x >= 720 || p.y + p.height <= 150 || p.y >= 450,
          "collapsed panels leave the central 480x300 region clear");
  check(flightWarning(snapshot) == "INCOMING DAMAGE", "damage has an explicit text warning");
  snapshot.player.destroyed = true;
  check(flightWarning(snapshot).find("SHIP DISABLED") == 0, "disabled warning takes priority");
  snapshot.player.destroyed = false; snapshot.incomingDamage = false; snapshot.player.hull = 24;
  check(flightWarning(snapshot).find("LOW HULL") == 0, "low hull warning is not colour-only");
  snapshot.player.hull = 100; snapshot.player.fuel = 15;
  check(flightWarning(snapshot).find("LOW FUEL") == 0, "low fuel warning remains visible");
  snapshot.player.fuel = 100; snapshot.player.docked = false;
  snapshot.connected = snapshot.authenticated = true;
  snapshot.ui.statusMessage = "ERR station-out-of-range";
  check(flightWarning(snapshot) == "ACTION FAILED / station out of range" &&
        flightStatusText(snapshot).find("station out of range") != std::string::npos,
        "rejected docking is readable in collapsed flight warning and status");
  snapshot.incomingDamage = true;
  check(flightWarning(snapshot) == "INCOMING DAMAGE", "critical damage retains priority over action errors");
  snapshot.incomingDamage = false; snapshot.player.destroyed = true;
  check(flightStatusText(snapshot).find("SHIP DISABLED") == 0, "disabled recovery retains status priority");
  snapshot.player.destroyed = false; snapshot.miningActive = true;
  check(flightStatusText(snapshot).find("MINING BEAM ACTIVE") == 0, "mining retains status priority");
  snapshot.miningActive = false; snapshot.weaponFired = true;
  check(flightStatusText(snapshot).find("PULSE LASER FIRED") == 0, "confirmed fire retains status priority");
  snapshot.weaponFired = false;
  snapshot.ui.statusMessage = "ERR inventory-rejected reason=" + std::string(180, 'X');
  check(flightWarning(snapshot).size() <= 38 && flightWarning(snapshot).find("H DETAILS") != std::string::npos &&
        measureText(flightWarning(snapshot), 1.2f) <= 276 && flightStatusText(snapshot).size() <= 75,
        "long action errors fit existing warning/status panels and name the full-details shortcut");
  snapshot.ui.flightDetails = true;
  const auto errorDetails = buildCockpitText(snapshot, 960, 600);
  std::size_t resultGlyphs = 0;
  for (std::size_t n = 0; n < errorDetails.vertices.size(); n += 6)
    if (errorDetails.vertices[n].x >= 368 && errorDetails.vertices[n].y >= 365 && errorDetails.vertices[n].y < 410)
      ++resultGlyphs;
  const auto fullResult = "RESULT / " + uiActivityMessage(snapshot.ui.statusMessage);
  check(resultGlyphs == static_cast<std::size_t>(std::count_if(fullResult.begin(), fullResult.end(), [](char c) { return c != ' '; })),
        "H details retains the complete long action result promised by the collapsed caption");
  snapshot.ui.flightDetails = false;
  snapshot.ui.statusMessage.clear();
  for (bool docked : {false, true}) for (bool grid : {false, true}) for (double cooldown : {0.0, 1.0}) {
    snapshot.player.docked = docked; snapshot.ui.showGrid = grid; snapshot.player.weaponCooldown = cooldown;
    check(measureText(flightSystemsText(snapshot), 1.1f) <= 276,
          "all grid and laser captions fit inside the existing opaque top panel");
  }
  snapshot.player.docked = false; snapshot.player.weaponCooldown = 0;
  snapshot.incomingDamage = true;
  snapshot.ui.flightDetails = true;
  check(coreFlightPanels(snapshot).size() == 5,
        "expanded secondary information has an explicit separate panel");
  snapshot.commanderName.assign(64, 'M'); snapshot.credits = 2147483647;
  for (const auto& size : {std::pair<int,int>{960,600}, {1366,768}, {1920,1080}}) {
    const auto text = buildCockpitText(snapshot, size.first, size.second);
    check(!text.vertices.empty() && text.vertices.size() <= kMaxTextVertices,
          "expanded text remains bounded with long names and large balances");
    for (const auto& v : text.vertices)
      check(std::isfinite(v.x) && std::isfinite(v.y) && v.x >= 0 && v.y >= 0 &&
            v.x <= size.first && v.y <= size.second,
            "text geometry is not clipped at supported window sizes");
  }
  check(measureText(uiButtonLabel(UiControlId::dismiss), 1.35f) <= 150 - 16,
        "small station back control displays its complete label with unchanged hitbox");
  check(measureText(uiButtonLabel(UiControlId::industryToggle), 1.35f) <= 780 - (615 + 8),
        "industry toggle text stops before the existing small back control");
  snapshot.ui.screen = UiScreen::station;
  snapshot.ui.statusMessage.clear();
  const auto emptyFooter = buildCockpitText(snapshot, 960, 600);
  snapshot.ui.statusMessage = std::string(110, 'A') + " " + std::string(109, 'Z');
  const auto fullFooter = buildCockpitText(snapshot, 960, 600);
  check(fullFooter.glyphs - emptyFooter.glyphs == 219,
        "a maximum bounded station result retains every non-space glyph across two footer lines");
  snapshot.ui.statusMessage = "ERR " + std::string(83, 'A') + " " + std::string(132, 'Z');
  const auto longErrorFooter = buildCockpitText(snapshot, 960, 600);
  const auto expectedError = uiActivityMessage(snapshot.ui.statusMessage);
  check(longErrorFooter.glyphs - emptyFooter.glyphs == static_cast<std::size_t>(
        std::count_if(expectedError.begin(), expectedError.end(), [](char c) { return c != ' '; })),
        "expanded error caption cannot lose its long final token to early word wrap");
  for (const auto screen : {UiScreen::station, UiScreen::market, UiScreen::outfitting, UiScreen::shipyard,
                            UiScreen::profile, UiScreen::galnet, UiScreen::graphics, UiScreen::error}) {
    snapshot.ui.screen = screen;
    for (const auto& size : {std::pair<int,int>{960,600}, {1366,768}}) {
      const auto text = buildCockpitText(snapshot, size.first, size.second);
      for (const auto& v : text.vertices)
        check(std::isfinite(v.x) && std::isfinite(v.y) && v.x >= 0 && v.y >= 0 &&
              v.x <= size.first && v.y <= size.second,
              "service captions and wrapped result stay within supported viewport bounds");
    }
  }
  snapshot.ui.screen=UiScreen::outfitting;snapshot.ui.industryPanel=true;
  snapshot.ui.industryTab=4;snapshot.ui.industryKnown=true;
  snapshot.ui.industryResearchAvailable=snapshot.ui.industryResearchNegotiated=true;
  snapshot.ui.authenticated=snapshot.ui.connected=snapshot.ui.docked=true;
  snapshot.ui.industryStation="KEPLER";snapshot.ui.industryCredits=1000;
  helion::industry::Blueprint researchOriginal;researchOriginal.id="bp-text-original";researchOriginal.original=true;researchOriginal.runs=0;
  snapshot.ui.industryView.blueprints={researchOriginal};snapshot.ui.industryBlueprint=researchOriginal.id;
  for(int level=0;level<=3;++level) {
    snapshot.ui.industryView.blueprints[0].researchLevel=level;
    for(const auto& size:{std::pair<int,int>{960,600},{1366,768}}) {
      const auto researchText=buildCockpitText(snapshot,size.first,size.second);
      check(!researchText.vertices.empty(),"research controls and level/cost/duration details produce readable text");
      for(const auto& v:researchText.vertices)check(v.x>=0&&v.x<=size.first&&v.y>=0&&v.y<=size.second,"all research text remains inside minimum/native viewport bounds");
    }
  }
  if (!failures) std::cout << "text and cockpit layout tests passed\n";
  return failures == 0 ? 0 : 1;
}
