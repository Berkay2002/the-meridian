#pragma once
#include "mesh.h"
#include "wardrobe.h"

namespace departures {
struct Berth {
 Mesh& m; int side; V origin,into; Dice d;
 V p(float x,float y,float z)const{return origin+into*x+Y*y+Z*z;}
 void box(float x,float y,float z,float w,float h,float depth,U mat){
   m.box(p(x,y,z),v(w,h,depth),mat);
 }
 void anchor(V foot,V end){
   V a=mix(foot,end,.18f),b=mix(foot,end,.79f);
   m.tube(foot,a,1.05f,.91f,INK,10);
   m.tube(a,b,.88f,.76f,WEATHERED,10);
   m.tube(a,mix(a,b,.08f),1.01f,.99f,BRONZE,10);
   m.tube(b,end,.57f,.56f,BRONZE,10);
   m.tube(mix(b,end,.7f),end,.82f,.83f,LOUVRE,10);
 }
 void mailboat(int bow){
   auto at=[&](float a,float h,float b){return p(-17.2f+a,h,b*bow);};
   auto part=[&](float a,float h,float b,float w,float y,float l,U mat){
     m.box(at(a,h,b),v(w,y,l),mat);
   };
   struct Shape{float b,h,w,r;};
   auto shell=[&](Shape a,Shape b,U mat){
     auto edge=[&](Shape q,int i){
       float theta=(i%16)*PI/8;
       auto form=[](float v){return copysignf(powf(fabsf(v),.62f),v);};
       return at(q.w*form(cosf(theta)),q.h+q.r*form(sinf(theta)),q.b);
     };
     for(int j=0;j<16;j++){
       V x=edge(a,j),y=edge(b,j),u=edge(b,j+1),v0=edge(a,j+1);
       m.quad(x,y,u,v0,mat);
     }
   };
   Shape rows[]={{-9.85f,2.4f,.02f,.02f},{-9.61f,2.43f,2.24f,1.15f},
        {-7.8f,2.32f,2.8f,1.56f},{-3.1f,2.31f,2.68f,1.55f},
        {2.67f,2.1f,2.36f,1.24f},{6.41f,1.85f,2.03f,1.04f},
        {9.3f,1.75f,1.25f,.53f},{10.81f,1.81f,.02f,.02f}};
   m.seed=.145f+.72f*d();
   for(int j=0;j<7;j++)shell(rows[j],rows[j+1],j==1?ENAMEL:j==0?LOUVRE:HULL);
   shell({-6,3,1.86f,.36f},{-3.5f,3.98f,1.91f,.86f},ENAMEL);
   shell({-3.5f,3.98f,1.91f,.86f},{2.5f,3.64f,1.84f,.83f},CABIN);
   shell({2.5f,3.64f,1.84f,.83f},{6.91f,2.54f,1.38f,.34f},WINDSCREEN);
   shell({6.91f,2.54f,1.38f,.34f},{7.94f,2.25f,.47f,.08f},WEATHERED);
   m.beam(at(0,4.52f,2.42f),at(0,2.94f,7.23f),.14f,WEATHERED);
   m.beam(at(0,4.8f,-3.82f),at(0,4.41f,2.97f),.27f,HULL);
   for(int s:{-1,1}){
     float a=3.18f*s;
     for(int j=0;j<4;j++)m.beam(at(s*1.94f,3.23f,-3.63f+j*1.94f),
         at(s*1.73f,4.79f-j*.12f,-3.47f+j*1.94f),.18f,WEATHERED);
     m.beam(at(2.83f*s,2.47f,-8.7f),at(2.47f*s,2.17f,2.96f),.42f,ENAMEL);
     m.beam(at(2.22f*s,1.86f,6.41f),at(1.37f*s,1.76f,9.23f),.16f,BRONZE);
     part(2.71f*s,2.03f,-4.05f,2.4f,.94f,5.74f,INK);
     m.tube(at(a,1.92f,-9.6f),at(a,1.92f,-1.3f),1.06f,.78f,HULL,16);
     m.tube(at(a,1.92f,-1.3f),at(a,1.92f,.9f),.79f,.51f,ENAMEL,16);
     for(int j=0;j<5;j++){
       V b=at(a,1.92f,-9.88f+j*.52f);
       m.tube(b,b+Z*(.224f*bow),1.13f-.014f*j,1.13f-.014f*j,j%2?BRONZE:INK,16);
     }
     m.tube(at(a,1.92f,-10.07f),at(a,1.92f,-9.84f),.87f,.9f,LOUVRE,16);
     m.tube(at(a,1.92f,-10.18f),at(a,1.92f,-10.06f),.46f,.49f,INK,16);
     m.beam(at(2.71f*s,1.98f,-7.2f),at(3.2f*s,5.06f,-10.2f),.54f,HULL);
     part(3.19f*s,5.07f,-10.17f,.49f,.31f,1.16f,ENAMEL);
     part(a+1.02f*s,2.08f,-8.91f,.18f,.19f,.42f,RED);
   }
   for(int i:{-1,0,1}){
     float h=i?-5.03f:6.16f;
     part(i*2.52f,.107f,h,.83f,.214f,1.42f,INK);
     m.tube(at(i*2.52f,.14f,h),at(i*2.11f,1.48f,h-.38f),.16f,.19f,BRONZE,8);
     m.beam(at(i*2.52f,.35f,h),at(i*2.2f,1.37f,h+1.07f),.161f,WEATHERED);
   }
   for(int k=0;k<8;k++)part(2.5f+.31f*k,1.41f-.18f*k,1.12f,.4f,.33f,1.74f,WEATHERED);
   for(int s:{-1,1}){
     V a=at(2.56f,2.33f,1.12f+s*.82f),b=at(4.72f,1.1f,1.12f+s*.82f);
     m.beam(a,b,.071f,BRONZE);
     for(int j=0;j<3;j++){V n=mix(a,b,j*.5f);m.beam(n,n-Y,.052f,BRONZE);}
   }
   auto lead=[&](float t){
     float a=1.f-t;
     return at(3.9f+6.6f*t,.117f+1.72f*powf(a,6)+2.19f*powf(t,4),-6.1f-3.11f*sinf(t*PI));
   };
   for(int i=0;i<18;i++)m.tube(lead(i/18.f),lead((i+1)/18.f),.1f,.1f,INK,6);
   part(10.49f,1.58f,-6.14f,1.38f,3.16f,1.57f,LOUVRE);
   part(9.78f,2.38f,-6.14f,.18f,.62f,.81f,STRIPLIGHT);
 }
 void baggage(){
   for(int i=-2;i<=2;i++){
     if(d()<.27f)continue;
     int n=1+d.choose(3);
     for(int j=0;j<n;j++){
       float u=-13.6f+i*.244f,w=i*5.2f,y=1.21f+2.42f*j;
       m.seed=d();
       box(u,y,w,4.18f,2.4f,4.7f,ENAMEL);
       for(int s:{-1,1})box(u,y,w+s*2.01f,4.31f,2.47f,.31f,WEATHERED);
       for(int k=-2;k<=2;k++)box(u-2.11f,y,w+k*.641f,.17f,2.38f,.086f,INK);
       box(u-2.166f,y+.35f,w,.13f,.64f,1.42f,NUMBER);
     }
   }
   for(int s:{-1,1}){
     box(-8,7.63f,s*14.8f,1.31f,15.26f,1.35f,WEATHERED);
     m.beam(p(-7,1,s*14.8f),p(-18,14.61f,s*14.8f),.67f,BRONZE);
     box(-13,14.73f,s*14.8f,16.3f,1.4f,1.49f,ENAMEL);
     box(-20.62f,15.52f,s*14.8f,.41f,.53f,.53f,RED);
     box(-18,13.89f,s*14.8f,4.33f,.34f,.661f,INK);
   }
   box(-18,14.68f,0,1.62f,1.13f,29.3f,LOUVRE);
   box(-18,13.91f,4,2.63f,.83f,3.56f,ENAMEL);
   for(int s:{-1,1})m.beam(p(-18,14,4+s*1.35f),p(-18,8,4+s*1.35f),.115f,INK);
   box(-18,8.11f,4,2.21f,.54f,3.16f,BRONZE);
 }

