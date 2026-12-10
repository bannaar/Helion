#include "client/ship_sprite.h"
#include "client/core_renderer.h"

#include <SDL2/SDL.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>

namespace helion::client {
bool readShipSprite(const std::string& path, std::vector<unsigned char>& pixels, std::string& error) {
  pixels.clear();
  // Fixed-size read and checked dimensions precede SDL decoding. Oversized,
  // truncated, compressed or differently shaped files cannot allocate an image.
  constexpr std::size_t size = 122 + kShipSpriteBytes;
  std::array<unsigned char, size + 1> bytes{};
  std::ifstream file(path, std::ios::binary);
  if (!file) { error = "prototype asset unavailable"; return false; }
  file.read(reinterpret_cast<char*>(bytes.data()), bytes.size());
  const auto u32 = [&](std::size_t i) {
    return std::uint32_t(bytes[i]) | (std::uint32_t(bytes[i+1]) << 8) |
      (std::uint32_t(bytes[i+2]) << 16) | (std::uint32_t(bytes[i+3]) << 24);
  };
  if (file.gcount() != static_cast<std::streamsize>(size) || bytes[0] != 'B' || bytes[1] != 'M' ||
      u32(2) != size || u32(10) != 122 || u32(14) != 108 || u32(18) != kShipSpriteSide ||
      u32(22) != kShipSpriteSide || bytes[26] != 1 || bytes[27] || bytes[28] != 32 || bytes[29] ||
      u32(30) != 3 || u32(34) != kShipSpriteBytes || u32(54) != 0x00ff0000 ||
      u32(58) != 0x0000ff00 || u32(62) != 0x000000ff || u32(66) != 0xff000000) {
    error = "invalid prototype BMP V4"; return false;
  }
  SDL_RWops* stream = SDL_RWFromConstMem(bytes.data(), static_cast<int>(size));
  if (!stream) { error = "prototype memory reader failed"; return false; }
  SDL_Surface* original = SDL_LoadBMP_RW(stream, 1);
  if (!original) { error = "prototype BMP decode failed"; return false; }
  SDL_Surface* rgba = SDL_ConvertSurfaceFormat(original, SDL_PIXELFORMAT_RGBA32, 0);
  SDL_FreeSurface(original);
  if (!rgba || rgba->w != kShipSpriteSide || rgba->h != kShipSpriteSide || rgba->pitch < kShipSpriteSide * 4) {
    if (rgba) SDL_FreeSurface(rgba);
    error = "prototype RGBA conversion failed"; return false;
  }
  pixels.resize(kShipSpriteBytes);
  for (int y = 0; y < kShipSpriteSide; ++y)
    std::memcpy(pixels.data() + y * kShipSpriteSide * 4,
      static_cast<unsigned char*>(rgba->pixels) + y * rgba->pitch, kShipSpriteSide * 4);
  SDL_FreeSurface(rgba);
  // Premultiplication before filtering avoids dark/coloured transparent fringes.
  for (std::size_t i = 0; i < pixels.size(); i += 4)
    for (int c = 0; c < 3; ++c) pixels[i+c] = (unsigned(pixels[i+c]) * pixels[i+3] + 127) / 255;
  error.clear(); return true;
}

std::array<FontVertex, 6> shipSpriteQuad(double x, double y, double yaw, bool damage, bool destroyed) {
  const float tint = destroyed ? .3f : damage ? .45f : 1.0f;
  const auto vertex = [&](float px, float py, float u, float v) {
    return FontVertex{float(x + px * std::cos(yaw) - py * std::sin(yaw)),
      float(y + px * std::sin(yaw) + py * std::cos(yaw)), u, v, 1.0f, tint, tint, 1.0f};
  };
  // Square source pixels remain square. Forward/aft pivot stays24/-13;
  // visual width37 replaces the arrow's32, without touching collision geometry.
  const auto tl=vertex(-18.5f,24,0,0), tr=vertex(18.5f,24,1,0);
  const auto bl=vertex(-18.5f,-13,0,1), br=vertex(18.5f,-13,1,1);
  return {tl, bl, br, tl, br, tr};
}

ShipSprite::~ShipSprite() { release(); }
bool ShipSprite::initialize(CoreFunctions& f, const std::vector<unsigned char>& pixels, std::string& error) {
  release(); functions_ = &f;
  if (pixels.size() != kShipSpriteBytes) { error = "invalid prototype pixel count"; return false; }
  constexpr const char* vs = R"(#version 330 core
layout(location=0) in vec2 aPosition;
layout(location=1) in vec2 aUv;
layout(location=2) in vec4 aColor;
uniform mat4 uMvp; out vec2 vUv; out vec4 vColor;
void main(){gl_Position=uMvp*vec4(aPosition,0,1);vUv=aUv;vColor=aColor;})";
  constexpr const char* fs = R"(#version 330 core
in vec2 vUv; in vec4 vColor; uniform sampler2D uShip; uniform int uDisabled;
out vec4 fragment;
void main(){
 vec4 p=texture(uShip,vUv); fragment=vec4(p.rgb*vColor.rgb,p.a);
 if(uDisabled!=0 && (abs(vUv.x-vUv.y)<0.045 || abs(vUv.x+vUv.y-1.0)<0.045))
   fragment=vec4(1.0,0.2,0.2,1.0);
})";
  GLuint shaders[2]{};
  for (int i=0; i<2; ++i) {
    shaders[i]=f.glCreateShader(i==0 ? GL_VERTEX_SHADER : GL_FRAGMENT_SHADER);
    if (!shaders[i]) {
      error="prototype shader creation failed";
      for (auto shader:shaders) if(shader) f.glDeleteShader(shader);
      release(); return false;
    }
    const char* source=i==0 ? vs : fs;
    f.glShaderSource(shaders[i],1,&source,nullptr); f.glCompileShader(shaders[i]);
    GLint ok=0; f.glGetShaderiv(shaders[i],GL_COMPILE_STATUS,&ok);
    if (!ok) {
      error="prototype shader compile failed";
      for (auto shader:shaders) if(shader) f.glDeleteShader(shader);
      release(); return false;
    }
  }
  program_=f.glCreateProgram();
  if(!program_) {
    error="prototype program creation failed";
    for(auto shader:shaders) f.glDeleteShader(shader);
    release();return false;
  }
  for(auto shader:shaders) f.glAttachShader(program_,shader);
  f.glLinkProgram(program_);
  for(auto shader:shaders) f.glDeleteShader(shader);
  GLint linked=0; f.glGetProgramiv(program_,GL_LINK_STATUS,&linked);
  if(!linked) { error="prototype shader link failed"; release(); return false; }
  mvp_=f.glGetUniformLocation(program_,"uMvp");sampler_=f.glGetUniformLocation(program_,"uShip");
  disabled_=f.glGetUniformLocation(program_,"uDisabled");
  if(mvp_<0 || sampler_<0 || disabled_<0) { error="prototype uniforms missing";release();return false; }
  f.glGenVertexArrays(1,&vao_);f.glGenBuffers(1,&buffer_);
  f.glBindVertexArray(vao_);f.glBindBuffer(GL_ARRAY_BUFFER,buffer_);
  for(GLuint i=0;i<3;++i) f.glEnableVertexAttribArray(i);
  f.glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(FontVertex),nullptr);
  f.glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(FontVertex),reinterpret_cast<void*>(2*sizeof(float)));
  f.glVertexAttribPointer(2,4,GL_FLOAT,GL_FALSE,sizeof(FontVertex),reinterpret_cast<void*>(4*sizeof(float)));
  f.glGenTextures(1,&texture_);f.glActiveTexture(GL_TEXTURE0);f.glBindTexture(GL_TEXTURE_2D,texture_);
  f.glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,kShipSpriteSide,kShipSpriteSide,0,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
  f.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
  f.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  f.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  f.glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
  f.glBindTexture(GL_TEXTURE_2D,0);f.glBindVertexArray(0);f.glBindBuffer(GL_ARRAY_BUFFER,0);
  if(!vao_||!buffer_||!texture_) {error="prototype GPU resource creation failed";release();return false;}
  return true;
}

