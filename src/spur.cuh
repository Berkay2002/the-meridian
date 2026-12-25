#pragma once
#include "spur_night.h"
#include "night.cuh"

D float spurCell(float a,float b,float width,float depth,float footprint){
 return mix(.5f,hash2(a/width,b/depth),ease(.74f,.31f,footprint/fminf(width,depth)));
}
D float spurRare(float a,float b,float width,float depth,float share,float footprint){
 return mix(share,float(hash2(a/width,b/depth)<share),ease(.74f,.31f,footprint/fminf(width,depth)));
}
D float spurSeam(float a,float pitch,float share,float footprint){
 float px=footprint/pitch;
 return mix(share,luminousStreet(a/pitch,share,px),ease(.61f,.24f,px));
}
D float spurStreak(V q,float size,float footprint){
 return mix(.5f,noise(q),ease(.93f,.41f,footprint/size));
}
D V spurLight(V q,V n,V up,V d,U material,float seed,float footprint,float sunlit,float circuit,
              float day,V amber,V skyLight){
 V b=survey::spur::coordinates(q);
 float along=b.x,across=b.z;
 float top=sat(dot(n,up));
 bool wall=top<.24f;
 float a=wall?along+across:along,w=wall?q.y+.5f*(q.x*q.x+q.z*q.z)/R:across;
 float direct=sat(dot(n,P.sun))*sunlit;
 float fresnel=powf(1-sat(-dot(n,d)),4.f);
 float quarter=noise(v(along*.00083f,17.3f,across*.00114f));
 float stain=noise(v(along*.0043f,seed*3+31.7f,across*.0061f));
 float run=wall?spurStreak(v(a*.031f,w*.0037f,5.1f),32,footprint)
               :spurStreak(v(along*.0137f,63.1f,across*.0021f),73,footprint);
 float sheet=spurCell(a+317*seed,w,86,57,footprint);
 float patch=spurCell(a,w+211*seed,37,24,footprint);
 float lap=spurSeam(w,wall?19.f:43.f,.071f,footprint)+.7f*spurSeam(a,71,.043f,footprint);
 float dirt=.41f*stain+.34f*run+.25f*quarter;
 float tone=sat(.12f+.67f*seed+.27f*(quarter-.5f)+.41f*(stain-.5f)+.27f*(run-.5f)+.17f*(sheet-.5f)+.14f*(patch-.5f));
 float wear=1-.43f*lap;
 if(wall){
   float bay=spurCell(a,w,173,311,footprint),ledge=spurSeam(w,227,.11f,footprint);
   tone=sat(tone+.52f*(bay-.5f));
   wear*=1-.34f*ledge-.27f*spurSeam(a,97,.16f,footprint);
 }
 V base=v(.027f,.034f,.041f)*(.71f+.67f*tone);
 V emission=rgb(0);
 float gloss=.018f;
 float vent=spurRare(a,w,31,29,.16f,footprint);
 if(material==SPUR_ROOF){
   V slate=mix(v(.071f,.086f,.1f),v(.271f,.289f,.3f),tone);
   V zinc=mix(v(.097f,.095f,.089f),v(.357f,.348f,.317f),tone);
   base=mix(slate,zinc,ease(.31f,.74f,.6f*quarter+.4f*seed));
   base=mix(base,v(.121f,.079f,.056f),.47f*ease(.54f,.79f,dirt));
   base=base*(1-.51f*vent*(1-.7f*float(wall)));
   gloss=.021f+.034f*(1-dirt);
 }else if(material==SPUR_BRONZE){
   base=mix(v(.048f,.045f,.045f),v(.169f,.137f,.112f),tone);
   base=mix(base,v(.074f,.091f,.089f),.52f*ease(.49f,.72f,stain));
   gloss=.027f+.03f*(1-dirt);
 }else if(material==SPUR_GLASS){
   V reflected=d-n*(2*dot(d,n));
   float ceiling=sat(dot(up,reflected));
   float sky=ceiling*(.47f+.53f*noise(q*.00061f+reflected*5.2f));
   float bay=spurCell(a+97*seed,w,143,91,footprint);
   float clean=(1.09f-.79f*dirt-.23f*sheet)*(.46f+.79f*bay);
   float bars=1-.58f*spurSeam(a,29,.13f,footprint)-.31f*spurSeam(w,53,.09f,footprint);
   base=mix(v(.057f,.063f,.064f),v(.015f,.027f,.036f),clean)*(.8f+.4f*tone);
   gloss=.05f+.19f*clean*clean;
   emission=skyLight*((.187f*sky+.24f*fresnel)*clean*bars*day);
   float occupied=ease(.67f,.77f,seed)*(.27f+1.46f*bay);
   V lamp=mix(v(.31f,.43f,.49f),v(.81f,.49f,.23f),ease(.27f,.61f,fract(seed*7.3f)));
   emission=emission+lamp*(occupied*bars*(.26f+.79f*circuit));
   wear=1;
 }else if(material==SPUR_BEACON){
   float lens=spurSeam(a,61,.24f,footprint);
   base=v(.04f,.047f,.053f);
   emission=v(.35f,.64f,.82f)*(lens*(1.21f+1.4f*circuit));
 }else if(material==SPUR_LAMP){
   float lens=spurSeam(a,79,.27f,footprint);
   float live=ease(.29f,.63f,hash2(along/313,across/170));
   base=v(.053f,.049f,.044f)*(.7f+.6f*tone);
   emission=v(1.f,.451f,.147f)*(lens*(.23f+.77f*live)*(2.17f+2.6f*circuit));
 }else{
   base=base*(1+.36f*ease(230,110,fabsf(across)));
   base=base*(1-.4f*vent);
 }
 if(wall&&material!=SPUR_GLASS&&material!=SPUR_LAMP&&material!=SPUR_BEACON){
   float storey=spurSeam(w+9,23,.19f,footprint);
   float room=spurRare(a,w,41,23,.13f,footprint);
   emission=emission+v(.74f,.47f,.24f)*(storey*room*(.11f+.83f*circuit));
 }
 V incoming=skyLight*(.35f+.53f*top)+amber*(1.59f*day*direct)+v(1,.51f,.21f)*(.79f*circuit*(1-.6f*top)*(1-day));
 float hour=ease(.067f,.002f,dot(up,P.sun))*mix(.45f,1.f,ease(420000,160000,P.a.o.y));
 if(hour>0){
   emission=emission+survey::spur::stationNight(along,across,w,wall,material,seed,footprint)*hour;
   incoming=incoming+v(1,.52f,.22f)*(.16f*hour);
 }
 float sheen=powf(sat(dot(unit(P.sun-d),n)),mix(14.f,61.f,sat(4*gloss)));
 return base*incoming*wear+amber*(day*sunlit*gloss*sheen)+emission+skyLight*(.31f*gloss*fresnel);
}
