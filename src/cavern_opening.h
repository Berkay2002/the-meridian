#pragma once
#include "cavern_piers.h"
#include "cavern_well.h"

namespace cavern {
struct Skylight : Pillar{
 static constexpr int around=96,arms=11,tiers=4;
 static constexpr float throat=226,hubTop=-97,armFoot=211,tierFrom=.2f,tierHigh=17;
 V hub=v(18,0,-11);
 Skylight(Mesh& mesh):Pillar(mesh,90533,1,skylightR,0){}
 static float clear(float y){return skyR+2.5f+.14f*fmaxf(0,skylightTop-y);}
 static Frame outward(V p,float a){return level(p,PI/2-a);}
 static Frame inward(V p,float a){return level(p,-PI/2-a);}
 static float turnOf(int i,int n){return 2*PI*i/n;}

 void sheet(V a,V b,V c,V e,float thick){
   V drop=Y*thick;
   m.quad(a,b,c,e,CAVERN_MASS);m.quad(a-drop,e-drop,c-drop,b-drop,CAVERN_MASS);
   m.quad(a,a-drop,b-drop,b,CAVERN_MASS);m.quad(b,b-drop,c-drop,c,CAVERN_MASS);
   m.quad(c,c-drop,e-drop,e,CAVERN_MASS);m.quad(e,e-drop,a-drop,a,CAVERN_MASS);
 }
 void rods(V p,V way,int count,float spread,float length){
   V side=unit(cross(way,Y));
   for(int i=0;i<count;i++){
     V a=p+side*(spread*some(-.5f,.5f)),b=a+way*(length*some(.3f,1))-Y*(length*some(0,.3f));
     strut(a,b,.5f,0,.1f);strut(b,b+way*(length*some(.05f,.3f))-Y*(length*some(.2f,.8f)),.4f,0,.1f);
   }
 }
 void girder(V a,V b,float highA,float highB,float wide,int bays,float w,float lost=.05f){
   V run=unit(b-a),side=unit(cross(run,Y))*(.5f*wide);
   auto top=[&](int i){return mix(a,b,float(i)/bays);};
   auto foot=[&](int i){float t=1-float(i)/bays;return top(i)-Y*mix(highB,highA,t*t);};
   for(int i=0;i<bays;i++){
     V p=top(i),q=top(i+1),u=foot(i),x=foot(i+1);
     for(int s:{-1,1}){
       V o=side*float(s);
       strut(p+o,q+o,1.7f*w,.1f,.6f);strut(u+o,x+o,1.9f*w,.1f,.6f);
       if(!chance(lost))strut(u+o,p+o,w);
       if(!chance(lost))strut((i%2?p:u)+o,(i%2?x:q)+o,1.1f*w);
       if(highA>14&&i<bays/3)strut((i%2?u:p)+o,(i%2?q:x)+o,.7f*w);
       Frame f=level((i%2?u:p)+o,atan2f(run.x,run.z));
       slabOn(f,rgb(0),v(.5f*w,3.1f*w,3.4f*w),STEEL,.2f,.8f);
     }
     strut(p-side,p+side,w);strut(u-side,u+side,w);strut(p-side,q+side,.7f*w);
     if(i%2)strut(u-side,x+side,.7f*w);
   }
 }
 void severed(V a,V way,float high,float wide,float w){
   V side=unit(cross(way,Y))*(.5f*wide);
   for(int s:{-1,1})for(int t:{0,1}){
     V p=a+side*float(s)-Y*(high*t),q=p+way*some(2,9)-Y*some(0,3);
     strut(p,q,1.5f*w);strut(q,q+way*some(1,4)-Y*some(1,6),1.2f*w);
     if(chance(.6f))trail(q,some(12,58),some(.2f,.4f));
   }
 }

