#pragma once
#include "shared.h"

namespace skytower {
enum Skin:U{RIBBON,PIERS,GRID,CURTAIN,PLANT,LOBBY,skins};
constexpr float storey=4.2f,group=25.2f,bay=8.4f;
constexpr U palettes=8;
struct Finish{U skin,palette,key;};
FN float pack(Finish f){return (f.skin|f.palette<<3|f.key<<6)*(1.f/16777216);}
FN Finish unpack(float seed){
 U c=U(seed*16777216.f+.5f);
 return {c&7,c>>3&7,c>>6&4095};
}
FN bool surface(U m){return m>=SKYTOWER_FACADE&&m<=SKYTOWER_LEAF;}
FN bool lit(U m){return m==SKYTOWER_FACADE||m==SKYTOWER_LAMP;}
}
