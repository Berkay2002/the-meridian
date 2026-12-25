#pragma once
#include "shared.h"

namespace lifts {
constexpr float level=197,viaduct=542;
FN V cabin(int hand,float time){
 float a=hand<0?.075f*(time-99.25f)-.86f:2.56f+.083f*(time-100.26f);
 return v(hand*39.4f,413+289*sinf(a),38.5f);
}
FN V walk(float theta,float inset=0,float height=0){
 return v((35+inset)*cosf(theta)-2,level+height,(26+inset)*sinf(theta)+2);
}
FN V luminaires(int n){return walk(n*PI/6.f,-.97f,-4.51f);}
FN V apron(float u){return v(u,viaduct,61.f+.283f*u+13*(u*u/3600));}
FN V station(int side){return apron(side*26.f)-v(0,6.6f,3.8f);}
}
