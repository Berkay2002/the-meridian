#pragma once
#include "bridge_town.h"
#include "vent_house.h"

namespace crossings {
struct Span:Fittings{
 void slab(float reach,float under){
   m.seed=d();
   block(-seat,seat,under,walk,-reach,reach,SPAN_DECK);
 }
 void joists(float reach,float from,float to){
   paint();
   for(int k=-10;k<=10;k+=rich?1:2)block(k*4.4f-.2f,k*4.4f+.2f,to,from,-reach,reach,SPAN_STEEL);
 }
 void pipes(float y,float z,float hanger,float reach=64,int props=5){
   const float r[]={.62f,.41f};
   for(int k=0;k<2;k++){
     float a=z+1.36f*k;
     m.seed=k?.24f:.78f;
     m.tube(at(-reach,y,a),at(reach,y,a),r[k],r[k],k?ENAMEL:WEATHERED,10);
     for(int j=-props;j<=props;j++){
       float x=j*bay+1.1f;
       if(rich)m.tube(at(x-.22f,y,a),at(x+.22f,y,a),r[k]+.13f,r[k]+.13f,BRONZE,10);
       block(x-.09f,x+.09f,y+r[k],hanger,a-.09f,a+.09f,SPAN_STEEL);
     }
   }
 }
 void catwalk(float y,float z,float hanger){
   paint();
   block(-46,46,y-.18f,y,z-.8f,z+.8f,SPAN_DECK);
   for(int s:{-1,1}){paint();parapet(-46,46,y,z+.74f*s);}
   for(int j=-5;j<=5;j++){
     float x=j*bay;
     for(int s:{-1,1})m.beam(at(x,y-.2f,z+.86f*s),at(x,hanger,z+.86f*s),.15f,SPAN_STEEL);
     block(x-.1f,x+.1f,y-.34f,y-.16f,z-.95f,z+.95f,SPAN_STEEL);
     if(j<5){
       float a=x+.5f*bay;
       block(a-.62f,a+.62f,hanger-.18f,hanger+.03f,z-.2f,z+.2f,SPAN_LAMP);
       block(a-1.2f,a+1.2f,y-.37f,y-.16f,z-.17f,z+.17f,SPAN_LAMP);
     }
   }
   crowd(3,36,y,z-.3f,z+.3f);
 }

 void portal(int s,float top){
   float e=half+.9f;
   auto run=[&](float a,float b,float y0,float y1,float z0,float z1,U mat){
     block(s*a,s*b,y0,y1,z0,z1,mat);
   };
   m.seed=.2f+.4f*d();
   run(57,seat,-5,top-1,-half,half,BASALT);
   if(lanes())Town(*this).gatehouse(s,top,e);
   else approach(s,top-1);
   run(gate+1.4f,porch+.3f,top-2.1f,top+.9f,-e,e,BASALT);
   run(porch,57.2f,top-1.8f,top-1,-half,half,BASALT);
   run(gate+.9f,gate+1.5f,top-1.4f,top+.3f,-e+1.5f,e-1.5f,BRONZE);
   m.seed=d();
   run(56.7f,57.04f,walk,top-2.6f,-half+1.6f,half-1.6f,SPAN_ROOM);
   for(int k:{-1,1}){
     float z=k*e;
     m.seed=.2f+.4f*d();
     run(gate,60,-14.5f,top,z-1.5f,z+1.5f,BASALT);
     run(gate-.7f,60.5f,top,top+1.2f,z-2,z+2,BRONZE);
     run(gate-.5f,60.3f,-2.2f,-1.1f,z-1.9f,z+1.9f,BRONZE);
     run(gate+1.1f,seat,-13,-8,z-1.2f,z+1.2f,WEATHERED);
     m.beam(at(s*(gate+.8f),-13.4f,z),at(s*64.f,-17.6f,z),1.7f,CLADDING);
     m.beam(at(s*(gate-3.4f),-1.4f,z*.97f),at(s*(gate+2.3f),-9.6f,z*.97f),.95f,SPAN_STEEL);
     for(int row=rich?0:2;row<4&&!lanes();row++){
       float y=-11.6f+(row>1?5.5f:0)+3.6f*row;
       if(y+2.3f>top)continue;
       m.seed=d();
       run(gate+1.2f,gate+10.8f,y,y+2.1f,z+k*1.48f,z+k*1.62f,SPAN_GLASS);
       run(gate+.8f,gate+11.2f,y-.36f,y-.1f,z+k*1.45f,z+k*1.97f,BRONZE);
       if(rich)for(int j=0;j<=4;j++)
         run(gate+1.1f+2.4f*j,gate+1.36f+2.4f*j,y-.15f,y+2.2f,z+k*1.46f,z+k*1.78f,CLADDING);
     }
     run(gate-.16f,gate+.06f,walk+2.6f,top-1.2f,z-.33f,z+.33f,SPAN_LAMP);
     if(lanes())continue;
     m.seed=.61f;
     block(s*52.f-.17f,s*52.f+.17f,top+1.1f,top+2.5f,z-.17f,z+.17f,ALLOY);
     block(s*52.f-.27f,s*52.f+.27f,top+2.4f,top+2.9f,z-.27f,z+.27f,BEACON);
   }
 }

