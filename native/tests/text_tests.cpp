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
  if (!failures) std::cout << "text and cockpit layout tests passed\n";
  return failures == 0 ? 0 : 1;
}
