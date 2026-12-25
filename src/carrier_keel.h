#pragma once
#include "carrier_kit.h"

namespace foundry {
inline V lockCentre(int i){return Z*(-273+133.f*i)-Y*11.4f;}
enum Fitting{HATCHES,VALVES,FINS,CABINETS,WINCH,OPEN};

struct Keel:Kit {
 void truss(float from,float to){
   int bays=int((to-from)/6.8f+.5f);
   float step=(to-from)/bays;
   for(int k=0;k<=bays;k++){
     float z=from+step*k;
     finish(.21f,.52f);
     for(int s:{-1,1}){
       V low=v(2.15f*s,-10.85f,z),high=v(3.35f*s,-6.9f,z);
       m.beam(low,high,.46f,PLATE);
       m.box(low+Y*.05f,v(.98f,.98f,1.24f),CARRIER_STEEL);
       m.box(high,v(1.1f,.7f,1.3f),CARRIER_STEEL);
       for(int j=0;j<2;j++)stud(low+v(.1f*s,-.46f,-.31f+.62f*j),low+v(.1f*s,-.56f,-.31f+.62f*j),.13f,CARRIER_CHROME);
       if(k==bays)continue;
       V next=low+Z*step;
       m.beam(low+Z*.6f,next-Z*.6f,k%3==1?.68f:.52f,k%4==1?FERRIC:k%3==1?CARRIER_STEEL:PLATE);
       V splice=mix(low,next,.34f+.3f*rnd(k*5+s+90));
       m.box(splice,v(.86f,.84f,1.1f),CARRIER_STEEL);
       m.beam(k%2?low:high,(k%2?high:low)+Z*step,.36f,PLATE);
     }
     m.beam(v(-2.1f,-10.9f,z),v(2.1f,-10.9f,z),.5f,PLATE);
     rivets(v(-1.6f,-10.9f,z-.25f),v(1.6f,-10.9f,z-.25f),.42f,.07f,-Z);
     if(k<bays){
       int s=k%2?1:-1;
       m.beam(v(-2.f*s,-10.95f,z+.4f),v(2.f*s,-10.95f,z+step-.4f),.3f,CARRIER_STEEL);
     }
     if(k%4==2){
       plaque(v(0,-10.31f,z-.3f),X,Y,.11f,int(z)+97,4);
     }
   }
 }
 void manifold(float from,float to){
   float length=to-from;
   m.seed=.72f;line(v(-4.55f,-9.1f,from),length,.63f,CARRIER_PIPE,-6.5f);
   m.seed=.34f;line(v(4.75f,-9.3f,from),length,.5f,CARRIER_PIPE,-6.5f,7.1f);
   m.seed=.12f;line(v(-.75f,-8.6f,from),length,.36f,CARRIER_PIPE,-6.5f,5.3f);
   m.seed=.55f;line(v(.62f,-8.8f,from),length,.27f,COIL,-6.5f,5.9f);
   for(int k=0;k<6;k++){
     float z=from+length*((k+.5f)/6);
     valve(v(-4.55f,-9.1f,z),Z,.63f,-Y,1.92f);
     valve(v(4.75f,-9.3f,z+5.6f),Z,.5f,-Y,1.71f);
     m.seed=.2f+.5f*d();
     const V tie[]={v(-4.55f,-9.1f,z+3.1f),v(-4.55f,-11.72f,z+3.1f),v(4.75f,-11.72f,z+3.1f),v(4.75f,-9.3f,z+3.1f)};
     route(tie,.33f,CARRIER_PIPE,14);
     valve(v(0,-11.72f,z+3.1f),X,.33f,-Z,1.02f);
     for(int s:{-1,1}){
       flange(v(2.1f*s,-11.72f,z+3.1f),X,.33f,CARRIER_STEEL);
       m.box(v(3.35f*s,-12.17f,z+3.1f),v(.52f,.22f,1.06f),CARRIER_STEEL);
       m.beam(v(3.35f*s,-12.1f,z+3.6f),v(3.35f*s,-10.2f,z+3.6f),.14f,CARRIER_STEEL);
     }
     m.seed=.4f;
     dented(v(-5.7f,-11.18f,z-.2f),v(-3.4f,-11.18f,z-.2f),.24f,1.9f,.08f,CARRIER_STEEL,4);
     hose(v(-3.6f,-11.2f,z+.5f),v(-1.2f,-8.7f,z+2.3f),.8f,.07f);
   }
 }
 void crane(float from,float to){
   for(int s:{-1,1}){
     int parts=int((to-from)/9.4f);
     float step=(to-from)/parts;
     for(int k=0;k<parts;k++){
       V a=v(4.6f*s,-9.4f,from+step*k+.12f),b=a+Z*(step-.24f);
       finish(.41f,.73f);
       m.beam(a,b,.3f,CARRIER_STEEL);
       for(float y:{.42f,-.42f})m.box((a+b)*.5f+Y*y,v(.94f,.18f,step-.24f),k%3==1?CARRIER_SAFETY:PLATE);
       m.box(a-Z*.12f,v(1.13f,1.21f,.62f),CARRIER_STEEL);
       V top=v(4.6f*s,-6.4f,a.z+.4f);
       m.beam(a+Z*.4f+Y*.5f,top,.36f,PLATE);
       m.beam(a+Z*.4f+Y*.5f,top-X*(1.9f*s),.24f,PLATE);
       if(s>0)hose(v(3.4f,-9.2f,a.z),v(3.4f,-9.2f,b.z),1.15f,.11f);
     }
     for(float z:{from,to})m.box(v(4.6f*s,-9.5f,z),v(1.4f,1.5f,.5f),CARRIER_RUBBER);
   }
   for(float at:{.31f,.77f}){
     V c=v(0,-10.4f,mix(from,to,at));
     bool loaded=at<.5f;
     for(int k:{-1,1}){
       m.seed=.83f;
       V a=c+v(-4.9f,-.1f,k*1.7f),b=c+v(4.9f,-.1f,k*1.7f);
       dented(a+Y*.4f,b+Y*.4f,1.1f,.62f,.1f,CARRIER_SAFETY,9);
       rivets(a-Z*.32f,b-Z*.32f,.5f,.07f,-Z);
       for(int s:{-1,1})for(int e:{-1,1})
         m.tube(c+v(4.6f*s-.2f,.87f,k*1.7f+.4f*e),c+v(4.6f*s+.2f,.87f,k*1.7f+.4f*e),.33f,.33f,CARRIER_CHROME,14);
     }
     for(int s:{-1,1})m.box(c+v(4.9f*s,-.2f,0),v(.6f,1.f,4.2f),CARRIER_SAFETY);
     winch(c+v(loaded?-1.2f:1.4f,-1.13f,0),2.7f,loaded?2.2f:1.5f);
     m.seed=.46f;
     m.box(c+v(loaded?2.4f:-2.4f,-1.2f,.2f),v(1.5f,1.2f,2.1f),PLATE);
     louvre(c+v(loaded?2.4f:-2.4f,-1.2f,-.89f),1.2f,.9f,6,-Z,Y);
     m.seed=.2f;
     word(c+v(-4.3f,-.72f,-2.04f),X,Y,.12f,int(at*100),5);
     for(int s:{-1,1})bulkhead(c+v(4.4f*s,-.8f,-2.05f),unit(-Z-Y*.6f),.16f);
   }
 }
 void inspection(float from,float to){
   float length=to-from;
   m.seed=.5f;line(v(-4.6f,-8.6f,from),length,.42f,CARRIER_PIPE,-6.5f,7.4f);
   m.seed=.9f;line(v(4.6f,-8.6f,from),length,.42f,CARRIER_PIPE,-6.5f,8.3f);
   for(int k=0;k<9;k++){
     float z=from+length*((k+.5f)/9);
     if(fabsf(z-gantryZ)<4)continue;
     m.seed=.3f+.4f*d();
     int s=k%2?1:-1;
     m.box(v(4.6f*s,-10.1f,z),v(1.9f,1.7f,3.4f),PLATE);
     hatch(v(4.6f*s,-10.1f,z-1.71f),1.3f,1.1f,-Z,Y,VITREOUS);
     hatch(v(4.6f*s,-10.96f,z),1.2f,2.3f,-Y,-Z);
     for(int j=0;j<3;j++)hose(v((3.6f-.1f*j)*s,-10.1f+.4f*j,z+.4f*j),v(-3.4f*s,-8.4f,z+2.9f+.7f*j),1.1f+.21f*j,.085f);
     bulkhead(v(3.1f*s,-10.95f,z-3.2f),-Y,.18f);
   }
   V a=v(-13,gantryFloor,gantryZ),b=v(13,gantryFloor,gantryZ);
   walkway(a,b,1.25f);
   for(int e:{-1,1})rail(a+Z*(.6f*e),b+Z*(.6f*e));
   for(int k=0;k<=6;k++){
     V p=mix(a,b,k/6.f);
     for(int e:{-1,1})m.beam(p+Z*(.6f*e),v(p.x*.96f,-6.2f,p.z+.6f*e),.13f,CARRIER_STEEL);
     m.beam(p-Z*.6f-Y*.2f,p+Z*.6f-Y*.2f,.19f,CARRIER_STEEL);
   }
   for(int s:{-1,1}){
     ladder(v(12.6f*s,gantryFloor,gantryZ+.4f),v(12.6f*s,-6.6f,gantryZ+.4f),X);
     V lamp=gantryLamp(s);
     m.box(lamp+Y*.31f,v(1.31f,.42f,.55f),CARRIER_STEEL);
     m.box(lamp+Y*.07f,v(1.09f,.1f,.41f),CARRIER_BULB);
     m.beam(lamp+Y*.5f,v(lamp.x*.8f,-8.4f,lamp.z),.14f,CARRIER_STEEL);
     bulkhead(v(9.2f*s,-11.2f,gantryZ+.8f),unit(-Y-Z*.5f),.19f);
   }
   m.seed=.8f;
   m.box(v(0,gantryFloor-.17f,gantryZ-.67f),v(25.6f,.3f,.07f),CARRIER_SAFETY);
   plaque(v(8.6f,gantryFloor+.62f,gantryZ-.72f),X,Y,.12f,71,5);
 }
 void exchangers(float from,float to){
   float length=to-from;
   for(int s:{-1,1}){
     m.seed=s<0?.86f:.24f;
     line(v(1.05f*s,-8.4f,from),length,.45f,CARRIER_PIPE,-6.5f,6.1f);
     for(int k=0;k<7;k++){
       float z=from+length*((k+.5f)/7);
       fins(v(4.9f*s,-9.7f,z),2.3f,1.8f,9.6f,20,.15f+.7f*float(k%3==1));
       m.seed=.3f+.5f*d();
       const V loop[]={v(4.9f*s,-9.2f,z+5.4f),v(4.9f*s,-12.05f,z+5.4f),v(1.4f*s,-12.05f,z+5.4f),v(1.4f*s,-8.6f,z+5.4f)};
       route(loop,.31f,k%2?COIL:CARRIER_PIPE,14);
       valve(v(3.1f*s,-12.05f,z+5.4f),X,.31f,-Z,.92f);
       flange(v(4.9f*s,-11.2f,z+5.4f),Y,.31f,CARRIER_STEEL);
       flange(v(1.4f*s,-11.2f,z+5.4f),Y,.31f,CARRIER_STEEL);
       if(k%2)m.tube(v(4.9f*s,-9.9f,z-5.4f),v(4.9f*s,-9.9f,z-4.95f),.82f,.82f,CARRIER_CHROME,18);
     }
   }
 }
 void busbars(float from,float to){
   for(int k=-1;k<=1;k++){
     int parts=int((to-from)/7.7f);
     float step=(to-from)/parts;
     for(int j=0;j<parts;j++){
       V a=v(1.9f*k,-9.4f-.6f*(k==0),from+step*j),b=a+Z*step;
       m.seed=k==0?.5f:.7f;
       m.tube(a+Z*.9f,b-Z*.9f,.56f,.56f,k==0?COIL:CARRIER_PIPE,16);
       pipe(a,a+Z*.95f,.27f,.27f,COIL,10);
       pipe(b-Z*.95f,b,.27f,.27f,COIL,10);
       for(int q=0;q<4;q++){
         m.seed=.8f;
         m.tube(a+Z*(.14f+.21f*q),a+Z*(.23f+.21f*q),.71f-.07f*q,.71f-.07f*q,VITREOUS,16);
       }
       m.beam(a+Y*.6f,a+Y*2.9f,.32f,CARRIER_STEEL);
     }
   }
   for(float z=from+4;z<to;z+=7.7f){
     m.box(v(0,-10.86f,z),v(6.2f,.42f,.7f),CARRIER_STEEL);
     for(int s:{-1,1})hose(v(2.9f*s,-10.4f,z),v(6.6f*s,-8.6f,z+3.4f),1.2f,.13f);
   }
 }

