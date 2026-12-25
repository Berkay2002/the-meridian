#pragma once
#include "mesh.h"
#include "crownframe.h"

namespace crown {
inline void lightline(Mesh& m,V a,V b,float width){
 const float tone=m.seed;
 m.seed=dimmed(tone,width);
 m.beam(a,b,lampLine,CROWN_LENS);
 m.seed=tone;
}
constexpr float seedMetres=8192;
inline void tree(Mesh& m,V foot,float height,int id){
 float tone=m.seed;
 m.seed=rnd(id*37+911);
 m.drum(foot,height*.62f,height*.13f,height*.41f,CROWN_FOLIAGE,6);
 m.drum(foot+Y*(height*.62f),height*.38f,height*.41f,height*.12f,CROWN_FOLIAGE,6);
 m.seed=tone;
}
inline void crew(Mesh& m,V foot,int id){
 float tone=m.seed;
 m.seed=rnd(id*71+5);
 float height=1.65f+.3f*rnd(id*17+3);
 m.box(foot+Y*(height*.5f),v(.62f,height,.46f),CROWN_CREW,id*1.7f);
 m.seed=tone;
}
struct Bay{
 Mesh& m;
 V a,b;
 float w,e,turn,step,g,tone;
 int id;
 float height()const{return b.y-a.y;}
 V at(float u,float h,float d)const{
   return mix(a,b,h)+polar(turn+step*u,.91f)*(mix(w,e,h)+d*g);
 }
 float metres(float y)const{return y/height();}
 float width()const{return len(at(1,0,0)-at(0,0,0));}
 void pane(float l,float r,float lo,float hi,float d,U mat){
   m.quad(at(l,lo,d),at(l,hi,d),at(r,hi,d),at(r,lo,d),mat);
 }
 void cheek(float u,float lo,float hi,float d,float out,U mat){
   m.quad(at(u,lo,d),at(u,hi,d),at(u,hi,out),at(u,lo,out),mat);
 }
 void shelf(float l,float r,float h,float d,float out,U mat){
   m.quad(at(l,h,d),at(r,h,d),at(r,h,out),at(l,h,out),mat);
 }
 void block(float l,float r,float lo,float hi,float d,float out,U mat){
   pane(l,r,lo,hi,out,mat);
   shelf(l,r,lo,d,out,mat);shelf(l,r,hi,d,out,mat);
   cheek(l,lo,hi,d,out,mat);cheek(r,lo,hi,d,out,mat);
 }
 void rib(float u,float metre,float lo,float hi,float d,float out,U mat){
   float half=.5f*metre*g/width();
   block(u-half,u+half,lo,hi,d,out,mat);
 }
 void lamp(float l,float r,float top,float metre,float d,float out){
   m.seed=dimmed(tone,metre);
   block(l,r,top-metres(lampLine),top,d,out,CROWN_LENS);
   m.seed=tone;
 }
 void band(float h,float metre,float d,float out,U mat,float l=0,float r=1){
   block(l,r,h,h+metres(metre),d,out,mat);
 }
 void glaze(float inset){
   m.seed=id+.99f*tone;
   pane(0,.5f,0,1,-inset,CROWN_GLASS);
   pane(.5f,1,0,1,-inset,CROWN_GLASS);
   m.seed=tone;
   shelf(0,1,0,-14,1,CROWN_REVEAL);
 }

