#pragma once
#include "mesh.h"
#include "skyline.h"
#include "outskirts.h"
#include "meridian.h"
#include "wardrobe.h"
#include "station.h"
void person(Mesh& m,V p,float h,float stride,float yaw=0,U identity=0,float swing=0){
 if(p.y<22&&p.y>=0&&fabsf(p.x)<26&&p.z>=-202&&p.z<=94&&!identity){
   U key=hash32(U(int(p.x*231.f))*5381u+U(int(p.z*479.f)));
   wardrobe::person(m,p,h,yaw,key,0,0,0,true);
   return;
 }
 size_t start=m.vertices.size();
 const float prev=m.seed;
 m.seed=rnd(identity?identity*31337u:U(int(p.x*9031))+U(int(h*17431)));
 bool coat=m.seed>.48f;
 auto layer=[&](float y,float h0,float r,float r1,U mat,float aspect=.72f){
   m.drum(p+Y*(y*h),h*h0,r*h,r1*h,mat,8,aspect);
 };
 layer(coat?.235f:.414f,coat?.351f:.172f,coat?.154f:.116f,.098f,CLOTH);
 layer(.584f,.173f,.098f,.137f,CLOTH);
 layer(.755f,.062f,.136f,.067f,CLOTH);
 layer(.815f,.063f,.041f,.042f,SKIN);
 layer(.846f,.089f,.04f,.068f,SKIN,1.08f);
 layer(.935f,.035f,.068f,.061f,INK,1.08f);
 layer(.97f,.03f,.061f,.023f,INK,1.08f);
 layer(.58f,.023f,.108f,.11f,INK);
 for(int j:{-1,1}){
   V hip=p+X*(j*h*.053f)+Y*(h*.475f);
   float lift=fmaxf(0,swing*j);
   V foot=hip-Y*(h*(.448f-.058f*lift))+Z*(stride*h*j);
   V knee=(hip+foot)*.5f+Z*((.035f+.048f*lift)*h);
   m.beam(hip,knee,h*.081f,INK);
   m.beam(knee,foot,h*.061f,INK);
   m.box(foot+Z*(h*.02f),v(.071f,.054f,.137f)*h,INK);
   V shoulder=p+Y*(.744f*h)+X*(j*h*.128f);
   V elbow=shoulder+v(j*.021f,-.161f,-.54f*stride*j-.035f)*h;
   V hand=elbow+v(-.015f*j,-.146f,.07f-.42f*stride*j)*h;
   m.beam(shoulder,elbow,.074f*h,CLOTH);m.beam(elbow,hand,.058f*h,CLOTH);
   m.box(hand,v(.042f,.062f,.045f)*h,SKIN);
 }
 if(yaw!=0){
   float cs=cosf(yaw),sn=sinf(yaw);
   auto spin=[=](V q){return v(cs*q.x+sn*q.z,q.y,cs*q.z-sn*q.x);};
   for(size_t i=start;i<m.vertices.size();i++)m.vertices[i]=p+spin(m.vertices[i]-p);
   for(size_t i=start/3;i<m.faces.size();i++)m.faces[i].normal=spin(m.faces[i].normal);
 }
 m.seed=prev;
}
void tower(Mesh& m,V p,float r,float h,Dice d,int lod){
 if(lod<2)cityworks::highrise(m,p,r,h,d,lod);
 else outskirts::tower(m,p,r,h,d);
}
void promenade(Mesh& m,int side,float z,float y,Dice d){
 V s=X*float(side),p=s*51+Z*z+Y*y;
 m.seed=d();
 m.box(p,v(13,.55f,46),ALLOY);
 if(y!=1682)m.box(p-s*6.51f,v(.09f,.13f,45.9f),WARM);
 if(y==1682)departures::railing(m,z);
 else m.box(p+Y*1.6f-s*6.2f,v(.09f,.08f,46),BRASS);
 for(int i=-11;i<=11;i++){
   V q=p+Z*(2.f*i);
   m.box(q+Y*.915f-s*6.2f,v(.06f,1.36f,.06f),ALLOY);
   if(i%4==0)m.beam(q-s*6,q+s*5-Y*9,.65f,INK);
   if(y!=1682&&d()<.21f)person(m,q+Y*.29f-s*(2+3.4f*d()),1.55f+.4f*d(),.045f);
 }
}
void gallery(Mesh& m){
 promenade(m,1,-2740,1682,Dice{2299});
 auto block=[&](float x,float y,float z,float w,float h,float l,U mat){
   m.box(v(x,1682+y,-2740+z),v(w,h,l),mat);
 };
 block(44.66f,-.26f,0,.24f,.43f,46,INK);
 block(44.47f,.034f,0,.191f,.422f,46.21f,BASALT);
 block(44.369f,.212f,0,.128f,.089f,46.27f,BRONZE);
 block(44.339f,-.178f,0,.07f,.055f,46.29f,WEATHERED);
 for(int i=0;i<4;i++){
   float x=45.4f+i*.361f;
   m.tube(v(x,1681.548f,-2763),v(x,1681.548f,-2717),.125f,.125f,i%2?BRONZE:INK,12);
   for(float dz:{-23.f,23.f}){
     V a=v(x,1681.548f,-2740+dz);
     m.tube(a,a+X*11,.129f,.129f,WEATHERED,12);
   }
 }
 block(44.79f,.358f,0,.12f,.081f,46,BRASS);
 for(int j=0;j<4;j++)block(44.8f,.55f+.256f*j,0,.019f,.019f,46,ALLOY);
 for(int j=-11;j<=11;j++){
   float z=2.f*j;
   m.seed=rnd(j+318)*.24f+.04f;
   block(44.327f,.013f,z,.109f,.216f,1.891f,INK);
   block(44.26f,.032f,z,.038f,.084f,1.57f,STRIPLIGHT);
   for(int q:{-1,1}){
     block(44.264f,.065f,z+q*.906f,.151f,.313f,.093f,BRONZE);
     block(44.194f,.119f,z+q*.906f,.061f,.081f,.066f,INK);
     block(44.357f,-.48f,z+q*.52f,.324f,.81f,.172f,WEATHERED);
     block(44.401f,-.826f,z+q*.52f,.33f,.123f,.354f,BRONZE);
   }
   block(45.824f,-.631f,z,2.273f,.134f,.175f,WEATHERED);
   block(48.34f,-.368f,z,2.51f,.21f,1.687f,LOUVRE);
   if(j%3==0)block(48.14f,-.498f,z,1.03f,.105f,.243f,STRIPLIGHT);
   block(44.8f,.46f,z,.128f,.36f,.134f,INK);
   block(44.81f,1.53f,z,.115f,.096f,.121f,LOUVRE);
   block(45.33f,.278f,z,.094f,.008f,1.93f,j%4?BRASS:WARM);
   block(45.07f,.279f,z,.014f,.009f,2,INK);
   for(int k=0;k<4;k++){
     block(45.015f+.069f*k,.277f,z,.044f,.01f,.82f,ALLOY);
     block(44.493f,-.22f,z+.31f*k,.051f,.24f,.21f,ALLOY);
   }
   for(int k=0;k<5;k++){
     m.seed=.16f+.28f*rnd((j+11)*5+k);
     block(46.09f+1.411f*k,.279f,z,1.402f,.012f,1.983f,ALLOY);
   }
 }
 for(int j=0;j<8;j++){
   float z=-17.5f+j*5;
   m.seed=rnd(j+18);
   block(52.55f,2.7f,z,.39f,5.4f,5,INK);
   block(51.96f,2.25f,z,.12f,3.8f,4.63f,j%3?GLASS:ALLOY);
   block(51.91f,2.37f,z,.11f,1.64f,3.93f,GLASS);
   block(51.85f,3.38f,z,.13f,.069f,4.31f,j%3?WARM:ICE);
   block(50.72f,4.72f,z,3.8f,.21f,4.98f,ALLOY);
   block(50.63f,4.854f,z,3.51f,.122f,4.81f,WEATHERED);
   block(50.02f,4.943f,z,1.32f,.11f,3.38f,LOUVRE);
   block(49.12f,4.967f,z,.192f,.221f,4.927f,BRONZE);
   block(51.96f,4.994f,z,.299f,.253f,4.993f,INK);
   for(int k=-3;k<=3;k++)
     block(49.968f,5.012f,z+k*.477f,1.292f,.081f,.044f,BRONZE);
   block(48.841f,4.549f,z,.31f,.082f,3.68f,LOUVRE);
   block(48.818f,4.493f,z,.222f,.04f,2.79f,STRIPLIGHT);
   for(int k:{-1,1}){
     block(49.27f,4.055f,z+k*1.874f,.713f,.612f,.523f,WEATHERED);
     block(48.911f,4.076f,z+k*1.874f,.053f,.278f,.246f,GRATING);
     block(48.89f,3.832f,z+k*1.874f,.092f,.064f,.441f,BRONZE);
   }
   block(48.73f,4.71f,z,.19f,.32f,4.96f,INK);
   block(48.64f,4.68f,z,.037f,.047f,4.59f,WARM);
   block(49.42f,2.42f,z-2.25f,.37f,4.44f,.42f,BRASS);
   block(49.21f,2.5f,z-2.25f,.091f,4.14f,.23f,INK);
   block(49.15f,3.48f,z-2.25f,.035f,.97f,.073f,WARM);
   for(int j=0;j<4;j++)block(49.16f,1.741f+.169f*j,z-2.25f,.085f,.046f,.224f,BRONZE);
   if(j%3!=1){
     block(49.48f,.64f,z,.27f,.73f,4.51f,INK);
     block(49.48f,1.03f,z,.37f,.087f,4.51f,BRASS);
     m.panel(v(49.48f,1684.82f,z-2740),Y*1.76f,Z*2.25f,PANE);
     for(int k=-1;k<=1;k++)block(49.48f,2.78f,z+k*1.14f,.093f,3.49f,.065f,ALLOY);
     departures::shop(m,j,-2740+z);
   }else departures::entrance(m,-2740+z,j==4);
 }
 departures::waiting(m);
}
void arcade(Mesh& m,float z,int side,Dice d){
 V s=X*float(side),p=s*54+Z*z;
 m.seed=d();U hue=d()>.6f?RED:d()>.5f?NEON:ICE;
 m.box(p+s*2+Y*20,v(8,40,23.9f),INK);
 float length=5+14*d(),height=2+d()*4;
 m.box(p-s*2+Y*5,v(.5f,8,21),GLASS);
 m.box(p-s*2.35f+Y*(8-height*.4f),v(.5f,height,length),MARKET);
 m.box(p-s*2.44f+Y*2.9f,v(.6f,2.8f,13),INK);
 for(int j=0;j<7;j++){
   V q=p-s*3+Y*1.1f+Z*float(2*j-6);
   m.box(q,v(2,2,1.93f),ALLOY);
   m.box(q+Y*1.2f,v(1.72f,.33f,1.01f),j%2?BRASS:INK);
   m.box(q+Y*3.14f,v(.15f,.12f,1.83f),WARM);
 }
 m.box(p-s*4+Y*10,v(12,1,23),ALLOY);
 m.box(p-s*10+Y*10,v(.2f,.25f,22),hue);
 if(d()>.46f){
  V sign=p-s*7+Y*(15+6*d())+Z*(7-d()*13);
  m.box(sign,v(1,6+d()*9,2+d()*3),MARKET);
  m.beam(sign,sign+s*10,.41f,INK);
 }
 if(d()<.37f){
   for(int k=0;k<4;k++){
    V pipe=p-s*(4+1.94f*k)+Z*8;
    m.drum(pipe,38,1.03f,1.03f,k==1?BRASS:ALLOY,12);
    for(int j=0;j<6;j++)m.drum(pipe+Y*(j*6.f),.66f,1.27f,1.27f,INK);
   }
 }
 m.box(p-s*7+Y*1.1f,v(1.3f,2.2f,16),BRASS);
 for(int i=-4;i<=4;i++){
   V a=p-s*7+Y*(4.4f+3*d())+Z*(i*2.35f);
   if(d()>.41f){m.beam(a,a+Y*6,.05f,ALLOY);m.drum(a,.72f,.34f,.41f,i%2?WARM:hue,8);}
   if(d()>.26f)person(m,p-s*(5+d()*5)+Z*(i*2.3f+d()),1.6f+.28f*d(),d()*.23f);
 }
 for(int i=0;i<6;i++)m.box(p-s*5+Y*1.6f+Z*float(i-4),v(1,3,1),ALLOY);
}
#include "skyways.h"
#include "departures.h"
#include "parapets.h"
#include "canyon.h"
