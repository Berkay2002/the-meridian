#pragma once
#include "cavern_life_craft.h"

namespace cavern {
inline V overlook(){return v(-45,-320,-140);}
constexpr float helixR=118;
inline float spiralGap(float x,float z){return fabsf(hypotf(x-greatX,z-greatZ)-helixR);}
inline float towards(V from,V to){return atan2f(to.x-from.x,to.z-from.z);}
inline float shown(V p,float size,float least=.0021f){return fmaxf(size,least*len(p-overlook()));}
inline float glint(V p,float size){return shown(p,size,.0015f);}

enum Span{HUNG,ARCHED,ROPED};
struct Crossing{V a,b;float sag,wide,lit;int kind,lostFrom,lost;};
constexpr float bayLong=15;
constexpr Crossing highRoads[]={
 {{12,-436,262},{-520,-446,402},13,13,.66f,HUNG,23,3},{{118,-430,232},{476,-444,262},12,11,.6f,ARCHED,15,2},
 {{-390,-352,762},{-590,-372,842},6,14,.6f,ARCHED,99,0},{{-306,-396,764},{-8,-420,1190},18,16,.55f,HUNG,99,0},
 {{-516,-300,360},{-792,-330,160},9,12,.5f,ROPED,99,0}};
inline V deckAt(const Crossing& c,float t){return mix(c.a,c.b,t)-Y*(4*c.sag*t*(1-t));}
inline int baysOf(const Crossing& c){return int(len(c.b-c.a)/bayLong);}
inline V streetEye(){return v(0,-638,-10);}
inline float seenFrom(V p){return fminf(len(p-overlook()),len(p-streetEye()));}

inline bool freeAir(V a,V b);
struct Dweller : Smith{
 using Smith::Smith;
 V slack(V a,V b){for(float share:{1.f,.6f,.35f,.18f})if(freeAir(a,mix(a,b,share)))return mix(a,b,share);return a;}
 void trail(V a,float length,float r){
   float turn=some(0,2*PI),drift=length*some(.02f,.11f);
   V b=slack(a,a+v(cosf(turn)*drift,-length,sinf(turn)*drift));
   if(b.y<a.y)rope(a,b,-.4f*drift*(a.y-b.y)/length,r,5);
 }
 void stay(V a,V b,float r){if(freeAir(a,b))rope(a,b,0,r,3);}
 template<class Work> void apart(V at,U salt,Work work){
   Dice kept=d;
   d=Dice{hash32(U(int(at.x*7))*73856093u^U(int(at.y*5))*19349663u^U(int(at.z*7))*83492791u^salt)};
   work();
   d=kept;
 }
 float charge(V p){float key=d();return alive(p.x,p.z)<.5f?.6f*key:key;}
 float lampAt(V p,float size,int kind){float key=charge(p);m.seed=traced(kind,key);m.box(p,rgb(glint(p,size)),CAVERN_LIFE);return key;}
 void pool(V p,float r,bool sick){
   constexpr float out[4]={0,.36f,.68f,1},level[3]={1,.42f,.13f};
   constexpr int n=9;
   auto rim=[&](int ring,int k){float a=2*PI*k/n;return p+v(cosf(a)*r*out[ring],.02f,sinf(a)*r*out[ring]);};
   for(int ring=0;ring<3;ring++){
     m.seed=traced(POOL,(sick?.5f:0.f)+.499f*level[ring]);
     for(int k=0;k<n;k++){
       if(ring)m.quad(rim(ring,k+1),rim(ring,k),rim(ring+1,k),rim(ring+1,k+1),CAVERN_LIFE);
       else m.tri(p+Y*.02f,rim(1,k+1),rim(1,k),CAVERN_LIFE);
     }
   }
 }
 void post(V foot,V lean,float high,float lit){
   V head=foot+Y*high;
   float w=shown(foot,.2f);
   strut(foot,head,.6f*w,0,.2f);strut(head,head+lean,.6f*w,0,.2f);
   if(!chance(lit))return;
   bool sick=chance(.4f);
   if(lampAt(head+lean-Y*.5f,.12f*high,sick?SICK:FLARE)>(sick?sickLost:flareLost))pool(foot+lean+Y*.05f,1.1f*high,sick);
 }
 void hut(const Frame& f,V size){
   float w=size.x,h=size.y,l=size.z,pitch=some(-.16f,.16f);
   m.seed=keyed(d.choose(SKINS),d());block(f,v(0,.5f*h,0),size,CAVERN_WALL);
   Frame lid=f.tilted(Z,pitch);
   int sheets=1+int(l/2.6f);
   for(int k=0;k<sheets;k++)slabOn(lid,v(some(-.3f,.3f),h+.3f+.1f*(k%2),l*((k+.5f)/sheets-.5f)),v(w+some(.8f,2),.22f,l/sheets+.5f),STEEL,0,.5f);
   if(chance(.5f)){m.seed=traced(CABIN,charge(f.o));block(f,v(some(-.2f,.2f)*w,.6f*h,-.5f*l-.06f),v(.3f*w,.26f*h,.1f),CAVERN_LIFE);}
   if(chance(.5f)){V a=f.at(.3f*w,h,some(-.3f,.3f)*l),b=a+Y*some(1.6f,4.4f);column(a,b,.34f,.3f,STEEL,6,0,.4f);slabOn(level(b),v(0,.5f,0),v(1.1f,.2f,1.1f),STEEL,0,.4f);}
   if(chance(.4f))for(int s:{-1,1})strut(f.at(s*.5f*w,0,.5f*l+1.6f),f.at(s*.5f*w,.8f*h,.5f*l+1.6f),.24f);
 }
 void shack(const Frame& f,V size,float side){
   hut(f,size);
   float w=size.x,h=size.y,l=size.z;
   if(chance(.45f)){
     Frame q=f.moved(side*.3f*w,h+.4f,some(-.2f,.2f)*l);
     hut(q,v(.62f*w,.7f*h,.6f*l));
   }
   if(chance(.6f)){
     slabOn(f,v(side*(.5f*w+1.1f),.5f*h,0),v(2.4f,.25f,.8f*l),STEEL,0,.5f);
     for(float z:{-.36f,.36f})strut(f.at(side*.5f*w,-1.6f,z*l),f.at(side*(.5f*w+2.1f),.5f*h,z*l),.26f);
     rail(f.at(side*(.5f*w+2.2f),.5f*h,-.4f*l),f.at(side*(.5f*w+2.2f),.5f*h,.4f*l),1.3f,1.8f,.18f,.2f);
   }
   if(chance(.3f)){V tank=f.at(-side*.2f*w,h+1.6f,.2f*l);column(tank,tank+Y*2.2f,1.1f,1.1f,STEEL,8,0,.5f);for(int s:{-1,1})strut(tank+f.x*(.8f*s)-Y*1.6f,tank+f.x*(.8f*s),.2f);}
 }
 void burden(V b){
   float pick=d();
   if(pick<.3f)hook(b,some(1.2f,2.1f));
   else if(pick<.55f){
     float r=some(1,1.8f),h=some(2.6f,4);
     for(float y:{-.8f,-.8f-h})hoop(across(b+Y*y,Y),.8f*r,r,.24f,8);
     for(int k=0;k<8;k++){float a=PI/4*k;V o=v(cosf(a)*.92f*r,0,sinf(a)*.92f*r);strut(b+o-Y*.8f,b+o-Y*(.8f+h),.13f);strut(b,b+o-Y*.8f,.1f);}
     slabOn(level(b),v(0,-.9f-h,0),v(1.7f*r,.2f,1.7f*r),STEEL,0,.4f);
     if(chance(.5f))person(b-Y*(.8f+h),some(0,6),1.9f,0);
   }else if(pick<.78f){
     float r=some(.8f,1.7f);
     strut(b,b-Y*r,.14f);column(b-Y*(.7f*r),b-Y*(1.9f*r),.35f*r,1.1f*r,STONE,7,0,.3f);column(b-Y*(1.9f*r),b-Y*(3.1f*r),1.1f*r,.5f*r,STONE,7,0,.3f);
   }else{
     Frame f=level(b,some(0,3)).tilted(X,some(-.3f,.3f));
     slabOn(f,v(0,-2.2f,0),v(some(3,6),.3f,some(1.6f,2.6f)),STEEL,0,.4f);
     for(int s:{-1,1})strut(b,f.at(1.4f*s,-2.1f,0),.13f);
     slabOn(f,v(some(-.8f,.8f),-1.4f,0),v(some(1,1.8f),1.3f,1.2f),STONE,0,.5f);
   }
 }
 void tress(V top,float length,int strands,float spread){
   V middle=top-Y*(.5f*length);
   float r=.4f*shown(middle,.3f);
   bool close=seenFrom(middle)<520;
   for(int k=0;k<strands;k++){
     V a=top+v(some(-spread,spread),0,some(-spread,spread)),b=a+v(some(-.04f,.04f)*length,-length*some(.5f,1),some(-.04f,.04f)*length);
     b=slack(a,b);
     if(b.y>a.y-8)continue;
     float way=d();
     if(close&&way<.13f)links(mix(a,b,.45f),b,int(.55f*len(b-a)/3.4f),2.1f,.55f);
     if(close&&way>.93f)rungs(mix(a,b,.3f),b,X*.55f,1.5f,.26f);
     rope(a,close&&way<.13f?mix(a,b,.45f):b,some(-.03f,.03f)*length,r*some(.6f,1.3f),4);
     float pick=d();
     if(pick<.3f){if(close)burden(b);else slabOn(level(b,some(0,3)),v(0,-1.5f,0),v(some(1,3),some(2,5),some(1,3)),STEEL,0,.4f);}
     else if(pick<.42f)lampAt(b-Y*.6f,.8f,chance(.4f)?SICK:FLARE);
   }
   for(int k=0;k<strands/2;k++){V c=top-Y*(length*some(.08f,.45f));float a=some(0,PI);V o=v(cosf(a),0,sinf(a))*spread;strut(c-o,c+o,.55f);strut(c-v(-o.z,0,o.x),c+v(-o.z,0,o.x),.55f);}
 }

