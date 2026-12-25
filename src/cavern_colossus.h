#pragma once
#include "cavern_kit.h"
#include "cavern_life_layout.h"

namespace cavern {
struct Tier{float y,core,nose;};
constexpr Tier tiers[]={
 {-14,68,84},{24,65,80},{45,60,73},{78,55.5f,67.5f},{110,52,64},{140,50,61.5f},{166,48,59.5f},{194,46.5f,58},{222,45,56.5f},{242,44,55},
 {272,42.5f,53.5f},{302,42,53},{328,42,53},{364,42.5f,54},{400,44,57},{430,47,62},{458,53,71},{486,61,82},{514,71,94},{544,82,107}};
constexpr int storeyed=int(sizeof(tiers)/sizeof(Tier))-1,crownFrom=15;
constexpr const char* programme[storeyed]={
 "ooooooo","PPPPPPP","PGAPMGP","GPMGPLP","PLPMGPG",".......","PWGPWMP","MWPLWGW",".......","WWTTPWM","GWTTWMW",".......","PWTPWPW","LPWGWMP",".......",
 "LWPLWPL","PLWPLWP","WPLWPLW","PLPPLPP"};
constexpr float woundLow=247,woundHigh=361,woundFrom=-2.53f,woundTo=-1.68f,pyreAt=-1.98f,pyreY=292;

struct Colossus : Mason{
 static constexpr int blades=13,shown=7;
 static constexpr float turn=2*PI/blades,first=-2.585f,facing=-1.86f;
 float top;
 Colossus(Mesh& mesh,float height):Mason(mesh,52163u,1),top(height){}
 static V spoke(float a,float out,float y){return v(cosf(a)*out,y,sinf(a)*out);}
 static Frame radial(float a,float out,float y){return level(spoke(a,out,y),PI/2-a);}
 static float bayAt(int j){return first+(j-1.5f)*turn;}
 static float bladeAt(int i){return first+(i-2)*turn;}
 static bool major(int i){return i%2==0;}
 static float girth(int i){return major(i)?3.2f:2.3f;}
 static bool inView(float a){float d=a-facing;d-=2*PI*floorf(d/(2*PI)+.5f);return fabsf(d)<1.83f;}
 static float coreAt(float y){
   for(int k=0;k<storeyed;k++)if(y<tiers[k+1].y)return mix(tiers[k].core,tiers[k+1].core,sat((y-tiers[k].y)/(tiers[k+1].y-tiers[k].y)));
   return tiers[storeyed].core;
 }
 static bool gone(float a,float y){
   float t=(a-woundFrom)/(woundTo-woundFrom),u=(y-woundLow)/(woundHigh-woundLow);
   return t>0&&t<1&&u>0&&u<1;
 }

 void tile(const Frame& f,V c,V size,int skin,float tone,U mat=CAVERN_MASS){
   m.seed=keyed(skin,tone);
   V o=f.at(c.x,c.y,c.z),x=f.x*(size.x*.5f),y=f.y*(size.y*.5f),z=f.z*(size.z*.5f);
   m.panel(o+z,x,y,mat);m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);m.panel(o-y,x,z,mat);
 }
 void board(const Frame& f,V c,float w,float h,int skin,float tone,U mat=CAVERN_MASS){
   m.seed=keyed(skin,tone);m.panel(f.at(c.x,c.y,c.z),f.x*(.5f*w),f.y*(.5f*h),mat);
 }
 void stick(V a,V b,float w,int skin,float tone){m.seed=keyed(skin,tone);bar(a,b,w,CAVERN_MASS);}
 float ember(float level){return (d.choose(22)+fminf(.99f,level))/37;}
 void coals(float level){
   float left=level>1?level-1:level,key=0,least=1;
   for(int k=0;k<22;k++){float own=(k+fminf(.99f,left))/37,hue=19*own-floorf(19*own);if(hue<least){least=hue;key=own;}}
   m.seed=traced(level>1?CRACK:ROOM,key);
 }
 void aglow(float level){m.seed=traced(level>1?CRACK:ROOM,ember(level>1?level-1:level));}

 void pit(const Frame& f,float w,float h,float deep,int skin,float tone,U back=CAVERN_MASS){
   m.seed=keyed(skin,tone);
   V o=f.at(0,.5f*h,-.5f*deep),x=f.x*(.5f*w),y=f.y*(.5f*h),z=f.z*(.5f*deep);
   m.panel(o+x,y,z,CAVERN_MASS);m.panel(o-x,z,y,CAVERN_MASS);m.panel(o+y,z,x,CAVERN_MASS);m.panel(o-y,x,z,CAVERN_MASS);
   m.panel(o-z,x,y,back);
 }
 void railing(const Frame& f,float x0,float x1,float y,float z,float tone,float lost=.12f){
   int posts=std::max(1,int(fabsf(x1-x0)/2.3f));
   for(int k=0;k<posts;k++){
     float a=mix(x0,x1,float(k)/posts),b=mix(x0,x1,float(k+1)/posts);
     stick(f.at(a,y,z),f.at(a,y+1.25f,z),.22f,STEEL,tone);
     if(chance(lost))continue;
     stick(f.at(a,y+1.25f,z),f.at(b,y+1.25f,z),.24f,STEEL,tone);stick(f.at(a,y+.62f,z),f.at(b,y+.62f,z),.14f,STEEL,tone);
   }
 }
 void ladder(const Frame& f,float x,float y,float h,float z){
   for(int s:{-1,1})stick(f.at(x+.42f*s,y,z),f.at(x+.42f*s,y+h,z),.16f,STEEL,.5f);
   for(float u=.5f;u<h;u+=.95f)stick(f.at(x-.42f,y+u,z),f.at(x+.42f,y+u,z),.12f,STEEL,.5f);
   for(float u=2.5f;u<h;u+=2.6f){
     stick(f.at(x-.55f,y+u,z),f.at(x-.4f,y+u,z+.95f),.12f,STEEL,.4f);stick(f.at(x+.55f,y+u,z),f.at(x+.4f,y+u,z+.95f),.12f,STEEL,.4f);
     stick(f.at(x-.4f,y+u,z+.95f),f.at(x+.4f,y+u,z+.95f),.12f,STEEL,.4f);
   }
 }
 void riser(const Frame& f,float x,float y0,float y1,float r,float tone){
   m.seed=keyed(STEEL,tone);m.tube(f.at(x,y0,r+.5f),f.at(x,y1,r+.5f),r,r,CAVERN_MASS,r>.6f?10:7);
   float pitch=r>.9f?7.4f:5.2f;
   for(float y=y0+some(1,pitch);y<y1-.6f;y+=pitch){
     m.seed=keyed(STEEL,tone+.25f);m.tube(f.at(x,y,r+.5f),f.at(x,y+.34f*r+.2f,r+.5f),1.3f*r,1.3f*r,CAVERN_MASS,r>.6f?10:7);
     if(chance(.6f))tile(f,v(x,y+.5f*pitch,.35f*r),v(2.9f*r,.4f,.9f*r+.6f),STONE,.3f);
   }
 }
 void studs(const Frame& f,float w,float h){
   for(int s:{-1,0,1})stick(f.at(.36f*w*s,-.5f*h,.1f),f.at(.36f*w*s,.5f*h,.1f),.32f,STEEL,.35f);
   for(float t:{-.22f,.24f})stick(f.at(-.5f*w,t*h,.18f),f.at(.5f*w,t*h,.18f),.26f,STEEL,.3f);
   if(chance(.5f))trail(f.at(some(-.3f,.3f)*w,some(-.2f,.4f)*h,.3f),some(3,13),.09f);
 }
 void louvre(const Frame& f,float w,float h,float tone,float pitch=.95f){
   board(f,v(0,0,.03f),w,h,HOLLOW,.1f);
   int count=int(h/pitch);
   m.seed=keyed(STEEL,tone);
   for(int k=0;k<count;k++){
     if(chance(.06f))continue;
     float y=(k+.5f)*h/count-.5f*h,sag=chance(.05f)?some(-.5f,.5f):0;
     m.quad(f.at(-.5f*w,y-.36f*pitch+sag,.62f),f.at(.5f*w,y-.36f*pitch-sag,.62f),f.at(.5f*w,y+.3f*pitch-sag,.08f),f.at(-.5f*w,y+.3f*pitch+sag,.08f),CAVERN_MASS);
   }
   for(int s:{-1,1})tile(f,v(s*.5f*w,0,.4f),v(.45f,h+.5f,.8f),STEEL,tone+.2f);
   tile(f,v(0,.5f*h,.45f),v(w+.9f,.45f,.95f),STEEL,tone+.25f);tile(f,v(0,-.5f*h,.45f),v(w+.9f,.45f,.95f),STEEL,tone+.2f);
 }
 void fan(const Frame& f,float r,float tone){
   constexpr int n=18;
   board(f,v(0,0,.05f),2.1f*r,2.1f*r,HOLLOW,.05f);
   auto rim=[&](int i,float out,float z){float a=2*PI*i/n;return f.at(cosf(a)*out,sinf(a)*out,z);};
   m.seed=keyed(STEEL,tone);
   for(int i=0;i<n;i++){
     m.quad(rim(i,r,1.5f),rim(i+1,r,1.5f),rim(i+1,1.14f*r,1.5f),rim(i,1.14f*r,1.5f),CAVERN_MASS);
     m.quad(rim(i,r,1.5f),rim(i+1,r,1.5f),rim(i+1,.94f*r,.1f),rim(i,.94f*r,.1f),CAVERN_MASS);
     m.quad(rim(i,1.14f*r,1.5f),rim(i+1,1.14f*r,1.5f),rim(i+1,1.14f*r,0),rim(i,1.14f*r,0),CAVERN_MASS);
   }
   float set=some(0,1);
   for(int i=0;i<6;i++){
     if(chance(.15f))continue;
     Frame b=f.tilted(Z,2*PI*(i+set)/6).moved(0,.52f*r,.6f).tilted(Y,.6f);
     tile(b,rgb(0),v(.44f*r,.84f*r,.14f),STEEL,tone-.2f);
   }
   tile(f,v(0,0,.8f),v(.34f*r,.34f*r,.8f),STEEL,tone+.1f);
   for(int s:{-1,1})stick(f.at(-r*s*.72f,-.72f*r,1.45f),f.at(r*s*.72f,.72f*r,1.45f),.3f,STEEL,tone+.2f);
 }

