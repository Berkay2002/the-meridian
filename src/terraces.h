#pragma once
#include "mesh.h"

namespace cityworks {
inline void foundations(Mesh& m){
 for(int i=-42;i<=42;i++)for(int j=-46;j<=39;j++){
   if(!i)continue;
   Dice d{hash32(52063+U(i+42)*97+j+46)};
   float x=i*323.f,z=j*323.f-942.f;
   float range=hypotf(x,z+2480.f);
   if(range>14400)continue;
   bool innerDistrict=range<5750;
   float curve=-(x*x+z*z)/(2*R);
   V p=v(x,curve,z);
   float mass=.54f+.22f*cosf(.0011f*x-.00034f*z)+.21f*sinf(.0017f*z+.00034f*x);
   float floor=60+136*mass*d();
   m.seed=d();
   m.box(p+Y*(floor*.5f-45),v(302,floor+90,314),INK);
   int nx=2+(d()>.76f),nz=2+(d()>.66f);
   float wx=304.f/nx,wz=314.f/nz;
   for(int a=0;a<nx;a++)for(int b=0;b<nz;b++){
     float width=wx*(.8f+.17f*d()),depth=wz*(.69f+.27f*d());
     float h=89+mass*680*d(),angle=(.5f-d())*.28f;
     V q=p+v(-152+wx*(a+.5f),floor,-157+wz*(b+.5f));
     m.seed=d();
     m.box(q+Y*(h*.5f-7),v(width,h+14,depth),d()<.37f?GLASS:WALL,angle);
     V top=q+Y*h;
     m.box(top,v(width+3,4,depth+3),d()<.48f?CLADDING:INK,angle);
     if(!innerDistrict)continue;
     V axis=v(cosf(angle),0,-sinf(angle)),longitudinal=cross(axis,Y);
     for(int k:{-1,1}){
       float height=12+44*d();
       V bay=top+axis*(k*width*.23f);
       m.box(bay+Y*(height*.5f),v(.39f*width,height,.72f*depth),k==1?CLADDING:WEATHERED,angle);
       m.box(bay+Y*height,v(.29f*width,3,.65f*depth),LOUVRE,angle);
       if(d()>.49f){
         V brim=top+longitudinal*(k*(depth*.5f+2));
         m.beam(brim,brim+axis*(width*.41f),1.81f,STRIPLIGHT);
       }
     }
   }
   if(!innerDistrict)continue;
   if(d()>.52f){
     float y=328+573*d();
     V crossWay=p+Y*y;
     m.box(crossWay,v(55,28,338),GLASS);
     m.box(crossWay+Y*16,v(57,6,340),CLADDING);
     m.box(crossWay+Y*20,v(21,3,342),INK);
     for(float a:{-1.f,1.f}){
       V b=crossWay+X*(27*a);
       m.box(b+Y*14,v(2,1.42f,340),STRIPLIGHT);
       m.beam(b+Z*151-Y*91,b+Z*61-Y*11,9,WEATHERED);
       m.beam(b-Z*151-Y*91,b-Z*61-Y*11,9,WEATHERED);
       m.box(b+Z*151-Y*93,v(15,192,25),CLADDING);
       m.box(b-Z*151-Y*93,v(15,192,25),CLADDING);
     }
   }
 }
 for(int i=-18;i<=18;i++){
   if(!i||rnd(i+998)<.19f)continue;
   Dice d{hash32(i+18451)};
   float sign=i<0?-1.f:1.f;
   float height=287+346*d();
   float x=517*i+sign*(241*d()-162);
   float phase=d()*2*PI;
   auto rail=[=](float z){
     float sweep=93*sinf(z*.00092f+phase)+54*cosf(z*.002f+phase);
     return v(x+sweep,height+91*sinf(z*.000764f+phase),z);
   };
   for(int j=-72;j<=53;j++){
     float z=j*162.f+13;
     V a=rail(z),b=rail(z+162);
     m.seed=.12f+.51f*d();
     m.beam(a,b,24,INK);
     m.beam(a+Y*6,b+Y*6,18,LOUVRE);
     for(int k:{-1,1}){
       V c=a+X*(k*11.f)+Y*11;
       m.beam(c,c+b-a,3.8f,WEATHERED);
       if(d()>.61f)m.beam(c+Y*2.15f,c+Y*2.15f+(b-a)*.62f,1.56f,STRIPLIGHT);
     }
     if(j%2)m.box(a-Y*(a.y*.5f),v(19,a.y,25),CLADDING);
     if((j+2*i)%9==0){
       m.box(a+Y*23,v(61,26,91),CABIN);
       m.box(a+Y*38,v(66,6,94),CLADDING);
       m.box(a+Y*43,v(49,4,75),GRATING);
     }
   }
 }
 for(int j=-29;j<=19;j++)for(int s:{-1,1}){
   Dice d{hash32(953*j+371*s)};
   float y=463+397*d();
   for(int i=1;i<=19;i++){
     if(d()<.61f)continue;
     V a=v(s*(320.f*i+60),y,j*341.f+150*d());
     V b=a+v(s*457.f,d()*84-42,d()*189-77);
     m.seed=.21f+.58f*d();
     m.beam(a,b,23,INK);
     m.beam(a+Y*6,b+Y*6,18,GRATING);
     for(int k:{-1,1})m.beam(a+Y*14+Z*(k*10.f),b+Y*14+Z*(k*10.f),3,WEATHERED);
     for(V q:{a,b}){
       m.box(q-Y*(q.y*.5f),v(32,q.y,42),CLADDING);
       m.box(q,v(48,27,42),GLASS);
       m.box(q+Y*15,v(51,5,45),LOUVRE);
     }
   }
 }
}
}
