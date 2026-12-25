#pragma once
#include "shared.h"
#include "compact.h"

namespace stalls {
enum Cover{STRIPED,TARPAULIN,PLANKS,CORRUGATED};
enum Part{ROOF,VALANCE,FLAP};
enum Iron{GALVANISED,PAINTED,RUSTED,FIBREGLASS};
enum Goods{CRATE,ENAMELLED,ROPE,WATER,FOLDED,RUBBER,ZINC,CLAY};
constexpr float backEdge=2.45f,frontEdge=-3.41f,reach=backEdge-frontEdge,slope=6.02f,flapDrop=.13f;
constexpr float roofLift=-.245f,roofPitch=.148f,wave=.247f;
constexpr unsigned long long leftCovers=0x1010101010101102ull,rightCovers=0x0301032101203210ull;
constexpr unsigned long long leftDyes=0x1023013210020310ull,rightDyes=0x1230010013110002ull;

FN bool surface(U m){return m>=STALL_CLOTH&&m<=STALL_GOODS;}
FN int lotAt(V p){return int(fminf(15,fmaxf(0,roundf((p.z+152-(p.x>0?2:-2))/12))));}

struct Awning{
 Stand shop;
 int index,side,dye,bays,strips;
 Cover cover;
 U key;
 FN bool rigid()const{return cover>=PLANKS;}
 FN float slack(float t)const{
   float b=t*bays,s=b-floorf(b);
   return 4*s*(1-s);
 }
 FN float give(float t)const{return (cover==TARPAULIN?1.17f:.71f)+.63f*rnd(key+U(int(fminf(bays-1.f,t*bays)))*37u);}
 FN float drop(float t)const{
   if(cover==STRIPED){
     float s=t*strips,a=2*(s-floorf(s))-1;
     return .17f+.13f*sqrtf(fmaxf(0,1-a*a));
   }
   return .23f+.031f*sinf(t*17+index)+.019f*sinf(t*41+2*index);
 }
 FN V at(float t,float u,float hem,float time)const{
   float phase=2.8f*time-.41f*shop.p.z-2.7f*t-1.63f*u-.8f*hem;
   float gust=.5f+.41f*sinf(.72f*time-.11f*shop.p.z+side);
   float bay=slack(t),belly=sinf(PI*u);
   float y=shop.top+.32f-.93f*u-.11f*belly-.06f*sinf(PI*t)-bay*give(t)*(.041f+.147f*belly+.052f*u);
   y+=gust*bay*u*(.047f*sinf(phase)+.017f*sinf(2.4f*phase+u));
   float swing=hem*(.035f+gust*(.083f*sinf(phase)+.027f*sinf(2.4f*phase))+.017f*sinf(2*phase));
   return shop.p+v(side*(backEdge-reach*u-swing),y-drop(t)*hem,(t-.5f)*shop.length);
 }
 FN V onRoof(float x,float z,float lift=0)const{
   return shop.p+v(side*x,shop.top+roofLift+roofPitch*x+lift,z);
 }
};
ONCE Stand shopAt(int index,int side){return stand(index,side);}
SHARED Cover coverOf(int index,int side){return Cover(((side<0?leftCovers:rightCovers)>>(4*index))&15);}
ONCE Awning awning(int index,int side){
 Stand shop=shopAt(index,side);
 int shift=4*index;
 Cover cover=coverOf(index,side);
 int dye=int(((side<0?leftDyes:rightDyes)>>shift)&15);
 int bays=int(roundf(shop.length/2.07f));
 int strips=bays*int(roundf(shop.length/bays/(cover==STRIPED?.37f:.52f)));
 return {shop,index,side,dye,bays,strips,cover,hash32(7717u*index+U(side+1)*331u)};
}
}