 void cladding(const Frame& f,float w,float h,int skin,float tone,float lost){
   board(f,v(0,.5f*h,-.25f),w,h,HOLLOW,.15f);
   int rows=std::max(1,int(h/5.4f+.5f));
   float high=h/rows;
   for(int r=0;r<rows;r++){
     int cols=std::max(2,int(w/some(3.6f,6.f)+.5f));
     float wide=w/cols,shade=tone+some(-.1f,.1f);
     for(int k=0;k<cols;k++){
       Frame g=f.moved((k+.5f)*wide-.5f*w,(r+.5f)*high,0);
       if(chance(lost)){studs(g,wide,high);continue;}
       if(chance(.045f))g=g.tilted(Z,some(-.09f,.09f)).tilted(X,some(0,.12f));
       float proud=some(.3f,.55f)+(chance(.2f)?some(.3f,.8f):0),own=shade+some(-.2f,.18f),pick=d();
       tile(g,v(0,0,.5f*proud-.25f),v(wide-.26f,high-.26f,proud+.5f),skin,own);
       if(pick<.3f){int ribs=1+d.choose(3);for(int i=0;i<ribs;i++)tile(g,v(wide*((i+.5f)/ribs-.5f),0,proud+.12f),v(.3f,high-.7f,.36f),skin,own+.12f);}
       else if(pick<.42f)tile(g,v(some(-.15f,.15f)*wide,some(-.2f,.2f)*high,proud+.1f),v(.42f*wide,.36f*high,.3f),STEEL,own-.15f);
       else if(pick<.5f)for(int i=0;i<4;i++)tile(g,v(0,high*(.09f*i-.14f),proud+.02f),v(.6f*wide,.2f,.24f),HOLLOW,.1f);
       else if(pick<.55f)tile(g.tilted(Z,some(-.12f,.12f)),v(some(-.6f,.6f),some(-.8f,.8f),proud+.2f),v(some(1.8f,3.4f),some(2,4.2f),.3f),chance(.5f)?STEEL:STONE,own+.25f);
       else if(pick<.62f){tile(g,v(0,.3f*high,proud+.5f),v(1.1f,.9f,1.1f),STEEL,.4f);trail(g.at(0,.2f*high,proud+.6f),some(3,16),.1f);}
     }
   }
 }
 void slots(const Frame& f,float w,float h,float tone){
   int count=w>13?3:2;
   float wide=w/count;
   for(int k=0;k<count;k++){
     Frame g=f.moved((k+.5f)*wide-.5f*w,0,0);
     float clear=wide-1.7f;
     Frame in=g.moved(0,1.2f,0);
     pit(in,clear,h-2.4f,1.7f,STONE,tone-.25f,CAVERN_MASS);
     float dusk=keyed(ROCK,some(.12f,.42f));
     int parts=std::max(1,int((h-2.4f)/7.2f+.5f));
     for(int i=0;i<parts;i++){
       float a=(h-2.4f)*i/parts,b=(h-2.4f)/parts;
       if(chance(.12f)){m.seed=keyed(STEEL,.3f);m.panel(in.at(0,a+.5f*b,-1.2f),in.x*(.5f*clear),in.y*(.5f*b),CAVERN_MASS);}
       else{m.seed=dusk;m.panel(in.at(0,a+.5f*b,-1.6f),in.x*(.5f*clear),in.y*(.5f*b),CAVERN_WALL);}
     }
     for(int i=1;i<parts;i++)tile(in,v(0,(h-2.4f)*i/parts,-.75f),v(clear,.55f,1.5f),STEEL,tone);
     for(int i=1;i<3;i++)tile(in,v(clear*(i/3.f-.5f),.5f*(h-2.4f),-1.3f),v(.24f,h-2.4f,.5f),STEEL,tone-.1f);
   }
   for(int k=0;k<=count;k++)tile(f,v(k*wide-.5f*w,.5f*h,.1f),v(1.7f,h,1.4f),STONE,tone+.12f);
   for(int k=0;k<=count;k++)tile(f,v(k*wide-.5f*w,.5f*h,.95f),v(.6f,h-2,.5f),STEEL,tone);
   for(float y:{.6f,h-.6f})tile(f,v(0,y,.2f),v(w,1.2f,1.7f),STONE,tone+.05f);
 }
 void chamber(const Frame& f,float w,float h,float deep,float level){
   aglow(level);m.panel(f.at(0,.5f*h,-deep),f.x*(.5f*w),f.y*(.5f*h),CAVERN_LIFE);
   aglow(level*.6f);m.panel(f.at(0,h-.05f,-.6f*deep),f.x*(.5f*w),f.z*(.4f*deep),CAVERN_LIFE);
   aglow(level*.45f);m.panel(f.at((chance(.5f)?.49f:-.49f)*w,.5f*h,-.6f*deep),f.y*(.5f*h),f.z*(.4f*deep),CAVERN_LIFE);
   float x=some(-.3f,.3f)*w;
   tile(f,v(x,.42f*h,-deep+.7f),v(.24f*w,.84f*h,1),HOLLOW,.1f);
   tile(f,v(-x,.2f*h,-.6f*deep),v(.3f*w,.4f*h,1),HOLLOW,.1f);
   for(int k=1;k<3;k++)stick(f.at(w*(k/3.f-.5f),0,-.1f),f.at(w*(k/3.f-.5f),h,-.1f),.2f,STEEL,.1f);
 }
 void galleries(const Frame& f,float w,float h,float deep,float tone,float lit){
   pit(f,w,h,deep,STONE,tone-.3f,CAVERN_MASS);
   int floors=std::max(2,int(h/4.3f+.3f)),posts=1+int(w/5.4f);
   float step=h/floors,wide=w/posts;
   for(int k=0;k<=posts;k++){
     float x=fminf(.5f*w-.4f,fmaxf(-.5f*w+.4f,k*wide-.5f*w));
     tile(f,v(x,.5f*h,-.3f),v(.8f,h,.8f),STONE,tone+.1f);
   }
   for(int i=0;i<=floors;i++){
     float y=i*step;
     bool open=i>0&&i<floors&&chance(.08f);
     if(open){
       for(int k=0;k<3;k++)stick(f.at(w*some(-.45f,.45f),y,-deep),f.at(w*some(-.45f,.45f),y-some(0,1.4f),some(-2.4f,.4f)),.26f,STEEL,.4f);
       trail(f.at(w*some(-.3f,.3f),y,-.4f),some(5,18),.11f);
     }else{
       tile(f,v(0,y,.45f-.5f*deep),v(w,.5f,deep+.9f),STONE,tone+some(-.05f,.15f));
       tile(f,v(0,y-.55f,.55f),v(w,.6f,.35f),STEEL,tone);
     }
     if(i==floors)break;
     for(int k=0;k<posts;k++){
       float x=(k+.5f)*wide-.5f*w,pick=d();
       if(!open){
         if(pick<.26f)tile(f,v(x,y+.85f,.62f),v(wide-.9f,1.2f,.22f),chance(.5f)?STEEL:STONE,tone+some(-.3f,.2f));
         else if(pick<.8f)railing(f,x-.5f*wide,x+.5f*wide,y+.25f,.65f,.5f);
       }
       float back=d();
       if(chance(lit))chamber(f.moved(x,y+.25f,-deep*.45f),wide-.8f,step-.6f,.5f*deep,some(.4f,1.1f));
       else if(back<.34f)board(f,v(x+some(-.8f,.8f),y+1.7f,-deep+.06f),some(1.3f,2.6f),2.8f,HOLLOW,.1f);
       else if(back<.52f){float a=some(1.4f,2.8f);tile(f,v(x+some(-.8f,.8f),y+.25f+.5f*a,-.55f*deep),v(some(1.4f,3.2f),a,some(1,2.2f)),chance(.5f)?STEEL:HOLLOW,some(.1f,.6f));}
       else if(back<.62f)tile(f,v(x,y+.5f*step,-.5f*deep),v(.35f,step,deep),STONE,tone-.2f);
       else if(back<.7f){tile(f.tilted(X,0),v(x,y+step-1.2f,.9f),v(wide-1.2f,.16f,1.6f),STEEL,tone);}
     }
   }
 }
 void works(const Frame& f,float w,float h,float tone){
   cladding(f,w,h,STEEL,tone-.2f,.16f);
   float x=-.5f*w+some(1,2);
   while(x<.5f*w-1){
     float r=chance(.3f)?some(1,1.7f):some(.28f,.7f);
     x+=r;
     if(x>.5f*w-r)break;
     float lo=chance(.3f)?h*some(.1f,.5f):0,hi=chance(.3f)?h*some(.6f,.95f):h;
     riser(f,x,lo,hi,r,tone+some(-.2f,.3f));
     for(float y:{lo,hi})if(y>0&&y<h){m.seed=keyed(STEEL,tone);m.tube(f.at(x,y,r+.5f),f.at(x,y,-.4f),r*1.05f,r*1.05f,CAVERN_MASS,8);}
     x+=r+(chance(.25f)?some(1.6f,3.2f):some(.25f,.8f));
   }
   float y=h*some(.3f,.6f);
   tile(f,v(0,y,2.4f),v(w,.35f,2.2f),STEEL,.45f);railing(f,-.5f*w,.5f*w,y+.15f,3.4f,.5f);
   for(int k=0;k<4;k++){float a=w*((k+.5f)/4-.5f);stick(f.at(a,y-2.6f,.4f),f.at(a,y-.2f,3.2f),.3f,STEEL,.4f);}
   float tank=some(1.7f,2.4f),at=w*some(-.25f,.25f),base=h*some(.66f,.76f);
   m.seed=keyed(STEEL,tone+.2f);m.tube(f.at(at-3.6f,base,tank+1.2f),f.at(at+3.6f,base,tank+1.2f),tank,tank,CAVERN_MASS,12);
   for(int s:{-1,1})tile(f,v(at+2.2f*s,base-tank,1.4f),v(.6f,1.4f,3),STONE,.4f);
   ladder(f,w*(chance(.5f)?.42f:-.42f),y,h-y,1.9f);
 }
 void slats(const Frame& f,float w,float h,float tone){
   int cols=w>12?3:2,rows=std::max(1,int(h/13));
   board(f,v(0,.5f*h,-.2f),w,h,STONE,tone-.2f);
   for(int i=0;i<cols;i++)for(int k=0;k<rows;k++){
     float wide=w/cols,high=h/rows;
     Frame g=f.moved((i+.5f)*wide-.5f*w,(k+.5f)*high,0);
     if(chance(.22f))fan(g,fminf(.4f*wide,.4f*high),tone);
     else louvre(g,wide-1.5f,high-1.8f,tone+some(-.2f,.2f));
   }
   for(int i=0;i<=cols;i++)tile(f,v(w*(float(i)/cols-.5f),.5f*h,.5f),v(.9f,h,1.5f),STONE,tone+.15f);
   for(int k=1;k<rows;k++)tile(f,v(0,h*k/rows,.45f),v(w,.8f,1.3f),STONE,tone+.1f);
 }
 template<class Inside> void archway(const Frame& f,float half,float spring,float deep,int skin,float tone,Inside inside){
   constexpr int n=8;
   auto edge=[&](int k,float out){float a=PI*(1-float(k)/n);return v((half+out)*cosf(a),spring+(half+out)*sinf(a),0);};
   auto on=[&](V p,float z){return f.at(p.x,p.y,z);};
   for(int k=0;k<n;k++){
     V a=edge(k,0),b=edge(k+1,0),c=edge(k,.9f),e=edge(k+1,.9f);
     inside(on(a,0),on(b,0),on(b,-deep),on(a,-deep));
     m.seed=keyed(skin,tone+(k%2?.12f:-.05f));
     m.quad(on(a,.35f),on(b,.35f),on(e,.35f),on(c,.35f),CAVERN_MASS);m.quad(on(c,.35f),on(e,.35f),on(e,-.3f),on(c,-.3f),CAVERN_MASS);
     m.quad(on(a,.35f),on(b,.35f),on(b,0),on(a,0),CAVERN_MASS);
   }
   for(int s:{-1,1})inside(f.at(s*half,0,0),f.at(s*half,spring,0),f.at(s*half,spring,-deep),f.at(s*half,0,-deep));
   for(int s:{-1,1})tile(f,v(s*(half+.5f),.5f*spring,0),v(1,spring,.8f),skin,tone+.05f);
 }
 void spandrel(const Frame& f,float x0,float x1,float half,float spring,float h,int skin,float tone){
   constexpr int n=8;
   m.seed=keyed(skin,tone);
   auto face=[&](float a,float b,float c,float e){m.quad(f.at(a,c,0),f.at(b,e,0),f.at(b,h,0),f.at(a,h,0),CAVERN_MASS);};
   face(x0,-half,0,0);face(half,x1,0,0);
   for(int k=0;k<n;k++){float a=PI*(1-float(k)/n),b=PI*(1-float(k+1)/n);face(half*cosf(a),half*cosf(b),spring+half*sinf(a),spring+half*sinf(b));}
 }
 void mouth(const Frame& f,float half,float spring,float deep,float heat){
   archway(f,half,spring,deep,STONE,.45f,[&](V a,V b,V c,V e){
     constexpr float cuts[]={0,.34f,.6f,.82f,1};
     for(int s=0;s<4;s++){
       V p=mix(a,e,cuts[s]),q=mix(b,c,cuts[s]),u=mix(b,c,cuts[s+1]),w=mix(a,e,cuts[s+1]);
       if(s==0||heat<=0){m.seed=keyed(STONE,.3f);m.quad(p,q,u,w,CAVERN_MASS);}
       else{aglow(heat*(s==1?.3f:s==2?.85f:1.75f));m.quad(p,q,u,w,CAVERN_LIFE);}
     }
   });
   float tall=spring+half;
   board(f,v(0,.5f*tall,-deep-.02f),2*half,tall,HOLLOW,.05f);
   if(heat>0){
     m.seed=fitting(FURNACE);m.panel(f.at(0,.3f*tall,-deep+.3f),f.x*(.74f*half),f.y*(.24f*tall),CAVERN_LAMP);
     aglow(heat*.9f);m.panel(f.at(0,.05f,-.62f*deep),f.x*half,f.z*(.38f*deep),CAVERN_LIFE);
   }
   for(int s=-2;s<=2;s++)stick(f.at(.37f*half*s,0,-deep+1.2f),f.at(.37f*half*s,.62f*tall,-deep+1.2f),.3f,STEEL,.1f);
   for(float t:{.14f,.36f,.6f})stick(f.at(-half,t*tall,-deep+1.1f),f.at(half,t*tall,-deep+1.1f),.34f,STEEL,.1f);
   if(chance(.7f)){m.seed=keyed(STEEL,.2f);V p=f.at(some(-.4f,.4f)*half,.1f,-.35f*deep);m.tube(p,p+Y*1.9f,1.2f,1.5f,CAVERN_MASS,9);}
 }
 void arcade(const Frame& f,float w,float h,float tone,float heat){
   int count=std::max(1,int(w/7.5f));
   float wide=w/count,half=.36f*wide,spring=fminf(.52f*h,h-half-3.4f);
   for(int k=0;k<count;k++){
     Frame g=f.moved((k+.5f)*wide-.5f*w,0,0);
     spandrel(g,-.5f*wide,.5f*wide,half,spring,h,STONE,tone);
     mouth(g,half,spring,7,heat>0&&chance(.75f)?heat:0);
     tile(g,v(-.5f*wide,.5f*h,.5f),v(1.4f,h,1.3f),STONE,tone+.15f);
     tile(g,v(0,h-1.6f,.4f),v(.5f*wide,1.5f,.8f),STEEL,tone);
   }
   tile(f,v(.5f*w,.5f*h,.5f),v(1.4f,h,1.3f),STONE,tone+.15f);
   tile(f,v(0,spring+half+1.5f,.4f),v(w,.6f,1),STONE,tone+.1f);
 }
 void cornice(const Frame& f,float w,float out,float tone,bool walk){
   tile(f,v(0,-.5f,.5f*out-1),v(w,1,out+2),STONE,tone+.12f);
   tile(f,v(0,-1.35f,.35f*out-1),v(w,.7f,.7f*out+2),STEEL,tone-.1f);
   int count=std::max(2,int(w/2.7f));
   for(int k=0;k<count;k++){
     float x=w*((k+.5f)/count-.5f);
     m.seed=keyed(STONE,tone);
     V a=f.at(x-.3f,-1.5f,0),b=f.at(x-.3f,-1.5f,.86f*out),c=f.at(x-.3f,-1.6f-1.1f*out,0),s=f.x*.6f;
     m.tri(a,b,c,CAVERN_MASS);m.tri(a+s,c+s,b+s,CAVERN_MASS);m.quad(b,b+s,c+s,c,CAVERN_MASS);
   }
   if(walk)railing(f,-.5f*w,.5f*w,0,out-.3f,.6f);
   for(int k=0;k<2;k++)if(chance(.4f))trail(f.at(some(-.45f,.45f)*w,-1.4f,.9f*out),some(5,26),.12f);
 }
 void bay(int k,int j){
   float a=bayAt(j),y0=tiers[k].y,y1=tiers[k+1].y,h=y1-y0;
   bool crown=k>=crownFrom;
   float c=crown?mix(tiers[k].core,tiers[k+1].core,.8f):.5f*(tiers[k].core+tiers[k+1].core);
   Frame f=radial(a,c,y0);
   float w=2*c*tanf(.5f*turn)-5;
   if(j>=shown||!inView(a)){board(f,v(0,.5f*h,0),w+3,h,STONE,.4f);return;}
   float tone=some(.35f,.75f)+.2f*sat(cosf(a-2.6f));
   switch(programme[k][j]){
   case 'P':cladding(f,w,h,chance(.6f)?STONE:STEEL,tone,.07f);break;
   case 'G':galleries(f,w,h,4.6f,tone,.035f);break;
   case 'W':slots(f,w,h,tone);break;
   case 'M':works(f,w,h,tone);break;
   case 'L':slats(f,w,h,tone);break;
   case 'A':arcade(f,w,h,tone,0);break;
   case 'o':break;
   default:return;
   }
   if(crown){
     float inner=(k==crownFrom?tiers[k].core-4:mix(tiers[k-1].core,tiers[k].core,.8f)-2)-c;
     m.seed=keyed(STONE,.45f);
     m.quad(f.at(-.5f*w-1,0,.2f),f.at(.5f*w+1,0,.2f),f.at(.5f*w+1,0,inner),f.at(-.5f*w-1,0,inner),CAVERN_MASS);
     for(int i=0;i<5;i++){float x=w*((i+.5f)/5-.5f);tile(f,v(x,-.7f,.5f*inner),v(.7f,1.4f,-inner),STEEL,.4f);}
     tile(f,v(0,-.3f,.6f),v(w+1,2.2f,1.8f),STONE,tone+.15f);
   }else if(k>1)cornice(f.moved(0,h,0),w+1,chance(.4f)?2.6f:1.5f,tone,k==3||k==6||k==9||k==13);
 }

