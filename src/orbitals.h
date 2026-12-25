#pragma once
#include "mesh.h"
#include "packet.h"

namespace orbital {
inline void place(Mesh& dst,const Mesh& asset,V o,V axis,V vertical,float roll,float size){
 V x=unit(axis),z=unit(cross(x,vertical)),y=cross(z,x);
 y=y*cosf(roll)+z*sinf(roll);z=cross(x,y);
 auto rotate=[=](V q){return x*q.x+y*q.y+z*q.z;};
 for(V p:asset.vertices)dst.vertices.push_back(o+rotate(p)*size);
 for(auto f:asset.faces){f.normal=rotate(f.normal);dst.faces.push_back(f);}
}

struct Section{float x,y,h,w;};
inline void shell(Mesh& m,Section a,Section b,float offset,U material){
 auto point=[&](Section p,int k){
    constexpr float u[]={-.63f,.63f,1,1,.63f,-.63f,-1,-1};
    constexpr float w[]={-1,-1,-.58f,.58f,1,1,.58f,-.58f};
    return v(p.x,p.y+p.h*u[k%8],offset+p.w*w[k%8]);
 };
 for(int i=0;i<8;i++){
   m.quad(point(a,i),point(b,i),point(b,i+1),point(a,i+1),material);
   m.tri(v(a.x,a.y,offset),point(a,i+1),point(a,i),material);
   m.tri(v(b.x,b.y,offset),point(b,i),point(b,i+1),material);
 }
}
inline Mesh packet(){return ::packet::assemble();}

inline Mesh lighter(){
 Mesh m;
 m.seed=.54f;
 shell(m,{-142,10,7,9},{-73,2,17,28},0,HULL);
 shell(m,{-74,3,13,22},{115,3,11,21},0,INK);
 m.box(v(-91,20,0),v(36,5,21),HULL);
 m.box(v(-105,23,0),v(6,1,18),WARM);
 for(int i=0;i<7;i++){
   float x=i*21-54;
   m.seed=rnd(i+92);
   m.box(v(x,1,0),v(6,38,53),HULL);
   m.box(v(x+8,-7,0),v(14,32,45),i==1?OXIDE:HULL);
   m.box(v(x+8,12,0),v(10,4,36),INK);
   for(int s:{-1,1}){
     m.box(v(x+8,-6,23*s),v(11,14,2),INK);
     m.box(v(x+8,4,24*s),v(7,1,1),WARM);
   }
 }
 for(int s:{-1,1}){
   m.seed=.46f;
   shell(m,{71,11,7,6},{117,6,16,14},21*s,HULL);
   m.box(v(118,6,21*s),v(3,19,17),INK);
   for(int i=0;i<3;i++)m.box(v(120,1+i*5,21*s),v(2,2,12),ENGINE);
   m.beam(v(-80,11,25*s),v(86,15,28*s),3,HULL);
 }
 return m;
}
}