 void approach(int s,float base){
   float lantern=.34f*half,rise=fminf(1.9f,.2f*half);
   for(int k:{-1,1}){
     m.seed=.08f+.84f*d();
     V a=at(s>0?porch:-seat,base-.05f,k*(half+.3f)),b=at(s>0?porch:-seat,base+rise,k*lantern);
     sheet(a,b,X*(seat-porch),.3f,SPAN_ROOF);
     if(rich)for(int j=0;j<5;j++){
       m.seed=d();
       float x=s*(55.1f+4.6f*j);
       sheet(mix(a,b,.2f)+X*(x-1.3f-a.x+o.x)+Y*.16f,mix(a,b,.74f)+X*(x-1.3f-a.x+o.x)+Y*.16f,X*2.6f,.34f,SPAN_GLASS);
     }
   }
   m.seed=.3f;
   block(s*porch,s*seat,base-.1f,base+rise+.5f,-lantern-.3f,lantern+.3f,BASALT);
   if(!rich)return;
   for(int j=0;j<3;j++){
     V p=at(s*(56.7f+6*j),base+rise+.45f,(j%2?.4f:-.3f)*lantern);
     m.drum(p,1.3f,.8f,.8f,WEATHERED,10);
     m.drum(p+Y*1.3f,.28f,1.05f,.7f,BRONZE,10);
   }
 }