 void tray(V c,float length,Fitting kind,int code){
   bool open=kind==OPEN||kind==WINCH;
   float floor=c.y;
   finish(.36f,.69f);
   if(!open){
     m.box(c+Y*2.5f,v(6.2f,5,length),PLATE);
     hatch(c+v(1.6f,2.2f,-length*.5f-.02f),1.7f,2.3f,-Z,Y,code%3?PLATE:VITREOUS);
     louvre(c+v(-1.4f,1.7f,-length*.5f-.05f),2.4f,1.5f,7,-Z,Y);
     plaque(c+v(-1.4f,3.5f,-length*.5f-.03f),X,Y,.125f,code,3);
   }else{
     for(int s:{-1,1}){
       m.box(c+v(3.f*s,2.6f,0),v(.3f,4.8f,length),PLATE);
       for(int k=-1;k<=1;k++)m.box(c+v(2.9f*s,.12f,k*length/3),v(k?.9f:1.16f,.24f,length/3-.2f),CARRIER_STEEL);
     }
     for(int k=0;k<4;k++)drilled(c+v(0,2.9f,length*(k/3.f-.5f)),3,2.1f,1.28f,.3f,PLATE);
     m.panel(c+Y*5,X*3.1f,Z*(length*.5f),SOCKET);
   }
   for(int e:{-1,1}){
     m.seed=.45f;
     V a=c+v(-3.2f,.12f,e*(length*.5f-.2f)),b=a+X*6.4f;
     dented(a,b,.42f,.55f,.1f,e<0?VITREOUS:PLATE,6);
     if(e<0)rivets(a+v(.2f,-.2f,-.28f),b+v(-.2f,-.2f,-.28f),.47f,.075f,-Z);
     for(int s:{-1,1})stud(c+v(2.8f*s,-.05f,e*length*.41f),c+v(2.8f*s,-.29f,e*length*.41f),.17f,CARRIER_CHROME);
   }
   switch(kind){
     case HATCHES:
       for(int k=0;k<2;k++)hatch(c+v(k?-1.1f:.9f,-.01f,length*(k?.22f:-.23f)),k?2.2f:3.1f,length*.31f,-Y,-Z,k?PLATE:VITREOUS);
       hatch(c+v(-2.1f,-.01f,-length*.23f),1.3f,2.1f,-Y,-Z,FERRIC);
       m.seed=.7f;
       word(c+v(.9f,-.04f,length*.31f),X,-Z,.19f,code+3,2);
       break;
     case VALVES:
       for(int k=0;k<3;k++){
         float z=length*(k*.31f-.31f);
         m.seed=.15f+.36f*k;
         const V path[]={c+v(-2.7f,.4f,z),c+v(-2.7f,-1.05f,z),c+v(2.7f,-1.05f,z),c+v(2.7f,.4f,z)};
         float r=.24f+.08f*k;
         route(path,r,CARRIER_PIPE,14);
         valve(c+v(k==1?-.9f:.8f,-1.05f,z),X,r,k==1?-Y:-Z,.96f);
         for(int s:{-1,1})flange(c+v(2.7f*s,-.3f,z),Y,r,CARRIER_STEEL);
         m.box(c+v(k==1?1.2f:-1.3f,-.9f,z),v(.3f,1.6f,.8f),CARRIER_STEEL);
       }
       break;
     case FINS:
       fins(c-Y*.92f,5.3f,1.5f,length*.83f,int(length*1.7f),.2f+.6f*rnd(code));
       break;
     case CABINETS:
       for(int k=0;k<3;k++){
         V q=c+v(-1.3f+1.4f*(k%2)+.5f*k,-.62f,length*(k*.29f-.29f));
         m.seed=.25f+.2f*k;
         m.box(q,v(2.4f,1.3f,2.6f),k==1?VITREOUS:PLATE);
         hatch(q-Z*1.31f,1.7f,.8f,-Z,Y);
         hatch(q-Y*.66f,1.5f,1.7f,-Y,-Z,k==1?FERRIC:PLATE);
         hose(q+v(1.1f,-.1f,.8f),c+v(2.8f,.1f,length*(k*.29f-.16f)),.7f,.09f);
         hose(q+v(-1.1f,-.2f,.8f),c+v(-2.8f,.1f,length*(k*.29f-.12f)),.5f,.12f);
         if(k!=1)bulkhead(q+v(-.8f,-.3f,-1.32f),-Z,.13f);
       }
       break;
     case WINCH:
       winch(v(c.x-.2f,floor+.35f,c.z-length*.17f),3.6f,1.6f);
       winch(v(c.x+.1f,floor+1.1f,c.z+length*.26f),3.4f,0);
       break;
     case OPEN:
       for(int k=-1;k<=1;k++){
         m.seed=.2f+.3f*(k+1);
         V a=c+v(1.6f*k,1.4f,-length*.48f);
         line(a,length*.96f,.33f,k?CARRIER_PIPE:COIL,c.y+4.8f,length*.24f);
       }
       bulkhead(c+v(0,4.6f,0),-Y,.36f);
       ladder(c+v(-2.2f,.3f,length*.1f),c+v(-2.2f,4.8f,length*.1f),Z);
       break;
   }
 }
 void strut(V a,int side){
   V s=X*float(side),joint=a+Z*11-s*1.5f+Y*.37f;
   V root=joint-s*4.5f+Y*4.3f,tip=joint+s*7.9f+Y*.3f,lift=tip+s*3.1f+Y*4.8f;
   m.seed=.58f;
   for(int k:{-1,1}){
     m.beam(root+Z*(.52f*k),joint+Z*(.52f*k),.42f,PLATE);
     m.box(joint+Z*(.62f*k),v(1.9f,1.7f,.24f),CARRIER_STEEL);
     m.tube(joint+Z*(.74f*k),joint+Z*(.96f*k),.5f,.5f,CARRIER_CHROME,12);
   }
   m.seed=.67f;
   dented(joint+Y*.42f,tip+Y*.42f,.98f,.94f,.1f,VITREOUS,6);
   for(int k=0;k<3;k++)m.box(mix(joint,tip,.28f+.27f*k)-Y*.07f,v(.3f,1.12f,1.08f),CARRIER_STEEL);
   m.beam(tip,lift,.74f,PLATE);
   m.tube(tip-Z*.8f,tip+Z*.8f,.52f,.52f,CARRIER_CHROME,12);
   ram(root+Y*.3f-Z*1.1f,mix(joint,tip,.42f)+Y*.4f-Z*.7f,.27f,.52f);
   hose(joint-s*.9f-Z*.8f,mix(joint,tip,.71f)-Z*.7f,.62f,.085f);
   m.seed=.8f;
   m.box(mix(joint,tip,.93f)-Z*.5f,v(.9f,.84f,.12f),CARRIER_SAFETY);
 }
 void troughs(int side){
   constexpr Fitting plan[][2]={
     {CABINETS,HATCHES},{WINCH,HATCHES},{HATCHES,VALVES},{VALVES,CABINETS},{OPEN,VALVES},{WINCH,HATCHES},
     {CABINETS,OPEN},{WINCH,VALVES},{OPEN,CABINETS},{HATCHES,OPEN},{HATCHES,HATCHES},{VALVES,WINCH},
     {OPEN,CABINETS},{FINS,VALVES},{CABINETS,OPEN},{FINS,FINS},{VALVES,FINS},{FINS,CABINETS},{FINS,OPEN}};
   for(int j=-lampReach;j<=lampReach;j++){
     V a=keelLight(j,side);
     lampUnit(a,side);
     for(int e:{-1,1}){
       int row=j+lampReach+(side>0?1:0);
       Fitting kind=plan[row%19][(e>0)!=(side>0&&row%3==0)];
       V c=v(a.x,-10.6f,a.z+e*8.7f);
       if(fabsf(c.z-gantryZ)<9.5f)kind=HATCHES;
       tray(c,14.6f,kind,j*4+side+e+200);
     }
     m.seed=.42f;
     m.box(v(a.x,-9.4f,a.z),v(7.2f,1.1f,1.1f),CARRIER_STEEL);
     m.tube(v(a.x,-9.9f,a.z),v(a.x,a.y+2.1f,a.z),.47f,.38f,CARRIER_STEEL,14);
     if(j%2==0&&fabsf(a.z+11-gantryZ)>6)strut(a,side);
   }
 }

