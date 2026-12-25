#pragma once
#include "shared.h"

namespace nightliner {
constexpr int decks=4;
constexpr int boats=7;
constexpr float firstBoat=-104,boatPitch=18.5f,boatLift=1.9f;
constexpr float firstDeck=2.4f,storey=3.3f,pane=1.75f,cabinPitch=2.9f;
FN float sheer(float x){return 8.4f+.00021f*(x-30)*(x-30);}
FN float belt(float x){float q=x-22;return -6.8f+(q<0?.00067f:.00025f)*q*q;}
FN V engine(int side){return side?v(146,-1.6f,19.5f*side):v(150,3.6f,0);}
FN float bore(int side){return side?6.7f:7.6f;}
}
