#pragma once
#include "mesh.h"

namespace departures {
inline void parapet(Mesh& m,int side,V edge,U id){
 V u=X*float(side);float prior=m.seed;
 auto a=[&](float x,float h,float z){return edge+u*x+Y*h+Z*z;};
 auto part=[&](float x,float h,float z,float w,float y,float l,U mat){
   m.box(a(x,h,z),v(w,y,l),mat);
 };
 Dice d{hash32(id^0xad1f6b23u)};
 m.seed=.17f+.47f*d();
 bool front=side>0&&fabsf(edge.z+2761)<2;
 bool machinery=d()<.47f;
 bool close=fabsf(edge.z+2641.f)<408;
 part(.03f,-.41f,0,.92f,.85f,117.26f,BASALT);
 part(-.32f,-.936f,0,.37f,.219f,117.1f,BRONZE);
 part(-.5f,-1.25f,0,.55f,.49f,117.01f,LOUVRE);
 part(.51f,.116f,0,.46f,.336f,116.91f,WEATHERED);
 part(.91f,.037f,0,.55f,.09f,116.89f,INK);
 for(int k=-6;k<=6;k++){
   float z=8.96f*k;
   m.seed=.27f+.39f*d();
   part(3.43f,.034f,z,4.38f,.085f,8.85f,CLADDING);
   part(3.39f,.104f,z+4.3f,4.19f,.067f,.165f,WEATHERED);
   if(close)for(int j=0;j<20;j++)
       part(.91f,.103f,z-4.1f+j*.421f,.462f,.064f,.113f,WEATHERED);
   bool landing=front&&z>0&&z<54;
   if(!landing){
     for(float y:{.71f,1.32f})
       part(.37f,y,z,.105f,.097f,9.01f,y>1?BRONZE:WEATHERED);
     for(int j=-2;j<=2;j++){
       float dz=z+j*2.24f;
       part(.37f,.741f,dz,.139f,1.247f,.134f,WEATHERED);
       if(close){
         part(.37f,.317f,dz,.224f,.23f,.244f,BRONZE);
         part(.24f,.383f,dz,.078f,.070f,.078f,INK);
       }
     }
   }
   if((k+9)%3==0){
     part(-.78f,-1.21f,z,.78f,.81f,2.4f,INK);
     part(-1.155f,-1.12f,z,.122f,.157f,1.36f,STRIPLIGHT);
   }
   if(k%2==0){
     part(2.17f,.103f,z,1.05f,.058f,1.37f,GRATING);
     part(2.17f,.14f,z,1.01f,.048f,.09f,BRONZE);
   }
 }
 for(int pass=0;pass<2;pass++){
   float x=4.75f-pass*.83f,y=.62f,r=pass?.249f:.362f;
   float z0=-54+16*d(),z1=54-13*d();
   m.tube(a(x,y,z0),a(x,y,z1),r,r,pass?BRONZE:WEATHERED,10);
   for(float z:{z0,z1}){
     float sign=z<0?-1.f:1.f;
     V walk=a(x,y,z);
     for(int j=1;j<=6;j++){
       float theta=j*PI/12;
       V next=a(x+1.23f*(1-cosf(theta)),y,z+sign*1.23f*sinf(theta));
       m.tube(walk,next,r,r,WEATHERED,10);
       walk=next;
     }
     m.tube(walk,walk+u*24,r,r,WEATHERED,10);
   }
   for(float z=z0+1.53f;z<z1;z+=7.7f){
     m.tube(a(x,y,z),a(x,y,z+.23f),r+.064f,r+.064f,pass?INK:BRONZE,10);
     part(x,.254f,z+.115f,.76f,.508f,.33f,INK);
   }
 }
 if(machinery||front){
   float center=-28+8*d();
   for(int k=-1;k<=1;k++){
     float z=center+k*5.2f;
     part(4.41f,1.14f,z,3.8f,2.28f,4.89f,LOUVRE);
     part(4.21f,2.27f,z,4.1f,.27f,5.1f,WEATHERED);
     m.drum(a(4.26f,2.37f,z),.19f,1.69f,1.69f,INK,16);
     m.drum(a(4.26f,2.56f,z),.215f,1.5f,1.41f,GRATING,16);
     for(int s:{-1,1})part(2.48f,1.21f,z+s*1.89f,.22f,2.34f,.27f,BRONZE);
     for(int s=-4;s<=4;s++)part(2.43f,1.245f+.166f*s,z,.17f,.075f,3.5f,WEATHERED);
   }
 }else{
   float centre=(d()-.5f)*61;
   part(10,4.11f,centre,14.57f,8.22f,18.1f,BASALT);
   part(2.76f,4.36f,centre,1.22f,4.6f,16.9f,SMOKEGLASS);
   part(2.32f,6.61f,centre,1.6f,.421f,18.58f,BRONZE);
   part(2.04f,6.348f,centre,.14f,.177f,16.66f,STRIPLIGHT);
   for(int j=-5;j<=5;j++)part(2.07f,4.25f,centre+1.61f*j,.47f,4.63f,.19f,WEATHERED);
   part(6.39f,8.23f,centre,8.47f,.36f,19.1f,WEATHERED);
   m.seed=.41f;
   part(5.62f,8.7f,centre+.56f,5.26f,.644f,13.8f,GRATING);
 }
 m.seed=prior;
}
}
