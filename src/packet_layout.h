#pragma once
#include "shared.h"

namespace packet {
FN bool surface(U material){return material>=LINER_IVORY&&material<=LINER_HOT;}
struct Drive {V lip;float size;};
constexpr int drives=5;
FN Drive drive(int i){
 if(!i)return {v(207,16,0),17.6f};
 float side=(i&1)?1.f:-1.f;
 if(i<3)return {v(201,-13,28*side),18.6f};
 return {v(184,13,44*side),9.2f};
}
FN V local(Cam frame,V vector){
 return v(dot(vector,frame.r),dot(vector,frame.u),dot(vector,frame.f));
}
FN V world(Cam frame,V vector){
 return frame.r*vector.x+frame.u*vector.y+frame.f*vector.z;
}
constexpr int piers=8;
FN float pier(int j){return -112.f+29.f*j;}
FN V flood(int j,float sign){return v(pier(j)+3.6f,-34.42f,sign*15.3f);}
FN V dockTint(int j){return j==0||j==3||j==6?v(.69f,.82f,.92f):v(1,.63f,.325f);}
FN V terminal(){return v(-175,-31,6);}
}
