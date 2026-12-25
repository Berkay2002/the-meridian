#pragma once
#include "crown.h"

namespace skyport {
constexpr int gates=12;
constexpr float angle=2*PI/gates;
constexpr float apron=3006;
constexpr float spring=3124;
constexpr float span=104;

struct Gate {
 Mesh& m;
 V centre,r,u;
 float azimuth;
 int number;
 Gate(Mesh& dst,V p,int i):m(dst),centre(p),r(crown::polar(angle*i)),
      u(cross(r,Y)),azimuth(angle*i),number(i){}
 V at(float x,float y,float depth)const{
   return centre+u*x+Y*y+r*depth;
 }
 void slab(float x,float y,float depth,float width,float height,float length,U mat){
   m.box(at(x,y,depth),v(length,height,width),mat,-azimuth);
 }
 void beam(float x,float y,float depth,float dx,float dy,float reach,float width,U mat){
   m.beam(at(x,y,depth),at(dx,dy,reach),width,mat);
 }
 V springer(float scale,float t,float depth)const{
   return at(span*scale*sinf(t),spring+94*scale*cosf(t),depth);
 }
 void archivolt(float a,float b,float depth,float width,U mat,int count){
   for(int j=0;j<count;j++){
      float step=PI/count;
      float left=j*step-PI*.5f,right=left+step;
      float high=depth+width,low=depth;
      V w=springer(a,left,low),x=springer(b,left,low);
      V y=springer(b,right,low),z=springer(a,right,low);
      V p=springer(a,left,high),q=springer(b,left,high);
      V d=springer(b,right,high),e=springer(a,right,high);
      m.quad(w,p,e,z,mat);
      m.quad(x,y,d,q,mat);
      m.quad(w,z,y,x,mat);
      m.quad(p,q,d,e,mat);
      if(!j)m.quad(w,x,q,p,mat);
      if(j==count-1)m.quad(z,e,d,y,mat);
   }
 }
 void arcade(){
   float roll=rnd(number+831);
   m.seed=.22f+.44f*roll;
   for(int k:{-1,1}){
     float s=k;
     slab(106*s,3066,449,25,126,101,CROWN_REVEAL);
     slab(108*s,3058,505,21,141,17,CROWN_STONE);
     slab(102*s,3066,515,5,121,7,CROWN_COPPER);
     slab(89.5f*s,3065,482,4,126,25,CROWN_BAFFLE);
     slab(92.1f*s,3064,496,2,128,5,CROWN_LENS);
     slab(111*s,3018,492,34,26,48,CROWN_COPPER);
     slab(108*s,3119,494,31,16,51,CROWN_COPPER);
     slab(106*s,3127,496,32,6,56,CROWN_REVEAL);
     for(int h=0;h<5;h++){
        float y=3038+h*13;
        slab(112*s,y,515,8,7.9f,5,CROWN_BAFFLE);
        if(h!=1)slab(112*s,y+4.4f,516,8,1.3f,4,CROWN_COPPER);
     }
   }
   archivolt(.815f,.933f,411,83,CROWN_REVEAL,32);
   archivolt(.867f,.887f,493,4,CROWN_LENS,32);
   archivolt(.925f,1.136f,447,61,CROWN_STONE,48);
   archivolt(.964f,.997f,506,8,CROWN_COPPER,48);
   archivolt(1.11f,1.149f,505,12,CROWN_COPPER,48);
   for(int k=-7;k<=7;k++){
      float phi=k*PI/16;
      V a=springer(.919f,phi,510),b=springer(1.164f,phi,510);
      m.beam(a,b,k%4?2.36f:5.1f,CROWN_REVEAL);
      m.beam(springer(.797f,phi,408),springer(.822f,phi,490),2.6f,CROWN_COPPER);
   }
   slab(0,3116,408,215,202,18,CROWN_ARCADE);
   for(int j=-7;j<=7;j++){
     float x=j*12.2f;
     float height=119+77*sqrtf(1-(j/7.6f)*(j/7.6f));
     slab(x,3008+height*.5f,421,j%3?2.2f:5.8f,height,9,CROWN_COPPER);
   }
   for(int j=0;j<7;j++){
      float y=3022+23.17f*j;
      float width=j<5?179.f:174.f-26*(j-5);
      slab(0,y,423,width,3,14,CROWN_REVEAL);
      if(j==0||j==4)slab(0,y,445,width,5,38,CROWN_BAFFLE);
      if(j%2==0)slab(0,y+1.6f,j==0||j==4?464.f:431.f,width,1.18f,2,CROWN_LENS);
   }
   slab(0,3237,448,33,42,132,CROWN_REVEAL);
   slab(0,3232,514,22,32,13,CROWN_STONE);
   slab(0,3237,522,7,23,5,CROWN_COPPER);
   for(int s:{-1,1}){
      beam(31*s,3221,498,85*s,3271,528,9,CROWN_STONE);
      beam(72*s,3197,472,109*s,3271,537,13,CROWN_COPPER);
      beam(106*s,3129,494,128*s,3269,518,12,CROWN_REVEAL);
   }
 }
 void strut(float sign){
   float base=116*sign;
   float x=82*sign;
   auto knee=[&](float t,float along){
     float d=381+127*t*t;
     return at(mix(x,base,t*t)+along,mix(2686.f,3004.f,t),d);
   };
   for(int j=0;j<10;j++){
      float t0=j*.1f,t1=(j+1)*.1f;
      V a=knee(t0,0),b=knee(t1,0);
      m.seed=.174f+.054f*j;
      m.beam(a,b,24+6*t0,CROWN_REVEAL);
      for(int k:{-1,1}){
         V rim=r*11+u*(13.f*k);
         m.beam(a+rim,b+rim,7.5f,CROWN_COPPER);
         if(j>2)m.beam(a+rim+r*3,b+rim+r*3,2,CROWN_STONE);
      }
      m.beam(a-r*4,b-r*19,12,CROWN_BAFFLE);
      slab(mix(x,base,t0*t0),mix(2686.f,3004.f,t0),381+127*t0*t0,39,4,37,CROWN_STONE);
   }
   beam(x,2693,381,67*sign,2967,424,17,CROWN_COPPER);
   beam(x,2686,381,66*sign,2465,389,12,CROWN_REVEAL);
   beam(x,2686,384,68*sign,2465,397,6,CROWN_COPPER);
 }
 void concourse(){
   m.seed=.23f+.58f*rnd(412+number);
   slab(0,apron-26,464,232,29,157,CROWN_REVEAL);
   slab(0,apron-4,478,241,16,166,CROWN_COPPER);
   slab(0,apron+3,486,229,4,161,CROWN_STONE);
   slab(0,apron-27,545,219,16,8,CROWN_ARCADE);
   slab(0,apron-43,479,226,8,153,CROWN_STONE);
   for(int k=-5;k<=5;k++){
      float x=k*19.68f;
      slab(x,apron-26,552,3,27,6,CROWN_STONE);
      slab(x,apron-10,564,17,2,3,(k+number)%5?CROWN_LENS:CROWN_REVEAL);
      beam(x,apron-46,552,x,apron-119,404,6.1f,CROWN_COPPER);
      beam(x,apron-45,523,x,apron-91,431,4,CROWN_BAFFLE);
   }
   for(int k:{-1,1}){
      float s=k;
      strut(s);
      beam(55*s,apron+4,551,55*s,apron+4,434,3,CROWN_LENS);
      slab(77*s,apron+8,476,21,8,63,CROWN_REVEAL);
      slab(77*s,apron+14,478,19,4,66,CROWN_COPPER);
      for(int j=0;j<5;j++)slab(77*s,apron+13,455+12*j,24,10,3,CROWN_STONE);
   }
 }