 void build(int work){
   float run=work==1?33.5f:work==2?38.5f:28.1f;
   m.seed=.19f+.62f*d();
   constexpr int n=48;
   auto rim=[&](int i,float width,float rise){
     float a=PI*(i/24.f);
     return p(-width*cosf(a),rise,run*width/26.4f*sinf(a));
   };
   auto band=[&](int i,float a,float ha,float b,float hb,U mat){
     m.quad(rim(i,a,ha),rim(i+1,a,ha),rim(i+1,b,hb),rim(i,b,hb),mat);
   };
   for(int i=-24;i<24;i++){
     m.tri(p(0,0,0),rim(i,26.4f,0),rim(i+1,26.4f,0),APRON);
     band(i,26.4f,0,26.57f,-.33f,BRONZE);
     band(i,26.57f,-.33f,26.29f,-1.47f,i%7?CLADDING:ENAMEL);
     band(i,26.29f,-1.47f,25.69f,-1.47f,BASALT);
     band(i,25.69f,-1.47f,25.59f,-2.16f,INK);
     band(i,25.59f,-2.16f,26.49f,-2.18f,BRONZE);
     band(i,26.49f,-2.18f,26.1f,-2.94f,WEATHERED);
     band(i,26.1f,-2.94f,22.58f,-3.11f,INK);
     band(i,22.58f,-3.11f,19.61f,-5.24f,LOUVRE);
     band(i,19.61f,-5.24f,19.17f,-5.62f,BRONZE);
     band(i,19.17f,-5.62f,15.46f,-6.f,CLADDING);
     m.tri(p(0,-6,0),rim(i,15.46f,-6),rim(i+1,15.46f,-6),INK);
     if(abs(i)>13)continue;
     m.beam(rim(i,25.37f,-3.05f),rim(i,15.46f,-6.02f),.68f,WEATHERED);
     if(i%3==0)m.beam(rim(i,23.74f,-3.93f),rim(i,17.4f,-5.59f),.27f,BRONZE);
     if(i%2==0)m.drum(rim(i,25.72f,-1.99f),.36f,.21f,.21f,STRIPLIGHT,8);
     if(i%4==0){
       V c=rim(i,25.32f,0);
       m.drum(c,1.3f,.23f,.16f,BRONZE,8);
       m.drum(c+Y*1.3f,.29f,.19f,.18f,i%8?RED:WARM,8);
     }
     if(i>=-4&&i<4)continue;
     for(float h:{.7f,1.19f})m.beam(rim(i,25.86f,h),rim(i+1,25.86f,h),.096f,BRONZE);
     m.beam(rim(i,25.86f,0),rim(i,25.86f,1.22f),.167f,WEATHERED);
     m.beam(rim(i+1,25.86f,0),rim(i+1,25.86f,1.22f),.167f,WEATHERED);
   }
   for(int s:{-1,1}){
     float z=run*.35f*s;
     box(1,-11.6f,z,12,22,4.6f,BASALT);
     box(-4.81f,-15.1f,z,3.8f,9.1f,5.46f,WEATHERED);
     anchor(p(-5.3f,-16.2f,z),p(-18.91f,-4.59f,z));
     m.beam(p(-2,-24,z),p(-4,-5,z),2.29f,WEATHERED);
     m.beam(p(-14,-4,z),p(-4.9f,-16.7f,-z),.53f,BRONZE);
   }
   box(4,3.4f,2,24,6.8f,11.3f,LOUVRE);
   box(-8.14f,3.28f,2,.52f,6.5f,9.8f,INK);
   box(-8.41f,2.38f,2,.12f,4.72f,5.25f,SMOKEGLASS);
   box(-6.42f,6.51f,2,10.36f,.56f,14.61f,WEATHERED);
   box(-11.39f,6.21f,2,.34f,.23f,12.86f,STRIPLIGHT);
   for(int s:{-1,1}){
     box(-9.45f,3.21f,2+s*5.7f,.63f,6.42f,1.06f,BRONZE);
     box(-8.56f,2.39f,2+s*2.7f,.29f,4.78f,.21f,STRIPLIGHT);
   }
   if(work==1)mailboat(d()>.5f?1:-1);
   if(work==2)baggage();
   if(work!=2){
     for(int i=0;i<4;i++){
       V a=p(-11.12f-.89f*d(),0,1.42f+i*1.21f);
       wardrobe::person(m,a,1.54f+.28f*d(),side*1.39f,d.s+8791,0,0,0,true);
     }
   }
 }
};
inline void berth(Mesh& m,int side,V base,U seed){
 float saved=m.seed;
 int kind=rnd(seed)>.71f?2:rnd(seed+77)>.34f?1:0;
 if(side>0&&fabsf(base.z+2641.f)<2)kind=1;
 if(side>0&&fabsf(base.z+2521.f)<2)kind=2;
 Berth{m,side,base+Y*5,X*float(side),Dice{seed}}.build(kind);
 m.seed=saved;
}
}
