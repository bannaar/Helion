#include "shared/industry.h"
#include "client/core_renderer.h"
#include "client/cockpit.h"
#include "shared/ships.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iostream>
#include <sstream>

namespace helion::client {
namespace {
constexpr std::array<std::string_view, 35> kRequiredFunctions = {
  "glCreateShader", "glShaderSource", "glCompileShader", "glGetShaderiv",
  "glGetShaderInfoLog", "glDeleteShader", "glCreateProgram", "glAttachShader",
  "glLinkProgram", "glGetProgramiv", "glGetProgramInfoLog", "glUseProgram",
  "glDeleteProgram", "glGenVertexArrays", "glBindVertexArray", "glDeleteVertexArrays",
  "glGenBuffers", "glBindBuffer", "glBufferData", "glDeleteBuffers",
  "glEnableVertexAttribArray", "glVertexAttribPointer", "glGetUniformLocation",
  "glUniformMatrix4fv", "glUniform1i", "glActiveTexture", "glGenTextures",
  "glBindTexture", "glTexImage2D", "glTexParameteri", "glDeleteTextures",
  "glEnable", "glDisable", "glBlendFunc", "glDrawArrays"
};

struct Vertex {
  float x, y, r, g, b;
};
using Vertices = std::vector<Vertex>;

template <typename Function>
Function loadFunction(const char* name) {
  return reinterpret_cast<Function>(SDL_GL_GetProcAddress(name));
}

std::string shaderLog(const CoreFunctions::GetShaderInfoLog& getLog, GLuint object,
                      CoreFunctions::GetShaderiv getValue) {
  GLint length = 0;
  getValue(object, GL_INFO_LOG_LENGTH, &length);
  if (length <= 0) return "no diagnostic log";
  std::string log(static_cast<std::size_t>(length), '\0');
  GLsizei written = 0;
  getLog(object, length, &written, log.data());
  if (written >= 0 && written < static_cast<GLsizei>(log.size())) log.resize(static_cast<std::size_t>(written));
  return log;
}

std::string programLog(const CoreFunctions::GetProgramInfoLog& getLog, GLuint object,
                       CoreFunctions::GetProgramiv getValue) {
  GLint length = 0;
  getValue(object, GL_INFO_LOG_LENGTH, &length);
  if (length <= 0) return "no diagnostic log";
  std::string log(static_cast<std::size_t>(length), '\0');
  GLsizei written = 0;
  getLog(object, length, &written, log.data());
  if (written >= 0 && written < static_cast<GLsizei>(log.size())) log.resize(static_cast<std::size_t>(written));
  return log;
}

void addTriangle(Vertices& vertices, float ax, float ay, float bx, float by, float cx, float cy,
                 const PresentationColor& color) {
  vertices.push_back({ax, ay, color.r, color.g, color.b});
  vertices.push_back({bx, by, color.r, color.g, color.b});
  vertices.push_back({cx, cy, color.r, color.g, color.b});
}

void addQuad(Vertices& vertices, float x, float y, float width, float height,
             const PresentationColor& color) {
  addTriangle(vertices, x, y, x + width, y, x + width, y + height, color);
  addTriangle(vertices, x, y, x + width, y + height, x, y + height, color);
}

void addHudQuad(Vertices& vertices, const HudLayout& layout, float x, float y,
                float width, float height, const PresentationColor& color) {
  addQuad(vertices, layout.originX + x * layout.scale, layout.originY + y * layout.scale,
    width * layout.scale, height * layout.scale, color);
}

void addLine(Vertices& vertices, float ax, float ay, float bx, float by, float thickness,
             const PresentationColor& color) {
  const float dx = bx - ax;
  const float dy = by - ay;
  const float length = std::max(0.001f, std::hypot(dx, dy));
  const float nx = -dy / length * thickness * 0.5f;
  const float ny = dx / length * thickness * 0.5f;
  addTriangle(vertices, ax + nx, ay + ny, bx + nx, by + ny, bx - nx, by - ny, color);
  addTriangle(vertices, ax + nx, ay + ny, bx - nx, by - ny, ax - nx, ay - ny, color);
}

void addHudOutline(Vertices& vertices, const HudLayout& layout, const UiRect& rect,
                   const PresentationColor& color) {
  const float x = layout.originX + rect.x * layout.scale;
  const float y = layout.originY + rect.y * layout.scale;
  const float width = rect.width * layout.scale;
  const float height = rect.height * layout.scale;
  addLine(vertices, x, y, x + width, y, 2.0f, color);
  addLine(vertices, x + width, y, x + width, y + height, 2.0f, color);
  addLine(vertices, x + width, y + height, x, y + height, 2.0f, color);
  addLine(vertices, x, y + height, x, y, 2.0f, color);
}

void addRing(Vertices& vertices, float cx, float cy, float radius, float thickness,
             const PresentationColor& color, int sides = 12) {
  for (int i = 0; i < sides; ++i) {
    const double a = 2.0 * flight::kPi * i / sides;
    const double b = 2.0 * flight::kPi * (i + 1) / sides;
    addLine(vertices, cx + static_cast<float>(std::cos(a) * radius),
      cy + static_cast<float>(std::sin(a) * radius),
      cx + static_cast<float>(std::cos(b) * radius),
      cy + static_cast<float>(std::sin(b) * radius), thickness, color);
  }
}

std::array<float, 2> worldPoint(double cx, double cy, double yaw, float x, float y) {
  const float cosine = static_cast<float>(std::cos(yaw));
  const float sine = static_cast<float>(std::sin(yaw));
  return {static_cast<float>(cx) + x * cosine - y * sine,
          static_cast<float>(cy) + x * sine + y * cosine};
}

void addShip(Vertices& vertices, double x, double y, double yaw, const PresentationColor& color,
             bool destroyed, float size = 1.0f, std::string_view hullId = {}) {
  const auto* hull = ships::find(hullId);
  if (hull && hull->padSize == ships::PadSize::medium) size *= 1.25f;
  const auto point = [=](float px, float py) { return worldPoint(x, y, yaw, px * size, py * size); };
  const auto fill = [&](float ax, float ay, float bx, float by, float cx, float cy) {
    const auto a = point(ax, ay), b = point(bx, by), c = point(cx, cy);
    addTriangle(vertices, a[0], a[1], b[0], b[1], c[0], c[1], color);
  };
  const std::string_view manufacturer = hull ? hull->manufacturerId : std::string_view{};
  if (hullId == "ASTER_CLIPPER") {
    // Slender command bow, broad commercial hold, and paired aft propulsion.
    fill(0, 34, -10, 7, 10, 7);
    fill(-10, 7, -17, -16, 17, -16);
    fill(-10, 7, 17, -16, 10, 7);
    fill(-17, -9, -21, -28, -10, -18);
    fill(17, -9, 10, -18, 21, -28);
  } else if (hullId == "COMMONWEALTH_VALIANT") {
    // A broad armored corvette rather than an enlarged utility shuttle.
    fill(-9, 27, -23, 6, 9, 27);
    fill(9, 27, -23, 6, 23, 6);
    fill(-23, 6, -19, -20, 19, -20);
    fill(-23, 6, 19, -20, 23, 6);
    fill(-19, -20, -13, -27, 13, -27);
    fill(-19, -20, 13, -27, 19, -20);
  } else if (hullId == "COMMONWEALTH_INTREPID") {
    // Frigate-length service spine with separate port and starboard sections.
    fill(0, 37, -11, 13, 11, 13);
    fill(-11, 13, -9, -30, 9, -30);
    fill(-11, 13, 9, -30, 11, 13);
    fill(-9, 10, -26, -3, -24, -23);
    fill(-9, 10, -24, -23, -9, -24);
    fill(9, 10, 24, -23, 26, -3);
    fill(9, 10, 9, -24, 24, -23);
  } else if (hullId == "COMPACT_RANGER") {
    // Exposed modular spine and expedition pods distinguish it from Militia.
    fill(0, 32, -8, 12, 8, 12);
    fill(-8, 12, -7, -31, 7, -31);
    fill(-8, 12, 7, -31, 8, 12);
    fill(-8, 7, -24, 4, -23, -16);
    fill(-8, 7, -23, -16, -8, -14);
    fill(8, 7, 23, -16, 24, 4);
    fill(8, 7, 8, -14, 23, -16);
  } else if (manufacturer == "ASTER_DYNAMICS") {
    const auto nose = point(0, 30), tail = point(0, -18), left = point(-18, -8), right = point(18, -8);
    addTriangle(vertices, nose[0], nose[1], left[0], left[1], tail[0], tail[1], color);
    addTriangle(vertices, nose[0], nose[1], tail[0], tail[1], right[0], right[1], color);
  } else if (manufacturer == "TITAN_FORGE") {
    const auto noseL = point(-9, 23), noseR = point(9, 23), left = point(-20, -13), right = point(20, -13);
    const auto rearL = point(-16, -22), rearR = point(16, -22);
    addTriangle(vertices, noseL[0], noseL[1], left[0], left[1], rearL[0], rearL[1], color);
    addTriangle(vertices, noseL[0], noseL[1], rearL[0], rearL[1], noseR[0], noseR[1], color);
    addTriangle(vertices, noseR[0], noseR[1], rearL[0], rearL[1], rearR[0], rearR[1], color);
    addTriangle(vertices, noseR[0], noseR[1], rearR[0], rearR[1], right[0], right[1], color);
  } else if (manufacturer == "COMPACT_YARDS") {
    const auto nose = point(0, 23), spineL = point(-7, -20), spineR = point(7, -20);
    const auto podL = point(-21, -15), railL = point(-18, 8), podR = point(21, -15), railR = point(18, 8);
    addTriangle(vertices, nose[0], nose[1], spineL[0], spineL[1], spineR[0], spineR[1], color);
    addTriangle(vertices, railL[0], railL[1], podL[0], podL[1], spineL[0], spineL[1], color);
    addTriangle(vertices, railR[0], railR[1], spineR[0], spineR[1], podR[0], podR[1], color);
  } else {
    const auto nose = point(0, 24), left = point(-16, -13), right = point(16, -13), center = point(0, -4);
    addTriangle(vertices, nose[0], nose[1], left[0], left[1], center[0], center[1], color);
    addTriangle(vertices, nose[0], nose[1], center[0], center[1], right[0], right[1], color);
  }
  if (destroyed) {
    const auto a = point(-18, -18), b = point(18, 18), c = point(18, -18), d = point(-18, 18);
    addLine(vertices, a[0], a[1], b[0], b[1], 5.0f, {1.0f, 0.20f, 0.20f});
    addLine(vertices, c[0], c[1], d[0], d[1], 5.0f, {1.0f, 0.20f, 0.20f});
  }
}

void addStation(Vertices& vertices, const PresentationStation& station) {
  addRing(vertices, static_cast<float>(station.x), static_cast<float>(station.y), 54.0f, 5.0f, station.color, 12);
  addRing(vertices, static_cast<float>(station.x), static_cast<float>(station.y), 28.0f, 3.0f, {0.35f, 0.48f, 0.55f}, 8);
  for (int i = 0; i < 4; ++i) {
    const double angle = i * flight::kPi / 2.0;
    const float dx = static_cast<float>(std::cos(angle) * 44.0);
    const float dy = static_cast<float>(std::sin(angle) * 44.0);
    addLine(vertices, static_cast<float>(station.x) - dx, static_cast<float>(station.y) - dy,
      static_cast<float>(station.x) + dx, static_cast<float>(station.y) + dy, 8.0f,
      {0.20f, 0.32f, 0.38f});
  }
  addQuad(vertices, static_cast<float>(station.x) - 8.0f, static_cast<float>(station.y) - 8.0f,
    16.0f, 16.0f, {0.25f, 0.88f, 0.76f});
}

void addAsteroid(Vertices& vertices, const PresentationAsteroid& asteroid, int index) {
  const PresentationColor body = asteroid.depleted ? PresentationColor{0.16f, 0.22f, 0.24f} :
    PresentationColor{0.28f, 0.38f, 0.42f};
  constexpr int sides = 8;
  for (int i = 0; i < sides; ++i) {
    const double a = 2.0 * flight::kPi * i / sides + index * 0.37;
    const double b = 2.0 * flight::kPi * (i + 1) / sides + index * 0.37;
    const float ra = static_cast<float>(asteroid.radius * (0.78 + 0.16 * std::sin(index + i * 1.7)));
    const float rb = static_cast<float>(asteroid.radius * (0.78 + 0.16 * std::sin(index + (i + 1) * 1.7)));
    addTriangle(vertices, static_cast<float>(asteroid.x), static_cast<float>(asteroid.y),
      static_cast<float>(asteroid.x + std::cos(a) * ra), static_cast<float>(asteroid.y + std::sin(a) * ra),
      static_cast<float>(asteroid.x + std::cos(b) * rb), static_cast<float>(asteroid.y + std::sin(b) * rb), body);
  }
  if (!asteroid.depleted) addRing(vertices, static_cast<float>(asteroid.x), static_cast<float>(asteroid.y),
    static_cast<float>(asteroid.radius + 7), 2.0f, {0.25f, 0.88f, 0.76f}, 6);
}

void addContact(Vertices& vertices, const PresentationContact& contact) {
  if (contact.classification == PresentationClass::hostile) {
    addTriangle(vertices, static_cast<float>(contact.x), static_cast<float>(contact.y + 20),
      static_cast<float>(contact.x - 17), static_cast<float>(contact.y - 14),
      static_cast<float>(contact.x + 17), static_cast<float>(contact.y - 14), contact.color);
    addRing(vertices, static_cast<float>(contact.x), static_cast<float>(contact.y), 25.0f, 3.0f, contact.color, 6);
  } else if (contact.classification == PresentationClass::hauler) {
    addQuad(vertices, static_cast<float>(contact.x - 18), static_cast<float>(contact.y - 9), 36.0f, 18.0f, contact.color);
    addTriangle(vertices, static_cast<float>(contact.x - 18), static_cast<float>(contact.y - 9),
      static_cast<float>(contact.x - 30), static_cast<float>(contact.y),
      static_cast<float>(contact.x - 18), static_cast<float>(contact.y + 9), {0.75f, 0.48f, 0.20f});
  } else {
    addShip(vertices, contact.x, contact.y, contact.yaw, contact.color, false, 0.65f);
  }
}

void addReticle(Vertices& vertices, float x, float y, float radius, const PresentationColor& color) {
  const float gap = radius * 0.45f;
  addLine(vertices, x - radius, y - radius, x - gap, y - radius, 3.0f, color);
  addLine(vertices, x - radius, y - radius, x - radius, y - gap, 3.0f, color);
  addLine(vertices, x + radius, y - radius, x + gap, y - radius, 3.0f, color);
  addLine(vertices, x + radius, y - radius, x + radius, y - gap, 3.0f, color);
  addLine(vertices, x - radius, y + radius, x - gap, y + radius, 3.0f, color);
  addLine(vertices, x - radius, y + radius, x - radius, y + gap, 3.0f, color);
  addLine(vertices, x + radius, y + radius, x + gap, y + radius, 3.0f, color);
  addLine(vertices, x + radius, y + radius, x + radius, y + gap, 3.0f, color);
}

Vertices staticScene() {
  Vertices vertices;
  vertices.reserve(4000);
  // Stable integer seed: no random state, twinkle, per-frame generation or simulation input.
  std::uint32_t seed = 0x4b45504c;
  const auto next = [&]() { seed = seed * 1664525u + 1013904223u; return seed; };
  for (int i = 0; i < 480; ++i) {
    const float x = float(next() % 28000) / 10 - 1400;
    const float y = float(next() % 28000) / 10 - 1400;
    const float light = .12f + float(next() % 18) / 100;
    const float side = i % 17 == 0 ? 1.4f : .8f;
    addQuad(vertices,x,y,side,side,{light * .75f, light * .85f, light});
  }
  const PresentationColor grid{0.035f, 0.09f, 0.12f};
  const PresentationColor axis{0.10f, 0.24f, 0.28f};
  for (int coordinate = -1200; coordinate <= 1200; coordinate += 100) {
    const PresentationColor color = coordinate == 0 ? axis : grid;
    vertices.push_back({-1400.0f, static_cast<float>(coordinate), color.r, color.g, color.b});
    vertices.push_back({1400.0f, static_cast<float>(coordinate), color.r, color.g, color.b});
    vertices.push_back({static_cast<float>(coordinate), -1200.0f, color.r, color.g, color.b});
    vertices.push_back({static_cast<float>(coordinate), 1200.0f, color.r, color.g, color.b});
  }
  return vertices;
}

} // namespace

std::string firstMissingCoreFunction(const std::vector<std::string>& available) {
  for (const auto required : kRequiredFunctions) {
    bool found = false;
    for (const auto& candidate : available)
      if (candidate == required) { found = true; break; }
    if (!found) return std::string(required);
  }
  return {};
}

bool CoreFunctions::load(std::string& error) {
#define HELION_LOAD_CORE(name) \
  name = loadFunction<decltype(name)>(#name); \
  if (!name) { error = "missing OpenGL function " #name; return false; }
  HELION_LOAD_CORE(glCreateShader)
  HELION_LOAD_CORE(glShaderSource)
  HELION_LOAD_CORE(glCompileShader)
  HELION_LOAD_CORE(glGetShaderiv)
  HELION_LOAD_CORE(glGetShaderInfoLog)
  HELION_LOAD_CORE(glDeleteShader)
  HELION_LOAD_CORE(glCreateProgram)
  HELION_LOAD_CORE(glAttachShader)
  HELION_LOAD_CORE(glLinkProgram)
  HELION_LOAD_CORE(glGetProgramiv)
  HELION_LOAD_CORE(glGetProgramInfoLog)
  HELION_LOAD_CORE(glUseProgram)
  HELION_LOAD_CORE(glDeleteProgram)
  HELION_LOAD_CORE(glGenVertexArrays)
  HELION_LOAD_CORE(glBindVertexArray)
  HELION_LOAD_CORE(glDeleteVertexArrays)
  HELION_LOAD_CORE(glGenBuffers)
  HELION_LOAD_CORE(glBindBuffer)
  HELION_LOAD_CORE(glBufferData)
  HELION_LOAD_CORE(glDeleteBuffers)
  HELION_LOAD_CORE(glEnableVertexAttribArray)
  HELION_LOAD_CORE(glVertexAttribPointer)
  HELION_LOAD_CORE(glGetUniformLocation)
  HELION_LOAD_CORE(glUniformMatrix4fv)
  HELION_LOAD_CORE(glUniform1i)
  HELION_LOAD_CORE(glActiveTexture)
  HELION_LOAD_CORE(glGenTextures)
  HELION_LOAD_CORE(glBindTexture)
  HELION_LOAD_CORE(glTexImage2D)
  HELION_LOAD_CORE(glTexParameteri)
  HELION_LOAD_CORE(glDeleteTextures)
  HELION_LOAD_CORE(glEnable)
  HELION_LOAD_CORE(glDisable)
  HELION_LOAD_CORE(glBlendFunc)
  HELION_LOAD_CORE(glDrawArrays)
#undef HELION_LOAD_CORE
  return true;
}

bool CoreFunctions::complete() const {
  return glCreateShader && glShaderSource && glCompileShader && glGetShaderiv &&
    glGetShaderInfoLog && glDeleteShader && glCreateProgram && glAttachShader &&
    glLinkProgram && glGetProgramiv && glGetProgramInfoLog && glUseProgram &&
    glDeleteProgram && glGenVertexArrays && glBindVertexArray && glDeleteVertexArrays &&
    glGenBuffers && glBindBuffer && glBufferData && glDeleteBuffers &&
    glEnableVertexAttribArray && glVertexAttribPointer && glGetUniformLocation &&
    glUniformMatrix4fv && glUniform1i && glActiveTexture && glGenTextures &&
    glBindTexture && glTexImage2D && glTexParameteri && glDeleteTextures &&
    glEnable && glDisable && glBlendFunc && glDrawArrays;
}

CoreRenderer::~CoreRenderer() {
  release();
}

bool CoreRenderer::compileShader(GLenum type, const char* source, GLuint& shader, std::string& error) {
  shader = functions_.glCreateShader(type);
  if (!shader) { error = "shader creation failed"; return false; }
  const GLchar* sources[] = {source};
  functions_.glShaderSource(shader, 1, sources, nullptr);
  functions_.glCompileShader(shader);
  GLint compiled = GL_FALSE;
  functions_.glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
  if (compiled == GL_TRUE) return true;
  error = "shader compilation failed: " + shaderLog(functions_.glGetShaderInfoLog, shader,
                                                     functions_.glGetShaderiv);
  functions_.glDeleteShader(shader);
  shader = 0;
  return false;
}

bool CoreRenderer::linkProgram(GLuint vertexShader, GLuint fragmentShader, std::string& error) {
  program_ = functions_.glCreateProgram();
  if (!program_) { error = "program creation failed"; return false; }
  functions_.glAttachShader(program_, vertexShader);
  functions_.glAttachShader(program_, fragmentShader);
  functions_.glLinkProgram(program_);
  GLint linked = GL_FALSE;
  functions_.glGetProgramiv(program_, GL_LINK_STATUS, &linked);
  if (linked == GL_TRUE) return true;
  error = "program linking failed: " + programLog(functions_.glGetProgramInfoLog, program_,
                                                    functions_.glGetProgramiv);
  functions_.glDeleteProgram(program_);
  program_ = 0;
  return false;
}

bool CoreRenderer::setupBuffer(GLuint vertexArray, GLuint vertexBuffer, std::string& error) {
  if (!vertexArray || !vertexBuffer) { error = "core buffer handles are invalid"; return false; }
  functions_.glBindVertexArray(vertexArray);
  functions_.glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
  functions_.glEnableVertexAttribArray(0);
  functions_.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
  functions_.glEnableVertexAttribArray(1);
  functions_.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<const void*>(2 * sizeof(float)));
  functions_.glBindBuffer(GL_ARRAY_BUFFER, 0);
  functions_.glBindVertexArray(0);
  return true;
}

bool CoreRenderer::initialize(std::string& error, std::string_view testFailureStage) {
  release();
  if (!functions_.load(error) || !functions_.complete()) {
    if (error.empty()) error = "incomplete OpenGL function table";
    release();
    return false;
  }
  if (testFailureStage == "missing-function") {
    error = "missing OpenGL function glCreateShader (injected test failure)";
    release();
    return false;
  }
  static constexpr const char* vertexSource = R"GLSL(#version 330 core
layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec3 aColor;
uniform mat4 uMvp;
out vec3 vColor;
void main() {
  gl_Position = uMvp * vec4(aPosition, 0.0, 1.0);
  vColor = aColor;
}
)GLSL";
  static constexpr const char* fragmentSource = R"GLSL(#version 330 core
in vec3 vColor;
out vec4 fragColor;
void main() {
  fragColor = vec4(vColor, 1.0);
}
)GLSL";
  GLuint vertexShader = 0;
  GLuint fragmentShader = 0;
  if (!compileShader(GL_VERTEX_SHADER, vertexSource, vertexShader, error) ||
      !compileShader(GL_FRAGMENT_SHADER, fragmentSource, fragmentShader, error)) {
    if (fragmentShader) functions_.glDeleteShader(fragmentShader);
    release();
    return false;
  }
  if (testFailureStage == "shader") {
    error = "shader compilation: injected test failure";
    functions_.glDeleteShader(vertexShader);
    functions_.glDeleteShader(fragmentShader);
    release();
    return false;
  }
  if (!linkProgram(vertexShader, fragmentShader, error)) {
    functions_.glDeleteShader(vertexShader);
    functions_.glDeleteShader(fragmentShader);
    release();
    return false;
  }
  functions_.glDeleteShader(vertexShader);
  functions_.glDeleteShader(fragmentShader);
  if (testFailureStage == "program") {
    error = "program linking: injected test failure";
    release();
    return false;
  }
  functions_.glGenVertexArrays(1, &staticVertexArray_);
  functions_.glGenBuffers(1, &staticVertexBuffer_);
  functions_.glGenVertexArrays(1, &dynamicVertexArray_);
  functions_.glGenBuffers(1, &dynamicVertexBuffer_);
  if (testFailureStage == "buffer") {
    error = "buffer/VAO creation: injected test failure";
    release();
    return false;
  }
  if (!setupBuffer(staticVertexArray_, staticVertexBuffer_, error) ||
      !setupBuffer(dynamicVertexArray_, dynamicVertexBuffer_, error)) {
    release();
    return false;
  }
  const auto staticVertices = staticScene();
  staticVertexCount_ = staticVertices.size();
  starVertexCount_ = 480 * 6;
  functions_.glBindVertexArray(staticVertexArray_);
  functions_.glBindBuffer(GL_ARRAY_BUFFER, staticVertexBuffer_);
  functions_.glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(staticVertices.size() * sizeof(Vertex)),
    staticVertices.data(), GL_STATIC_DRAW);
  functions_.glBindBuffer(GL_ARRAY_BUFFER, 0);
  functions_.glBindVertexArray(0);
  mvpLocation_ = functions_.glGetUniformLocation(program_, "uMvp");
  if (mvpLocation_ < 0) {
    error = "core shader uniform uMvp was not found";
    release();
    return false;
  }
  if (!textRenderer_.initialize(functions_, error)) {
    release();
    return false;
  }
  if (testFailureStage == "atlas") {
    error = "font atlas creation: injected test failure";
    release();
    return false;
  }
  if (testFailureStage == "renderer") {
    error = "core renderer construction: injected test failure";
    release();
    return false;
  }
  std::vector<unsigned char> shipPixels;
  std::string assetError;
  char* base = SDL_GetBasePath();
  const std::string directory = base ? base : "";
  SDL_free(base);
  bool loaded = false;
  if (!directory.empty()) {
    for (const auto& relative : {"assets/driftjack-v1.bmp", "../share/helion/prototypes/driftjack-v1.bmp"}) {
      if (readShipSprite(directory + relative, shipPixels, assetError)) { loaded = true; break; }
    }
  }
  if (loaded && !shipSprite_.initialize(functions_, shipPixels, error)) { release(); return false; }
  std::cout << "SHIP ART status=" << (loaded ? "prototype" : "fallback")
            << " rgba-bytes=" << (loaded ? kShipSpriteBytes : 0) << '\n';
  const auto loadScene = [&](ShipSprite& sprite, const std::string& name, int side) {
    std::vector<unsigned char> pixels;
    bool found = false;
    for (const auto& relative : {"assets/", "../share/helion/prototypes/"}) {
      if (readSceneSprite(directory + relative + name + "-v1.bmp", side, pixels, assetError)) {
        found = true; break;
      }
    }
    if (found && !sprite.initialize(functions_,pixels,error,side)) return false;
    std::cout << "SCENE ART name=" << name << " status=" << (found ? "prototype" : "fallback")
              << " rgba-bytes=" << (found ? side * side * 4 : 0) << '\n';
    return true;
  };
  if (!loadScene(stationSprite_,"kepler",256)) { release(); return false; }
  for (int i = 0; i < 3; ++i)
    if (!loadScene(asteroidSprites_[i], std::string("asteroid-") + char('a' + i), 128)) {
      release(); return false;
    }
  initialized_ = true;
  return true;
}

