#pragma once
#include "carrier_kit.h"

namespace foundry {
constexpr float seamOverlap=1.04f;
static_assert(seamOverlap>1,"A gap between two plates prints a dark line along the travel");
struct Stern:Kit {
 int side;

 void nacelle(){
   V p=driveAxis(side),s=X*float(side);
   m.seed=.2f;
   pipe(p-Z*44,p+Z*39,10.7f,9.9f,SOCKET,48);
   m.tube(p-Z*44.4f,p-Z*44,9.3f,10.7f,PLATE,48);
   constexpr int petals=24,courses=7;
   for(int c=0;c<courses;c++)for(int k=0;k<petals;k++){
     float a=(k+.5f*(c%2))*2*PI/petals;
     if(d()<.09f&&c<5&&(k+c)%2)continue;
     auto at=[&](float q){return s*sinf(q)-Y*cosf(q);};
     float z0=-42.5f+11.4f*c,z1=z0+10.7f,r0=11.27f-.09f*c,r1=r0-.05f,w=PI/petals*seamOverlap,step=.16f*float((k+c)%2);
     r0-=step;r1-=step;
     finish(.18f,.63f);
     U mat=c>4?CARRIER_HOT:d()<.11f?VITREOUS:d()<.16f?FERRIC:PLATE;
     V m0=at(a-w),m1=at(a+w);
     m.quad(p+m0*r0+Z*z0,p+m1*r0+Z*z0,p+m1*r1+Z*z1,p+m0*r1+Z*z1,mat);
     m.quad(p+m0*(r0-.7f)+Z*z0,p+m1*(r0-.7f)+Z*z0,p+m1*r0+Z*z0,p+m0*r0+Z*z0,mat);
     V mid=at(a);
     if((k+c)%3==0){
       m.beam(p+mid*(r0+.3f)+Z*(z0+.8f),p+mid*(r1+.3f)+Z*(z1-3.4f),.44f,CARRIER_STEEL);
       m.box(p+mid*(r0+.31f)+Z*(z1-2.2f),v(.9f,.9f,1.2f),CARRIER_STEEL);
     }
     if((k*5+c*3)%11==0)hatch(p+mid*(r0+.02f)+Z*(z0+5),1.5f,2.4f,mid,-Z,VITREOUS);
   }
   for(int c=0;c<=courses;c++){
     float z=-43+11.4f*c,r=11.45f-.08f*c;
     m.seed=.44f;
     m.tube(p+Z*(z-.42f),p+Z*(z+.42f),r,r,c>5?CARRIER_HOT:CARRIER_STEEL,56);
     m.tube(p+Z*(z-.2f),p+Z*(z+.2f),r+.34f,r+.34f,c%3==1?CARRIER_SAFETY:PLATE,56);
     for(int k=0;k<12;k++){
       float a=(k+.5f)*PI/6;
       V u=s*sinf(a)-Y*cosf(a),q=p+u*(r+.42f)+Z*z;
       m.beam(q-Z*.9f,q+Z*.9f,.54f,CARRIER_STEEL);
       stud(q-Z*1.05f,q-Z*.85f,.17f,CARRIER_CHROME);
     }
   }
 }
 void nozzle(){
   V p=driveAxis(side),s=X*float(side);
   auto at=[&](float q){return s*sinf(q)-Y*cosf(q);};
   m.seed=.5f;
   m.tube(p+Z*38,p+Z*50,9.9f,7.3f,SOCKET,40);
   constexpr int leaves=22;
   for(int k=0;k<leaves;k++){
     float a=k*2*PI/leaves,w=PI/leaves*seamOverlap;
     finish(.3f,.7f);
     float lift=k%2?.17f:0;
     auto leaf=[&](float z,float r){return std::array<V,2>{p+at(a-w)*(r+lift)+Z*z,p+at(a+w)*(r+lift)+Z*z};};
     auto one=leaf(40,10.05f),two=leaf(50.5f,8.5f),three=leaf(60,9.25f),lip=leaf(60.4f,8.8f);
     m.quad(one[0],one[1],two[1],two[0],CARRIER_HOT);
     m.quad(two[0],two[1],three[1],three[0],CARRIER_HOT);
     m.quad(three[0],three[1],lip[1],lip[0],CARRIER_HOT);
     m.quad(lip[0],lip[1],p+at(a+w)*7.6f+Z*50.5f,p+at(a-w)*7.6f+Z*50.5f,CARRIER_HOT);
     V rib=at(a);
     m.beam(p+rib*(10.25f+lift)+Z*41,p+rib*(8.7f+lift)+Z*50.4f,.33f,CARRIER_STEEL);
     m.beam(p+rib*(8.7f+lift)+Z*50.6f,p+rib*(9.4f+lift)+Z*58.6f,.29f,CARRIER_HOT);
     if(k%2==0){
       ram(p+rib*11.1f+Z*38.6f,p+rib*(9.3f+lift)+Z*49.8f,.27f,.53f);
       m.box(p+rib*(8.9f+lift)+Z*50.4f,v(.8f,.8f,.7f),CARRIER_CHROME);
     }
     if(k%4==1)hose(p+rib*11.2f+Z*37,p+at(a+.21f)*9.8f+Z*46,.7f,.13f);
   }
   m.seed=.5f;
   m.tube(p+Z*52,p+Z*53,6.62f,6.62f,KEEL_ARC,40);
   for(int k=0;k<18;k++){
     float a=k*PI/9;
     V u=at(a),t=at(a+.21f);
     m.beam(p+u*2.1f+Z*55,p+t*7.2f+Z*54,.42f,CARRIER_HOT);
   }
   m.tube(p+Z*53,p+Z*58.5f,2.2f,.5f,CARRIER_HOT,24);
 }
 void skid(){
   V s=X*float(side),a=driveAxis(side)-s*7.7f-Y*9;
   for(int j=-4;j<=4;j++){
     V c=a+Z*(j*9.23f);
     finish(.36f,.66f);
     m.box(c-Y*.2f,v(3.9f,3.3f,8.3f),j%3?PLATE:VITREOUS);
     m.box(c+Z*4.6f,v(3.1f,2.7f,1.1f),CARRIER_RUBBER);
     for(int k=0;k<3;k++)m.box(c+Z*(4.35f+.27f*k),v(3.5f,3.f,.12f),CARRIER_STEEL);
     hatch(c+v(0,.1f,-4.17f),1.9f,1.5f,-Z,Y);
     if(j%2)fins(c-Y*2.36f,3.4f,.95f,6.2f,13,.3f+.07f*(j+4));
     else{
       hatch(c-Y*1.86f+Z*1.2f,2.1f,3.1f,-Y,-Z,FERRIC);
       m.box(c-Y*2.13f-Z*2.2f,v(2.1f,.5f,1.3f),CARRIER_STEEL);
       m.box(c-Y*2.41f-Z*2.2f,v(1.62f,.12f,.82f),j<-1?KEEL_LAMP:KEEL_ARC);
       for(int k=-1;k<=1;k++)m.beam(c+v(.52f*k,-2.5f,-2.9f),c+v(.52f*k,-2.5f,-1.5f),.07f,SOCKET);
     }
     m.seed=.42f;
     m.beam(c+s*1.8f-Y*.9f,c+s*6.6f+Y*.8f,.78f,FERRIC);
     ram(c+s*1.9f+Z*1.4f,c+s*5.8f+Y*1.9f+Z*1.4f,.26f);
     hose(c+s*1.9f-Y*.6f-Z*2,c+s*6.1f+Y*.6f-Z*2.6f,1.1f,.14f);
     plaque(c+v(0,-1.21f,-4.18f),X,Y,.09f,j+60,4);
   }
   m.beam(a+Z*43,a-s*1+Y*1+Z*57,1.9f,PLATE);
 }
 void core(){
   V p=driveAxis(side),s=X*float(side);
   m.seed=.2f;
   pipe(p-Z*44,p+Z*39,10.9f,10.2f,PLATE,32);
   m.tube(p-Z*44.4f,p-Z*44,9.3f,10.9f,PLATE,32);
   m.tube(p+Z*38,p+Z*52,10.2f,7.6f,CARRIER_HOT,28);
   m.tube(p+Z*49,p+Z*60,7.78f,9.1f,CARRIER_HOT,32);
   m.tube(p+Z*60,p+Z*60.6f,6.22f,7.f,KEEL_ARC,32);
   m.beam(p-s*7.7f-Y*9-Z*46,p-s*7.7f-Y*9+Z*45,3.6f,PLATE);
 }
};
}
