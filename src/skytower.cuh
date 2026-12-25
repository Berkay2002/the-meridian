#pragma once
#include "skytower_layout.h"

namespace skytower {
struct Palette{V stone,metal,glass;float patina;};
D Palette palette(U k){
 switch(k){
 case 0:return {v(.447f,.437f,.406f),v(.112f,.129f,.137f),v(.021f,.066f,.083f),.1f};
 case 1:return {v(.493f,.421f,.319f),v(.387f,.243f,.111f),v(.026f,.051f,.058f),.5f};
 case 2:return {v(.171f,.189f,.197f),v(.429f,.261f,.112f),v(.021f,.061f,.079f),.6f};
 case 3:return {v(.263f,.304f,.303f),v(.297f,.336f,.347f),v(.021f,.098f,.117f),.1f};
 case 4:return {v(.473f,.461f,.417f),v(.141f,.263f,.223f),v(.022f,.062f,.076f),.8f};
 case 5:return {v(.281f,.197f,.144f),v(.402f,.223f,.107f),v(.031f,.043f,.046f),.6f};
 case 6:return {v(.331f,.374f,.404f),v(.091f,.108f,.119f),v(.017f,.053f,.086f),.1f};
 default:return {v(.417f,.352f,.262f),v(.071f,.126f,.107f),v(.021f,.049f,.054f),.4f};
 }
}
D float cover(float x,float half,float width){
 width=fmaxf(width,.0004f);
 auto area=[&](float s){float k=floorf(s+.5f);return k*2*half+fmaxf(-half,fminf(half,s-k));};
 return sat((area(x+.5f*width)-area(x-.5f*width))/width);
}
struct Wall{float u,y,wu,wy;};
D Wall wall(V p,V n,V d,float px){
 V t=unit(v(n.z,0,-n.x));
 float into=fmaxf(.07f,-dot(d,n)),slide=dot(d,t);
 return {p.x*t.x+p.z*t.z,p.y,px*sqrtf(1+slide*slide/(into*into)),px*sqrtf(1+d.y*d.y/(into*into))};
}
D float daylight(){return ease(.082f,.573f,P.sun.y);}
D V stone(V p,V n,V d,Palette c,Finish s,float px,V& base,float& gloss){
 float cloud=noise(p*v(.013f,.007f,.013f)),run=noise(v(p.x*.17f,p.y*.011f,p.z*.17f));
 float joint=0,block=.5f;
 if(fabsf(n.y)<.6f){
   Wall w=wall(p,n,d,px);
   joint=cover(w.y/storey,.035f,w.wy/storey);
   block=mix(.5f,hash2(w.u/bay+s.key,w.y/storey),ease(6,1.3f,fmaxf(w.wu,w.wy)));
 }
 float stain=ease(.47f,.79f,.64f*run+.36f*cloud);
 base=c.stone*(.84f+.16f*hash2(float(s.key),3)+.13f*(block-.5f));
 base=mix(base,v(.083f,.077f,.069f),.41f*stain)*(1-.38f*joint);
 if(n.y>.6f)base=base*.62f;
 gloss=.09f+.05f*block;
 return rgb(0);
}
D V metal(V p,V n,Palette c,Finish s,V& base,float& gloss){
 float cloud=noise(p*v(.031f,.017f,.031f)),run=noise(v(p.x*.41f,p.y*.027f,p.z*.41f));
 float worn=c.patina*ease(.41f,.73f,.57f*cloud+.43f*run);
 base=mix(c.metal*(.82f+.27f*hash2(float(s.key),7)),v(.087f,.172f,.149f),worn)*(.86f+.23f*run);
 gloss=(.36f-.21f*worn)*mix(1.f,.23f,ease(.35f,.7f,fabsf(n.y)));
 return rgb(0);
}
D V facade(V p,V n,V d,Palette c,Finish s,float px,V& base,float& gloss){
 if(fabsf(n.y)>.72f)return stone(p,n,d,c,s,px,base,gloss);
 Wall w=wall(p,n,d,px);
 float level=w.y/storey,col=w.u/bay,wl=w.wy/storey,wc=w.wu/bay,soft=fmaxf(w.wu,w.wy);
 float slab=0,post=0,trimmed=0;
 V solid=c.stone;
 switch(s.skin){
 case RIBBON:slab=cover(level,.21f,wl);post=cover(col*2,.045f,wc*2);break;
 case PIERS:slab=cover(level,.17f,wl);post=cover(col,.19f,wc);trimmed=1;break;
 case GRID:slab=cover(level,.27f,wl);post=cover(col*2,.23f,wc*2);break;
 case CURTAIN:slab=cover(level,.07f,wl);post=cover(col*2,.035f,wc*2);solid=c.metal;break;
 case PLANT:slab=cover(level*3,.27f,wl*3);post=cover(col*.5f,.07f,wc*.5f);solid=c.metal*.71f;break;
 default:slab=cover(level*.5f,.06f,wl*.5f);post=cover(col,.06f,wc);solid=c.metal;
 }
 float floor=floorf(level),zone=floorf(col*.25f),tier=floorf(w.y/group);
 float reveal=cover(w.y/group,.055f,w.wy/group);
 float pane=hash2(floorf(col*2)+s.key,floor),panel=hash2(floorf(col*.5f)+s.key*3.f,floorf(level*.5f));
 float mirror=mix(.5f,.4f*mix(.5f,pane,ease(2.1f,.5f,soft))+.6f*panel,ease(9,3,soft));
 float cloud=noise(p*v(.011f,.006f,.011f)),run=noise(v(p.x*.19f,p.y*.013f,p.z*.19f));
 V glass=c.glass*(.61f+.83f*mirror)*(.81f+.39f*cloud);
 float day=daylight();
 float share=(s.skin==LOBBY?.93f:s.skin==PLANT?0:.21f+.11f*hash2(tier+s.key,91))*mix(1.f,.57f,day);
 float busy=hash2(zone+s.key*5.f,floor)<share?1.f:.04f;
 float suite=hash2(floorf(col)+s.key*2.f,floor+37)<share?1.f:.04f;
 float suites=.45f*share+.55f*(hash2(zone+s.key*7.f,floorf(level/3)+211)<share?1.f:.04f);
 float lit=mix(share,mix(suites,mix(busy,suite,s.skin==GRID?.81f:.27f),ease(5.3f,2.3f,soft)),ease(21,8,soft));
 V lamp=mix(v(1.29f,.83f,.41f),v(.71f,.89f,1.04f),s.skin==LOBBY?.12f:ease(.55f,.8f,hash2(tier+7,s.key)));
 float joint=cover(level,.035f,wl);
 float stain=ease(.47f,.79f,.64f*run+.36f*cloud);
 V wallColour=mix(solid*(.87f+.21f*mix(.5f,panel,ease(13,4,soft))),v(.079f,.074f,.067f),.37f*stain)*(1-.3f*joint);
 V spandrel=trimmed>0?mix(c.metal*.67f,c.glass,.31f):wallColour;
 float open=(1-slab)*(1-post);
 base=(wallColour*post+spandrel*(slab*(1-post))+glass*open)*(1-.43f*reveal);
 gloss=mix(.1f,.63f-.17f*stain,open);
 return lamp*(lit*open*(1-reveal)*mix(.79f,.18f,day)*(s.skin==LOBBY?1.4f:1.f));
}
D V finish(V p,V n,V d,Face f,float px,V& base,float& gloss){
 Finish s=unpack(f.seed);
 Palette c=palette(s.palette);
 switch(f.mat){
 case SKYTOWER_FACADE:return facade(p,n,d,c,s,px,base,gloss);
 case SKYTOWER_STONE:return stone(p,n,d,c,s,px,base,gloss);
 case SKYTOWER_METAL:return metal(p,n,c,s,base,gloss);
 case SKYTOWER_LAMP:base=rgb(.4f);gloss=.1f;return v(1.57f,1.13f,.63f)*mix(1.31f,.83f,daylight());
 default:{
   float patch=noise(p*.23f);
   base=mix(v(.043f,.079f,.027f),v(.127f,.163f,.051f),.6f*patch+.4f*hash2(float(s.key),11));gloss=.07f;
   return rgb(0);
 }
 }
}
}
