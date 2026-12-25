#pragma once
#include "dock.h"

namespace cityworks {
constexpr float streetView=1700;
struct Block {
 Mesh& m; avenue::Site site; int toward; V o; float yaw; Dice d; V x,z;
 avenue::Mason hand;
 Block(Mesh& m,int k,int j,U seed):m(m),site(avenue::block(k,j)),toward(k),o(site.centre),yaw(site.yaw),d{seed},
         x(v(cosf(yaw),0,-sinf(yaw))),z(cross(x,Y)),
         hand(m,site,1,k,avenue::REGISTRY,Dice{hash32(seed+8117)},true,false){}
 V at(float a,float b,float c)const{return o+x*a+Y*b+z*c;}
 static U dressed(U mat){
   switch(mat){
   case BASALT:return AVENUE_STONE;
   case BRONZE:return AVENUE_METAL;
   case GLASS:case WALL:case SMOKEGLASS:return AVENUE_ROOM;
   default:return mat;
   }
 }
 void part(float a,float b,float c,float w,float h,float depth,U mat){
   const float saved=m.seed;
   mat=dressed(mat);
   if(avenue::surface(mat))hand.coat(mat);
   m.box(at(a,b,c),v(w,h,depth),mat,yaw);
   m.seed=saved;
 }
 static avenue::Rhythm offices(float pier){
   return {1.1f,.56f,.15f,1.6f,.85f,2,.34f,.41f,pier,AVENUE_STONE,AVENUE_STONE};
 }
 void stack(float a,float base,float c,float w,float depth,float h,float cap){
   constexpr int tiers=3;
   const float saved=m.seed;
   for(int i=0;i<tiers;i++){
     auto o=avenue::Outline::cushion(a,c,w*mix(1.f,cap,(i+.5f)/tiers),depth/w);
     float low=base+h*i/tiers,high=base+h*(i+1)/tiers;
     hand.storeys(o,low,high,offices(0));
     hand.mass(o.inset(-1.6f),high-2.1f,high-.3f,AVENUE_STONE);
     hand.band(o.inset(-1),high-2.6f,high-2.11f,.6f,0,AVENUE_LAMP);
     hand.parapet(o.inset(-1),high,AVENUE_STONE);
   }
   m.seed=saved;
 }
 void crown(float a,float y,float c,float w,float h,U skin){
   int use=w>50?0:(a>0?1:2);
   if(avenue::surface(skin))hand.coat(skin);
   Roundhouse{m,at(a,y,c),x,z,yaw,20}.garden(w,h,skin,use,d);
 }
 void loggia(float x0,float y,float z0,float width,int n,int s){
   float pitch=width/n;
   part(x0,y+9,z0, width,18,8,GLASS);
   part(x0,y-.49f,z0+4*s,width+4,2.4f,15,BASALT);
   part(x0,y+19,z0,width+4,3.8f,16,BRONZE);
   for(int i=0;i<=n;i++){
     float u=x0-width*.5f+i*pitch;
     part(u,y+9,z0+s*4,2.52f,18,6.6f,BASALT);
     part(u,y+8,z0+s*7.52f,.87f,16,1.3f,BRONZE);
     if(i==n)break;
     float r=.5f*pitch;
     for(int j=0;j<12;j++){
       auto edge=[&](int k,float radius){return at(u+r+radius*cosf(PI*k/12),y+11+radius*sinf(PI*k/12),z0+s*7.1f);};
       V a=edge(j,r),b=edge(j+1,r);
       m.beam(a,b,1.49f,BASALT);
       m.beam(edge(j,r-.84f),edge(j+1,r-.84f),.34f,BRONZE);
     }
     if(d()>.6f)part(u+r,y+11.5f,z0+s*5.15f,pitch*.48f,.44f,.56f,STRIPLIGHT);
     part(u+r,y+1.6f,z0+s*10,pitch,.26f,.24f,CLADDING);
     for(int j=0;j<5;j++)part(u+(j+.5f)*pitch/5,y+1.13f,z0+s*10,.17f,1.1f,.19f,INK);
   }
 }
 void pinch(float a,float b,float c,float h,float r,U mat){
   int type=int(fabsf(a)+r)%3;
   mat=mat==CLADDING?U(AVENUE_STONE):mat==WEATHERED?U(AVENUE_METAL):dressed(mat);
   hand.coat(mat);
   Roundhouse{m,at(a,b,c),x,z,yaw,12}.chimney(r,h,mat,type);
 }
 void piers(float h){
   using namespace avenue;
   for(int s:{-1,1})for(int i=-3;i<=3;i++){
     float top=h*(1-.028f*abs(i)),foot=s<0?streetView:0;
     part(i*30,(foot>0?foot:top)*.5f,s*119,18,foot>0?foot:top,22,BASALT);
     if(s>0){part(i*30,top*.5f,s*130,7,top,3,BRONZE);continue;}
     Outline shaft=Outline::block(i*30-9,i*30+9,-130,-108);
     hand.storeys(shaft,foot,top,{1.3f,.5f,.12f,1.5f,.75f,1,.21f,.24f,3.1f,AVENUE_STONE,AVENUE_STONE});
     hand.coat(AVENUE_METAL);
     V front=v(i*30,0,-130),out=v(0,0,-1);
     for(float a:{-2.6f,2.6f})hand.post(front+X*a,out,1.24f,.8f,2.7f,foot,top+4,AVENUE_METAL);
     hand.coat(LOUVRE);
     hand.post(front,out,3.9f,.6f,1.1f,foot,top+1,LOUVRE);
     for(float y=top-9;y>foot;y-=10*hand.g.storey){
       hand.coat(AVENUE_STONE);hand.post(front,out,8.4f,.2f,3.2f,y-1.3f,y,AVENUE_STONE);
       for(float e:{y-1.3f,y})hand.lid(Outline::block(i*30-4.2f,i*30+4.2f,-133.2f,-129.8f),e,AVENUE_STONE);
       hand.coat(AVENUE_LAMP);hand.post(front,out,1.1f,0,1.6f,y-9,y-2.4f,AVENUE_LAMP);
     }
     hand.parapet(shaft,top,AVENUE_STONE);
     hand.garden(shaft,shaft.inset(5),top,6.4f);
   }
 }
 void sideHall(float h){
   using namespace avenue;
   part(toward*116.f,h*.5f,0,24,h,198,LOUVRE);
   for(int i=-4;i<=4;i++)part(129.f*toward,h*.5f,i*21.f,5,h,5.4f,BRONZE);
   float a=-128.f*toward,b=-104.f*toward;
   Outline hall=Outline::block(fminf(a,b),fmaxf(a,b),-99,99);
   part(-116.f*toward,streetView*.5f,0,24,streetView,198,BASALT);
   hand.storeys(hall,streetView,h,offices(3.4f));
   V out=v(-float(toward),0,0);
   float pitch=h/14;
   for(int i=-4;i<=4;i++){
     V q=v(a,0,i*21.f);
     hand.coat(AVENUE_METAL);
     for(float e:{-1.9f,1.9f})hand.post(q+Z*e,out,1.1f,.4f,2.7f,streetView,h+2.6f,AVENUE_METAL);
     hand.coat(LOUVRE);hand.post(q,out,2.8f,.4f,1.3f,streetView,h+1,LOUVRE);
     hand.coat(AVENUE_STONE);
     for(float y=h-31;y>streetView;y-=10*hand.g.storey)hand.post(q,out,5.8f,.2f,3.1f,y,y+1.7f,AVENUE_STONE);
     hand.coat(AVENUE_LAMP);
     for(float y=h-42;y>streetView;y-=20*hand.g.storey)hand.post(q,out,.9f,0,1.6f,y,y+8.4f,AVENUE_LAMP);
   }
   for(int j=1;j<14;j++){
     float y=j*pitch;
     if(y<streetView)continue;
     Outline shelf=Outline::block(fminf(a,a-toward*5.4f),fmaxf(a,a-toward*5.4f),-96,96);
     hand.mass(shelf,y-1.5f,y,AVENUE_STONE);
     hand.band(shelf.inset(.7f),y-1.9f,y-1.51f,.5f,0,AVENUE_LAMP);
     hand.rail(shelf.inset(.2f),y);
     for(int i=-4;i<4;i++){
       float c=(i+.5f)*21;
       V e=v(a-toward*3.8f,0,c);
       hand.planter(e-Z*(5+2*hand.d()),e+Z*(5+2*hand.d()),y,1.6f);
       if(hand.d()<.7f)hand.tree(hand.at(v(a-toward*2.2f,0,c+4*hand.d()-2),y),4.2f+2*hand.d());
       hand.figure(hand.at(v(a-toward*2.6f,0,c+9*(hand.d()-.5f)),y));
     }
   }
   hand.parapet(hall,h,AVENUE_STONE);
   hand.garden(hall.inset(.8f),hall.inset(9),h,6.8f);
 }
 void plinth(float h){
   using namespace avenue;
   m.seed=.21f+.36f*d();
   Plan foot(yaw,137/132.f,.323f,0,24,4);
   foot.loft(m,at(0,-29,0),at(0,streetView,0),132,124,WALL);
   Outline core=Outline::cushion(0,0,121,137/132.f);
   hand.storeys(core,streetView,h-2,offices(0));
   hand.parapet(core.inset(-1),h,AVENUE_STONE);
   hand.clutter(core.inset(18),h,14);
   piers(h);
   sideHall(h);
   for(int j=1;j<14;j++){
     float b=h*j/14;
     part(0,b,124,222,6,13,LOUVRE);
     if(b<streetView)continue;
     Outline walk=Outline::block(-111,111,-124,-109);
     hand.mass(walk,b-4,b-2.6f,AVENUE_STONE);
     hand.walls(walk.inset(1.2f),b-2.6f,b+3.4f,AVENUE_ROOM);
     hand.mass(walk,b+3.4f,b+4.6f,AVENUE_STONE);
     hand.rail(walk.inset(.2f),b+4.6f);
     for(int i=-3;i<3;i++)hand.tree(hand.at(v(i*30+15+5*(hand.d()-.5f),0,-119),b+4.6f),5+2*hand.d());
   }
 }
 void airworks(float y){
   using namespace avenue;
   stack(17,y,-9,82,83,417,.89f);
   for(int k=0;k<8;k++){
     float b=y+k*39.4f;
     float off=-38+k*4.8f,half=80-3.82f*k,c=-65+k*4.1f;
     Outline shell=Outline::block(off-half,off+half,c-48.5f,c+48.5f);
     hand.storeys(shell,b-.5f,b+35,offices(3.6f));
     hand.mass(shell.inset(-4.5f),b+35,b+38.6f,AVENUE_STONE);
     hand.band(shell.inset(-3),b+34.4f,b+34.99f,.7f,0,AVENUE_LAMP);
     hand.mass(shell.inset(-5.4f),b+38.6f,b+39.7f,AVENUE_METAL);
     hand.rail(shell.inset(-4.6f),b+39.7f);
     V out=v(0,0,-1);
     for(int j=-3;j<=3;j++){
       V q=v(off+half*.278f*j,0,c-48.5f);
       hand.coat(AVENUE_STONE);hand.post(q,out,2.7f,0,4.1f,b-1,b+35,AVENUE_STONE);
       hand.coat(AVENUE_METAL);hand.post(q,out,.92f,0,5.2f,b-1,b+35,AVENUE_METAL);
     }
     V side=v(-float(toward),0,0);
     for(int j=-2;j<=2;j++){
       V q=v(off-toward*half,0,c+19.f*j);
       hand.coat(AVENUE_METAL);hand.post(q,side,1.3f,0,3.6f,b-1,b+35,AVENUE_METAL);
     }
   }
   for(int s:{-1,1}){
     float a=s>0?82:-76;
     float c=s>0?-52:52;
     float h=s>0?319:224;
     m.seed=s>0?.36f:.25f;
     crown(a,y,c,43,h,AVENUE_ROOM);
     pinch(a-18,y,c-31,h*.91f,14,CLADDING);
   }
   m.seed=.64f;
   loggia(10,y+317,-82,139,10,-1);
   for(int j=0;j<8;j++){
      float a=-58+19*j;
      part(a,y+370,-83,9,92,19,BASALT);
      part(a,y+365,-93,2.51f,93,3,BRONZE);
      part(a,y+401,-95,1.94f,12,.82f,STRIPLIGHT);
   }
   part(10,y+416,-85,148,5,21,BASALT);
   m.seed=.24f;
   stack(24,y+417,-4,63,61,55,.88f);
   roofPlant(m,at(24,y+472,-4),51,1.07f,yaw,d,0,o.x<0?1:2);
   beaconTower(m,at(24,y+471,39),28,89,d,0);
   for(int k=0;k<4;k++)pinch(-47+k*21,y+417,28,30+d()*52,7,WEATHERED);
 }
 void interchange(float y){
   m.seed=.32f;
   stack(0,y,8,102,98,242,.98f);
   for(int j=0;j<5;j++){
     float a=-91+j*37,span=258+(j==0?44:std::abs(j-3)*-17.f);
     pinch(a,y,-76,span,17,j%2?SMOKEGLASS:CLADDING);
   }
   m.seed=.63f;
   for(int s:{-1,1})for(int j=0;j<5;j++){
      float level=y+j*41.f+24,reach=47+(4-j)*4.f;
      V p=at(s*94,level,-23+j*9.f);
      Quay{m,p,x,z,yaw,s,j,reach}.deck();
   }
   loggia(0,y+201,-91,164,11,-1);
   m.seed=.27f;
   crown(-36,y+242,15,54,143,AVENUE_ROOM);
   stack(47,y+242,0,42,71,101,.93f);
   roofPlant(m,at(47,y+343,2),38,1.51f,yaw,d,0,o.x<0?3:1);
   beaconTower(m,at(47,y+343,52),23,129,d,0);
   for(int j=0;j<4;j++)pinch(80+j*9,y+242,-43,86-j*8,4.2f,CLADDING);
 }
};
inline void terminalBlock(Mesh& m,int k,int j,U seed){
   bool exchange=(j==-2)==(k>0);
   float foot=j==-3?(k<0?2630.f:2490.f):(k<0?2490.f:2570.f);
   Block hall{m,k,j,seed};
   hall.plinth(foot);
   if(exchange)hall.interchange(foot);
   else hall.airworks(foot);
}
}
