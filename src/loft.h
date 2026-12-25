#pragma once
#include "mesh.h"

namespace loft {
struct Rib{float z,w,lo,hi,power;};
struct Patch{V at[4],normal[4];};
template<size_t N> Rib rib(const Rib (&k)[N],float z){
 bool down=k[0].z>k[N-1].z;
 size_t b=1;
 while(b+1<N&&(down?k[b].z>z:k[b].z<z))b++;
 size_t a=b-1;
 float span=k[b].z-k[a].z,t=(z-k[a].z)/span,u=t*t,w=u*t;
 auto value=[&](float Rib::*q){
    auto slope=[&](size_t j){
       size_t l=j?j-1:j,n=j+1<N?j+1:j;
       return (k[n].*q-k[l].*q)/(k[n].z-k[l].z)*span;
    };
    return (2*w-3*u+1)*k[a].*q+(w-2*u+t)*slope(a)+(3*u-2*w)*k[b].*q+(w-u)*slope(b);
 };
 return {z,value(&Rib::w),value(&Rib::lo),value(&Rib::hi),value(&Rib::power)};
}
inline V around(Rib r,float angle){
 auto arc=[&](float q){return copysignf(powf(fabsf(q),2/r.power),q);};
 return v(r.w*arc(cosf(angle)),.5f*(r.lo+r.hi)+.5f*(r.hi-r.lo)*arc(sinf(angle)),r.z);
}
template<size_t N,class Emit> void skin(const Rib (&k)[N],int steps,int facets,Emit&& emit){
 float reach=1.7e-3f*fabsf(k[N-1].z-k[0].z);
 auto corner=[&](float z,float a,V& at,V& normal){
    at=around(rib(k,z),a);
    V round=around(rib(k,z),a+.02f)-around(rib(k,z),a-.02f);
    normal=unit(cross(round,around(rib(k,z-reach),a)-around(rib(k,z+reach),a)));
 };
 for(size_t j=0;j+1<N;j++)for(int i=0;i<steps;i++){
    float from=mix(k[j].z,k[j+1].z,float(i)/steps),to=mix(k[j].z,k[j+1].z,float(i+1)/steps);
    for(int n=0;n<facets;n++){
       float a=(n+.5f)*2*PI/facets,b=(n+1.5f)*2*PI/facets;
       Patch p;
       corner(from,a,p.at[0],p.normal[0]);corner(from,b,p.at[1],p.normal[1]);
       corner(to,b,p.at[2],p.normal[2]);corner(to,a,p.at[3],p.normal[3]);
       emit(p);
    }
 }
}
}
