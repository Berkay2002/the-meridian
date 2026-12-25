#pragma once
#include "cavern_kit.h"

namespace cavern {
struct Slope{Frame f;float run;};
struct Ward : Mason{
 using Mason::Mason;
 static constexpr float storey=3.4f,footing=-5;
 float decay=.16f;
 bool ordered=false;
 struct Row{float rise,slate;} row{1,.3f};
 static V windward(){return v(.64f,0,-.77f);}
 static bool sunlit(float x,float z){return hypotf(x+241,z-520)<255;}
 static float wetted(float seed){
   constexpr float soot=.13f;
   float scaled=seed*SKINS;
   int skin=int(scaled);
   float tone=(scaled-skin-.02f)/.96f;
   return skin==HOLLOW?seed:tone<soot||skin==ROCK?keyed(HOLLOW,tone):keyed(STEEL,.62f*(tone-soot));
 }
 void crate(const Frame& f,V c,V size,int skin,float lo=0,float hi=.45f,U mat=CAVERN_MASS){
   cut(skin,lo,hi);
   V o=f.at(c.x,c.y,c.z),x=f.x*(.5f*size.x),y=f.y*(.5f*size.y),z=f.z*(.5f*size.z);
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);m.panel(o+z,x,y,mat);m.panel(o-z,y,x,mat);
 }
 void flat(const Frame& f,float x,float y,float z,float w,float deep,int skin,float lo=0,float hi=.4f){
   cut(skin,lo,hi);m.panel(f.at(x,y,z),f.z*(.5f*deep),f.x*(.5f*w),CAVERN_MASS);
 }
 void frustum(const Frame& f,float y0,float y1,float x0,float z0,float x1,float z1,int skin,float lo=0,float hi=.45f){
   cut(skin,lo,hi);
   V low[4]={f.at(-x0,y0,-z0),f.at(x0,y0,-z0),f.at(x0,y0,z0),f.at(-x0,y0,z0)},high[4]={f.at(-x1,y1,-z1),f.at(x1,y1,-z1),f.at(x1,y1,z1),f.at(-x1,y1,z1)};
   for(int k=0;k<4;k++)m.quad(low[k],low[(k+1)%4],high[(k+1)%4],high[k],CAVERN_MASS);
   m.quad(high[0],high[1],high[2],high[3],CAVERN_MASS);
 }
 void lump(V p,float size,int skin,float lo=0,float hi=.45f){
   Frame f=level(p,some(0,PI)).tilted(X,some(-.6f,.6f)).tilted(Z,some(-.5f,.5f));
   crate(f,rgb(0),v(size,size*some(.18f,.5f),size*some(.4f,.8f)),skin,lo,hi);
 }
 void heap(const Frame& f,float x,float z,float wide,float high,int count){
   for(int i=0;i<count;i++){
     float a=some(0,2*PI),out=sqrtf(d()),size=wide*(.72f-.42f*out)*some(.6f,1);
     lump(f.at(x+wide*out*cosf(a),high*(1-out)*some(.3f,1)+.1f*size,z+wide*out*sinf(a)),size,chance(.8f)?STONE:STEEL,0,.4f);
   }
 }
 static Slope pitch(const Frame& f,float h,float rise,float from,float to){
   V a=f.at(0,h,from),up=f.at(0,h+rise,to)-a;
   float run=len(up);
   up=up/run;
   V out=cross(f.x,up);
   return {{a,f.x,up,out.y<0?-out:out},run};
 }
 void plate(const Frame& s,float x0,float x1,float y0,float y1,float z=0){
   if(x1-x0>.05f&&y1-y0>.05f)m.quad(s.at(x0,y0,z),s.at(x1,y0,z),s.at(x1,y1,z),s.at(x0,y1,z),CAVERN_MASS);
 }
 void stack(const Frame& f,float x,float z,float from,float to,float wide=1.3f){
   crate(f,v(x,.5f*(from+to),z),v(wide,to-from,2.1f*wide),STONE,.05f,.5f);
   crate(f,v(x,to+.15f,z),v(wide+.5f,.35f,2.1f*wide+.5f),STONE,.2f,.6f);
   if(care>.8f)for(int k:{-1,1})column(f.at(x,to+.3f,z+k*.5f*wide),f.at(x,to+1.2f,z+k*.5f*wide),.3f,.24f,STONE,5);
 }
 void dormer(const Slope& s,const Frame& f,float x,float up,float wide){
   V sill=s.f.at(x,up*s.run,0);
   float back=.42f*s.run;
   Frame q{sill,f.x,Y,unit(v(s.f.z.x,0,s.f.z.z))};
   float high=1.9f;
   cut(STONE,0,.4f);
   V a=q.at(-.5f*wide,0,0),b=q.at(.5f*wide,0,0),e=Y*high,r=q.at(0,high+.8f,0),in=q.z*-back;
   m.quad(a,b,b+e,a+e,CAVERN_MASS);m.tri(a+e,b+e,r,CAVERN_MASS);
   m.tri(a,a+e,a+e+in*.6f,CAVERN_MASS);m.tri(b,b+e,b+e+in*.6f,CAVERN_MASS);
   cut(STEEL,.05f,.4f);
   m.quad(a+e,r,r+in,a+e+in*.7f,CAVERN_MASS);m.quad(b+e,r,r+in,b+e+in*.7f,CAVERN_MASS);
   cut(HOLLOW);m.panel(q.at(0,.5f*high,.06f),q.x*(.3f*wide),Y*(.36f*high),CAVERN_MASS);
 }
 void rent(const Slope& s,float w,float a,float b,float lo,float hi){
   plate(s.f,0,a,0,s.run);plate(s.f,b,w,0,s.run);plate(s.f,a,b,0,lo);plate(s.f,a,b,hi,s.run);
   for(float x=a+.7f;x<b;x+=1.7f){
     if(chance(.16f))continue;
     bool whole=chance(.6f);
     strut(s.f.at(x,lo-.5f,-.3f),s.f.at(x+some(-.2f,.2f),whole?hi+.5f:mix(lo,hi,some(.3f,.8f)),whole?-.3f:-some(.4f,1.8f)),.42f,.1f,.6f);
   }
   strut(s.f.at(a-.3f,mix(lo,hi,.5f),-.55f),s.f.at(b+.3f,mix(lo,hi,.5f),-.55f),.4f,.1f,.6f);
   for(int k=0;k<4;k++){
     float x=chance(.5f)?(chance(.5f)?a:b):mix(a,b,d()),y=mix(lo,hi,d());
     cut(STEEL,0,.4f);block(s.f.moved(x,y,some(-.4f,.3f)).tilted(Z,some(-.6f,.6f)).tilted(X,some(-.4f,.2f)),rgb(0),v(some(.8f,2.2f),some(.8f,2.4f),.12f),CAVERN_MASS);
   }
 }
 void gable(const Frame& f,float w,float deep,float h,bool torn){
   float rise=.5f*deep*(ordered?row.rise:some(.78f,1.2f)),ridge=-deep*(ordered?.5f:some(.43f,.57f)),clean=ordered?row.slate+some(-.03f,.03f):some(.14f,.44f),sooty=ordered?some(.15f,.19f):some(0,.09f);
   int skin=chance(.5f)?STEEL:STONE,hurt=d.choose(2);
   for(int s=0;s<2;s++){
     Slope q=pitch(f,h,rise,s?-deep-.5f:.5f,ridge);
     m.seed=keyed(skin,dot(q.f.z,windward())>0?sooty:clean);
     float tone=m.seed;
     if(torn&&s==hurt){
       float a=w*some(.06f,.4f),lo=q.run*some(.08f,.35f);
       rent(q,w,a,fminf(w-.3f,a+w*some(.36f,.6f)),lo,q.run*some(.74f,.98f));
     }else plate(q.f,0,w,0,q.run);
     m.seed=tone;
     m.quad(q.f.at(0,0,0),q.f.at(w,0,0),q.f.at(w,0,-.5f),q.f.at(0,0,-.5f),CAVERN_MASS);
     if(care<=.2f)continue;
     if(!(torn&&s==hurt)){
       int rooms=chance(ordered?.28f:.55f)?1+int(w/6.5f):0;
       for(int k=0;k<rooms;k++)if(!chance(.2f))dormer(q,f,w*(k+.5f)/rooms,.24f,some(1.9f,2.6f));
       if(!rooms&&!ordered)for(int k=0;k<1+d.choose(3);k++){cut(HOLLOW);float x=w*some(.12f,.88f),y=q.run*some(.3f,.75f);plate(q.f,x-.7f,x+.7f,y-1,y+1,.07f);}
     }
   }
   cut(STONE,0,.45f);
   for(float x:{0.f,w})m.tri(f.at(x,h,.1f),f.at(x,h,-deep-.1f),f.at(x,h+rise,ridge),CAVERN_MASS);
   if(torn){cut(HOLLOW,0,.5f);m.panel(f.at(.5f*w,h-.4f,-.5f*deep),f.z*(.5f*deep),f.x*(.5f*w),CAVERN_MASS);}
   if(care<=.2f)return;
   strut(f.at(0,h+rise,ridge),f.at(w,h+rise,ridge),.55f,.3f,.7f);
   for(float side:{.5f,-deep-.5f}){
     cut(STONE,.1f,.5f);
     V a=f.at(0,h+.5f,side),b=f.at(0,h+rise+.8f,ridge);
     m.quad(a-f.x*.35f,b-f.x*.35f,b+f.x*.35f,a+f.x*.35f,CAVERN_MASS);
     m.quad(a-f.x*.35f,b-f.x*.35f,b-f.x*.35f-Y*1.2f,a-f.x*.35f-Y*1.2f,CAVERN_MASS);m.quad(a+f.x*.35f,b+f.x*.35f,b+f.x*.35f-Y*1.2f,a+f.x*.35f-Y*1.2f,CAVERN_MASS);
   }
   if(!chance(.12f))stack(f,.4f,ridge+some(1.2f,2.4f),h+.55f*rise,h+rise+some(1.4f,3.2f),some(1.1f,1.5f));
   if(w>11&&chance(.4f))stack(f,w*some(.4f,.7f),ridge-some(1.5f,2.6f),h+.4f*rise,h+rise+some(.8f,2.4f),1.1f);
 }
 void tank(V foot,float r){
   float legs=some(1.8f,3.4f),high=r*some(1.5f,2.1f);
   for(int k=0;k<4;k++){V c=foot+v(k%2?r:-r,0,k<2?r:-r)*.66f;strut(c,c+Y*legs,.28f);}
   column(foot+Y*legs,foot+Y*(legs+high),r,r,STEEL,care>.8f?12:8,0,.4f);
   column(foot+Y*(legs+high),foot+Y*(legs+high+.5f*r),1.08f*r,.12f*r,STEEL,care>.8f?12:8,.1f,.5f);
 }
 void leads(const Frame& f,float w,float deep,float h){
   flat(f,.5f*w,h+.05f,-.5f*deep,w,deep,chance(.6f)?STONE:STEEL,.02f,.34f);
   float tone=some(.1f,.45f),brow=some(.8f,1.5f);
   for(int s=0;s<2;s++){
     crate(f,v(.5f*w,h+.5f*brow-.4f,s?-deep+.05f:-.05f),v(w+.3f,brow+.8f,.55f),STONE,tone,tone+.1f);
     crate(f,v(s?w-.25f:.25f,h+.5f*brow-.4f,-.5f*deep),v(.5f,brow+.8f,deep),STONE,tone,tone+.1f);
   }
   if(care<=.2f)return;
   float x=w*some(.25f,.75f),z=-deep*some(.3f,.7f),lift=some(2.6f,3.6f);
   crate(f,v(x,h+.5f*lift,z),v(some(3,4.4f),lift,some(3.6f,5.6f)),STONE,.1f,.5f);
   flat(f,x,h+lift+.12f,z,4.8f,6,STEEL,0,.2f);
   float away=x>.5f*w?-1.f:1.f;
   if(chance(.4f))tank(f.at(clampX(x+away*some(4,6),w,2),h,-deep*some(.3f,.7f)),some(1.3f,2.1f));
   else if(chance(.6f)){
     float lx=clampX(x+away*some(4.5f,6),w,2.4f),run=deep*some(.35f,.6f);
     crate(f,v(lx,h+.45f,-.5f*deep),v(2.8f,.9f,run),STONE,.1f,.4f);
     for(int s:{-1,1}){cut(HOLLOW,.2f,.9f);m.quad(f.at(lx+s*1.4f,h+.9f,-.5f*deep-.5f*run),f.at(lx,h+2,-.5f*deep-.5f*run),f.at(lx,h+2,-.5f*deep+.5f*run),f.at(lx+s*1.4f,h+.9f,-.5f*deep+.5f*run),CAVERN_MASS);}
   }
   for(int k=0;k<1+d.choose(3);k++){float bx=w*some(.1f,.9f),bz=-deep*some(.1f,.9f),b=some(1,2.2f);crate(f,v(bx,h+.4f*b,bz),v(b,.8f*b,some(1,2.6f)),STEEL,0,.5f);}
   if(chance(.3f)){V p=f.at(w*some(.1f,.9f),h,-deep*some(.1f,.9f));strut(p,p+Y*some(3,8),.2f);}
   if(chance(.45f)){cut(HOLLOW,0,.4f);float hx=w*some(.3f,.7f),hz=-deep*some(.3f,.7f),r=some(1.4f,2.8f);constexpr int n=7;for(int k=0;k<n;k++){auto at=[&](int i){float a=2*PI*(i%n)/n;return f.at(hx+r*cosf(a)*(.7f+.5f*rnd(U(i%n)*31u+U(100*r))),h+.11f,hz+r*sinf(a)*(.7f+.5f*rnd(U(i%n)*57u+U(100*r))));};m.tri(f.at(hx,h+.11f,hz),at(k),at(k+1),CAVERN_MASS);}}
 }
 static float clampX(float x,float w,float edge){return fminf(w-edge,fmaxf(edge,x));}
 void husk(const Frame& f,float w,float deep,float h){
   float down=storey*(1+d.choose(2));
   flat(f,.5f*w,h-down,-.5f*deep,w,deep,HOLLOW,0,.6f);
   int along=care>.2f?std::max(3,int(w/2.6f)):2,across=care>.2f?std::max(3,int(deep/2.6f)):2;
   for(int s=0;s<2;s++){
     for(int k=0;k<along;k++){float up=storey*d()*d();crate(f,v(w*(k+.5f)/along,h+.5f*up-.3f,s?-deep:0),v(w/along+.05f,up+.6f,.6f),STONE,.05f,.5f);}
     for(int k=0;k<across;k++){float up=storey*d();crate(f,v(s?w:0,h+.5f*up-.3f,-deep*(k+.5f)/across),v(.6f,up+.6f,deep/across+.05f),STONE,.05f,.5f);}
   }
   if(care<=.2f)return;
   float wall=w*some(.35f,.65f);
   crate(f,v(wall,h-.5f*down+some(-1,.4f),-.5f*deep),v(.4f,down+some(-1,1),deep*some(.6f,1)),STONE,0,.4f);
   for(float x=1.4f;x<w-1;x+=some(1.8f,3.4f)){
     if(chance(.3f))continue;
     bool whole=chance(.5f);
     strut(f.at(x,h-.2f,-.2f),f.at(x+some(-.5f,.5f),whole?h-.2f:h-down+.4f,whole?-deep+.2f:-deep*some(.5f,.9f)),.45f,.1f,.6f);
   }
   heap(f,w*some(.25f,.75f),-deep*some(.3f,.7f),.3f*fminf(w,deep),1.6f,0);
   for(int k=0;k<5;k++)lump(f.at(w*some(.15f,.85f),h-down+.4f,-deep*some(.15f,.85f)),some(1.6f,3.8f),STONE,.05f,.5f);
   if(chance(.6f))stack(f,chance(.5f)?.6f:w-.6f,-deep*some(.35f,.65f),h-down,h+some(2,5.5f));
 }
 void brokenWall(const Frame& f,float length,float from,float to){
   int bays=std::max(2,int(length/2.5f));
   float pitch=length/bays,tone=some(.04f,.32f);
   for(int k=0;k<bays;k++){
     float h=mix(from,to,(k+.5f)/bays)*some(.7f,1),x=pitch*(k+.5f);
     crate(f,v(pitch*k+.35f,.5f*h-.4f,0),v(.8f,h+.8f,.7f),STONE,tone,tone+.12f);
     bool door=chance(.16f);
     for(float sill=door?2.5f:0;sill<h-.3f;sill+=sill==0?2.5f:storey){
       float head=fminf(h,sill==0?1.1f:sill+storey-1.5f);
       crate(f,v(x+.35f,.5f*(sill+head),0),v(pitch-.7f,head-sill,.55f),STONE,tone,tone+.12f);
     }
   }
 }
 void ruin(const Frame& f,float w,float deep,float high,bool roofed){
   float eave=roofed?storey:high,corner[4];
   for(float& c:corner)c=roofed?eave:eave*some(.25f,1);
   corner[d.choose(4)]=eave;
   const Frame side[4]={f,turned(f.moved(w,0,0),PI/2),turned(f.moved(w,0,-deep),PI),turned(f.moved(0,0,-deep),-PI/2)};
   for(int k=0;k<4;k++)brokenWall(side[k],k%2?deep:w,corner[k],corner[(k+1)%4]);
   heap(f,w*some(.3f,.7f),-deep*some(.3f,.7f),.42f*fminf(w,deep),1.7f,6);
   if(roofed){gable(f,w,deep,eave,true);return;}
   if(chance(.5f))crate(f,v(w*some(.2f,.8f),.45f*high,-deep*some(.3f,.7f)),v(1.5f,.9f*high,1.1f),STONE,.05f,.4f);
   for(float x=1.2f;x<w-1;x+=some(1.6f,3)){
     if(chance(.45f))continue;
     bool whole=high>4.5f&&chance(.5f);
     strut(f.at(x,storey-.3f,-.2f),f.at(x+some(-.4f,.4f),whole?storey-.3f:.4f,-deep*(whole?1:some(.45f,.8f))),.34f,.1f,.6f);
   }
 }
 void front(const Frame& f,float w,float h){
   crate(f,v(.5f*w,h-.35f,.2f),v(w,.7f,.9f),STONE,.1f,.5f);
   if(care<=.8f)return;
   crate(f,v(.5f*w,storey+.7f,.15f),v(w,.5f,.6f),STONE,.1f,.5f);
   int bays=std::max(1,int(w/some(4,6.5f)));
   float mass=some(0,.35f);
   for(int k=0;k<=bays;k++)crate(f,v(w*k/bays,.5f*h,.12f),v(.6f,h,.5f),STONE,mass,mass+.12f);
   for(int k=0;k<bays;k++){
     float x=w*(k+.5f)/bays,wide=.62f*w/bays;
     slabOn(f,v(x,1.5f,.06f),v(wide,3,.16f),chance(.7f)?HOLLOW:STEEL,0,.4f);
     if(chance(.22f)){float y=storey*(2+d.choose(std::max(1,int(h/storey)-2)))-.4f;crate(f,v(x,y,.8f),v(wide+1,.3f,1.6f),STONE);for(int s:{-1,1})strut(f.at(x+s*.5f*(wide+.8f),y,1.5f),f.at(x+s*.5f*(wide+.8f),y+1.1f,1.5f),.12f);strut(f.at(x-.5f*(wide+.8f),y+1.1f,1.5f),f.at(x+.5f*(wide+.8f),y+1.1f,1.5f),.14f);}
   }
   strut(f.at(.5f,0,.45f),f.at(.5f,h-.6f,.45f),.26f);
 }
 void shell(const Frame& f,float w,float deep,float h){
   float middle=.5f*(h+footing);
   V up=f.y*(.5f*(h-footing)),half=f.x*(.5f*w),in=f.z*(.5f*deep);
   m.seed=keyed(d.choose(SKINS),some(0,.54f));
   m.panel(f.at(.5f*w,middle,0),half,up,CAVERN_WALL);
   if(care>0||decay>.5f)m.panel(f.at(.5f*w,middle,-deep),up,half,CAVERN_WALL);
   cut(STONE,0,.4f);
   m.panel(f.at(0,middle,-.5f*deep),up,in,CAVERN_MASS);m.panel(f.at(w,middle,-.5f*deep),in,up,CAVERN_MASS);
 }
 void building(const Frame& f,float w,float deep,float h,float share=.3f){
   bool burnt=chance(ordered?.6f*decay:decay);
   if(burnt)h-=storey*d.choose(2);
   shell(f,w,deep,h);
   if(care>.2f)front(f,w,h);
   if(burnt)husk(f,w,deep,h);
   else if(chance(share))leads(f,w,deep,h);
   else gable(f,w,deep,h,care>.2f&&chance(ordered?.13f:.12f+decay));
 }
 void gap(const Frame& f,float w,float deep){
   crate(f,v(.5f*w,1.2f,-.3f),v(w,3.4f,.6f),STONE);
   if(care<=.2f)return;
   heap(f,.5f*w,-.5f*deep,.36f*fminf(w,deep),3.4f,9);
   for(int k=0;k<2;k++){float high=some(2,8);crate(f,v(w*some(.1f,.9f),.5f*high,-deep*some(.4f,.95f)),v(some(2,5),high,.6f),STONE);}
 }
 void terrace(const Frame& f,float length,float deep,float eave,float share=.3f,float missing=.06f){
   float x=0,level=0;
   if(ordered){row={some(.86f,1.12f),some(.36f,.56f)};level=some(-.5f,.9f);}
   while(x<length-3){
     float w=fminf(ordered?some(13,24):some(9,15.5f),length-x);
     if(length-x-w<8)w=length-x;
     float h=storey*fmaxf(1,floorf(eave/storey+(ordered&&!chance(.14f)?level:some(-.9f,1.3f))))+.8f;
     if(w>(ordered?28:20))w*=.5f;
     if(chance(missing))gap(f.moved(x,0,0),w,deep);
     else building(f.moved(x,0,0),w,ordered?deep:deep*some(.93f,1),h,share);
     x+=w;
   }
 }
 void stairs(const Frame& f,float x,float z,float h){
   float wide=some(3.4f,4.6f);
   m.seed=keyed(d.choose(SKINS),some(0,.5f));
   V o=f.at(x,.5f*h,z);
   for(int k=0;k<4;k++){V a=k%2?f.x:f.z;m.panel(o+a*(k<2?.5f*wide:-.5f*wide),(k%2?f.z:f.x)*(.5f*wide),Y*(.5f*h),CAVERN_WALL);}
   frustum(Frame{f.at(x,0,z),f.x,f.y,f.z},h,h+some(1.6f,3.4f),.5f*wide+.3f,.5f*wide+.3f,.2f,.2f,STEEL,.05f,.45f);
 }
 void court(const Frame& f,float hx,float hz,float eave){
   flat(f,0,.62f,0,2*hx,2*hz,STONE,0,.12f);
   if(hx<4||hz<4||care<=.2f)return;
   if(chance(.7f))stairs(f,chance(.5f)?hx-2:2-hx,chance(.5f)?hz-2:2-hz,eave+some(1,4));
   if(hx>9&&chance(.75f)){
     float w=hx*some(.7f,1.1f),deep=fminf(hz*1.1f,some(6,9));
     building(f.moved(-.5f*w+some(-.3f,.3f)*hx,0,.5f*deep+some(-.2f,.2f)*hz),w,deep,storey*(1+d.choose(2))+.6f,.5f);
   }
   for(int k=0;k<2+d.choose(3);k++){
     float s=chance(.5f)?1.f:-1.f,x=hx*some(-.8f,.8f),h=some(2.2f,3.4f),w=some(3,6.5f);
     Frame q=f.moved(x,0,s*hz);
     cut(STEEL,.02f,.4f);
     m.quad(q.at(-.5f*w,h+1,0),q.at(.5f*w,h+1,0),q.at(.5f*w,h,-s*3.4f),q.at(-.5f*w,h,-s*3.4f),CAVERN_MASS);
     crate(q,v(0,.5f*h,-s*1.6f),v(w-.4f,h,3),chance(.5f)?STEEL:STONE,0,.3f);
   }
   heap(f,hx*some(-.6f,.6f),hz*some(-.6f,.6f),some(1.6f,3.2f),1.2f,5);
   if(care>.8f)for(int k=0;k<2;k++)rope(f.at(-hx,some(6,eave),hz*some(-.8f,.8f)),f.at(hx,some(6,eave),hz*some(-.8f,.8f)),some(.6f,1.8f),.1f,4);
 }
 static Frame turned(const Frame& f,float angle){return f.tilted(Y,angle);}
 void perimeter(const Frame& f,float hx,float hz,float deep,float eave,float share){
   terrace(f.moved(-hx,0,hz),2*hx,deep,eave,share);
   terrace(turned(f,PI).moved(-hx,0,hz),2*hx,deep,eave,share);
   float inner=2*(hz-deep);
   if(inner>7)for(int s:{-1,1})terrace(turned(f,s*PI/2).moved(-(hz-deep),0,hx),inner,deep,eave,share,.12f);
 }
 void rows(const Frame& f,float hx,float hz,float eave){
   int lines=std::max(1,int(2*hz/20.5f));
   float pitch=2*hz/lines,deep=fminf(11.5f,pitch-6);
   for(int l=0;l<lines;l++){
     float z=-hz+(l+.5f)*pitch;
     Frame row=l%2?turned(f,PI).moved(-hx,0,-z+.5f*deep):f.moved(-hx,0,z+.5f*deep);
     terrace(row,2*hx,deep,eave,.18f);
     if(l==lines-1||care<=.2f)continue;
     float lane=z+.5f*pitch;
     for(int k=0;k<int(hx/5);k++)crate(level(f.at(hx*some(-.95f,.95f),.4f,lane+.3f*(pitch-deep)*(chance(.5f)?-1:1)),some(-.3f,.3f)),v(0,.9f,0),v(some(1.4f,5),some(1.2f,2.6f),some(1.2f,2)),chance(.5f)?STEEL:STONE,0,.3f);
     if(care>.8f)for(int k=0;k<3;k++){float at=hx*some(-.9f,.9f);rope(f.at(at,some(6,9),lane-.5f*(pitch-deep)),f.at(at+some(-4,4),some(6,9),lane+.5f*(pitch-deep)),some(.4f,1.4f),.12f,4);}
   }
 }
 void tenements(const Frame& f,float hx,float hz,float eave){
   int lines=std::max(1,int(2*hz/29));
   float pitch=2*hz/lines,deep=some(11,13);
   for(int l=0;l<lines;l++){
     float z=-hz+(l+.5f)*pitch,from=-hx+some(0,.2f)*hx,to=hx-some(0,.2f)*hx,h=eave*some(1.4f,2.1f);
     int parts=std::max(1,int((to-from)/24));
     for(int k=0;k<parts;k++){
       float w=(to-from)/parts;
       building(f.moved(from+w*k,0,z+.5f*deep),w,deep,h+some(-.4f,.4f)*storey,.96f);
       if(care>.2f)stairs(f,from+w*(k+.5f),z-.5f*deep-1.4f,h+3);
     }
     if(care>.2f&&l+1<lines){
       heap(f,hx*some(-.7f,.7f),z+.5f*pitch,some(3,5),2.2f,7);
       crate(f,v(hx*some(-.5f,.5f),1.9f,z+.5f*pitch),v(some(9,22),3,5),STEEL,0,.35f);
     }
   }
 }
 void sawtooth(const Frame& f,float w,float deep,float h,float lost=.16f){
   shell(f,w,deep,h);
   int teeth=std::max(2,int(w/9));
   float wide=w/teeth,rise=.46f*wide;
   flat(f,.5f*w,h-1.5f,-.5f*deep,w,deep,HOLLOW,0,.5f);
   for(int k=0;k<teeth;k++){
     V a=f.at(wide*k,h,0),b=f.at(wide*(k+1),h,0),t=f.at(wide*(k+1)-.6f,h+rise,0),in=f.z*-deep;
     cut(STONE,0,.4f);m.tri(a,b,t,CAVERN_MASS);m.tri(a+in,b+in,t+in,CAVERN_MASS);
     strut(t,t+in,.6f,.2f,.7f);
     bool gone=chance(lost);
     cut(HOLLOW,.1f,.9f);
     m.quad(b,t,t+in,b+in,CAVERN_MASS);
     int parts=care>.2f?4:1;
     float tone=some(.06f,.4f);
     for(int i=0;i<parts;i++){
       V p=in*(float(i)/parts),q=in*(float(i+1)/parts);
       if((gone&&chance(.7f))||chance(.5f*lost)){for(int j=0;j<3;j++){V e=mix(p,q,(j+.5f)/3);strut(a+e,t+e,.4f,.1f,.6f);}continue;}
       m.seed=keyed(STEEL,tone+some(-.05f,.05f));
       m.quad(a+p,t+p,t+q,a+q,CAVERN_MASS);
     }
   }
 }
 void vault(const Frame& f,float w,float deep,float h,float lost=.3f){
   shell(f,w,deep,h);
   constexpr int steps=7;
   int bays=std::max(3,int(w/5.5f));
   auto arc=[&](int k,float x,float grown){float a=PI*k/steps;return f.at(x,h+sinf(a)*(.44f*deep+grown),-.5f*deep+cosf(a)*(.5f*deep+grown));};
   for(int i=0;i<=bays;i++){float x=w*i/bays;for(int k=0;k<steps;k++)strut(arc(k,x,.15f),arc(k+1,x,.15f),.6f,.1f,.6f);}
   int hurt=d.choose(bays);
   for(int i=0;i<bays;i++)for(int k=0;k<steps;k++){
     if(chance(abs(i-hurt)<2?.8f:lost*.4f))continue;
     cut(k==3?HOLLOW:STEEL,.04f,.4f);
     float a=w*i/bays,b=w*(i+1)/bays;
     m.quad(arc(k,a,0),arc(k,b,0),arc(k+1,b,0),arc(k+1,a,0),CAVERN_MASS);
   }
   for(int s=0;s<2;s++)if(s!=int(hurt*2/bays))for(int k=0;k<steps;k++){cut(HOLLOW,0,.8f);m.tri(f.at(s?w:0,h,-.5f*deep),arc(k,s?w:0,0),arc(k+1,s?w:0,0),CAVERN_MASS);}
   flat(f,.5f*w,1,-.5f*deep,w,deep,STONE,.1f,.5f);
   heap(f,w*(hurt+.5f)/bays,-.5f*deep,.3f*deep,2.4f,9);
 }
 void chimney(V foot,float high,float r,bool broken=false){
   int rim=care>.2f?14:8;
   column(foot-Y*4,foot+Y*(.09f*high),1.5f*r,1.35f*r,STONE,8,.1f,.4f);
   column(foot+Y*(.09f*high),foot+Y*high,r,(broken?.84f:.62f)*r,STONE,rim,.04f,.4f);
   if(care<=.2f)return;
   for(int i=1;i<6;i++){float t=.09f+.91f*i/6;column(foot+Y*(high*t),foot+Y*(high*t+.8f),r*mix(1.f,broken?.84f:.62f,t)+.22f,r*mix(1.f,broken?.84f:.62f,t)+.22f,STEEL,rim,0,.4f);}
   if(broken){for(int k=0;k<7;k++){float a=2*PI*k/7;crate(level(foot+v(cosf(a),0,sinf(a))*(.78f*r)+Y*high,PI/2-a),v(0,some(0,1.8f),0),v(.7f*r,some(1.5f,5),.5f),STONE,.1f,.5f);}}
   else column(foot+Y*(high-1.8f),foot+Y*(high+.6f),.84f*r,.88f*r,STONE,rim,.2f,.5f);
 }
};
}
