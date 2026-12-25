#pragma once
#include "compact.h"

ONCE V plume(V from,V ray,float end,float wide){
 V glow=rgb(0);
 ROLLED
 for(int i=0;i<3;i++){
   float axial=i==0?6.f:i==1?12.f:36.f,radius=(i==0?2.f:i==1?4.4f:6.f)*wide;
   V scale=v(1/axial,1/radius,1/radius);
   V origin=(from-v(.7f*axial,0,0))*scale,travel=ray*scale;
   float inv=rsqrtf(dot(travel,travel)),proj=-dot(origin,travel)*inv;
   V off=origin+travel*(proj*inv);
   float r2=dot(off,off);
   if(r2>7||proj<0||end<proj*inv)continue;
   glow=glow+(i==0?v(1.05f,1.9f,2.2f):i==1?v(.035f,.15f,.215f):v(.004f,.013f,.021f))*(expf(-r2)*fminf(1,radius*inv/7.f));
 }
 return glow;
}
ONCE V throat(float y,float z){
 float r=hypotf(y,z),spin=atan2f(y,z);
 float petal=1+.22f*sinf(9*spin+13*r)*ease(.15f,.5f,r);
 return v(7.6f,8.9f,9.4f)*expf(-r*r*9)+v(.34f,1.72f,2.3f)*(petal*ease(1.02f,.1f,r))+v(.02f,.07f,.16f);
}
