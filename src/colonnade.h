#pragma once
#include "exchange.h"

namespace colonnade {
constexpr float base=3295,top=5019;
constexpr float fall=.158f;
constexpr int bays=skyport::gates;
constexpr float bay=2*PI/bays;
inline float radius(float y){
 return 514-(y-base)*fall;
}

struct Front {
 Mesh& m;
 V p;
 float bearing;
 V radial,along;
 Front(Mesh& dst,V at,float a):m(dst),p(at),bearing(a),radial(crown::polar(a)),along(cross(radial,Y)){}
 V point(float x,float y,float depth)const{
   return p+Y*y+radial*(radius(y)+depth)+along*x;
 }
 void rail(float x,float y,float depth,float xx,float yy,float reach,float width,U mat){
   m.beam(point(x,y,depth),point(xx,yy,reach),width,mat);
 }
 void course(float bottom,float height,float outer,float width,float depth,U mat,float offset=0){
   V a=point(offset,bottom,outer-.5f*depth);
   V b=point(offset,bottom+height,outer-.5f*depth);
   V r=radial*(depth*.5f),u=along*(width*.5f);
   m.quad(a+r-u,b+r-u,b+r+u,a+r+u,mat);
   m.quad(a-r+u,b-r+u,b-r-u,a-r-u,mat);
   m.quad(a+r+u,b+r+u,b-r+u,a-r+u,mat);
   m.quad(a-r-u,b-r-u,b+r-u,a+r-u,mat);
   m.quad(a-r-u,a+r-u,a+r+u,a-r+u,mat);
   m.quad(b+r-u,b-r-u,b-r+u,b+r+u,mat);
 }
 void lantern(float y,float height,int index){
   m.seed=rnd(index*31+123);
   float w=radius(y)*.114f;
   course(y-5,11,45,w*2.15f,49,CROWN_REVEAL);
   course(y+6,3,46,w*2.24f,49,CROWN_COPPER);
   course(y+9,height-15,37,w*1.95f,43,CROWN_ARCADE);
   course(y+height-6,9,48,2.18f*w,53,CROWN_STONE);
   course(y+height+3,4,43,2.11f*w,45,CROWN_BAFFLE);
   for(int k=-4;k<=4;k++){
     float x=k*w*.244f;
     int edge=abs(k)==4;
     rail(x,y+7,38,x,y+height-4,38,edge?6.1f:2.1f,edge?CROWN_COPPER:CROWN_STONE);
     if(k<4)crown::lightline(m,point(x+1.6f,y+4,45),point(x+.244f*w-1.6f,y+4,45),1.3f);
     if(k%2==0){
       rail(.82f*x,y-45,4,x,y,40,4.7f,CROWN_COPPER);
       rail(.89f*x,y-25,9,x,y,24,3,CROWN_REVEAL);
     }
   }
 }
 void arcade(int k){
   float foot=base+22;
   float shoulder=4179+24*(k%3);
   float tip=4684+41*(k%2);
   m.seed=.21f+.53f*rnd(k+821);
   course(foot,shoulder-foot,26,70,37,CROWN_REVEAL);
   course(foot,shoulder-foot,30,44,8,CROWN_SUITE);
   course(shoulder,tip-shoulder,22,32,28,CROWN_REVEAL);
   for(int sign:{-1,1}){
     float s=sign;
     rail(s*31,base,24,s*31,shoulder,24,13.4f,CROWN_STONE);
     rail(s*31,base,32,s*31,shoulder,32,5.4f,CROWN_COPPER);
     rail(s*31,shoulder,24,s*12,shoulder+70,24,12.7f,CROWN_STONE);
     rail(s*31,shoulder,32,s*12,shoulder+70,32,5,CROWN_COPPER);
     rail(s*12,shoulder+70,24,s*12,tip,24,11.8f,CROWN_STONE);
     rail(s*12,shoulder+70,31,s*12,tip,31,4,CROWN_COPPER);
     rail(s*12,tip,23,0,tip+76,2,9,CROWN_COPPER);
     rail(s*19,foot,32,s*19,shoulder,32,3.8f,CROWN_BAFFLE);
     rail(s*6,foot,31,s*6,shoulder,31,2.3f,CROWN_COPPER);
     for(int i=0;i<8;i++){
        float y=foot+i*102.f;
        course(y+6,94,34,8,7,CROWN_BAFFLE,s*25);
        course(y+7,6,36,14,9,CROWN_COPPER,s*25);
        for(int j=0;j<3;j++)course(y+17+5*j,1.8f,37,11,6,CROWN_STONE,s*25);
     }
   }
   for(float h:{foot+28,foot+257,foot+538,shoulder-25}){
     course(h,14,38,73,28,CROWN_REVEAL);
     course(h+12,3,40,77,34,CROWN_COPPER);
     course(h+2,2,39,41,12,CROWN_LENS);
   }
   course(shoulder+67,9,35,41,18,CROWN_COPPER);
   for(int j=0;j<6;j++){
      float y=shoulder+92+53*j;
      course(y,21,24,15,12,CROWN_BAFFLE);
      course(y,3,26,20,7,CROWN_STONE);
   }
   lantern(3508+89*(k%2),47,k);
   lantern(3974+27*(k%3),64,k+19);
 }
 void upright(int k){
   float end=(k%3)?3950.f:4099.f;
   m.seed=rnd(521+k);
   course(3394,end-3394,29,30,40,CROWN_REVEAL);
   course(3420,end-3420,32,16,6,CROWN_SUITE);
   for(float s:{-1.f,1.f}){
     rail(s*14,3395,21,s*14,end,21,9,CROWN_STONE);
     rail(s*14,3395,27,s*14,end,27,3,CROWN_COPPER);
     rail(s*14,end,21,s*8,end+54,4,7,CROWN_STONE);
   }
   course(end-11,13,39,44,48,CROWN_COPPER);
   for(int j=0;j<9;j++){
      float y=3444+j*58.f;
      course(y,5,36,34,18,CROWN_BAFFLE);
      course(y,1.5f,37,18,4,CROWN_LENS);
   }
 }
 void hoistway(int k){
   float foot=(k%3)?4021.f:4170.f;
   constexpr float head=4972,stage=47;
   m.seed=.23f+.4f*rnd(k+643);
   for(float y=foot;y<head;y+=stage){
     float high=fminf(stage,head-y);
     course(y,high,9,27,9,CROWN_CORE);
     course(y,3.4f,24,35,17,CROWN_COPPER);
     course(y-2,2,21,22,8,CROWN_LENS);
     for(float s:{-1.f,1.f}){
       rail(s*16,y,9,s*16,y+high,9,8.6f,CROWN_REVEAL);
       rail(s*16,y,17,s*16,y+high,17,6.2f,CROWN_STONE);
       rail(s*16,y+3,20,-s*16,y+high,20,2.9f,CROWN_STONE);
     }
   }
   course(head,17,31,46,30,CROWN_STONE);
   course(head+17,4,34,50,34,CROWN_COPPER);
   course(head-9,3,28,34,6,CROWN_LENS);
 }
 void balcony(float y,int key){
   float width=radius(y)*bay*.113f;
   m.seed=.28f+.4f*rnd(key/16+97);
   course(y,2,13.4f,width,11,CROWN_REVEAL);
   course(y+1.7f,3.4f,14,width,1.6f,key%5?CROWN_STONE:CROWN_COPPER);
   if(key%6==1)crown::tree(m,point(width*.24f,y+2,9),8,key);
 }
 void conservatory(float y,float height,int key){
   float width=radius(y)*bay*.36f;
   m.seed=point(0,y+4,0).y/crown::seedMetres;
   course(y+4,height-4,19,width,15,CROWN_GARDEN);
   m.seed=.31f+.4f*rnd(key+221);
   course(y-4,8,24,width+5,20,CROWN_STONE);
   course(y+4,3,25,width+6,2.4f,CROWN_COPPER);
   course(y+height,6,24,width+6,21,CROWN_COPPER);
   for(int k=-2;k<=2;k++)course(y+4,height-4,21,k%2?2.4f:4.4f,4,k%2?CROWN_COPPER:CROWN_STONE,k*.25f*width);
   for(int k=0;k<4;k++)rail(-.4f*width+.27f*width*k,y-4,20,-.4f*width+.27f*width*k,y-29,3,4,CROWN_STONE);
 }
};

inline void belt(Mesh& m,V p,float y,int key){
 constexpr int panels=48;
 auto at=[&](float k,float height,float depth){return p+crown::polar(2*PI*k/panels)*(radius(height)+depth)+Y*height;};
 m.seed=.34f+.3f*rnd(key+313);
 for(int k=0;k<panels;k++){
   bool up=k&1;
   m.beam(at(k,up?y-34:y-3,13),at(k+1.f,up?y-3:y-34,13),8.2f,CROWN_STONE);
   m.beam(at(k,y-37,12),at(k+1.f,y-37,12),7.4f,CROWN_STONE);
   m.beam(at(k,y-37,16.4f),at(k+1.f,y-37,16.4f),2.8f,CROWN_COPPER);
   m.beam(at(k,up?y-41:y-10,15),at(k,up?y-27:y+3,15),13,CROWN_COPPER);
   if(k%4==2)m.beam(at(k+.3f,y-19,8),at(k+.7f,y-19,8),2.6f,CROWN_LENS);
   m.beam(at(k,y+31,19),at(k+1.f,y+31,19),2.6f,CROWN_COPPER);
   m.beam(at(k+.5f,y+30,9),at(k+.5f,y+56,7),4.6f,CROWN_STONE);
   if((k+key)%3==0)crown::tree(m,at(k+.2f,y+30,15),9,key*50+k);
 }
 m.drum(p+Y*(y+55),4,radius(y)+4,radius(y)+12,CROWN_STONE,96);
}

inline void build(Mesh& m,V p){
 float previous=m.seed;
 m.seed=.471f;
 crown::skin(m,p+Y*base,p+Y*top,radius(base),radius(top),1,CROWN_SUITE,144);
 for(int j=0;j<=18;j++){
    float y=base+94*j,r=radius(y);
    bool vent=j%4==0;
    float h=vent?27.f:9.f;
    float w=vent?19.f:9.f;
    m.seed=rnd(j+731);
    m.drum(p+Y*y,h*.41f,r+6,r+w,CROWN_REVEAL,96);
    m.drum(p+Y*(y+h*.41f),h*.59f,r+w,r+w-3,vent?CROWN_BAFFLE:CROWN_STONE,96);
    m.drum(p+Y*(y+h),vent?4:2,r+w+1,r+w,CROWN_COPPER,96);
    if(vent){
       m.drum(p+Y*(y+h+4),3,r+10,r+11,CROWN_STONE,96);
       for(int s=0;s<96;s++){
         V a=crown::polar(s*2*PI/96),b=crown::polar((s+1)*2*PI/96);
         m.beam(p+a*(r+15)+Y*(y+8),p+b*(r+15)+Y*(y+8),2.6f,CROWN_STONE);
         if(s%4==1||s%4==2)crown::lightline(m,p+a*(r+18)+Y*(y+9),p+b*(r+18)+Y*(y+9),1.71f);
       }
    }
 }
 for(int i=0;i<bays;i++){
   Front(m,p,i*bay).arcade(i);
   Front(m,p,(i+.5f)*bay).upright(i);
   for(int j:{-3,-2,-1,1,2,3}){
      Front face(m,p,bay*(i+j*.125f));
      float size=j%2?3.7f:7.7f;
      m.seed=rnd(373+21*i+j);
      face.rail(0,base,5,0,top-12,5,size,CROWN_REVEAL);
      face.rail(0,base,8,0,top-12,8,size*.54f,j%2?CROWN_STONE:CROWN_COPPER);
      if(j%2==0)for(int level=0;level<4;level++){
         float y=base+37+376*level;
         face.course(y,286,13,9,9,CROWN_BAFFLE);
         face.course(y,56,16,13,8,CROWN_STONE);
         face.course(y+58,3,16,14,16,CROWN_COPPER);
         face.course(y+271,20,15,13,9,CROWN_COPPER);
      }
   }
 }
 for(int i=0;i<bays;i++){
   Front(m,p,(i+.5f)*bay).hoistway(i);
   for(int k=0;k<8;k++){
     int slot=i*8+k;
     bool lifted=k==4,arch=k==0;
     for(int zone:{1,3})for(int floor=0;floor<13;floor++){
       float y=base+376*zone+66+21.4f*floor;
       bool covered=(k<2||k==7)&&y<4270;
       if(lifted||arch||covered||rnd(slot*41+zone*7+floor)<.16f)continue;
       Front(m,p,(i+(k+((floor+slot)&1?.16f:-.16f))*.125f)*bay).balcony(y,slot*32+zone*16+floor);
     }
   }
   for(int k:{2,6})if(rnd(i*3+k)<.62f){
     float y=base+376*(2+2*((i+k/4)%2))+62+31*int(4*rnd(i*5+k));
     Front(m,p,(i+k*.125f)*bay).conservatory(y,58,i*8+k);
   }
 }
 for(int j=1;j<5;j++)belt(m,p,base+376*j,j);
 m.seed=previous;
}
}