 void web(const Frame& f,float t,int s,float y0,float y1,float in,float r0,float r1,float tone){
   Frame g{f.o,f.z,f.y,f.x*float(s)};
   auto at=[&](float u,float y,float z=0){float r=mix(r0,r1,(y-y0)/(y1-y0));return g.at(mix(in,r,u),y,t+z);};
   m.seed=keyed(STONE,tone);
   m.quad(at(0,y0),at(1,y0),at(1,y1),at(0,y1),CAVERN_MASS);
   int rows=std::max(2,int((y1-y0)/6.8f+.5f));
   for(float u:{.04f,.95f})stick(at(u,y0),at(u,y1),1.1f,STONE,tone+.16f);
   for(int k=0;k<rows;k++){
     float a=mix(y0,y1,(k+.06f)/rows),b=mix(y0,y1,(k+.94f)/rows),pick=d(),own=tone+some(-.2f,.12f);
     stick(at(0,a),at(1,a),.8f,STONE,tone+.1f);
     if(pick<.45f){
       m.seed=keyed(STONE,own);
       V p=at(.14f,a+.9f,.42f),q=at(.86f,a+.9f,.42f),u=at(.86f,b-.6f,.42f),w=at(.14f,b-.6f,.42f),drop=g.z*-.45f;
       m.quad(p,q,u,w,CAVERN_MASS);m.quad(p,q,q+drop,p+drop,CAVERN_MASS);m.quad(q,u,u+drop,q+drop,CAVERN_MASS);m.quad(u,w,w+drop,u+drop,CAVERN_MASS);m.quad(w,p,p+drop,w+drop,CAVERN_MASS);
     }else if(pick<.62f)stick(at(.1f,a+.5f,.1f),at(.92f,b,.1f),.55f,STEEL,own);
     else if(pick<.74f){stick(at(.1f,a+.5f,.1f),at(.92f,b,.1f),.45f,STEEL,own);stick(at(.1f,b,.1f),at(.92f,a+.5f,.1f),.45f,STEEL,own);}
     else if(pick<.86f){Frame q{at(.5f,.5f*(a+b)),g.x,g.y,g.z};board(q,v(0,0,.06f),.55f*(.5f*(r0+r1)-in),.62f*(b-a),HOLLOW,.1f);studs(q,.55f*(.5f*(r0+r1)-in),.62f*(b-a));}
     else{Frame q{at(.5f,.5f*(a+b)),g.x,g.y,g.z};tile(q,v(some(-1.5f,1.5f),0,.6f),v(some(1.6f,3),some(1.6f,3.4f),1.2f),STEEL,some(.3f,.8f));}
   }
 }
 void blade(int i){
   float a=bladeAt(i),t=girth(i);
   Frame f=radial(a,0,0);
   bool seen=inView(a);
   for(int k=0;k<storeyed;k++){
     float y0=tiers[k].y,y1=tiers[k+1].y,less=major(i)?0:3.4f,r0=tiers[k].nose-less,r1=tiers[k+1].nose-less,in=fminf(tiers[k].core,tiers[k+1].core)-2.5f,wide=t+(k<2?1.3f:0);
     if(i==4&&k<2)continue;
     if(gone(a,.5f*(y0+y1)))continue;
     float tone=some(.5f,.9f)-(k<3&&(i<2||i>5)?.4f:0);
     m.seed=keyed(STONE,tone);
     m.quad(f.at(-wide,y0,r0),f.at(wide,y0,r0),f.at(wide,y1,r1),f.at(-wide,y1,r1),CAVERN_MASS);
     if(!seen){for(int s:{-1,1})m.quad(f.at(s*wide,y0,in),f.at(s*wide,y0,r0),f.at(s*wide,y1,r1),f.at(s*wide,y1,in),CAVERN_MASS);continue;}
     for(int s:{-1,1})web(f,wide,s,y0,y1,in,r0,r1,tone);
     spine(f,wide,y0,y1,r0,r1,tone,(i*5+k/3)%4);
     float r=fmaxf(r1,k+2<=storeyed?tiers[k+1].nose-less:r1);
     tile(f,v(0,y1-.7f,.5f*(r+in)+.7f),v(2*wide+1.9f,1.4f,r-in+1.6f),STONE,tone+.12f);
     tile(f,v(0,y1-1.9f,.5f*(r+in)+.2f),v(2*wide+1,.9f,r-in+.8f),STEEL,tone-.2f);
     if(chance(.35f))trail(f.at(some(-1,1)*wide,y1-1.4f,r+1.4f),some(8,34),.14f);
   }
 }
 void spine(const Frame& f,float t,float y0,float y1,float r0,float r1,float tone,int style){
   auto at=[&](float x,float y,float z){return f.at(x,y,mix(r0,r1,(y-y0)/(y1-y0))+z);};
   for(int s:{-1,1}){m.seed=keyed(STONE,tone+.2f);m.tube(at(s*(t-.35f),y0,.15f),at(s*(t-.35f),y1-1.4f,.15f),.8f,.8f,CAVERN_MASS,8);}
   int rows=std::max(2,int((y1-y0)/5.6f));
   for(int k=0;k<rows;k++){float y=mix(y0,y1,(k+.5f)/rows);if(!chance(.1f))stick(at(-t+.6f,y,.15f),at(t-.6f,y,.15f),.6f,style?STEEL:STONE,tone);}
   if(style==0)for(int s:{-1,0,1}){m.seed=keyed(STEEL,tone+.1f*s);m.tube(at(.42f*t*s,y0,.75f),at(.42f*t*s,y1,.75f),.2f*t,.2f*t,CAVERN_MASS,8);}
   else if(style==1){
     for(int s:{-1,1})stick(at(.5f*s,y0,.7f),at(.5f*s,y1,.7f),.34f,STEEL,.6f);
     for(float y=y0+1.2f;y<y1;y+=2.4f)stick(at(-.5f,y,.7f),at(.5f,y,.7f),.4f,STEEL,.5f);
     for(float y=y0+3;y<y1;y+=9.5f){tile(f,v(0,y,mix(r0,r1,(y-y0)/(y1-y0))+1.3f),v(1.7f*t,.25f,1.9f),STEEL,.5f);railing(f,-.85f*t,.85f*t,y+.1f,mix(r0,r1,(y-y0)/(y1-y0))+2.2f,.5f,0);}
   }else if(style==2){
     int parts=std::max(1,int((y1-y0)/8.5f));
     for(int k=0;k<parts;k++){
       float y=mix(y0,y1,(k+.5f)/parts),high=(y1-y0)/parts-.5f;
       if(chance(.12f))continue;
       tile(f,v(0,y,mix(r0,r1,(y-y0)/(y1-y0))+.35f),v(1.35f*t,high,1.3f),STONE,tone+some(-.2f,.2f));
       if(chance(.5f))tile(f,v(0,y+some(-.2f,.2f)*high,mix(r0,r1,(y-y0)/(y1-y0))+1.1f),v(.7f*t,.34f*high,.4f),chance(.5f)?HOLLOW:STEEL,.3f);
     }
   }else{
     m.seed=keyed(STEEL,tone);m.tube(at(0,y0,.42f*t),at(0,y1,.42f*t),.46f*t,.46f*t,CAVERN_MASS,12);
     for(float y=y0+3;y<y1-1;y+=6.7f){m.seed=keyed(STEEL,tone+.2f);m.tube(at(0,y,.42f*t),at(0,y+.6f,.42f*t),.56f*t,.56f*t,CAVERN_MASS,12);}
   }
 }