 void crossing(const Crossing& c){
   const int bays=baysOf(c),first=std::max(2,bays/5),last=bays-first,arches=std::max(1,int(bays/7.5f+.5f));
   constexpr float tall=33,low=4;
   float wide=c.wide,edge=.5f*wide,tone=some(.1f,.5f);
   auto at=[&](int i){return deckAt(c,float(i)/bays);};
   auto cable=[&](int i){
     if(i<=first){float u=float(i)/first;return mix(1.4f,tall,u)-14*u*(1-u);}
     if(i>=last){float u=float(bays-i)/first;return mix(1.4f,tall,u)-14*u*(1-u);}
     float u=float(i-first)/(last-first);return tall-4*(tall-low)*u*(1-u);
   };
   auto arch=[&](int i){float u=float(i)*arches/bays;return 2.2f+11.5f*powf(sinf(PI*(u-floorf(u))),.7f);};
   for(int i=0;i<bays;i++){
     V p=at(i),q=at(i+1),way=unit(q-p),side=unit(cross(Y,way)),up=cross(way,side);
     float w=len(q-p);
     bool gone=i>=c.lostFrom&&i<c.lostFrom+c.lost,close=seenFrom(p)<560;
     float fine=fmaxf(.22f,.0011f*seenFrom(p));
     Frame f{(p+q)*.5f,side,up,way};
     if(c.kind==HUNG)for(int s:{-1,1}){
       V o=side*(s*(edge+.7f));
       cut(STEEL,0,.3f);m.tube(p+o+Y*cable(i),q+o+Y*cable(i+1),.62f,.62f,CAVERN_MASS,6);
       for(float t:{0.f,.5f}){
         if(t>0&&!close)continue;
         V foot=mix(p,q,t)+o,head=foot+Y*mix(cable(i),cable(i+1),t);
         if(gone||chance(.07f)){trail(head,some(3,.7f*(head.y-foot.y)+4),.5f*fine);continue;}
         strut(foot-Y*.8f,head,1.2f*fine);
       }
     }
     if(gone){
       bool start=i==c.lostFrom;
       if(start||i==c.lostFrom+c.lost-1){
         Frame limp=Frame{start?p:q,side,up,start?way:way*-1.f}.tilted(X,1.05f);
         slabOn(limp,v(-.1f*wide,0,4.2f),v(.7f*wide,.5f,8.4f),STEEL,0,.4f);
         for(int s:{-1,1})strut(limp.at(s*.36f*wide,-.8f,-1),limp.at(s*.36f*wide,-.8f,some(6,13)),.8f);
         rail(limp.at(-.45f*wide,.3f,0),limp.at(-.45f*wide,.3f,8),2.1f,4,fine,.3f);
         for(int k=0;k<5;k++)trail(limp.at(wide*some(-.5f,.5f),0,some(0,7)),some(9,36),fmaxf(.16f,.5f*fine));
       }
       continue;
     }
     if(c.kind==ROPED){
       int planks=close?6:3;
       for(int k=0;k<planks;k++)if(!chance(.1f))slabOn(f.tilted(Z,some(-.07f,.07f)),v(some(-.3f,.3f),0,w*((k+.5f)/planks-.5f)),v(.8f*wide*some(.86f,1.05f),.4f,w/planks-.5f),STONE,tone-.1f,tone+.2f);
       for(int s:{-1,1}){
         V o=side*(s*.42f*wide);
         strut(p+o-Y*.5f,q+o-Y*.5f,1.4f*fine);
         V a=p+o*1.12f+Y*(i%4?3.6f:7.5f),b=q+o*1.12f+Y*((i+1)%4?3.6f:7.5f);
         rope(a,b,.5f,.75f*fine,3);
         for(float t:{0.f,.34f,.67f})if(!chance(.1f))strut(mix(p,q,t)+o,mix(a,b,t)-Y*(2*t*(1-t)),.9f*fine);
       }
       if(i%4==0)for(int s:{-1,1}){V o=side*(s*.47f*wide);strut(p+o-Y*2,p+o+Y*8,1.1f);if(s>0)strut(p-o+Y*6.6f,p+o+Y*6.6f,.8f);stay(p+o+Y*8,v(p.x+some(-8,8),-97,p.z+some(-8,8)),.45f*shown(p,.4f));}
     }else{
       int slabs=close?4:2;
       for(int k=0;k<slabs;k++){
         float z=w*((k+.5f)/slabs-.5f);
         if(!chance(.06f))slabOn(f.tilted(Z,some(-.018f,.018f)).tilted(X,some(-.012f,.012f)),v(some(-.2f,.2f),0,z),v(wide*some(.95f,1.03f),.55f,w/slabs-.3f),chance(.7f)?STONE:STEEL,tone-.1f,tone+.15f);
         if(close||k==0)strut(f.at(-edge-.9f,-.95f,z),f.at(edge+.9f,-.95f,z),.85f);
       }
       for(int s:{-1,1})strut(p+side*(.36f*wide*s)-Y*1.7f,q+side*(.36f*wide*s)-Y*1.7f,1.05f);
       V keel=Y*-4.6f;
       if(c.kind==HUNG){
         strut(p+keel,q+keel,1.3f);
         for(int s:{-1,1}){strut(p+side*(edge*s)-Y*1.2f,p+keel,.6f);if(close)strut(p+side*(.36f*wide*s)-Y*1.7f,q+keel,.55f);}
       }else for(int s:{-1,1}){
         V o=side*(s*(edge+.5f)),a=p+o+Y*arch(i),b=q+o+Y*arch(i+1);
         strut(a,b,1.35f);strut(p+o-Y*.8f,q+o-Y*.8f,1.2f);strut(p+o-Y*.8f,a,.9f);
         if(!chance(.08f))strut(i%2?p+o:a,i%2?b:q+o,.7f);
         if(s>0&&arch(i)>6)strut(a,a-o*2,.8f);
       }
       if(i*arches%bays<arches&&c.kind==ARCHED)for(int s:{-1,1}){V o=p+side*(s*edge);if(spiralGap(o.x,o.z)>14)stay(o+Y*2,v(o.x+some(-7,7),-97,o.z+some(-7,7)),.45f*shown(o,.4f));}
       for(int s:{-1,1})rail(p+side*(edge*s)+Y*.3f,q+side*(edge*s)+Y*.3f,2.1f,close?3.8f:15,fine,.16f);
       V slung=side*(.22f*wide)-Y*3;
       m.seed=keyed(STEEL,.3f);m.tube(p+slung,q+slung,.8f,.8f,CAVERN_MASS,close?8:5);
       if(close&&i%2==0){m.tube(p+slung,p+slung+way*.8f,1.15f,1.15f,CAVERN_MASS,close?8:5);strut(p+slung,p+side*(.22f*wide)-Y*.6f,.35f);}
     }
     if(c.kind==HUNG&&(i==first||i==last))for(int s:{-1,1}){
       V o=p+side*(s*(edge+.7f)),in=side*(-s*.7f);
       lattice(o-Y*7,o+Y*(tall+1),3,2.2f,9,.55f);
       slabOn(level(o+Y*(tall+1.6f)),rgb(0),v(4,1.4f,4),STEEL,0,.4f);
       wheel(across(o+Y*(tall+1.4f)+in,side),1.9f,.7f,4,12);
       if(s>0){for(float y:{-6.5f,13.f,25.f,tall})strut(o+Y*y,o+Y*y-side*(wide+1.4f),1.3f);strut(o+Y*13,o+Y*25-side*(wide+1.4f),.8f);strut(o+Y*25,o+Y*13-side*(wide+1.4f),.8f);}
       for(int k=0;k<2;k++)stay(o+Y*(tall+2),v(o.x+some(-14,14),-97,o.z+some(-14,14)),.5f*shown(o,.6f));
       rungs(o+way*1.8f,o+way*1.4f+Y*tall,side*.6f,2,.3f);
     }
     if(chance(c.kind==ROPED?.12f:close?.36f:.2f)){
       int s=chance(.5f)?1:-1;
       V size=v(some(3.4f,.42f*wide),some(2.8f,4.4f),some(4,9));
       shack(f.moved(s*(edge-.42f*size.x),.3f,some(-3,3)),size,float(s));
     }
     if(i%2==0)post(f.at((i%4?-.46f:.46f)*wide,.4f,0),side*(i%4?1.6f:-1.6f),5.6f,c.lit);
     if(close&&chance(.34f))person(f.at(some(-.4f,.4f)*wide,.35f,some(-6,6)),some(0,6),some(1.8f,2.3f),d.choose(4));
     if(chance(.3f))trail(f.at(some(-.5f,.5f)*wide,-2,some(-5,5)),some(8,46),.4f*shown(f.o,.3f));
     if(close&&chance(.12f)){V b=f.at(some(-.4f,.4f)*wide,-3-some(4,14),some(-4,4));rope(v(b.x,f.o.y-1,b.z),b,0,.16f,2);burden(b);}
     if(i%7==3)lampAt(f.at(0,-5.4f,0),.9f,TAIL);
   }
 }
 void pipeline(V a,V b,float sag,float r){
   int parts=int(len(b-a)/24),broken=int(.62f*parts);
   auto at=[&](int i){float t=float(i)/parts;return mix(a,b,t)-Y*(4*sag*t*(1-t));};
   for(int i=0;i<parts;i++){
     V p=at(i),q=at(i+1),way=unit(q-p),side=unit(cross(Y,way));
     bool close=seenFrom(p)<560;
     float w=fmaxf(.24f,.0011f*seenFrom(p));
     Frame yoke{p,side,cross(way,side),way};
     if(i==broken){
       conduit(p,mix(p,q,.34f),r,8,10);
       V lip=mix(p,q,.34f);
       column(lip,lip+way*3.2f-Y*2.6f,r,.92f*r,STEEL,10,0,.4f);
       for(int k=0;k<5;k++)trail(lip+way*some(0,3)-Y*r,some(6,26),.4f*w+.06f);
       conduit(mix(p,q,.7f),q,r,8,10);
     }else conduit(p,q,r,8,close?12:7);
     V twin=side*(1.75f*r)+Y*(.5f*r);
     if(i%5!=3)conduit(p+twin,q+twin,.4f*r,12,close?8:5);else for(V e:{p+twin,q+twin})trail(e,some(4,14),.4f*w+.06f);
     hoop(yoke,1.02f*r,1.3f*r,.9f,close?12:6);
     strut(yoke.at(-2.6f*r,1.6f*r,0),yoke.at(2.6f*r,1.6f*r,0),1.1f);
     for(int s:{-1,1})strut(yoke.at(2.4f*r*s,1.6f*r,0),yoke.at(1.1f*r*s,-.4f*r,0),.6f);
     V crown=p+Y*(7+2*r),hold=v(p.x+some(-6,6),-97,p.z+some(-6,6));
     if(i%2==0&&freeAir(crown,hold)){for(int s:{-1,1})strut(yoke.at(2.4f*r*s,1.6f*r,0),crown,.7f*w+.1f);rope(crown,hold,0,.4f*shown(p,.4f),3);}
     V path=side*(-1.9f*r)+Y*(.9f*r);
     if(i%6!=2){
       slabOn({(p+q)*.5f+path,side,cross(way,side),way},rgb(0),v(1.9f,.25f,len(q-p)-.8f),STEEL,0,.5f);
       rail(p+path-side*.9f,q+path-side*.9f,1.8f,close?4:8,.8f*w,.2f);
     }
     if(close&&i%3==1){V o=mix(p,q,.5f)+Y*(1.1f*r);column(o,o+Y*1.9f,.4f,.4f,STEEL,6);wheel(across(o+Y*2,Y),1.4f,.3f,4,10);}
     if(chance(.2f))lampAt(p-Y*(r+.6f),.7f,TAIL);
     if(chance(.4f))trail(p-Y*r,some(4,15),.4f*shown(p,.3f));
   }
 }
 void crane(const Frame& f,float high,float reach){
   float away=seenFrom(f.o),w=fmaxf(.24f,.0009f*away),part=away<620?.42f:.2f;
   lattice(f.o,f.at(0,high,0),2.2f,1.9f,int(high*part),w);
   slabOn(f,v(0,high+.4f,0),v(3,.5f,3),STEEL,0,.4f);
   slabOn(f,v(1.3f,high+1.8f,.6f),v(1.7f,2.4f,2),STEEL,0,.4f);
   V tip=f.at(0,high+3.4f,reach),peak=f.at(0,high+5.6f,-.4f),tail=f.at(0,high+1.4f,-.36f*reach);
   lattice(f.at(0,high+1.2f,0),tip,1.7f,.8f,int(reach*part),w);lattice(f.at(0,high+1.2f,0),tail,1.7f,1.3f,std::max(2,int(.36f*reach*part)),w);
   strut(f.at(0,high+1,0),peak,1.4f*w);rope(peak,mix(f.at(0,high+1.2f,0),tip,.92f),.2f,.4f*w,3);rope(peak,tail,.1f,.4f*w,2);
   slabOn(f,v(0,high+.6f,-.34f*reach),v(2,2.4f,1.9f),STONE,0,.4f);
   float drop=some(.7f,1.3f)*high+4;
   V hung=tip-Y*drop;
   rope(tip-Y*.5f,hung,0,.4f*w,3);
   if(part<.3f)slabOn(level(hung),v(0,-1,0),v(1.6f,2,1.6f),STEEL,0,.4f);else if(chance(.5f))burden(hung);else hook(hung,1.7f);
 }
 void mastAt(const Frame& f,float high){
   float away=seenFrom(f.o),w=fmaxf(.2f,.0009f*away);
   lattice(f.o,f.at(0,high,0),1.8f,.6f,int(high/(away<620?2.2f:5)),w);
   for(float t:{.62f,.8f,.94f})strut(f.at(-3.4f+2.4f*t,high*t,0),f.at(3.4f-2.4f*t,high*t,0),1.2f*w);
   hoop(depths::facing(f.at(.5f,.72f*high,1),f.z+f.x*.4f),.7f,1.2f,.4f,9);
   strut(f.at(0,high,0),f.at(0,high+3.4f,0),.7f*w);
   for(int k=0;k<3;k++){float a=2.1f*k+.6f;rope(f.at(0,.86f*high,0),f.at(cosf(a)*.42f*high,0,sinf(a)*.42f*high),.3f,.35f*w,3);}
 }
 void landing(V hub,float yaw,float r,float arm,float lit,float beacon=1){
   Frame f=level(hub,yaw);
   Plan p{hub,yaw,r,r,9};
   bool close=seenFrom(hub)<620;
   float w=fmaxf(.24f,.0009f*seenFrom(hub));
   int torn=(7+d.choose(3))%9;
   for(int k=0;k<9;k++){
     V a=corner(p,k),b=corner(p,k+1),c=mix(hub,a,.64f),e=mix(hub,b,.64f),drop=Y*.7f;
     cut(STEEL,.2f,.5f);
     m.tri(hub,c,e,CAVERN_MASS);m.tri(hub-drop,e-drop,c-drop,CAVERN_MASS);
     if(k==torn){m.quad(c,e,e-drop,c-drop,CAVERN_MASS);for(int i=1;i<5;i++)strut(mix(c,e,i/5.f)-drop,mix(a,b,i/5.f+some(-.05f,.05f))-Y*some(.7f,2.6f),.4f);continue;}
     cut(STEEL,.2f,.5f);
     m.quad(c,a,b,e,CAVERN_MASS);m.quad(e-drop,b-drop,a-drop,c-drop,CAVERN_MASS);m.quad(a,b,b-drop,a-drop,CAVERN_MASS);
   }
   for(int k=0;k<9;k++){
     V a=corner(p,k,-.2f),b=corner(p,k+1,-.2f),in=mix(hub,a,.3f),e=mix(hub,b,.3f),c=mix(hub,a,.64f),g=mix(hub,b,.64f);
     strut(a-Y*1.1f,b-Y*1.1f,1.5f);if(close)strut(c-Y*1.5f,g-Y*1.5f,1);
     cut(STEEL,0,.5f);
     V out=unit(a-hub),aside=v(-out.z,0,out.x)*.35f;
     V root=in-Y*5.4f,tip=a-Y*1.6f;
     for(int s:{-1,1})m.quad(in-Y*.7f+aside*float(s),a-Y*.7f+aside*float(s),tip+aside*float(s),root+aside*float(s),CAVERN_MASS);
     m.quad(root-aside,root+aside,tip+aside,tip-aside,CAVERN_MASS);
     strut(in-Y*5.2f,e-Y*5.2f,1.2f);if(close&&k%2)strut(c-Y*3.2f,mix(e,b,.5f)-Y*1.3f,.7f);
     if(k==torn){for(int s=0;s<4;s++)trail(mix(a,b,.2f*s+.1f),some(4,14),.12f);}
     else if(k!=(torn+5)%9){if(close)rail(a,b,1.7f,2.3f,w,.14f);else{strut(a+Y*1.7f,b+Y*1.7f,w);for(float t:{.02f,.5f})strut(mix(a,b,t),mix(a,b,t)+Y*1.7f,w);}}
     if(chance(lit))lampAt(a+Y*2.1f,.8f,k%3?FLARE:SICK);
     if(k%3==1&&chance(lit))lampAt(mix(a,b,.5f)-Y*1.6f,.7f,TAIL);
   }
   for(int k=0;k<2;k++){
     float a=2.4f*k+some(0,1);V o=v(cosf(a),0,sinf(a)),c=hub+o*(.46f*r)-Y*4.6f,l=v(-o.z,0,o.x)*(.2f*r);
     column(c-l,c+l,.09f*r+.4f,.09f*r+.4f,STEEL,close?10:6,0,.5f);
     if(close)for(int s:{-1,1}){hoop(across(c+l*(.6f*s),l),.09f*r+.4f,.09f*r+.8f,.5f,10);strut(c+l*(.6f*s),c+l*(.6f*s)+Y*3.6f,.5f);}
   }
   {V a=mix(corner(p,torn+2),hub,.1f)-Y*1.4f,b=mix(corner(p,torn+3),hub,.1f)-Y*1.4f,c=mix(hub,b,.45f)-Y*2,e=mix(hub,a,.45f)-Y*2;net(a,b,c,e,.24f*r,close?8:3,.35f*w);slabOn(level((a+b+c+e)*.25f-Y*(.2f*r),some(0,3)),rgb(0),v(.16f*r,.1f*r,.13f*r),STONE,0,.4f);}
   if(arm>0)for(int s:{-1,1}){
     lattice(f.at(s*.36f*r,-2.6f,-.5f*r),f.at(s*.36f*r,-2.6f,-arm),4.2f,4.2f,std::max(2,int(arm/(close?5:9))),.6f);
     strut(f.at(s*.3f*r,-.7f*arm-5,-arm),f.at(s*.3f*r,-3,-.1f*r),1.5f);
     strut(f.at(s*.3f*r,-.36f*arm-4,-.56f*arm-.05f*r),f.at(s*.36f*r,-4.6f,-.72f*arm),.8f);
   }
   if(arm>0){slabOn(f,v(0,-.6f,-.5f*(arm+.8f*r)),v(6,.8f,arm-.8f*r),STONE,.1f,.5f);for(int s:{-1,1})rail(f.at(3*s,-.2f,-.85f*r),f.at(3*s,-.2f,-arm+2),1.7f,close?3:12,w,.2f);}
   post(f.at(-.55f*r,0,-.55f*r),f.x*2.2f,8,beacon);post(f.at(.62f*r,0,.3f*r),f.x*-2.2f,8,lit);
   hut(f.moved(-.42f*r,0,-.3f*r),v(some(5,8),some(3.4f,6),some(5,8)));
   if(close)shack(f.moved(-.5f*r,0,.2f*r),v(some(4,6),some(2.6f,3.6f),some(4,6)),-1);
   mastAt(f.moved(-.12f*r,0,-.56f*r),some(.8f,1.15f)*r+3);
   crane(level(f.at(.52f*r,0,.18f*r),yaw+some(-.7f,.9f)),some(.32f,.46f)*r+3,some(.9f,1.15f)*r);
   for(int k=0;k<2;k++){V o=f.at(.42f*r+2.4f*k,1.9f,-.42f*r);column(o-f.z*(.18f*r),o+f.z*(.18f*r),1.1f,1.1f,STEEL,close?10:6,0,.5f);for(int s:{-1,1})slabOn(f,v(.42f*r+2.4f*k,.5f,-.42f*r+.1f*r*s),v(1.8f,1,.5f),STEEL,0,.4f);}
   int heaps=close?4:2;
   for(int k=0;k<heaps;k++){
     Frame g=level(f.at(some(-.35f,.2f)*r,0,some(0,.75f)*r),some(0,3));
     for(int i=0,n=1+d.choose(4);i<n;i++)slabOn(g,v(i==3?.8f:1.9f*(i%3)-1.5f,i==3?2.3f:.8f,some(-.3f,.3f)),v(some(1.3f,1.8f),some(1.2f,1.6f),some(1.4f,2.6f)),chance(.5f)?STEEL:STONE);
   }
   if(close){
     V a=f.at(-.1f*r,3.6f,.3f*r),b=f.at(.24f*r,3.1f,.34f*r),c=f.at(.22f*r,2.7f,.62f*r),e=f.at(-.12f*r,3.3f,.6f*r);
     for(V q:{a,b,c,e})strut(v(q.x,hub.y,q.z),q,.16f);
     cut(STONE,0,.4f);V mid=(a+b+c+e)*.25f-Y*.8f;for(auto side:{std::array<V,2>{a,b},{b,c},{c,e},{e,a}})m.tri(side[0],side[1],mid,CAVERN_MASS);
     for(int k=0,n=3+d.choose(5);k<n;k++)person(f.at(some(-.7f,.7f)*r,0,some(-.6f,.7f)*r),some(0,6),some(1.7f,2.1f),d.choose(4));
     for(int k=0;k<4;k++)hoop(depths::facing(corner(p,torn+3,.3f)*(1-.2f*k)+corner(p,torn+4,.3f)*(.2f*k)-Y*1.6f,corner(p,torn+3)-hub),.5f,.95f,.5f,8);
     V o=corner(p,torn+6,-.6f);rungs(o,o-Y*some(8,20),v(-(o-hub).z,0,(o-hub).x)*(.5f/r),1.3f,.2f);
   }
   for(int k=0;k<(close?5:3);k++)trail(corner(p,d.choose(9),-.5f)-Y*2,some(6,44),.4f*shown(hub,.3f));
 }
 void hangingDock(V hub,float yaw,float r,float lit){
   landing(hub,yaw,r,0,lit);
   Plan p{hub,yaw,r,r,9};
   for(int k=0;k<9;k+=2){
     V a=corner(p,k,-.4f),b=v(mix(hub.x,a.x,.5f),-97,mix(hub.z,a.z,.5f));
     float t=fminf(.5f,26/len(b-a));
     links(mix(a,b,t),a-Y*.6f,8,2.4f,.6f);
     rope(mix(a,b,t),b,0,.5f*shown(a,.5f),4);
   }
 }

