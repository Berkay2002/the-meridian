#pragma once
#include "mesh.h"
#include <array>

namespace satellite {
inline float lattice(V p){
 int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));
 V f=p-v(float(x),float(y),float(z));
 f=f*f*(rgb(3)-f*2);
 auto row=[&](int j,int k){
   U key=U(x)*73856093u+U(j)*19349663u+U(k)*83492791u;
   return mix(rnd(key),rnd(key+73856093u),f.x);
 };
 return mix(mix(row(y,z),row(y+1,z),f.y),mix(row(y,z+1),row(y+1,z+1),f.y),f.z);
}
inline float ridge(float t){return 1-fabsf(2*t-1);}
struct Point {V p;float tone;};
struct Impact {float x,y,r,age;};

struct Moon {
 V origin,right,up,nearSide;
 bool large;
 explicit Moon(V centre,int id):origin(centre),large(id!=0){
    nearSide=unit(v(-300000,800267,-2503391)-centre);
    right=unit(cross(nearSide,Y));up=cross(right,nearSide);
 }
 Point surface(V p)const{
    V warp=v(lattice(p*3.23f),lattice(p*4.05f+rgb(33)),lattice(p*5.26f+rgb(69)))-rgb(.5f);
    V a=p+warp*.084f;
    float old=lattice(a*1.94f+rgb(4)),plate=lattice(a*5.31f+rgb(17));
    float broad=lattice(a*8.46f+v(-43,21,5));
    float faults=0,dust=0;
    V q=a*12.7f;
    for(int k=0;k<5;k++){
       float u=lattice(q);
       float w=1.f/(1<<k);
       faults+=w*(ridge(u)-.611f);
       dust+=w*(u-.5f);
       q=v(q.y,q.z,-q.x)*2.12f+v(31,-4,45);
    }
    float prominence=.34f*old+.39f*plate+.27f*broad;
    float salt=ease(.42f,.668f,prominence+.09f*dust);
    float h=.017f*(prominence-.5f)+.0053f*salt+.0038f*faults+.0031f*dust;
    float shade=.185f+.52f*salt+.189f*dust+.106f*faults;
    if(large){
       float line=a.y-.38f*a.x-.194f+.093f*sinf(6*a.x-2*a.z)+.037f*dust;
       float width=.08f+.19f*plate;
       float plain=ease(width+.14f,width-.031f,fabsf(line))*ease(-.34f,.23f,p.z);
       float scarp=ease(.031f,0,fabsf(line+.77f*width));
       h=mix(h,.0014f*dust-.0041f,plain*.85f)+.0031f*scarp;
       shade=shade*(1-.66f*plain)+.201f*scarp;
       constexpr Impact events[]={{-.456f,.407f,.213f,.84f},{-.677f,-.235f,.168f,.26f},
          {-.294f,-.391f,.088f,.55f},{-.725f,.562f,.141f,.91f},{-.108f,.736f,.09f,.64f},
          {-.249f,-.766f,.158f,.56f},{-.834f,.072f,.069f,.5f},{.139f,-.163f,.42f,.82f}};
       for(auto cr:events){
          V pole=v(cr.x,cr.y,sqrtf(1-cr.x*cr.x-cr.y*cr.y));
          V diff=p-pole;
          float d2=dot(diff,diff);
          if(d2>cr.r*cr.r*4.8f)continue;
          float r=sqrtf(d2)/cr.r+.069f*dust+.039f*faults;
          float shoulder=ease(.32f,.048f,fabsf(r-1));
          float caldera=ease(1.05f,.52f,r);
          float spur=ease(.32f,0,r);
          float strength=1-cr.age*.71f;
          h+=strength*cr.r*(.038f*shoulder-.071f*caldera+.031f*spur);
          float az=atan2f(diff.y,diff.x);
          float plume=powf(sat(.47f+.32f*sinf(43*az)+.215f*sinf(12*az)),3);
          float ejecta=ease(2.07f,.88f,r)*ease(.76f,1.11f,r)*plume;
          shade=mix(shade,.114f+.23f*broad,caldera*(.88f-.57f*cr.age));
          shade+=strength*(.235f*shoulder+.58f*ejecta+.37f*spur);
       }
       shade+=.32f*ease(.62f,.785f,p.y+.217f*(broad-.5f)+.072f*dust);
    }else{
       float cut=a.y+.51f*a.x-.031f+.047f*dust;
       float fault=ease(.14f,.014f,fabsf(cut));
       h=h*4.1f+.072f*(old-.56f)+.045f*(broad-.5f)-.061f*fault;
       shade=shade*(.73f+.37f*ease(-.14f,.117f,cut))+.21f*fault;
       p.x*=1.147f;p.y*=.866f;p.z*=.974f;
       float x=p.x;p.x=.944f*x-.329f*p.y;p.y=.329f*x+.944f*p.y;
    }
    float radius=large?3465800.f:712000.f;
    return {origin+(right*p.x+up*p.y+nearSide*p.z)*(radius*(1+h)),sat(shade)};
 }
 void build(Mesh& m,int n)const{
    float previous=m.seed;
    std::vector<Point> low(2*n),high(2*n);
    auto point=[&](int j,int i){
       float longitude=i*(PI/n),latitude=PI*(j/float(n));
       if(j==0)return surface(Y);
       if(j==n)return surface(-Y);
       return surface(v(sinf(latitude)*cosf(longitude),cosf(latitude),sinf(latitude)*sinf(longitude)));
    };
    auto triangle=[&](Point a,Point b,Point c){
       m.seed=float(large)+.25f*(a.tone+b.tone+c.tone);
       m.tri(a.p,c.p,b.p,MOON);
    };
    for(int j=0;j<=n;j++){
       for(int i=0;i<2*n;i++)high[i]=point(j,i);
       if(j)for(int i=0;i<2*n;i++){
          int k=(i+1)%(2*n);
          if(j!=1)triangle(low[i],low[k],high[i]);
          if(j!=n)triangle(low[k],high[k],high[i]);
       }
       low.swap(high);
    }
    m.seed=previous;
 }
};
}
