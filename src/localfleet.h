#pragma once
#include "mesh.h"
#include <array>

namespace localfleet {
struct Ring{float z,w,lo,hi;};
inline float rearStation(int type){return type==1?-3.71f:type==3?-3.1f:-2.57f;}
inline float motorHeight(int type){return type==2?-.13f:-.186f;}
inline constexpr float driveLip=.078f,exhaustInset=.009f;
inline Mesh cab(int type){
 Mesh m;
 bool van=type==1,coupe=type==2,tender=type==3;
 float tail=rearStation(type);
 float nose=van?3.29f:coupe?3.14f:tender?2.51f:2.61f;
 float shoulder=van?1.47f:coupe?.91f:tender?1.25f:1.04f;
 float peak=van?1.24f:tender?.92f:coupe?.61f:.811f;
 Ring cut[]={{tail,.73f*shoulder,-.32f,.242f},
             {tail+.53f,shoulder,-.436f,tender?.36f:peak*.71f},
             {van?1.27f:-.39f,shoulder*.99f,-.41f,peak},
             {nose-.82f,(van?.792f:.69f)*shoulder,-.262f,van?.594f:.305f},
             {nose,(coupe?.22f:.48f)*shoulder,-.1f,.112f}};
 auto outline=[&](Ring r,int k){
   int s=k<4?1:-1,l=s>0?k:7-k;
   float x=l==0?.58f:l==1?.97f:l==2?1.f:van?.78f:.56f;
   float y=l==0?r.lo:l==1?mix(r.lo,r.hi,.23f):l==2?mix(r.lo,r.hi,.63f):r.hi;
   return v(s*x*r.w,y,r.z);
 };
 for(int i=0;i<8;i++){
   int u=(i+1)%8;
   m.tri(Z*tail,outline(cut[0],u),outline(cut[0],i),CAB_UNDER);
   m.tri(Z*nose,outline(cut[4],i),outline(cut[4],u),BODY);
   for(int k=0;k<4;k++){
     bool canopy=k==2||(k==1&&!van&&!tender);
     U mat=(i==7)?CAB_UNDER:(i==0||i==6)?CAB_PLATE:
           (i==2||i==4||(i==3&&k==2))&&canopy?WINDSCREEN:BODY;
     if((van||tender)&&k==1&&i>=1&&i<=5)mat=i==3?CAB_PLATE:CAB_UNDER;
     m.quad(outline(cut[k],i),outline(cut[k],u),outline(cut[k+1],u),outline(cut[k+1],i),mat);
   }
 }
 float aft=tail+.72f;
 for(int sign:{-1,1}){
   float x=shoulder*sign;
   float y=motorHeight(type);
   float end=coupe?1.16f:van?1.8f:tender?.32f:-.48f;
   float w=van?.332f:coupe?.243f:.304f;
   auto p=[&](float dx,float dy,float z){return v(x+dx*sign,y+dy,z);};
   V rear=p(.082f,0,tail-driveLip),front=p(coupe?-.073f:.033f,.038f,end);
   V span=(front-rear)*.5f,mid=(front+rear)*.5f;
   m.panel(mid+Y*w,span,X*w,BODY);
   m.panel(mid-Y*w,X*w,span,CAB_UNDER);
   for(int a:{-1,1})m.panel(mid+X*(w*a),Y*(w*a),span,BODY);
   m.panel(front,X*w,Y*w,BODY);
   m.panel(rear,Y*w,X*w,CAB_UNDER);
   m.panel(rear-Z*exhaustInset,X*(w*.66f),Y*(w*.37f),CAB_DRIVE);
   m.panel(rear+Y*.165f-Z*.011f,X*(w*.87f),Y*.032f,TAIL);
   m.panel(front+Z*.009f,X*(w*.66f),Y*.052f,CAB_LAMP);
   V lower=mid-Y*(w+.007f);
   m.panel(lower,X*(w*.34f),span*.72f,CAB_PLATE);
   m.panel(lower-span*.872f,X*(w*.73f),span*.097f,CAB_DRIVE);
   m.panel(lower+span*.879f,X*(w*.62f),span*.078f,CAB_LAMP);
   m.panel(mid+X*((w+.008f)*sign)-span*.84f,Y*.068f,span*.133f,TAIL);
   m.beam(p(-.11f,-.03f,end-.16f),v(.41f*x,-.022f,nose-.348f),coupe?.17f:.24f,BODY);
   m.panel(v(.39f*sign*cut[4].w,.012f,nose+.006f),X*(cut[4].w*.31f),Y*.041f,CAB_LAMP);
   V beam=p(-.35f*shoulder,-.15f,aft);
   m.beam(beam,v(x*.54f,-.296f,.52f),.154f,CAB_PLATE);
   if(van||tender){
     for(int j=0;j<4;j++){
       float z=tail+.81f+j*(van?1.16f:.79f);
       m.box(v(x*.958f,peak*.29f,z),v(.12f,peak*.46f,van?.94f:.58f),CAB_PLATE);
       if(j==0||j==3)m.panel(v(x*.958f+.063f*sign,peak*.39f,z),Z*.181f,Y*.042f,CAB_LAMP);
     }
   }else{
     V tip=p(.338f,.47f,tail-.147f);
     m.beam(tip,p(0,.1f,tail+.94f),.138f,BODY);
     m.box(tip,v(.146f,.117f,.098f),TAIL);
   }
 }
 if(van){
   V low=v(0,cut[1].hi+.014f,cut[1].z),rise=v(0,cut[2].hi-cut[1].hi,cut[2].z-cut[1].z);
   m.panel(low+rise*.47f,rise*.39f,X*.27f,CAB_UNDER);
   for(float k:{.21f,.56f})m.panel(low+rise*k+Y*.006f,rise*.021f,X*1.03f,CAB_UNDER);
   for(int s:{-1,1})m.panel(low+rise*.74f+X*(s*.69f),rise*.11f,X*.26f,CAB_PLATE);
   m.panel(low+rise*.38f+X*.67f,rise*.09f,X*.31f,CAB_PLATE);
 }
 V at=v(0,-.453f,aft);
 float reach=van?3.91f:1.28f;
 m.box(at+Z*(.5f*reach),v(.749f,.129f,reach),CAB_UNDER);
 for(int j=0;j<5;j++){
   V q=at+Z*((j+.5f)*reach/5)-Y*.068f;
   m.panel(q,X*.331f,Z*(reach*.053f),j==0?CAB_DRIVE:CAB_PLATE);
 }
 return m;
}
inline const Mesh& asset(int type){
 static const std::array<Mesh,4> builds{cab(0),cab(1),cab(2),cab(3)};
 return builds[type];
}
inline int model(float seed){
 float q=rnd(U(seed*16777216)*7193u);
 return q<.38f?0:q<.55f?1:q<.83f?2:3;
}
inline void place(Mesh& dst,Cam pose,float scale){
 const Mesh& hull=asset(model(dst.seed));
 size_t first=dst.vertices.size(),start=dst.faces.size();
 dst.vertices.resize(first+hull.vertices.size());
 dst.faces.resize(start+hull.faces.size());
 auto rotate=[&](V v){return pose.r*v.x+pose.u*v.y+pose.f*v.z;};
 for(size_t j=0;j<hull.vertices.size();j++)
   dst.vertices[first+j]=pose.o+rotate(hull.vertices[j])*scale;
 for(size_t j=0;j<hull.faces.size();j++){
   const Face& f=hull.faces[j];
   dst.faces[start+j]={rotate(f.normal),f.mat,dst.seed};
 }
}
}
