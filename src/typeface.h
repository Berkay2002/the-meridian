#pragma once
#include "shared.h"
#include "compact.h"

namespace script {
using Pen=unsigned long long;
constexpr int perGlyph=4,glyphs=24,blank=25;
constexpr float baseline=1,tall=7;
struct Stroke{float ax,ay,bx,by,bend;bool drawn;};
#define DRAWN __host__ __device__ constexpr
DRAWN Pen go(int ax,int ay,int bx,int by,int bend=0){
 return Pen(ax|ay<<3|bx<<6|by<<9|(bend+8)<<12);
}
DRAWN Pen dot(int x,int y){return go(x,y,x,y);}
DRAWN Pen draw(Pen a,Pen b=0,Pen c=0,Pen d=0){return a|b<<16|c<<32|d<<48;}
SHARED Stroke stroke(Pen pen,int k){
 U s=U(pen>>(16*k))&0xffffu;
 return {float(s&7),float(s>>3&7),float(s>>6&7),float(s>>9&7),(float(s>>12)-8)*.25f,s!=0};
}
TABLE Pen letters[glyphs]={
 draw(go(1,1,1,7),go(1,3,4,3,-3),go(4,3,4,5),go(0,6,2,6)),
 draw(go(1,5,1,1,5),go(1,3,3,3),go(1,1,0,2)),
 draw(go(0,5,5,5),go(2,5,2,2),go(2,2,4,1,3),go(4,7,4,5)),
 draw(go(1,5,1,3),go(1,3,4,3,4),go(4,5,4,0),go(4,0,2,0,-3)),
 draw(go(0,1,3,5,-2),go(3,5,4,1,-1),go(1,3,4,3)),
 draw(go(1,3,4,3,-4),go(4,3,1,3,-4),go(4,3,5,6,2),dot(2,7)),
 draw(go(1,7,1,1),go(1,1,4,1,2),go(1,5,3,5),dot(4,3)),
 draw(go(0,4,2,4,-4),go(2,4,2,1),go(2,4,4,4,-4),go(4,4,4,1,1)),
 draw(go(4,5,1,5,2),go(1,5,4,2,0),go(4,2,1,1,-3)),
 draw(go(3,7,1,4,2),go(1,4,3,1,2),go(3,5,5,5),go(4,5,4,2)),
 draw(go(0,5,2,1),go(2,1,4,5),go(4,5,5,7,-2),dot(2,5)),
 draw(go(1,1,5,1),go(1,1,1,5),go(1,5,5,5,-2),go(5,5,5,3)),
 draw(go(3,1,3,5),go(1,3,5,3),go(3,5,1,7,2),go(3,1,5,0,2)),
 draw(go(1,6,3,3,-1),go(5,6,3,3,1),go(3,3,3,1),dot(5,1)),
 draw(go(1,1,1,5),go(4,1,4,7),go(1,3,4,3,-2)),
 draw(go(1,5,5,5),go(1,5,1,1,-2),go(1,1,4,1),dot(3,3)),
 draw(go(1,5,5,5),go(4,5,1,1,2),go(1,1,5,2,-2)),
 draw(go(2,7,2,1),go(2,1,0,2,-3),go(2,4,5,5,2),go(5,5,4,1,-1)),
 draw(go(1,5,1,2),go(1,2,3,2,4),go(3,2,3,5),go(3,2,5,2,4)),
 draw(go(1,1,4,4),go(4,4,1,6,4),go(1,4,3,1,2)),
 draw(go(3,5,3,1),go(1,1,5,1),go(3,5,5,7,-1),dot(1,4)),
 draw(go(4,6,1,2,-2),go(1,2,4,2,-4),go(4,2,2,4,3)),
 draw(go(1,5,4,1,-2),go(4,5,1,1,2),dot(3,7)),
 draw(go(1,0,1,6),go(1,5,4,5),go(4,5,3,2,2),go(0,2,2,2))};
SHARED Pen glyph(int code){return code>0&&code<=glyphs?letters[code-1]:0;}
SHARED float advance(int code){
 constexpr Pen low=0x7677777666766756ull,high=0x466676777ull;
 int k=code-1;
 return float((k<16?low>>(4*k):high>>(4*(k-16)))&15);
}

enum Picture{BOWL,DUMPLING,KETTLE,APPLE,LEAF,LOAF,MORTAR,FISH,SPANNER,PAN,pictures};
TABLE Pen art[pictures][3]={
 {draw(go(0,3,7,3),go(0,3,7,3,-3),go(2,0,5,0),go(1,3,3,3,4)),
  draw(go(3,3,5,3,4),go(5,3,6,3,4),go(3,4,7,7),go(4,4,7,6))},
 {draw(go(0,1,7,1),go(0,1,7,1,4),go(3,4,3,2),go(1,3,2,2)),
  draw(go(6,3,5,2),go(4,4,4,2),go(2,5,2,7,2),go(5,5,5,7,-2))},
 {draw(go(1,4,5,4),go(1,4,5,4,-5),go(1,4,5,4,2),dot(3,6)),
  draw(go(5,2,7,5,-1),go(1,4,1,2,-4),go(2,1,4,1))},
 {draw(go(3,5,3,0,4),go(4,5,4,0,-4),go(3,5,4,5,2),go(3,0,4,0,-1)),
  draw(go(3,5,4,7,1),go(4,6,7,7,2),go(4,6,7,7,-2))},
 {draw(go(3,0,3,7,2),go(3,0,3,7,-2),go(3,0,3,6),go(3,2,5,4)),
  draw(go(3,2,1,4),go(3,4,4,5),go(3,4,2,5))},
 {draw(go(0,1,7,1),go(0,1,0,3),go(7,1,7,3),go(0,3,7,3,2)),
  draw(go(1,2,2,4),go(3,2,4,5),go(5,2,6,4))},
 {draw(go(0,4,6,4),go(0,4,6,4,-3),go(1,0,5,0),go(3,4,7,7)),
  draw(dot(2,5),dot(1,6),dot(3,6))},
 {draw(go(0,3,5,3,-2),go(0,3,5,3,2),go(5,3,7,5),go(7,5,7,1,-1)),
  draw(go(7,1,5,3),dot(1,3),go(2,4,2,2,-1),go(3,3,4,3))},
 {draw(go(2,2,5,5),go(5,7,7,5,-6),go(0,1,2,1,-4),go(2,1,0,1,-4)),
  draw(go(1,6,3,6,-4),go(3,6,1,6,-4),dot(2,6))},
 {draw(go(0,4,4,4,-4),go(4,4,0,4,-4),go(4,3,7,0),go(1,4,3,4,-2))}};
SHARED Pen picture(int id,int third){return art[id][third];}

struct Contact{float distance,heft;};
ONCE Contact reach(const Stroke& s,float x,float y){
 constexpr float penX=.819f,penY=.574f;
 float cx=s.bx-s.ax,cy=s.by-s.ay,chord=sqrtf(cx*cx+cy*cy);
 float qx=x-s.ax,qy=y-s.ay;
 if(chord<.01f)return {fmaxf(0,sqrtf(qx*qx+qy*qy)-.21f),1};
 cx/=chord;cy/=chord;
 float bend=fabsf(s.bend);
 if(bend<.01f){
   float t=fminf(chord,fmaxf(0,qx*cx+qy*cy));
   float ex=qx-cx*t,ey=qy-cy*t;
   return {sqrtf(ex*ex+ey*ey),fabsf(cx*penX-cy*penY)};
 }
 float turn=s.bend>0?1.f:-1.f,nx=-cy*turn,ny=cx*turn;
 float radius=chord*(1+bend*bend)/(4*bend),rise=.5f*chord*bend-radius;
 float ox=x-.5f*(s.ax+s.bx)-nx*rise,oy=y-.5f*(s.ay+s.by)-ny*rise,span=sqrtf(ox*ox+oy*oy);
 if(ox*nx+oy*ny>=span*(1-bend*bend)/(1+bend*bend))
   return {fabsf(span-radius),fabsf(-oy*penX-ox*penY)/fmaxf(.001f,span)};
 float ex=x-s.bx,ey=y-s.by;
 return {sqrtf(fminf(qx*qx+qy*qy,ex*ex+ey*ey)),.7f};
}
SHARED V along(const Stroke& s,float t){
 float cx=s.bx-s.ax,cy=s.by-s.ay,chord=sqrtf(cx*cx+cy*cy),bend=fabsf(s.bend);
 if(chord<.01f||bend<.01f)return v(s.ax+cx*t,s.ay+cy*t,0);
 float turn=s.bend>0?1.f:-1.f,nx=-cy/chord*turn,ny=cx/chord*turn;
 float radius=chord*(1+bend*bend)/(4*bend),rise=.5f*chord*bend-radius,sweep=4*atanf(bend)*(t-.5f);
 return v(.5f*(s.ax+s.bx)+nx*(rise+radius*cosf(sweep))+cx/chord*radius*sinf(sweep),
          .5f*(s.ay+s.by)+ny*(rise+radius*cosf(sweep))+cy/chord*radius*sinf(sweep),0);
}
struct Nib{float thin,broad;};
constexpr float apart=1.e3f;
ONCE float outline(Pen pen,float x,float y,Nib nib){
 float gap=apart;
 ROLLED
 for(int k=0;k<perGlyph;k++){
   Stroke s=stroke(pen,k);
   if(!s.drawn)continue;
   Contact c=reach(s,x,y);
   gap=fminf(gap,c.distance-mix(nib.thin,nib.broad,c.heft));
 }
 return gap;
}
ONCE float illustrated(int id,float x,float y,Nib nib){
 float gap=apart;
 ROLLED
 for(int third=0;third<3;third++)gap=fminf(gap,outline(picture(id,third),x,y,nib));
 return gap;
}

using Word=unsigned long long;
DRAWN Word spell(int a,int b=0,int c=0,int d=0,int e=0,int f=0,int g=0,int h=0){
 return Word(a)|Word(b)<<5|Word(c)<<10|Word(d)<<15|Word(e)<<20|Word(f)<<25|Word(g)<<30|Word(h)<<35;
}
SHARED int letterAt(Word word,int k){return int(word>>(5*k))&31;}
ONCE float measure(Word word){
 float x=0;
 ROLLED
 for(;word;word>>=5)x+=advance(int(word&31));
 return x;
}
ONCE float written(Word word,float x,float y,Nib nib){
 float gap=apart;
 ROLLED
 for(;word;word>>=5){
   int code=int(word&31);
   float wide=advance(code);
   if(x>-wide&&x<2*wide)gap=fminf(gap,outline(glyph(code),x-.5f,y,nib));
   x-=wide;
 }
 return gap;
}
SHARED float inked(float gap,float px){return ease(.6f*px,-.6f*px-.0001f,gap);}
#undef DRAWN
}
