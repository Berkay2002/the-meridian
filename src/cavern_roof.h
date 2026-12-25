#pragma once
#include "cavern_floor.h"
#include "cavern_opening.h"

namespace cavern {
struct Vault : Mason{
 static constexpr float span=72,third=span/3,rowZ=-46.5f,slabTop=lid+13,mainDeep=11;
 enum Fit{WAFFLE,RAFT,TANKS,DUCTS,PLANT,FAN,TORN,HATCH,FITS};
 Vault(Mesh& mesh):Mason{mesh,60119,1}{}
 static float rim(float x,float z){return fmaxf(fabsf(x)-patchX,fmaxf(patchLow-z,z-patchHigh));}
 float hang(float x,float z){
   float wave=.5f+.27f*swell(1.7f*x+190,1.6f*z-70)+.2f*sinf(.021f*x+.013f*z);
   float low=mix(mix(-104.f,-150.f,sat(wave)),mix(-95.f,-101.f,sat(wave)),ease(80,5,viewGap(x,z)));
   low=mix(-88.f,low,ease(4,130,rim(x,z)));
   return mix(-122.f,low,ease(25,110,wellGap(x,z)));
 }
 static float bayX(int i){return span*i;}
 static float bayZ(int j){return rowZ+span*j;}
 static bool overStreet(int i,int j){return i==0&&(j==0||j==1);}
 static bool overView(int i,int j){
   for(int s:{-1,0,1})for(int t:{-1,0,1})if(viewGap(bayX(i)+.5f*span*s,bayZ(j)+.5f*span*t)<8)return true;
   return false;
 }
 float soffit(int i,int j){return fminf(-88,fmaxf(4*floorf(.25f*hang(bayX(i),bayZ(j))),overView(i,j)?-108.f:-1e4f));}
 static float reachOf(float x,float z){return viewGap(x,z)<span?-125.f:-260.f;}
 static bool freeAt(V p,float r){
   return routeGap(p.x,p.z)>r+9&&ventGap(p.x,p.z)>r+3&&wellGap(p.x,p.z)>r+54&&pierGap(p.x,p.z)>r+4&&rim(p.x,p.z)>r+14;
 }
 void trough(const Frame& f,V c,V size,int skin,float lo,float hi){
   cut(skin,lo,hi);
   V o=f.at(c.x,c.y,c.z),x=f.x*(.5f*size.x),y=f.y*(.5f*size.y),z=f.z*(.5f*size.z);
   m.panel(o+x,y,z,CAVERN_MASS);m.panel(o-x,z,y,CAVERN_MASS);m.panel(o-y,x,z,CAVERN_MASS);
 }
 void joist(V a,V b,float tall,float wide,int skin,float tone){
   V run=b-a;float length=len(run);
   Frame f=level((a+b)*.5f,atan2f(run.x,run.z)).tilted(X,-atan2f(run.y,hypotf(run.x,run.z)));
   trough(f,v(0,-.5f*tall,0),v(.34f*wide,tall,length),skin,tone-.1f,tone+.1f);
   trough(f,v(0,-tall,0),v(wide,.1f*tall+.3f,length),skin,tone,tone+.2f);
 }
 void mainBeam(V a,V b,int grade,bool stone){
   if(wellGap(a.x,a.z)<40||wellGap(b.x,b.z)<40||rim(a.x,a.z)<6||rim(b.x,b.z)<6)return;
   V c=(a+b)*.5f,run=unit(b-a),side=v(run.z,0,-run.x);
   if(routeGap(c.x,c.z)<44||ventGap(c.x,c.z)<30)return;
   float tone=some(.25f,.6f),length=len(b-a),yaw=atan2f(run.x,run.z);
   if(viewGap(c.x,c.z)>span&&chance(.045f)){
     V tip=mix(a,b,some(.35f,.6f)),low=tip-Y*some(9,26);
     joist(a,low,mainDeep-1,4.6f,stone?STONE:STEEL,tone);
     for(int k=0;k<4;k++){V p=low+side*some(-2,2)-Y*some(1,9);strut(p,p+run*some(2,8)-Y*some(1,6),.5f);}
     trail(low-Y*9,some(14,60),.3f);
     return;
   }
   if(!stone&&grade>1&&chance(.34f)){
     constexpr int panels=6;
     for(float y:{-1.f,-mainDeep})strut(a+Y*y,b+Y*y,y<-2?2.6f:1.6f,.2f,.7f);
     for(int k=0;k<=panels;k++){
       V p=mix(a,b,float(k)/panels),q=mix(a,b,fminf(1,(k+1.f)/panels));
       strut(p-Y,p-Y*mainDeep,1.1f);
       if(k<panels&&!chance(.07f))strut(k%2?p-Y:p-Y*mainDeep,k%2?q-Y*mainDeep:q-Y,1.2f);
     }
   }else{
     joist(a,b,mainDeep,stone?5.6f:4.4f,stone?STONE:STEEL,tone);
     if(grade>1)for(int k=0;k<6;k++)
       slabOn(level(mix(a,b,(k+.5f)/6)-Y*(.5f*mainDeep),yaw),rgb(0),v(stone?4.6f:3.8f,mainDeep-.8f,stone?2.2f:1.3f),stone?STONE:STEEL,tone-.1f,tone+.1f);
   }
   if(grade>1&&chance(.5f)){float s=chance(.5f)?1.f:-1.f,y=some(3,8);conduit(a+side*(2.9f*s)-Y*y,b+side*(2.9f*s)-Y*y,some(.5f,1),length/5,6);}
 }
 void node(V p,int grade){
   if(wellGap(p.x,p.z)<44||rim(p.x,p.z)<10||routeGap(p.x,p.z)<14||ventGap(p.x,p.z)<8)return;
   Frame f=level(p);
   slabOn(f,v(0,-.5f*mainDeep-.6f,0),v(8,mainDeep+1.2f,8),STONE,.2f,.6f);
   if(grade<2)return;
   slabOn(f,v(0,-mainDeep-1.8f,0),v(10.5f,1.5f,10.5f),STEEL,.3f,.7f);
   if(reachOf(p.x,p.z)>-200)return;
   float pick=d();
   if(pick<.2f){
     float h=some(9,31);
     column(f.at(0,-mainDeep-2,0),f.at(0,-mainDeep-2-h,0),2.7f,2.3f,STONE,8,.1f,.5f);
     slabOn(f,v(0,-mainDeep-2-h,0),v(7,1.4f,7),STEEL);
     for(int k=0;k<4;k++){V q=f.at(some(-2,2),-mainDeep-2-h,some(-2,2));strut(q,q-Y*some(2,8)+X*some(-2,2),.42f);}
   }else if(pick<.32f)trail(f.at(3,-mainDeep-2,3),some(30,90),some(.2f,.36f));
 }
 void walkway(const Frame& f,float x,float y,float from,float to){
   constexpr float pitch=9;
   int posts=int((to-from)/pitch);
   for(int i=0;i<=posts;i++){
     float z=from+pitch*i;
     for(int s:{-1,1}){strut(f.at(x+1.3f*s,0,z),f.at(x+1.3f*s,y,z),.3f);}
     if(i==posts||chance(.1f))continue;
     slabOn(f,v(x,y-.2f,z+.5f*pitch),v(2.7f,.4f,pitch-.2f),STEEL);
     for(int s:{-1,1})strut(f.at(x+1.3f*s,y+1.4f,z),f.at(x+1.3f*s,y+1.4f,z+pitch),.24f);
   }
 }
 void tanks(const Frame& f,float room){
   float r=fminf(6.6f,.4f*room);
   for(int k=-1;k<=1;k++){
     float x=18.5f*k+4,y=-r-1.6f,half=some(17,24);
     if(!freeAt(f.at(x,0,0),half))continue;
     bool lost=chance(.14f);
     for(float z:{-.62f,0.f,.62f}){
       V c=f.at(x,y,z*half);
       if(!lost)column(c-f.z*.7f,c+f.z*.7f,1.07f*r,1.07f*r,STEEL,14,.1f,.4f);
       for(int s:{-1,1})strut(f.at(x+s*r,0,z*half),f.at(x+s*r,lost?some(-2,-9):y,z*half),.8f);
       slabOn(f,v(x,-.7f,z*half),v(2.6f*r,1.4f,2),STEEL);
     }
     if(lost){trail(f.at(x,-2,5),some(.3f,.9f)*room,.3f);continue;}
     column(f.at(x,y,-half),f.at(x,y,half),r,r,k?STEEL:STONE,14);
     for(int s:{-1,1}){column(f.at(x,y,s*half),f.at(x,y,s*(half+.42f*r)),r,.62f*r,STEEL,14,.2f,.7f);slabOn(f,v(x,y-r-.3f,s*.3f*half),v(1.6f,1.6f,1.6f),STEEL);}
     conduit(f.at(x,y-r,.3f*half),f.at(x,y-r-1.5f,.3f*half),.7f,9,6);
   }
   if(freeAt(f.o,30)){conduit(f.at(-22,-2*r-3,7),f.at(28,-2*r-3,7),.8f,9,6);walkway(f,-26,-fminf(9,room),-31,31);}
 }
 void ducts(const Frame& f,float room){
   float h=fminf(7,.6f*room);
   for(int k:{0,1}){
     float x=k?11.f:-13.f,w=k?8.f:12.f,y=-1.4f-.5f*h;
     int skin=chance(.7f)?STEEL:STONE;
     for(int i=0;i<6;i++){
       float z=-30+12.f*i;
       if(!freeAt(f.at(x,0,z),7)||chance(.06f))continue;
       bool hangs=chance(.07f);
       Frame g=f.moved(x,y-(hangs?.35f*h:0),z);
       if(hangs)g=g.tilted(X,some(.1f,.22f));
       slabOn(g,rgb(0),v(w,h,11.8f),skin,.3f,.6f);slabOn(g,v(0,0,-5.6f),v(w+1.3f,h+1.3f,.8f),STEEL,.4f,.8f);
       for(int s:{-1,1})strut(g.at(s*(.5f*w+.5f),.5f*h+2,-5.6f),g.at(s*(.5f*w+.5f),-.5f*h,-5.6f),.45f);
       if(k==0&&chance(.22f)){slabOn(g,v(0,-.5f*h-1,0),v(.6f*w,2,6),STEEL);slabOn(g,v(0,-.5f*h-2.1f,0),v(.5f*w,.3f,5),HOLLOW,0,.3f);for(int q=-1;q<=1;q++)slabOn(g,v(1.7f*q,-.5f*h-2.3f,0),v(.3f,.5f,5),STEEL);}
     }
   }
   for(int k=0;k<4;k++){float x=20+3.1f*k,r=k==1?1.3f:.8f;if(freeAt(f.at(x,0,0),4))conduit(f.at(x,-2-r,-36),f.at(x,-2-r,36),r,12,7);}
   for(int k=0;k<3;k++)if(freeAt(f.o,30))slabOn(f,v(24.6f,-1,-24+24.f*k),v(13,1,1.6f),STEEL);
 }
 void plant(const Frame& f,float room){
   float y=0;
   for(int k=0;k<4;k++){
     V c=v(k%2?14.f:-14.f,0,k<2?-15.f:15.f)+v(some(-4,4),0,some(-4,4)),size=v(some(12,22),fminf(room-3,some(8,19)),some(12,20));
     if(chance(.25f)||!freeAt(f.at(c.x,0,c.z),14))continue;
     m.seed=keyed(d.choose(SKINS),d());
     block(f,c-Y*(.5f*size.y+1.5f),size,CAVERN_WALL);
     slabOn(f,c-Y*.8f,v(size.x+2.4f,1.6f,size.z+2.4f),STONE);slabOn(f,c-Y*(size.y+1.9f),v(size.x+3.4f,.8f,size.z+3.4f),STEEL);
     for(int s:{-1,1})for(int t:{-1,1})strut(f.at(c.x+.5f*s*(size.x+.6f),-1,c.z+.5f*t*(size.z+.6f)),f.at(c.x+.5f*s*(size.x+.6f),-size.y-1.5f,c.z+.5f*t*(size.z+.6f)),1.1f);
     strut(f.at(c.x-.5f*size.x-1.5f,-size.y-.2f,c.z+.5f*size.z+1.5f),f.at(c.x+.5f*size.x+1.5f,-size.y-.2f,c.z+.5f*size.z+1.5f),.26f);
     if(chance(.4f))conduit(f.at(c.x+.3f*size.x,-1,c.z-.5f*size.z-1),f.at(c.x+.3f*size.x,-size.y-1,c.z-.5f*size.z-1),.8f,6,6);
     if(chance(.3f))glowAt(f.at(c.x+.5f*size.x+.8f,-size.y+.8f,c.z+.5f*size.z+.8f),.8f,chance(.7f)?WARNING:BULB);
     if(chance(.4f))trail(f.at(c.x,-size.y-2,c.z),fminf(room-size.y,some(8,50)),.2f);
     y=fminf(y,-size.y);
   }
   if(y<0&&freeAt(f.o,22))walkway(f,0,.6f*y,-27,27);
 }
 void raft(const Frame& f,float room){
   if(!freeAt(f.o,32))return;
   float w=some(48,58),z=some(42,56),y=0,deep=fminf(1,room/24);
   for(int k=0;k<3;k++){
     float h=(k==0?5.f:k==1?4.f:3.f)*deep;
     slabOn(f,v(0,y-.5f*h,0),v(w,h,z),STONE,.3f,.6f);
     if(k<2)for(int s:{-1,1}){slabOn(f,v(s*.5f*w,y-.5f*h,0),v(1.4f,h+.7f,z*.2f),STEEL);slabOn(f,v(0,y-.5f*h,s*.5f*z),v(w*.2f,h+.7f,1.4f),STEEL);}
     y-=h;w-=some(11,15);z-=some(10,14);
   }
   for(int i=0;i<3;i++)for(int j=0;j<3;j++){
     if(chance(.15f))continue;
     V c=f.at((i-1)*.4f*w,y,(j-1)*.4f*z);
     float h=fminf(.4f*room,some(2,13)),r=some(1.5f,2.2f);
     column(c,c-Y*h,r,r,STONE,8,.2f,.7f);
     if(chance(.6f))for(int k=0;k<2;k++)strut(c-Y*h+X*some(-1,1),c-Y*(h+some(1,5))+X*some(-2,2)+Z*some(-1,1),.36f);
   }
 }
 void fan(const Frame& f,float room){
   if(!freeAt(f.o,27))return;
   constexpr int n=24;
   float h=fminf(8,.6f*room);
   column(f.o,f.at(0,-h,0),21.5f,21.5f,STEEL,n,.2f,.6f);
   column(f.at(0,-h,0),f.at(0,-h-.2f,0),20,20,HOLLOW,n,0,.3f);
   auto at=[&](float a,float r,float y){return f.at(cosf(a)*r,y,sinf(a)*r);};
   for(int i=0;i<n;i++)strut(at(2*PI*i/n,22,-h),at(2*PI*(i+1)/n,22,-h),2.4f,.3f,.8f);
   int blades=7;
   for(int i=0;i<blades;i++){
     if(chance(.16f))continue;
     float a=2*PI*i/blades+.2f;
     slabOn(level(at(a,11.5f,-h-1.1f),PI/2-a).tilted(Z,.42f),rgb(0),v(5.4f,.5f,15.5f),STEEL,.2f,.7f);
   }
   column(f.at(0,-h+.5f,0),f.at(0,-h-3.4f,0),4.2f,3.2f,STEEL,12);
   for(int s:{0,1})strut(at(.6f+s*PI/2,22,-h-2.6f),at(.6f+s*PI/2+PI,22,-h-2.6f),1.3f);
 }
 void hatchway(const Frame& f,float room){
   if(!freeAt(f.o,16))return;
   slabOn(f,v(0,-.4f,0),v(15,1,15),HOLLOW,0,.3f);
   for(int s:{-1,1}){
     slabOn(f,v(8.6f*s,-1.6f,0),v(2.4f,3.6f,19.6f),STONE,.3f,.7f);slabOn(f,v(0,-1.6f,8.6f*s),v(14.8f,3.6f,2.4f),STONE,.3f,.7f);
     Frame leaf=f.moved(7.4f*s,-2.2f,0).tilted(Z,s*some(.05f,.5f));
     float fall=fminf(7.2f,.6f*room);
     slabOn(leaf,v(0,-.5f*fall,0),v(.7f,fall,14),STEEL,.2f,.6f);
     for(float z:{-5.f,0.f,5.f})slabOn(leaf,v(-.6f*s,-.5f*fall,z),v(.7f,fall-.6f,.8f),STEEL);
   }
   if(room<60){strut(f.at(0,-1,0),f.at(0,-room+3,0),.4f);slabOn(f,v(0,-room+3,0),v(3,2,3),STEEL);return;}
   float down=some(21,62);
   mast(f.at(0,-down,0),down,5.5f,int(down/10),.5f);
   slabOn(f,v(0,-down,0),v(9,.8f,9),STEEL);
   for(int s:{-1,1}){strut(f.at(4.4f*s,-down+2,-4.4f),f.at(4.4f*s,-down+2,4.4f),.26f);strut(f.at(-4.4f,-down+2,4.4f*s),f.at(4.4f,-down+2,4.4f*s),.26f);}
   if(chance(.4f))glowAt(f.at(3.6f,-down-.8f,3.6f),.9f,WARNING);
   for(int k=0;k<2;k++)trail(f.at(some(-4,4),-down,some(-4,4)),some(10,50),.24f);
 }
 void tear(const Frame& f,float room,unsigned lost){
   for(int k=0;k<9;k++)if(lost>>k&1){
     V c=v(third*(k%3-1),0,third*(k/3-1));
     if(!freeAt(f.at(c.x,0,c.z),8))continue;
     for(int i=0;i<9;i++){
       float a=some(0,2*PI);V p=f.at(c.x+10.5f*sat(1.3f*cosf(a)+.5f)*2-10.5f,1,c.z+10.5f*sat(1.3f*sinf(a)+.5f)*2-10.5f),q=p-Y*some(1,7)+v(some(-3,3),0,some(-3,3));
       strut(p,q,.4f);if(chance(.4f))strut(q,q-Y*some(1,5),.32f);
     }
     if(chance(.7f)){
       float drop=fminf(.7f*room,some(6,26));
       Frame g=f.moved(c.x+some(-4,4),-drop,c.z+some(-4,4)).tilted(X,some(-.9f,.9f)).tilted(Z,some(-.6f,.6f));
       slabOn(g,rgb(0),v(some(9,17),1.8f,some(8,15)),STONE,.2f,.6f);
       for(int s:{-1,1})rope(f.at(c.x+6*s,1,c.z),g.at(4.f*s,.9f,0),some(.3f,2),.24f,3);
       if(chance(.5f))trail(g.at(3,0,3),fminf(room-drop,some(8,40)),.2f);
     }else strut(f.at(c.x-11,-2,c.z),f.at(c.x+some(0,6),-fminf(.6f*room,some(6,17)),c.z+some(-3,3)),1.7f);
   }
 }
 void beams(const Frame& f,int grade,unsigned lost,bool waffle){
   float tone=some(.25f,.6f);
   for(int s:{-1,1}){
     joist(f.at(12.f*s,1,-36),f.at(12.f*s,1,36),6,2.8f,STEEL,tone);
     if(grade>0)joist(f.at(-36,1,12.f*s),f.at(36,1,12.f*s),5,2.2f,STEEL,tone);
   }
   if(grade<2)return;
   Frame cross{f.o,f.z,f.y,-f.x};
   for(float x:{-28.f,-20.f,-4.f,4.f,20.f,28.f}){
     int column=x<-12?0:x<12?1:2;
     for(int j=0;j<3;j++){
       if(lost>>(3*j+column)&1)continue;
       trough(f,v(x,-.8f,third*(j-1)),v(1.1f,2.8f,third),STEEL,tone-.2f,tone+.1f);
       if(waffle)trough(cross,v(x,-.8f,third*(j-1)),v(1.1f,2.8f,third),STEEL,tone-.2f,tone+.1f);
     }
   }
 }
 void bay(int i,int j){
   float x=bayX(i),z=bayZ(j),out=hypotf(x+60,z-180);
   if(hypotf(x,z-200)-.7f*span>shore||overStreet(i,j)||wellGap(x,z)<-.6f*span)return;
   int grade=out<540?2:out<1150?1:0;
   float low=soffit(i,j),room=low-6-reachOf(x,z);
   Dice ward{hash32(U(i/3+400)*7919u+U(j/3+400)*104729u+U(i%3<0)*31u)};
   int usual=ward.choose(FITS),kind=chance(.5f)?usual:chance(.3f)?WAFFLE:d.choose(FITS);
   bool along=ward()<.5f,edge=wellGap(x,z)<.75f*span;
   Frame f=level(v(x,low,z),along?0:PI/2);
   if(!freeAt(f.o,20))kind=WAFFLE;
   unsigned lost=0;
   if(kind==TORN)lost=d.choose(2)?0x1Bu<<d.choose(2):0x92u>>d.choose(2);
   int stone=chance(.55f)?STONE:chance(.7f)?STEEL:ROCK;
   float tone=some(.3f,.6f);
   auto skirt=[&](V c,float half,float from,float to){for(V out:{X,-X,Z,-Z})m.panel(v(c.x,.5f*(from+to),c.z)+out*half,cross(Y,out)*half,Y*(.5f*(to-from)),CAVERN_MASS);};
   if(grade==0&&!edge){cut(stone,tone-.1f,tone+.1f);m.panel(v(x,low,z),X*(.5f*span),Z*(.5f*span),CAVERN_MASS);skirt(v(x,0,z),.5f*span,low,slabTop);}
   else for(int k=0;k<9;k++){
     V c=f.at(third*(k%3-1),0,third*(k/3-1));
     if(lost>>k&1||wellGap(c.x,c.z)<14)continue;
     float up=grade>1&&chance(.3f)?1.7f:0;
     cut(stone,tone-.1f,tone+.1f);
     m.panel(v(c.x,low+up,c.z),X*(.5f*third),Z*(.5f*third),CAVERN_MASS);
     skirt(c,.5f*third,low+up,edge||kind==TORN||k%2?slabTop:low+4);
   }
   if(edge||routeGap(x,z)<40||ventGap(x,z)<0)return;
   beams(f,grade,lost,kind==WAFFLE);
   Frame hung=f.moved(0,-5.4f,0);
   if(grade==0)return;
   if(grade==1){
     if(kind==WAFFLE||kind==TORN||!freeAt(f.o,30))return;
     if(kind==TANKS)for(int k=-1;k<=1;k++)column(hung.at(18.f*k,-7,-21),hung.at(18.f*k,-7,21),6.4f,6.4f,STEEL,8);
     else if(kind==DUCTS)for(int k:{-1,1})slabOn(hung,v(13.f*k,-4,0),v(10,7,span),STEEL);
     else for(int k=0;k<3;k++){V s=v(some(12,30),some(7,24),some(12,30));slabOn(hung,v(some(-18,18),-.5f*s.y,some(-18,18)),s,chance(.5f)?STEEL:STONE);}
     return;
   }
   switch(kind){
   case RAFT:raft(f,room);break;
   case TANKS:tanks(hung,room);break;
   case DUCTS:ducts(hung,room);break;
   case PLANT:plant(hung,room);break;
   case FAN:fan(hung,room);break;
   case TORN:tear(f,room,lost);break;
   case HATCH:hatchway(hung,room);break;
   default:break;
   }
   for(int k=0;k<2;k++){V p=f.at(12.f*(chance(.5f)?1:-1),-5,some(-30,30));if(chance(.5f)&&freeAt(p,4))trail(p,fminf(room,some(8,58)),some(.16f,.32f));}
   if(chance(.2f)&&freeAt(f.o,16))glowAt(f.at(12,-6,some(-30,30)),.9f,chance(.6f)?WARNING:BULB);
 }
 void frame(){
   constexpr int n=20;
   auto corner=[&](int i,int j){return v(bayX(i)-.5f*span,0,bayZ(j)-.5f*span);};
   for(int i=-n;i<=n;i++)for(int j=-n;j<=n;j++){
     V p=corner(i,j);
     float out=hypotf(p.x+60,p.z-180);
     if(out>1150)continue;
     int grade=out<540?2:1;
     float here=soffit(i,j),left=soffit(i-1,j),back=soffit(i,j-1);
     auto lay=[&](V a,V b,float y,bool stone){a.y=b.y=y;mainBeam(a,b,grade,stone);};
     lay(p,corner(i+1,j),fminf(here,back)+1,true);
     lay(p,corner(i,j+1),fminf(here,left)+1.6f,false);
     p.y=fminf(fminf(here,left),fminf(back,soffit(i-1,j-1)))+1;
     node(p,grade);
   }
 }
 void trunks(){
   constexpr int n=8;
   for(int line=-n;line<=n;line++)for(int along:{0,1}){
     if(!chance(along?.5f:.34f))continue;
     int from=-n+d.choose(8),to=n-d.choose(8),count=2+d.choose(2);
     float r=some(1.5f,2.9f),drop=mainDeep+3+(along?0.f:6.f);
     auto at=[&](int k){
       int i=along?line:k,j=along?k:line;
       V p=v(bayX(i)-.5f*span,0,bayZ(j)-.5f*span);
       p.y=fminf(fminf(soffit(i,j),soffit(i-1,j)),fminf(soffit(i,j-1),soffit(i-1,j-1)))-drop;
       return p;
     };
     V side=along?X:Z;
     bool joined=false;
     for(int k=from;k<to;k++){
       V a=at(k),b=at(k+1),c=(a+b)*.5f;
       bool clear=freeAt(a,1)&&freeAt(b,1)&&freeAt(c,1)&&routeGap(c.x,c.z)>42&&!chance(.05f);
       if(viewGap(c.x,c.z)<span)clear&=fminf(a.y,b.y)-r>-125;
       if(clear!=joined)for(int q=0;q<count;q++){V p=(clear?a:joined?a:b)+side*((q-.5f*(count-1))*2.7f*r);column(p-Y*r,p+Y*(drop+4),r,r,STEEL,10);}
       joined=clear;
       if(!clear)continue;
       for(int q=0;q<count;q++){V o=side*((q-.5f*(count-1))*2.7f*r);conduit(a+o,b+o,r,24,9);}
       for(float t:{.02f,.5f}){
         V p=mix(a,b,t);
         slabOn(level(p-Y*(r+.5f)),rgb(0),(along?v(2.7f*r*count+2,1,2):v(2,1,2.7f*r*count+2)),STEEL);
         for(int s:{-1,1})strut(p+side*(s*(1.35f*r*count+.6f))-Y*r,p+side*(s*(1.35f*r*count+.6f))+Y*(drop-3),.6f);
       }
     }
   }
 }
 void radials(){
   constexpr int n=24,panels=72;
   V c=skylight();
   for(int k=0;k<panels;k++){
     float a=2*PI*(k+.5f)/panels;
     Frame f=level(v(c.x+cosf(a)*266,-139,c.z+sinf(a)*266),PI/2-a);
     joist(f.at(0,0,-11),f.at(0,0,12),k%3==1?6.f:3.4f,k%3==1?3.2f:1.9f,k%3==1?STEEL:STONE,.4f);
     if(k%3!=1)for(float z:{-5.f,4.f})slabOn(f,v(k%3?-2.6f:2.6f,-.8f,z),v(17,1.6f,1.5f),STEEL,.3f,.6f);
     if(k%9==3)slabOn(f,v(9,-1,0),v(11,2.6f,8),HOLLOW,0,.3f);
   }
   for(int k=0;k<n;k++){
     float a=2*PI*(k+.5f)/n;
     V way=v(cosf(a),0,sinf(a)),p=v(c.x,-127,c.z)+way*262,q=v(c.x,-122,c.z)+way*some(306,338);
     if(pierGap(q.x,q.z)<4)continue;
     q.y=fminf(-122,hang(q.x,q.z)-4);
     joist(p,q,14,4.6f,k%2?STEEL:STONE,.4f);
     slabOn(level(q,atan2f(way.x,way.z)),v(0,-8,0),v(9,18,8),STONE,.3f,.6f);
   }
 }
 void plate(){
   for(int i=-37;i<=37;i++)for(int j=-34;j<=40;j++)bay(i,j);
   for(int s:{-1,1})slabOn(level(rgb(0)),v(31.6f*s,-84.2f,rowZ+.5f*span),v(8.8f,8,2*span),STONE,.3f,.6f);
   for(float end:{patchLow-2.4f,patchHigh+2.4f})slabOn(level(rgb(0)),v(0,-84.2f,end),v(2*patchX,8,4.4f),STONE,.3f,.6f);
 }
 void lining(){
   constexpr int n=96;
   constexpr float cell=2*shore/n;
   auto sheet=[&](auto self,float x,float z,float half)->void{
     bool over=fabsf(x)-half<patchX&&z+half>patchLow&&z-half<patchHigh;
     bool within=fabsf(x)+half<=patchX&&z-half>=patchLow&&z+half<=patchHigh;
     if(within)return;
     if(over&&half>.6f){for(int k=0;k<4;k++)self(self,x+(k%2?.5f:-.5f)*half,z+(k/2?.5f:-.5f)*half,.5f*half);return;}
     float edge=fmaxf(fabsf(x)-patchX,fmaxf(patchLow-z,z-patchHigh))-half;
     auto lay=[&](float y){m.quad(v(x-half,y,z-half),v(x+half,y,z-half),v(x+half,y,z+half),v(x-half,y,z+half),CAVERN_MASS);};
     if(edge<74)lay(liningY);
     if(edge>20)lay(foundations-1);
   };
   m.seed=keyed(HOLLOW,.1f);
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     float x=-shore+(i+.5f)*cell,z=200-shore+(j+.5f)*cell;
     if(hypotf(x,z-200)<shore)sheet(sheet,x,z,.5f*cell);
   }
 }
 void collar(){
   constexpr float x=patchX+4.5f,low=patchLow-4.5f,high=patchHigh+4.5f,top=patchY-1.5f;
   Frame f=level(rgb(0));
   for(int s:{-1,1}){
     truss(v(s*x,top-7,low),v(s*x,top-7,high),12,5,17,.8f);
     truss(v(-x,top-7,s<0?low:high),v(x,top-7,s<0?low:high),12,5,8,.8f);
     for(int k=0;k<9;k++){
       float z=mix(low,high,(k+.5f)/9);
       slabOn(f,v(s*(x+4.4f),top-5.5f,z),v(some(3,6),some(5,12),some(6,13)),chance(.5f)?STEEL:STONE);
       if(chance(.4f))glowAt(v(s*(x-2.9f),top-13.6f,z),.55f,chance(.7f)?WARNING:TUBE);
     }
   }
 }
 void rib(const Pier& p,const Pier& q){
   constexpr float wide=6.5f,roof=-99;
   V a=v(p.x,0,p.z),b=v(q.x,0,q.z),run=unit(b-a),side=v(run.z,0,-run.x);
   a=a+run*(.9f*p.r);b=b-run*(.9f*q.r);
   float length=len(b-a),yaw=atan2f(run.x,run.z);
   int bays=int(length/14);
   auto at=[&](float t){float s=fabsf(2*t-1);V c=mix(a,b,t);c.y=-120-66*s*s*s-6*s;return c;};
   auto clear=[&](V c){return routeGap(c.x,c.z)>15&&wellGap(c.x,c.z)>9;};
   int style=d.choose(SKINS);
   float tone=some(.2f,.8f);
   for(int i=0;i<bays;i++){
     V c=at(float(i)/bays),e=at((i+1.f)/bays),mid=(c+e)*.5f;
     if(!clear(c)||!clear(e))continue;
     bool lost=chance(.07f);
     for(int s:{-1,1}){
       V o=side*(s*wide),x=c+o,y=e+o;
       if(!lost){strut(x,y,3.4f,.1f,.7f);strut(x+Y*6,y+Y*6,1.3f);}
       strut(x-Y*.5f,v(x.x,roof,x.z),i%4==0?3.1f:1.5f,0,.7f);
       strut(i%2?x+Y*6:v(x.x,roof,x.z),i%2?v(y.x,roof,y.z):y+Y*6,1.2f);
       float tall=roof-mid.y-9;
       Frame f=level(v(mid.x,mid.y+7.5f,mid.z)+side*(s*(wide-1.4f)),atan2f(s*side.x,s*side.z));
       if(chance(.68f))facade(f,length/bays,tall,style,tone+some(-.2f,.2f));
       else if(chance(.5f))slabOn(f,v(some(-3,3),tall*some(.3f,.7f),0),v(some(5,12),tall*some(.3f,.7f),.5f),STEEL);
     }
     if(lost){for(int k=0;k<3;k++)trail(mid+side*some(-wide,wide)+Y*some(2,9),some(12,52),some(.2f,.4f));continue;}
     strut(c-side*wide,c+side*wide,2.2f);strut(c-side*wide,e+side*wide,1.1f);
     Frame f=level(mid,yaw);
     if(chance(.55f)){cut(chance(.5f)?STEEL:STONE,0,.7f);m.quad(c-side*(wide-1)+Y,c+side*(wide-1)+Y,e+side*(wide-1)+Y,e-side*(wide-1)+Y,CAVERN_MASS);}
     if(chance(.3f)){
       V size=v(some(5,11),some(4,11),some(5,11));
       m.seed=keyed(d.choose(SKINS),d());block(f,v(some(-3,3),-.5f*size.y-1.8f,0),size,CAVERN_WALL);
       slabOn(f,v(0,-1.7f,0),v(size.x+3,.8f,size.z+1.6f),STEEL);slabOn(f,v(0,-size.y-2.1f,0),v(size.x+2,.7f,size.z+1),STONE);
       if(chance(.6f))trail(f.at(some(-3,3),-size.y-2.2f,some(-3,3)),some(9,44),.18f);
     }
     if(chance(.13f))glowAt(f.at((chance(.5f)?1:-1)*wide,-2.6f,0),.9f,chance(.45f)?WARNING:BULB);
     if(chance(.2f))trail(f.at(some(-5,5),-1,some(-5,5)),some(10,60),some(.15f,.32f));
   }
   for(int s:{-1,1})if(chance(.7f)){
     int from=int(bays*some(.1f,.4f)),to=int(bays*some(.6f,.95f));
     V o=side*(s*(wide+2.6f))+Y*some(7,15);
     for(int i=from;i<to;i++){V c=at(float(i)/bays),e=at((i+1.f)/bays);if(clear(c)&&clear(e))conduit(c+o,e+o,1.2f,8,8);}
   }
 }
 void ribs(){
   constexpr int spans[][2]={{0,4},{1,11},{3,9},{3,6},{4,7},{4,5},{4,8},{7,12},{2,6},{2,5}};
   for(auto& s:spans)rib(pier(s[0]),pier(s[1]));
 }
 void hangCradle(){
   Frame f=level(cradle(),.5f);
   slabOn(f,rgb(0),v(17,.8f,10),STEEL);
   for(int s:{-1,1}){
     truss(f.at(-8.5f,-1.8f,s*4.6f),f.at(8.5f,-1.8f,s*4.6f),2.6f,.9f,8,.26f);
     for(int e:{-1,1}){V p=f.at(e*8.f,0,s*4.6f);rope(p,v(p.x,-104,p.z),0,.24f,2);}
     for(int k=0;k<=8;k++)strut(f.at(-8.5f+2.125f*k,.4f,s*4.9f),f.at(-8.5f+2.125f*k,1.9f,s*4.9f),.13f);
     for(float y:{1.1f,1.9f})strut(f.at(-8.5f,y,s*4.9f),f.at(8.5f,y,s*4.9f),.12f);
     V foot=f.at(s*6.5f,0,s*2.f);
     strut(foot,foot+Y*6,.3f);strut(foot+Y*6-f.x*1.6f,foot+Y*6+f.x*1.6f,.3f);
     for(float x:{-1.2f,0.f,1.2f}){slabOn(f,v(s*6.5f+x,6.3f,s*2.f),v(1,.5f,.9f),STEEL,0,.2f);glowAt(foot+f.x*x+Y*6.8f,.62f,BULB);}
   }
   slabOn(f,v(-3.4f,1.6f,-2),v(3.4f,2.5f,2.4f),STEEL);slabOn(f,v(1.2f,1.1f,2.6f),v(2,1.5f,1.4f),STONE);slabOn(f,v(3.4f,.9f,1),v(1.3f,1.1f,2.2f),STEEL);
   for(int k=0;k<5;k++)trail(f.at(some(-7,7),-3,some(-4,4)),some(6,48),.13f);
   glowAt(f.at(0,-3.6f,0),.7f,WARNING);
 }
 void hangWorkLamp(V lamp,float yaw){
   constexpr float tray=3.2f,rail=-112,reach=6.5f;
   Frame f=level(lamp-Y*tray,yaw);
   slabOn(f,rgb(0),v(5.2f,.6f,5.2f),STEEL,.1f,.4f);
   for(int s:{-1,1}){
     slabOn(f,v(2.5f*s,1.5f,0),v(.35f,3,5.2f),STEEL,.1f,.4f);slabOn(f,v(0,1.5f,2.5f*s),v(4.7f,3,.35f),STEEL,.1f,.4f);
     strut(f.at(-reach,-.6f,1.8f*s),f.at(reach,-.6f,1.8f*s),.6f);
     truss(f.at(-reach,rail-f.o.y,3.4f*s),f.at(reach,rail-f.o.y,3.4f*s),2.2f,.8f,5,.24f);
     for(int e:{-1,1})rope(f.at(e*reach,-.6f,1.8f*s),f.at(e*(reach-1.5f),rail-f.o.y,3.4f*s),0,.17f,2);
     slabOn(f,v((reach-1.7f)*s,.6f,0),v(2.6f,2,3.4f),s<0?STONE:STEEL);
     trail(f.at((reach-1)*s,-.8f,some(-1.5f,1.5f)),some(9,31),.13f);
   }
   rope(f.at(2,-.4f,2),f.at(reach+9,rail-f.o.y,1),7,.16f,9);
 }
 void stalactites(){
   for(int i=0;i<620;i++){
     float a=some(0,2*PI),out=60+1500*powf(d(),.8f),x=cosf(a)*out,z=200+sinf(a)*out;
     if(routeGap(x,z)<18||wellGap(x,z)<20||viewGap(x,z)<40)continue;
     float y=hang(x,z)+4,length=some(8,30)+34*powf(d(),5),r=length*some(.09f,.17f);
     cut(ROCK);
     V p=v(x,y,z),q=p+v(some(-1,1),-.5f*length,some(-1,1));
     m.tube(p,q,r,.46f*r,CAVERN_MASS,6);m.tube(q,q+v(some(-1,1),-.5f*length,some(-1,1)),.46f*r,.04f*r,CAVERN_MASS,5);
   }
 }
 void build(){
   lining();plate();frame();trunks();radials();collar();ribs();hangCradle();
   stalactites();
   hangWorkLamp(trolley(),.9f);hangWorkLamp(winch(),-.4f);
 }
};