 void truss(bool grand){
   float pitch=grand?bay:rich?5.5f:11.f,low=grand?-6.2f:-1.8f,head=grand?7.4f:5.3f;
   float e=half-.55f,eaves=head+.5f,rise=fminf(2.4f,.27f*half),lantern=.36f*half;
   int n=grand?6:rich?9:5;
   slab(half-1.1f,-.75f);
   for(int s:{-1,1}){
     float z=s*e,skin=s*(e+.54f);
     paint();
     for(float y:{low,head})block(-n*pitch,n*pitch,y-.52f,y+.52f,z-.5f,z+.5f,SPAN_STEEL);
     block(-n*pitch,n*pitch,-.95f,.2f,z-.38f*s,z+.62f*s,SPAN_STEEL);
     for(int k=-n;k<=n;k++){
       float x=k*pitch;
       m.beam(at(x,low,z),at(x,head,z),.5f,SPAN_STEEL);
       if(k<n){
         bool up=(k+n)%2==0;
         m.beam(at(x,up?low:head,z),at(x+pitch,up?head:low,z),.68f,SPAN_STEEL);
       }
       if(!rich)continue;
       bool top=(k+n)%2;
       float y=top?head:low;
       block(x-1.22f,x+1.22f,y-(top?1.15f:.62f),y+(top?.62f:1.15f),skin-.09f,skin+.09f,SPAN_STEEL);
       block(x-.5f,x+.5f,(top?low:head)-.62f,(top?low:head)+.62f,skin-.09f,skin+.09f,SPAN_STEEL);
     }
   }
   joists(e,-.7f,-1.35f);
   if(grand)undercroft(low,e,n,pitch);
   else if(rich){
     pipes(-2.2f,.25f*half,-1.3f);
     catwalk(-4.1f,-.52f*half,-1.3f);
     for(int s:{-1,1})for(int k=-n;k<n;k++){
       float x=(k+.5f)*pitch,skin=s*(e+.6f);
       m.seed=.2f;
       block(x-.31f,x+.31f,-.24f,-.08f,skin,skin+.42f*s,BRONZE);
       m.seed=d();
       block(x-.24f,x+.24f,-.46f,-.22f,skin+.06f*s,skin+.36f*s,SPAN_LAMP);
     }
   }
   gallery(half-(grand?2.7f:1.3f),head-.1f,grand?2:1);
   if(grand)for(int s:{-1,1}){
     crowd(s<0?6:3,42,walk,s*(half-2.2f),s*(half-1.6f));
     paint();parapet(-46,46,walk,s*(half-1.25f));
   }
   m.seed=.31f+.4f*d();
   block(-49,49,head-.05f,eaves,-half-.35f,half+.35f,BASALT);
   if(!lanes())return roof(eaves,rise,lantern);
   Town(*this).hall(eaves,rise,lantern);
   Town(*this).arcade(half-2.7f,half,low,head);
 }
 void undercroft(float low,float e,int n,float pitch){
   paint();
   for(int k=-n;k<=n;k++)block(k*pitch-.26f,k*pitch+.26f,low-.3f,low+.34f,-e,e,SPAN_STEEL);
   for(int k=-n;k<n;k++)
     m.beam(at(k*pitch,low,k%2?-e:e),at((k+1)*pitch,low,k%2?e:-e),.36f,SPAN_STEEL);
   for(int s:{-1,1}){
     float z=s*(half-2.2f);
     m.seed=d();
     block(-50,50,low+.31f,low+.46f,z-.95f,z+.95f,SPAN_DECK);
     paint();parapet(-46,46,low+.46f,z+.88f*s);
     for(int j=-5;j<5;j++){
       float x=(j+.5f)*bay;
       block(x-.09f,x+.09f,-1.76f,-.7f,z-.09f,z+.09f,SPAN_STEEL);
       block(x-.8f,x+.8f,-1.95f,-1.74f,z-.24f,z+.24f,SPAN_LAMP);
     }
     crowd(s<0?4:2,40,low+.46f,z-.4f,z+.4f);
   }
   const float r[]={.71f,.46f,.58f};
   for(int k=0;k<3;k++){
     float z=(k-1)*fminf(2.1f,.24f*half);
     m.seed=k==1?.24f:.71f;
     m.tube(at(-62,low+.32f+r[k],z),at(62,low+.32f+r[k],z),r[k],r[k],k==1?ENAMEL:WEATHERED,10);
     if(rich)for(int j=-6;j<=6;j++)m.tube(at(j*bay-.2f,low+.32f+r[k],z),at(j*bay+.2f,low+.32f+r[k],z),r[k]+.12f,r[k]+.12f,BRONZE,10);
   }
   for(int s:{-1,1}){
     float x=s*31.f;
     paint(Teal);
     block(x-2.6f,x+2.6f,low+.3f,-1.3f,-.3f*half,.3f*half,SPAN_STEEL);
     m.seed=d();
     block(x-2.1f,x+2.1f,low+1.7f,low+3.5f,-.3f*half-.07f,.3f*half+.07f,SPAN_GLASS);
   }
 }
 void fittings(float x,float y,float spine){
   m.seed=.2f+.5f*d();
   block(x-2.2f,x+2.2f,y-.02f,y+.31f,-spine-.07f,spine+.07f,CLADDING);
   m.seed=d();
   float pick=d();
   if(pick<.3f){
     block(x-.93f,x+.93f,y-.02f,y+2.62f,-spine-.13f,spine+.13f,BRONZE);
     block(x-.71f,x+.71f,y+.02f,y+2.4f,-spine-.17f,spine+.17f,SHUTTER);
   }else if(pick<.56f){
     block(x-1.36f,x+1.36f,y+1.24f,y+2.51f,-spine-.14f,spine+.14f,MARKET);
   }else if(pick<.8f){
     block(x-1.5f,x+1.5f,y+.4f,y+.54f,-spine-.62f,spine+.62f,WORKTOP);
     for(float a:{-1.2f,1.2f})block(x+a-.09f,x+a+.09f,y-.02f,y+.45f,-spine-.54f,spine+.54f,BRONZE);
   }
 }
 void gallery(float g,float ceiling,int floors){
   float spine=.2f*half,storey=(ceiling-walk)/floors;
   for(int f=0;f<floors;f++){
     float y=walk+storey*f,top=y+storey;
     if(f){
       m.seed=.4f;
       block(-46.4f,46.4f,y-.26f,y,-g-.16f,g+.16f,LOUVRE);
     }
     for(int k=-10;k<10;k++){
       float x=(k+.5f)*4.4f;
       m.seed=d();
       block(x-2.14f,x+2.14f,y-.03f,top-.2f,-spine,spine,!street()&&d()<.13f?SHUTTER:SPAN_ROOM);
       if(rich)fittings(x,y,spine);
       for(int s:{-1,1}){
         if(!rich)continue;
         m.panel(at(x,.5f*(y+top)-.04f,s*g),X*2.16f,Y*(.5f*storey-.05f),PANE);
         float z=s*mix(spine,g,.52f);
         block(x-1.3f,x+1.3f,top-(f+1<floors?.39f:.14f),top-(f+1<floors?.22f:-.04f),z-.16f,z+.16f,SPAN_LAMP);
       }
     }
     for(int s:{-1,1}){
       paint();
       for(int k=-10;k<=10;k+=rich?1:2)block(k*4.4f-.13f,k*4.4f+.13f,y-.1f,top+.06f,s*g-.17f,s*g+.17f,SPAN_STEEL);
       if(rich)block(-46,46,y+.92f,y+1.06f,s*(g-.12f)-.07f,s*(g-.12f)+.07f,BRONZE);
       crowd(street()?(s<0?12:2):s<0?(f?6:8):3,street()?26:42,y,s*(spine+.5f),s*(g-.55f));
     }
   }
   if(floors<2||!rich)return;
   for(int k:{-1,0,1})flight(27.f*k-3,walk,storey,k%2?6.f:-6.f,-spine-1.4f,-spine-.2f);
 }
 void roof(float eaves,float rise,float lantern){
   float skirt=half+.62f,shoulder=eaves+rise,sill=shoulder+.55f*rise,ridge=sill+.46f*rise;
   for(int s:{-1,1}){
     for(int k=-5;k<5;k++){
       float x=k*bay+(k<0?-4.2f*(k==-5):0),reach=bay+(k==-5||k==4?4.2f:0);
       V low=at(x,eaves-.03f,s*skirt),high=at(x,shoulder,s*(lantern-.1f)),along=X*reach;
       m.seed=.08f+.84f*d();
       sheet(low,high,along,.3f,SPAN_ROOF);
       V up=Y*.16f;
       if(k%2==0||d()<.2f){
         m.seed=d();
         V a=mix(low,high,.24f)+up,b=mix(low,high,.72f)+up;
         sheet(a+X*2.2f,b+X*2.2f,X*4.4f,.35f,SPAN_GLASS);
       }else if(rich){
         m.seed=.2f+.5f*d();
         V foot=mix(low,high,.46f)+X*(2.2f+4*d());
         m.drum(foot-Y*.4f,1.7f,.62f,.62f,WEATHERED,10);
         m.drum(foot+Y*1.2f,.34f,.94f,.55f,BRONZE,10);
       }
       paint();
       m.beam(at(k*bay,eaves+.05f,s*skirt),at(k*bay,shoulder+.12f,s*lantern),.34f,SPAN_STEEL);
     }
     m.seed=d();
     block(-46,46,shoulder-.3f,sill,s*(lantern-.12f),s*(lantern+.02f),SPAN_GLASS);
     paint();
     if(rich)for(int k=-10;k<=10;k++)block(k*4.4f-.14f,k*4.4f+.14f,shoulder-.2f,sill+.1f,s*lantern-.12f,s*lantern+.16f,SPAN_STEEL);
     m.seed=.08f+.84f*d();
     sheet(at(-47.4f,sill,s*(lantern+.7f)),at(-47.4f,ridge,0),X*94.8f,.28f,SPAN_ROOF);
     m.seed=.44f;
     block(-49,49,eaves-.35f,eaves+.06f,s*skirt-.2f,s*skirt+.2f,BRONZE);
     for(float x:{-49.f,49.f}){
       m.seed=.3f;
       V a=at(x,eaves-.2f,0);
       m.quad(a,a+Z*(s*skirt),at(x,shoulder,s*lantern),at(x,shoulder,0),SPAN_ROOF);
       m.seed=.7f;
       x*=46.f/49;
       m.quad(at(x,shoulder-.4f,0),at(x,shoulder-.4f,s*lantern),at(x,sill,s*lantern),at(x,ridge,0),SPAN_GLASS);
     }
   }
   m.seed=.52f;
   block(-47.6f,47.6f,ridge-.24f,ridge+.12f,-.2f,.2f,BRONZE);
 }