 void deck(float from,float to,float inner,float outer,float y,float thick,int n,int skin,float tone,float lost){
   for(int i=0;i<n;i++){
     float a=mix(from,to,float(i)/n),b=mix(from,to,float(i+1)/n);
     if(chance(lost)){if(chance(.7f))trail(spoke(a,mix(inner,outer,some(.3f,.9f)),y),some(6,30),.13f);continue;}
     m.seed=keyed(skin,tone+some(-.08f,.08f));
     V p=spoke(a,inner,y),q=spoke(b,inner,y),u=spoke(a,outer,y),w=spoke(b,outer,y),drop=Y*thick;
     m.quad(p,q,w,u,CAVERN_MASS);m.quad(p-drop,u-drop*.6f,w-drop*.6f,q-drop,CAVERN_MASS);m.quad(u,w,w-drop*.6f,u-drop*.6f,CAVERN_MASS);
     m.quad(p,u,u-drop*.6f,p-drop,CAVERN_MASS);m.quad(q,q-drop,w-drop*.6f,w,CAVERN_MASS);
   }
 }
 void gusset(float a,float y,float inner,float outer,float deep,float t,float tone){
   Frame f=radial(a,0,y);
   m.seed=keyed(STONE,tone);
   V p=f.at(-t,0,inner),q=f.at(-t,0,outer),e=f.at(-t,-.16f*deep,outer),u=f.at(-t,-.62f*deep,mix(inner,outer,.34f)),w=f.at(-t,-deep,inner),s=f.x*(2*t);
   m.quad(p,q,e,u,CAVERN_MASS);m.tri(p,u,w,CAVERN_MASS);m.quad(p+s,q+s,e+s,u+s,CAVERN_MASS);m.tri(p+s,u+s,w+s,CAVERN_MASS);
   m.quad(q,q+s,e+s,e,CAVERN_MASS);m.quad(e,e+s,u+s,u,CAVERN_MASS);m.quad(u,u+s,w+s,w,CAVERN_MASS);
 }
 void parapet(float from,float to,float r,float y,float tone){
   int n=std::max(1,int((to-from)*r/4.2f));
   for(int i=0;i<n;i++){
     float a=mix(from,to,float(i)/n),b=mix(from,to,float(i+1)/n),c=.5f*(a+b),wide=(b-a)*r,pick=d();
     Frame f=radial(c,r,y);
     tile(radial(a,r,y),v(0,.9f,0),v(.5f,1.9f,.6f),STONE,tone+.2f);
     if(pick<.56f){tile(f,v(0,.75f,0),v(wide-.5f,1.35f,.26f),STEEL,tone+some(-.2f,.2f));tile(f,v(0,1.55f,0),v(wide,.24f,.5f),STONE,tone+.15f);}
     else if(pick<.86f)railing(f,-.5f*wide,.5f*wide,0,0,.6f,0);
     else if(pick<.93f)tile(f.tilted(X,some(.2f,.9f)),v(some(-.4f,.4f),.6f,0),v(wide-.8f,1.3f,.24f),STEEL,tone);
     if(chance(.1f)){Frame g=radial(a,r-.5f,y);stick(g.o,g.at(0,5.2f,0),.26f,STEEL,.3f);stick(g.at(0,5.2f,0),g.at(0,5.5f,-1.8f),.22f,STEEL,.3f);glowAt(g.at(0,5.2f,-1.8f),.5f,chance(.8f)?BULB:TUBE);}
   }
 }
 void fire(const Frame& f,float half,float tall,float heat){
   constexpr float blaze[]={1.5f,1.36f,1.08f,.66f,.3f};
   constexpr int rows=int(sizeof(blaze)/sizeof(float));
   for(int k=0;k<rows;k++){coals(heat*blaze[k]);m.panel(f.at(0,tall*(k+.5f)/rows,0),f.x*half,f.y*(.5f*tall/rows),CAVERN_LIFE);}
   for(int s:{-1,1})tile(f,v(.34f*s*half,.5f*tall,.9f),v(.75f,tall,.6f),HOLLOW,.2f);
   tile(f,v(0,.47f*tall,1.f),v(2*half,1.1f,.6f),HOLLOW,.2f);
   tile(f,v(some(-.3f,.3f)*half,.09f*tall,1.6f),v(some(.5f,.9f)*half,.18f*tall,1.2f),HOLLOW,.1f);
 }
 void furnaceHouse(const Frame& f,float w,float h,float tone,const float* heat){
   constexpr int arches=2;
   constexpr float deep=4.2f;
   float wide=w/arches,half=.345f*wide,spring=.5f*h;
   for(int k=0;k<arches;k++){
     Frame g=f.moved((k+.5f)*wide-.5f*w,0,0);
     bool lit=heat[k]>0;
     spandrel(g,-.5f*wide,.5f*wide,half,spring,h,STONE,tone);
     archway(g,half,spring,deep,STONE,tone+.1f,[&](V a,V b,V e,V c){
       if(lit)coals(.42f*heat[k]);else m.seed=keyed(HOLLOW,.3f);
       V p=mix(a,c,.5f),q=mix(b,e,.5f);
       m.quad(p,q,e,c,lit?CAVERN_LIFE:CAVERN_MASS);
       m.seed=keyed(STONE,tone-.2f);m.quad(a,b,q,p,CAVERN_MASS);
     });
     tile(g,v(0,spring+half+1.3f,.5f),v(1.7f,2.8f,1.4f),STONE,tone+.15f);
     tile(g,v(-.5f*wide,.5f*h,.6f),v(1.9f,h,1.6f),STONE,tone+.1f);tile(g,v(-.5f*wide,.5f*h,1.5f),v(.8f,h-3,.5f),STEEL,tone);
     if(lit){
       fire(g.moved(0,0,-deep),half,spring+half,heat[k]);
       coals(1.4f*heat[k]);m.panel(g.at(0,.06f,1.2f),g.x*(1.1f*half),g.z*.9f,CAVERN_LIFE);
       coals(.8f*heat[k]);m.panel(g.at(0,.06f,2.9f),g.x*(1.4f*half),g.z*.8f,CAVERN_LIFE);
     }else{
       board(g,v(0,.5f*h,-deep),2*half,h,HOLLOW,.1f);
       if(chance(.6f)){Frame shut=g.moved(0,0,-1.6f);cladding(shut,2*half,spring+.4f*half,STEEL,tone-.1f,.2f);}
     }
   }
   tile(f,v(.5f*w,.5f*h,.6f),v(1.9f,h,1.6f),STONE,tone+.1f);
   for(int i=0;i<10;i++)tile(f,v(w*((i+.5f)/10-.5f),h-1.3f,.4f),v(1.1f,2.2f,.9f),STONE,tone);
   tile(f,v(0,h-2.8f,.3f),v(w,.6f,1.2f),STONE,tone+.15f);
 }
 bool ringed(int k,float a){
   return !(k==2&&a>woundFrom-.02f&&a<woundTo+.02f);
 }
 void promenade(int k){
   float low=beltLow(k)-bed,high=beltHigh(k)-bed,core=coreAt(.5f*(low+high)),tone=some(.45f,.75f),h=high-low;
   constexpr int parts=4;
   for(int j=0;j<blades;j++){
     float mid=bayAt(j),from=mid-.5f*turn,to=mid+.5f*turn;
     bool seen=j<shown&&inView(mid);
     if(!ringed(k,mid)){for(int i=0;i<5;i++)trail(spoke(some(from,to),some(core,greatR+6),high-some(0,2)),some(8,40),.16f);continue;}
     for(int s=0;s<2;s++){
       float y=s?high:low,out=greatR+(s?9.4f:8);
       deck(from,to,core-3,out,y,s?3.2f:2.5f,parts*(seen?2:1),s?STEEL:STONE,tone+(s?.1f:0),seen?.03f:0);
       if(!seen)continue;
       for(int i=0;i<parts;i++)gusset(mix(from,to,(i+.5f)/parts),y-1.6f,core-1,out-1.4f,s?6.5f:10.5f,.55f,tone-.1f);
       parapet(from,to,out-.5f,y,tone);
     }
     if(!seen){board(radial(mid,core,low),v(0,.5f*h,0),2*core*tanf(.5f*turn),h,STONE,.4f);continue;}
     constexpr float heat[shown][2]={{0,.5f},{.92f,0},{1,.84f},{.42f,.96f},{0,0},{.72f,.9f},{0,.46f}};
     float w=2*(core+4)*tanf(.5f*turn)-5;
     if(k==0){furnaceHouse(radial(mid,58.6f,low),23.4f,h-3.2f,tone,heat[j]);continue;}
     else{
       Frame f=radial(mid,core+3,low);
       galleries(f,w,h-3.2f,7,tone,k==1?.12f:.07f);
     }
     for(int i=0;i<=parts;i++){
       float a=mix(from,to,float(i)/parts);
       if(i==parts)break;
       Frame g=radial(a,greatR+4.4f,low);
       for(int s:{-1,1})tile(g,v(.85f*s,.5f*(h-3),0),v(.7f,h-3,1),STONE,tone+.15f);
       tile(g,v(0,.9f,0),v(3,1.8f,1.9f),STONE,tone);tile(g,v(0,h-4.4f,0),v(3.2f,1.4f,2.2f),STONE,tone+.1f);
       if(chance(.4f))for(float y=3;y<h-6;y+=1.5f)stick(g.at(-.85f,y,0),g.at(.85f,y+1.5f,0),.2f,STEEL,.4f);
       if(chance(.45f)){Frame hut=radial(a+some(.05f,.09f),greatR+3.5f,low);float tall=some(2.8f,3.9f),wide=some(3,5);cabinet(hut,wide,tall,some(2.6f,4));}
     }
   }
   for(int i=0;i<beltFloods;i++){
     float a=2*PI*i/beltFloods,wrapped=a>PI?a-2*PI:a;
     if(!floodLevel(k,i)||!ringed(k,wrapped))continue;
     int kind=floodWarm(k,i)?BULB:FROST;
     glowAt(spoke(a,greatR+8.7f,high+2.4f),1.1f,kind);glowAt(spoke(a,greatR+6.8f,low-2.6f),.9f,kind);
   }
 }
 void cabinet(const Frame& f,float w,float h,float deep){
   float tone=some(.2f,.8f);
   tile(f,v(0,.5f*h,0),v(w,h,deep),chance(.5f)?STEEL:STONE,tone);
   tile(f,v(0,h+.12f,.3f),v(w+.8f,.24f,deep+1.2f),STEEL,tone+.2f);
   board(f,v(-.2f*w,.45f*h,.5f*deep+.04f),.3f*w,.8f*h,HOLLOW,.1f);
   if(chance(.25f)){aglow(some(.5f,1.2f));m.panel(f.at(.2f*w,.6f*h,.5f*deep+.04f),f.x*(.17f*w),f.y*(.15f*h),CAVERN_LIFE);}
   if(chance(.5f))tile(f,v(some(-.3f,.3f)*w,h+.7f,-.2f),v(1.1f,1,1.1f),STEEL,.4f);
 }

