#include "client/ship_sprite.h"
#include "client/core_renderer.h"
#include "shared/flight.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <unistd.h>

int main(int argc, char** argv) {
  using namespace helion::client;
  if (argc != 2) return 1;
  int failures=0;
  const auto check=[&](bool ok,const char* message){if(!ok){++failures;std::cerr<<message<<'\n';}};
  std::vector<unsigned char> pixels;std::string error;
  check(readShipSprite(argv[1],pixels,error),"actual BMP V4 decodes with explicit alpha");
  check(pixels.size()==65536,"prototype GPU footprint is bounded at64KiB");
  std::size_t opaque=0,clear=0,partial=0;
  for(std::size_t i=0;i<pixels.size();i+=4){
    check(pixels[i]<=pixels[i+3] && pixels[i+1]<=pixels[i+3] && pixels[i+2]<=pixels[i+3],
          "premultiplied filtering cannot reveal opaque colour in transparent pixels");
    opaque+=pixels[i+3]==255;clear+=pixels[i+3]==0;partial+=pixels[i+3]>0 && pixels[i+3]<255;
  }
  check(opaque>1000 && clear>1000 && partial>0,"ship has opaque body, transparent exterior and antialiased edges");
  std::ifstream source(argv[1],std::ios::binary);
  const std::vector<char> bmp{std::istreambuf_iterator<char>(source),{}};
  char directory[]="/tmp/helion-sprite-test-XXXXXX";
  const char* root=mkdtemp(directory);if(!root)return 1;
  const auto path=std::filesystem::path(root)/"fixture.bmp";
  const auto reject=[&](std::vector<char> bytes){
    {std::ofstream f(path,std::ios::binary);f.write(bytes.data(),bytes.size());}
    pixels={1,2,3};check(!readShipSprite(path.string(),pixels,error)&&pixels.empty()&&!error.empty(),
      "malformed assets fail closed into the geometry fallback");
  };
  if(bmp.size()==65658){
    auto b=bmp;b.resize(100);reject(b);
    b=bmp;b.push_back(0);reject(b);
    for(const std::size_t offset:{0u,10u,14u,18u,22u,26u,28u,30u,34u,54u,58u,62u,66u}){
      b=bmp;b[offset]^=0x7f;reject(b);
    }
  }else check(false,"fixture BMP exact byte size");
  std::filesystem::remove_all(root);
  check(!readShipSprite((path/"absent").string(),pixels,error),"missing asset is nonfatal");

  const auto quad=shipSpriteQuad(50,70,0,false,false);
  check(quad[0].x==31.5f&&quad[0].y==94&&quad[0].u==0&&quad[0].v==0,"image top left is local forward/port");
  check(quad[2].x==68.5f&&quad[2].y==57&&quad[2].u==1&&quad[2].v==1,"aft edge/pivot and uniform square-pixel scale");
  for(double yaw:{0.0,helion::flight::kPi/2,helion::flight::kPi,3*helion::flight::kPi/2}){
    const auto q=shipSpriteQuad(0,0,yaw,false,false);
    const auto nose=math::transform(math::rotationZ(-yaw),{q[0].x,q[0].y,0,1});
    check(std::abs(nose[0]+18.5f)<.0001 && std::abs(nose[1]-24)<.0001,
      "chase-camera rotation keeps sprite orientation consistent in all quadrants");
  }
  const auto damage=shipSpriteQuad(0,0,0,true,false);
  const auto disabled=shipSpriteQuad(0,0,0,false,true);
  check(damage[0].g<quad[0].g&&disabled[0].g<damage[0].g,"damage and disabled feedback remain distinct");
  if(!failures)std::cout<<"ship asset bounds, alpha, pivot, rotation, damage and malformed-input checks passed\n";
  return failures?1:0;
}
