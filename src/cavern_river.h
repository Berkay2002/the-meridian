#pragma once
#include "cavern_spans.h"

namespace cavern {
constexpr float brink=4.2f,quayEnd=quayFrom+2*quayHalf;
struct River : Spans{
 using Spans::Spans;
 struct Reach{V p,side;};
 struct Edge{V p,out;};
 std::vector<Reach> course;
 std::vector<Edge> rim[2];
 static V normal(int i){V sum=rgb(0);for(int k:{i-1,i})if(k>=0&&k+1<bends){Bend a=bend(k),b=bend(k+1);V run=unit(v(b.x-a.x,0,b.z-a.z));sum=sum+v(run.z,0,-run.x);}return unit(sum);}
 static V edge(V p,V way,float gap){
   float lo=0,hi=240;
   for(int k=0;k<20;k++){float u=.5f*(lo+hi);V q=p+way*u;(bank(q.x,q.z)<gap?lo:hi)=u;}
   return p+way*lo;
 }
 static float quay(V p){return floorAt(p.x,p.z)+.12f;}
 void survey(){
   for(int i=1;i+2<bends;i++){
     Bend a=bend(i),b=bend(i+1);
     int parts=int(hypotf(b.x-a.x,b.z-a.z)/(i==1?18:9));
     for(int k=0;k<parts;k++){float t=float(k)/parts;course.push_back({v(mix(a.x,b.x,t),0,mix(a.z,b.z,t)),unit(mix(normal(i),normal(i+1),t))});}
   }
   for(int s=0;s<2;s++)for(const Reach& r:course){V way=r.side*(s?1.f:-1.f);rim[s].push_back({edge(r.p,way,brink),way});}
 }
 int at(float z)const{int best=0;for(int i=0;i<int(course.size());i++)if(fabsf(course[i].p.z-z)<fabsf(course[best].p.z-z))best=i;return best;}
 void sluice(const Frame& f){
   crate(f,v(0,-5,.7f),v(9,10,2),STONE,.12f,.36f);
   crate(f,v(0,-.6f,1),v(10,1.4f,3),STONE,.2f,.46f);
   cut(HOLLOW,0,.4f);
   for(int k=0;k<6;k++){float a=PI*k/6,b=PI*(k+1)/6;m.quad(f.at(3*cosf(a),-5+3*sinf(a),1.75f),f.at(3*cosf(b),-5+3*sinf(b),1.75f),f.at(3*cosf(b),-10,1.75f),f.at(3*cosf(a),-10,1.75f),CAVERN_MASS);}
   for(int k:{-2,-1,0,1,2})if(!chance(.2f))strut(f.at(1.1f*k,-9.5f,1.95f),f.at(1.1f*k,-2.6f,1.95f),.24f);
 }
 void flight(const Frame& f,int way){
   constexpr int steps=11;
   float drop=tide+.8f-f.o.y;
   crate(f,v(way*-9.f,drop-1.2f,3),v(8,3,5.4f),STONE,.14f,.4f);
   for(int k=0;k<steps;k++){float t=float(k)/steps;crate(f,v(way*(-5+12.f*t),.5f*(drop*(1-t)-6),2.1f),v(12.f/steps+.05f,6+drop*(1-t),3.4f),STONE,k%2?.1f:.26f,k%2?.18f:.4f);}
 }
 void jetty(const Frame& f,float reach){
   float y=-1.2f;
   for(float z=1;z<reach;z+=2.6f)if(!chance(.13f))crate(f.moved(0,0,z).tilted(Y,some(-.04f,.04f)),v(some(-.3f,.3f),y+some(-.1f,.1f),0),v(some(6.4f,7.6f),.45f,2.3f),STEEL,.05f,.4f);
   for(float z=4;z<reach+4;z+=7)for(int s:{-1,1})column(f.at(s*3.f,-14,z),f.at(s*3.f+some(-.3f,.3f),y+some(.5f,2.6f),z),.55f,.5f,STEEL,6,0,.4f);
   if(chance(.6f)){Frame q=f.moved(-2.6f,y,reach*.6f);building(Frame{q.o-q.y*0.f,q.x,q.y,q.z},5.2f,6,3.4f,.3f);}
 }
 void crane(const Frame& f,bool fallen){
   constexpr float high=13;
   Frame q=fallen?f.moved(0,-6,9).tilted(X,1.05f).tilted(Y,.3f):f;
   for(int k=0;k<4;k++)strut(q.at(k%2?4.4f:-4.4f,0,k<2?-7.f:1.f),q.at(k%2?3.f:-3.f,high,k<2?-5.f:-1.f),.9f,.04f,.4f);
   for(int s:{-1,1}){strut(q.at(s*4.1f,4,-6.6f),q.at(s*3.2f,high-1,-1.2f),.4f);strut(q.at(s*4.1f,4,.6f),q.at(s*3.2f,high-1,-4.8f),.4f);strut(q.at(s*4.2f,3,-6.8f),q.at(s*4.2f,3,.8f),.5f);}
   crate(q,v(0,high+.5f,-3),v(8,1.2f,7),STEEL,.05f,.4f);
   Frame t=q.moved(0,high+1,-3).tilted(Y,some(-1.1f,1.1f));
   crate(t,v(0,2.4f,-1.4f),v(4.4f,4.6f,6.4f),STEEL,.05f,.4f);crate(t,v(0,2,-6.2f),v(3.6f,3.4f,3.4f),STONE,0,.3f);
   V tip=t.at(0,14.5f,21),head=t.at(0,12,-1);
   for(int s:{-1,1}){strut(t.at(s*1.7f,1.5f,2),tip,.55f,.04f,.4f);strut(t.at(s*1.7f,4.6f,0),head,.45f,.04f,.4f);}
   for(int k=1;k<8;k++){float u=k/8.f;strut(mix(t.at(-1.7f,1.5f,2),tip,u),mix(t.at(1.7f,1.5f,2),tip,fminf(1,u+.1f)),.3f);}
   strut(head,tip,.2f);strut(head,t.at(0,4,-6.6f),.3f);
   if(!fallen){rope(tip,tip-Y*some(9,17),0,.12f,2);}
 }
 void hull(const Frame& f,float length,float beam,float deep,float hold,float share){
   constexpr int n=12;
   auto wide=[&](int i){float t=float(i)/n;return .5f*beam*fminf(1,fminf(.42f+3.4f*t,3.1f*powf(fmaxf(0,1-t),.72f)));};
   auto x=[&](int i){return length*(float(i)/n-.5f);};
   auto sheer=[&](int i){float t=float(i)/n;return 1.1f*deep*powf(fmaxf(0,t-.62f)/.38f,2)*.45f+.2f*deep*powf(fmaxf(0,.2f-t)/.2f,2);};
   float tone=some(.06f,.2f);
   for(int i=0;i<n;i++)for(int s:{-1,1}){
     bool gone=chance(share);
     V a=f.at(x(i),sheer(i),s*wide(i)),b=f.at(x(i+1),sheer(i+1),s*wide(i+1)),c=f.at(x(i+1),-deep,s*.62f*wide(i+1)),e=f.at(x(i),-deep,s*.62f*wide(i));
     strut(a,e,.4f,0,.3f);
     if(gone){strut(mix(a,b,.5f),mix(e,c,.5f),.4f,0,.3f);continue;}
     m.seed=keyed(STEEL,tone+some(0,.14f));
     m.quad(a,b,mix(b,c,.4f),mix(a,e,.4f),CAVERN_MASS);m.seed=keyed(STEEL,.02f+some(0,.1f));m.quad(mix(a,e,.4f),mix(b,c,.4f),c,e,CAVERN_MASS);
     strut(a,b,.45f,.2f,.5f);
   }
   for(int i=0;i<n;i++){
     float t=(i+.5f)/n;
     bool open=t>.5f-.5f*hold&&t<.5f+.5f*hold;
     V a=f.at(x(i),sheer(i)-.4f,-wide(i)),b=f.at(x(i+1),sheer(i+1)-.4f,-wide(i+1)),c=f.at(x(i+1),sheer(i+1)-.4f,wide(i+1)),e=f.at(x(i),sheer(i)-.4f,wide(i));
     if(open){
       cut(HOLLOW,0,.3f);m.quad(a-Y*(.7f*deep),b-Y*(.7f*deep),c-Y*(.7f*deep),e-Y*(.7f*deep),CAVERN_MASS);
       if(!chance(.3f))strut(mix(a,e,0),mix(a,e,chance(.7f)?1.f:.5f),.5f,.1f,.5f);
       cut(STEEL,tone+.06f,tone+.2f);m.quad(a,b,mix(b,c,.13f),mix(a,e,.13f),CAVERN_MASS);m.quad(mix(a,e,.87f),mix(b,c,.87f),c,e,CAVERN_MASS);
     }else if(!chance(.4f*share)){cut(STEEL,tone+.06f,tone+.22f);m.quad(a,b,c,e,CAVERN_MASS);}
   }
 }
 void barge(V p,float yaw,float lean,float dive,float length){
   Frame f=level(p,yaw).tilted(X,lean).tilted(Z,dive);
   hull(f,length,.24f*length,3.6f,.6f,.1f);
   crate(f,v(-.4f*length,1.6f,0),v(.12f*length,3.2f,.15f*length),STEEL,.08f,.35f);
   if(chance(.6f)){V a=f.at(.3f*length,0,0);strut(a,f.at(.3f*length+1,10,.6f),.4f);}
 }
 void steamer(V p,float yaw){
   Frame f=level(p,yaw).tilted(X,-.24f).tilted(Z,.055f);
   hull(f,92,15,9,.34f,.16f);
   crate(f,v(-27,2.7f,0),v(24,5.6f,11),STEEL,.12f,.3f);crate(f,v(-25,6.9f,0),v(17,2.8f,9),STEEL,.16f,.36f);crate(f,v(-19,9.6f,0),v(7,2.8f,11),STEEL,.16f,.36f);
   for(int s:{-1,1})for(int k=0;k<8;k++)slabOn(f,v(-37+2.9f*k,3,s*5.55f),v(1.3f,1.5f,.1f),HOLLOW,0,.4f);
   column(f.at(-28,8,0),f.at(-29,17,0),2.2f,2,STEEL,12,.05f,.25f);column(f.at(-29,15.4f,0),f.at(-29,16.4f,0),2.3f,2.3f,STEEL,12,.2f,.4f);
   strut(f.at(16,0,0),f.at(17,21,0),.8f);strut(f.at(17,5,0),f.at(3,13,2),.5f);strut(f.at(17,5,0),f.at(31,11,-2),.5f);rope(f.at(17,20,0),f.at(43,4,0),1,.13f,4);rope(f.at(17,20,0),f.at(-19,11,0),1.2f,.13f,4);
   for(int k=0;k<7;k++)lump(f.at(some(-14,14),-3,some(-4,4)),some(3,6),k%2?STEEL:ROCK,0,.3f);
 }
 void weir(int i){
   V a=rim[0][i].p,b=rim[1][i].p,run=b-a;
   float length=len(run),yaw=atan2f(run.x,run.z)-PI/2;
   int bays=int(length/12);
   Frame f=level(v(a.x,bed,a.z),yaw);
   float pitch=length/bays;
   for(int k=0;k<=bays;k++){
     Frame q=f.moved(pitch*k,0,0);
     bool fallen=k==4;
     frustum(q,-22,fallen?-3.f:4.f,2,9.5f,1.7f,8,STONE,.12f,.36f);
     V nose=q.at(0,-6,12.5f);
     cut(STONE,.1f,.3f);m.quad(q.at(-2,-22,9.5f),nose-Y*16,nose,q.at(-1.8f,-2,8.5f),CAVERN_MASS);m.quad(q.at(2,-22,9.5f),nose-Y*16,nose,q.at(1.8f,-2,8.5f),CAVERN_MASS);
     if(fallen)continue;
     for(int s:{-1,1})strut(q.at(0,4,s*3.f),q.at(0,13,s*2.2f),1.1f,.05f,.4f);
     crate(q,v(0,13.2f,0),v(2.2f,1.2f,6.4f),STEEL,.05f,.4f);
     if(k==bays)continue;
     float x=.5f*pitch;
     if(k!=3){
       crate(q,v(x,4.6f,5.4f),v(pitch,.9f,5),STONE,.16f,.4f);
       for(float z:{3.1f,7.7f})strut(q.at(0,6,z),q.at(pitch,6+some(-.4f,.1f),z),.25f);
       crate(q,v(x,13.3f,0),v(pitch,.9f,2.6f),STEEL,.05f,.4f);
       crate(q,v(x,15,0),v(4.6f,2.6f,3.6f),STEEL,.05f,.4f);
     }
     float lift=k%3==0?some(3,6):some(-1,0);
     if(k!=4)for(int j=0;j<4;j++){crate(q,v(x,-11.4f+lift+2.5f*j,0),v(pitch-3.4f,2.3f,1),STEEL,.05f,.34f);crate(q,v(x,-10.3f+lift+2.5f*j,.7f),v(pitch-3.4f,.5f,.9f),STEEL,.1f,.4f);}
     for(int s:{-1,1})strut(q.at(x+s*2,-2+lift,0),q.at(x+s*2,13,0),.3f);
   }
   for(int s:{0,1}){
     Frame q=f.moved(s?length+1:-13,0,6);
     building(q,12,12,16,0);
   }
   Frame lock=f.moved(17,0,-30);
   for(int s:{0,1})crate(lock,v(s*14.f,-8,0),v(4,16.6f,58),STONE,.12f,.34f);
   for(int e:{-1,1})for(int s:{0,1})crate(lock.moved(s?12:2,-7,e*24.f).tilted(Y,(s?1:-1)*(e>0?.42f:1.2f)),v(s?-2.8f:2.8f,0,0),v(6.2f,14,.9f),STEEL,.05f,.36f);
   for(int e:{-1,1})for(int s:{0,1})strut(lock.at(s*14.f-4,1.6f,e*24.f),lock.at(s*14.f+5,1.4f,e*24.f+some(-2,2)),.8f);
   barge(lock.at(7,-7.5f,3),lock.z.x>0?1.4f:1.6f,.1f,.03f,24);
 }
 void oldBridge(int i){
   V a=rim[0][i].p,b=rim[1][i].p,run=b-a;
   a=a-unit(run)*9;b=b+unit(run)*9;run=b-a;
   float length=len(run),yaw=atan2f(run.x,run.z)-PI/2;
   int spans=int(length/21);
   float span=length/spans;
   Frame f=level(v(a.x,bed,a.z),yaw);
   auto deckAt=[&](int k){float t=(k+.5f)/spans;return 4.5f+5.5f*4*t*(1-t);};
   for(int k=0;k<spans;k++){
     Frame q=f.moved(span*(k+.5f),0,0);
     float top=deckAt(k);
     bool gone=k==3||k==4;
     if(k){Frame p=f.moved(span*k,0,0);bool stub=k==4;float high=stub?-3.f:.5f*(deckAt(k-1)+top);frustum(p,-20,high-1,3.2f,8.4f,2.6f,7.2f,STONE,.1f,.34f);for(int s:{-1,1}){cut(STONE,.12f,.4f);V nose=p.at(0,-5,s*13.f);m.tri(p.at(-3,-20,s*8.4f),nose,p.at(-2.7f,-3,s*7.6f),CAVERN_MASS);m.tri(p.at(3,-20,s*8.4f),nose,p.at(2.7f,-3,s*7.6f),CAVERN_MASS);m.tri(p.at(-2.7f,-3,s*7.6f),nose,p.at(2.7f,-3,s*7.6f),CAVERN_MASS);}}
     Arch bow{span,5.4f,14,top-1,7.4f};
     if(gone){
       if(k==3)arch(q,bow,.72f,1);else arch(q,bow,0,.3f);
       rubble(q.at(0,tide-bed-.5f,some(-4,4)),8);
       continue;
     }
     arch(q,bow);
     crate(q,v(0,top-.5f,0),v(span,1.2f,15),STONE,.16f,.4f);
     for(int s:{-1,1}){
       if(chance(.7f)&&k>0){Frame h=q.moved(-.46f*span,top,s*7.6f);if(s<0)h=q.moved(.46f*span,top,s*7.6f).tilted(Y,PI);Ward& own=*this;float w=own.decay;own.decay=.34f;Frame g=h;building(Frame{g.o,g.x,g.y,g.z},.92f*span,5.4f,some(6,11),.1f);own.decay=w;}
       else crate(q,v(0,top+.7f,s*7.2f),v(span,1.7f,.7f),STONE,.2f,.46f);
     }
   }
 }
 void drowned(V c,float reach,int houses){
   for(int k=0;k<houses;k++){
     float a=2*PI*(k+some(-.2f,.2f))/houses,out=reach*some(.35f,1);
     V p=v(c.x+cosf(a)*out,tide-some(5,11),c.z+sinf(a)*out);
     if(bank(p.x,p.z)>-14)continue;
     Frame f=level(p,some(0,.5f)+PI/2*d.choose(4)).tilted(X,some(-.1f,.1f)).tilted(Z,some(-.1f,.1f));
     building(f.moved(-6,0,5),some(9,14),some(9,11),some(6,14),.2f);
   }
   rubble(v(c.x,tide-.8f,c.z),.6f*reach);
 }
 void quays(){
   for(int s=0;s<2;s++)for(int i=0;i+1<int(rim[s].size());i++){
     V a=rim[s][i].p,b=rim[s][i+1].p;
     float length=len(b-a);
     if(length<.8f)continue;
     bool plain=.5f*(a.z+b.z)>760||.5f*(a.z+b.z)<60;
     auto on=[&](const Edge& e,float gap){V p=edge(e.p-e.out*20,e.out,gap);p.y=quay(p);return p;};
     V rows[2][4]={{on(rim[s][i],brink),on(rim[s][i],11),on(rim[s][i],18),on(rim[s][i],quayEnd+1)},{on(rim[s][i+1],brink),on(rim[s][i+1],11),on(rim[s][i+1],18),on(rim[s][i+1],quayEnd+1)}};
     for(int k=0;k<3;k++){cut(STONE,.02f,.12f);m.quad(rows[0][k],rows[1][k],rows[1][k+1],rows[0][k+1],CAVERN_MASS);}
     a=rows[0][0];b=rows[1][0];
     V along=unit(v(b.x-a.x,0,b.z-a.z)),out=cross(Y,along);
     V middle=(a+b)*.5f;
     if(dot(out,rim[s][i].out)>0)out=-out;
     Frame f{middle,cross(Y,out),Y,out};
     length=hypotf(b.x-a.x,b.z-a.z)+.5f;
     cut(STONE,.04f,.3f);
     m.quad(a,b,b-Y*17+out*1.4f,a-Y*17+out*1.4f,CAVERN_MASS);
     crate(f,v(0,.25f,0),v(length,1,2.3f),STONE,.18f,.46f);
     if(plain)continue;
     crate(f,v(0,-4.6f,.5f),v(length,.9f,1),STONE,.1f,.34f);
     if(i%3==0)crate(f,v(0,-6,.8f),v(2.6f,11.4f,1.9f),STONE,.12f,.4f);
     if(i%2==0)column(f.at(1,.7f,.3f),f.at(1,1.8f,.3f),.42f,.5f,STEEL,7,0,.4f);
     if(chance(.55f))crate(f,v(some(-1,1),1.2f,-2.2f),v(length*some(.5f,1),1.4f,.55f),STONE,.16f,.44f);
     int key=i+5*s;
     if(key%13==4)sluice(f);
     else if(key%13==9)flight(f,chance(.5f)?1:-1);
     else if(key%19==14)jetty(f,some(17,30));
     if(key%17==7&&middle.z>190)crane(f.moved(0,.3f,-1),key%34==24);
   }
 }
 void wrecks(){
   auto midway=[&](float z,float aside){const Reach& r=course[at(z)];V p=r.p+r.side*aside;p.y=tide;return p;};
   steamer(midway(468,18)+Y*3.4f,2.62f);
   barge(midway(330,-22)+Y*1.6f,1.1f,.16f,.09f,34);
   barge(midway(318,12)+Y*.4f,2.4f,-.3f,.02f,29);
   barge(midway(186,17)+Y*1.8f,1.75f,.05f,-.03f,32);
   barge(midway(158,-16)+Y*.7f,1.3f,.42f,.12f,27);
   barge(midway(545,-62)+Y*1.2f,.4f,.1f,-.12f,36);
   barge(midway(120,8)+Y*1.7f,1.5f,-.08f,0,30);
   drowned(midway(588,36),42,9);
   drowned(midway(424,-46),19,4);
   for(int i=0;i<46;i++){
     V p=midway(some(100,760),some(-60,60));
     if(bank(p.x,p.z)>-5)continue;
     lump(p-Y*.4f,some(2,6),chance(.6f)?STONE:STEEL,.04f,.4f);
   }
 }
 void build(){
   survey();
   d.s=71993;quays();
   d.s=72613;weir(at(232));
   d.s=73133;oldBridge(at(398));
   d.s=73867;wrecks();
 }
};
}
