#pragma once
#include "cavern_air.h"

namespace depths {
D float phase(float cosine,float g){
 float k=1+g*g-2*g*cosine;
 return .0796f*(1-g*g)/(k*sqrtf(k));
}
D float fromShaft(V p){
 V c=cavern::skylight();
 float dx=p.x-c.x+sunLean*fmaxf(0,openingTop-p.y),dz=p.z-c.z;
 return sqrtf(dx*dx+dz*dz);
}
static __noinline__ __device__ V daylit(V p,V d){
 float out=fromShaft(p),inside=ease(openingRadius+3,openingRadius-9,out);
 return paleLight()*(expf(-dust*fmaxf(0,openingTop-p.y))*(sunPower*inside*(.012f+phase(dot(d,unit(v(sunLean,1,0))),.35f))+.2f*fminf(1,openingRadius/fmaxf(1,out))));
}
static __noinline__ __device__ V vapour(V o,V d,float reach,float murky,float t,float& through){
 V sum=rgb(0);
 through=1;
 ROLLED
 for(int i=0;i<streamers;i++){
   Streamer a=streamer[i];
   bool water=i<cascades;
   float ux=d.x-a.lean*d.y,qx=a.x+a.lean*(o.y-a.foot)-o.x,qz=a.z-o.z,level=sqrtf(ux*ux+d.z*d.z+1e-5f),s=(qx*ux+qz*d.z)/(level*level);
   V p=o+d*s;
   float up=(p.y-a.foot)/a.high;
   if(water)up=1-up;
   if(s<=0||s>reach||up<0||up>1)continue;
   float wide=girth(a,up),aside=(qx*d.z-qz*ux)/(level*wide),h=up*a.high;
   aside+=(water?.6f*ease(0,.17f,up):1.1f*ease(0,.12f,up))*(noise(v(.017f*h-.21f*t,7*i,3))-.5f);
   if(fabsf(aside)>1.8f)continue;
   float size=water?2.9f:.95f,along=water?.5f*(t-dropped(h)):h/(.5f*(a.wide+wide))-(1.5f/a.wide+.05f)*t,curl=.47f,share=.5f;
   ROLLED
   for(int k=0;k<4;k++){
     curl+=share*fmaxf(0,1-.0026f*s*size/wide)*(noise(v(size*aside+9*i,size*along,.13f*size*t+7*k))-.5f);
     share*=.57f;size*=2.3f;
   }
   float core=curl-(water?.17f:.42f)*aside*aside,left=(1-up)*sqrtf(1-up);
   float dense=water?ease(.33f,.62f,core)*ease(.36f,.62f,noise(v(1.3f*(t-dropped(h)),11*i,2.3f*aside)))*left:ease(.02f,.62f,core)*left*ease(0,.03f,up)/level;
   float shut=1-expf(-a.thick*dense*ease(50,170,s));
   sum=sum+(daylit(p,d)*(a.pale*curl)+v(1.f,.12f,.03f)*(a.ember*curl*expf(-.22f*h)))*(shut*through*expf(-murky*s));
   through*=1-shut;
 }
 return sum;
}
D float bank(V p,float t){
 float sheet=noise(v(p.x*.0019f+.004f*t,p.y*.0131f,p.z*.0019f)),curl=noise(v(p.x*.0087f-.02f*t,p.y*.027f,p.z*.0087f));
 return .12f+2.5f*ease(.42f,.68f,.66f*sheet+.34f*curl);
}
D float billow(V p,float t){
 float big=noise(v(p.x*.023f-.03f*t,p.y*.037f-.09f*t,p.z*.023f)),curl=noise(v(p.x*.071f,p.y*.094f-.21f*t,p.z*.071f));
 return ease(.4f,.68f,.64f*big+.36f*curl);
}
}
