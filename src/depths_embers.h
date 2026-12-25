#pragma once
#include "shared.h"
#include "compact.h"

namespace depths {
struct Ember{V p,hue;float size;int axis;float plane,a0,a1,b0,b1;};
enum Hearth{WATCHED,SHOPLIGHT,STOVE,REDROOM,TORNROOM,UNDERFLOOR,TUNNEL,WATCHER,EMBERS};
TABLE Ember hearth[EMBERS]={
 {{2.75f,-24.2f,13.7f},{21.f,4.8f,.8f},1.1f,2,11.35f,1.04f,2.46f,-25.45f,-21.6f},
 {{.6f,-33.6f,16.2f},{52.f,4.f,1.6f},1.6f,2,11.2f,-5.8f,5.8f,-38.6f,-33.1f},
 {{-4.4f,-50.5f,13.4f},{62.f,13.5f,2.2f},1.2f,2,11.f,-6.7f,-2.f,-51.3f,-46.4f},
 {{4.9f,-64.6f,13.8f},{85.f,6.f,2.4f},1.2f,2,11.f,2.f,6.7f,-66.5f,-62.f},
 {{-6.6f,-62.9f,-13.7f},{26.f,1.6f,.8f},1.5f,0,-5.9f,-18.4f,-11.2f,-66.f,-61.7f},
 {{-2.6f,-82.9f,-22.6f},{92.f,8.f,3.f},1.3f,1,-78.6f,-5.6f,5.6f,-46.f,-24.f},
 {{-12.6f,-45.2f,5.6f},{70.f,5.2f,2.f},1.4f,0,-6.9f,1.5f,7.9f,-49.5f,-43.1f},
 {{10.1f,-69.9f,-12.7f},{30.f,1.9f,.8f},1.3f,0,6.4f,-19.f,-11.2f,-71.6f,-63.f}};
SHARED float along(V p,int axis){return axis==0?p.x:axis==1?p.y:p.z;}
SHARED V emberLight(V p,V n){
 constexpr float reach=15*15;
 V sum=v(0,0,0);
 if(p.y>-10||p.y<-98)return sum;
 ROLLED
 for(int i=0;i<EMBERS;i++){
   Ember e=hearth[i];
   V q=e.p-p;
   float r2=dot(q,q),c=dot(n,q);
   if(r2>reach||c<=0)continue;
   float from=along(p,e.axis)-e.plane,to=along(e.p,e.axis)-e.plane,open=1;
   if(from*to<0){
     V at=mix(p,e.p,from/(from-to));
     float a=e.axis==0?at.z:at.x,b=e.axis==1?at.z:at.y;
     open=ease(e.a0-.2f,e.a0+.2f,a)*ease(e.a1+.2f,e.a1-.2f,a)*ease(e.b0-.2f,e.b0+.2f,b)*ease(e.b1+.2f,e.b1-.2f,b);
   }
   sum=sum+e.hue*(open*c/(sqrtf(r2)*(r2+e.size))*ease(reach,.4f*reach,r2));
 }
 return sum;
}
}