 void office(int style){
   glaze(0);
   if(style==0){
     for(int k=0;k<3;k++){
       band(k/3.f,4.1f,0,4.2f,k?CROWN_STONE:CROWN_COPPER);
       band((k+.5f)/3,1.6f,0,2.1f,CROWN_REVEAL);
     }
     rib(.5f,2.3f,0,1,0,2.6f,CROWN_REVEAL);
   }else if(style==1){
     for(int k=0;k<3;k++)rib((k+.5f)/3,k==1?4.4f:3.1f,0,1,0,k==1?6.8f:4.7f,k==1?CROWN_COPPER:CROWN_STONE);
     band(0,2.4f,0,2,CROWN_REVEAL);
     band(.5f,2.4f,0,2,CROWN_REVEAL);
   }else{
     band(0,3.2f,0,2.4f,CROWN_REVEAL);
     m.beam(at(0,0,2.8f),at(.5f,.5f,2.8f),4.8f*g,CROWN_STONE);
     m.beam(at(.5f,.5f,2.8f),at(1,1,2.8f),4.8f*g,CROWN_STONE);
     m.beam(at(1,0,2.8f),at(.5f,.5f,2.8f),4.8f*g,CROWN_STONE);
     m.beam(at(.5f,.5f,2.8f),at(0,1,2.8f),4.8f*g,CROWN_STONE);
     rib(.5f,9,.5f-metres(4.5f*g),.5f+metres(4.5f*g),2,6.4f,CROWN_COPPER);
   }
 }
 void home(int column,int course){
   glaze(5.5f);
   rib(0,3.2f,0,1,-5.5f,2.4f,CROWN_STONE);
   bool broad=width()>22;
   if(broad)rib(.5f,2.6f,0,1,-5.5f,1.4f,CROWN_COPPER);
   for(int k=0;k<4;k++){
     float h=(k+.04f)*.25f;
     U key=id*8191+column*131+course*17+k;
     bool left=(k+column+course)&1;
     float l=broad?(left?.05f:.46f):.08f,r=broad?(left?.54f:.95f):.92f;
     if(rnd(key)<.12f)continue;
     band(h,1.9f,-5.5f,4.6f,CROWN_REVEAL,l,r);
     band(h+metres(1.6f),3.1f,3.6f,5.2f,rnd(key+7)<.24f?CROWN_COPPER:CROWN_STONE,l,r);
     if(rnd(key+13)<.27f)tree(m,at(mix(l,r,.2f+.6f*rnd(key+14)),h+metres(1.8f),1),6.4f*g+2,key);
     if(rnd(key+21)<.17f){
       pane(l,mix(l,r,.55f),h+metres(4.7f),h+.22f,3.9f,CROWN_GLASS);
       m.faces[m.faces.size()-2].seed=m.faces.back().seed=id+.99f*rnd(key+22);
     }
     m.seed=tone;
   }
 }
 void lobby(int column){
   const float hall=-12;
   band(0,5.2f,hall-3,10.5f,CROWN_STONE);
   float floor=metres(5.2f),top=.88f;
   band(floor,3.2f,9.1f,10.4f,CROWN_COPPER);
   m.seed=at(0,floor,0).y/seedMetres;
   pane(0,1,floor,top,hall,CROWN_PUBLIC);
   m.seed=tone;
   band(floor+.29f,1.9f,hall,hall+5.5f,CROWN_COPPER);
   band(floor+.57f,1.9f,hall,hall+4.f,CROWN_COPPER);
   block(0,1,top,1,hall,4.6f,CROWN_STONE);
   lamp(.03f,.97f,top,1.7f,-4.6f,-1.4f);
   band(1-metres(3.4f),3.4f,4.6f,8.7f,CROWN_COPPER);
   rib(0,6.4f,floor,top,-5,2.4f,CROWN_STONE);
   if(width()>22)rib(.5f,4.2f,floor,top,-3.4f,1.2f,CROWN_COPPER);
   for(int k=0;k<3;k++){
     U key=id*971+column*23+k;
     float u=rnd(key),d=1+6.4f*rnd(key+400);
     V foot=at(u,floor,d);
     if(k==0&&column%2)tree(m,foot,8.6f*g+1,key);
     else for(int j=0;j<3;j++)crew(m,foot+polar(j*2.1f+key)*(1.1f+1.3f*rnd(key+j)),key*3+j);
   }
   if(column%5==2){
     V foot=at(.5f,1,6.8f);
     m.beam(foot,foot+(at(.5f,1,16)-at(.5f,1,6.8f))+Y*(21*g+4),2.1f,CROWN_STONE);
   }
 }
 void plant(int column){
   const float back=-6;
   pane(0,1,0,1,back,CROWN_BAFFLE);
   shelf(0,1,0,-14,2,CROWN_REVEAL);
   for(int k=0;k<3;k++){
     float h=.19f+.21f*k;
     U key=id*733+column*29+k;
     m.seed=.12f+.5f*rnd(key);
     if(rnd(key)<.72f)block(.09f,.47f,h,h+.13f,back,back+3.6f,CROWN_BAFFLE);
     if(rnd(key+9)<.72f)block(.54f,.93f,h,h+.13f,back,back+2.7f,CROWN_REVEAL);
   }
   m.seed=tone;
   block(0,1,0,.125f,back,6,CROWN_STONE);
   block(0,1,.86f,1,back,6,CROWN_STONE);
   bool up=column&1;
   m.beam(at(0,up?.1f:.9f,2),at(1,up?.9f:.1f,2),9.4f*g,CROWN_STONE);
   m.beam(at(0,up?.1f:.9f,6.4f),at(1,up?.9f:.1f,6.4f),3.7f*g,CROWN_COPPER);
   float lo=up?-.02f:.79f,hi=up?.21f:1.02f;
   rib(0,18,lo,hi,1,8.4f,CROWN_COPPER);
   V pin=at(0,.5f*(lo+hi),8),out=polar(turn,.91f);
   m.tube(pin,pin+out*(3.4f*g+.6f),4.7f*g,3.9f*g,CROWN_REVEAL,10);
   if(column%3==1)rib(.5f,4,.015f,.1f,6,7.1f,CROWN_LENS);
 }
 void winter(int course,bool ground,bool roof,bool first,bool last){
   const float back=-19;
   m.seed=at(0,0,0).y/seedMetres;
   pane(0,1,0,1,back,CROWN_GARDEN);
   m.seed=tone;
   if(first)cheek(0,0,1,back,1.4f,CROWN_STONE);
   if(last)cheek(1,0,1,back,1.4f,CROWN_STONE);
   float reach=ground?2.8f:-4.f-3*(course&1);
   band(0,3.4f,back,reach,CROWN_STONE);
   band(metres(3.4f),2.9f,reach-1.3f,reach,CROWN_COPPER);
   if(ground)block(.06f,.94f,-metres(1.5f),0,reach-6,reach-3.4f,CROWN_REVEAL);
   else lamp(.06f,.94f,0,1.5f,reach-6,reach-3.4f);
   band(.5f,2.2f,back,-12.5f,CROWN_COPPER);
   if(roof){
     block(0,1,.9f,1,back,3,CROWN_STONE);
     lamp(.05f,.95f,.9f,1.6f,-6,-3);
   }
   if(first)rib(0,4.6f,0,1,-2,3.4f,CROWN_STONE);
   if(last)rib(1,4.6f,0,1,-2,3.4f,CROWN_STONE);
   if(!first)rib(0,2.7f,0,1,-3,.7f,CROWN_COPPER);
   for(int k=0;k<5;k++){
     U key=id*4409+course*101+k*7+int(turn*53);
     bool upper=k>3;
     float d=upper?-15.f:mix(back+4,reach-3,rnd(key+1));
     tree(m,at(.1f+.8f*rnd(key),upper?.5f+metres(2.2f):metres(3.4f),d),(upper?6.f:9.5f+8*rnd(key+3))*g,key);
   }
 }
 void hoist(int course,Use kind){
   const float back=-27;
   m.seed=tone;
   pane(0,1,0,1,back,CROWN_CORE);
   cheek(0,0,1,back,2,CROWN_REVEAL);
   cheek(1,0,1,back,2,CROWN_REVEAL);
   for(float u:{.34f,.66f})rib(u,3.4f,0,1,back,back+6,CROWN_STONE);
   band(0,3,back,-9,CROWN_COPPER);
   lamp(.08f,.92f,0,1.6f,-14,-11);
   if(kind==Lobby){
     band(0,5.2f,back,3,CROWN_STONE);
     m.seed=at(0,metres(5.2f),0).y/seedMetres;
     pane(0,1,metres(5.2f),.46f,-4,CROWN_PUBLIC);
     m.seed=tone;
     block(0,1,.46f,.56f,back,1,CROWN_COPPER);
   }else if(kind==Plant){
     block(0,1,.36f,.62f,back,1,CROWN_BAFFLE);
     block(0,1,.3f,.36f,back,3.4f,CROWN_STONE);
     block(0,1,.62f,.68f,back,3.4f,CROWN_STONE);
   }else if(course%2)m.beam(at(0,.06f,-5),at(1,.96f,-5),3.4f*g,CROWN_STONE);
 }
};
}