 static float archRise(float x){return 11.4f-.0097f*x*x;}
 void arch(){
   float e=half+.55f,g=.4f*half;
   slab(half,-.75f);
   for(int s:{-1,1}){
     paint();
     auto ring=[&](float x,V (&q)[4]){
       float slope=-.0194f*x,c=1/sqrtf(1+slope*slope),t=(.72f+.62f*x*x/2916.f),y=archRise(x);
       V n=v(-slope*c,c,0)*t;
       V p=at(x,y,s*e);
       q[0]=p-n-Z*.58f;q[1]=p-n+Z*.58f;q[2]=p+n+Z*.58f;q[3]=p+n-Z*.58f;
     };
     for(int k=-12;k<12;k++){
       V a[4],b[4];
       ring(k*4.5f,a);ring((k+1)*4.5f,b);
       prism(a,b,SPAN_STEEL);
       if(rich)for(int j:{0,2}){
         V p=mix(a[j],a[j+1],.5f),q=mix(b[j],b[j+1],.5f);
         m.beam(p,q,j?.4f:.32f,BRONZE);
         if(j)m.beam(p+Z*(.72f*s),q+Z*(.72f*s),.16f,SPAN_STEEL);
       }
       if(rich)m.beam(mix(a[2],a[3],.5f)-Z*.1f,mix(a[2],a[3],.5f)+Z*(.74f*s),.2f,SPAN_STEEL);
     }
     block(-gate,gate,-2,.3f,s*(half-.6f),s*(half+.9f),SPAN_STEEL);
     for(int k=-6;k<=6;k++){
       float x=4.4f*k,y=archRise(x);
       m.beam(at(x,.1f,s*e),at(x,y-.4f,s*e),.21f,ALLOY);
       if(rich)block(x-.34f,x+.34f,.2f,.95f,s*e-.3f,s*e+.3f,BRONZE);
       if(k%2)block(x-.26f,x+.26f,y-1.22f,y-.6f,s*e-.26f,s*e+.26f,SPAN_LAMP);
     }
     for(float x:{39.6f,44.f})for(int k:{-1,1}){
       m.beam(at(k*x,-1.5f,s*e),at(k*x,archRise(x),s*e),.8f,SPAN_STEEL);
       m.beam(at(k*x,-1.9f,s*e),at(k*(x+4.4f),archRise(x+4.4f),s*e),.42f,SPAN_STEEL);
     }
     paint();parapet(-46,46,walk,s*(half-.3f));
     if(rich)for(int k=-5;k<5;k++)lampPost((k+.5f)*bay,walk,s*(half-.95f),-s);
     promenade(s,g);
   }
   paint();
   const float tie[]={-13.2f,-4.4f,4.4f,13.2f};
   for(int k=0;k<4;k++){
     m.beam(at(tie[k],archRise(tie[k]),-e),at(tie[k],archRise(tie[k]),e),.74f,SPAN_STEEL);
     if(k==3)break;
     for(int s:{-1,1})
       m.beam(at(tie[k],archRise(tie[k]),s*e),at(tie[k+1],archRise(tie[k+1]),-s*e),.4f,SPAN_STEEL);
   }
   for(int k:{-1,1})for(float x:{44.f,50.f})
     m.beam(at(k*x,archRise(x),-e),at(k*x,archRise(x),e),.9f,SPAN_STEEL);
   joists(half-.4f,-.7f,-1.6f);
   if(rich){
     catwalk(-4.1f,-.45f*half,-1.5f);
     pipes(-2.5f,.24f*half,-1.5f);
   }
   conservatory(g);
 }
 void promenade(int s,float g){
   if(lanes())return Town(*this).esplanade(s,g);
   if(!rich)return;
   float z=s*(g+1.75f);
   for(int k=-4;k<=4;k++){
     float x=k*bay;
     m.seed=.3f+.3f*d();
     block(x-2.1f,x+2.1f,walk-.03f,walk+.72f,z-.62f,z+.62f,BASALT);
     block(x-2.2f,x+2.2f,walk+.68f,walk+.8f,z-.72f,z+.72f,BRONZE);
     for(int j=-1;j<=1;j++){
       m.seed=.44f+.25f*d();
       float h=.8f+1.7f*d()*(j==0),r=.55f+.35f*d();
       V p=at(x+1.25f*j,walk+.7f,z);
       if(j==0&&h>1.3f)m.drum(p,h,.12f,.1f,WEATHERED,6);
       m.drum(p+Y*(j?0:h-.55f),.62f,r*.72f,r*1.2f,PRODUCE,8);
       m.drum(p+Y*(j?.6f:h+.05f),.71f,r*1.2f,r*.31f,PRODUCE,8);
     }
     m.seed=.32f;
     block(x+2.9f,x+5.3f,walk+.38f,walk+.52f,z-.26f,z+.26f,WORKTOP);
     for(float a:{3.1f,5.1f})block(x+a-.1f,x+a+.1f,walk-.02f,walk+.4f,z-.22f,z+.22f,BRONZE);
   }
   crowd(s<0?11:6,43,walk,s*(g+2.7f),s*(half-1.5f));
 }
 void conservatory(float g){
   if(lanes())return Town(*this).palmhouse(g);
   float spring=4.9f,lift=fminf(3.8f,.74f*g);
   auto rim=[&](int j,float x,float out){
     float a=PI*j/8;
     return at(x,spring+(lift+out)*sinf(a),-(g+out)*cosf(a));
   };
   for(int k=-5;k<5;k++){
     float x=k*bay;
     for(int j=0;j<8;j++){
       bool glazed=j==3||j==4||(k%2==0&&j>0&&j<7);
       if(!rich&&j%2)continue;
       m.seed=glazed?d():.08f+.84f*d();
       int to=rich?j+1:j+2;
       V a=rim(j,x,0),b=rim(to,x,0);
       V out=unit(rim(j,x,1)-a+rim(to,x,1)-b)*.09f;
       prism({a-out,b-out,b+out,a+out},{a-out+X*bay,b-out+X*bay,b+out+X*bay,a+out+X*bay},glazed?SPAN_GLASS:SPAN_ROOF);
     }
   }
   paint();
   for(int k=-5;k<=5;k++){
     float x=k*bay;
     for(int j=0;j<8;j+=rich?1:2)m.beam(rim(j,x,.1f),rim(j+(rich?1:2),x,.1f),.36f,SPAN_STEEL);
     m.beam(at(x,spring-.1f,-g),at(x,spring-.1f,g),.26f,SPAN_STEEL);
   }
   m.beam(rim(4,-45,.2f),rim(4,45,.2f),.42f,BRONZE);
   for(int s:{-1,1}){
     paint();
     block(-45,45,spring-.35f,spring+.14f,s*g-.34f,s*g+.34f,SPAN_STEEL);
     block(-45,45,walk-.05f,walk+.55f,s*g-.2f,s*g+.2f,BASALT);
     for(int k=-10;k<=10;k++){
       block(k*4.4f-.15f,k*4.4f+.15f,walk,spring,s*g-.19f,s*g+.19f,SPAN_STEEL);
       if(rich&&k<10)m.panel(at((k+.5f)*4.4f,.5f*(walk+spring)+.1f,s*g),X*2.1f,Y*1.8f,PANE);
     }
     for(int j=0;j<8;j++){
       m.seed=.7f;
       m.tri(at(s*44.f,spring,0),rim(j,s*44.f,.05f),rim(j+1,s*44.f,.05f),SPAN_GLASS);
     }
     block(s*43.9f,s*44.1f,walk-.02f,spring,-g,g,SPAN_ROOM);
   }
   for(int k=-5;k<5;k++){
     float x=(k+.5f)*bay;
     m.seed=d();
     block(x-2.7f,x+2.7f,walk-.02f,walk+3.1f,-.24f*g,.24f*g,SPAN_ROOM);
     m.seed=.4f;
     block(x-3,x+3,walk+3.05f,walk+3.4f,-.34f*g,.34f*g,BRONZE);
     m.seed=d();
     block(k*bay-.4f,k*bay+.4f,spring-.52f,spring-.18f,-.6f*g,.6f*g,SPAN_LAMP);
   }
   crowd(9,40,walk,-.4f*g,-.86f*g);
   crowd(4,40,walk,.4f*g,.86f*g);
 }

