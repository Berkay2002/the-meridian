#pragma once
#include "cavern_ward.h"

namespace cavern {
struct Spans : Ward{
 using Ward::Ward;
 struct Arch{float span,thick,wide,top,rise;};
 void arch(const Frame& f,const Arch& a,float from=0,float to=1){
   int parts=care>.2f?10:5;
   float reach=.5f*(a.span-a.thick),spring=a.top-1.5f-a.rise,half=.5f*a.wide;
   auto at=[&](int k,float grown,float z){float t=PI*k/parts;return f.at((reach+grown)*cosf(t),spring+(a.rise+grown)*sinf(t),z);};
   float tone=some(.1f,.24f);
   for(int k=0;k<parts;k++){
     float middle=(k+.5f)/parts;
     if(middle<from||middle>to)continue;
     cut(STONE,0,.12f);m.quad(at(k,0,-half-.35f),at(k+1,0,-half-.35f),at(k+1,0,half+.35f),at(k,0,half+.35f),CAVERN_MASS);
     for(int s:{-1,1}){
       cut(STONE,tone+.12f,tone+.3f);
       m.quad(at(k,0,s*(half+.35f)),at(k+1,0,s*(half+.35f)),at(k+1,1.5f,s*(half+.35f)),at(k,1.5f,s*(half+.35f)),CAVERN_MASS);
       m.quad(at(k,1.5f,s*(half+.35f)),at(k+1,1.5f,s*(half+.35f)),at(k+1,1.5f,s*half),at(k,1.5f,s*half),CAVERN_MASS);
       m.seed=keyed(STONE,tone);
       V p=at(k,1.4f,s*half),q=at(k+1,1.4f,s*half);
       float x0=dot(p-f.o,f.x),x1=dot(q-f.o,f.x);
       if(k==0)x0=.5f*a.span;
       if(k==parts-1)x1=-.5f*a.span;
       if(k==0)m.quad(f.at(x0,spring,s*half),p,f.at(dot(p-f.o,f.x),a.top,s*half),f.at(x0,a.top,s*half),CAVERN_MASS);
       if(k==parts-1)m.quad(f.at(x1,spring,s*half),q,f.at(dot(q-f.o,f.x),a.top,s*half),f.at(x1,a.top,s*half),CAVERN_MASS);
       m.quad(p,q,f.at(dot(q-f.o,f.x),a.top,s*half),f.at(dot(p-f.o,f.x),a.top,s*half),CAVERN_MASS);
     }
   }
 }
 void pier(const Frame& f,float low,float spring,float thick,float wide,bool wet){
   frustum(f,low,spring,.72f*thick,.5f*wide+1.7f,.5f*thick,.5f*wide+.2f,STONE,.06f,.3f);
   crate(f,v(0,spring-.6f,0),v(thick+1.4f,1.5f,wide+2.2f),STONE,.2f,.46f);
   crate(f,v(0,mix(low,spring,.52f),0),v(1.22f*thick,1.1f,wide+3.2f),STONE,.16f,.4f);
   if(!wet){crate(f,v(0,low+3,0),v(1.75f*thick,6,wide+6),STONE,.1f,.36f);return;}
   float reach=.5f*wide+4.5f,side=.85f*thick,top=low+8;
   cut(STONE,.1f,.36f);
   V rim[6]={f.at(-side,0,-reach),f.at(0,0,-reach-1.1f*thick),f.at(side,0,-reach),f.at(side,0,reach),f.at(0,0,reach+1.1f*thick),f.at(-side,0,reach)};
   for(int k=0;k<6;k++){V a=rim[k],b=rim[(k+1)%6];m.quad(a+Y*low,b+Y*low,b+Y*top,a+Y*top,CAVERN_MASS);m.tri(a+Y*top,b+Y*top,f.at(0,top+2.2f,0),CAVERN_MASS);}
 }
 void rails(const Frame& f,float from,float to,float y){
   crate(f,v(.5f*(from+to),y+.15f,0),v(to-from,.5f,11),ROCK,0,.16f);
   for(int track:{-1,1}){
     if(care>.2f)for(float x=from+1;x<to;x+=2.2f)crate(f,v(x,y+.5f,track*2.7f),v(.8f,.25f,2.9f),STONE,.02f,.2f);
     for(int s:{-1,1})crate(f,v(.5f*(from+to),y+.75f,track*2.7f+s*.85f),v(to-from,.35f,.3f),STEEL,.3f,.7f);
   }
 }
 void gantry(const Frame& f,float x,float y,bool whole){
   for(int s:{-1,1})if(whole||s<0){strut(f.at(x,y,s*6.4f),f.at(x,y+9.2f,s*6.4f),.6f);strut(f.at(x,y+6,s*6.4f),f.at(x,y+9,s*3.4f),.3f);}
   if(whole)strut(f.at(x,y+9.1f,-6.6f),f.at(x,y+9.1f,6.6f),.55f);else strut(f.at(x,y+9.1f,-6.6f),f.at(x+1.5f,y+5.4f,1.8f),.55f);
 }
 void wagon(const Frame& f,float length,int kind){
   float tone=some(.04f,.3f);
   crate(f,v(0,.9f,0),v(length-1,.8f,2.6f),STEEL,0,.1f);
   for(int s:{-1,1})for(int k:{-1,1})crate(f,v(s*(.5f*length-3.4f)+k*1.1f,.5f,0),v(1.1f,1,2.5f),STEEL,0,.1f);
   if(kind==0){
     m.seed=keyed(HOLLOW,.3f);
     for(int s:{-1,1})m.panel(f.at(0,2.7f,s*1.75f),f.x*(.5f*length),Y*1.45f,CAVERN_WALL);
     crate(f,v(0,1.7f,0),v(length,.9f,3.6f),STEEL,tone,tone+.1f);crate(f,v(0,3.95f,0),v(length,.5f,3.65f),STEEL,tone,tone+.1f);
     for(int s:{-1,1})crate(f,v(s*(.5f*length-.2f),2.7f,0),v(.4f,2.6f,3.5f),STEEL,tone,tone+.1f);
     cut(STEEL,tone+.06f,tone+.2f);
     for(int s:{-1,1})m.quad(f.at(-.5f*length,4.2f,s*1.8f),f.at(.5f*length,4.2f,s*1.8f),f.at(.5f*length,4.9f,s*.8f),f.at(-.5f*length,4.9f,s*.8f),CAVERN_MASS);
     flat(f,0,4.9f,0,length,1.6f,STEEL,tone+.1f,tone+.26f);
     for(int k:{-1,0,1})crate(f,v(k*.3f*length,5.1f,0),v(2.2f,.6f,1.2f),STEEL,0,.2f);
   }else{
     for(int s:{-1,1})crate(f,v(0,2.4f,s*1.7f),v(length-.6f,2.4f,.25f),STEEL,tone,tone+.12f);
     for(int s:{-1,1})crate(f,v(s*(.5f*length-.4f),2.4f,0),v(.25f,2.4f,3.4f),STEEL,tone,tone+.12f);
     for(int k=0;k<4;k++)lump(f.at(length*(k-1.5f)/4.4f,2.6f,some(-.4f,.4f)),some(2.4f,3.6f),ROCK,0,.2f);
   }
 }
 void rubble(V foot,float reach){
   Frame f=level(foot,some(0,PI));
   heap(f,0,0,reach,.36f*reach,care>.2f?16:6);
 }
 void viaduct(V a,V b,float gapFrom,float gapTo,bool stone,float lamps,int train=-1){
   V run=b-a;
   float length=len(run),yaw=atan2f(run.x,run.z)-PI/2;
   int spans=int(length/36);
   float span=length/spans,thick=stone?6.6f:3.6f;
   auto lost=[&](int i){float t=(i+.5f)/spans;return t>gapFrom&&t<gapTo;};
   for(int i=0;i<=spans;i++){
     V foot=mix(a,b,float(i)/spans);
     if(routeGap(foot.x,foot.z)<=9)continue;
     bool wet=bank(foot.x,foot.z)<4,before=i>0&&!lost(i-1),after=i<spans&&!lost(i);
     float low=(wet?tide-3:floorAt(foot.x,foot.z)-3)-foot.y;
     Frame f=level(foot,yaw);
     float top=before||after?0:-some(3,17);
     if(stone){
       float spring=-1.4f-1.5f-.5f*(span-thick);
       if(before||after){
         pier(f,low,spring,thick,13,wet);
         crate(f,v(0,.5f*(spring-1.4f),0),v(thick-.4f,-1.4f-spring,13),STONE,.1f,.3f);
         for(int s:{-1,1}){crate(f,v(0,.5f*(spring+1),s*7.1f),v(.62f*thick,1-spring,1.6f),STONE,.14f,.36f);crate(f,v(0,.4f,s*8),v(5.4f,2.4f,1.9f),STONE,.2f,.46f);}
       }else{
         pier(f,low,spring+top,thick,13,wet);
         for(int k=0;k<6;k++)crate(f,v(some(-.35f,.35f)*thick,spring+top+some(0,1.6f),some(-6,6)),v(some(1.6f,4),some(1.5f,5),some(1.6f,4)),STONE,.1f,.46f);
       }
     }else{
       float brow=-7.4f+top;
       crate(f,v(0,low+3,0),v(9,6,20),STONE,.1f,.36f);
       V feet[4]={f.at(-3.4f,low+5,-8),f.at(3.4f,low+5,-8),f.at(3.4f,low+5,8),f.at(-3.4f,low+5,8)},head[4]={f.at(-1.8f,brow,-5),f.at(1.8f,brow,-5),f.at(1.8f,brow,5),f.at(-1.8f,brow,5)};
       int bays=care>.2f?5:3;
       for(int k=0;k<4;k++)strut(feet[k],head[k],1.3f,.04f,.4f);
       for(int j=0;j<bays;j++)for(int k=0;k<4;k++){
         V p=mix(feet[k],head[k],float(j)/bays),q=mix(feet[(k+1)%4],head[(k+1)%4],float(j+1)/bays),r=mix(feet[k],head[k],float(j+1)/bays);
         strut(p,q,.45f,.04f,.4f);strut(r,q,.6f,.04f,.4f);
       }
       if(before||after)crate(f,v(0,-6.9f,0),v(5.4f,1.2f,13),STEEL,.05f,.4f);
     }
     if(i<spans&&(before||after)&&i%2==0)gantry(f,0,1,!(before&&after)?false:!chance(.2f));
     if(!before&&!after)rubble(v(foot.x+some(-9,9),wet?tide-.6f:floorAt(foot.x,foot.z),foot.z+some(-9,9)),some(9,15));
   }
   for(int i=0;i<spans;i++){
     V c=mix(a,b,(i+.5f)/spans);
     Frame f=level(c,yaw);
     bool left=i>0&&!lost(i-1),right=i+1<spans&&!lost(i+1);
     if(lost(i)){
       if(stone){
         Arch q{span,thick,13,-1.4f,.5f*(span-thick)};
         if(right)arch(f,q,0,some(.2f,.36f));
         if(left)arch(f,q,some(.66f,.8f),1);
       }
       for(int s:{-1,1})if(s<0?left:right)for(int k=0;k<4;k++){
         float reach=some(3,9),from=.5f*span-(stone?3:0);
         crate(f,v(s*(from-.5f*reach+3),-.9f+some(-.3f,.3f),-6+4.f*k),v(reach+3,1.6f,4),STONE,.1f,.4f);
         if(k%2)for(int j:{-1,1}){V p=f.at(s*(from-2),.9f,(k-2)*2.7f+j*.85f),q=f.at(s*(from-reach-some(2,6)),-some(.2f,2),(k-2)*2.7f+j*some(.6f,1.6f));strut(p,q,.32f,.3f,.7f);strut(q,q+(q-p)*.35f-Y*some(1,3),.32f,.3f,.7f);}
       }
       if(chance(.75f)){
         float ground=bank(c.x,c.z)<4?tide:floorAt(c.x,c.z);
         Frame q=level(v(c.x+some(-6,6),ground+some(1,4),c.z),yaw+some(-.5f,.5f)).tilted(Z,some(.16f,.5f)*(chance(.5f)?1:-1)).tilted(X,some(-.24f,.24f));
         crate(q,rgb(0),v(some(14,26),2.6f,13),STONE,.1f,.4f);
         for(int s:{-1,1})crate(q,v(some(-3,3),1.9f,s*6.4f),v(some(7,16),1.6f,.7f),STONE,.2f,.46f);
       }
       continue;
     }
     if(stone){
       arch(f,{span,thick,13,-1.4f,.5f*(span-thick)});
       crate(f,v(0,-.7f,0),v(span,1.5f,15.4f),STONE,.12f,.4f);
       for(int s:{-1,1})if(care>.2f)for(int k=0;k<9;k++)crate(f,v(span*((k+.5f)/9-.5f),-1.9f,s*7.2f),v(1.5f,1.1f,1.3f),STONE,.2f,.46f);
     }else{
       crate(f,v(0,-.5f,0),v(span,1,14.5f),STEEL,.05f,.35f);
       for(int s:{-1,1})truss(f.at(-.5f*span,-3.9f,s*5.2f),f.at(.5f*span,-3.9f,s*5.2f),5.6f,1.1f,care>.2f?6:4,.62f);
     }
     rails(f,-.5f*span,.5f*span,0);
     for(int s:{-1,1}){
       int parts=care>.2f?3:1;
       for(int k=0;k<parts;k++)if(!chance(.13f))crate(f,v(span*((k+.5f)/parts-.5f),1,s*7.3f),v(span/parts-.2f,some(1.3f,2),stone?.8f:.4f),stone?STONE:STEEL,.14f,.46f);
       if(chance(.4f)){V p=f.at(some(-14,14),0,s*7.f);strut(p,p+Y*7.6f,.3f);strut(p+Y*7.6f,p+Y*8.1f-f.z*(s*3.f),.26f);if(chance(lamps))glowAt(p+Y*7.8f-f.z*(s*3.f),.7f,BULB);}
     }
   }
   if(train<0)return;
   Frame line=level(a,yaw);
   float hang=train*span+1.5f;
   for(int k=0;k<6;k++){
     float x=hang-13-22.4f*k;
     if(k==0)wagon(line.moved(hang-1,-3.1f,-2.7f).tilted(Z,-.52f),21.4f,0);
     else wagon(line.moved(x+4,.9f,-2.7f).tilted(Z,0).tilted(Y,k==1?.03f:0),21.4f,k<4?0:1);
   }
 }
};
}