 void lantern(){
   V out=crown::polar(azimuth+.5f*angle);
   V side=cross(out,Y),axis=centre+out*518;
   float height=number%3==0?107:69;
   m.seed=rnd(927+number);
   m.drum(axis+Y*2978,38,12,32,CROWN_REVEAL,24);
   m.drum(axis+Y*3016,87,28,21,CROWN_BAFFLE,24);
   m.drum(axis+Y*3103,31,21,34,CROWN_COPPER,24);
   m.drum(axis+Y*3134,164,34,41,CROWN_REVEAL,24);
   m.drum(axis+Y*3298,height,41,28,CROWN_ARCADE,24);
   for(int j=0;j<12;j++){
     V direction=crown::polar(j*PI/6+azimuth);
     m.beam(axis+Y*3017+direction*28,axis+Y*3135+direction*24,5.3f,CROWN_COPPER);
     m.beam(axis+Y*3135+direction*33,axis+Y*3298+direction*41,7.6f,CROWN_STONE);
     m.beam(axis+Y*3298+direction*41,axis+Y*(3298+height)+direction*28,4.2f,CROWN_COPPER);
   }
   for(float h:{3025.f,3040.f,3099.f,3136.f,3151.f,3273.f,3298.f}){
     float w=h<3110?31.f:h<3180?39:45;
     m.drum(axis+Y*h,7,w,w+2,CROWN_REVEAL,24);
     m.drum(axis+Y*(h+7),3,w+2,w,CROWN_COPPER,24);
   }
   m.drum(axis+Y*(3298+height),8,34,33,CROWN_STONE,24);
   m.drum(axis+Y*(3306+height),18,33,12,CROWN_COPPER,24);
   crown::needle(m,axis+Y*(3324+height),27+height*.48f,7);
   for(float s:{-1.f,1.f}){
     V a=axis+Y*3176+side*(s*12.f);
     m.beam(a+out*19,a+out*27+Y*89,4.61f,CROWN_LENS);
     m.beam(a-Y*293-out*97,a+out*4-Y*154,9,CROWN_REVEAL);
   }
 }
 void landing(){
   if(number%3==0)return;
   bool longArm=number%3==1;
   float reach=longArm?631.f:599.f;
   V base=at(0,apron,reach);
   float width=longArm?51.f:35.f;
   float distance=reach-499;
   for(float s:{-1.f,1.f}){
      V a=base+u*(s*16);
      m.beam(a-r*4-Y*35,at(75*s,2849,409),10,CROWN_COPPER);
      m.beam(a-r*12-Y*22,at(63*s,2929,412),12,CROWN_REVEAL);
      m.beam(a-r*4+Y*2,at(16*s,apron+2,504),3.7f,CROWN_STONE);
      if(longArm){
        V support=at(26*s,apron+4,564);
        crown::needle(m,support,35,3.8f);
        m.beam(support+Y*22,a+Y*3,2,CROWN_COPPER);
      }
   }
   slab(0,apron-8,499+distance*.5f,53,14,distance,CROWN_REVEAL);
   slab(0,apron,499+distance*.5f,34,3,distance,CROWN_ARCADE);
   m.drum(base-Y*54,39,width*.33f,width*.91f,CROWN_REVEAL,32);
   m.drum(base-Y*15,11,width*.95f,width,CROWN_BAFFLE,32);
   m.drum(base-Y*4,7,width+4,width+4,CROWN_COPPER,32);
   m.drum(base+Y*3,1.81f,width,width,CROWN_REVEAL,32);
   for(int i=0;i<32;i++){
      V a=crown::polar(i*PI/16),b=crown::polar((i+.84f)*PI/16);
      m.beam(base+a*(width*.87f)+Y*4.75f,base+b*(width*.87f)+Y*4.75f,1.43f,CROWN_STONE);
      if((i+number)%6!=2)crown::lightline(m,base+a*(width+4.1f),base+b*(width+4.1f),2.1f);
      if(i%2==0)m.beam(base-Y*51+a*(width*.39f),base-Y*13+a*(width*.94f),3.2f,CROWN_COPPER);
   }
   if(longArm){
      V p=base+u*(width*.61f)-r*14+Y*4;
      m.drum(p,19,10,8,CROWN_ARCADE,12);
      m.drum(p+Y*19,3,14,13,CROWN_STONE,12);
      crown::needle(m,p+Y*22,23,3.4f);
   }
 }
};
inline void build(Mesh& m,V p){
 float prior=m.seed;
 m.seed=.287f;
 m.drum(p+Y*2949,37,395,494,CROWN_BAFFLE,120);
 m.drum(p+Y*2986,20,491,535,CROWN_REVEAL,120);
 m.drum(p+Y*3006,236,390,394,CROWN_REVEAL,120);
 m.drum(p+Y*3242,20,395,520,CROWN_BAFFLE,120);
 m.drum(p+Y*3262,23,520,559,CROWN_REVEAL,120);
 m.drum(p+Y*3285,12,560,550,CROWN_COPPER,120);
 m.drum(p+Y*3260,3,523,523,CROWN_LENS,120);
 for(int j=0;j<gates;++j){
   Gate g(m,p,j);
   g.concourse();g.arcade();g.lantern();g.landing();
 }
 m.seed=prior;
}
}
