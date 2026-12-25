#pragma once
#include "depths_layout.h"

namespace pavement {
using stalls::cover;
using stalls::chance;
using stalls::cloudy;
D bool within(V p){return fabsf(p.y)<.1f&&p.z>-206&&p.z<74&&fabsf(p.x)<24;}
static __noinline__ __device__ float strokeAt(float distance,float half,float width){
 return ease(half+.6f*width,half-.6f*width-.0001f,distance)*fminf(1,2*half/width);
}
struct Slab{V stone;float joint;};
D float course(float k){return k+.31f*(hash2(k,71)-.5f);}
D Slab slab(V p,float wx,float wz,float mottle,float grit){
 constexpr float deep=1.87f;
 float z=p.z/deep,row=floorf(z);
 if(z<course(row))row-=1;else if(z>=course(row+1))row+=1;
 float low=course(row)*deep,high=course(row+1)*deep;
 float wide=1.27f+.93f*hash2(row,13),x=p.x/wide+hash2(row,29),col=floorf(x);
 float key=hash2(col+131,row+57),left=col*wide,at=x*wide;
 float across=1,along=1;
 bool setts=hash2(row,43)<.06f||key<.043f;
 if(setts){across=6;along=7;}
 else if(key<.19f)across=2;
 else if(key<.33f)along=2;
 float sx=wide/across,sz=(high-low)/along;
 float j=floorf((p.z-low)/sz),shift=setts?.5f*sx*fract(j*.5f)*2:0,i=floorf((at-left+shift)/sx);
 float dx=fminf(at-left+shift-i*sx,left-shift+(i+1)*sx-at),dz=fminf(p.z-low-j*sz,low+(j+1)*sz-p.z);
 float half=setts?.017f:.0137f;
 float joint=fmaxf(strokeAt(fabsf(dx),half,wx),strokeAt(fabsf(dz),half,wz));
 float seen=ease(1.1f,.35f,fmaxf(wx/sx,wz/sz));
 float tone=mix(.5f,hash2(i+col*17,j+row*23),seen),hue=hash2(col+7,row+91);
 V stone=mix(v(.091f,.099f,.105f),v(.167f,.163f,.155f),.76f*tone+.21f*hue);
 stone=stone*mix(v(.93f,1.01f,1.07f),v(1.07f,1.f,.91f),hue);
 if(setts)stone=mix(v(.059f,.067f,.074f),v(.121f,.119f,.115f),tone);
 if(key>.93f&&!setts){
   float edge=fminf(dx,dz)-.05f-.077f*(mottle-.5f);
   float laid=ease(-.5f*wx,.02f+.5f*wx,edge);
   stone=mix(stone,v(.143f,.141f,.135f)*(.87f+.23f*mottle),laid);joint*=1-laid;
 }else if(key>.83f&&!setts){
   float f=(p.z-low)/(high-low),bend=.5f+.27f*sinf(f*3.1f+key*171)+.13f*(mottle-.5f);
   joint=fmaxf(joint,.83f*strokeAt(fabsf((at-left)/wide-bend)*wide,.0091f,wx));
 }
 return {stone*(1+.31f*(grit-.5f)),joint};
}
D void ironwork(V p,float wx,float wz,float grit,V& base,float& gloss){
 float width=fmaxf(wx,wz);
 V metal=v(.071f,.069f,.067f)*(.67f+.71f*grit);
 int k=int(roundf((p.z+171.3f)/19.7f));
 V q=v(p.x-(k%2?2.13f:-1.71f)*(k%3?1.f:1.37f),0,p.z+171.3f-19.7f*k);
 float r=stalls::reachOf(q.x,q.z);
 if(r<.6f&&fabsf(p.z)>depths::railZ+1.5f){
   float lid=ease(.36f+.5f*width,.36f-.5f*width,r),collar=strokeAt(fabsf(r-.385f),.023f,width);
   base=mix(base,metal*.83f,lid);base=mix(base,v(.017f,.017f,.017f),collar);
   gloss=mix(gloss,.19f,lid);
 }
 float side=p.x>0?1.f:-1.f,step=11.9f;
 float z=(fract((p.z+3.7f*side)/step)-.5f)*step,x=fabsf(p.x)-4.37f;
 float edge=fminf(.23f-fabsf(x),.23f-fabsf(z));
 if(edge>-.1f&&fabsf(p.z)>depths::railZ+1.5f){
   float frame=ease(-.5f*width,.5f*width,edge),slots=cover(x*13.7f,.27f,wx*13.7f)*ease(.01f,.05f,edge);
   base=mix(base,mix(metal,v(.009f,.011f,.012f),slots),frame);
   gloss=mix(gloss,.15f,frame);
 }
}
D float paint(V p,float wx,float wz,float chips){
 float mark=0,crossing=fabsf(p.z-(p.z>-7?17.3f:-32.1f));
 if(crossing<1.9f&&fabsf(p.x)<5.6f)mark=ease(1.43f+.5f*wz,1.43f-.5f*wz,crossing)*cover(p.x/1.13f,.23f,wx/1.13f);
 float lane=fabsf(p.x)-3.07f;
 if(fabsf(lane)<.3f)mark=fmaxf(mark,strokeAt(fabsf(lane),.047f,wx)*float(hash2(p.z*.31f,7)>.41f)*.83f);
 return mark*ease(.47f,.63f,chips);
}
struct Scrap{V tone;float amount;};
__constant__ const float scraps[8][3]={{.267f,.147f,.037f},{.267f,.147f,.037f},{.077f,.109f,.031f},{.077f,.109f,.031f},
 {.231f,.071f,.029f},{.287f,.267f,.223f},{.287f,.267f,.223f},{.077f,.119f,.143f}};
D Scrap litter(V p,float width){
 constexpr float size=.37f;
 float x=fabsf(p.x);
 if(x<4.6f||x>8.9f||width>.2f)return {rgb(0),0};
 float a=p.x/size,b=p.z/size;
 U key=hash32(U(int(floorf(a))+4096)*7919u+U(int(floorf(b))+4096)*104729u);
 if(chance(key)>.043f+.27f*ease(.9f,.1f,fabsf(x-6.75f))+.19f*ease(7.1f,8.3f,x))return {rgb(0),0};
 float large=chance(key+5),half=.041f+.057f*large*large,kind=chance(key+4),blur=.6f*width+.001f;
 float turn=2*PI*chance(key+1),u=(fract(a)-.5f)*size+.17f*(chance(key+2)-.5f),w=(fract(b)-.5f)*size+.17f*(chance(key+3)-.5f);
 float c=cosf(turn),e=sinf(turn),i=u*c+w*e,j=w*c-u*e;
 float inside=kind<.625f?.41f*half*(1-i*i/(half*half))-fabsf(j):fminf(half-fabsf(i),.71f*half-fabsf(j));
 V tone=stalls::colour(scraps[int(7.99f*kind)])*(.71f+.51f*chance(key+6));
 return {tone,ease(-blur,blur,inside)*fminf(1,half/blur)};
}
static __noinline__ __device__ V finish(V p,V n,V d,float px,V& base,float& gloss){
 float into=fmaxf(.06f,fabsf(d.y));
 float wx=px*sqrtf(1+d.x*d.x/(into*into)),wz=px*sqrtf(1+d.z*d.z/(into*into)),width=fmaxf(wx,wz);
 float grit=mix(.5f,cloudy(p*12.3f),ease(.11f,.03f,width)),mottle=cloudy(p*2.16f),chips=cloudy(p*6.45f),broad=cloudy(p*v(.31f,.1f,.19f));
 float x=fabsf(p.x),depth=waterDepth(p),film=puddle(depth),level=waterLevel(depth);
 float lane=2.55f+.83f*sinf(p.z*.047f);
 float worn=expf(-(x-lane)*(x-lane)*.61f)*(.57f+.61f*broad);
 Slab s=slab(p,wx,wz,mottle,grit);
 V stone=s.stone*(.83f+.31f*mottle);
 stone=mix(stone,stone*1.27f+rgb(.014f),sat(worn));
 float spill=ease(6.9f,8.1f,x)+.61f*ease(.71f,.13f,fabsf(x-6.45f));
 float soil=ease(.41f,.73f,.53f*chips+.35f*mottle+.17f*spill);
 stone=mix(stone,stone*.53f+v(.007f,.006f,.004f),.67f*soil);
 V filler=mix(v(.027f,.027f,.025f),v(.031f,.047f,.017f),ease(.53f,.71f,broad)*ease(1.1f,3.7f,fabsf(x-lane)));
 base=mix(stone,filler,sat(s.joint*(.93f-.31f*sat(worn))));
 gloss=.216f+.07f*sat(worn)-.09f*s.joint;
 float mark=paint(p,wx,wz,.61f*chips+.39f*mottle);
 base=mix(base,v(.363f,.337f,.271f),.51f*mark*(1-.6f*sat(worn)));
 ironwork(p,wx,wz,grit,base,gloss);
 float strip=fabsf(x-7.7f),dash=fract(p.z*.16f);
 if(strip<.18f&&dash<.46f&&chips+.27f*grit>.37f)base=v(.61f,.39f,.152f)*(1-.5f*s.joint);
 float drain=fabsf(x-6.45f);
 if(drain<.224f){
   float vents=mix(.23f,ease(.21f,.16f,fabsf(fract(p.z*5.2f)-.5f)),ease(.17f,.06f,wz))*ease(.195f,.13f,drain);
   base=mix(v(.102f,.11f,.112f),v(.013f,.02f,.022f),vents)*(.49f+.71f*grit);
   if(drain>.202f)base=rgb(.021f);
   gloss=.145f;
 }else{
   Scrap a=litter(p,width);
   base=mix(base,a.tone,a.amount*(1-.7f*film));
 }
 base=base*(1-.23f*level-.13f*film);
 gloss=mix(gloss+.31f*level,.83f,film);
 return strip<.074f&&dash<.09f?v(.66f,.26f,.057f):rgb(0);
}
}
