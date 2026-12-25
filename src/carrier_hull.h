#pragma once
#include "carrier_kit.h"

namespace foundry {
struct Station {float z,halfBeam,crown,depth;};
constexpr Station ribs[]={
 {-392, 6,5.1f,1.8f},{-384,13,5.7f,4.7f},{-344,21,6,9.3f},
 {-309,26,6,11.9f},{-239,31.5f,6,12.5f},{-163,28,5,11},
 {-127,27,6,11.9f},{26,29.3f,7,12.6f},{81,29.3f,7,12.6f},
 {166,26,6,11.8f},{295,22,6,11.8f},{335,21,5,11.5f},
 {371,16,5.2f,11.9f},{406,8,2,7.1f}};
constexpr int ribCount=sizeof(ribs)/sizeof(*ribs);

inline float square(float f){return copysignf(powf(fabsf(f),.56f),f);}
inline Station section(float z){
 int i=1;
 while(i<ribCount-1&&z>ribs[i].z)i++;
 const auto& a=ribs[i-1];const auto& b=ribs[i];
 float s=(z-a.z)/(b.z-a.z);
 return {z,mix(a.halfBeam,b.halfBeam,s),mix(a.crown,b.crown,s),mix(a.depth,b.depth,s)};
}
inline V waterline(const Station& a,float j,float lift=0){
 float t=PI*(j+.5f)/12.f;
 V p=v(square(cosf(t))*a.halfBeam,a.crown+a.depth*square(sinf(t)),a.z);
 return lift==0?p:p+unit(v(cosf(t)/a.halfBeam,sinf(t)/a.depth,0))*lift;
}
inline float bottom(float x,float z){
 Station a=section(z);
 float c=powf(fminf(1,fabsf(x)/a.halfBeam),1/.56f);
 return a.crown-a.depth*powf(sqrtf(fmaxf(0,1-c*c)),.56f);
}

struct Hull:Kit {
 void plating(){
   for(int i=1;i<ribCount;++i){
     int parts=1+int((ribs[i].z-ribs[i-1].z)/13);
     for(int k=0;k<parts;k++){
       Station a=section(mix(ribs[i-1].z,ribs[i].z,float(k)/parts)),b=section(mix(ribs[i-1].z,ribs[i].z,float(k+1)/parts));
       for(int j=0;j<24;++j){
         m.seed=.31f+.34f*rnd(i*77+j+k*419);
         m.quad(waterline(a,j),waterline(b,j),waterline(b,j+1),waterline(a,j+1),PLATE);
       }
     }
   }
   for(int j=0;j<24;j++){
     m.tri(waterline(ribs[0],j),waterline(ribs[0],j+1),v(0,ribs[0].crown,ribs[0].z),SOCKET);
     const auto& b=ribs[ribCount-1];
     m.tri(v(0,b.crown,b.z),waterline(b,j+1),waterline(b,j),PLATE);
   }
 }
 void patch(float z,float length,float j,float turn,float lift,U mat){
   constexpr int across=3;
   Station a=section(z),b=section(z+length);
   auto at=[&](const Station& s,int k,float h){return waterline(s,j+turn*k/across,h);};
   for(int k=0;k<across;k++){
     m.quad(at(a,k,lift),at(b,k,lift),at(b,k+1,lift),at(a,k+1,lift),mat);
     m.quad(at(a,k,0),at(a,k,lift),at(a,k+1,lift),at(a,k+1,0),mat);
     m.quad(at(b,k,lift),at(b,k,0),at(b,k+1,0),at(b,k+1,lift),mat);
   }
   for(int k:{0,across})m.quad(at(a,k,0),at(b,k,0),at(b,k,lift),at(a,k,lift),mat);
 }
 void hoop(float z,float from,float turn,float deep,float wide,U mat){
   int parts=int(turn/.5f+.5f);
   Station a=section(z-wide*.5f),b=section(z+wide*.5f);
   for(int k=0;k<parts;k++){
     float j=from+turn*k/parts,q=from+turn*(k+1)/parts;
     m.quad(waterline(a,j,deep),waterline(b,j,deep),waterline(b,q,deep),waterline(a,q,deep),mat);
     m.quad(waterline(a,j),waterline(a,j,deep),waterline(a,q,deep),waterline(a,q),mat);
     m.quad(waterline(b,j,deep),waterline(b,j),waterline(b,q),waterline(b,q,deep),mat);
     if(k%2==0){
       V rivet=mix(waterline(a,j,deep*.5f),waterline(a,q,deep*.5f),.5f);
       stud(rivet,rivet-Z*.09f,.12f,CARRIER_STEEL);
     }
   }
 }
 void cladding(){
   for(float z=-386;z<398;z+=8.1f+3.4f*d()){
     if(z>296&&z<340)continue;
     for(int side:{-1,1})for(int k=0;k<3;k++){
       if(d()<.23f)continue;
       float turn=.8f+1.3f*d(),j=17.5f+side*(.9f+2.7f*k+1.1f*d())-(side<0?turn:0);
       finish(.11f,.87f);
       patch(z+3*d(),3.1f+5.3f*d(),j,turn,.09f+.17f*d(),d()<.15f?VITREOUS:d()<.17f?FERRIC:d()<.12f?RADIATOR:PLATE);
     }
   }
   for(float z=-380;z<-296;z+=7){
     finish(.31f,.58f);
     hoop(z,12.6f,9.8f,.97f,.9f,int(fabsf(z))%3==0?FERRIC:PLATE);
   }
   for(float z=-292;z<296;z+=24.5f){
     finish(.28f,.51f);
     hoop(z,12.4f,2.9f,.54f,1.2f,PLATE);
     hoop(z,19.7f,2.9f,.54f,1.2f,PLATE);
   }
 }
 void stem(){
   for(int side:{-1,1}){
     V s=X*(float)side;
     V nose=s*3+Y*4-Z*392,chin=s*11-Y*11-Z*301;
     auto at=[&](float t){return mix(nose,chin,t);};
     constexpr int parts=12;
     for(int j=0;j<parts;j++){
       V a=at((j+.04f)/parts),b=at((j+.96f)/parts);
       finish(.34f,.72f);
       m.beam(a,b,3.8f,j%5==2?VITREOUS:j%5==4?FERRIC:PLATE);
       V out=-Y*1.95f;
       m.seed=.4f;
       V heel=mix(a,b,.22f)+out,toe=mix(a,b,.71f)+out;
       m.beam(heel+Y*.2f,toe+Y*.2f,1.5f,CARRIER_STEEL);
       m.beam(heel-Y*.5f,toe-Y*.5f,1.05f,CARRIER_RUBBER);
       V joint=at(float(j+1)/parts);
       m.beam(joint-s*2.21f,joint+s*2.21f,1.21f,CARRIER_STEEL);
       for(int k:{-1,1})bulk(joint+s*(2.3f*k)-Y*.3f);
       if(j%2)bulkhead(joint-Y*.6f-Z*.5f,-Y,.36f);
       V foot=a+s*1.9f,head=foot+s*(1.3f+.4f*j)+Z*3.4f+Y*(1.9f+j*.22f);
       if(j<10){
         m.beam(foot,head,.91f,PLATE);
         ram(foot+Z*1.7f-Y*.4f,head+Z*1.2f-Y*.9f,.24f);
       }
     }
     for(int k=0;k<2;k++){
       V deck=s*(13+2.f*k)+Y*(10.3f+k*2.4f)-Z*(370.f-k*2);
       m.box(deck,v(16,3.3f,23),SOCKET);
       m.seed=.61f;
       m.box(deck+Y*1.54f,v(17,.56f,24),VITREOUS);
       for(int j=-7;j<=7;j++){
         V p=deck+s*(j*.92f)-Z*11.54f;
         m.box(p,v(.63f,.78f,.1f),rnd(j+17*k)>.29f?CARRIER_BULB:PLATE);
         m.box(p-Y*.52f-Z*.09f,v(.71f,.09f,.3f),CARRIER_STEEL);
       }
     }
     sponson(side);
     claw(side);
   }
 }
 void bays(){
   for(int row=0;row<11;row++)for(int side:{-1,1})for(int lane=0;lane<2;lane++){
     float z=-376.5f+7*row,x=side*(8.3f+.35f*row+4.7f*lane);
     bool lettered=lane&&side<0&&row<4,gripped=lane&&row>4&&row<8;
     if(fabsf(x)>.82f*section(z).halfBeam||lettered||gripped)continue;
     V c=v(x,bottom(x,z)-.35f,z+.4f);
     int code=int(41*d());
     finish(.33f,.71f);
     switch(code%4){
       case 0:
         m.box(c,v(3.7f,1.7f,4.4f),PLATE);
         louvre(c+v(0,-.05f,-2.23f),3.1f,1.2f,5,-Z,Y);
         hatch(c-Y*.86f,2.4f,2.9f,-Y,-Z,VITREOUS);
         break;
       case 1:
         m.box(c+Y*.3f,v(3.9f,1.5f,4.7f),VITREOUS);
         for(int k=0;k<3;k++){
           V p=c+v(-1.2f+1.2f*k,-.4f,0);
           m.tube(p-Z*2.1f,p+Z*1.9f,.51f,.51f,CARRIER_STEEL,12);
           m.tube(p-Z*2.5f,p-Z*2.1f,.38f,.38f,k==1?CARRIER_SAFETY:CARRIER_CHROME,12);
         }
         break;
       case 2:
         hatch(c-Y*.12f,3.2f,4.1f,-Y,-Z,PLATE);
         m.box(c+v(0,-.3f,-2.7f),v(3.4f,.9f,.6f),CARRIER_STEEL);
         word(c+v(-1.2f,-.55f,-3.03f),X,Y,.09f,code,4);
         break;
       default:
         fins(c-Y*.35f,3.4f,1.2f,4.3f,10,.24f);
     }
     if(lane==0&&row%2)hose(c+v(1.7f*side,-.3f,1),c+v(4.4f*side,.1f,2.6f),.62f,.1f);
   }
   for(int row=0;row<2;row++)for(int side:{-1,1}){
     V lamp=bowLamp(row,side);
     m.seed=.5f;
     m.box(lamp+Y*.36f,v(3.4f,.44f,1.2f),CARRIER_STEEL);
     for(int k=-1;k<=1;k++){
       V p=lamp+X*(1.05f*k);
       m.box(p+Y*.08f,v(.86f,.14f,.86f),CARRIER_BULB);
       for(int e:{-1,1})m.box(p+X*(.47f*e)-Y*.05f,v(.07f,.34f,1.f),CARRIER_STEEL);
       m.beam(p-Y*.16f-X*.45f,p-Y*.16f+X*.45f,.05f,SOCKET);
     }
     for(int e:{-1,1})m.beam(lamp+X*(1.4f*e)+Y*.5f,v(lamp.x+1.4f*e,bottom(lamp.x+1.4f*e,lamp.z+1.1f)+.2f,lamp.z+1.1f),.27f,CARRIER_SAFETY);
   }
 }
 void bulk(V p){
   for(int k=0;k<6;k++){
     float a=k*PI/3;
     V c=p+v(0,.31f*sinf(a),.31f*cosf(a));
     stud(c-X*.09f,c+X*.09f,.085f,CARRIER_CHROME);
   }
 }
 void sponson(int side){
   V s=X*(float)side,o=s*21+Y*9-Z*358;
   m.seed=.33f;
   m.box(o+Z*3,v(4.5f,7.9f,24),PLATE);
   m.box(o-Z*9.6f,v(3.6f,6.9f,1.4f),SOCKET);
   for(int k=0;k<4;k++){
     m.seed=.42f+.07f*k;
     m.box(o+Z*(-7.1f+6.3f*k),v(4.9f,8.3f,.8f),VITREOUS);
   }
   m.tube(o-Z*10,o-Z*13.7f,3.21f,3.42f,CARRIER_HOT,32);
   m.tube(o-Z*13.6f,o-Z*13.75f,2.94f,2.94f,SOCKET,32);
   for(int k=0;k<12;k++){
     float a=k*PI/6;
     V r=v(cosf(a),sinf(a),0);
     m.beam(o+r*.7f-Z*13.9f,o+r*3.1f-Z*13.9f,.2f,CARRIER_STEEL);
   }
   m.tube(o-Z*13.6f,o-Z*14.6f,.81f,.24f,CARRIER_SAFETY,16);
   for(int k:{-1,1})ram(o+Y*(3.1f*k)-Z*9,o+Y*(3.5f*k)-Z*13.1f,.23f);
   V under=o-Y*4.02f;
   hatch(under-Z*3,2.9f,4.2f,-Y,-Z);
   hatch(under+Z*4,2.9f,4.2f,-Y,-Z,VITREOUS);
   m.box(o+s*2.42f+Y*2.9f-Z*7.6f,v(.41f,.62f,1.32f),CARRIER_STEEL);
   m.seed=side<0?.05f:.45f;
   m.box(o+s*2.71f+Y*2.9f-Z*7.6f,v(.32f,.41f,.94f),CARRIER_SIGNAL);
   m.beam(o-s*2-Y*2,o-s*9-Y*4,1.4f,PLATE);
   m.beam(o-s*2-Y*2+Z*12,o-s*8-Y*4+Z*12,1.4f,PLATE);
 }
 void claw(int side){
   V s=X*(float)side;
   V hub=s*15.4f-Y*4.4f-Z*331;
   m.seed=.38f;
   m.box(hub+Y*1.7f,v(5.2f,2.2f,6.8f),PLATE);
   for(int k:{-1,1})m.box(hub+X*(1.5f*k)-Y*.2f,v(.55f,2.9f,3.1f),CARRIER_STEEL);
   m.tube(hub-X*2.1f-Y*.7f,hub+X*2.1f-Y*.7f,.74f,.74f,CARRIER_CHROME,14);
   V wrist=hub-Y*2.7f+Z*9.6f;
   V collar=mix(hub-Y*.2f,wrist+Y*.6f,.81f);
   m.seed=.63f;
   dented(hub-Y*.2f,collar,1.3f,1.7f,.08f,PLATE,5);
   for(int k=0;k<3;k++)m.box(mix(hub-Y*.2f,collar,.26f+.27f*k)-Y*.62f,v(1.96f,1.52f,.36f),CARRIER_STEEL);
   m.seed=.8f;
   dented(collar,wrist+Y*.6f,1.3f,1.7f,.08f,CARRIER_SAFETY,2);
   ram(hub+Y*.7f+Z*3,wrist+Y*.35f-Z*1.4f,.33f,.61f);
   for(int j=-1;j<=1;j++){
     V a=wrist+X*(.92f*j),b=a+v(.71f*j,-.77f,3.1f),c=b+v(-.16f*j,-1.03f,1.9f);
     m.beam(a,b,.71f,CARRIER_STEEL);
     m.beam(b,c,.52f,CARRIER_STEEL);
     m.beam(c,c+v(-.31f*j,.15f,1.1f),.31f,CARRIER_CHROME);
     m.tube(b-X*.5f,b+X*.5f,.41f,.41f,FERRIC,10);
   }
   hose(hub+X*1.9f,wrist+X*.8f,.92f,.1f);
   hose(hub-X*1.9f,wrist-X*.8f,.74f,.1f);
 }
 void bridge(){
   m.seed=.52f;
   m.box(v(0,20,147),v(36,12,76),PLATE);
   m.box(v(0,27,132),v(32,3,33),SOCKET);
   m.box(v(0,29,132),v(33,1.7f,35),VITREOUS);
 }
 void name(){
   constexpr float wide=.64f,tall=.81f,left=-14.9f;
   m.seed=.12f;
   for(int j=0;j<4;j++){
     U glyph=wayfinding::letter((7*j+3)%16);
     float z=-374.1f+7*j;
     for(int y=0;y<6;y++)for(int x=0;x<5;x++){
       if(!((glyph>>((5-y)*5+4-x))&1))continue;
       auto at=[&](float a,float b){
         float px=left+wide*(x+a),pz=z-tall*(y+b);
         return v(px,bottom(px,pz)-.34f,pz);
       };
       m.quad(at(0,0),at(.97f,0),at(.97f,.97f),at(0,.97f),CARRIER_MARK);
     }
   }
 }
};
}
