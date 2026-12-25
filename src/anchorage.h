#pragma once
#include "orbitals.h"
#include "orbit_track.h"

namespace orbital {
struct Anchorage {
 static constexpr int sectors=96,quarter=6;
 static constexpr float rim=126,hub=50,plaza=16,dockLevel=-92;
 Mesh m;Dice d{77164201};

 static V polar(float a,float r,float y){return v(r*cosf(a),y,r*sinf(a));}
 void coat(float lo,float hi){m.seed=mix(lo,hi,d());}
 void band(float a,float b,float r0,float y0,float r1,float y1,U mat){
   if(r1==0){m.tri(polar(a,r0,y0),v(0,y1,0),polar(b,r0,y0),mat);return;}
   m.quad(polar(a,r0,y0),polar(a,r1,y1),polar(b,r1,y1),polar(b,r0,y0),mat);
 }
 void block(float a,float r,float y,float depth,float height,float width,U mat){
   m.box(polar(a,r,y),v(depth,height,width),mat,-a);
 }
 void turn(float y0,float r0,float y1,float r1,U mat,int sides=24){
   for(int k=0;k<sides;k++)band(2*PI*k/sides,2*PI*(k+1)/sides,r0,y0,r1,y1,mat);
 }
 void tower(float a,float r,float y,float height,float width,int way){
   float from=y,part=height*(.46f+.16f*d());
   for(int k=0;k<3;k++){
     coat(.12f,.83f);
     block(a,r,from+way*part*.5f,width,part,width*(.8f+.3f*d()),STATION_ROOMS);
     from+=way*part;
     coat(.1f,.4f);
     block(a,r,from,width*1.08f,.9f,width*1.1f,STATION_SHELL);
     width*=.68f;part=(height-fabsf(from-y))*(k?1.f:.63f);
     if(width<2.4f||part<4)break;
   }
 }
 void wheel(){
   constexpr float r[]={106,109,121,rim,rim,121,109,106},y[]={-6,-10,-10,-4,4,10,10,6};
   for(int k=0;k<sectors;k++){
     float a=2*PI*k/sectors,b=2*PI*(k+1)/sectors,middle=.5f*(a+b);
     int ward=k/quarter;
     if(k%quarter==0){
       m.seed=.24f;
       block(a,116,0,24,24,2.7f,STATION_SHELL);
     }
     if(ward==3||ward==11){
       m.seed=.31f;
       for(int j:{0,2,4,6}){
         m.beam(polar(a,r[j],y[j]),polar(b,r[j],y[j]),1.7f,STATION_SHELL);
         m.beam(polar(a,r[j],y[j]),polar(k%2?b:a,r[(j+2)%8],y[(j+2)%8]),1.1f,STATION_SHELL);
       }
       continue;
     }
     float tone=.18f+.6f*rnd(911+ward);
     for(int j=0;j<8;j++){
       m.seed=tone+.12f*(rnd(U(k*8+j+311))-.5f);
       band(a,b,r[j],y[j],r[(j+1)%8],y[(j+1)%8],j==3||j==7?STATION_ROOMS:STATION_SHELL);
     }
     float rise=3+13*rnd(1701+ward);
     for(int row:{0,1}){
       if(d()<.21f)continue;
       tower(middle,112.f+6.4f*row,10,rise*(.5f+.9f*d()),4.3f+1.7f*d(),1);
     }
     if(d()<.38f)tower(middle,115,-10,3+7*d(),5,-1);
   }
 }
 void spokes(){
   for(int k=0;k<8;k++){
     float a=PI*(k+.5f)/4;
     m.seed=.57f;
     m.beam(polar(a,hub-1,0),polar(a,107,0),4.6f,STATION_ROOMS);
     m.seed=.29f;
     for(int s:{-1,1}){
       m.beam(polar(a,hub-3,8.f*s),polar(a,108,5.f*s),1.8f,STATION_SHELL);
       for(int j=0;j<7;j++){
         float r0=hub+8.f*j,r1=r0+8;
         m.beam(polar(a,j%2?r1:r0,-6.5f*s),polar(a,j%2?r0:r1,6.5f*s),.9f,STATION_SHELL);
       }
     }
   }
 }
 void city(){
   m.seed=.36f;
   turn(-16,41,-9,hub,STATION_SHELL,48);
   m.seed=.52f;
   turn(-9,hub,9,hub,STATION_ROOMS,48);
   m.seed=.41f;
   turn(9,hub,plaza,43,STATION_SHELL,48);
   m.seed=.27f;
   turn(plaza,43,plaza,0,STATION_ROOMS,48);
   struct Street{float r;int count;float low,high,width;};
   for(Street s:{Street{38,22,9,27,7.4f},Street{28,15,25,66,8.6f},Street{17,9,58,112,8.8f}})
     for(int k=0;k<s.count;k++)
       tower(2*PI*(k+.6f*d())/s.count,s.r+2.4f*(d()-.5f),plaza,mix(s.low,s.high,d()),s.width*(.8f+.4f*d()),1);
   constexpr float y[]={plaza,128,174,212,241},r[]={9.6f,7.4f,5.1f,3.1f};
   for(int k=0;k<4;k++){
     m.seed=.68f-.09f*k;
     turn(y[k],r[k],y[k+1],r[k]*.88f,STATION_ROOMS,12);
     m.seed=.2f;
     turn(y[k+1]-1.6f,r[k]+1.7f,y[k+1]+.9f,r[k]+1.7f,STATION_SHELL,12);
     turn(y[k+1]+.9f,r[k]+1.7f,y[k+1]+.9f,0,STATION_SHELL,12);
   }
   m.seed=.5f;
   m.beam(v(0,241,0),v(0,279,0),1.7f,STATION_SHELL);
   m.box(v(0,280,0),rgb(3),BEACON);
 }
 void keel(){
   m.seed=.33f;
   turn(-16,41,-24,34,STATION_SHELL,36);
   m.seed=.61f;
   turn(-24,34,-41,34,STATION_ROOMS,36);
   m.seed=.29f;
   turn(-41,34,-49,17,STATION_SHELL,36);
   for(int k=0;k<11;k++)tower(2*PI*(k+.3f*d())/11,28,-41,12+31*d(),6.7f,-1);
   for(int k=0;k<9;k++){
     float y=-49-14.6f*k;
     m.seed=k%3?.34f:.73f;
     turn(y,11,y-14.6f,11,k%3==1?STATION_ROOMS:STATION_SHELL,16);
     m.seed=.19f;
     turn(y-1.4f,14.6f,y+1.4f,14.6f,STATION_SHELL,16);
   }
   for(int k=0;k<4;k++){
     float a=PI*(k+.25f)/2,b=a+.5f*PI;
     for(int j=0;j<8;j++){
       float y=-44-14.6f*j;
       m.seed=.26f;
       m.beam(polar(a,21,y),polar(a,21,y-14.6f),1.6f,STATION_SHELL);
       m.beam(polar(a,21,y),polar(b,21,y),1.1f,STATION_SHELL);
       m.beam(polar(a,21,y),polar(b,21,y-14.6f),.9f,STATION_SHELL);
     }
     m.seed=.07f;
     block(a+.25f*PI,36,-157,46,37,1.5f,STATION_SHELL);
     m.seed=.44f;
     for(int j=0;j<4;j++)block(a+.25f*PI,20+11.f*j,-157,1.1f,39,2.6f,STATION_SHELL);
   }
   for(int k=0;k<6;k++){
     float a=PI*(k+.5f)/3;
     m.seed=k%2?.92f:.64f;
     m.tube(polar(a,19,-134),polar(a,19,-113),5.7f,5.7f,STATION_SHELL,12);
   }
   m.seed=.22f;
   turn(-180,11,-188,18,STATION_SHELL,20);
   turn(-188,18,-197,16,STATION_SHELL,20);
   turn(-197,16,-194,0,STATION_SHELL,20);
   turn(-197.2f,11,-197.2f,8,DRIVE,20);
 }
 void docks(){
   const Mesh ship=lighter();
   constexpr float inner=62,outer=70,half=3.3f;
   for(int k=0;k<48;k++){
     float a=2*PI*k/48,b=2*PI*(k+1)/48;
     m.seed=k/4%3?.37f:.66f;
     band(a,b,outer,dockLevel-half,outer,dockLevel+half,STATION_ROOMS);
     band(a,b,inner,dockLevel+half,inner,dockLevel-half,STATION_SHELL);
     for(int s:{-1,1})band(a,b,inner,dockLevel+half*s,outer,dockLevel+half*s,STATION_SHELL);
   }
   for(int k=0;k<12;k++){
     float a=2*PI*k/12;
     m.seed=.3f;
     if(k%2)for(int s:{-1,1})
       m.beam(polar(a,10,dockLevel+11.f*s),polar(a,inner+1,dockLevel),2.2f,STATION_SHELL);
     m.beam(polar(a,outer-1,dockLevel),polar(a,outer+9,dockLevel),2.7f,STATION_SHELL);
     m.box(polar(a,outer+6,dockLevel+2.2f),rgb(1.5f),WARM);
     if(k%4!=2)place(m,ship,polar(a,outer+29,dockLevel-3),polar(a,1,0),Y,0,.17f);
   }
 }
 void lamps(){
   for(int k=0;k<4;k++)m.box(polar(PI*(2*k+1)/4,rim+1,0),rgb(2.8f),BEACON);
 }
};
inline Mesh station(){
 Anchorage a;
 a.wheel();a.spokes();a.city();a.keel();a.docks();a.lamps();
 return a.m;
}
inline Mesh anchorage(){
 Mesh m;
 Cam pose=stationPose();
 place(m,station(),rgb(0),pose.r,pose.u,0,stationScale/berthScale);
 return m;
}
}
