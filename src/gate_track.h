#pragma once
#include "shared.h"

namespace departures {
constexpr float threshold=-2737.5f,deck=1682.288f;
FN float opening(float seconds){
 return ease(46.548f,47.203f,seconds)*(1-ease(50.4f,51.25f,seconds));
}
FN V doorLeaf(int s,float seconds){
 return v(49.713f,1683.841f,threshold+s*(.696f+1.414f*opening(seconds)));
}
}