 void hoarding(int i){
   const Hoarding b=boardAt(i);
   Frame f=level(v(b.x,b.y,b.z),b.yaw);
   float w=b.wide,h=b.high,thin=fmaxf(.3f,.0008f*seenFrom(f.o)),pitch=fmaxf(3,.11f*fmaxf(w,h)),shed=i<shining&&boardStates[i]!=DEAD?.05f:.1f;
   bool close=seenFrom(f.o)<620;
   int columns=std::max(3,int(w/pitch+.5f)),rows=std::max(3,int(h/pitch+.5f));
   for(int a=0;a<columns;a++)for(int k=0;k<rows;k++){
     bool rim=a==0||a==columns-1||k==0||k==rows-1;
     if(rim&&chance(shed))continue;
     Frame q=f.moved(w*((a+.5f)/columns-.5f),h*((k+.5f)/rows-.5f),0);
     if(rim&&chance(.12f))q=q.tilted(v(some(-1,1),some(-1,1),0),.12f);
     V x=q.x*(.5f*w/columns),y=q.y*(.5f*h/rows);
     m.seed=traced(BOARD,(i+.5f)/hoardings);m.panel(q.o,x,y,CAVERN_LIFE);
     cut(STEEL,0,.35f);m.panel(q.at(0,0,-.3f),y,x,CAVERN_MASS);
   }
   float edge=fmaxf(.5f,.045f*fminf(w,h));
   for(int s:{-1,1}){
     slabOn(f,v(s*(.5f*w+.5f*edge),0,0),v(edge,h+2*edge,1.2f),STEEL,0,.3f);
     slabOn(f,v(0,s*(.5f*h+.5f*edge),0),v(w,edge,1.2f),STEEL,0,.3f);
   }
   for(int a=0;a<=columns;a++)strut(f.at(w*(float(a)/columns-.5f),-.5f*h,-1.1f),f.at(w*(float(a)/columns-.5f),.5f*h,-1.1f),1.5f*thin);
   for(int k=0;k<=rows;k++)strut(f.at(-.5f*w,h*(float(k)/rows-.5f),-1.6f),f.at(.5f*w,h*(float(k)/rows-.5f),-1.6f),1.5f*thin);
   if(close)for(int k=0;k<rows;k++)strut(f.at((k%2?.5f:-.5f)*w,h*(float(k)/rows-.5f),-1.9f),f.at((k%2?-.5f:.5f)*w,h*(float(k+1)/rows-.5f),-1.9f),1.1f*thin);
   V walk=f.at(0,-.5f*h-1.6f-edge,1);
   slabOn(f,v(0,-.5f*h-1.6f-edge,.8f),v(w+2,.25f,1.7f),STEEL,0,.4f);
   rail(walk-f.x*(.5f*w+.8f)+f.z*.6f,walk+f.x*(.5f*w+.8f)+f.z*.6f,1.5f,close?3:9,.7f*thin,.2f);
   for(int s:{-1,1})strut(f.at(s*.4f*w,-.5f*h-1.6f-edge,1.4f),f.at(s*.4f*w,-.5f*h+1,-1.4f),thin);
   for(int k=0;k<(close?4:0);k++){float x=some(-.5f,.4f)*w,y=some(-.4f,.5f)*h;rope(f.at(x,y,.7f),f.at(x+some(.08f,.2f)*w,y-some(.05f,.3f)*h,.7f),some(.4f,2),.3f*thin,5);}
   if(chance(.4f)){V o=f.at(some(-.3f,.3f)*w,.5f*h+edge,-.4f);strut(o,o+Y*some(2,6),thin);}
   for(int k=0;k<3;k++)trail(f.at(some(-.5f,.5f)*w,-.5f*h-1.6f,-.4f),some(6,.4f*h+14),.4f*shown(f.o,.3f));
   if(i>=shining){
     for(int s:{-1,1}){
       V foot=f.at(s*(.5f*w+1.8f),0,-.8f);
       float ground=floorAt(foot.x,foot.z);
       lattice(v(foot.x,ground-2,foot.z),foot+Y*(.5f*h+1),1.5f,1.2f,close?10:6,1.1f*thin);
       strut(foot-Y*(.5f*h+5),f.at(s*.3f*w,-.5f*h,-.8f),.8f);
     }
     return;
   }
   int arms=std::max(1,int(h/14));
   for(int k=0;k<=arms;k++)for(int s:{-1,1}){
     float y=(float(k)/arms-.5f)*h*.9f,deep=some(9,15);
     strut(f.at(s*.4f*w,y,-1),f.at(s*.2f*w,y-3,-deep),.9f);if(close)strut(f.at(s*.4f*w,y-3.4f,-1),f.at(s*.2f*w,y-3,-deep),.5f);
   }
   if(close)rungs(f.at(.5f*w+edge+.6f,-.5f*h-1.6f-edge,-.6f),f.at(.5f*w+edge+.6f,.5f*h,-.6f),f.z*.5f,1.4f,.6f*thin);
 }

