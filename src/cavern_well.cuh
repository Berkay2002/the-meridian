#pragma once
#include "cavern_well.h"

namespace cavern {
struct Chord{float cs,sn,high,wide,aside,reach;};
constexpr int chords=3;
TABLE Chord chord[chords]={{-.4611f,.8874f,82,11,71,118},{.8139f,.5810f,176,9,-112,143},{-.4008f,-.9162f,236,12,58,96}};
D float ramp(float x,float from,float slope){return sat((x-from)*slope);}
D float storeyOf(float high){float wave=high/121;return high/27+.62f*fabsf(2*(wave-floorf(wave))-1)+.1f;}
static __noinline__ __device__ float spanned(float px,float pz,V d,float limit,float fine){
 float seen=1;
 ROLLED
 for(int i=0;i<chords;i++){
   Chord c=chord[i];
   float t=c.high/d.y,x=px+d.x*t,z=pz+d.z*t;
   float along=skyR+x*c.cs+z*c.sn,aside=z*c.cs-x*c.sn-c.aside;
   if(t<limit&&fabsf(aside)<.5f*c.wide&&along<c.reach+aside){
     float across=aside/c.wide,run=along/c.wide,zig=fabsf(2*fract(.5f*run)-1)-.5f;
     seen=1-mix(.55f,fmaxf(ramp(fabsf(across),.34f,25),fmaxf(ramp(-fabsf(across-.8f*zig),-.12f,25),ramp(-fabsf(fract(run)-.5f),-.08f,33))),fine);
   }
 }
 return seen;
}
static __noinline__ __device__ V well(V x,V d,float film){
 V s=skylight();
 float px=x.x-s.x,pz=x.z-s.z,a=fmaxf(1e-6f,d.x*d.x+d.z*d.z),h=(px*d.x+pz*d.z)/a,rise=fmaxf(.02f,d.y);
 float off=(px*px+pz*pz)/a-h*h,wall=sqrtf(fmaxf(0,skyR*skyR/a-off))-h,wide=2*len(P.a.u)/P.height*(len(x-P.a.o)+wall);
 float sky=2.85f+3.5f*noise(v(x.x*.011f+d.x*3,.05f*film,x.z*.011f+d.z*3));
 constexpr int steps=16;
 constexpr float inner=skyR-38;
 float from=fmaxf(0,sqrtf(fmaxf(0,inner*inner/a-off))-h);
 float tone=-1,fine=ramp(-wide,-3.4f,.5f),high=0,bay=0,storey=1e6f,level=0,up=0,sector=0,reached=wall,deep=0;
 ROLLED
 for(int i=1;i<=steps&&tone<0;i++){
   float t=mix(from,wall,float(i)/steps),before=storey;
   storey=storeyOf(rise*t);level=floorf(storey);
   bool below=level>before;
   if(below)t-=(storey-level)/(storey-before)*(wall-from)/steps;
   high=rise*t;
   reached=t;
   if(high>wellDeep)break;
   float qx=px+d.x*t,qz=pz+d.z*t,in=skyR-sqrtf(qx*qx+qz*qz),turn=atan2f(qz,qx)/(2*PI);
   turn=fminf(turn-floorf(turn),.99999f);
   up=below?0:storey-level;bay=turn*wellBays;sector=turn*wellSectors;
   float jag=noise(v(bay*1.9f,level*7,3))-.5f,reach=fminf(3+.5f*high,galleryReach(int(level),int(sector+.5f*jag+wellSectors))+7*jag);
   if(in<reach){
     if(below){
       float beam=fmaxf(fmaxf(ramp(-fabsf(fract(bay)-.5f),-.1f,14),.42f*ramp(-fabsf(fract(4*bay)-.5f),-.26f,5)),ramp(in,reach-2.4f,.8f));
       tone=(.03f+.1f*sat(in/reach))*(.6f+.8f*hash2(sector,level))*(1+2.6f*beam*fine);
       deep=1;
     }else if(up<.085f)tone=2.3f;
   }
   if(tone>=0)break;
   Post post=posts[int(turn*buttresses)];
   float aside=fabsf(turn-post.turn)*(2*PI*skyR),proud=in-fminf(2+.4f*high,post.deep);
   if(aside<post.half&&proud<0){tone=proud>-3.2f?1.1f-.6f*ramp(aside/post.half,.55f,2.2f):.16f;break;}
   int run=int(turn*20);
   float pipe=(turn*20-run-.5f)*(2*PI*skyR/20)-9*fract(run*.618f)+4.5f;
   if(in<7&&fabsf(pipe)<5.2f&&hash2(run,.5f*storey)>.32f){
     float round=fract((pipe+5.2f)/3.47f)-.5f;
     tone=mix(.4f,.9f-3.5f*round*round,fine);
   }
 }
 float seen=spanned(px,pz,v(d.x,rise,d.z),reached,fine),lift=sat(high/wellDeep),lit=sky;
 if(tone<0&&high<=wellDeep){
   float key=hash2(bay,level),across=fabsf(fract(bay)-.5f);
   tone=mix(1.9f,mix(1.7f,.08f,ramp(up,.12f,1.5f)),ramp(galleryReach(int(level)+1,int(sector)),2,.07f))*(.66f+.68f*key);
   if(key<.78f){
     float hole=ramp(-across,-.17f-.16f*key,25)*ramp(-up,-.36f-.34f*key,25);
     tone=mix(tone,.03f,hole);deep=hole;
   }else tone*=1-.75f*fine*ramp(-fabsf(fract(up*5)-.5f),-.24f,12);
   tone*=(1.32f-.72f*ramp(noise(v(bay*4.7f,high*.021f,5)),.44f,5))*(1-.62f*ramp(noise(v(bay*1.3f,high*.05f,11)),.57f,9));
 }
 if(tone>=0)lit=mix((.27f+1.05f*lift+4.9f*lift*lift)*tone,sky,mix(.03f+.2f*lift*lift,.012f+.05f*lift*lift,deep));
 return skyHue()*mix(.16f,lit,seen);
}
}
