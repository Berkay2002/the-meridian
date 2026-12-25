#pragma once
#include "depths_shaft.h"
#include "depths_embers.h"

namespace depths {
struct Derelict : Well{
 explicit Derelict(Mesh& mesh):Well(mesh){d=Dice{40961};}
 bool chance(float share){return d()<share;}
 void glowing(V p,V size,int which){lamp(p,size,which);}
 void rib(V p,V out,float w,float deep,float top,float bottom){
   Frame f=facing(p,out);
   float high=top-bottom,mid=.5f*(top+bottom);
   tint();
   block(f,v(0,mid,deep-.07f),v(w,high,.14f),DEEP_ARMOUR);
   block(f,v(0,mid,.07f),v(w,high,.14f),DEEP_ARMOUR);
   block(f,v(0,mid,.5f*deep),v(.16f,high,deep-.2f),DEEP_ARMOUR);
   int bays=int(high/1.7f);
   for(int i=0;i<=bays;i++)block(f,v(0,bottom+high*(i+.5f)/(bays+1),.5f*deep),v(w*.94f,.09f,deep-.22f),DEEP_ARMOUR);
   for(float y=bottom+some(1,4);y<top-1;y+=some(5.6f,7.4f)){
     tint();
     block(f,v(0,y,deep+.04f),v(w+.16f,1.3f,.1f),DEEP_ARMOUR);
     for(int s:{-1,1})for(int k=-2;k<=2;k++)m.drum(f.at(s*w*.36f,y+.24f*k,deep+.08f),.07f,.055f,.04f,DEEP_ARMOUR,6);
   }
 }
 void ribs(){
   for(int s:{-1,1}){
     for(float z:{-7.33f,0.f,7.33f})rib(v(s*wellX,0,z),X*float(-s),.92f,1.02f,-4.75f,-26.7f);
     for(float z:{-9.9f,-2.9f,10.3f})rib(v(s*wellX,0,z),X*float(-s),.8f,.95f,-40.3f,-79);
     rib(v(s*3.5f,0,wellZ),-Z,.92f,1.02f,-10.2f,-26.7f);
     rib(v(s*3.5f,0,-wellZ),Z,.92f,1.02f,-4.75f,-38.2f);
     rib(v(s*1.72f,0,wellZ+.1f),-Z,.5f,.62f,-40.3f,-79);
     rib(v(s*6.75f,0,wellZ+.1f),-Z,.5f,.7f,-40.3f,-79);
   }
 }
 void barrel(V p,float yaw,float lying){
   Frame f=level(p,yaw).tilted(X,lying);
   tint();
   m.tube(f.at(0,0,0),f.at(0,.92f,0),.3f,.3f,DEEP_PLATE,14);
   for(float y:{.02f,.32f,.62f,.9f})m.tube(f.at(0,y-.03f,0),f.at(0,y+.03f,0),.33f,.33f,DEEP_IRON,14);
 }
 void gallery(float y,float reach,float lost){
   int gap=0;
   around(wellX,wellZ,1.22f,[&](V p,V in,float w,int side,int){
     if(fabsf(p.x)>wellX-.7f&&fabsf(p.z)>wellZ-1.1f)return;
     Frame f=facing(p+Y*y,in);
     bool before=side==3&&p.x>-.3f&&p.x<4.1f&&y<-14&&y>-22;
     if(gap)gap--;else if(chance(lost*.4f))gap=1+d.choose(3);
     bool gone=gap>0||before;
     tint();
     block(f,v(-.5f*w,-.36f,.5f*reach),v(.14f,.4f,gone?reach*some(.4f,1):reach),DEEP_ARMOUR);
     bar(f.at(-.5f*w,-1.7f,.05f),f.at(-.5f*w,-.5f,reach*.86f),.13f,DEEP_ARMOUR);
     if(gone){
       if(chance(.55f))rebar(f.at(some(-.4f,.4f),-.1f,.1f),in,some(.7f,1.9f));
       if(chance(.4f)){tint();block(f.moved(0,-.3f,.2f).tilted(X,some(.7f,1.35f)),v(0,0,.6f),v(w*.9f,.07f,1.2f),DEEP_ARMOUR);}
       if(chance(.4f))dangle(f.at(some(-.4f,.4f),-.2f,some(.1f,.8f)),some(1.5f,6),some(.1f,.6f),some(.015f,.035f));
       return;
     }
     tint();
     float sag=chance(.2f)?some(.05f,.22f):some(-.02f,.03f);
     block(f.tilted(X,sag),v(0,-.09f,.5f*reach),v(w-.03f,.14f,reach),chance(.3f)?DEEP_ARMOUR:DEEP_STONE);
     block(f,v(0,-.26f,reach),v(w,.44f,.12f),DEEP_ARMOUR);
     bool open=chance(lost);
     float lean=some(-.05f,.12f);
     V foot=f.at(-.5f*w,0,reach),head=foot+Y*1.12f+in*lean;
     m.tube(foot,head,.045f,.038f,DEEP_ARMOUR,6);
     if(!open)for(float h:{.42f,.76f,1.1f}){V q=in*(lean*h);m.tube(foot+Y*h+q,foot+f.x*w+Y*(h+some(-.05f,.02f))+q,.03f,.03f,DEEP_ARMOUR,5);}
     else if(chance(.6f))bar(head,head+f.x*(w*.6f)-Y*some(.5f,1.6f)+in*some(.1f,.7f),.06f,DEEP_ARMOUR);
     float thing=d();
     if(thing<.13f)barrel(f.at(some(-.3f,.3f),chance(.4f)?.3f:0,some(.45f,.95f)),some(0,6),thing<.05f?1.57f:0);
     else if(thing<.26f)for(int k=0;k<4;k++)shard(f.at(some(-.5f,.5f),.1f,some(.2f,1.1f)),some(.2f,.62f),DEEP_RUBBLE,.5f);
     else if(thing<.36f){tint();block(level(f.at(0,.31f,.55f),some(0,3)),rgb(0),v(some(.6f,.95f),.62f,some(.45f,.7f)),DEEP_TIMBER);}
     else if(thing<.44f)furniture(f.at(0,0,.7f),1+3*d.choose(2),some(0,6));
   });
 }
 void galleries(){
   gallery(-13.4f,1.35f,.2f);
   gallery(-20.1f,1.5f,.42f);
   gallery(-26.6f,1.6f,.6f);
 }
 void mains(){
   tint();
   trunk(v(-wellX,-8.7f,9.75f),v(wellX,-8.45f,9.75f),.78f,DEEP_ARMOUR,3.3f,26);
   for(float x:{-6.2f,-5.1f,3.6f,5.f}){bar(v(x,-3.8f,9.f),v(x,-9.6f,8.88f),.13f,DEEP_ARMOUR);bar(v(x,-9.6f,8.88f),v(x,-9.6f,10.6f),.13f,DEEP_ARMOUR);}
   tint();
   trunk(v(5.62f,-10.7f,-wellZ),v(5.62f,-10.5f,wellZ-2),.7f,DEEP_ARMOUR,3.1f,24);
   m.tube(v(5.62f,-10.5f,wellZ-2),v(6.2f,-11.2f,wellZ-1.25f),.7f,.62f,DEEP_ARMOUR,24);
   trunk(v(6.2f,-11.2f,wellZ-1.25f),v(6.25f,-38,wellZ-1.25f),.55f,DEEP_ARMOUR,4.1f,20);
   tint();
   V broken=v(-5.6f,-7.35f,2.6f);
   trunk(v(-5.6f,-7.1f,-wellZ),broken,.72f,DEEP_ARMOUR,2.9f,24);
   m.seed=.3f;
   m.tube(broken+Z*.01f,broken+Z*.02f,.66f,.66f,DEEP_SHADE,24);
   for(int k=0;k<14;k++){
     float a=2*PI*k/14;
     V rim=v(cosf(a)*.7f,sinf(a)*.7f,0);
     Frame f=facing(broken+rim,unit(rim));
     tint();
     block(f.tilted(X,some(-.6f,.5f)),v(0,0,0),v(.3f,.06f,some(.3f,.9f)),DEEP_ARMOUR);
   }
   m.seed=.5f;
   for(int k=0;k<5;k++){
     float x=-5.9f+.15f*k;
     V last=broken+v(x-broken.x,-.55f,.1f);
     for(int i=1;i<=8;i++){
       float u=i/8.f;
       V next=broken+v(x-broken.x+.12f*sinf(3*u+k),-.55f-18*u*u-.6f*u,.1f+1.1f*sqrtf(u)+.1f*sinf(5*u+2*k));
       m.tube(last,next,.05f+.02f*u,.06f+.03f*u,DEEP_WATER,6);
       last=next;
     }
   }
   for(int s:{-1,1}){
     tint();
     trunk(v(s*6.1f,-40.6f,-9.9f+4.6f*(s<0)),v(s*6.1f,-79,-9.9f+4.6f*(s<0)),.58f,DEEP_ARMOUR,4.3f,20);
   }
 }
 void watched(){
   tint(.3f,.5f);
   slab(v(0,-25.3f,11.32f),v(1.04f,-21.3f,11.95f),DEEP_PLASTER);
   const float back=15.2f;
   slab(v(-1.4f,-25.75f,11.4f),v(4.2f,-25.45f,back),DEEP_TIMBER);
   m.seed=.27f;
   m.box(v(1.4f,-23.3f,back),v(5.8f,4.6f,.2f),DEEP_PLASTER);
   for(float x:{-1.4f,4.2f})m.box(v(x,-23.3f,13.5f),v(.2f,4.6f,3.6f),DEEP_PLASTER);
   m.box(v(1.4f,-21,13.5f),v(5.8f,.2f,3.6f),DEEP_SHADE);
   V p=hearth[WATCHED].p;
   glowing(p,v(.16f,.24f,.16f),PENDANT);
   tint();
   m.box(p-Y*.2f,v(.5f,.1f,.5f),DEEP_IRON);m.box(p-Y*.75f,v(.9f,1.f,.7f),DEEP_TIMBER);
   mannequin(v(1.62f,-25.45f,12.35f),PI+.12f,.02f,false);
   furniture(v(3.1f,-25.45f,12.5f),1,2.2f);
   V last=v(1.98f,-25.1f,10.95f);
   for(int k=1;k<=11;k++){
     V next=v(1.98f+.16f*sinf(.9f*k),-25.1f-1.18f*k,9.3f+.1f*cosf(1.3f*k));
     if(k==1)next.z=9.6f;
     m.seed=k%3?.12f:.95f;
     V mid=mix(last,next,.5f);
     m.tube(last,mid,.07f,.17f,DEEP_RAG,9);m.tube(mid,next,.17f,.07f,DEEP_RAG,9);
     m.tube(next+Y*.09f,next-Y*.09f,.13f,.13f,DEEP_RAG,8);
     last=next;
   }
 }
 void shoplight(){
   V p=hearth[SHOPLIGHT].p;
   for(float x:{-.9f,0.f,.9f})glowing(p+X*x,v(.62f,.09f,.12f),PENDANT);
   tint();
   m.box(p+Y*.12f,v(3,.12f,.3f),DEEP_IRON);
   bar(p+v(-1.4f,.1f,0),v(p.x-1.4f,-32.4f,p.z),.03f,DEEP_IRON);bar(p+v(1.4f,.1f,0),v(p.x+1.4f,-32.4f,p.z),.03f,DEEP_IRON);
   for(int i=0;i<4;i++)mannequin(v(-4.9f+2.9f*i,-39.2f,15.3f-.5f*(i%2)),PI+some(-.3f,.3f),some(-.06f,.06f),i%2);
 }
 void stove(V p){
   tint();
   m.drum(p,.95f,.36f,.4f,DEEP_IRON,14);
   m.drum(p+Y*.95f,.09f,.46f,.44f,DEEP_IRON,14);
   m.tube(p+Y*1.f,p+Y*3.4f,.11f,.11f,DEEP_IRON,9);
   m.tube(p+Y*3.4f,p+v(.4f,3.8f,1.4f),.11f,.11f,DEEP_IRON,9);
   glowing(p+v(0,.5f,-.4f),v(.34f,.3f,.05f),PENDANT);
   for(int k=0;k<3;k++)glowing(p+v(-.12f+.12f*k,.18f,-.4f),v(.06f,.09f,.05f),PENDANT);
 }
 void heap(const Frame& f,float x,float floor,float z){
   for(int i=0;i<9;i++){
     float up=.42f*(i/2);
     Frame g=level(f.at(x+some(-1,1)*(1.4f-.12f*i),floor+.25f+up,z+some(-.5f,.5f)),some(0,6)).tilted(v(some(-1,1),.01f,some(-1,1)),some(.2f,1.4f));
     tint();
     if(i%3==0){block(g,rgb(0),v(1.1f,1.9f,.55f),DEEP_TIMBER);block(g,v(0,0,.3f),v(1,1.75f,.04f),DEEP_TIMBER);}
     else furniture(g.o,i%3==1?1:4,some(0,6));
   }
   for(int i=0;i<3;i++){V a=f.at(x+some(-1.4f,1.4f),floor,z+1.2f);bar(a,f.at(x+some(-.8f,.8f),floor+some(1.6f,2.6f),z-.9f),.12f,DEEP_TIMBER);}
 }
 void shelves(const Frame& f,float x,float floor,float z,float w){
   tint();
   for(int s:{-1,1})block(f,v(x+s*.5f*w,floor+1.1f,z),v(.06f,2.2f,.42f),DEEP_TIMBER);
   for(int k=0;k<5;k++){
     float y=floor+.1f+.52f*k;
     block(f,v(x,y,z),v(w,.05f,.42f),DEEP_TIMBER);
     for(int i=0;i<int(w/.24f);i++)if(chance(.45f)){tint();float h=some(.12f,.38f);block(f,v(x-.5f*w+.16f+.24f*i,y+.5f*h+.02f,z+some(-.06f,.08f)),v(some(.1f,.2f),h,.22f),chance(.5f)?DEEP_TIMBER:DEEP_PLATE);}
   }
 }
 void washroom(const Frame& f,float x,float floor,float z){
   furniture(f.at(x,floor,z),3,atan2f(f.x.x,f.x.z)+PI/2);
   tint();
   m.drum(f.at(x+1.5f,floor,z-.8f),.8f,.09f,.08f,DEEP_FLESH,9);
   m.drum(f.at(x+1.5f,floor+.8f,z-.8f),.2f,.18f,.34f,DEEP_FLESH,12);
   for(float a:{-.5f,1.5f,1.75f})m.tube(f.at(x+a,floor,z-1.3f),f.at(x+a,floor+4.4f,z-1.3f),.06f,.06f,DEEP_IRON,8);
 }
 void room(const Frame& f,float x0,float x1,float floor,float ceiling,float deep,int look){
   float span=x1-x0,mid=.5f*(x0+x1),high=ceiling-floor,phase=some(0,6);
   int strips=std::max(3,int(span/.58f));
   U cover=look==2?DEEP_TILE:look==0||look==4?DEEP_TIMBER:DEEP_PLASTER;
   float slabTone=some(.2f,.6f);
   for(int i=0;i<strips;i++){
     float x=x0+span*(i+.5f)/strips,w=span/strips;
     float edge=.05f-.75f*sat(.5f+.5f*sinf(1.9f*x+phase))-(chance(.18f)?some(.4f,1.3f):some(0,.24f));
     m.seed=slabTone;
     block(f,v(x,floor-.19f,.5f*(edge-deep)),v(w+.005f,.34f,edge+deep),DEEP_STONE);
     tint(.3f,.6f);
     float bare=some(.08f,.5f);
     block(f,v(x,floor+.01f,.5f*(edge-bare-deep)),v(w-.015f,.07f,edge-bare+deep),cover);
     if(chance(.55f))rebar(f.at(x+some(-.2f,.2f),floor-.2f,edge-.05f),f.z,some(.3f,1.3f));
     if(chance(.12f))dangle(f.at(x,floor-.35f,edge-.2f),some(1,4),some(.1f,.5f),.022f);
   }
   for(float t:{.2f,.52f,.83f}){float x=x0+span*t;girder(f.at(x,floor-.6f,-deep),f.at(x,floor-.6f,some(-.5f,.75f)),.26f,.46f);}
   m.seed=some(0,1);
   block(f,v(mid,floor+.5f*high,-deep-.1f),v(span,high,.2f),DEEP_PLASTER);
   for(int s:{-1,1}){
     float x=s<0?x0+.09f:x1-.09f;
     m.seed=some(0,1);
     for(int k=0;k<5;k++){float front=some(-1.5f,-.1f)-(k==2?.5f:0);block(f,v(x,floor+high*(k+.5f)/5,.5f*(front-deep)),v(.18f,high/5+.01f,front+deep),DEEP_PLASTER);}
   }
   float door=mix(x0+1,x1-1,some(.15f,.85f));
   m.seed=.3f;
   block(f,v(door,floor+1.2f,-deep+.02f),v(1.05f,2.4f,.06f),DEEP_SHADE);
   tint();
   for(int s:{-1,1})block(f,v(door+s*.6f,floor+1.25f,-deep+.08f),v(.15f,2.5f,.2f),DEEP_TIMBER);
   block(f,v(door,floor+2.52f,-deep+.08f),v(1.35f,.16f,.2f),DEEP_TIMBER);
   if(look==0){
     furniture(f.at(x0+1.5f,floor+.04f,-2.1f),0,some(-.3f,.3f));
     furniture(f.at(x1-1,floor+.04f,-deep+.6f),2,atan2f(f.z.x,f.z.z));
     furniture(f.at(mid+.7f,floor+.04f,-1.4f),1,some(0,6));
   }else if(look==1){
     shelves(f,mid+.4f,floor+.04f,-deep+.4f,span*.46f);
     furniture(f.at(mid-.3f,floor+.4f,-1.9f),4,some(0,6));
     furniture(f.at(mid+1.1f,floor+.04f,-1.3f),1,some(0,6));
   }else if(look==2)washroom(f,mid-.8f,floor+.04f,-1.7f);
   else if(look==3)heap(f,door,floor+.04f,-deep+1.4f);
   if(chance(.7f)){
     V a=f.at(mid+some(-1,1),ceiling-.3f,-some(1,2.4f)),b=a+v(some(-.2f,.2f),-some(.8f,1.5f),some(-.2f,.2f));
     m.tube(a,b,.012f,.012f,DEEP_CABLE,4);
     m.tube(b,b-Y*.2f,.05f,.27f,DEEP_SHEET,12);
   }
 }
 void stair(const Frame& f,float floor,float ceiling,int key){
   const float half=.5f*(ceiling-floor);
   constexpr int steps=9;
   constexpr float from=-1.36f,to=1.36f;
   for(int b=0;b<2;b++){
     if((key*2+b)%7==3)continue;
     bool slipped=(key*2+b)%7==6;
     float z=b?-2.2f:-.85f,dir=b?-1.f:1.f;
     Frame g=f.moved(0,floor+b*half,z);
     if(slipped)g=g.tilted(Z,-.24f).moved(0,-.5f,.3f);
     auto at=[&](float u,float y,float w){return g.at(dir*mix(from,to,u),y+half*u,w);};
     tint();
     for(int i=0;i<steps;i++){
       if(chance(.1f))continue;
       V c=at((i+.5f)/steps,.5f*half/steps,0);
       Frame q{c,g.x,g.y,g.z};
       block(q,rgb(0),v(.34f,.07f,1.1f),DEEP_IRON);
     }
     for(int s:{-1,1}){
       bar(at(0,-.12f,s*.58f),at(1,-.12f,s*.58f),.2f,DEEP_IRON);
       if(s*(b?-1:1)<0&&slipped)continue;
       bar(at(0,1,s*.58f),at(1,1,s*.58f),.055f,DEEP_IRON);
       for(int k=0;k<4;k++)m.tube(at((k+.5f)/4,0,s*.58f),at((k+.5f)/4,1,s*.58f),.022f,.022f,DEEP_IRON,5);
     }
   }
   tint();
   block(f,v(0,floor-.08f,-1.5f),v(.5f,.16f,2.8f),DEEP_IRON);
   for(int s:{-1,1})block(f,v(s*1.52f,floor+half*(s>0)-.08f,-1.5f),v(.4f,.16f,2.8f),DEEP_PLATE);
 }
 void section(){
   Frame f=facing(v(0,0,wellZ),-Z);
   constexpr float level[8]={-39.7f,-46,-51.4f,-56.5f,-61.5f,-66.6f,-71.6f,-77};
   constexpr int left[7]={1,4,0,2,3,1,0},right[7]={0,3,2,1,5,0,1};
   m.seed=.4f;
   m.box(v(0,-39.9f,wellZ+3.05f),v(2*wellX+.4f,.5f,6),DEEP_STONE);
   for(int s:{-1,1})m.box(v(s*(wellX+.36f),-59.6f,wellZ+1),v(.7f,39.6f,2),DEEP_STONE);
   constexpr float deep=5.3f;
   wall(v(0,0,wellZ+3.35f),-Z,3.6f,-39.7f,vault,DEEP_BRICK);
   for(int k=0;k<7;k++){
     float floor=level[k+1],ceiling=level[k]-.36f;
     room(f,1.95f,7.2f,floor,ceiling,deep,left[k]);
     room(f,-7.2f,-1.95f,floor,ceiling,deep,right[k]);
     stair(f,floor,ceiling+.36f,k);
     for(int s:{-1,1}){
       tint();
       float inner=1.4f*(k%3==s+1),y=floor-.55f;
       girder(v(s*(1.7f+inner),y-(inner>0?.5f:0),wellZ-.12f),v(s*wellX,y,wellZ-.12f),.44f,.86f);
     }
   }
   V p=hearth[STOVE].p;
   stove(v(p.x,-51.35f,p.z+.55f));
   furniture(v(p.x-1.3f,-51.35f,p.z-.9f),1,.6f);
   furniture(v(p.x+1.4f,-51.35f,p.z+1.1f),0,.3f);
   m.seed=.12f;
   for(int k=0;k<3;k++)for(int i=0;i<7;i++){
     float x=-6.4f+1.15f*k+.13f*i;
     m.quad(v(x,-47.1f,12.1f+.05f*(i%2)),v(x+.13f,-47.1f,12.1f+.05f*((i+1)%2)),v(x+.13f,-48.6f-.3f*(k%2),12.1f+.05f*((i+1)%2)),v(x,-48.6f-.3f*(k%2)+.1f*sinf(3.f*i),12.1f+.05f*(i%2)),DEEP_RAG);
   }
   wire(v(-6.7f,-47.f,12.1f),v(-2.3f,-47.f,12.1f),.1f,.014f,6);
   p=hearth[REDROOM].p;
   for(float y:{0.f,-.34f,-.68f})glowing(p+v(.2f,y,.25f),v(.5f,.07f,.07f),PENDANT);
   tint();
   m.box(p+v(.2f,-.34f,.42f),v(.8f,1.3f,.24f),DEEP_IRON);m.box(p+v(.2f,-1.45f,.42f),v(.12f,1.1f,.12f),DEEP_IRON);
   mannequin(v(3.5f,-66.55f,11.85f),PI-.1f,.02f,false);
   for(int i=0;i<3;i++)furniture(v(2.7f+1.5f*i,-66.55f,14.6f+.3f*(i%2)),1,PI+some(-.2f,.2f));
   m.seed=.5f;
   m.quad(v(1.9f,-76.88f,11.4f),v(1.9f,-76.88f,16),v(6.9f,-76.88f,16),v(6.9f,-76.88f,11.4f),DEEP_WATER);
 }
 void tunnel(int s){
   Frame f=facing(v(s*wellX,tubeY,tubeZ),X*float(-s));
   constexpr int stones=22;
   for(int i=0;i<stones;i++){
     float a=2*PI*(i+.5f)/stones;
     Frame g=f.tilted(Z,a);
     tint(.2f,.9f);
     block(g,v(0,tubeR+.38f,-.12f+some(-.05f,.08f)),v(2*PI*(tubeR+.4f)/stones-.03f,.86f+(i%2)*.12f,1.1f),DEEP_STONE);
   }
   for(int k=0;k<8;k++){
     float z=-.6f-1.5f*k;
     m.seed=some(0,1);
     for(int i=0;i<18;i++){
       auto q=[&](int n,float w){float a=2*PI*n/18;return f.at(sinf(a)*tubeR,cosf(a)*tubeR,w);};
       m.quad(q(i,z),q(i+1,z),q(i+1,z-1.5f),q(i,z-1.5f),DEEP_BRICK);
     }
     Frame g=f.moved(0,0,z);
     tint();
     for(int i=0;i<14;i++){Frame h=g.tilted(Z,2*PI*(i+.5f)/14);block(h,v(0,tubeR-.12f,0),v(2*PI*tubeR/14+.04f,.26f,.3f),DEEP_IRON);}
   }
   m.seed=.3f;
   block(f,v(0,0,-12.6f),v(7,7,.1f),DEEP_SHADE);
   tint();
   block(f,v(0,-2.62f,-6.2f),v(4.2f,.5f,12.6f),DEEP_STONE);
   block(f,v(-2.35f,-1.95f,-5.6f),v(1.5f,1.2f,11),DEEP_PAVING);
   for(int k=0;k<3;k++)m.tube(f.at(2.9f,.5f+.32f*k,-.2f),f.at(2.9f,.5f+.32f*k,-12),.07f,.07f,DEEP_CABLE,7);
   for(int k=0;k<3;k++)dangle(f.at(2.7f,.5f+.32f*k,-.2f),some(3,9),some(.4f,1.4f),.045f);
   if(s>0)return;
   for(int i=0;i<9;i++)block(f,v(0,-2.3f,-.5f-1.2f*i),v(2.6f,.17f,.28f),DEEP_TIMBER);
   for(int k:{-1,1}){
     V last=f.at(k*.78f,-2.12f,-11);
     for(V q:{f.at(k*.78f,-2.12f,.2f),f.at(k*.8f,-2.5f,1.3f),f.at(k*.7f,-3.7f,2.2f),f.at(k*.5f,-5.6f,2.5f),f.at(k*.36f,-7.2f,2.6f)}){bar(last,q,.13f,DEEP_IRON);last=q;}
   }
   V p=hearth[TUNNEL].p;
   glowing(p,v(.24f,.24f,.24f),PENDANT);
   m.tube(p+Y*.12f,v(p.x,tubeY+3.2f,p.z),.02f,.02f,DEEP_CABLE,5);
 }
 void wreck(){
   V x=unit(v(.12f,-1,.16f)),y=unit(cross(v(.42f,0,-1),x)),z=cross(x,y);
   V centre=v(-4.3f,-60.3f,6.7f);
   Frame g{centre+x*.8f-y*1.65f,x,y,z};
   carriage(g);
   V hook=g.at(-6.6f,.1f,0);
   for(int k:{-1,1}){m.tube(hook+Z*(.3f*k),v(-4.5f,-53.4f,4.7f+.4f*k),.06f,.06f,DEEP_CABLE,8);wire(g.at(-6.4f,2.2f,k*1.1f),v(-6.9f,-47,6.4f+k*.9f),.5f,.045f,10);}
 }
 void cage(){
   Frame g=level(v(-4.35f,-35.2f,5.3f),.42f).tilted(Z,.2f).tilted(X,.14f);
   tint();
   block(g,v(0,0,0),v(2.2f,.16f,2.2f),DEEP_PLATE);
   block(g,v(0,2.7f,0),v(2.3f,.14f,2.3f),DEEP_PLATE);
   bar(g.at(-1.1f,2.95f,0),g.at(1.1f,2.95f,0),.24f,DEEP_IRON);
   for(int a:{-1,1})for(int b:{-1,1})bar(g.at(a*1.06f,0,b*1.06f),g.at(a*1.06f,2.7f,b*1.06f),.13f,DEEP_IRON);
   for(float y:{.55f,1.1f})for(int s:{-1,1})bar(g.at(s*1.06f,y,-1.06f),g.at(s*1.06f,y,1.06f),.07f,DEEP_IRON);
   for(int s:{-1,1}){bar(g.at(s*1.06f,.1f,-1),g.at(s*1.06f,2.6f,1),.06f,DEEP_IRON);bar(g.at(s*1.06f,2.6f,-1),g.at(s*1.06f,.1f,1),.06f,DEEP_IRON);}
   for(int k=0;k<6;k++)m.tube(g.at(-1+.15f*k,.1f,-1.08f),g.at(-1+.15f*k,2.6f,-1.08f),.022f,.022f,DEEP_IRON,5);
   V top=g.at(0,3.05f,0);
   m.tube(top,v(top.x+.1f,-4.7f,top.z),.045f,.045f,DEEP_CABLE,8);
   V last=g.at(.9f,2.9f,.5f);
   for(int k=1;k<=9;k++){V next=last+v(.12f*sinf(1.1f*k),-2.3f,.1f*cosf(1.7f*k));m.tube(last,next,.035f,.035f,DEEP_CABLE,6);last=next;}
 }
 void cavities(){
   for(const Flat& a:flats){
     Frame f=facing(v(a.side*wellX,0,0),X*float(-a.side));
     float p=a.side>0?a.a:-a.b,q=a.side>0?a.b:-a.a;
     float deep=some(4,5.5f);
     room(f,p,q,a.floor,a.ceiling,deep,a.look);
     tint();
     block(f,v(.5f*(p+q),a.ceiling+.14f,-.5f*deep-.3f),v(q-p+.3f,.3f,deep),DEEP_STONE);
     block(f,v(.5f*(p+q),a.floor-.56f,-1.2f),v(q-p+.6f,.38f,2.2f),DEEP_STONE);
     for(float x:{p-.28f,q+.28f})block(f,v(x,.5f*(a.floor+a.ceiling),-1.2f),v(.6f,a.ceiling-a.floor+.7f,2.2f),DEEP_STONE);
   }
 }
 void tornroom(){
   constexpr float floor=-61.6f,step=.5f;
   struct Layer{float top,thick,end,jag;U mat;};
   for(float z=brokenLow+.5f*step;z<brokenHigh;z+=step)for(Layer c:{Layer{floor,.1f,-6.9f,.6f,DEEP_TILE},{floor-.1f,.3f,-6.3f,.7f,DEEP_STONE},{floor-.4f,.46f,-5.7f,.9f,DEEP_BRICK}}){
     float u=(z-hearth[TORNROOM].p.z)/1.5f,end=c.end-2*expf(-u*u)+c.jag*(d()-.5f);
     tint();
     block(level(v(.5f*(end-brokenEdge),c.top-.5f*c.thick,z)),rgb(0),v(end+brokenEdge,c.thick,step-.02f),c.mat);
     if(c.mat==DEEP_STONE)for(int k=0;k<2;k++){
       V root=v(end,c.top-some(.08f,.2f),z+some(-.2f,.2f)),knee=root+v(some(.4f,1.1f),some(-.25f,.1f),some(-.15f,.15f));
       float r=some(.022f,.042f);
       m.tube(root,knee,r,r,DEEP_ARMOUR,7);m.tube(knee,knee+v(some(.1f,.5f),-some(.3f,1.3f),some(-.2f,.2f)),r,r,DEEP_ARMOUR,7);
     }
     if(c.mat==DEEP_BRICK&&chance(.5f))block(level(v(end+some(0,.3f),c.top-some(.25f,.6f),z),some(-.5f,.5f)).tilted(Z,-some(.2f,.9f)),rgb(0),v(some(.4f,.8f),.4f,some(.3f,.5f)),DEEP_BRICK);
   }
   tint();
   girder(v(-13,floor-1.1f,-12.1f),v(-4.9f,floor-1.1f,-12.1f),.4f,.66f,DEEP_ARMOUR);
   girder(v(-13,floor-1.1f,-14),v(-7.5f,floor-1.1f,-14),.4f,.66f,DEEP_ARMOUR);
   girder(v(-7.6f,floor-1.05f,-14),v(-5.2f,floor-2.7f,-14.2f),.4f,.66f,DEEP_ARMOUR);
   Frame hung=level(v(-6.1f,floor-1.9f,-12.75f),.1f).tilted(Z,-1.05f);
   tint();
   block(hung,rgb(0),v(1.5f,.3f,1),DEEP_STONE);
   for(float w:{-.4f,-.1f,.2f,.45f})m.tube(hung.at(-.75f,0,w),v(-7,floor-.25f,-12.75f+w),.03f,.03f,DEEP_ARMOUR,7);
   V p=hearth[TORNROOM].p;
   glowing(p,v(.2f,.28f,.2f),PENDANT);
   m.tube(p+Y*.14f,v(-6.7f,floor-.9f,-13.9f),.022f,.022f,DEEP_CABLE,5);
   rubble(v(-8.4f,-71.7f,-14),2.4f,1.1f,70,{DEEP_BRICK,DEEP_STONE,DEEP_TILE},.9f);
   furniture(v(-10.3f,floor,-12.6f),0,.5f);
   furniture(v(-9.7f,floor,-15),1,1.9f);
 }
 void watcher(){
   constexpr float floor=-71.7f;
   V p=hearth[WATCHER].p;
   glowing(p,v(.26f,.3f,.26f),PENDANT);
   m.tube(p+Y*.15f,v(p.x,-62.1f,p.z),.022f,.022f,DEEP_CABLE,5);
   Frame f=level(v(8.1f,floor,-13.5f),-PI/2-.25f);
   m.seed=.5f;
   auto limb=[&](V a,V b,float r,float q){m.tube(f.at(a.x,a.y,a.z),f.at(b.x,b.y,b.z),r,q,DEEP_SHADE,14);};
   for(int s:{-1,1}){
     limb(v(s*.21f,0,0),v(s*.13f,1,0),.075f,.11f);
     limb(v(s*.31f,1.66f,0),v(s*.43f,1.24f,.02f),.09f,.075f);limb(v(s*.43f,1.24f,.02f),v(s*.45f,.82f,.08f),.075f,.055f);
     limb(v(0,1.62f,0),v(s*.32f,1.66f,0),.16f,.1f);
   }
   limb(v(0,.86f,0),v(0,1.15f,0),.25f,.19f);limb(v(0,1.15f,0),v(0,1.66f,0),.19f,.24f);limb(v(0,1.66f,0),v(0,1.82f,.01f),.08f,.07f);
   limb(v(0,1.79f,.02f),v(0,1.96f,.03f),.1f,.135f);limb(v(0,1.96f,.03f),v(0,2.1f,.02f),.135f,.05f);
 }
 void ledges(){
   struct Course{int side;float y,from,to;};
   for(Course c:{Course{-1,-52,4.6f,10.6f},{-1,-53.7f,.6f,8},{1,-66.6f,2.6f,10.4f},{1,-69.3f,-2.6f,8.2f}}){
     int pieces=int((c.to-c.from)/1.25f);
     float w=(c.to-c.from)/pieces;
     for(int i=0;i<pieces;i++){
       if(chance(.2f))continue;
       Frame f=facing(v(c.side*wellX,c.y,c.from+(i+.5f)*w),X*float(-c.side)).tilted(Z,-c.side*some(.12f,.5f));
       float reach=some(.5f,.78f);
       tint();
       block(f,v(0,-.14f,.5f*reach),v(w-.05f,.28f,reach),DEEP_STONE);
       block(f,v(0,-.5f,.18f),v(.3f,.5f,.36f),DEEP_STONE);
     }
   }
   for(float y:{-67.9f,-71.2f}){tint();trunk(v(wellX-.52f,y,-3),v(wellX-.52f,y-.2f,wellZ-.5f),.3f,DEEP_ARMOUR,2.7f,18);}
 }
 void corners(){
   for(int s:{-1,1})for(int k:{-1,1}){tint();m.box(v(s*(wellX+.5f),-20,k*(wellZ+.5f)),v(1.2f,13.4f,1.2f),DEEP_STONE);}
 }
 void arcadeEnds(){
   for(int s:{-1,1})for(int k:{-1,1})wall(v(s*(wellX+2.25f),0,k*wellZ),Z*float(-k),4.5f,-26.6f,wallEnd,DEEP_PLASTER);
   for(int s:{-1,1})m.box(v(s*(wellX+2.4f),-26.45f,0),v(4.8f,.4f,2*wellZ+1.2f),DEEP_STONE);
   m.box(v(0,-38.65f,-wellZ-.32f),v(2*wellX+.4f,.7f,.6f),DEEP_STONE);
 }
 void fissures(){
   constexpr float row=.5f,rows=(fissureHigh-fissureLow)/row;
   for(int r=0;r<int(rows);r++){
     float z=fissureLow+(r+.5f)*row,u=(z-fissureLow)/(fissureHigh-fissureLow);
     float cut[4]={-fissureX,crack(0,z),crack(1,z),fissureX};
     for(int part=0;part<3;part++){
       float from=cut[part]+(part?fmaxf(0,gape(part-1,z)):0),to=cut[part+1]-(part<2?fmaxf(0,gape(part,z)):0);
       int pieces=std::max(1,int((to-from)/1.05f+.5f));
       for(int i=0;i<pieces;i++){
         float a=mix(from,to,float(i)/pieces),b=mix(from,to,(i+1.f)/pieces),x=.5f*(a+b);
         if(part<2&&x<-.5f&&fabsf(z+16.75f)<.3f)continue;
         float loose=rnd(U(r*131+part*17+i*7+5));
         if(loose<(r==0?.5f:r==1?.34f:r==2?.16f:0.f))continue;
         float sag=1.15f*powf(1-u,7)*(.4f+loose);
         tint(.1f,.8f);
         Frame f=level(v(x,vaultTop-.2f-sag,z)).tilted(X,-.55f*powf(1-u,6)).tilted(Z,(part==1?.05f:-.04f)*(1-u)*(loose-.5f));
         block(f,rgb(0),v(b-a-.02f,.4f,row+(r>2?.004f:-.05f)),DEEP_PLATE);
       }
     }
   }
   tint();
   for(float x:{-5.6f,-2.1f,1.6f,5.5f}){
     girder(v(x,-78.6f,fissureHigh+.4f),v(x,-78.6f,fissureLow+some(-1.6f,.2f)),.42f,2.1f);
   }
   for(float z:{-22.6f,-19.4f,-15.2f})girder(v(-fissureX,-79.4f,z),v(fissureX,-79.4f,z),.3f,.8f);
   for(int i=0;i<9;i++){
     float x=some(-5.4f,5.4f);
     dangle(v(x,-78.2f,fissureLow+some(-.2f,.5f)),some(1.4f,6.5f),some(.2f,.9f),some(.02f,.05f));
     if(i<6)rebar(v(x+.4f,-77.3f,fissureLow+.1f),-Z,some(.7f,2.2f));
   }
   for(int i=0;i<7;i++){
     tint();
     Frame f=level(v(some(-5,5),-78.4f,fissureLow-some(.1f,.5f)),some(-.4f,.4f)).tilted(X,some(.9f,1.4f));
     block(f,v(0,0,-.5f),v(some(.5f,1.4f),.07f,some(.8f,2.2f)),DEEP_PLATE);
   }
   V p=hearth[UNDERFLOOR].p;
   tint();
   m.tube(p+Y*.18f,p+Y*.4f,.3f,.16f,DEEP_IRON,12);
   for(int k=0;k<4;k++){float a=PI/2*k+.4f;m.tube(p+v(.24f*cosf(a),.2f,.24f*sinf(a)),p+v(.2f*cosf(a),-.24f,.2f*sinf(a)),.016f,.016f,DEEP_IRON,4);}
   glowing(p,v(.2f,.3f,.2f),PENDANT);
   m.tube(p+Y*.4f,v(p.x,-79.2f,p.z),.03f,.03f,DEEP_CABLE,6);
 }
 static constexpr V marketEye{3.08f,9,-29.2f};
 void rim(){
   for(int s:{-1,1})for(int i=0;i<6;i++){
     float z=-6.6f+i+some(-.2f,.2f),r=some(.1f,.3f),seen=marketEye.y-marketEye.y*(z-marketEye.z)/(-mouthZ-marketEye.z);
     float y=mix(fminf(-3.05f,seen-r-.15f),seen-r-.15f,d());
     V a=v(s*(mouthX+.35f),y,z),b=a-X*(s*some(.5f,.8f));
     tint();
     if(i%3==2){girder(a,b-X*(s*.1f),.24f,.36f);continue;}
     m.tube(a,b,r,r,DEEP_IRON,16);m.tube(b+X*(s*.1f),b,r*1.2f,r*1.2f,DEEP_IRON,16);
     m.seed=.2f;m.tube(b,b-X*(s*.005f),r*.82f,r*.82f,DEEP_SHADE,16);
   }
 }
 void raise(){
   ribs();galleries();mains();watched();shoplight();section();
   for(int s:{-1,1})tunnel(s);
   wreck();cage();cavities();corners();arcadeEnds();tornroom();watcher();ledges();fissures();rim();
 }
};
inline void Well::build(){
 shell();mouth();soffit();services();sealed();shops();train();lowerWalls();tear();vaultPlates();ragged();gate();siding();lip();
 Derelict{m}.raise();
}
}