 void shopfronts(){
   auto blade=[&](V road,V side,V run,int tint){
     if(routeGap(road.x,road.z)<14||pierGap(road.x,road.z)<14||bank(road.x,road.z)<3)return;
     for(int k=0;k<lanes;k++)if(laneGap(laneAt(k),road.x,road.z)<-1)return;
     bool twice=chance(.3f);
     float ground=floorAt(road.x,road.z),wide=some(1.3f,3.2f),high=wide*some(1.6f,4.4f),low=some(5,17),away=len(road-overlook());
     float grown=mix(1.f,1.7f,sat((away-500)/900));
     wide=fminf(3,wide*grown);high*=grown;
     V foot=v(road.x,ground,road.z);
     if(dot(run,overlook()-foot)<0)run=run*-1.f;
     Frame f=depths::facing(foot+Y*(low+.5f*high)-side*(.5f*wide+.3f),run);
     strut(foot-Y,foot+Y*(low+high+1),.34f*grown,0,.3f);
     m.seed=traced(SHOP,(tint+.02f+.96f*charge(foot))/TINTS);
     m.panel(f.o,f.x*(.5f*wide),f.y*(.5f*high),CAVERN_LIFE);
     slabOn(f,v(0,0,-.22f),v(wide+.3f,high+.3f,.3f),STEEL,0,.2f);
     if(twice){
       int second=d.choose(TINTS);
       m.seed=traced(SHOP,(second+.02f+.96f*charge(foot))/TINTS);
       m.panel(f.at(0,-.5f*high-1.4f,0),f.x*(.4f*wide),f.y*.8f,CAVERN_LIFE);
     }
   };
   for(int i=0;i<lanes;i++){
     Lane l=laneAt(i);
     V run=unit(l.b-l.a),side=v(run.z,0,-run.x);
     int count=int(len(l.b-l.a)/11);
     for(int k=0;k<count;k++)for(int s:{-1,1}){
       if(chance(.62f))continue;
       blade(mix(l.a,l.b,(k+d())/count)+side*(s*(l.half-.4f)),side*float(s),run,chance(.5f)?l.tint:d.choose(TINTS));
     }
   }
   for(int i=1;i<bends-1;i++){
     Bend a=bend(i),b=bend(i+1);
     V run=unit(v(b.x-a.x,0,b.z-a.z)),side=v(run.z,0,-run.x);
     int count=int(hypotf(b.x-a.x,b.z-a.z)/16);
     for(int k=0;k<count;k++)for(int s:{-1,1}){
       if(chance(.72f))continue;
       float t=(k+d())/count;
       blade(v(mix(a.x,b.x,t),0,mix(a.z,b.z,t))+side*(s*(mix(a.half,b.half,t*t*(3-2*t))+quayFrom+2*quayHalf)),side*float(s),run,d.choose(TINTS));
     }
   }
 }
};

inline float cycled(float a){return a-floorf(a);}
struct Cableway{float ax,ay,az,bx,by,bz,sag,pace;int cabins;};
constexpr Cableway cableways[]={
 {30,-406,285,-386,-232,458,16,4.6f,7},{118,-316,268,282,-336,322,7,3.6f,4},{-345,-300,150,-514,-332,352,9,3.8f,4},
 {-506,-352,430,-330,-410,716,18,4.4f,7},{-318,-344,806,-590,-392,858,14,3.6f,4},{20,-512,302,-306,-514,690,10,4.6f,6}};
inline V cableAt(const Cableway& c,float t,float side){
 V a=v(c.ax,c.ay,c.az),b=v(c.bx,c.by,c.bz),across=unit(cross(Y,b-a));
 return mix(a,b,t)-Y*(4*c.sag*t*(1-t))+across*(3.4f*side);
}
inline float cableGap(float x,float z){
 float best=1e9f;
 for(const Cableway& c:cableways){
   float ex=c.bx-c.ax,ez=c.bz-c.az,t=sat(((x-c.ax)*ex+(z-c.az)*ez)/(ex*ex+ez*ez));
   best=fminf(best,hypotf(x-c.ax-ex*t,z-c.az-ez*t));
 }
 return best;
}
inline float cableLength(const Cableway& c){return len(v(c.bx-c.ax,c.by-c.ay,c.bz-c.az));}

struct Settlement : Dweller{
 Settlement(Mesh& mesh):Dweller{mesh,91307,1}{}
 static constexpr U signDice=2568943927u,hangingDice=2568957398u,lampDice=2568966997u,rimDice=2568970677u;
 void moor(V hub,float yaw,float r,float arm,float lit,float beacon=1){apart(hub,1,[&]{landing(hub,yaw,r,arm,lit,beacon);});}
 void sling(V hub,float yaw,float r,float lit){apart(hub,2,[&]{hangingDock(hub,yaw,r,lit);});}
 void cross(const Crossing& c){apart(c.a,3,[&]{crossing(c);});}
 void pipe(V a,V b,float sag,float r){apart(a,4,[&]{pipeline(a,b,sag,r);});}
 void hang(V top,float length,int strands,float spread){apart(top,5,[&]{tress(top,length,strands,spread);});}
 void station(const Cableway& c,float t){
   V p=cableAt(c,t,0);Frame f=level(p,towards(p,cableAt(c,.5f,0)));
   slabOn(f.tilted(X,.09f),v(0,5.6f,-2.4f),v(16,.5f,14),STEEL,0,.4f);for(int k=-2;k<=2;k++)strut(f.at(3.6f*k,5,-9),f.at(3.6f*k,5.6f,4.8f),.6f);
   slabOn(f,v(0,-6.4f,-3.4f),v(16,.8f,13),STONE);slabOn(f,v(0,-8,-6),v(11,2.4f,7),STEEL,0,.4f);
   for(int s:{-1,1}){
     wheel(across(f.at(s*3.4f,-.4f,-1.2f),Y),2.7f,.7f,6,16);column(f.at(s*3.4f,-6,-1.2f),f.at(s*3.4f,5,-1.2f),.6f,.6f,STEEL,8,0,.4f);
     for(float z:{2.4f,-8.6f}){strut(f.at(s*7.2f,-6,z),f.at(s*7.2f,5.4f,z),.9f);strut(f.at(s*7.2f,-1,z),f.at(s*3.6f,5.2f,z),.55f);}
     strut(f.at(s*7.2f,-6,-8.6f),f.at(s*7.2f,5.2f,2.4f),.5f);strut(f.at(s*5,-8.8f,-1),f.at(s*4,-19,-12),1.1f);
     rail(f.at(s*7.8f,-6,2.8f),f.at(s*7.8f,-6,-9),1.6f,2.8f,.3f,.15f);
     hoop(across(f.at(s*3.4f,.2f,2.6f),f.x),.5f,1.1f,.5f,9);
   }
   hut(f.moved(-4.6f,-6,-6.6f),v(4.4f,3.6f,3.6f));gear(across(f.at(1.6f,-3.8f,-7.4f),f.x),2.2f,.8f,14,4);
   for(int k=0;k<4;k++)person(f.at(some(-6,6),-6,some(-3,2)),some(0,6),some(1.8f,2.2f),d.choose(4));
   for(int k=0;k<4;k++)trail(f.at(some(-7,7),-6.6f,some(-8,2)),some(5,24),.2f);
   lampAt(f.at(0,3.4f,2),.9f,chance(.5f)?FLARE:SICK);
 }
 void berths(int i,float out,std::initializer_list<V> spots){
   constexpr float unlitDeck=-390;
   Pier p=pier(i);
   for(V s:spots){
     float a=s.x,r=s.z;
     V way=v(sinf(a),0,cosf(a)),hub=v(p.x,s.y,p.z)+way*(p.r+out+r);
     moor(hub,a,r,out+r+.3f*p.r,.72f,s.y==unlitDeck?0:1.f);
   }
 }
 void build(){
   constexpr float facingUs=PI+.27f;
   berths(0,24,{v(facingUs+.5f,-262,17),v(2.9f,-390,21),v(facingUs+.75f,-452,15),v(facingUs-.95f,-346,16)});
   berths(2,8,{v(PI-.2f,-330,22),v(PI-.7f,-452,24)});
   berths(3,8,{v(PI-.7f,-300,22),v(PI-1.f,-452,24),v(PI-.1f,-380,18)});
   berths(4,8,{v(PI+.5f,-286,22),v(PI+.9f,-420,26)});
   berths(7,8,{v(PI+.7f,-286,20),v(PI+1.2f,-440,22)});
   berths(6,8,{v(PI-.6f,-360,28)});
   berths(1,7,{v(.5f,-270,14),v(.8f,-392,16)});
   for(V s:{v(0,.44f,16),v(2,.52f,15),v(3,.6f,17),v(4,.44f,15),v(7,.66f,14),v(8,.58f,18),v(12,.6f,18),v(14,.56f,20)}){
     Keep k=keepAt(int(s.x));
     V c=v(k.x,bed+s.y*k.high,k.z);
     float a=towards(c,overlook())+(int(s.x)%2?.5f:-.5f)+(s.y>.7f?.9f:0);
     moor(c+v(sinf(a),0,cosf(a))*(1.2f*k.wide+s.z),a,s.z,.9f*k.wide+s.z,.72f);
   }
   auto between=[&](int from,int to,float y,float sag,float wide,float lit,int kind,int lostFrom=99,int lost=0){
     Keep a=keepAt(from),b=keepAt(to);
     V p=v(a.x,y,a.z),q=v(b.x,y-some(-14,14),b.z),run=unit(q-p);
     cross({p+run*(.6f*a.wide),q-run*(.6f*b.wide),sag,wide,lit,kind,lostFrom,lost});
   };
   between(0,1,-432,5,9,.6f,ROPED);between(4,8,-345,9,10,.6f,ARCHED);between(3,15,-392,12,10,.6f,ARCHED);between(7,5,-446,5,9,.6f,ROPED);
   between(6,5,-470,13,9,.6f,ARCHED,11,2);between(12,15,-420,16,12,.5f,HUNG);between(11,12,-404,17,13,.5f,ARCHED);between(10,9,-372,14,12,.5f,ARCHED);
   d.s=signDice;shopfronts();
   sling(v(-400,-236,470),PI-.2f,19,.75f);sling(v(-250,-200,300),PI,15,.75f);sling(v(236,-268,250),PI+.5f,17,.7f);
   for(const Crossing& c:highRoads)cross(c);
   pipe(v(18,-280,262),v(-306,-330,752),14,2.4f);pipe(v(112,-250,240),v(486,-290,262),16,2.1f);
   pipe(v(-556,-262,456),v(-372,-280,722),17,2.6f);pipe(v(100,-488,262),v(442,-512,560),14,2.8f);
   for(const Cableway& c:cableways)for(int s:{-1,1}){
     V last=cableAt(c,0,float(s));float r=.42f*shown(cableAt(c,.5f,0),.34f);
     constexpr int parts=32;
     m.seed=keyed(STEEL,.05f);
     for(int i=1;i<=parts;i++){V p=cableAt(c,float(i)/parts,float(s));m.tube(last,p,r,r,CAVERN_MASS,4);last=p;}
   }
   for(const Cableway& c:cableways)for(float t:{0.f,1.f})apart(cableAt(c,t,0),6,[&]{station(c,t);});
   for(int i=0;i<hoardings;i++){const Hoarding b=boardAt(i);apart(v(b.x,b.y,b.z),7,[&]{hoarding(i);});}
   d.s=hangingDice;
   for(int i=0,made=0;i<900&&made<150;i++){
     float a=some(0,2*PI),out=60+1050*powf(d(),.7f),x=-60+cosf(a)*out,z=280+sinf(a)*out;
     if(routeGap(x,z)<24||viewGap(x,z)<22||wellGap(x,z)<4||ventGap(x,z)<6||cableGap(x,z)<16||spiralGap(x,z)<18)continue;
     made++;
     hang(v(x,-97,z),some(36,150)+170*powf(d(),3),2+d.choose(7),some(1.4f,4.4f));
   }
   d.s=lampDice;
   for(int i=0,made=0;i<4000&&made<90;i++){
     float x=some(-340,340),z=some(84,470);
     Street s=streetAt(x,z);
     if(s.gap>-.4f||s.gap<-2||routeGap(x,z)<9||pierGap(x,z)<16||bank(x,z)<4)continue;
     made++;
     post(v(x,floorAt(x,z),z),v(some(-1.6f,1.6f),0,some(-1.6f,1.6f)),some(5,7.5f),.82f);
   }
   d.s=rimDice;
   for(int i=0;i<34;i++){
     float a=some(0,2*PI),out=skylightR+some(-8,30);
     hang(skylight()+v(cosf(a)*out,-52,sinf(a)*out),some(40,190),2+d.choose(5),some(1,3));
   }
 }
};

struct Route{int points;float at[24][3];float pace,gap,sway;bool twoWay;const char* name;};
#include "cavern_lanes.h"
constexpr int routeCount=int(sizeof(routes)/sizeof(routes[0]));
struct Path{
 std::vector<V> at;float length=0;
 static constexpr float step=5;
 explicit Path(const Route& r){
   auto knot=[&](int i){
     if(i<0)return knotAt(r,0)*2-knotAt(r,1);
     if(i>=r.points)return knotAt(r,r.points-1)*2-knotAt(r,r.points-2);
     return knotAt(r,i);
   };
   constexpr int fine=240;
   V last=knotAt(r,0);float due=0;
   at.push_back(last);
   for(int i=0;i+1<r.points;i++)for(int k=1;k<=fine;k++){
     float t=float(k)/fine;
     V a=knot(i-1),b=knot(i),c=knot(i+1),e=knot(i+2);
     V p=(b*2+(c-a)*t+(a*2-b*5+c*4-e)*(t*t)+(b*3-a-c*3+e)*(t*t*t))*.5f;
     float moved=len(p-last);
     while(due+moved>=step){V q=mix(last,p,(step-due)/moved);at.push_back(q);moved-=step-due;last=q;due=0;}
     due+=moved;last=p;
   }
   length=step*(at.size()-1);
 }
 static V knotAt(const Route& r,int i){return v(r.at[i][0],r.at[i][1],r.at[i][2]);}
 V operator()(float s)const{
   int i=std::max(0,std::min(int(at.size())-2,int(floorf(s/step))));
   return at[i]+(at[i+1]-at[i])*(s/step-i);
 }
};
struct Hauler{int route,kind,tow;float from,pace,side,lift,scale,key;bool back;};
struct Pose{V o,right,up,ahead;V at(V p)const{return o+right*p.x+up*p.y+ahead*p.z;}};
inline Pose posed(V o,V ahead,float bank){
 V right=unit(cross(Y,ahead)),up=cross(ahead,right);
 return {o,right*cosf(bank)+up*sinf(bank),up*cosf(bank)-right*sinf(bank),ahead};
}
struct Traffic{
 std::vector<Path> paths;
 std::vector<Hauler> fleet;
 std::vector<Craftwork> hulls,plain;
 static constexpr float nearby=460,middle=104,early=middle-lifeOpens+.5f,late=lifeCloses-middle+.5f;
 Traffic(){
   for(const Route& r:routes)paths.emplace_back(r);
   for(int k=0;k<HULLS;k++){hulls.push_back(craftwork(k,true));plain.push_back(craftwork(k,false));}
   Dice d{77291};
   auto some=[&](float a,float b){return a+(b-a)*d();};
   for(int i=0;i<routeCount;i++)for(int way=0;way<(routes[i].twoWay?2:1);way++){
     const Route& r=routes[i];
     float away=len(paths[i](.5f*paths[i].length)-overlook());
     for(float s=r.pace*early*1.2f+20;s<paths[i].length-r.pace*late*1.2f-20;){
       float pick=d();
       Hauler a{i,pick<.24f?SCOOTERS:pick<.46f?TUG:pick<.64f?BARGE:pick<.84f?PRISON:CLAWS,0,s,r.pace*some(.98f,1.02f),(r.twoWay?11.f:0.f)+some(-.35f,.35f)*r.sway,some(-.6f,.6f)*r.sway+(way?-7:0),some(.82f,1.02f)*(away>900?1.12f:1),d(),way==1};
       if(r.sway<3){a.kind=pick<.5f?SCOOTERS:pick<.8f?TUG:POD;a.side=3.9f+some(-.3f,.3f);a.lift=some(-.6f,.6f);a.scale=some(.64f,.76f);}
       else if(a.kind==TUG&&d()<.55f)a.tow=1+d.choose(4);
       s+=half(a)+towed*a.tow;
       a.from=s;
       fleet.push_back(a);
       s+=half(a)+r.gap*(d()<.3f?some(.2f,.4f):some(.5f,1.9f));
     }
   }
   for(int i=0;i<17;i++)fleet.push_back({-1,i%3==0?PRISON:i%3==1?SCOOTERS:TUG,0,24.f*i+some(-3,3),7.5f*some(.99f,1.01f),some(-3,3),some(-3,3),some(.76f,.92f),d(),false});
 }
 V helix(float s)const{
   float turn=s/helixR,y=-300-.31f*s;
   return v(greatX+helixR*sinf(.6f-turn),y,greatZ+helixR*cosf(.6f-turn));
 }
 V along(const Hauler& a,float s)const{
   if(a.route<0)return helix(s);
   const Path& p=paths[a.route];
   return p(a.back?p.length-s:s);
 }
 Pose pose(const Hauler& a,float film,float behind=0)const{
   float s=a.from+a.pace*(film-middle)-behind;
   V ahead=unit(along(a,s+9)-along(a,s-9)),right=unit(cross(Y,ahead));
   float wander=sinf(.31f*film+40*a.key-.05f*behind),bob=sinf(.83f*film+71*a.key);
   V o=along(a,s)+right*(-a.side+1.6f*wander)+Y*(a.lift+.5f*bob);
   return posed(o,unit(ahead+right*(.05f*cosf(.31f*film+40*a.key))+Y*(.02f*bob)),.05f*wander);
 }
 float half(const Hauler& a)const{return hulls[a.kind].half*a.scale;}
 const Craftwork& hullAt(int kind,V usual)const{return seenFrom(usual)<nearby?hulls[kind]:plain[kind];}
 void draw(Mesh& m,const Craftwork& hull,const Pose& at,float scale,float key,V usual,bool leading=false)const{
   for(size_t i=0;i<hull.body.faces.size();i++){
     const V* q=&hull.body.vertices[3*i];
     const Face& f=hull.body.faces[i];
     int kind=f.mat==CAVERN_LIFE?traceKind(f.seed):int(TRACES);
     m.seed=kind==HULL?traced(HULL,cycled(traceKey(f.seed)+.25f*int(4*key))):kind==CABIN?traced(CABIN,cycled(traceKey(f.seed)+key)):f.seed;
     m.tri(at.at(q[0]*scale),at.at(q[1]*scale),at.at(q[2]*scale),f.mat);
   }
   float own=cycled(key*97);
   bool lit=!leading&&own>.2f;
   float w=.5f*(lit?glint(usual,hull.lamp.size*scale):hull.lamp.size);
   V c=at.at(hull.lamp.p*scale),x=at.right*w,y=at.up*w,z=at.ahead*w;
   m.seed=lit?traced(TAIL,own):keyed(HOLLOW,.1f);
   auto side=[&](V o,V a,V b){m.panel(c+o,a,b,lit?CAVERN_LIFE:CAVERN_MASS);};
   side(x,y,z);side(x*-1,z,y);side(y,z,x);side(y*-1,x,z);side(z,x,y);side(z*-1,y,x);
 }
 void fly(Mesh& m,float film)const{
   for(const Hauler& a:fleet){
     V usual=pose(a,middle).o;
     Pose at=pose(a,film);
     draw(m,hullAt(a.kind,usual),at,a.scale,a.key,usual,a.tow>0);
     V hook=at.at(v(0,0,-5)*a.scale);
     for(int k=0;k<a.tow;k++){
       Pose pod=pose(a,film,14+towed*k);
       draw(m,hullAt(POD,usual),pod,a.scale,cycled(a.key+.31f*k),usual,k+1<a.tow);
       m.seed=keyed(STEEL,.1f);
       m.beam(hook,pod.at(v(0,0,3.8f)*a.scale),shown(usual,.16f)*.5f,CAVERN_MASS);
       hook=pod.at(v(0,0,-3.8f)*a.scale);
     }
   }
 }
 template<class Visit> void cabins(float film,Visit visit)const{
   int id=0;
   for(const Cableway& c:cableways){
     float length=cableLength(c),from=c.pace*early+9,to=length-c.pace*late-9;
     for(int k=0;k<c.cabins;k++,id++){
       float s=mix(from,to,(k+.2f+.6f*rnd(id*51u+7))/c.cabins)+c.pace*(film-middle),t=s/length;
       int side=k%2?1:-1;
       if(side<0)t=1-t;
       V o=cableAt(c,t,float(side)),ahead=cableAt(c,t+.01f,float(side))-cableAt(c,t-.01f,float(side));
       visit(id,posed(o,unit(v(ahead.x,0,ahead.z)),.03f*sinf(.7f*film+3*id)),cableAt(c,.5f,0));
     }
   }
 }
 void ride(Mesh& m,float film)const{
   cabins(film,[&](int id,const Pose& at,V usual){draw(m,hullAt(id%3==0?BUCKET:GONDOLA,usual),at,1.15f,rnd(id*77u+3),usual);});
 }
};
inline const Traffic& traffic(){static const Traffic all;return all;}
struct Passage{V centre;float reach,half;std::vector<V> at;};
inline std::vector<Passage> passages(){
 constexpr float beat=.25f,berth=3,patrolHalf=10;
 const Traffic& all=traffic();
 std::vector<Passage> out;
 auto follow=[&](float half,auto where){
   Passage p{rgb(0),0,half+berth,{}};
   for(float t=lifeOpens;t<=lifeCloses;t+=beat)p.at.push_back(where(t));
   p.centre=(p.at.front()+p.at.back())*.5f;
   for(V o:p.at)p.reach=fmaxf(p.reach,len(o-p.centre));
   out.push_back(p);
 };
 for(const Hauler& a:all.fleet){
   follow(all.half(a),[&](float t){return all.pose(a,t).o;});
   for(int k=0;k<a.tow;k++)follow(all.hulls[POD].half*a.scale,[&](float t){return all.pose(a,t,14+towed*k).o;});
 }
 for(int i=0;i<crafts;i++)follow(patrolHalf,[&](float t){return craft(i,t).p;});
 return out;
}
inline bool freeAir(V a,V b){
 static const std::vector<Passage> all=passages();
 V run=b-a;float whole=fmaxf(dot(run,run),1e-6f);
 auto gap=[&](V p){return len(a+run*sat(dot(p-a,run)/whole)-p);};
 for(const Passage& p:all){
   if(gap(p.centre)>p.reach+p.half)continue;
   for(V o:p.at)if(gap(o)<p.half)return false;
 }
 return true;
}
inline void settle(Mesh& m){float saved=m.seed;Settlement{m}.build();m.seed=saved;}
inline void stroll(Mesh& m,float film){
 constexpr int walkers=34,carts=3;
 const Crossing& c=highRoads[0];
 const float length=len(c.b-c.a),whole=length*(c.lostFrom-1)/baysOf(c),from=26;
 for(int i=0;i<walkers+carts;i++){
   Smith k(m,7703u+i,1);
   bool back=k.chance(.5f),cart=i>=walkers;
   float pace=cart?.5f:k.some(.6f,1.2f),travel=pace*(lifeCloses-lifeOpens),start=mix(from,whole-travel,(i+k.d())/(cart?walkers+carts:walkers)),s=start+pace*(film-lifeOpens),tall=k.some(1.8f,2.3f);
   if(back)s=from+whole-s;
   V p=deckAt(c,s/length),way=unit(deckAt(c,s/length+.01f)-p)*(back?-1.f:1.f),side=unit(cross(Y,way));
   float yaw=atan2f(way.x,way.z),swing=sinf(2.6f*pace*film/tall+7*i);
   p=p+side*k.some(-.43f,.43f)*c.wide+Y*.34f;
   k.person(p,yaw,tall,cart?0:k.d.choose(4),.24f*swing);
   if(!cart)continue;
   Frame f=level(p-way*3.4f,yaw);
   for(int e:{-1,1}){k.wheel(Smith::across(f.at(1.1f*e,.8f,0),f.x),.8f,.2f,4,10);k.strut(f.at(.8f*e,1.2f,1.4f),f.at(.4f*e,1.3f,3.2f),.14f);}
   k.slabOn(f,v(0,1.1f,0),v(2,.2f,3.2f),STONE,0,.4f);
   for(int j=0;j<4;j++)k.slabOn(f.tilted(Y,k.some(-.3f,.3f)),v(k.some(-.3f,.3f),1.6f+.55f*j,k.some(-.5f,.5f)),v(k.some(1.2f,2),.6f,k.some(1.4f,2.6f)),STONE,0,.4f);
 }
}
constexpr float ferryGone=102.03f;
inline Pose ferryAt(float film){
 float t=film-100.1f;
 return posed(v(16*t,-285+.4f*sinf(.8f*t),-14-1.5f*t),unit(v(16,0,-1.5f)),.03f*sinf(.6f*t));
}
inline void ferry(Mesh& m,float film){
 size_t first=m.vertices.size();
 traffic().draw(m,traffic().hulls[BARGE],ferryAt(film),1,.55f,ferryAt(100.1f).o);
 if(film>=ferryGone)std::fill(m.vertices.begin()+first,m.vertices.end(),v(0,bed-60,-60));
}
inline void bustle(Mesh& m,float film){float saved=m.seed;traffic().fly(m,film);traffic().ride(m,film);ferry(m,film);stroll(m,film);m.seed=saved;}
}
