#pragma once
#include "travellers.h"
#include "gate_track.h"

namespace departures {
struct PlatformWalk {
 static constexpr int count=5;
 int index;
 float facing()const{return index%2?1.f:-1.f;}
 float height()const{return 1.63f+.26f*rnd(index+2);}
 float rate()const{return .157f+.047f*rnd(index+9);}
 float yaw()const{return facing()>0?0:PI;}
 unsigned identity()const{return 309+index;}
 float offset()const{return 8.1f+index*.29f;}
 float fraction(float t)const{return tanhf((t-47)*rate());}
 float velocity(float t)const{float u=fraction(t);return 7*rate()*(1-u*u);}
 float phase(float t)const{return (7*fraction(t)+offset())*wardrobe::phaseScale/height();}
 float gait(float t)const{return ease(.03f,.59f,velocity(t));}
 V root(float t)const{
   return v(47.17f+facing()*.71f,deck,-2753+6*index+facing()*7*fraction(t));
 }
 V heel(float t,int side)const{
   V a=wardrobe::ankleAt(phase(t),side,gait(t));
   return root(t)+v(facing()*a.x,a.y-.049f,facing()*(a.z-.029f))*height();
 }
 void draw(Mesh& m,float t)const{
   traveller(m,root(t),height(),yaw(),identity(),phase(t),gait(t),t);
 }
 template<class Emit>void contacts(float start,float end,Emit emit)const{
   for(int side:{-1,1}){
     float bias=wardrobe::cycleAt(0,side);
     int first=int(ceilf(wardrobe::cycleAt(phase(start),side)-.5f));
     int last=int(floorf(wardrobe::cycleAt(phase(end),side)-.5f));
     for(int turn=first;turn<=last;turn++){
        float distance=(turn+.5f-bias)*(2*PI*height()/wardrobe::phaseScale)-offset();
        float t=47+atanhf(distance/7)/rate();
        emit(t,identity(),side,heel(t,side),velocity(t),height());
     }
   }
 }
};
}
