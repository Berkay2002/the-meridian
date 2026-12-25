#pragma once
#include "shared.h"
#ifdef __CUDACC__
#define FN_WATER static __noinline__ __device__
FN_WATER float waterDepth(V p){
#else
#define FN_WATER inline
FN_WATER float waterDepth(V p){
 auto noise=[](V q){
   q=q-rgb(.5f);
   int x=int(floorf(q.x)),y=int(floorf(q.y)),z=int(floorf(q.z));
   auto f=[](float a){return floorf(256*(a-floorf(a))+.5f)/256;};
   auto value=[](int a,int b,int c){
     constexpr int n=weatherfield::lattice;
     U k=(U(a)%n)+n*((U(b)%n)+n*(U(c)%n));
     return float(hash32(k)&255)/255;
   };
   auto row=[&](int j,int k){return mix(value(x,j,k),value(x+1,j,k),f(q.x));};
   auto plane=[&](int k){return mix(row(y,k),row(y+1,k),f(q.y));};
   return mix(plane(z),plane(z+1),f(q.z));
 };
#endif
 float left=fabsf(p.x)-4.95f;
 float track=expf(-.78f*left*left);
 float gutter=ease(.62f,.22f,fabsf(fabsf(p.x)-6.45f));
 float stone=hash2(p.x*.71f,p.z*.27f);
 float pool=noise(p*v(.43f,.13f,.213f))*.59f+.286f*noise(p*1.26f)+.124f*noise(p*4.9f);
 float trail=ease(.64f,.85f,noise(p*v(7.7f,.76f,.41f)));
 return pool+.084f*track+.068f*gutter-.061f*stone+.039f*trail;
}
FN float waterLevel(float depth){return ease(.509f,.668f,depth);}
FN float waterLevel(V p){return waterLevel(waterDepth(p));}
FN float puddle(float depth){return ease(.563f,.613f,depth);}
