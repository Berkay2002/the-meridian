#pragma once
#include "cavern_life_kit.h"

namespace cavern {
enum Hull{SCOOTERS,TUG,BARGE,PRISON,CLAWS,POD,GONDOLA,BUCKET,PATROL,HULLS};
struct HullLamp{V p;float size;};
struct Craftwork{Mesh body;HullLamp lamp;float half;};
constexpr float towed=11,hullHalf[HULLS]={6,6,15,9,11,4.4f,5,5,7};

struct Shipwright : Smith{
 bool fine;
 Frame f=level(rgb(0));
 Shipwright(Mesh& mesh,int kind,bool close):Smith{mesh,6011u+17u*kind,1},fine(close){}
 void strut(V a,V b,float w,float lo=0,float hi=.6f){if(fine)Smith::strut(a,b,w,lo,hi);else{cut(STEEL,lo,hi);rod(a,b,w);}}
 void person(V foot,float yaw,float tall,int load){if(fine)Smith::person(foot,yaw,tall,load);else{cut(STONE,0,.25f);rod(foot,foot+Y*tall,.34f*tall);}}
 void box(float x,float y,float z,float w,float h,float l,float lo=0,float hi=.5f){slabOn(f,v(x,y,z),v(w,h,l),chance(.6f)?STEEL:STONE,lo,hi);}
 void wash(float x,float y,float z,float w,float h,float l,int paint,float level){m.seed=traced(HULL,(paint+sqrtf(2*(level-.008f)))/4);block(f,v(x,y,z),v(w,h,l),CAVERN_LIFE);}
 void window(float x,float y,float z,float w,float h,float l){m.seed=traced(CABIN,d());block(f,v(x,y,z),v(w,h,l),CAVERN_LIFE);}
 void bars(V a,V b,float w){strut(a,b,w,0,.4f);}
 void engine(V c,float r,float l){
   int n=fine?11:6;
   Frame q=across(c,Z);
   if(fine)hoop(q,.76f*r,r,l,n);else{cut(STEEL,0,.5f);auto rim=[&](int k,float z){float a=2*PI*k/n;return q.at(cosf(a)*r,sinf(a)*r,z);};for(int k=0;k<n;k++)m.quad(rim(k,-.5f*l),rim(k+1,-.5f*l),rim(k+1,.5f*l),rim(k,.5f*l),CAVERN_MASS);}
   if(fine)column(c-Z*(.7f*l),c+Z*(.62f*l),.36f*r,.2f*r,STEEL,7,0,.4f);
   for(int k=0;k<(fine?4:2);k++){float a=PI*k/(fine?2:1)+.6f;strut(c,q.at(cosf(a)*.86f*r,sinf(a)*.86f*r,0),.16f*r);}
 }
 void tyres(float x,float y,float from,float to,int count){
   if(!fine)return;
   for(int s:{-1,1})for(int k=0;k<count;k++)hoop(across(v(s*x,y+some(-.2f,.2f),mix(from,to,(k+.5f)/count)),X),.32f,.66f,.4f,6);
 }
 void wheelhouse(V c,V size,int posts){
   Frame q=f.moved(c.x,c.y,c.z);
   float w=size.x,h=size.y,l=size.z;
   m.seed=traced(HULL,(sqrtf(2*(.05f-.008f)))/4);
   block(q,v(0,.21f*h,0),v(w,.42f*h,l),CAVERN_LIFE);
   slabOn(q,v(0,h,.12f*l),v(w+.7f,.28f,l+.9f),STEEL,0,.4f);
   for(int s:{-1,1})for(int k=0;k<posts;k++)strut(q.at(.46f*w*s,.4f*h,l*(float(k)/(posts-1)-.5f)*.94f),q.at(.46f*w*s,h,l*(float(k)/(posts-1)-.5f)*.94f),.2f);
   slabOn(q,v(0,.68f*h,-.42f*l),v(.8f*w,.6f*h,.16f),STONE,0,.3f);
   if(fine)person(q.at(.12f*w,.3f*h,.1f*l),0,.62f*h,0);
 }