 void disc(){
   for(int i=0;i<around;i++){
     float a=turnOf(i,around),b=turnOf(i+1,around);
     m.seed=fitting(SKY);
     m.tri(Y*skylightTop,spoke(a,skyR+1,skylightTop),spoke(b,skyR+1,skylightTop),CAVERN_LAMP);
     cut(HOLLOW);
     m.tri(Y*(skylightTop+.6f),spoke(a,skyR+2,skylightTop+.6f),spoke(b,skyR+2,skylightTop+.6f),CAVERN_MASS);
   }
 }
 void bay(float a,float b,float out,float low,float high,int i){
   float width=out*(b-a),middle=.5f*(a+b),pick=d();
   Frame f=inward(spoke(middle,out,low),middle);
   float tall=high-low;
   if(pick<.34f){
     m.seed=keyed(d.choose(SKINS),d());
     m.panel(f.at(0,.5f*tall,0),f.x*(.5f*width),f.y*(.5f*tall),CAVERN_WALL);
   }else{
     cut(i%5==0?STEEL:STONE,.3f,1);
     m.panel(f.at(0,.5f*tall,0),f.x*(.5f*width),f.y*(.5f*tall),CAVERN_MASS);
     if(pick<.74f){
       float w=width*some(.3f,.62f),h=tall*some(.42f,.66f),x=width*some(-.12f,.12f);
       slabOn(f,v(x,.5f*h+.6f,.1f),v(w,h,.3f),HOLLOW,0,.3f);
       slabOn(f,v(x,h+1.1f,.6f),v(w+1.8f,.9f,1.4f),STONE);
       for(int s:{-1,1})slabOn(f,v(x+s*(.5f*w+.4f),.5f*h+.6f,.5f),v(.8f,h,1.1f),STONE);
       if(chance(.4f))slabOn(f.moved(x+some(-.3f,.3f)*w,.5f*h,.7f).tilted(Z,some(-.5f,.5f)),rgb(0),v(.5f*w,some(1,2.4f),.3f),STEEL);
     }else if(pick<.88f)for(float y=.18f;y<.9f;y+=.17f)slabOn(f,v(0,y*tall,.4f),v(.84f*width,.5f,.9f),STEEL);
   }
   slabOn(f,v(-.5f*width,.5f*tall,.5f),v(1.1f,tall,1.3f),i%2?STEEL:STONE);
 }
 void floorRing(float inner,float out,float y,float thick,int n,float from,float sweep,float broken){
   int lost=0;
   for(int i=0;i<n;i++){
     float a=from+sweep*i/n,b=from+sweep*(i+1)/n,deep=out-inner;
     int sector=int(floorf(.5f*(a+b)*wellSectors/(2*PI)));
     float reach=lost?some(.05f,.3f)*deep:fminf(deep,deep*(.5f+.05f*galleryReach(int(-y)/9,sector)));
     if(lost)lost--;else if(chance(broken))lost=1+d.choose(3);
     float ia=out-reach*some(.86f,1),ib=out-reach*some(.86f,1);
     cut(chance(.25f)?STEEL:STONE,.2f,.9f);
     sheet(spoke(a,ia,y),spoke(b,ib,y),spoke(b,out,y),spoke(a,out,y),thick);
     V edge=spoke(.5f*(a+b),.5f*(ia+ib),y),way=unit(v(-edge.x,0,-edge.z));
     strut(spoke(a,out-.94f*reach,y-thick),spoke(a,out,y-thick-.62f*reach),1.1f);
     if(i%2==0)slabOn(inward(spoke(a,out-.5f*reach,y-thick-.8f),a),rgb(0),v(1.2f,1.6f,reach),STEEL);
     if(reach>.6f*deep){
       if(!chance(.2f))slabOn(inward(spoke(.5f*(a+b),.5f*(ia+ib)+.4f,y),.5f*(a+b)),v(0,.8f,0),v(.97f*ia*(b-a),1.6f,.6f),chance(.5f)?STEEL:STONE,0,.4f);
     }else rods(edge-Y*.5f*thick,way,3,6,some(2,6));
     if(chance(.16f))trail(edge-Y*thick,some(7,42),some(.18f,.36f));
     if(chance(.09f)){
       Frame f=inward(edge-Y*some(3,9),.5f*(a+b)).tilted(X,some(-1.3f,-.5f)).tilted(Z,some(-.4f,.4f));
       slabOn(f,rgb(0),v(some(5,10),.9f,some(5,12)),STONE);
       rope(edge,f.o,0,.22f,2);
     }
   }
 }
 void flight(float a,float out,float low,float high,float run){
   constexpr int treads=9;
   float b=a+run/out;
   for(float r:{out-1.6f,out-4.4f})strut(spoke(a,r,low),spoke(b,r,high),.8f);
   for(int k=1;k<treads;k++){float t=float(k)/treads,c=mix(a,b,t);slabOn(inward(spoke(c,out-3,mix(low,high,t)),c),rgb(0),v(1.5f,.35f,3),STEEL);}
   strut(spoke(a,out-4.4f,low+1.8f),spoke(b,out-4.4f,high+1.8f),.3f);
 }
 void risers(float a,float out,float low,float high){
   int lines=2+d.choose(3);
   float r=some(.9f,1.7f);
   for(int k=0;k<lines;k++){
     float c=a+k*2.7f*r/out,top=chance(.2f)?mix(low,high,some(.4f,.8f)):high;
     conduit(spoke(c,out-r-.4f,low),spoke(c,out-r-.4f,top),r,9,8);
   }
   for(float y=low+4;y<high;y+=11)slabOn(inward(spoke(a+1.35f*(lines-1)*r/out,out-r,y),a),rgb(0),v(2.9f*r*lines,.8f,2.6f*r),STEEL);
 }
 void buttress(int i,float out,float low,float high){
   float a=2*PI*posts[i].turn,half=posts[i].half;
   constexpr int courses=5;
   for(int k=0;k<courses;k++){
     float y0=mix(low,high,float(k)/courses),y1=mix(low,high,(k+1.f)/courses),in=fmaxf(clear(y0),out-13+1.4f*(courses-1-k));
     Frame f=inward(spoke(a,.5f*(in+out),y0),a);
     slabOn(f,v(0,.5f*(y1-y0),0),v(2*half,y1-y0-.7f,out-in),STONE,.3f,.8f);
     slabOn(f,v(0,.3f,.4f),v(2*half+1.3f,1.1f,out-in+.8f),STEEL);
     for(int s:{-1,1})slabOn(f,v(s*(half-.7f),.5f*(y1-y0),.5f*(out-in)+.2f),v(1,y1-y0-1.6f,.7f),STEEL);
   }
 }
 void lining(){
   constexpr float levels[]={skylightLip,-126,-110,skylightTop};
   for(int k=0;k<3;k++)for(int i=0;i<around;i++)bay(turnOf(i,around),turnOf(i+1,around),throat,levels[k],levels[k+1],i);
   ring(skyR+.5f,throat+1,skylightTop-.4f,1.6f,around,STONE);
   for(float y:{levels[1],levels[2]})floorRing(clear(y),throat,y,1.5f,around,0,2*PI,.1f);
   for(int i=0;i<buttresses;i++)if(i%5!=3)buttress(i,throat,skylightLip-6,skylightTop-1.6f);
   for(int i=0;i<13;i++)risers(some(0,2*PI),throat,skylightLip,skylightTop-2);
   for(int i=0;i<11;i++){int k=d.choose(2);flight(some(0,2*PI),throat,levels[k],levels[k+1],some(15,22));}
 }
 void lip(){
   float tone=some(.3f,.6f);
   for(int i=0;i<2*around;i++){
     float a=turnOf(i,2*around),b=turnOf(i+1,2*around),bite=noiseAt(i),in=skylightR-3+(bite>.7f?26*(bite-.7f)/.3f:some(-1.2f,1.6f));
     m.seed=keyed(STONE,tone+some(-.15f,.15f));
     sheet(spoke(a,in,-139),spoke(b,in+some(-1,1),-139),spoke(b,257,-139),spoke(a,257,-139),2.6f);
     if(bite<=.7f){cut(STEEL,.1f,.6f);sheet(spoke(a,225,-141.4f),spoke(b,225,-141.4f),spoke(b,229,-141.4f),spoke(a,229,-141.4f),10.6f);}
     if(bite>.7f){rods(spoke(a,in,-140),unit(v(-cosf(a),0,-sinf(a))),4,6,some(4,13));if(chance(.4f))trail(spoke(a,in,-141),some(20,90),some(.2f,.44f));}
     if(i%4==0){Frame f=inward(spoke(a,240,-145.2f),a);slabOn(f,rgb(0),v(1.8f,6.8f,32),STEEL,.1f,.6f);slabOn(f,v(0,-3.6f,0),v(4.4f,1,32),STEEL,.3f,.8f);}
     if(i%4==2&&!chance(.3f))slabOn(inward(spoke(a,some(233,248),-143.6f),a),rgb(0),v(some(5,9),some(2,4),some(6,15)),chance(.5f)?STEEL:STONE);
   }
   for(float out:{231.f,234.f,252.f})for(int i=0;i<around;i++)if(!chance(.06f))conduit(spoke(turnOf(i,around),out,-150.4f),spoke(turnOf(i+1,around),out,-150.4f),out>250?1.7f:1.1f,8,8);
   ring(243,248,-149.2f,2.2f,around,STEEL,.03f);ring(250,276,-127,12,72,STONE);
   for(int i=0;i<24;i++){
     float a=turnOf(i,24)+.13f;
     Frame f=inward(spoke(a,240,-153),a);
     float pick=d();
     if(pick<.35f){V p=f.at(-6,-2,0),q=f.at(6,-2,0);column(p,q,2.7f,2.7f,STEEL,12);for(float t:{.2f,.8f})column(mix(p,q,t-.04f),mix(p,q,t+.04f),3.1f,3.1f,STEEL,12);}
     else if(pick<.6f){m.seed=keyed(d.choose(SKINS),d());block(f,v(0,-4,0),v(some(7,12),some(6,11),some(7,13)),CAVERN_WALL);slabOn(f,v(0,1,0),v(13,1.2f,14),STEEL);}
     if(chance(.55f))trail(f.at(some(-5,5),-2,some(-8,8)),some(14,76),some(.2f,.42f));
     if(i%3==0)glowAt(f.at(0,-9.5f,3),1.6f,WARNING);
   }
 }
 static float noiseAt(int i){
   float x=turnOf(i,2*around);
   return .5f+.27f*sinf(3*x+1.1f)+.2f*sinf(7*x+.4f)+.16f*sinf(17*x+2)+.12f*sinf(41*x);
 }
 void fallen(float a,float out,float length,float lean){
   Frame f=inward(spoke(a,out,-143),a).tilted(X,lean).tilted(Z,some(-.25f,.25f));
   int bays=int(length/7);
   for(int k=0;k<bays;k++){
     float y0=-length*k/bays,y1=-length*(k+1)/bays,w=8.5f-1.5f*float(k)/bays;
     for(int s:{-1,1}){strut(f.at(s*w,y0,0),f.at(s*w,y1,0),1.3f);strut(f.at(s*w,y0,-4),f.at(s*w,y1,-4),.9f);strut(f.at(s*w,y0,0),f.at(s*w,y0,-4),.7f);}
     strut(f.at(-w,y0,0),f.at(w,y0,0),1);
     if(chance(.66f)){Frame g=f.moved(some(-2,2),.5f*(y0+y1),-1).tilted(Z,some(-.15f,.15f));slabOn(g,rgb(0),v(w*some(1,1.8f),6.1f,.9f),chance(.6f)?STONE:STEEL);}
     else strut(f.at(-w,y0,-1),f.at(w,y1,-1),.8f);
   }
   for(int k=0;k<5;k++)trail(f.at(some(-8,8),-length*some(.6f,1),-1),some(10,60),some(.2f,.4f));
 }
 void wreckage(){
   fallen(-1.66f,226,46,-.5f);fallen(-1.02f,229,28,-.32f);fallen(-.52f,227,37,-.62f);fallen(2.44f,231,41,-.42f);fallen(-2.36f,229,24,-.2f);
   for(int i=0;i<30;i++){
     constexpr float worst[]={-1.7f,-.45f,2.5f};
     float a=worst[d.choose(3)]+some(-.4f,.4f)*some(.3f,1),h=some(4,12)+20*powf(d(),4);
     Frame f=outward(spoke(a,some(224,244),-143),a).tilted(X,some(-.24f,.24f)).tilted(Z,some(-.3f,.3f));
     slabOn(f,v(0,-.5f*h,0),v(some(3,9),h,some(1,2.4f)),chance(.6f)?STONE:STEEL,0,.6f);
     rods(f.at(0,-h,0),v(0,-1,0)+f.x*some(-.3f,.3f),2,3,some(2,7));
     if(chance(.4f))trail(f.at(0,-h,0),some(10,54),some(.18f,.42f));
   }
 }
 void terraces(){
   for(int k=0;k<tiers;k++){
     float out=237+13.f*k,top=skylightLip-tierHigh*k,low=top-tierHigh,from=tierFrom+.09f*k,sweep=PI-2*from;
     constexpr int parts=64;
     int lost=0;
     for(int i=0;i<parts;i++){
       float a=from+sweep*i/parts,b=from+sweep*(i+1)/parts;
       if(lost){lost--;if(chance(.6f))trail(spoke(a,out+2,top-1),some(5,24),.3f);continue;}
       if(chance(.03f+.03f*k)){lost=1+d.choose(3);continue;}
       bay(a,b,out,low,top,i);
       if(chance(.3f))glowAt(spoke(a,out-2.6f,low+2),1.1f,chance(.7f)?TUBE:BULB);
       if(i%2==0)slabOn(inward(spoke(a,out-9,.5f*(low+top)),a),rgb(0),v(1.3f,tierHigh-1,1.3f),STONE,.4f,1);
     }
     floorRing(out-11,out+14,low+1.6f,1.9f,parts,from,sweep,.05f+.03f*k);
     for(int i=0;i<5;i++)risers(from+sweep*some(.04f,.94f),out,low+1.6f,top);
     for(int i=0;i<4;i++)flight(from+sweep*some(.05f,.85f),out-2,low+1.6f,top+1.6f,some(17,24));
     for(int i=0;i<buttresses;i++){
       float a=2*PI*posts[i].turn;
       if(a<from||a>from+sweep||(i*5+k)%7==0)continue;
       Frame f=inward(spoke(a,out-5,low),a);
       float half=posts[i].half;
       slabOn(f,v(0,.5f*tierHigh,0),v(2*half,tierHigh,11),STONE,.3f,.8f);slabOn(f,v(0,1,.5f),v(2*half+1.6f,1.6f,12.4f),STEEL);
       for(int s:{-1,1})slabOn(f,v(s*(half-.8f),.5f*tierHigh,5.8f),v(1.1f,tierHigh-3,.9f),STEEL);
     }
   }
 }
 static constexpr float gearR=54,cageR=11;
 static float armTurn(int k){return turnOf(k,arms)+.2f;}
 void gear(const Frame& f,float r,float from,float to,int teeth,float high,float deep,float lost){
   int n=2*teeth;
   for(int i=0;i<n;i++){
     float a=mix(from,to,float(i)/n),b=mix(from,to,(i+1.f)/n),c=.5f*(a+b),wide=r*(b-a);
     V away=f.x*cosf(c)+f.z*sinf(c),across=f.z*cosf(c)-f.x*sinf(c);
     Frame g{f.o+away*r,across,f.y,-away};
     slabOn(g,rgb(0),v(wide+.3f,high,deep),STEEL,.2f,.6f);
     slabOn(g,v(0,.5f*high+.3f,0),v(wide+.3f,.8f,deep+1.8f),STEEL,.3f,.7f);
     if(i%2==0||chance(lost))continue;
     bool broken=chance(.2f);
     float out=broken?some(1.2f,2.6f):4.8f;
     slabOn(g,v(broken?some(-.6f,.6f):0,0,-.5f*(deep+out)),v(.92f*wide,.84f*high,out),STEEL,.2f,.6f);
   }
 }
 void chain(V a,float length,float r){
   int links=1+int(length/(5.5f*r));
   float turn=some(0,2*PI),drift=length*some(.01f,.06f);
   V fall=v(cosf(turn)*drift,-length,sinf(turn)*drift),side=v(cosf(turn),0,sinf(turn));
   for(int k=0;k<links;k++){
     V p=a+fall*(float(k)/links),q=a+fall*((k+1.12f)/links),o=(k%2?side:cross(Y,side))*(1.25f*r);
     strut(p-o,q-o,.8f*r,.1f,.5f);strut(p+o,q+o,.8f*r,.1f,.5f);
   }
 }
 void core(){
   V o=hub+Y*hubTop;
   constexpr float tornFrom=3.55f,tornTo=4.25f;
   constexpr int spokes=8,posts=6;
   gear(level(o-Y*8,0),gearR,tornTo-2*PI,tornFrom,26,7,4.4f,.14f);
   for(float a:{tornFrom,tornTo})for(int s:{-1,1})for(float y:{-5.5f,-10.5f}){float on=a==tornFrom?1.f:-1.f;V p=o+spoke(a,gearR+1.7f*s,y),q=o+spoke(a+on*some(.05f,.13f),gearR+1.7f*s+some(-3,3),y-some(0,4));strut(p,q,1.2f);strut(q,q+spoke(a+on*.5f*PI,some(1,4),-some(2,7)),.8f);}
   for(int k=0;k<spokes;k++){
     float a=turnOf(k,spokes)+.42f,b=turnOf(k+1,spokes)+.42f;
     bool torn=a>tornFrom-.1f&&a<tornTo+.1f;
     float out=torn?some(22,30):gearR-2;
     V p=o+spoke(a,cageR,-3.6f),q=o+spoke(a,out,-6),u=o+spoke(a,cageR,-13),w=o+spoke(a,out,torn?-9.5f:-10.6f);
     strut(p,q,1.6f,.2f,.6f);strut(u,w,1.6f,.2f,.6f);
     for(int i=0;i<4;i++){float t=.12f+.22f*i;strut(mix(p,q,t),mix(u,w,t),.8f);if(!chance(.15f))strut(mix(p,q,t),mix(u,w,t+.22f),.7f);}
     if(torn){severed(q,unit(q-p),3.4f,1,1.1f);continue;}
     if(!chance(.2f))strut(o+spoke(a,4.4f,-38),o+spoke(.5f*(a+b),gearR-2,-10),.7f,.1f,.5f);
     if(chance(.5f)){
       float from=k%2?a:mix(a,b,.55f),to=from+some(.24f,.36f),in=some(30,38);
       constexpr int planks=4;
       for(int i=0;i<planks;i++){
         float c=mix(from,to,float(i)/planks),e=mix(from,to,(i+1.f)/planks),edge=in+some(-3,7);
         cut(chance(.4f)?STONE:STEEL,.2f,.7f);
         sheet(o+spoke(c,edge,-4),o+spoke(e,edge+some(-2,2),-4),o+spoke(e,gearR-2,-4),o+spoke(c,gearR-2,-4),.9f);
         rods(o+spoke(.5f*(c+e),edge+.5f,-4.4f),spoke(c,-1,0),2,3,some(2,6));
       }
       strut(o+spoke(from,in,-5.4f),o+spoke(from,gearR-2,-5.4f),1);strut(o+spoke(to,in,-5.4f),o+spoke(to,gearR-2,-5.4f),1);
     }
   }
   column(o-Y*2,o-Y*61,2.6f,2.6f,STEEL,10,.2f,.6f);
   for(int k=0;k<posts;k++){
     float a=turnOf(k,posts)+.5f,b=turnOf(k+1,posts)+.5f;
     for(float y:{-3.6f,-13.f}){strut(o+spoke(a,cageR,y),o+spoke(b,cageR,y),1.8f,.2f,.6f);strut(o+spoke(a,2,y),o+spoke(a,cageR,y),1.3f,.2f,.6f);}
     strut(o+spoke(a,cageR,-3),o+spoke(a,cageR,-14),1.7f,.2f,.6f);
     strut(o+spoke(a,cageR,-14),o+spoke(a,4.4f,-42),1.5f,.2f,.6f);
     strut(o+spoke(a,8,-27),o+spoke(b,8,-27),1.1f,.2f,.6f);
     if(!chance(.3f))strut(o+spoke(a,cageR,-14),o+spoke(b,8,-27),.7f);
   }
   column(o-Y*42,o-Y*46,7.4f,7.4f,STEEL,16,.2f,.7f);column(o-Y*47.4f,o-Y*51,5.6f,5.6f,STEEL,16,.2f,.7f);
   Frame cabin=level(o+spoke(4.1f,12.5f,-52),1.1f);
   m.seed=keyed(STEEL,d());block(cabin,rgb(0),v(10,8,8),CAVERN_WALL);
   slabOn(cabin,v(0,4.6f,0),v(12,1.2f,10),STEEL);slabOn(cabin,v(0,-4.6f,0),v(12.6f,.9f,11),STEEL);
   strut(cabin.at(-4,5,0),o+spoke(4.1f,5,-43),1);strut(cabin.at(4,5,0),o+spoke(3.6f,6,-43),1);
   glowAt(cabin.at(5.4f,-5.6f,4.6f),1.4f,WARNING);
   for(int s:{-1,1})chain(o+X*(5.f*s)-Y*50,47,.62f);
   Frame block=level(o-Y*101,.7f);
   slabOn(block,rgb(0),v(13,7,4),STEEL,.2f,.6f);column(block.at(0,0,-3),block.at(0,0,3),4.6f,4.6f,STEEL,14);
   V bend=block.at(0,-4,0);
   for(int k=0;k<7;k++){auto at=[&](int i){float a=.62f*i;return bend+block.x*(5.2f*sinf(a))-Y*(8-6*cosf(a));};strut(at(k),at(k+1),2.1f-.17f*k,.2f,.6f);}
   strut(bend,bend-Y*3,2.2f);
   Frame shard=level(o+spoke(3.9f,30,-52),.6f).tilted(Z,.62f).tilted(X,-.35f);
   gear(shard,gearR,-.3f,.3f,4,7,4.4f,.1f);
   for(float t:{-.26f,.22f}){V p=shard.at(cosf(t)*gearR,3,sinf(t)*gearR);rope(o+spoke(t<0?tornFrom-.06f:tornTo+.06f,gearR,-8),p,some(1,3),.55f,6);}
   for(int k=0;k<9;k++){
     float a=some(0,2*PI);
     if(k%3)chain(o+spoke(a,gearR-1,-11),some(22,88),some(.45f,.7f));
     else trail(o+spoke(a,gearR+1,-11),some(40,120),some(.3f,.5f));
   }
 }
 void arm(int k){
   constexpr bool whole[arms]={true,true,false,false,true,true,false,false,true,false,false};
   float a=armTurn(k);
   V from=hub+spoke(a,gearR+2,hubTop-4),to=spoke(a,armFoot,hubTop-11),run=to-from,way=unit(run),side=unit(cross(way,Y));
   float length=len(run),yaw=atan2f(way.x,way.z);
   auto shoe=[&]{
     Frame f=level(spoke(a,armFoot+4,hubTop-15),yaw);
     slabOn(f,rgb(0),v(13,15,11),STONE);slabOn(f,v(0,-8.4f,1),v(16,2,13),STEEL);slabOn(f,v(0,8,-1),v(10,1.6f,13),STEEL);
     column(f.at(-6,1,-6.5f),f.at(6,1,-6.5f),2.7f,2.7f,STEEL,12);
     for(int s:{-1,1})strut(f.at(s*5,-9,2),spoke(a+s*.02f,throat,hubTop-40),2);
   };
   slabOn(level(from+way*1.2f-Y*6,yaw),rgb(0),v(8.6f,13,2.4f),STEEL,.2f,.6f);
   if(whole[k]){
     girder(from,to,15,8,6.5f,14,1.05f,.04f);shoe();
     constexpr int planks=26;
     for(int i=0;i<planks;i++){
       if(chance(.12f))continue;
       V p=mix(from,to,(i+.5f)/planks)+Y*1.1f;
       slabOn(level(p,yaw),rgb(0),v(6.2f,.5f,length/planks+.1f),STEEL);
       for(int s:{-1,1})if(!chance(.15f)){V q=p+side*(s*3.f),e=way*(.5f*length/planks);strut(q-e+Y*1.7f,q+e+Y*1.7f,.28f);strut(q-e,q-e+Y*1.7f,.26f);}
     }
     for(float x:{-4.3f,4.3f})conduit(from+side*x-Y*3,to+side*x-Y*3,x>0?1.1f:.7f,13,8);
     float t=some(.3f,.7f);
     V trolley=mix(from,to,t)-Y*(8+7*(1-t)*(1-t)+1.5f);
     slabOn(level(trolley,yaw),rgb(0),v(8.6f,2.6f,7),STEEL);strut(trolley,trolley-Y*some(24,58),.42f);
     for(int i=0;i<5;i++){
       float u=some(.1f,.8f),w=u+some(.06f,.16f);
       auto low=[&](float t){return mix(from,to,t)-Y*(8+7*(1-t)*(1-t));};
       rope(low(u),low(w),some(5,19),some(.22f,.4f),7);
       if(chance(.6f))trail(low(some(.05f,.95f)),some(12,70),some(.2f,.4f));
     }
   }else if(k==2){
     V tip=from+v(way.x*62,-54,way.z*62);
     girder(from,tip,15,8,6.5f,7,1.05f,.12f);severed(tip,unit(tip-from),8,6.5f,1);
     for(int s:{-1,1})rope(tip+side*(3.2f*s),spoke(a+.05f*s,throat-3,skylightLip+4),some(9,16),.42f,9);
     shoe();severed(to,-way,8,6.5f,1);
   }else{
     float stub=k==3?.2f:k==7?.1f:k==9?.27f:0;
     if(stub>0){V tip=mix(from,to,stub)-Y*(26*stub);girder(from,tip,19,mix(19.f,8.f,2*stub),6.5f,k==7?1:2,1.05f,0);severed(tip,way,mix(19.f,8.f,2*stub),6.5f,1);}
     if(k!=7){V end=mix(to,from,some(.08f,.2f))-Y*some(8,36);shoe();girder(to,end,8,7,6.5f,3,1.05f,.14f);severed(end,unit(end-to),7,6.5f,1);}
   }
 }
 void web(){
   for(float out:{74.f,128.f})for(int i=0;i<44;i++){
     float a=turnOf(i,44),b=turnOf(i+1,44);
     int k=int(a/(2*PI)*arms-.35f);
     if(k!=0&&k!=4)continue;
     V o=hub*(1-out/armFoot)+Y*(out>100?-111.f:-112.5f),p=o+spoke(a,out,0),q=o+spoke(b,out,0);
     strut(p,q,1.7f);strut(p-Y*4,q-Y*4,1.4f);strut(p,p-Y*4,.8f);strut(i%2?p:p-Y*4,i%2?q-Y*4:q,.8f);
     if(chance(.3f))trail(p-Y*4,some(9,50),.3f);
   }
 }
 void build(){
   size_t first=m.vertices.size();
   disc();lining();lip();wreckage();terraces();core();
   for(int k=0;k<arms;k++)arm(k);
   web();
   for(int i=0;i<13;i++){float a=some(0,2*PI);trail(spoke(a,some(120,206),-113),some(40,170),some(.22f,.5f));}
   V c=skylight();
   for(size_t i=first;i<m.vertices.size();i++)m.vertices[i]=m.vertices[i]+v(c.x,0,c.z);
 }
};
}