void ShipSprite::render(const math::Mat4& mvp,double x,double y,double yaw,bool damage,bool destroyed) {
  if(!ready()) return;
  auto& f=*functions_;const auto vertices=shipSpriteQuad(x,y,yaw,damage,destroyed);
  f.glUseProgram(program_);f.glUniformMatrix4fv(mvp_,1,GL_FALSE,mvp.value.data());
  f.glUniform1i(sampler_,0);f.glUniform1i(disabled_,destroyed ? 1 : 0);
  f.glActiveTexture(GL_TEXTURE0);f.glBindTexture(GL_TEXTURE_2D,texture_);
  f.glBindVertexArray(vao_);f.glBindBuffer(GL_ARRAY_BUFFER,buffer_);
  f.glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices.data(),GL_DYNAMIC_DRAW);
  f.glEnable(GL_BLEND);f.glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
  f.glDrawArrays(GL_TRIANGLES,0,6);f.glDisable(GL_BLEND);
  f.glBindVertexArray(0);f.glBindBuffer(GL_ARRAY_BUFFER,0);f.glBindTexture(GL_TEXTURE_2D,0);f.glUseProgram(0);
}
void ShipSprite::release() {
  if(!functions_) return;
  auto& f=*functions_;
  if(texture_) f.glDeleteTextures(1,&texture_);
  if(buffer_) f.glDeleteBuffers(1,&buffer_);
  if(vao_) f.glDeleteVertexArrays(1,&vao_);
  if(program_) f.glDeleteProgram(program_);
  program_=vao_=buffer_=texture_=0;mvp_=sampler_=disabled_=-1;
}
} // namespace helion::client