 void scooters(){
   for(V o:{v(.3f,0,2.7f),v(2.9f,.8f,-1.9f),v(-2.6f,-.7f,-2.5f)}){
     auto at=[&](float x,float y,float z){return o+v(x,y,z);};
     column(at(0,0,-1.1f),at(0,.08f,1.2f),.42f,.34f,STEEL,fine?7:4,0,.5f);
     column(at(0,.08f,1.2f),at(0,-.14f,2.5f),.34f,.1f,STEEL,fine?6:4,0,.5f);
     for(int s:{-1,1}){if(fine)strut(at(0,0,-1),at(.95f*s,-.32f,-1.4f),.2f);column(at(.95f*s,-.32f,-2.4f),at(.95f*s,-.32f,-.5f),.34f,.26f,STEEL,fine?7:4,0,.4f);}
     strut(at(0,.1f,1.1f),at(0,.95f,.8f),.14f);if(fine)strut(at(-.62f,1,.72f),at(.62f,1,.72f),.13f);
     strut(at(0,.3f,-.7f),at(0,1.35f,-.15f),.56f,0,.2f);strut(at(0,1.3f,-.2f),at(0,1.72f,.12f),.4f,0,.2f);
     if(fine)for(int s:{-1,1}){strut(at(.24f*s,1.2f,-.2f),at(.5f*s,1,.7f),.17f);strut(at(.26f*s,.36f,-.6f),at(.4f*s,-.2f,.3f),.24f);}
     cut(STONE,0,.2f);m.tri(at(-.3f,1.3f,-.3f),at(.34f,1.2f,-.3f),at(.12f,.86f,-2.3f),CAVERN_MASS);
     if(fine){box(o.x,o.y+.5f,o.z-1.5f,.8f,.5f,.8f);strut(at(.3f,.4f,-1.6f),at(.5f,2.2f,-2),.08f);}
   }
 }
 void tug(){
   int n=fine?10:6;
   column(v(0,-.5f,-3.4f),v(0,-.3f,2.4f),1.5f,1.7f,STEEL,n,0,.5f);column(v(0,-.3f,2.4f),v(0,-.5f,4.6f),1.7f,.8f,STEEL,n,0,.5f);
   box(0,1,-.4f,3,.4f,6.6f);box(0,-.5f,4.7f,3.6f,1.9f,.5f);
   wheelhouse(v(0,1.1f,1.5f),v(2.2f,2.9f,2.5f),fine?3:2);
   for(int s:{-1,1}){
     engine(v(3.3f*s,-.2f,-2.1f),2,3.6f);strut(v(0,.4f,-1.2f),v(2*s,.2f,-2.1f),.7f);
     V a=v(.8f*s,1.1f,-1.7f),b=v(.8f*s,s>0?4.8f:3.9f,-2.4f);
     column(a,b,.42f,.36f,STEEL,fine?7:4,0,.4f);
     strut(v(1.2f*s,1,-3),v(.2f*s,3,-4.6f),.3f);
   }
   strut(v(-.6f,3,-4.6f),v(.6f,3,-4.6f),.4f);
   box(0,-2.1f,-.4f,1.3f,.6f,4.4f);
   if(!fine)return;
   for(int s:{-1,1}){hoop(across(v(.8f*s,(s>0?4.4f:3.5f),-2.34f),Y),.36f,.56f,.3f,7);rail(v(1.4f*s,1.2f,.2f),v(1.4f*s,1.2f,-3.3f),.9f,1.1f,.12f,.2f);}
   hook(v(0,2.7f,-4.7f),.7f);tyres(1.72f,-.3f,-1,3.4f,3);
   strut(v(.5f,4,1.4f),v(.5f,5.6f,1.2f),.1f);strut(v(0,5,1.25f),v(1,5,1.25f),.08f);
   for(int k=0;k<3;k++)trail(v(some(-1,1),-2.3f,some(-2,2)),some(1,3),.07f);
 }
 void barge(){
   for(int i=0;i<(fine?6:1);i++)box(0,.1f,fine?-11+4.18f*i:-.6f,7.2f,.6f,fine?3.75f:25);
   for(int s:{-1,1}){
     strut(v(3.3f*s,-1.7f,-11.6f),v(3.3f*s,-1.7f,9.8f),.7f);strut(v(3.3f*s,-1.7f,9.8f),v(2.4f*s,1.1f,14.6f),.7f);strut(v(3.5f*s,.4f,9.8f),v(2.4f*s,1.9f,14.6f),.8f);
     for(int i=0;i<(fine?5:0);i++){float z=-11.6f+4.28f*i;strut(v(3.3f*s,i%2?.1f:-1.7f,z),v(3.3f*s,i%2?-1.7f:.1f,z+4.28f),.45f);}
   }
   if(fine)for(int i=0;i<4;i++)strut(v(-3.3f,-1.7f,-11.6f+7*i),v(3.3f,-1.7f,-11.6f+7*i),.6f);
   box(0,1.4f,14.5f,5.6f,1.6f,.6f);box(0,.5f,12.2f,5.4f,.5f,4.8f);
   for(int s:{-1,1})for(int e:{-1,1})strut(v(2*s,.3f,-10.2f+1.6f*e),v(1.9f*s,3.2f,-10.2f+1.4f*e),.36f);
   box(0,3.2f,-10.2f,5.4f,.35f,4.6f);
   wheelhouse(v(0,3.3f,-10.2f),v(4,2.7f,3.4f),fine?4:2);
   window(1.24f,4.5f,-8.44f,1.3f,.8f,.12f);
   for(int s:{-1,1})for(float z:{-7.6f,7.4f}){engine(v(5,-1.1f,z)*v(float(s),1,1),1.45f,3.4f);strut(v(3.2f*s,-.3f,z),v(4*s,-.9f,z),.7f);}
   float z=-6.4f;
   for(int i=0;i<3;i++){
     float l=some(2.3f,2.9f),w=some(4.6f,5.8f),h=some(1.9f,2.5f),x=some(-.5f,.5f);
     wash(x,.4f+.5f*h,z+.5f*l,w,h,l,d.choose(4),.06f+.1f*d());
     if(i!=1)wash(x+some(-.9f,.9f),.45f+1.45f*h,z+.5f*l+some(-.2f,.2f),.6f*w,.9f*h,.9f*l,d.choose(4),.05f+.12f*d());
     if(i==1&&fine)net(v(-3.5f,3.4f,z-.6f),v(3.5f,3.6f,z-.6f),v(3.5f,.6f,z+l+.4f),v(-3.5f,.5f,z+l+.4f),-.4f,5,.06f);
     z+=l+some(.35f,.8f);
   }
   for(int k=0;k<(fine?5:2);k++){float x=-1.4f+(fine?.98f:1.9f)*(k%(fine?3:2)),y=.95f+(k>2?.85f:0);column(v(x+(k>2?.5f:0),y,z+.2f),v(x+(k>2?.5f:0),y+some(0,.15f),z+some(5.6f,7)),.48f,.48f,chance(.5f)?STEEL:STONE,fine?6:4);}
   V foot=v(-2.6f,.4f,z-.2f),top=foot+Y*7.4f,boom=v(2.7f,6.4f,z+6.6f);
   strut(foot,top,.6f);strut(foot+Y*1.6f,boom,.42f);rope(top,boom,.1f,.09f,1);rope(boom,boom-Y*3,0,.08f,1);if(fine)hook(boom-Y*2.6f,.7f);
   strut(v(0,.8f,13.2f),v(0,5.9f,13.2f),.34f);
   if(!fine)return;
   rail(v(3.5f,.4f,-7.8f),v(3.5f,.4f,9.6f),1.2f,2.9f,.15f,.25f);rail(v(-3.5f,.4f,-7.8f),v(-3.5f,.4f,9.6f),1.2f,2.9f,.15f,.25f);
   rungs(v(1.6f,.4f,-7.9f),v(1.6f,3.2f,-7.9f),X*.32f,.45f,.1f);
   tyres(3.7f,-.5f,-9,9,4);
   person(v(2.6f,.4f,-2),1.2f,1.9f,0);person(v(-1.2f,.75f,11.8f),2.4f,1.9f,3);
   for(int s:{-1,1})column(v(1.5f*s,3.2f,-12.4f),v(1.5f*s,7.6f-s,-12.8f),.34f,.3f,STEEL,7,0,.4f);
   for(int k=0;k<6;k++)trail(v(some(-3,3),-1.8f,some(-10,8)),some(1.5f,5),.08f);
 }
 void prison(){
   box(0,1.5f,-.4f,3.8f,1.3f,14.4f);column(v(0,1.4f,6.8f),v(0,.9f,8.7f),1.7f,.5f,STEEL,fine?8:5,0,.5f);
   for(int s:{-1,1})slabOn(f.tilted(Z,-.5f*s),v(2.4f*s,1,-.6f),v(1.5f,.35f,13),STEEL,0,.4f);
   box(0,-3.2f,-.6f,3.9f,.4f,12.6f);
   float pitch=fine?1.24f:2.48f;int n=int(12.4f/pitch);
   for(int s:{-1,1})for(int i=0;i<=n;i++)strut(v(1.8f*s,.9f,-6.8f+pitch*i),v(1.8f*s,-3.1f,-6.8f+pitch*i),i%4==0?.42f:fine?.2f:.3f);
   for(int s:{-1,1})strut(v(1.8f*s,-1.3f,-6.8f),v(1.8f*s,-1.3f,5.6f),.24f);
   for(float x:{-1.2f,0.f,1.2f})for(float z:{-6.8f,5.6f})strut(v(x,.9f,z),v(x,-3.1f,z),.2f);
   box(0,-1,-2.6f,3.6f,3.8f,.2f);box(0,-1,1.6f,3.6f,3.8f,.2f);
   for(int i=0;i<(fine?6:3);i++){float z=fine?-5.9f+2.05f*i+some(-.3f,.3f):-5+4.2f*i;person(v(some(-1,1),-3,z),some(0,6),some(1.8f,2.1f),0);}
   box(0,2.9f,-4.6f,2.4f,1.7f,3);window(0,3.2f,-3.06f,1.5f,.6f,.1f);
   for(int s:{-1,1}){engine(v(3,.2f,-6)*v(float(s),1,1),1.25f,3);strut(v(1.6f*s,1.2f,-6),v(2.2f*s,.5f,-6),.5f);strut(v(1.2f*s,1.9f,-6.8f),v(1.9f*s,4.6f,-8.2f),.5f);}
   strut(v(0,2.2f,4.6f),v(0,3.1f,4.6f),.7f);strut(v(0,3,4.4f),v(0,3.3f,6.7f),.3f);
   if(!fine)return;
   links(v(1.2f,-3.4f,-5),v(1.2f,-6.4f,-5.2f),4,.42f,.11f);links(v(-1.1f,-3.4f,3.4f),v(-1.1f,-5.6f,3.5f),3,.42f,.11f);
   rail(v(1.7f,2.2f,-2.6f),v(1.7f,2.2f,5.8f),.9f,1.4f,.1f,.1f);rail(v(-1.7f,2.2f,-2.6f),v(-1.7f,2.2f,5.8f),.9f,1.4f,.1f,.1f);
   person(v(.6f,2.2f,1.2f),.4f,1.9f,3);
 }
 void claws(){
   int n=fine?10:6;
   column(v(0,.6f,3.2f),v(0,.4f,6.2f),2.3f,2,STEEL,n,0,.5f);column(v(0,.4f,6.2f),v(0,.1f,7.8f),2,.9f,STEEL,n,0,.5f);
   window(0,1.2f,7.3f,1.6f,.6f,.7f);
   for(int s:{-1,1})strut(v(1.1f*s,.4f,3.4f),v(1.1f*s,.2f,-7.6f),.7f);
   for(int i=0;i<(fine?5:0);i++)strut(v(1.1f*(i%2?1:-1),.3f,3-2.2f*i),v(1.1f*(i%2?-1:1),.3f,.8f-2.2f*i),.4f);
   for(int i=0;i<4;i++){
     float a=.5f+PI/2*i;V o=v(cosf(a),0,sinf(a));
     Frame q=depths::facing(v(0,0,-6)+o*2.3f,o).tilted(X,.34f);
     slabOn(q,v(0,1.1f,0),v(3.9f,3.1f,.3f),STEEL,0,.5f);
   }
   for(int k=0;k<(fine?9:4);k++){V p=v(some(-1.4f,1.4f),some(1.6f,2.4f),-6+some(-1.4f,1.4f));strut(p,p+v(some(-1.6f,1.6f),some(1,3),some(-1.6f,1.6f)),some(.25f,.7f),0,.5f);}
   for(int s:{-1,1}){
     float open=s>0?.55f:.3f;
     V shoulder=v(2.2f*s,.8f,3),elbow=s>0?v(5.2f,2.4f,5.2f):v(-4.6f,-1,4.6f),wrist=s>0?v(5,-2.4f,7.6f):v(-4.4f,-5.6f,3.6f);
     column(shoulder-X*(.9f*s),shoulder+X*(.5f*s),.95f,.95f,STEEL,fine?8:5,0,.4f);
     strut(shoulder,elbow,.75f);strut(elbow,wrist,.62f);
     if(fine){column(elbow-X*.6f,elbow+X*.6f,.6f,.6f,STEEL,8,0,.4f);ram(shoulder+Y*.9f,mix(elbow,wrist,.3f),.24f);rope(shoulder,wrist,.7f,.1f,6);}
     for(int k=0;k<3;k++){
       float a=2.1f*k+.4f;V o=v(cosf(a),0,sinf(a)),joint=wrist+o*(1.5f+open)-Y*1.2f;
       strut(wrist,joint,.42f);strut(joint,wrist+o*(.9f+1.4f*open)-Y*3.1f,.32f);
     }
   }
   for(int s:{-1,1}){engine(v(3.1f*s,.3f,-2.2f),1.55f,2.8f);strut(v(1*s,.4f,-2.2f),v(2*s,.3f,-2.2f),.6f);}
   V foot=v(.4f,.6f,.6f),top=v(.4f,5,-.4f),tip=v(-.6f,5.7f,-6.6f);
   strut(foot,top,.55f);strut(top,tip,.42f);strut(foot+Y*1.4f,mix(top,tip,.5f),.28f);
   rope(tip,tip-Y*2.4f,0,.09f,1);
   if(!fine)return;
   hook(tip-Y*2.2f,.7f);
   for(int k=0;k<5;k++)trail(v(some(-1.5f,1.5f),0,some(-7,3)),some(1.5f,4.5f),.08f);
   rail(v(1.5f,.8f,2.6f),v(1.5f,.8f,-3.4f),1,1.5f,.11f,.3f);person(v(-.7f,.8f,1.4f),2,1.9f,0);tyres(2.4f,.4f,3.6f,5.8f,2);
 }
 void pod(){
   int n=fine?10:5;
   column(v(0,0,-3),v(0,0,3),1.45f,1.45f,STEEL,n,0,.5f);if(fine)for(int s:{-1,1})column(v(0,0,3.f*s),v(0,0,3.8f*s),1.45f,.7f,STEEL,n,0,.5f);
   for(float z:{-3.4f,0.f,3.4f}){
     for(int s:{-1,1})strut(v(1.75f*s,-1.8f,z),v(1.75f*s,1.8f,z),.34f);
     if(fine)for(int e:{-1,1})strut(v(-1.75f,1.8f*e,z),v(1.75f,1.8f*e,z),.34f);
   }
   for(int s:{-1,1})for(int e:{-1,1})strut(v(1.75f*s,1.8f*e,-3.7f),v(1.75f*s,1.8f*e,3.7f),.34f);
   if(!fine)return;
   for(int s:{-1,1})strut(v(1.75f*s,-1.8f,-3.4f),v(1.75f*s,1.8f,0),.2f);
   for(float z:{-1.7f,1.7f})hoop(across(v(0,0,z),Z),1.4f,1.62f,.3f,10);
   trail(v(1,-1.9f,-2),2.4f,.07f);trail(v(-1,-1.9f,1),3.4f,.07f);
 }
 void carriage(){
   for(float z:{-1.5f,1.5f}){hoop(across(v(0,.55f,z),X),.36f,.8f,.34f,fine?8:4);strut(v(.4f,.5f,z),v(.5f,-.7f,0),.26f);}
   strut(v(.4f,.5f,-1.9f),v(.4f,.5f,1.9f),.36f);
 }
 void gondola(){
   carriage();
   strut(v(.5f,-.4f,0),v(1.3f,-2,0),.42f);strut(v(1.3f,-1.9f,0),v(1.3f,-3.4f,0),.42f);strut(v(1.3f,-3.3f,0),v(0,-4.5f,0),.42f);
   box(0,-4.7f,0,4.2f,.45f,6.4f);box(0,-8.8f,0,3.9f,.4f,6);
   for(int s:{-1,1}){
     box(1.85f*s,-8,-1.9f,.18f,1.5f,2.2f);box(1.85f*s,-8,1.9f,.18f,1.5f,2.2f);box(0,-8,2.9f*s,3.7f,1.5f,.18f);
     for(float z:{-2.9f,-.8f,.8f,2.9f})strut(v(1.85f*s,-8.8f,z),v(1.85f*s,-4.7f,z),.3f);
     strut(v(0,-7.4f,2.9f*s),v(0,-4.7f,2.9f*s),.22f);
   }
   box(1.95f,-6.8f,1.7f,.14f,3.6f,1.5f);
   person(v(-.9f,-8.6f,-1.7f),.3f,2.5f,0);person(v(.5f,-8.6f,.2f),2,2.6f,1);
   if(!fine)return;
   person(v(-.4f,-8.6f,1.8f),4,2.3f,0);
   for(int s:{-1,1})strut(v(1.6f*s,-4.4f,2.6f),v(.2f,-3.7f,0),.16f);
   trail(v(1.2f,-9,2.2f),2.6f,.07f);box(-.8f,-4.2f,1.4f,1.3f,.6f,1.6f);
 }
 void bucket(){
   carriage();
   for(int s:{-1,1})strut(v(.5f,-.4f,0),v(0,-4.6f,2.7f*s),.32f);
   strut(v(0,-4.6f,-2.9f),v(0,-4.6f,2.9f),.4f);
   column(v(0,-8.7f,0),v(0,-5,0),1.5f,2.6f,STEEL,fine?10:7,0,.6f);hoop(across(v(0,-5,0),Y),2.4f,2.9f,.5f,fine?10:7);
   for(int i=0;i<(fine?6:3);i++){Frame q=level(v(some(-1.2f,1.2f),-4.7f,some(-1.2f,1.2f)),some(0,3)).tilted(X,some(-.5f,.5f));slabOn(q,rgb(0),v(some(1,2.2f),some(.8f,1.9f),some(1,2.2f)),STONE,0,.6f);}
   box(0,-8.9f,0,1,.4f,1);
   if(fine){strut(v(2.6f,-5,0),v(3,-7,0),.2f);links(v(-1.8f,-8,.6f),v(-1.8f,-11,.7f),4,.4f,.1f);}
 }
 void patrol(){
   column(v(0,.2f,-4.4f),v(0,.3f,1.8f),1,1.5f,STEEL,9,0,.4f);
   for(int s:{-1,1}){
     column(v(.8f*s,.2f,1.6f),v(1.3f*s,-.3f,6.6f),.85f,.14f,STEEL,7,0,.4f);
     strut(v(1*s,.2f,-1),v(3.4f*s,.6f,-1.6f),.6f);strut(v(.6f*s,.4f,-3.8f),v(1.9f*s,2.7f,-6.2f),.34f);
     Frame q=across(v(4.7f*s,.3f,-1.8f),unit(v(.14f*s,.9f,.4f)));
     hoop(q,1.5f,1.95f,1.1f,14);
     for(int k=0;k<3;k++){float a=2.1f*k+.5f;strut(q.o,q.at(1.6f*cosf(a),1.6f*sinf(a),0),.26f);}
   }
   slabOn(f.tilted(X,-.2f),v(0,1.5f,.2f),v(1.5f,.9f,2.4f),STEEL,0,.3f);
   strut(v(0,1.2f,-3.4f),v(0,3.4f,-5.8f),.42f);strut(v(0,1.8f,-1.2f),v(.2f,4,-1.8f),.12f);
   strut(v(0,-.9f,2.5f),v(0,-1.8f,2.5f),.6f);hoop(across(v(0,-2,2.55f),Y),.7f,1,.7f,10);
   for(int s:{-1,1})strut(v(.9f*s,-.8f,-3),v(1.3f*s,-1.7f,1.4f),.2f);
 }
};
inline Craftwork craftwork(int kind,bool fine){
 Craftwork out;
 Shipwright k(out.body,kind,fine);
 constexpr V lamps[HULLS]={{.3f,.2f,.2f},{-3.3f,-.2f,-4.2f},{0,6.1f,13.2f},{-1.3f,2.2f,-7.6f},{.4f,5.4f,-.4f},{0,2.1f,-3.7f},{0,-9.2f,0},{0,-9.2f,0},{0,3.5f,-5.8f}};
 constexpr float sizes[HULLS]={.3f,.4f,.6f,.4f,.45f,.35f,.45f,.4f,.4f};
 out.half=hullHalf[kind];out.lamp={lamps[kind],sizes[kind]};
 switch(kind){
 case SCOOTERS:k.scooters();break;
 case TUG:k.tug();break;
 case BARGE:k.barge();break;
 case PRISON:k.prison();break;
 case CLAWS:k.claws();break;
 case POD:k.pod();break;
 case GONDOLA:k.gondola();break;
 case BUCKET:k.bucket();break;
 default:k.patrol();
 }
 return out;
}
}
