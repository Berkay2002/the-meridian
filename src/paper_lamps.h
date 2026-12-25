#pragma once
#include "trade_kit.h"

namespace trade {
struct Lampmaker : Kit {
 using Kit::Kit;
 void skin(const Lantern& a,int id){
   bool counter=(id>>5)<2;
   int rows=counter?8:12,n=counter?12:16;
   V side2=cross(a.axis,a.across);
   auto spoke=[&](int i){float q=2*PI*i/n;return a.across*cosf(q)+side2*sinf(q);};
   auto radius=[&](float q){return a.r*profile(a.form,q);};
   auto normal=[&](V out,float q){
     float grade=(radius(fminf(1,q+.05f))-radius(fmaxf(0,q-.05f)))/(.1f*a.h);
     return unit(out-a.axis*fminf(2.3f,fmaxf(-2.3f,grade)));
   };
   glow(SKIN,id);
   for(int k=0;k<rows;k++)for(int i=0;i<n;i++){
     float q=.03f+.94f*k/rows,w=.03f+.94f*(k+1)/rows;
     V p=spoke(i),o=spoke(i+1),b=a.down(q*a.h),c=a.down(w*a.h);
     m.smoothTri(b+p*radius(q),b+o*radius(q),c+o*radius(w),TRADE_GLOW,normal(p,q),normal(o,q),normal(o,w));
     m.smoothTri(c+o*radius(w),c+p*radius(w),b+p*radius(q),TRADE_GLOW,normal(o,w),normal(p,w),normal(p,q));
   }
   ware(IRONWORK,.13f);
   for(int e=0;e<2;e++){
     float q=e?.985f:.015f,r=radius(e?.97f:.03f)+.017f;
     V o=a.down(q*a.h);
     m.tube(o-a.axis*.026f,o+a.axis*.026f,r,r,TRADE_WARE,n);
   }
   for(int i=0;i<4;i++){
     V p=spoke(i*n/4);
     V last=a.down(.03f*a.h)+p*(radius(.03f)+.007f);
     for(int k=1;k<=4;k++){
       float q=.03f+.235f*k;
       V next=a.down(q*a.h)+p*(radius(q)+.011f);
       m.beam(last,next,.0171f,TRADE_WARE);
       last=next;
     }
   }
   m.tube(a.top-a.axis*.14f,a.top,.0081f,.0081f,TRADE_WARE,4);
   if((id>>5)==2||(id>>5)==3)m.tube(a.down(a.h),a.down(.81f),.0081f,.0081f,TRADE_WARE,4);
   if(a.tassel<=0)return;
   V o=a.down(a.h+.02f);
   ware(SILK,rnd(a.key+7));
   m.tube(o,o+a.axis*(.26f*a.tassel),.0083f,.0083f,TRADE_WARE,4);
   m.tube(o+a.axis*(.23f*a.tassel),o+a.axis*(.37f*a.tassel),.026f,.019f,TRADE_WARE,7);
   m.tube(o+a.axis*(.36f*a.tassel),o+a.axis*a.tassel,.017f,.031f,TRADE_WARE,7);
 }
 void hang(float seconds){
   for(int k=0;k<perStall;k++){
     int id=k*32+2*index+(side>0);
     Lantern a=lantern(id,seconds);
     if(a.hung)skin(a,id);
   }
 }
 void fittings(){
   ware(IRONWORK,.2f);
   for(int e:{-1,1}){
     V hook=at(2.78f,s.top-.63f,e*(.5f*s.length-.2f));
     bar(hook,hook+Y*.11f,.041f);
     bar(hook+Y*.03f,at(2.15f,s.top-.6f,e*(.5f*s.length-.2f)),.037f);
   }
   if(hasTower(index,side)){
     V head=at(2.9f,s.top+1.6f,.42f*s.length),foot=at(2.9f,.02f,.42f*s.length);
     m.tube(foot,head+Y*.11f,.051f,.037f,TRADE_WARE,9);
     for(float y:{.03f,1.1f,2.3f})m.tube(foot+Y*y,foot+Y*(y+.07f),.071f,.071f,TRADE_WARE,9);
     V tip=at(4.01f,s.top+1.6f,.42f*s.length);
     bar(head,tip+(tip-head)*.09f,.057f);
     bar(head-Y*.51f,mix(head,tip,.57f),.039f);
     m.tube(tip+Y*.03f,tip-Y*.05f,.027f,.027f,TRADE_WARE,7);
   }
   V rail=counterLamp(s,side);
   float half=.5f*(s.length-.45f);
   ware(TIN,.17f);
   for(int e:{-1,1}){
     V lean=X*(.093f*e)-Y*.031f,thick=Y*.007f;
     slab(rail+Y*.057f+lean*.5f,lean*.5f,thick,Z*half);
   }
   ware(IRONWORK,.4f);
   for(int e:{-1,1})bar(rail+v(0,.07f,e*half),at(2.15f,s.top-.79f,e*(.5f*s.length-.2f)),.031f);
   int lengths=int(roundf(2*half/1.47f));
   for(int k=0;k<lengths;k++){
     float a=-half+2*half*k/lengths+.07f,b=-half+2*half*(k+1)/lengths-.07f;
     glow(FUSE,2*index+(side>0));
     m.tube(rail+Z*a,rail+Z*b,.0231f,.0231f,TRADE_GLOW,8);
     ware(IRONWORK,.6f);
     for(float z:{a,b})m.box(rail+v(0,.013f,z),v(.061f,.083f,.05f),TRADE_WARE);
   }
 }
};
}
