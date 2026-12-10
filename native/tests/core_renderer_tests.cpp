#include "client/core_renderer.h"
#include "shared/flight.h"

#include <cmath>
#include <iostream>
#include <vector>

namespace {
helion::client::CoreFunctions::GenTextures realGenTextures = nullptr;
helion::client::CoreFunctions::DeleteTextures realDeleteTextures = nullptr;
std::vector<GLuint> createdTextures;
void recordTextures(GLsizei count, GLuint* textures) {
  realGenTextures(count, textures);
  createdTextures.insert(createdTextures.end(), textures, textures + count);
}
void deleteTextures(GLsizei count, const GLuint* textures) { realDeleteTextures(count, textures); }
}

int main() {
  using helion::client::firstMissingCoreFunction;
  using helion::client::math::identity;
  using helion::client::math::multiply;
  using helion::client::math::rotationZ;
  using helion::client::math::transform;
  using helion::client::math::translation;

  if (firstMissingCoreFunction({"glCreateShader", "glShaderSource"}) != "glCompileShader") return 1;
  if (firstMissingCoreFunction({}) != "glCreateShader") return 1;
  if (!firstMissingCoreFunction({
    "glCreateShader", "glShaderSource", "glCompileShader", "glGetShaderiv",
    "glGetShaderInfoLog", "glDeleteShader", "glCreateProgram", "glAttachShader",
    "glLinkProgram", "glGetProgramiv", "glGetProgramInfoLog", "glUseProgram",
    "glDeleteProgram", "glGenVertexArrays", "glBindVertexArray", "glDeleteVertexArrays",
    "glGenBuffers", "glBindBuffer", "glBufferData", "glDeleteBuffers",
    "glEnableVertexAttribArray", "glVertexAttribPointer", "glGetUniformLocation",
    "glUniformMatrix4fv", "glUniform1i", "glActiveTexture", "glGenTextures",
    "glBindTexture", "glTexImage2D", "glTexParameteri", "glDeleteTextures",
    "glEnable", "glDisable", "glBlendFunc", "glDrawArrays"}).empty()) return 1;

  const auto unit = identity();
  const auto unchanged = transform(unit, {1.0f, 2.0f, 3.0f, 1.0f});
  const std::array<float, 4> expected{1.0f, 2.0f, 3.0f, 1.0f};
  if (unchanged != expected) return 1;

  const auto moved = transform(translation(2.0f, -1.0f), {1.0f, 2.0f, 0.0f, 1.0f});
  if (std::fabs(moved[0] - 3.0f) >= 0.0001f || std::fabs(moved[1] - 1.0f) >= 0.0001f) return 1;

  const auto quarterTurn = transform(rotationZ(helion::flight::kPi / 2.0f), {1.0f, 0.0f, 0.0f, 1.0f});
  if (std::fabs(quarterTurn[0]) >= 0.0001f || std::fabs(quarterTurn[1] - 1.0f) >= 0.0001f) return 1;

  const auto composed = transform(multiply(translation(2.0f, 0.0f), rotationZ(helion::flight::kPi / 2.0f)),
                                  {1.0f, 0.0f, 0.0f, 1.0f});
  if (std::fabs(composed[0] - 2.0f) >= 0.0001f || std::fabs(composed[1] - 1.0f) >= 0.0001f) return 1;
  // Real GL lifecycle: all four scene allocations must disappear on release,
  // reinitialization failure and destruction, while the context is still alive.
  if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);
  auto* window = SDL_CreateWindow("HELION texture lifecycle fixture",0,0,64,64,SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
  if (!window) { SDL_Quit(); return 1; }
  auto context = SDL_GL_CreateContext(window);
  if (!context) { SDL_DestroyWindow(window); SDL_Quit(); return 1; }
  helion::client::CoreFunctions functions;
  std::string error;
  bool clean = functions.load(error);
  if (clean) {
    realGenTextures = functions.glGenTextures; realDeleteTextures = functions.glDeleteTextures;
    functions.glGenTextures = recordTextures; functions.glDeleteTextures = deleteTextures;
    {
      std::array<helion::client::ShipSprite,4> sprites;
      for (int i=0;i<4;++i) {
        const int side = i == 0 ? 256 : 128;
        clean = sprites[i].initialize(functions,std::vector<unsigned char>(side * side * 4,255),error,side) && clean;
      }
      clean = createdTextures.size() == 4 && clean;
      for (auto texture : createdTextures) clean = glIsTexture(texture) == GL_TRUE && clean;
      if (createdTextures.size() == 4) {
        sprites[0].release();
        clean = glIsTexture(createdTextures[0]) == GL_FALSE && clean;
        clean = !sprites[1].initialize(functions,{},error) && clean;
        clean = glIsTexture(createdTextures[1]) == GL_FALSE && clean;
      }
    }
    for (auto texture : createdTextures) clean = glIsTexture(texture) == GL_FALSE && clean;
    clean = glGetError() == GL_NO_ERROR && clean;
  }
  SDL_GL_DeleteContext(context); SDL_DestroyWindow(window); SDL_Quit();
  if (!clean) { std::cerr << "scene texture lifecycle failed: " << error << '\n'; return 1; }
  std::cout << "core renderer policy/math and real GL scene texture cleanup passed\n";
}