struct Vent : Pillar{
 Vent(Mesh& mesh):Pillar(mesh,60217,1,ventR,0){}
 void build(){
   constexpr float gate=.9f,from=-PI/2+gate,sweep=2*PI-2*gate;
   constexpr int arms=10;
   size_t first=m.vertices.size();
   ring(54,71,-91,10,52,STEEL,0,from,sweep);
   ring(54,57,-101,7,52,STEEL,0,from,sweep);ring(67,71,-101,6,52,STONE,.02f,from,sweep);
   ring(138,158,-93,14,96,STEEL,0,from,sweep);ring(152,158,-107,6,96,STONE,.02f,from,sweep);
   for(int k=0;k<=arms;k++){
     float a=from+sweep*k/arms;
     Frame f=level(spoke(a,.5f*(71+138),-101),PI/2-a);
     slabOn(f,rgb(0),v(4.2f,13,69),STEEL,0,.4f);slabOn(f,v(0,-6.8f,0),v(9,1.6f,69),STEEL,.5f,1);
     for(int i=0;i<4;i++)slabOn(f,v(0,-1,-26+17.f*i),v(8,11,1.4f),STEEL);
     Frame knee=level(spoke(a,148,-111),PI/2-a);
     slabOn(knee,rgb(0),v(13,15,23),STONE);slabOn(knee,v(0,-8.4f,0),v(9,2.4f,17),STEEL);
     glowAt(knee.at(0,-10.4f,-6),1.7f,WARNING);
     if(k==arms||k==3||k==8)continue;
     for(int i=0;i<7;i++)if(!chance(.25f)){
       m.seed=fitting(TUBE);
       block(level(spoke(a+.064f,80+7.6f*i,-99.6f),PI/2-a-.064f),rgb(0),v(1.1f,.5f,5.8f),CAVERN_LAMP);
     }
     bool hangs=k==1;
     constexpr int parts=5;
     cut(STEEL,.6f,1);
     auto edge=[&](float t,float out){
       float turn=a+.05f+sweep/arms*(.1f+.62f*t)+.0011f*(out-76);
       return spoke(turn,out,-97-(hangs?20:10)*t-(hangs?.12f*(out-76):0));
     };
     for(int i=0;i<parts;i++)for(float side:{0.f,-1.1f}){
       float o=mix(76,134,float(i)/parts),q=mix(76,134,(i+1.f)/parts)-.7f;
       V p0=edge(0,o)+Y*side,p1=edge(1,o)+Y*side,q0=edge(0,q)+Y*side,q1=edge(1,q)+Y*side;
       m.quad(p0,p1,q1,q0,CAVERN_MASS);
     }
     for(float t:{0.f,.5f,1.f})strut(edge(t,76),edge(t,133),t==1?2.2f:1.3f);
   }
   for(int i=0;i<44;i++)if(!chance(.3f))glowAt(spoke(from+sweep*(i+.5f)/44,62,-102.2f),1.5f,i%4==0?WARNING:BULB);
   for(size_t i=first;i<m.vertices.size();i++)m.vertices[i].z+=ventZ;
 }
};

}
