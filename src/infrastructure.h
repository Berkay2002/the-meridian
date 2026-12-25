#pragma once
#include "architecture.h"
#include "mill.h"
#include "pumphouse.h"
#include "trading.h"
#include "shopfront.h"
#include "shop_signs.h"
#include "paper_lamps.h"
#include "stall_roofs.h"
#include "crossings.h"
void bazaar(Mesh& m,bool fixed=true,float time=0){
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Stand stall=stand(i,side);
   stalls::Roofing roofing(m,i,side);
   bool canopy=!roofing.a.rigid();
   V s=X*float(side),p=stall.p;
   m.seed=stall.finish;
   float length=stall.length,top=stall.top;
   traders::Booth booth{m,stall,side,i};
   if(!fixed){
     if(side==1&&i==10)booth.grille(time);
     if(canopy)roofing.cloth(time);
     trade::Lampmaker(m,i,side,41).hang(time);
     continue;
   }
   m.box(p+Y*.1f,v(5,.2f,length),INK);
   m.box(p+s*2.1f+Y*(top*.47f),v(.25f,top*.89f,length),INK);
   for(int j:{-1,1}){
     V q=p+Z*(j*(length*.5f-.2f));
     for(int k:{-1,1})m.beam(q+s*(2.15f*k),q+s*(2.15f*k)+Y*(top-.22f),.14f,BRASS);
     m.beam(q+s*2+Y*top,q-s*3.35f+Y*(top-.8f),.135f,ALLOY);
   }
   if(!canopy){
     auto roof=[&](float x,float z){return p+s*x+Y*(top-.245f+.148f*x)+Z*z;};
     for(int k:{-1,1}){
       V c=roof(.52f,k*length*.23f);
       booth.refrigeration(c,k);
     }
   }
   if(traders::teaBell(i,side))booth.bell();
   if(traders::weighedHere(i,side,3))booth.standScale(traders::worktop(stall,side,3));
   trade::Shopfitter(m,i,side).build();
   trade::Lampmaker(m,i,side,41).fittings();
   for(int slot=0;slot<trade::slots;slot++)trade::Signwright(m,i,side,slot).build();
   roofing.build();
 }
}
inline void regulators(Mesh& m,float time,bool fixed){
 for(int side:{-1,1}){
   bool left=side<0;
   V hub=fanHub(side);
   V face=fanAxis(side),ax=cross(Y,face);
   auto q=[&](float x,float y,float z){return hub+ax*x+Y*y+face*z;};
   mill::Mill turbine{m,hub,ax,face,side};
   V crank=pumpControl(time,side);
   m.seed=left?.26f:.68f;
   if(fixed){
     for(int s:{-1,1}){
       V b=q(s*3.4f,0,-1.34f);
       m.drum(b-Y*5.7f,11.63f,.41f,.41f,ALLOY,12);
       for(int j=0;j<6;j++){
         V flange=b+Y*(1.9f*j-5.38f);
         m.drum(flange,.19f,.56f,.56f,BRASS,12);
         m.drum(flange+Y*.19f,.07f,.57f,.57f,INK,12);
       }
       m.beam(b,q(0,0,-1.34f),.84f,INK);
       m.beam(b+Y*4,q(0,0,-1.34f),.39f,ALLOY);
       m.beam(b-Y*4,q(0,0,-1.34f),.48f,ALLOY);
       m.beam(b-Y*5.27f,b+v(side*13,-5.27f,0),.7f,INK);
       m.beam(b+Y*5.7f,b+v(side*13,5.7f,0),.7f,INK);
     }
     turbine.casework();
     pumping::millSupport(m,side);
     for(int j:{-1,1}){
       V a=q(j*3.2f,3.2f,-1.31f);
       m.beam(a,a+v(side*13,1.37f,0),1.21f,ALLOY);
       m.beam(a,a+v(side*13,6,0),.57f,BRASS);
       for(int k=0;k<8;k++){
         V b=q(j*(3.46f+.12f*k),-4.39f,-1.35f);
         m.beam(b,b+Y*4.68f,.102f,k%2?BRASS:INK);
       }
     }
     V b=q(0,5.22f,1.56f);
     m.drum(b,3.1f,.76f,.76f,INK,16);
     for(int j=0;j<12;j++)m.drum(b+Y*(.25f*j),.097f,.91f,.92f,j==3?RED:ALLOY,16);
     m.beam(b+Y*3,b+v(side*17,4,0),.97f,ALLOY);
     continue;
   }
   turbine.rotor(crank.x,int(crank.y));
 }
}
void relief(Mesh& m){
 regulators(m,0,true);
 bazaar(m);
 pumping::mezzanine(m);
 for(int i=0;i<9;i++){
   float z=-2450+267.f*i;
   crossing(m,1353,z,14+18*rnd(i),i);
   if(i%3)crossing(m,1598,z+117,23,i+1);
 }
 for(int i=0;i<8;i++){
   V p=v(0,1255-131*i,-361+32*i);
   crossing(m,betweenLanes(p.y),p.z-78,20,i+2);
   crossing(m,betweenLanes(p.y-41),124+35*i,12,0);
 }
 interchangeSigns(m);
 for(int i=0;i<13;i++){
   V a=v(0,23+11*rnd(i+445),-195+21.f*i);
   if(i%3==0&&fabsf(a.z)>32&&fabsf(a.z+132)>18)crossing(m,a.y+12,a.z,7,0);
   if(hasLights(i))for(int row=0;row<2;row++)pumping::festoons(m,i,row);
 }
 for(int i=0;i<28;i++){
   int s=i%2?1:-1;V a=v(s*14.f,0,-184.f+7*i);
   m.seed=rnd(i+343);
   if(i%4==0){
     m.box(a+Y*2,v(.5f,4,.55f),ALLOY);
     float key=m.seed;
     m.seed=trade::code(trade::FUSE,0);
     m.box(a+Y*4,v(1.91f,.4f,1.91f),TRADE_GLOW);
     m.seed=key;
     for(int e:{-1,1}){
       for(int k=-1;k<=1;k++){
         m.box(a+v(.96f*k,4,.96f*e),v(.073f,.46f,.073f),INK);
         if(!k)m.box(a+v(.96f*e,4,0),v(.073f,.46f,.073f),INK);
       }
       m.box(a+v(0,3.79f,.96f*e),v(1.99f,.057f,.091f),INK);
       m.box(a+v(.96f*e,3.79f,0),v(.091f,.057f,1.99f),INK);
     }
     m.box(a+Y*4.4f,v(2.24f,.38f,2.24f),INK);
   }else{
     float d=1.5f+2*rnd(i);m.box(a+Y*(d*.5f),v(3,d,4),i%3?INK:BRASS);
     for(int k=0;k<6;k++)m.box(a+Z*(k*.63f-1.6f)+Y*(d*.5f),v(3.2f,d+.2f,.14f),ALLOY);
   }
 }
}