 void lock(int i){
   V mid=lockCentre(i);
   auto ring=[&](float inner,float outer,float y,float h,int n,U mat,int gap=0){
     auto at=[&](int k){float t=k*2*PI/n;return X*cosf(t)+Z*sinf(t);};
     for(int k=0;k<n;k++){
       if(gap&&k%gap==0)continue;
       V a=at(k),b=at(k+1),p=mid+Y*y,q=p+Y*h;
       m.quad(p+a*inner,p+b*inner,p+b*outer,p+a*outer,mat);
       m.quad(q+a*inner,q+a*outer,q+b*outer,q+b*inner,mat);
       m.quad(p+a*outer,p+b*outer,q+b*outer,q+a*outer,mat);
       m.quad(p+b*inner,p+a*inner,q+a*inner,q+b*inner,mat);
       if(gap)for(int e=0;e<2;e++){
         V u=e?b:a;
         m.quad(p+u*inner,p+u*outer,q+u*outer,q+u*inner,mat);
       }
     }
   };
   m.seed=.31f+.3f*rnd(15854+i);
   m.drum(mid+Y*.1f,5,6.65f,6.18f,PLATE,40);
   ring(5.02f,6.9f,-1.52f,2.1f,56,PLATE);
   ring(5.9f,6.52f,-1.73f,.3f,48,i%2?FERRIC:COIL,6);
   ring(4.75f,5.24f,-1.64f,.83f,56,VITREOUS);
   ring(3.98f,4.53f,-.74f,.92f,48,KEEL_LAMP,6);
   ring(3.86f,4.61f,-.83f,.22f,24,CARRIER_STEEL,2);
   m.drum(mid-Y*.68f,.98f,3.83f,3.88f,PLATE,40);
   ring(1.2f,1.52f,-.84f,.2f,28,CARRIER_STEEL);
   for(int k=0;k<18;k++){
     float a=(k+.5f)*PI/9;
     V u=X*cosf(a)+Z*sinf(a);
     stud(mid+u*5.6f-Y*1.68f,mid+u*5.6f-Y*1.51f,.17f,CARRIER_CHROME);
     if(k%3==1){
       m.seed=.8f;
       m.box(mid+u*6.95f-Y*.62f,v(1.5f,1.4f,.7f),CARRIER_SAFETY,PI*.5f-a);
       ram(mid+u*7.1f+Y*.4f,mid+u*6.6f+Y*3.8f,.21f,.5f);
     }
   }
   for(int side:{-1,1}){
     V a=mid+X*(2.18f*side)-Y*.8f;
     m.seed=.6f;
     m.box(a,v(.62f,.4f,3.16f),VITREOUS);
     m.box(a-Y*.22f,v(.35f,.16f,1.7f),CARRIER_RUBBER);
     for(int k:{-1,1}){
       V b=mid+Z*(7.8f*k)+X*(2.8f*side);
       m.seed=.5f;
       m.beam(b-X*(2.74f*side)+Y*4,b-Y*1.1f,.73f,PLATE);
       dented(b-Y*.6f,b+X*(4.4f*side)-Y*.6f,1.1f,1.1f,.1f,PLATE,5);
       m.box(b+X*(1.6f*side)-Y*1.15f,v(.4f,1.4f,1.3f),CARRIER_STEEL);
       hose(b+v(.6f*side,-.3f,.5f*k),mid+v(5.4f*side,-.9f,4.f*k),.8f,.11f);
     }
   }
   m.box(mid-Y*.8f,v(.31f,.27f,7.4f),SOCKET);
   plaque(mid+v(0,-1.05f,-8.42f),X,Y,.2f,i*9+4,4);
 }
 void noseBay(){
   V c=v(0,-7.4f,-337);
   m.seed=.4f;
   for(int s:{-1,1}){
     m.box(c+v(4.3f*s,.4f,0),v(.6f,1.9f,20),PLATE);
     m.box(c+v(0,.4f,s*10.2f),v(9.2f,1.9f,.6f),VITREOUS);
     for(int k=0;k<5;k++)m.box(c+v(4.1f*s,-.3f,-8+4.f*k),v(1.1f,.7f,.5f),CARRIER_STEEL);
     V down=unit(v(.3f*s,-1,0)),out=unit(v(1.f*s,.3f,0)),q=c+v(4.6f*s,-2.3f,0);
     m.panel(q+out*.08f,Z*9.4f,down*1.6f,PLATE);
     m.panel(q-out*.08f,down*1.6f,Z*9.4f,PLATE);
     m.panel(q-Z*9.4f,out*.08f,down*1.6f,PLATE);
     for(int k=0;k<8;k++)m.beam(q-out*.19f-down*1.5f+Z*(-8.8f+2.5f*k),q-out*.19f+down*1.5f+Z*(-8.8f+2.5f*k),.19f,CARRIER_STEEL);
     for(int k:{-1,1})ram(q+Z*(5.f*k)-out*2-down*1.4f,q+Z*(5.f*k)-out*.2f+down*.6f,.13f);
   }
   m.box(c+Y*.9f,v(8.4f,.3f,20),SOCKET);
   for(int k=-2;k<=2;k++)drilled(c+v(0,.1f,k*4.2f),4,.8f,.5f,.24f,PLATE);
   V hip=c+v(0,-.3f,7.8f),ankle=c+v(0,-1.7f,-5.2f),knee=mix(hip,ankle,.6f);
   m.seed=.75f;
   m.tube(hip-X*3.6f,hip+X*3.6f,.62f,.62f,CARRIER_STEEL,16);
   pipe(hip,knee,.74f,.66f,VITREOUS,20);
   pipe(knee,ankle,.42f,.42f,CARRIER_CHROME,16);
   flange(knee,unit(ankle-hip),.62f,CARRIER_STEEL,.2f);
   for(int s:{-1,1}){
     ram(c+v(3.4f*s,.1f,3.6f),knee+X*(.6f*s),.3f,.55f);
     V w=ankle+X*(1.24f*s);
     m.tube(w-X*.62f,w+X*.62f,1.42f,1.42f,CARRIER_RUBBER,26);
     m.tube(w-X*.68f,w+X*.68f,.78f,.78f,CARRIER_STEEL,18);
     hose(hip+v(.7f*s,-.5f,0),ankle+v(.5f*s,.3f,0),.8f,.08f);
     bulkhead(c+v(3.2f*s,-.6f,-9.6f),unit(Z*.5f-Y),.22f);
   }
   m.tube(ankle-X*1.9f,ankle+X*1.9f,.29f,.29f,CARRIER_CHROME,12);
   V intake=v(0,-6.9f,-361);
   for(int s:{-1,1}){
     V q=intake+X*(5.2f*s)+Y*2.1f;
     m.seed=.5f;
     m.box(q+Z*3,v(5.2f,3,8.6f),PLATE);
     louvre(q-Z*1.4f,4.6f,2.4f,9,-Z,Y);
     hatch(q+v(0,-1.52f,3.4f),2.6f,4.1f,-Y,-Z,VITREOUS);
   }
   m.box(intake+Y*1.7f,v(3.4f,2.4f,6),CARRIER_STEEL);
   winch(intake+v(0,-.4f,0),2.6f,1.7f);
 }
 void backbone(){
   constexpr float clear=8.7f;
   auto start=[&](int i){return lockCentre(i).z+clear;};
   auto end=[&](int i){return lockCentre(i+1).z-clear;};
   for(int i=0;i+1<lockCount;i++)truss(start(i),end(i));
   manifold(start(0),end(0));
   crane(start(1),end(1));
   inspection(start(2),end(2));
   exchangers(start(3),end(3));
   truss(-325+4,lockCentre(0).z-clear);
   truss(start(4),392);
   busbars(start(4),386);
   for(int i=0;i<lockCount;i++)lock(i);
 }
};
}
