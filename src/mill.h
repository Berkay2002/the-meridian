#pragma once
#include "mesh.h"

namespace mill {
struct Mill {
 Mesh& m; V centre,ax,face; int side;
 V p(float x,float y,float z)const{return centre+ax*x+Y*y+face*z;}
 V r(float angle,float radius,float height)const{
   return p(cosf(angle)*radius,sinf(angle)*radius,height);
 }
 void boss(float depth,float height,float bot,float top,U mat,int steps=40){
   m.tube(p(0,0,depth),p(0,0,depth+height),bot,top,mat,steps);
 }
 void rim(float a,float b,float ir,float orad,float rear,float front,U mat,int count){
   for(int i=0;i<count;i++){
     float u=mix(a,b,float(i)/count),w=mix(a,b,float(i+1)/count);
     m.quad(r(u,ir,front),r(w,ir,front),r(w,orad,front),r(u,orad,front),mat);
     m.quad(r(u,ir,rear),r(w,ir,rear),r(w,ir,front),r(u,ir,front),mat);
     m.quad(r(u,orad,front),r(w,orad,front),r(w,orad,rear),r(u,orad,rear),mat);
     m.quad(r(u,ir,rear),r(u,orad,rear),r(w,orad,rear),r(w,ir,rear),mat);
   }
   for(float w:{a,b})m.quad(r(w,ir,rear),r(w,ir,front),r(w,orad,front),r(w,orad,rear),mat);
 }
 void fastener(V q,float s){
   m.tube(q-face*.01f,q+face*(.046f*s),.096f*s,.096f*s,INK,10);
   m.tube(q+face*(.039f*s),q+face*(.12f*s),.066f*s,.063f*s,BRASS,6);
 }
 void casework(){
   bool left=side<0;
   m.seed=left?.71f:.43f;
   boss(-1.43f,.14f,3.98f,3.85f,INK,72);
   for(int i=0;i<36;i++){
     float a=PI*i/18;
     m.beam(r(a,1.04f,-1.23f),r(a+.15f,3.62f,-1.02f),.095f,WEATHERED);
     if(i%3==0)m.beam(r(a,2.1f,-1.14f),r(a+.12f,3.25f,-1.03f),.043f,STRIPLIGHT);
   }
   rim(0,2*PI,3.41f,4.14f,-1.51f,.42f,INK,96);
   rim(0,2*PI,3.44f,3.72f,.42f,.55f,WEATHERED,96);
   rim(0,2*PI,3.391f,3.443f,.31f,.62f,BRASS,96);
   rim(0,2*PI,3.97f,4.185f,-1.61f,-1.37f,CLADDING,96);
   for(int i=0;i<24;i++){
     float a=i*PI/12,w=a+PI/12;
     m.seed=.17f+.78f*rnd(i+452*side);
     U paint=(i%7==3||i%11==5)?ENAMEL:(i+2)%5?CLADDING:CERAMIC;
     rim(a+.005f,w-.005f,3.66f,4.14f,.38f,.647f,paint,5);
     rim(a+.011f,w-.011f,4.1f,4.29f,-1.21f,.54f,(i%3)?CLADDING:WEATHERED,5);
     if(i%6==1||i%6==2){
       rim(a+.028f,w-.028f,3.77f,3.991f,.634f,.692f,INK,4);
       rim(a+.044f,w-.044f,3.815f,3.91f,.688f,.722f,left?WARM:ICE,4);
     }else for(int j=0;j<4;j++){
       float u=a+.042f+.056f*j;
       m.beam(r(u,3.77f,.652f),r(u+.012f,4.003f,.652f),.046f,INK);
     }
     for(float u:{a+.024f,w-.024f})fastener(r(u,4.03f,.64f),.94f);
     if(i%3==0){
       m.beam(r(a,4.18f,-1.69f),r(a,4.18f,.76f),.19f,BRASS);
       m.beam(r(a,4.29f,.71f),r(a,3.61f,.71f),.18f,WEATHERED);
       fastener(r(a,3.77f,.79f),1.2f);
     }
   }
   for(int k=0;k<6;k++){
     float radius=1.18f+.417f*k;
     rim(0,2*PI,radius,radius+.025f,.61f,.646f,k%2?INK:CLADDING,80);
   }
   rim(0,2*PI,.86f,1.02f,.49f,.73f,CLADDING,64);
   for(int i=0;i<12;i++){
     float u=PI*i/6+.197f;
     m.tube(r(u,.93f,.66f),r(u+.12f,3.53f,.66f),.026f,.034f,INK,6);
     if(i%3==1)m.beam(r(u,.93f,.72f),r(u+.12f,3.72f,.72f),.092f,CLADDING);
     fastener(r(u,.95f,.71f),.7f);
   }
   boss(.53f,.27f,.85f,.704f,INK);
   boss(.8f,.14f,.709f,.628f,WEATHERED);
   boss(.94f,.13f,.61f,.469f,CLADDING);
   boss(1.07f,.24f,.39f,.39f,INK);
   for(int k=0;k<12;k++)fastener(r(PI*k/6,.53f,1.03f),.68f);
   for(int j:{-1,1}){
     V panel=p(j*4.74f,-1.8f,-.89f);
     float yaw=atan2f(face.x,face.z);
     m.box(panel,v(1.13f,2.48f,1.28f),ENAMEL,yaw);
     m.box(panel+face*.68f,v(.93f,1.92f,.23f),LOUVRE,yaw);
     for(int k=0;k<3;k++){
       float x=j*(4.44f+.327f*k);
       V end=p(x,4.3f-.43f*k,-.8f);
       V foot=p(x,-1,-.8f);
       m.tube(foot,end,.106f,.106f,k==0?ENAMEL:WEATHERED,12);
       m.tube(end,p(j*3.4f,4.6f-.43f*k,-1.27f),.106f,.106f,CLADDING,12);
       for(int l=0;l<4;l++){
         V a=foot+Y*(.64f+l*1.1f);
         m.drum(a,.14f,.161f,.161f,BRASS,10);
       }
     }
     m.beam(panel-face*.43f,p(j*3.4f,-3.3f,-1.34f),.41f,CLADDING);
     V connector=p(j*3.925f,4.35f,-.88f);
     m.box(connector,v(1.37f,1.46f,1.f),CLADDING,yaw);
     m.box(connector+face*.49f,v(1.15f,1.24f,.122f),WEATHERED,yaw);
     m.beam(connector,p(j*3.4f,4.45f,-1.34f),.5f,INK);
     for(int b:{-1,1})for(int l:{-1,1})fastener(connector+face*.542f+ax*(.41f*b)+Y*(.423f*l),.58f);
     for(int k=0;k<3;k++){
       V a=connector+face*.761f+ax*(.267f*(k-1));
       m.tube(a-face*.27f,a+face*.038f,.111f,.072f,INK,10);
       m.tube(a-face*.114f,a-face*.051f,.102f,.112f,BRASS,10);
       auto wire=[&](float t){return mix(a,p(j*.53f,7.8f-.18f*k,1.51f),t)-Y*((1.87f+.22f*k)*sinf(t*PI));};
       for(int l=0;l<20;l++)m.beam(wire(l*.05f),wire((l+1)*.05f),.052f,k==0?ENAMEL:INK);
     }
   }
 }
 void rotor(float phase,int n){
   boss(-.92f,1.28f,.8f,.76f,WEATHERED);
   for(int j=0;j<n;j++){
     float a=-phase+PI*.5f+j*2*PI/n;
     m.seed=.49f+.39f*rnd(j+347);
     auto foil=[&](float u,float v){
       float yaw=a+side*(.4f*u*u-.17f*u+(v-.5f)*(.42f-.135f*u));
       float height=.14f-.27f*u+(.74f-.16f*u)*(v-.5f)+.115f*sinf(v*PI);
       return r(yaw,.68f+2.657f*u,height);
     };
     constexpr int M=12,N=6;
     for(int k=0;k<M;k++)for(int l=0;l<N;l++){
       float u=float(k)/M,z=float(l)/N,du=1.f/M,dz=1.f/N;
       U paint=l==0?WEATHERED:k==M-2&&j%5==1?ENAMEL:CLADDING;
       m.quad(foil(u,z),foil(u+du,z),foil(u+du,z+dz),foil(u,z+dz),paint);
       if(l==N-1)m.beam(foil(u,1),foil(u+du,1),.027f,CERAMIC);
     }
   }
   rim(0,2*PI,3.32f,3.381f,-.46f,.21f,WEATHERED,80);
   V pin=p(1.09f*sinf(phase),1.09f*cosf(phase),1.55f);
   V piston=p(0,1.09f*cosf(phase)+sqrtf(15.21f-1.1881f*sinf(phase)*sinf(phase)),1.55f);
   V drive=p(0,0,1.249f);
   m.beam(drive,pin-face*.31f,.326f,CLADDING);
   m.tube(pin-face*.41f,pin+face*.23f,.27f,.27f,INK,20);
   V across=unit(cross(piston-pin,face));
   for(float s:{-.087f,.087f}){
     m.beam(pin+across*s,piston+across*s,.098f,WEATHERED);
     m.beam(pin+across*s+face*.058f,piston+across*s+face*.058f,.035f,CERAMIC);
   }
   m.tube(pin+face*.19f,pin+face*.26f,.207f,.176f,BRASS,16);
   fastener(pin+face*.26f,1.4f);
   m.tube(piston-face*.21f,piston+face*.21f,.26f,.26f,ENAMEL,20);
   fastener(piston+face*.205f,1.2f);
   m.drum(piston,3.22f,.207f,.207f,CLADDING,16);
   for(int j=0;j<3;j++)m.drum(piston+Y*(.23f+j*.14f),.073f,.284f,.284f,j?INK:BRASS,16);
 }
};
}
