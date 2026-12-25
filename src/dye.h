#pragma once
#include "shared.h"

namespace dye {
enum Weave{CLOTHES,OILSKIN,REFLEX,PAPER,SHELL};
constexpr int levels=64;
FN int level(float x){return int((levels-1)*sqrtf(sat(x))+.5f);}
FN float pack(V hue,int weave=CLOTHES){
 return float(1+level(hue.x)+levels*(level(hue.y)+levels*(level(hue.z)+levels*weave)));
}
FN bool packed(float seed){return seed>=1;}
FN int weave(float seed){return (int(seed)-1)/(levels*levels*levels);}
FN V colour(float seed){
 int code=int(seed)-1;
 V a=v(float(code%levels),float(code/levels%levels),float(code/(levels*levels)%levels))/float(levels-1);
 return a*a;
}
FN float shade(float seed,float k){return pack(colour(seed)*k,weave(seed));}
}