bool CoreRenderer::render(int width, int height, const PresentationSnapshot& snapshot,
                          bool checkErrors, CoreRenderStats* stats, std::string& error) {
  if (!initialized_) { error = "core renderer is not initialized"; return false; }
  const auto checkStage = [&](const char* stage) {
    if (!checkErrors) return true;
    const GLenum glError = glGetError();
    if (glError == GL_NO_ERROR) return true;
    std::ostringstream message;
    message << "core render OpenGL error at " << stage << " 0x" << std::hex << glError;
    error = message.str();
    return false;
  };
  const auto started = std::chrono::steady_clock::now();
  const auto camera = cameraFrame(width, height);
  const auto projection = math::orthographic(-camera.halfWidth, camera.halfWidth,
    -camera.halfHeight, camera.halfHeight, -1.0f, 1.0f);
  const auto view = math::multiply(math::rotationZ(static_cast<float>(-snapshot.player.yaw)),
    math::translation(static_cast<float>(-snapshot.player.x), static_cast<float>(-snapshot.player.y)));
  const auto worldMvp = math::multiply(projection, view);
  Vertices dynamic;
  dynamic.reserve(4096);
  for (const auto& station : snapshot.stations) {
    if (station.name != "KEPLER" || !stationSprite_.ready()) addStation(dynamic, station);
    else {
      // The solid decorative collar and this interaction marker share the exact
      // authoritative station centre; this is not a new enterable hangar.
      addRing(dynamic,float(station.x),float(station.y),8,1.5f,{.25f,.88f,.76f},16);
      addLine(dynamic,float(station.x)-4,float(station.y),float(station.x)+4,float(station.y),1,{.25f,.88f,.76f});
      addLine(dynamic,float(station.x),float(station.y)-4,float(station.x),float(station.y)+4,1,{.25f,.88f,.76f});
    }
  }
  if (snapshot.ui.industryAvailable) for (const auto& vein : industry::veins()) {
    addRing(dynamic,static_cast<float>(vein.x),static_cast<float>(vein.y),18.0f,2.0f,{0.9f,0.68f,0.25f},6);
  }
  for (std::size_t i = 0; i < snapshot.asteroids.size(); ++i) {
    const auto& rock = snapshot.asteroids[i];
    if (!asteroidSprites_[i % 3].ready()) addAsteroid(dynamic, rock, static_cast<int>(i));
    else if (!rock.depleted) addRing(dynamic,float(rock.x),float(rock.y),float(rock.radius + 7),2,{.25f,.88f,.76f},6);
  }
  for (const auto& contact : snapshot.contacts) {
    addContact(dynamic, contact);
    if (contact.selected) addReticle(dynamic, static_cast<float>(contact.x), static_cast<float>(contact.y), 42.0f, contact.color);
  }
  const auto nearestRock = snapshot.asteroids.empty() ? PresentationAsteroid{} :
    snapshot.asteroids[static_cast<std::size_t>(flight::nearestRock(snapshot.player)) % snapshot.asteroids.size()];
  if (snapshot.miningActive) addLine(dynamic, static_cast<float>(snapshot.player.x), static_cast<float>(snapshot.player.y),
    static_cast<float>(nearestRock.x), static_cast<float>(nearestRock.y), 5.0f, {0.25f, 0.88f, 0.76f});
  const auto targetIt = std::find_if(snapshot.contacts.begin(), snapshot.contacts.end(),
    [](const auto& contact) { return contact.selected && contact.hostile; });
  if (snapshot.weaponFired && targetIt != snapshot.contacts.end())
    addLine(dynamic, static_cast<float>(snapshot.player.x), static_cast<float>(snapshot.player.y),
      static_cast<float>(targetIt->x), static_cast<float>(targetIt->y), 7.0f, {1.0f, 0.32f, 0.65f});
  const bool texturedShip = shipSprite_.ready() && snapshot.ui.activeHullId == "SIDEWINDER";
  if (texturedShip && snapshot.thrusting) {
    const float length = 8.0f + 3.0f * static_cast<float>(.5 + .5 * std::sin(snapshot.time * 25));
    for (float nozzle : {-6.105f, 6.105f}) {
      const auto a = worldPoint(snapshot.player.x, snapshot.player.y, snapshot.player.yaw, nozzle - 2, -11.3f);
      const auto b = worldPoint(snapshot.player.x, snapshot.player.y, snapshot.player.yaw, nozzle + 2, -11.3f);
      const auto tip = worldPoint(snapshot.player.x, snapshot.player.y, snapshot.player.yaw, nozzle, -11.3f - length);
      addTriangle(dynamic, a[0], a[1], b[0], b[1], tip[0], tip[1], {.28f,.75f,1.0f});
    }
  }
  if (!texturedShip) addShip(dynamic, snapshot.player.x, snapshot.player.y, snapshot.player.yaw,
    {0.30f, 0.86f, 0.95f}, snapshot.player.destroyed, 1.0f, snapshot.ui.activeHullId);
  if (dynamic.size() > kMaxCoreDynamicVertices) {
    dynamic.resize(kMaxCoreDynamicVertices - kMaxCoreDynamicVertices % 3);
  }

  Vertices hud;
  hud.reserve(1200);
  const PresentationColor panel{0.04f, 0.10f, 0.14f};
  const PresentationColor grid{0.12f, 0.22f, 0.26f};
  const PresentationColor red{1.0f, 0.24f, 0.24f};
  const float uiWidth = static_cast<float>(std::max(width, 1));
  const float uiHeight = static_cast<float>(std::max(height, 1));
  const auto layout = hudLayout(width, height);
  const auto uiBuildStarted = std::chrono::steady_clock::now();
  if (snapshot.ui.screen != UiScreen::flight) {
    addHudQuad(hud, layout, 8, 8, 944, 584, panel);
    addHudQuad(hud, layout, 8, 8, 944, 86, {0.06f, 0.15f, 0.18f});
    addHudQuad(hud, layout, 20, 100, 920, 1, grid);
  } else {
    for (const auto& rect : coreFlightPanels(snapshot))
      addHudQuad(hud, layout, rect.x, rect.y, rect.width, rect.height, panel);
  }
  {
    for (const auto& control : buildUiControls(snapshot.ui)) {
      const bool hovered = control.id == snapshot.ui.hoveredControl &&
        control.index == snapshot.ui.hoveredIndex;
      const bool selected = control.id != UiControlId::accountInput &&
        ((control.id == UiControlId::galnetEntry && control.index - snapshot.ui.scrollOffset == snapshot.ui.selected) ||
         (control.id != UiControlId::galnetEntry && control.index == snapshot.ui.selected));
      if (hovered || selected) addHudOutline(hud, layout, control.rect,
        hovered ? PresentationColor{1.0f, 0.67f, 0.29f} : PresentationColor{0.25f, 0.88f, 0.76f});
      else if (!control.enabled && control.id != UiControlId::accountInput)
        addHudOutline(hud, layout, control.rect, PresentationColor{0.18f, 0.25f, 0.28f});
    }
  }
  if (snapshot.ui.screen == UiScreen::flight) {
    const auto target = targetIt == snapshot.contacts.end() ? nullptr : &*targetIt;
    const auto indicator = targetIndicator(snapshot.player, target);
    if (indicator.visible) {
      const float cx = uiWidth * 0.5f + indicator.directionX * std::min(uiWidth, uiHeight) * 0.33f;
      const float cy = uiHeight * 0.5f - indicator.directionY * std::min(uiWidth, uiHeight) * 0.33f;
      addReticle(hud, cx, cy, 18.0f, target->color);
    }
    if (snapshot.incomingDamage) addQuad(hud, 4, 4, uiWidth - 8, 4, red);
  }
  const auto uiBuildFinished = std::chrono::steady_clock::now();
  const auto textBuildStarted = std::chrono::steady_clock::now();
  const auto cockpitText = buildCockpitText(snapshot, width, height);
  const auto textBuildFinished = std::chrono::steady_clock::now();
  const auto buildFinished = std::chrono::steady_clock::now();
  const auto gpuStarted = buildFinished;

  glViewport(0, 0, std::max(width, 1), std::max(height, 1));
  glClearColor(0.008f, 0.012f, 0.022f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  if (!checkStage("clear")) return false;
  functions_.glUseProgram(program_);
  if (!checkStage("use-program")) return false;
  functions_.glUniformMatrix4fv(mvpLocation_, 1, GL_FALSE, worldMvp.value.data());
  functions_.glBindVertexArray(staticVertexArray_);
  functions_.glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(starVertexCount_));
  if (snapshot.ui.showGrid)
    functions_.glDrawArrays(GL_LINES, static_cast<GLint>(starVertexCount_),
      static_cast<GLsizei>(staticVertexCount_ - starVertexCount_));
  if (!checkStage("static-draw")) return false;
  functions_.glBindVertexArray(0);
  int sceneDraws = 0;
  for (const auto& station : snapshot.stations)
    if (station.name == "KEPLER" && stationSprite_.ready()) {
      stationSprite_.renderQuad(worldMvp,sceneSpriteQuad(station.x,station.y,64)); ++sceneDraws;
    }
  for (std::size_t i = 0; i < snapshot.asteroids.size(); ++i) {
    const auto& rock = snapshot.asteroids[i];
    if (asteroidSprites_[i % 3].ready()) {
      asteroidSprites_[i % 3].renderQuad(worldMvp,sceneSpriteQuad(rock.x,rock.y,rock.radius,0,rock.depleted ? .35f : 1));
      ++sceneDraws;
    }
  }
  if (!checkStage("scene-sprites")) return false;
  functions_.glUseProgram(program_);
  functions_.glBindVertexArray(dynamicVertexArray_);
  functions_.glBindBuffer(GL_ARRAY_BUFFER, dynamicVertexBuffer_);
  functions_.glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(dynamic.size() * sizeof(Vertex)),
    dynamic.data(), GL_DYNAMIC_DRAW);
  if (!checkStage("dynamic-upload")) return false;
  functions_.glBindBuffer(GL_ARRAY_BUFFER, 0);
  functions_.glUniformMatrix4fv(mvpLocation_, 1, GL_FALSE, worldMvp.value.data());
  functions_.glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(dynamic.size()));
  if (!checkStage("dynamic-draw")) return false;
  functions_.glBindVertexArray(0);

  if (texturedShip) {
    shipSprite_.render(worldMvp, snapshot.player.x, snapshot.player.y, snapshot.player.yaw,
      snapshot.incomingDamage, snapshot.player.destroyed);
    if (!checkStage("ship-sprite")) return false;
    functions_.glUseProgram(program_);
  }

  const auto hudMvp = math::orthographic(0, uiWidth, uiHeight, 0, -1, 1);
  functions_.glUniformMatrix4fv(mvpLocation_, 1, GL_FALSE, hudMvp.value.data());
  functions_.glBindVertexArray(dynamicVertexArray_);
  functions_.glBindBuffer(GL_ARRAY_BUFFER, dynamicVertexBuffer_);
  functions_.glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(hud.size() * sizeof(Vertex)),
    hud.data(), GL_DYNAMIC_DRAW);
  if (!checkStage("hud-upload")) return false;
  functions_.glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(hud.size()));
  if (!checkStage("hud-draw")) return false;
  functions_.glBindVertexArray(0);
  functions_.glUseProgram(0);
  if (!checkStage("unbind")) return false;
  const bool outfitPreview = shipSprite_.ready() && snapshot.ui.activeHullId == "SIDEWINDER" &&
    snapshot.ui.screen == UiScreen::outfitting && !snapshot.ui.inventoryPanel && !snapshot.ui.industryPanel;
  if (outfitPreview) {
    // Unobstructed catalogue margin, outside all action labels. Same art and
    // filtering as flight; no new control or change to the existing hitboxes.
    const float centreY = layout.originY + 270 * layout.scale;
    auto preview = sceneSpriteQuad(layout.originX + 838 * layout.scale,centreY,72 * layout.scale);
    for (auto& vertex : preview) vertex.y = 2 * centreY - vertex.y;
    shipSprite_.renderQuad(hudMvp,preview);
    if (!checkStage("outfit-preview")) return false;
  }
  TextRenderStats textStats;
  const auto textMvp = math::orthographic(0, uiWidth, uiHeight, 0, -1, 1);
  if (!textRenderer_.render(textMvp, cockpitText.vertices, cockpitText.glyphs,
                            checkErrors, &textStats, error)) return false;
  if (!checkStage("text")) return false;
  if (stats) {
    std::size_t sceneBytes = stationSprite_.ready() ? 256 * 256 * 4 : 0;
    std::size_t sceneTextures = stationSprite_.ready() ? 1 : 0;
    for (const auto& sprite : asteroidSprites_) if (sprite.ready()) { sceneBytes += kShipSpriteBytes; ++sceneTextures; }
    stats->sceneDrawCalls = sceneDraws;
    stats->sceneTextureBytes = sceneBytes;
    stats->drawCalls = 3 + textStats.drawCalls + (snapshot.ui.showGrid ? 1 : 0) + sceneDraws +
      (texturedShip ? 1 : 0) + (outfitPreview ? 1 : 0);
    stats->shipDrawCalls = texturedShip ? 1 : 0;
    stats->shipTextureBytes = shipSprite_.ready() ? kShipSpriteBytes : 0;
    stats->staticVertices = snapshot.ui.showGrid ? staticVertexCount_ : starVertexCount_;
    stats->worldVertices = dynamic.size();
    stats->hudVertices = hud.size();
    stats->textVertices = textStats.vertices;
    stats->textIndices = textStats.indices;
    stats->textGlyphVertices = textStats.glyphQuadVertices;
    stats->textComponents = textStats.components;
    stats->textBytes = textStats.uploadedBytes;
    stats->textDrawCalls = textStats.drawCalls;
    stats->dynamicVertices = dynamic.size() + hud.size() + (texturedShip ? 6 : 0) + (sceneDraws + (outfitPreview ? 1 : 0)) * 6;
    stats->glyphs = textStats.glyphs;
    stats->textures = textStats.textures + (shipSprite_.ready() ? 1 : 0) + sceneTextures;
    stats->atlasWidth = textStats.atlasWidth;
    stats->atlasHeight = textStats.atlasHeight;
    stats->atlasBytes = textStats.atlasBytes;
    stats->cpuBuildMilliseconds = std::chrono::duration<double, std::milli>(buildFinished - started).count();
    stats->cpuUiBuildMilliseconds = std::chrono::duration<double, std::milli>(uiBuildFinished - uiBuildStarted).count();
    stats->cpuTextBuildMilliseconds = std::chrono::duration<double, std::milli>(textBuildFinished - textBuildStarted).count();
    stats->renderMilliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - gpuStarted).count();
    stats->frameMilliseconds = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - started).count();
  }
  return true;
}

void CoreRenderer::release() {
  stationSprite_.release();
  for (auto& sprite : asteroidSprites_) sprite.release();
  shipSprite_.release();
  textRenderer_.release();
  if (functions_.glDeleteBuffers && staticVertexBuffer_) functions_.glDeleteBuffers(1, &staticVertexBuffer_);
  if (functions_.glDeleteBuffers && dynamicVertexBuffer_) functions_.glDeleteBuffers(1, &dynamicVertexBuffer_);
  if (functions_.glDeleteVertexArrays && staticVertexArray_) functions_.glDeleteVertexArrays(1, &staticVertexArray_);
  if (functions_.glDeleteVertexArrays && dynamicVertexArray_) functions_.glDeleteVertexArrays(1, &dynamicVertexArray_);
  if (functions_.glDeleteProgram && program_) functions_.glDeleteProgram(program_);
  staticVertexBuffer_ = 0;
  dynamicVertexBuffer_ = 0;
  staticVertexArray_ = 0;
  dynamicVertexArray_ = 0;
  program_ = 0;
  mvpLocation_ = -1;
  staticVertexCount_ = 0;
  initialized_ = false;
}

} // namespace helion::client
