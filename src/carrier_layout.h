#pragma once
#include "shared.h"

namespace foundry {
constexpr int wellCount=6,lockCount=5,lampReach=9;
FN bool surface(U mat){
 return (mat>=PLATE&&mat<=KEEL_ARC)||(mat>=CARRIER_BOX&&mat<=CARRIER_BULB);
}
FN float wellZ(int i){return -252+98.f*i;}
FN float wellBeam(int i){return 17.5f+6*sinf(PI*(i+.73f)/6.f);}
FN bool wellLit(int i){return i==4||i==2;}
FN V wellBase(int i,int side){return v(float(side)*wellBeam(i),0,wellZ(i));}
FN V fanAxis(int i,int side){return wellBase(i,side)+v(0,-13.56f,i%2?13.f:-13.f);}
FN V bowLamp(int row,int side){return v(12.4f*side,row?-5.9f:-3.1f,row?-331.f:-365.f);}
constexpr float gantryZ=55.4f,gantryFloor=-13.1f;
FN V gantryLamp(int side){return v(3.6f*side,-11.3f,gantryZ-3.4f);}
FN V driveAxis(int side){return v(12.7f*side,0,346);}
constexpr float workHeight=-8.7f;
FN V workLamp(int i,int side){return wellBase(i,side)+v(-4.1f*side,workHeight,i%2?-26.f:26.f);}
}
