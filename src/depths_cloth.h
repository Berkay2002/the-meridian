#pragma once
#include "depths_layout.h"

namespace depths {
constexpr float hairSeed=1,linenSeed=2,leatherSeed=3;
constexpr float eyeWhite=.95f,irisSeed=1.5f,nailSeed=2.5f;
constexpr float fireReach=.62f;
FN float fireShade(V p){
 V q=p-barrel()-v(0,.22f,0);
 float r2=dot(q,q);
 return r2/(r2+fireReach);
}
}