 void undercroft(){
   for(int j=0;j<blades;j++){
     float a=bayAt(j);
     if(j>=shown){for(int k=0;k<3;k++){Frame f=radial(a+turn*.22f*(k-1),furnaceR,furnaceY-bed);m.seed=fitting(FURNACE);m.panel(f.at(0,0,.35f),f.x*2,f.y*2,CAVERN_LAMP);}continue;}
     Frame f=radial(a,68.5f,-14);
     float w=2*68.5f*tanf(.5f*turn)-6.6f,h=38;
     constexpr float heat[shown]={.7f,1.1f,0,1.05f,0,.9f,.6f};
     constexpr int arches=3;
     float wide=w/arches,half=.36f*wide,spring=20;
     for(int k=0;k<arches;k++){
       Frame g=f.moved((k+.5f)*wide-.5f*w,0,0);
       spandrel(g,-.5f*wide,.5f*wide,half,spring,h,STONE,.5f);
       Frame at=g.moved(0,13.2f,0);
       float hot=chance(.82f)?heat[j]:0;
       mouth(at,half,spring-13.2f,6,hot);
       tile(g,v(-.5f*wide,.5f*h,.7f),v(1.7f,h,1.8f),STONE,.65f);
       tile(g,v(0,spring+half+2.2f,.6f),v(1.6f,2.6f,1.3f),STONE,.7f);
     }
     tile(f,v(.5f*w,.5f*h,.7f),v(1.7f,h,1.8f),STONE,.65f);
     tile(f,v(0,spring+half+4.4f,.8f),v(w,1,2),STONE,.7f);
     for(int k=0;k<14;k++){float x=w*((k+.5f)/14-.5f);tile(f,v(x,spring+half+6.4f,.35f),v(.7f,2.4f,1),STONE,.55f);}
     tile(f,v(0,h-1,1.4f),v(w,2,3.6f),STONE,.75f);
     tile(f,v(0,h-2.6f,1),v(w,1,2.8f),STEEL,.4f);
     railing(f,-.5f*w,.5f*w,h,2.9f,.6f);
     riser(f,-.5f*w+wide,13,h-3,.55f,.4f);
     ladder(f,.5f*w-wide+1.4f,13,h-13,1.2f);
   }
 }
 static float blaze(float a,float y){return 1.35f*expf(-hypotf((a-pyreAt)*30,.5f*(y-pyreY))/6);}
 void wound(){
   constexpr float back=27,step=4.3f;
   constexpr int parts=26;
   int floors=int((woundHigh-woundLow)/step);
   auto reach=[&](float t,float u){
     float x=2*t-1,y=2*u-1,swell=sqrtf(sat(1-powf(fabsf(x),2.6f)-powf(fabsf(y),3.f)));
     return 44.5f-13*swell+2.2f*sinf(17*t+9*u)*swell;
   };
   constexpr int rows=17;
   for(int i=0;i<parts;i++)for(int k=0;k<rows;k++){
     float a=mix(woundFrom,woundTo,float(i)/parts),b=mix(woundFrom,woundTo,float(i+1)/parts),y0=mix(woundLow-6,woundHigh+6,float(k)/rows),y1=mix(woundLow-6,woundHigh+6,float(k+1)/rows);
     float heat=blaze(.5f*(a+b),.5f*(y0+y1));
     bool warm=heat>.12f;
     if(warm)aglow(heat);else m.seed=keyed(HOLLOW,.2f);
     m.quad(spoke(a,back,y0),spoke(b,back,y0),spoke(b,back,y1),spoke(a,back,y1),warm?CAVERN_LIFE:CAVERN_MASS);
   }
   for(int i=0;i<7;i++){Frame f=radial(pyreAt+some(-.16f,.16f),some(28,31),pyreY-some(1,3));m.seed=fitting(FURNACE);m.panel(f.at(0,1,0),f.x*some(.5f,1.4f),f.y*some(.5f,1.5f),CAVERN_LAMP);}
   for(int k=0;k<=floors;k++){
     float y=woundLow+k*step,u=float(k)/floors,tone=some(.65f,.95f);
     int lost=0;
     for(int i=0;i<parts;i++){
       float t=(i+.5f)/parts,a=mix(woundFrom,woundTo,float(i)/parts),b=mix(woundFrom,woundTo,float(i+1)/parts),out=reach(t,u)+some(-1.7f,1.2f);
       if(lost){lost--;continue;}
       if(chance(.05f)){lost=1+d.choose(2);continue;}
       float sag=chance(.09f)?some(.6f,2.6f):0,thick=k%3==0?some(1.7f,2.2f):some(.6f,.95f);
       V p=spoke(a,back,y),q=spoke(b,back,y),r=spoke(b,out,y-sag),s=spoke(a,out+some(-.6f,.6f),y-sag),drop=Y*thick;
       m.seed=keyed(STONE,tone+some(-.15f,.1f));
       V half=mix(q,r,.45f),rest=mix(p,s,.45f);
       m.quad(rest,half,r,s,CAVERN_MASS);m.quad(p-drop,q-drop,r-drop,s-drop,CAVERN_MASS);m.quad(s,r,r-drop,s-drop,CAVERN_MASS);m.quad(p,s,s-drop,p-drop,CAVERN_MASS);m.quad(q,r,r-drop,q-drop,CAVERN_MASS);
       float warmth=blaze(.5f*(a+b),y);
       if(warmth>.1f)aglow(fminf(.95f,.75f*warmth));
       m.quad(p,q,half,rest,warmth>.1f?CAVERN_LIFE:CAVERN_MASS);
       if(chance(.34f))for(int n=0;n<2;n++){V e=spoke(mix(a,b,d()),out-.2f,y-sag-.4f);stick(e,e+spoke(a,some(.6f,2.2f),0)-Y*some(.2f,1.8f),.13f,STEEL,.4f);}
       if(chance(.13f))trail(spoke(a,out-.3f,y-sag-.5f),some(5,30),.13f);
       if(k<floors&&chance(.12f)){float at=mix(back,out,some(.25f,.82f));Frame f=radial(a,at,y);tile(f,v(0,.5f*step,0),chance(.5f)?v(.7f,step,.7f):v(some(2,4.6f),step,.3f),STONE,tone-.25f);}
       if(k<floors&&chance(.1f)){Frame f=radial(.5f*(a+b),mix(back,out,some(.4f,.9f)),y);float tall=some(.8f,2.4f);tile(f,v(0,.5f*tall,0),v(some(.8f,2.2f),tall,some(.7f,1.6f)),STEEL,some(.1f,.5f));}
       if(k<floors&&chance(.022f))chamber(radial(.5f*(a+b),out-1.4f,y+.1f),3.4f,step-1,4,some(.6f,1.1f));
     }
   }
   for(int i=0;i<84;i++){
     float e=2*PI*(i+d())/84,t=.5f+.5f*copysignf(powf(fabsf(cosf(e)),.7f),cosf(e)),u=.5f+.5f*copysignf(powf(fabsf(sinf(e)),.62f),sinf(e));
     Frame f=radial(mix(woundFrom,woundTo,t),43.4f+some(-.5f,1.6f),mix(woundLow,woundHigh,u)).tilted(Z,some(-.6f,.6f)).tilted(X,some(-.35f,.25f)).tilted(Y,some(-.4f,.4f));
     tile(f,rgb(0),v(some(2.2f,5.4f),some(3,8.4f),some(.3f,.8f)),chance(.65f)?STONE:STEEL,some(.4f,.95f));
   }
   for(int i=0;i<13;i++){V p=spoke(some(woundFrom,woundTo),some(38,46),woundHigh+some(-3,4));trail(p,some(20,78),some(.14f,.26f));}
   constexpr float posts[][4]={{-2.2f,-9,31,1.5f},{-2.09f,-14,9,1.7f},{-2.09f,24,48,1.7f},{-1.99f,-26,13,1.4f},{-1.9f,-7,27,1.6f},{-1.83f,-20,3,1.5f}};
   for(auto& p:posts){
     Frame g=radial(p[0],35.5f,pyreY);
     tile(g,v(0,.5f*(p[1]+p[2]),0),v(p[3],p[2]-p[1],p[3]),STONE,.6f);
     for(int n=0;n<3;n++){V tip=g.at(some(-.5f,.5f),n%2?p[1]:p[2],some(-.5f,.5f));stick(tip,tip+v(some(-1,1),(n%2?-1:1)*some(2,6),some(-1,1)),.22f,STEEL,.4f);}
   }
   float a=bladeAt(3);
   Frame f=radial(a,0,0);
   for(int s:{0,1})for(int i=0;i<11;i++){
     float y=s?328+some(-16,6):272-some(-14,6),z=some(41,51);
     V p=f.at(some(-2,2),y,z);
     stick(p,p+v(some(-1,1),(s?-1:1)*some(4,15),some(-1,1)),some(.25f,.7f),STEEL,some(.2f,.7f));
     if(i<6)tile(f.moved(some(-1.6f,1.6f),y,z).tilted(Z,some(-.3f,.3f)),rgb(0),v(some(1.4f,3.2f),some(5,14),some(1,2.6f)),STONE,some(.5f,.9f));
   }
 }
 void crownRim(){
   constexpr int ribs=26;
   float inner=tiers[storeyed].core;
   for(int k=0;k<3;k++){
     float y=top-4-15.f*k,out=mix(tiers[storeyed].nose,tiers[storeyed-1].nose,(top-y)/30)-2-1.5f*k;
     deck(facing-1.83f,facing+1.83f,out-5.5f,out,y,1.1f,72,k%2?STEEL:STONE,.6f,.05f);
     deck(facing+1.83f,facing-1.83f+2*PI,out-5.5f,out,y,1.1f,24,STONE,.4f,0);
     parapet(facing-1.7f,facing+1.7f,out-.4f,y,.6f);
     if(k==2)for(int i=0;i<44;i++)trail(spoke(facing+some(-1.8f,1.8f),out-some(0,5),y-1),some(12,74),some(.14f,.28f));
   }
   for(int i=0;i<ribs;i++){
     float a=bladeAt(0)+(i+.5f)*2*PI/ribs+PI/ribs;
     if(!inView(a))continue;
     for(int k=crownFrom;k<storeyed;k++){
       V p=spoke(a,tiers[k].nose-5,tiers[k].y),q=spoke(a,tiers[k+1].nose-5,tiers[k+1].y),r=spoke(a,mix(tiers[k].core,tiers[k+1].core,.8f),tiers[k+1].y-2);
       stick(p,q,1.5f,STONE,.6f);stick(p,r,.8f,STEEL,.4f);stick(q-Y*2,r,1,STEEL,.45f);
     }
   }
   for(int i=0;i<blades;i++)for(int k=crownFrom+1;k<=storeyed;k++){
     float a=bladeAt(i),r=tiers[k].nose-3;
     if(!inView(a+.5f*turn))continue;
     stick(spoke(a,r,tiers[k].y-2),spoke(a+turn,r,tiers[k].y-2),1.1f,STEEL,.5f);
     stick(spoke(a,r-1,tiers[k].y-2),spoke(a+.5f*turn,tiers[k].core+3,tiers[k].y-3),.7f,STEEL,.4f);stick(spoke(a+turn,r-1,tiers[k].y-2),spoke(a+.5f*turn,tiers[k].core+3,tiers[k].y-3),.7f,STEEL,.4f);
   }
   for(int i=0;i<20;i++){float a=facing+some(-1.5f,1.5f);glowAt(spoke(a,tiers[storeyed-1].nose-2,tiers[storeyed-1].y-2),1.f,chance(.4f)?WARNING:BULB);}
   deck(0,2*PI,inner-6,tiers[storeyed].nose+1,top,2.4f,52,STONE,.5f,0);
 }
 void stub(float a,float y,float reach){
   Frame f=radial(a,coreAt(y)-2,y);
   for(int s:{-1,1})truss(f.at(4.6f*s,-4,0),f.at(4.6f*s,-4,reach*(s<0?1:.86f)),8,1.6f,int(reach/8),.62f);
   int parts=int(reach/7);
   for(int k=0;k<parts;k++){
     float z=(k+.5f)*reach/parts;bool end=k+2>=parts;
     if(!end||chance(.5f))slabOn(end?f.tilted(Z,some(-.2f,.2f)):f,v(end?some(-2,2):0,.4f,z),v(end?some(4,8):11,1.1f,reach/parts-.2f),STONE);
     if(!end)for(int s:{-1,1})if(chance(.8f))strut(f.at(s*5.f,2.2f,z-3),f.at(s*5.f,2.2f,z+3),.24f);
     if(chance(.35f))trail(f.at(some(-5,5),-8,z),some(6,34),some(.13f,.26f));
   }
   for(int s:{-1,1})strut(f.at(4.6f*s,-26,-1),f.at(4.6f*s,-8,.55f*reach),1.7f);
   for(int k=0;k<5;k++)trail(f.at(some(-5,5),-6,reach*some(.8f,1)),some(18,52),some(.2f,.4f));
   glowAt(f.at(-4.6f,1.4f,reach*.98f),1.1f,WARNING);
 }
 void hoist(float a,float out,float low,float high){
   V foot=spoke(a,out,low);
   mast(foot,high-low,7.5f,int((high-low)/8),.5f);
   for(float y=low+16;y<high;y+=28)truss(spoke(a,coreAt(y),y),spoke(a,out,y),3.4f,3,3,.42f);
   Frame f=level(v(foot.x,mix(low,high,.58f),foot.z),PI/2-a);
   cabinet(f,6,7,6);
   for(int s:{-1,1})rope(f.at(s*2.f,7,0),v(foot.x,high,foot.z)+f.x*(s*2.f),0,.2f,2);
   slabOn(level(v(foot.x,high+2,foot.z),PI/2-a),rgb(0),v(11,4,11),STEEL);
   glowAt(v(foot.x,high+5,foot.z),1.f,WARNING);
 }
 void course(const Frame& f,V c,V size,bool upright,int parts,float tone){
   for(int k=0;k<parts;k++){
     if(chance(.045f))continue;
     float t=(k+.5f)/parts-.5f,proud=some(-.16f,.2f);
     tile(f,upright?v(c.x,c.y+t*size.y,c.z+proud):v(c.x+t*size.x,c.y,c.z+proud),upright?v(size.x,size.y/parts-.22f,size.z):v(size.x/parts-.22f,size.y,size.z),STONE,tone+some(-.18f,.16f));
   }
 }
 void paws(){
   struct Step{float low,high,out,wide;};
   constexpr Step steps[]={{-14,20,86.5f,13.5f},{20,44,79.5f,11},{44,70,72,8.8f}};
   constexpr float in=58;
   for(int i:{0,1,6,7})for(const Step& s:steps){
     if(i==1&&s.low>40)continue;
     Frame f=radial(bladeAt(i),0,0);
     float tall=s.high-s.low,mid=.5f*(s.low+s.high),z=.5f*(in+s.out),deep=s.out-in;
     tile(f,v(0,mid,z),v(s.wide,tall,deep),HOLLOW,.3f);
     for(int t:{-1,1})tile(f,v(.34f*t*s.wide,mid-1,s.out+.2f),v(1.7f,tall-4,1),STEEL,.2f);
     tile(f,v(0,s.high-1.1f,z+.7f),v(s.wide+2.6f,2.2f,deep+2),STONE,.42f);
   }
 }
 void portal(){
   constexpr float w=27,h=47,reach=.5f*w+16;
   Frame f=level(v(0,-1,-(greatR+20)),PI);
   constexpr int rows=9,columns=6;
   for(int k=0;k<rows;k++)for(int i=0;i<columns;i++){
     float x=(i+.5f)/columns-.5f,y=(k+.5f)/rows,heat=1.5f*expf(-3.4f*y-9*(x+.08f)*(x+.08f));
     V c=f.at(x*w,y*h,-6);
     if(heat>.1f)coals(heat);else m.seed=keyed(HOLLOW,.05f);
     m.panel(c,f.x*(.5f*w/columns),f.y*(.5f*h/rows),heat>.1f?CAVERN_LIFE:CAVERN_MASS);
   }
   for(int i=0;i<7;i++){float tall=some(2,9);tile(f,v(some(-.44f,.44f)*w,.5f*tall,-5.4f),v(some(1.2f,3.6f),tall,.6f),HOLLOW,.1f);}
   for(int s:{-1,1}){
     for(int k=0;k<4;k++){
       float tall=h+9-3.5f*k;
       course(f,v(s*(.5f*w+1.3f+2.6f*k),.5f*tall-1,-4+1.7f*k),v(2.7f,tall,8),true,9,.55f+.08f*k);
       stick(f.at(s*(.5f*w+.1f+2.6f*k),0,.1f+1.7f*k),f.at(s*(.5f*w+.1f+2.6f*k),tall-1,.1f+1.7f*k),.35f,STEEL,.5f);
     }
     pylon(f.moved(s*reach,0,3),s,h);
   }
   for(int k=0;k<5;k++){
     float y=h*(1-.07f*k)+1.3f,wide=w+2.6f*(4-k),z=-3+1.1f*(4-k);
     course(f,v(0,y,z),v(wide,2.5f,7),false,9-k%2,.5f+.05f*k);
     for(int i=0;i<22;i++)tile(f,v(wide*((i+.5f)/22-.5f),y-1.5f,z+2.6f),v(.55f,.6f,1.2f),STEEL,.4f);
   }
   Frame beam=f.moved(0,h+2.8f,7.3f);
   board(f,v(0,h+2.6f,1),w+10,.1f,STONE,.4f);
   tile(f,v(0,h+6.4f,.8f),v(w+18,7.6f,12.6f),HOLLOW,.2f);
   cladding(beam,w+18,7.4f,STONE,.62f,.09f);
   tile(f,v(0,h+2.4f,1.6f),v(w+20,1.2f,14),STONE,.75f);tile(f,v(0,h+10.8f,1.8f),v(w+21,1.4f,15.4f),STONE,.8f);tile(f,v(0,h+11.9f,1.9f),v(w+18,.9f,13.4f),STEEL,.45f);
   for(int i=0;i<15;i++){float x=(w+18)*((i+.5f)/15-.5f);tile(f,v(x,h+9.4f,8.1f),v(1.1f,1.6f,1.5f),STONE,.65f);if(i%3==1)tile(f,v(x,h+5.8f,8.2f),v(1.5f,5.4f,1.2f),STONE,.7f);}
   railing(f,-.5f*(w+17),.5f*(w+17),h+12.3f,8.3f,.6f,.2f);
   for(float x:{-13.f,4.f,15.f}){cabinet(f.moved(x,h+12.3f,3),some(4,7),some(3,5.5f),some(4,6));}
   for(int k=0;k<4;k++){V p=f.at(-17+11.f*k,h+12.3f,-1);stick(p,p+Y*some(6,17)+f.x*some(-1,1),.34f,STEEL,.4f);}
   for(int i=0;i<8;i++){
     float x=-.5f*w+w*(i+.5f)/8,low=i==2||i==3?.63f*h:i==4?.42f*h:.02f*h;
     strut(f.at(x,low,-4.6f),f.at(x,h,-4.6f),.75f);
     for(int n=0;n<6;n++){float y=h*(n+.5f)/6;if(y>low)tile(f,v(x,y,-4.3f),v(1.5f,1.2f,.7f),STEEL,.5f);}
   }
   for(int k=1;k<7;k++){
     bool cutHere=k<4;
     strut(f.at(-.5f*w,h*k/7,-4.6f),f.at(cutHere?-4.6f:.5f*w,h*k/7,-4.6f),.55f);
     if(cutHere)strut(f.at(5.4f,h*k/7,-4.6f),f.at(.5f*w,h*k/7,-4.6f),.55f);
   }
   for(int k=0;k<9;k++)course(f,v(0,.9f-.9f*k*.55f,7+1.9f*k),v(w+17+4*k,1.1f,2.1f),false,11,.6f);
   for(int k=0;k<9;k++)trail(f.at(some(-24,24),h+some(1,3),some(5,8.6f)),some(5,26),.13f);
   for(int s:{-1,1}){V hook=f.at(s*9.f,h-2,-3);rope(hook,hook-Y*some(14,27),0,.24f,2);}
   glowAt(f.at(.5f*w+3.4f,.26f*h,6),.9f,BULB);
 }
 void pylon(const Frame& f,int s,float h){
   constexpr float wide=13,deep=14;
   float y=-1,tone=.6f;
   for(int k=0;k<4;k++){
     float tall=h*(k==0?.2f:k==1?.3f:k==2?.24f:.2f),in=1.1f*k,w=wide-in,z=.5f*deep-in;
     Frame g=f.moved(0,y,z);
     tile(f,v(0,y+.5f*tall,0),v(w,tall,deep-2*in),HOLLOW,.2f);
     if(k==3)galleries(g.moved(0,0,1.2f),w-1,tall,1.8f,tone,.2f);else cladding(g,w,tall,STONE,tone,.08f);
     for(int t:{-1,1}){
       Frame side{f.at(t*.5f*w,y,0),f.z*float(-t),f.y,f.x*float(t)};
       cladding(side,deep-2*in,tall,STONE,tone-.05f,.08f);
       for(int n=0;n<int(tall/2.2f);n++)tile(g,v(t*(.5f*w-.6f),2.2f*(n+.5f),.35f),v(n%2?2.1f:1.5f,2,1.3f),STONE,tone+some(0,.25f));
     }
     y+=tall;
     tile(f,v(0,y-.5f,.2f),v(w+2.2f,1.1f,deep-2*in+2.4f),STONE,.8f);tile(f,v(0,y-1.4f,.1f),v(w+1.1f,.8f,deep-2*in+1.2f),STEEL,.4f);
     if(k==0||k==2)railing(f,-.5f*w-.6f,.5f*w+.6f,y,z+.8f,.6f,.2f);
   }
   Frame g=f.moved(0,y,0);
   for(int k=0;k<2;k++)cabinet(g.moved(some(-2,2),0,some(-3,2)),some(4,6),some(3,6),some(4,6));
   stick(g.at(-3.f*s,0,2),g.at(-3.4f*s,13,2),.4f,STEEL,.4f);
   for(int t:{0,1})riser(f.moved(0,0,.5f*deep-.6f),s*(4.8f-1.3f*t),0,h*(.82f-.1f*t),.45f,.4f);
   for(int k=0;k<4;k++)trail(f.at(some(-6,6),h*some(.4f,.9f),.5f*deep+1),some(6,20),.13f);
 }
 void main(float a,float r,float y0,float y1){
   float w=1.7f,tone=.8f;
   auto out=[&](float y){return coreAt(y)+r;};
   int parts=std::max(1,int((y1-y0)/11));
   for(int k=0;k<parts;k++){
     float u=mix(y0,y1,float(k)/parts),t=mix(y0,y1,float(k+1)/parts);
     V p=spoke(a,out(u),u),q=spoke(a,out(t),t),way=unit(q-p);
     m.seed=keyed(STEEL,tone+some(-.15f,.15f));m.tube(p,q,w,w,CAVERN_MASS,12);
     m.seed=keyed(STONE,tone);m.tube(q-way*.5f,q+way*.5f,1.22f*w,1.22f*w,CAVERN_MASS,12);
     Frame f=radial(a,out(.5f*(u+t)),.5f*(u+t));
     tile(f,v(0,0,-.6f),v(2.7f*w,.9f,2.2f*w),STONE,.6f);
   }
   for(float y:{y0,y1}){V p=spoke(a,out(y),y),q=spoke(a,coreAt(y)-2,y+(y==y0?-3:3));m.seed=keyed(STEEL,tone);m.tube(p,q,w,w,CAVERN_MASS,12);}
 }
 void jib(float a,float out,float y,float reach){
   Frame f=radial(a,out,y);
   mast(f.o,9,2.2f,3,.32f);
   truss(f.at(0,9,-4),f.at(0,10.4f,reach),1.7f,1.5f,int(reach/2.6f),.26f);
   stick(f.at(0,13,0),f.at(0,9,0),.4f,STEEL,.5f);stick(f.at(0,13,0),f.at(0,10.6f,.8f*reach),.2f,STEEL,.5f);stick(f.at(0,13,0),f.at(0,9.4f,-4),.2f,STEEL,.5f);
   tile(f,v(0,8.6f,-4),v(2,2,2),STONE,.5f);
   V hook=f.at(0,9.6f,.93f*reach);
   float drop=some(8,24);
   rope(hook,hook-Y*drop,0,.13f,2);tile(level(hook-Y*(drop+1),a),rgb(0),v(1.4f,1.8f,1),STEEL,.3f);
 }
 void build(){
   m.seed=keyed(HOLLOW,.1f);
   for(int i=0;i<blades;i++){
     float a=bladeAt(i),b=a+turn;
     m.quad(spoke(a,25,0),spoke(b,25,0),spoke(b,25,top),spoke(a,25,top),CAVERN_MASS);
   }
   for(int k=0;k<storeyed;k++)for(int j=0;j<blades;j++)bay(k,j);
   for(int i=0;i<blades;i++)blade(i);
   for(int k=0;k<belts;k++)promenade(k);
   undercroft();
   portal();
   paws();
   wound();
   crownRim();
   stub(2.96f,247,66);stub(-.34f,171,47);stub(1.9f,356,58);
   hoist(-2.94f,65,45,214);
   main(-2.71f,3.4f,170,296);main(-2.22f,3.4f,48,137);main(-1.255f,3.4f,52,136);main(-1.24f,3.4f,170,218);main(-3.19f,3.4f,246,396);main(-1.5f,3.4f,334,396);main(-.77f,3.4f,246,298);
   jib(2.93f,greatR+6,beltHigh(1)-bed,17);jib(-.36f,greatR+6,beltHigh(2)-bed,19);jib(-3.0f,greatR+6,beltHigh(3)-bed,14);jib(-2.47f,greatR+6,beltHigh(0)-bed,12);jib(-.52f,greatR+6,beltHigh(0)-bed,15);
 }
};
}
