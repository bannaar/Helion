#pragma once

#include "client/font.h"
#include "client/math.h"

#include <GL/gl.h>
#include <array>
#include <string>
#include <vector>

namespace helion::client {
struct CoreFunctions;
inline constexpr int kShipSpriteSide = 128;
inline constexpr std::size_t kShipSpriteBytes = kShipSpriteSide * kShipSpriteSide * 4;

// Optional fixed-layout BMP V4 prototypes, bounded to128 or256 square pixels.
bool readShipSprite(const std::string& path, std::vector<unsigned char>& premultiplied,
                    std::string& error);
bool readSceneSprite(const std::string& path, int side, std::vector<unsigned char>& premultiplied,
                     std::string& error);
std::array<FontVertex, 6> sceneSpriteQuad(double x, double y, double halfSide, double yaw = 0, float tint = 1);
std::array<FontVertex, 6> shipSpriteQuad(double x, double y, double yaw,
                                      bool incomingDamage, bool destroyed);

class ShipSprite {
 public:
  ShipSprite() = default;
  ~ShipSprite();
  ShipSprite(const ShipSprite&) = delete;
  ShipSprite& operator=(const ShipSprite&) = delete;
  bool initialize(CoreFunctions&, const std::vector<unsigned char>&, std::string& error, int side = kShipSpriteSide);
  void renderQuad(const math::Mat4&, const std::array<FontVertex, 6>&, bool disabled = false);
  void render(const math::Mat4&, double x, double y, double yaw, bool damage, bool destroyed);
  void release();
  bool ready() const { return texture_ != 0; }
 private:
  CoreFunctions* functions_ = nullptr;
  GLuint program_ = 0, vao_ = 0, buffer_ = 0, texture_ = 0;
  GLint mvp_ = -1, sampler_ = -1, disabled_ = -1;
};
} // namespace helion::client