 static float soffit(float x){return -4.4f-.00452f*x*x;}
 void living(){
   slab(half,-.8f);
   auto ring=[&](float x,V (&q)[4]){
     float y=soffit(x);
     q[0]=at(x,-.7f,-half+1.1f);q[1]=at(x,-.7f,half-1.1f);
     q[2]=at(x,y,half-3.3f);q[3]=at(x,y,-half+3.3f);
   };
   for(int k=-12;k<=12;k++){
     V a[4],b[4];
     ring(k*4.4f,a);
     paint();
     for(int s:{0,1})m.beam(a[s],a[3-s],.5f,SPAN_STEEL);
     m.beam(a[2],a[3],.5f,SPAN_STEEL);
     if(k==12)break;
     ring((k+1)*4.4f,b);
     paint();
     prism(a,b,SPAN_STEEL);
     for(int s:{0,1})if(abs(2*k+1)<21&&d()<.8f){
       float depth=fabsf(a[s].y-a[3-s].y);
       float l=fminf(.8f,2.9f/depth),h=fminf(.94f,l+1.7f/depth);
       if(h-l<.1f)continue;
       V out=Z*(s?.09f:-.09f);
       V p=mix(a[s],a[3-s],l)+out,q=mix(a[s],a[3-s],h)+out,r=mix(b[s],b[3-s],l)+out;
       m.seed=d();
       prism({p+X*.8f-out*2,q+X*.8f-out*2,q+X*.8f,p+X*.8f},{r-X*.8f-out*2,r-X*.8f-out*2+(q-p),r-X*.8f+(q-p),r-X*.8f},SPAN_GLASS);
     }
   }
   for(int s:{-1,1}){
     float z=s*(half-1.2f);
     paint();
     block(-gate,gate,-.98f,.34f,s*half-.18f,s*half+.18f,SPAN_STEEL);
     parapet(-46,46,walk,s*(half-.22f));
     m.seed=d();
     block(-46,46,-3.45f,-3.25f,z-.75f,z+.75f,SPAN_DECK);
     paint();parapet(-46,46,-3.25f,z+.68f*s);
     for(int k=-10;k<=10;k+=rich?1:2){
       m.beam(at(k*4.4f,-3.4f,z+.7f*s),at(k*4.4f,-.7f,z+.7f*s),.16f,SPAN_STEEL);
       if(k%2==0)block(k*4.4f-.6f,k*4.4f+.6f,-.98f,-.77f,z-.2f,z+.2f,SPAN_LAMP);
     }
     crowd(4,38,-3.25f,z-.2f,z+.3f);
     if(rich)flight(s*(-20.f),-3.25f,3.85f,6.2f,s*(half+.12f),s*(half+1.12f));
   }
   for(int k=-9;k<=9;k+=2)for(int s:{-1,1}){
     float x=k*4.4f,y=soffit(x);
     block(x-1.1f,x+1.1f,y-.52f,y+.12f,s*(half-4.1f)-.17f,s*(half-4.1f)+.17f,SPAN_LAMP);
   }
   pipes(soffit(0)-.95f,-.68f,soffit(0)+.2f,26,0);
   Town(*this).build(int(roundf(o.z/267))&7);
 }
};
}
inline float betweenLanes(float y){
 constexpr float spacing=62,lowest=1450-10*spacing;
 return y<lowest-spacing*.5f?y:lowest+spacing*(floorf((y-lowest)/spacing)+.5f);
}
void crossing(Mesh& m,float y,float z,float width,int style){
 using namespace crossings;
 float keep=m.seed;
 bool street=y<60,lanes=y>1300;
 Shape shape=lanes?Shape(style%3):!street&&width>14?Shape(style%2):Truss;
 const Coat coats[]={Ivory,Oxide,Teal};
 Span q{{m,Y*y+Z*z,.5f*width,Dice{hash32(U(int(z)+7309)*31u+U(int(y)))},coats[shape],z>0?street:lanes}};
 for(int s:{-1,1})q.portal(s,shape==Living?9.f:lanes?8.6f:6.4f);
 if(shape==Arch)q.arch();
 else if(shape==Living)q.living();
 else q.truss(lanes);
 m.seed=keep;
}
inline void interchangeSigns(Mesh& m){
  vents::houses(m);
  for(int k:{2,8,11}){
    int side=k==2||k==11?1:-1;
    V s=X*(float)side;
    V p=s*48+v(0,1460,-2390+170*k);
    float h=k==8?31.f:23.f;
    m.seed=k==2?.186f:k==8?.94f:.49f;
    m.box(p,v(4.8f,2*h,19),INK);
    m.box(p-s*2.4f,v(.47f,2*h-3,16.3f),TRANSIT);
    for(int j:{-1,1}){
      V bolt=p+Y*(j*(h-2));
      m.box(bolt,v(6.6f,3,20),WEATHERED);
      m.beam(bolt,bolt+s*54,2.56f,BASALT);
      m.beam(bolt+s*1.5f,bolt+s*23+Y*(j*15.f),.76f,BRONZE);
      m.box(bolt-s*3.44f,v(.39f,.49f,17),STRIPLIGHT);
      m.box(p+Z*(j*8.74f),v(6,2*h,1.04f),BRONZE);
      for(int i=-4;i<=4;i++)m.box(p-s*3+Z*(j*8.74f)+Y*(h*.175f*i),v(.53f,2.86f,.24f),INK);
    }
    for(int i=-2;i<=2;++i){
       V b=p+Y*(h*.33f*i)+Z*9.53f;
       m.box(b,v(5.41f,.51f,1.6f),CLADDING);
       m.box(b-Z*.88f,v(1.16f,.19f,.32f),STRIPLIGHT);
    }
  }
}
