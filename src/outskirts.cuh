#pragma once
#include "shared.h"

namespace outskirts {
D bool surface(U mat){return mat>=TOWN_STONE&&mat<=TOWN_EDGE;}
D V finish(V x,V n,Face f,float px,V& base,float& gloss){
 float dusk=1-ease(.09f,.4f,P.sun.y);
 V amber=v(1.f,.52f,.2f),ice=v(.5f,.77f,1.f);
 if(f.mat==TOWN_ROOF){
   float patch=hash2(x.x*.023f,x.z*.023f)-.5f;
   base=mix(v(.034f,.042f,.053f),v(.12f,.115f,.108f),3.f*f.seed)*(1+.5f*patch*ease(40,10,px));
   gloss=.12f;
   return rgb(0);
 }
 if(f.mat==TOWN_EDGE){
   base=v(.31f,.27f,.22f);gloss=.15f;
   return amber*(.34f*dusk*ease(150,30,px));
 }
 float height=x.y+(x.x*x.x+x.z*x.z)/(2*R);
 float along=x.x*n.z-x.z*n.x,key=f.seed*517;
 float bay=31+26*f.seed;
 float sector=hash2(height/132,key),suite=hash2(along/84+key,height/66),room=hash2(along/bay,height/33);
 float storeys=ease(22,7,px),bands=ease(60,17,px),sectors=ease(190,60,px);
 float strip=mix(.55f,ease(.16f,.24f,fract(height/16.5f))*ease(.88f,.78f,fract(height/16.5f)),ease(8,3,px));
 float lit=mix(.46f,.16f+.6f*ease(.35f,.75f,room),storeys)*mix(1.f,.4f+1.2f*suite,bands)*mix(1.f,.75f+.5f*sector,sectors);
 float lobby=ease(.09f,.05f,fabsf(fract(height/132)-.5f))*sectors;
 bool glazed=f.mat==TOWN_GLASS;
 V stone=mix(v(.09f,.108f,.128f),v(.29f,.255f,.215f),ease(.2f,.85f,f.seed));
 base=glazed?mix(v(.045f,.075f,.1f),v(.1f,.125f,.14f),f.seed):stone*(.9f+.2f*(suite-.5f)*bands);
 base=base*(1-.25f*lobby);
 gloss=glazed?.34f:.13f;
 V tint=mix(amber,ice,ease(.5f,.78f,.7f*f.seed+.3f*hash2(key,3.f)));
 V window=tint*(lit*strip*(glazed?.42f:.27f)*(1-.45f*lobby));
 V street=amber*(.85f*expf(-fmaxf(0,height)/70.f)+.05f*expf(-fmaxf(0,height)/420.f));
 return (window+street)*dusk;
}
}
