#pragma once
#include "trade_kit.h"

namespace trade {
struct Signwright : Kit {
 Board b;
 Signwright(Mesh& mesh,int i,int sd,int slot):Kit(mesh,i,sd,slot+31),b(board(named(i,sd,slot))){}
 void part(float x,float y,float proud,float w,float h,float deep){
   slab(b.at(x,y,proud),b.right*(.5f*w),Y*(.5f*h),b.out*(.5f*deep));
 }
 void face(float x,float y,float w,float h,float proud){
   glow(FACE,b.id);
   m.panel(b.at(x,y,proud),b.right*(.5f*w),Y*(.5f*h),TRADE_GLOW);
 }
 void rim(float w,float h,float wide,float proud,float deep,float x=0,float y=0){
   for(int e:{-1,1}){
     part(x+e*(.5f*w+.5f*wide),y,proud,wide,h+2*wide,deep);
     part(x,y+e*(.5f*h+.5f*wide),proud,w,wide,deep);
   }
 }
 void bolts(float w,float h,float proud){
   ware(TIN,.7f);
   for(int i:{-1,1})for(int j:{-1,1})
     m.tube(b.at(i*.5f*w,j*.5f*h,proud),b.at(i*.5f*w,j*.5f*h,proud+.021f),.023f,.019f,TRADE_WARE,6);
 }
 void tubing(){
   int count=runs(b);
   for(int k=0;k<count;k++){
     Run r=run(b,k);
     float x=r.x;
     auto trace=[&](script::Pen pen,float shift){
       for(int j=0;j<script::perGlyph;j++){
         script::Stroke q=script::stroke(pen,j);
         if(!q.drawn)continue;
         float length=hypotf(q.bx-q.ax,q.by-q.ay);
         int steps=fabsf(q.bend)<.01f?1:3+int(fabsf(q.bend)*2.7f);
         auto on=[&](float t,float proud){V e=script::along(q,t);return b.at(x+(e.x+shift)*r.unit,r.y+e.y*r.unit,proud);};
         float radius=r.unit>.07f?.0247f:.0207f;
         glow(TUBE,b.id);
         if(length<.01f)m.tube(on(0,.057f),on(0,.093f),.031f,.024f,TRADE_GLOW,8);
         else for(int i=0;i<steps;i++)m.tube(on(float(i)/steps,.079f),on(float(i+1)/steps,.079f),radius,radius,TRADE_GLOW,7);
         ware(ENAMELWARE,.1f);
         for(float t:{.09f,.91f})m.tube(on(t,0),on(t,.071f),.013f,.031f,TRADE_WARE,6);
         ware(IRONWORK,.2f);
         m.tube(on(1,.079f),on(1,.004f),radius*1.07f,radius*.71f,TRADE_WARE,6);
         cord(on(1,.011f),on(1,.011f)-Y*(.09f+.13f*d())+b.right*swing(.17f),.03f,.0083f,3);
       }
     };
     if(r.picture>=0)for(int third=0;third<3;third++)trace(script::picture(r.picture,third),0);
     for(script::Word w=r.word;w;w>>=5){
       int letter=int(w&31);
       trace(script::glyph(letter),.5f);
       x+=script::advance(letter)*r.unit;
     }
   }
   ware(IRONWORK,.6f);
   part(-.5f*b.w+.17f,-.5f*b.h-.09f,-.03f,.31f,.16f,.17f);
   cord(b.at(-.5f*b.w+.3f,-.5f*b.h-.07f,.02f),b.at(.31f*b.w,-.5f*b.h+.03f,.03f),.11f,.0117f,7);
 }
 void goosenecks(){
   for(int k=0;k<necks(b);k++){
     V lamp=neck(b,k),root=lamp-b.out*.43f-Y*.29f,knee=root+Y*.43f,crown=lamp-b.out*.09f+Y*.19f;
     ware(IRONWORK,.5f);
     m.tube(root,knee,.017f,.017f,TRADE_WARE,6);
     m.tube(knee,mix(knee,crown,.5f)+Y*.05f,.017f,.017f,TRADE_WARE,6);
     m.tube(mix(knee,crown,.5f)+Y*.05f,crown,.017f,.017f,TRADE_WARE,6);
     V axis=unit(-Y-b.out*.34f);
     m.tube(crown,crown+axis*.05f,.041f,.041f,TRADE_WARE,8);
     ware(ENAMELWARE,.51f);
     turned(crown+axis*.03f,axis,{{.043f,0},{.071f,.04f},{.137f,.13f},{.143f,.15f},{.13f,.147f},{.05f,.05f}},12);
     glow(BULB,b.id);
     turned(crown+axis*.071f,axis,{{.031f,0},{.053f,.05f},{.037f,.087f},{0,.1f}},8,TRADE_GLOW);
   }
 }
 void turned(V o,V axis,std::initializer_list<Knot> knots,int n,U mat=TRADE_WARE){Kit::turned(o,axis,knots.begin(),int(knots.size()),n,mat);}
 void body(){
   switch(b.style){
   case TUBES:
     ware(IRONWORK,.3f);
     part(0,0,-.045f,b.w,b.h,.05f);
     rim(b.w,b.h,.037f,-.02f,.09f);
     for(int k=-1;k<=1;k++)part(k*.37f*b.w,0,-.09f,.05f,b.h+.05f,.05f);
     face(0,0,b.w,b.h,0);
     tubing();
     break;
   case PAINTED:
     ware(TIMBER,.3f);
     part(0,0,-.04f,b.w,b.h,.06f);
     ware(PAINTWORK,.87f);
     rim(b.w,b.h,.061f,-.01f,.1f);
     face(0,0,b.w,b.h,0);
     goosenecks();
     break;
   case BACKLIT:
     ware(TIN,.21f);
     part(0,0,-.12f,b.w+.07f,b.h+.07f,.2f);
     ware(IRONWORK,.7f);
     rim(b.w,b.h,.053f,-.07f,.21f);
     face(0,0,b.w,b.h,0);
     bolts(b.w+.05f,b.h+.05f,.031f);
     break;
   case STACK:{
     float tall=cellTall(b);
     for(int k=0;k<cells;k++){
       float y=.5f*b.h-(k+.5f)*tall,h=tall-.085f,shift=(k%2?.023f:-.017f);
       ware(k%2?IRONWORK:TIN,.2f+.2f*d());
       part(0,y,-.1f+shift,b.w+.05f,h+.05f,.19f);
       rim(b.w,h,.029f,-.03f+shift,.11f,0,y);
       face(0,y,b.w,h,.004f+shift);
     }
     ware(IRONWORK,.4f);
     for(int e:{-1,1})bar(b.at(e*.31f*b.w,.5f*b.h+.13f,-.15f),b.at(e*.31f*b.w,-.5f*b.h-.09f,-.15f),.041f);
     break;}
   case MENU:
     ware(TIMBER,.23f);
     part(0,0,-.03f,b.w,b.h,.04f);
     rim(b.w,b.h,.047f,0,.06f);
     face(0,0,b.w,b.h,0);
     ware(TIN,.3f);
     part(0,.5f*b.h+.13f,.09f,.83f*b.w,.05f,.11f);
     glow(FUSE,b.id);
     m.tube(b.at(-.39f*b.w,.5f*b.h+.09f,.09f),b.at(.39f*b.w,.5f*b.h+.09f,.09f),.017f,.017f,TRADE_GLOW,6);
     break;
   case BANNER:{
     constexpr int rows=9;
     auto drape=[&](float x,int k){
       float y=.5f*b.h-b.h*k/rows;
       return b.at(x,y,.047f*sinf(2.9f*k/rows+2*x)+.023f*sinf(7.f*k/rows+5*x));
     };
     glow(FACE,b.id);
     for(int k=0;k<rows;k++)for(int j=0;j<4;j++){
       float x0=b.w*(.25f*j-.5f),x1=x0+.25f*b.w;
       m.quad(drape(x0,k),drape(x1,k),drape(x1,k+1),drape(x0,k+1),TRADE_GLOW);
     }
     ware(TIMBER,.4f);
     for(int e:{0,rows})m.tube(drape(-.57f*b.w,e),drape(.57f*b.w,e),.021f,.021f,TRADE_WARE,7);
     break;}
   default:break;
   }
 }
 V mast(int end)const{return at(2.15f,s.top-.31f,end*(.5f*s.length-.2f));}
 void post(int end,float high){
   ware(IRONWORK,.4f);
   V foot=mast(end);
   m.tube(foot,v(foot.x,high,foot.z),.043f,.039f,TRADE_WARE,9);
   m.tube(v(foot.x,high,foot.z),v(foot.x,high+.037f,foot.z),.055f,.021f,TRADE_WARE,9);
 }
 void carry(int slot){
   if(slot==1)return;
   if(slot==0){
     float level=s.top+.21f;
     for(int e:{-1,1})post(e,level+.17f);
     ware(IRONWORK,.5f);
     V a=mast(-1),c=mast(1);
     bar(v(a.x,level,a.z),v(c.x,level,c.z),.071f);
     for(int e:{-1,1}){
       V high=b.at(e*.37f*b.w,.39f*b.h,-.13f);
       V low=v(high.x,level,high.z),rail=v(a.x,level,high.z);
       bar(low,high,.059f);
       bar(low,rail,.053f);
       V back=at(-2.15f,s.top-.21f,e*(.5f*s.length-.2f));
       ware(TIN,.3f);
       m.tube(high,back,.0091f,.0091f,TRADE_WARE,4);
       ware(IRONWORK,.5f);
     }
     return;
   }
   int end=slot==2?-1:1;
   V foot=mast(end);
   post(end,b.c.y+.39f*b.h);
   ware(IRONWORK,.5f);
   for(int e:{-1,1}){
     float y=b.c.y+e*.31f*b.h;
     if(b.style==BANNER)y=b.c.y+e*.5f*b.h;
     V hold=b.at(.43f*b.w,0,-.09f),tip=b.at(-.43f*b.w,0,-.09f);
     V a=v(foot.x,y,foot.z);
     hold.y=tip.y=y;
     bar(a,len(a-hold)<len(a-tip)?hold:tip,.037f);
     if(b.style!=BANNER)bar(hold,tip,.031f);
   }
 }
 void build(){
   if(b.style==BARE)return;
   body();
   carry(b.id>>5);
 }
};
}
