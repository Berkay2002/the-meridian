#pragma once
#include "architecture.h"
#include "checkpoint.h"

namespace underworld {
constexpr float motorGlow=.369f,fanSpeed=2.6f;

struct Shaft : Checkpoint {
 void girder(V a,V b,float w,float h){
   V d=unit(b-a),across=cross(Y,d),u=across*(w*.5f),y=Y*(h*.5f),z=(b-a)*.5f;
   V o=a+z;
   auto section=[&](V c,V half,V rise){
     m.panel(c+half,rise,z,FREIGHT_JOIST);m.panel(c-half,z,rise,FREIGHT_JOIST);
     m.panel(c+rise,z,half,FREIGHT_JOIST);m.panel(c-rise,half,z,FREIGHT_JOIST);
     m.panel(c+z,half,rise,FREIGHT_JOIST);m.panel(c-z,rise,half,FREIGHT_JOIST);
   };
   section(o,u*.243f,y);
   for(int s:{-1,1})section(o+y*(.93f*s),u,y*.073f);
   int braces=2+int(len(b-a)/2.37f);
   for(int k=1;k<braces;k++){
     V p=mix(a,b,float(k)/braces);
     m.beam(p-y*.89f,p+y*.89f,.24f*w,FREIGHT_GATE);
     for(int s:{-1,1})m.beam(p+u*(s*.63f)-y*.89f,p+u*(s*.63f)+y*.89f,.109f*w,FREIGHT_JOIST);
   }
 }
 void landing(V a,int tier){
   m.seed=rnd(tier+18725);
   box(a-X*6.4f,11.67f,.832f,21.94f,FREIGHT_WALL);
   box(a-X*.94f,.74f,.829f,21.95f,FREIGHT_JOIST);
   box(a+v(-6.2f,7.196f,0),11.03f,.74f,21.82f,FREIGHT_WALL);
   box(a+v(-5.69f,3.8f,0),2.1f,6.8f,21.88f,FREIGHT_GATE);
   for(int i=0;i<4;i++){
     V p=a+v(-4.46f,3.571f,i*5.13f-7.736f);
     box(p,.386f,5.98f,4.76f,FREIGHT_JOIST);
     box(p+X*.215f,.141f,5.36f,4.23f,i==tier%4?SHUTTER:BOILER_GLASS);
     for(int k=-1;k<=1;k++)box(p+v(.326f,0,1.12f*k),.164f,5.72f,.107f,FREIGHT_JOIST);
     box(p+v(.38f,1.12f,0),.193f,.192f,4.76f,FREIGHT_WALL);
     box(p+v(2.31f,2.4f,0),.39f,1.53f,.296f,FREIGHT_JOIST);
     if(i==tier%4||i==2){
       V light=p+v(2.316f,1.45f,0);
       box(light+Y*.24f,1.07f,.377f,1.03f,FREIGHT_JOIST);
       lamp(light,v(.86f,.17f,.83f),tier==0?.34f:.159f);
     }
   }
   for(float h:{.84f,1.58f})pipe(a+v(-.78f,h,-10.65f),a+v(-.78f,h,10.65f),.048f,PATROL_ALLOY);
   for(int i=-5;i<=5;i++){
     V p=a+v(-.78f,.298f,i*2.13f);
     pipe(p,p+Y*1.287f,.067f,FREIGHT_JOIST);
   }
   for(float z:{-10.62f,10.62f}){
     V base=a+Z*z;
     box(base+v(-1.43f,3.73f,0),1.01f,7.36f,.714f,FREIGHT_GATE);
     m.beam(base+v(-4.61f,3.47f,0),base+v(-1.43f,7.039f,0),.36f,FREIGHT_JOIST);
   }
   for(int i=0;i<5;i++){
     V p=a+v(-1.71f-.51f*rnd(i+72),.416f,i*3.939f-6.519f+1.371f*rnd(i+tier*31));
     person(m,p,1.612f+.235f*rnd(i+tier),.045f,.8f+.92f*rnd(i+174),4611+i+79*tier);
   }
 }
 void collar(int i){
   float y=collarHeight(i);
   m.seed=.26f+.62f*rnd(24313+i);
   bool landingBay=i==0||i==3||i==8;
   if(landingBay)landing(v(shaftLeft,y,-114.14f),i);
   for(float x:{shaftLeft,shaftRight}){
     float sign=x==shaftLeft?1.f:-1.f;
     float start=y>345?shaftNear+6:shaftNear;
     girder(v(x,y,start),v(x,y,shaftEnd),1.19f,landingBay?2.16f:1.55f);
     for(float z:{start,-126.f,shaftEnd}){
       V q=v(x,y,z);
       box(q,1.72f,2.53f,1.81f,FREIGHT_GATE);
       box(q+X*(.864f*sign),.205f,1.923f,1.419f,FREIGHT_JOIST);
       for(int s:{-1,1})for(int j:{-1,1}){
         V p=q+v(sign*.963f,.726f*s,.473f*j);
         pipe(p,p+X*(.139f*sign),.108f,PATROL_ALLOY,7);
       }
       if(sign>0){
         girder(q-X*40.8f,q,1.42f,2.13f);
         m.beam(q-X*7,q-v(40,12,0),1.22f,FREIGHT_JOIST);
       }
     }
   }
   if(y<345)girder(v(shaftLeft,y,shaftNear),v(shaftRight,y,shaftNear),1.31f,2.03f);
   if(landingBay||i==5||i==11)girder(v(shaftLeft,y,shaftEnd),v(shaftRight,y,shaftEnd),1.274f,i==5?1.14f:2.06f);
   for(int s:{-1,1}){
     V corner=v(s<0?shaftLeft:shaftRight,y,shaftEnd);
     for(int k:{-1,1}){
       if(i==0&&k<0)continue;
       V p=corner+Y*(4.4f*k),q=corner-X*(s*((landingBay||i==5||i==11)?4.2f:1.03f));
       m.beam(p,q,.512f,FREIGHT_JOIST);
     }
   }
 }
 void guideRuns(){
   struct Run{float x,z,r,seed;U mat;};
   constexpr Run runs[]={{-.487f,-1.701f,.079f,.63f,PATROL_ALLOY},{-.451f,-1.883f,.053f,.31f,FREIGHT_YELLOW},
           {-.461f,-2.013f,.067f,.17f,ENAMEL},{-.443f,-2.157f,.049f,.7f,PATROL_ALLOY},{-.419f,-2.471f,.057f,.83f,ENAMEL},
           {-.349f,-2.707f,.103f,.23f,ENAMEL},{-.127f,-2.741f,.071f,.55f,PATROL_ALLOY},{.077f,-2.733f,.059f,.4f,FREIGHT_YELLOW}};
   const float h=shaftHigh-shaftLow,middle=.5f*(shaftHigh+shaftLow);
   for(const Run& a:runs){
     V bottom=v(shaftRight+a.x,shaftLow,shaftEnd+a.z);
     m.seed=a.seed;
     pipe(bottom,bottom+Y*h,a.r,a.mat,9);
   }
   m.seed=.41f;
   for(int s:{-1,1})box(guideLight(middle)+v(.007f,0,s*.187f),.159f,h,.047f,BRONZE);
   box(v(shaftRight-.77f,middle,shaftEnd-.887f),.081f,h,.057f,PATROL_ALLOY);
   m.seed=.62f;
   for(int j=0;j<rings;j++)for(float up:{-7.4f,7.3f}){
     float y=collarHeight(j)+up;
     if(y<shaftLow||y>shaftHigh)continue;
     box(v(shaftRight-.443f,y,shaftEnd-2.077f),.271f,.53f,.947f,FREIGHT_JOIST);
     box(v(shaftRight-.143f,y,shaftEnd-2.721f),.631f,.53f,.277f,FREIGHT_JOIST);
   }
 }
 void trunk(){
   for(float x:{shaftLeft,shaftRight}){
     for(float z:{shaftNear,-126.f,shaftEnd}){
       float top=z==shaftNear?345:shaftHigh;
       V centre=v(x,.5f*(top+shaftLow),z);
       float h=top-shaftLow;
       box(centre,1.18f,h,1.13f,FREIGHT_WALL);
       for(int k:{-1,1}){
         box(centre+Z*(.618f*k),1.446f,h,.143f,FREIGHT_JOIST);
         pipe(centre+v(.582f,-h*.5f,k*.394f),centre+v(.582f,h*.5f,k*.394f),.137f,PATROL_ALLOY);
       }
     }
   }
   for(float x:{shaftLeft,shaftRight}){
     box(v(x,364.5f,-144.f),1.18f,71.f,1.13f,FREIGHT_JOIST);
   }
   for(int frame=0;frame<rings;frame++)collar(frame);
   for(int k=0;k<8;k++){
     V bottom=v(shaftLeft-1.37f-.119f*sinf(k),shaftLow,-147.81f+2.331f*k);
     V top=bottom+Y*(shaftHigh-shaftLow);
     float r=.216f+.66f*rnd(k+1376);
     pipe(bottom,top,r,k==1||k==5?BRONZE:FREIGHT_GATE,14);
     for(int j=0;j<rings;j++){
       V a=bottom+Y*(1.46f+spacing*j);
       pipe(a,a+Y*.559f,1.26f*r,FREIGHT_JOIST);
       pipe(a+Y*.225f,a+Y*.348f,r*1.34f,PATROL_ALLOY);
     }
     if(k==0){
       m.beam(bottom, v(shaftLeft,shaftLow,-125.34f),.714f,FREIGHT_JOIST);
       m.beam(top, v(shaftLeft,shaftHigh,-125.34f),.793f,FREIGHT_JOIST);
     }
     if(k%2==0){
       pipe(top,top+Y*2.137f,r,FREIGHT_GATE);
       pipe(top+Y*2.137f,top+v(-39,2.137f,0),r,FREIGHT_GATE);
     }
   }
   for(int j=0;j<2;j++){
     V bottom=v(shaftRight-.41f*j,shaftLow,j?shaftEnd-1.18f:shaftEnd-2.27f);
     float h=shaftHigh-shaftLow;
     box(bottom+Y*(h*.5f),.66f,h,.68f,FREIGHT_JOIST);
     if(j)lamp(guideLight(bottom.y+h*.5f),v(.173f,h,.29f),.341f);
     else pipe(bottom,bottom+Y*h,.391f,BRONZE,14);
   }
   guideRuns();
   for(int j=0;j<rings;j++){
     V p=v(shaftRight,collarHeight(j),shaftEnd-1.46f);
     box(p,.536f,.71f,2.964f,FREIGHT_GATE);
     if(j==rings-1)continue;
     girder(v(shaftLeft-1.37f,p.y+1.47f,shaftNear),v(shaftLeft-1.37f,p.y+1.47f,-126),.81f,.82f);
     if(j>=9)continue;
     V a=v(shaftLeft-1.54f,p.y,-125),b=v(shaftLeft-1.54f,p.y+spacing,shaftNear);
     m.beam(a,b,1.171f,FREIGHT_JOIST);
   }
 }
 void hoistSignals(V p){
   float saved=m.seed;
   for(int side:{-1,1}){
     V base=p+v(0,4.611f,3.713f*side);
     box(base,5.755f,.168f,.561f,FREIGHT_JOIST);
     for(int k=-2;k<=2;k++){
       V slot=base+v(k*1.059f,.134f,0);
       box(slot,1.01f,.125f,.502f,FREIGHT_GATE);
       if(k==-1)continue;
       lamp(slot+Y*.114f,v(.852f,.132f,.393f),approachLens);
       lamp(slot+Z*(.267f*side),v(.852f,.111f,.064f),approachLens);
     }
     V rail=p+v(side*3.449f,4.713f,0);
     box(rail,.68f,.36f,6.258f,FREIGHT_GATE);
     for(int s:{-1,1}){
       V unit=rail+Z*(s*1.53f);
       box(unit+Y*.169f,.571f,.251f,2.84f,PATROL_RUBBER);
       lamp(unit+Y*.327f,v(.421f,.119f,2.634f),clearanceLamp);
       for(int j:{-1,0,1}){
         V guard=unit+Z*(j*.981f);
         box(guard+Y*.396f,.586f,.071f,.054f,PATROL_ALLOY);
         for(int k:{-1,1})box(guard+v(k*.266f,.284f,0),.054f,.233f,.053f,FREIGHT_JOIST);
       }
       V lens=p+v(3.43f*side,4.642f,s*3.35f);
       m.drum(lens+Y*.269f,.119f,.365f,.336f,PATROL_RUBBER,16);
       m.seed=warningGlass;
       m.drum(lens+Y*.371f,.381f,.294f,.241f,FREIGHT_LIGHT,16);
       m.seed=saved;
       m.drum(lens+Y*.745f,.047f,.243f,.214f,PATROL_ALLOY,16);
       for(int i=0;i<4;i++){
         float a=i*PI*.5f;
         V d=v(cosf(a),0,sinf(a));
         pipe(lens+Y*.332f+d*.342f,lens+Y*.772f+d*.221f,.024f,FREIGHT_JOIST,6);
       }
     }
   }
 }
 void loadingBay(V p){
   box(p,.924f,9.17f,9.716f,FREIGHT_GATE);
   for(int j=-7;j<=7;j++){
     V slat=p+v(-.47f,j*.546f,0);
     box(slat,.156f,.461f,8.739f,j%5==1?FREIGHT_WALL:FREIGHT_JOIST);
     if(j==3||j==4){
       for(int i=-2;i<=2;i++){
         V glass=slat+v(-.083f,.017f,1.692f*i);
         lamp(glass,v(.038f,.297f,1.372f),warehouseLens);
       }
     }
   }
   for(int s:{-1,1}){
     V track=p+v(-.522f,0,4.627f*s);
     box(track,.626f,9.579f,.491f,FREIGHT_WALL);
     box(track-X*.317f,.071f,8.644f,.233f,PATROL_RUBBER);
     for(int i=0;i<5;i++)box(track+v(-.379f,-3.471f+i*.481f,0),.082f,.275f,.373f,FREIGHT_YELLOW);
   }
 }
 void guides(){
   V low=v(0,shaftLow,carZ),top=v(0,railTop,carZ);
   for(int s:{-1,1}){
     V rail=X*(s*4.6f),centre=rail+(low+top)*.5f;
     box(centre,.542f,railTop-shaftLow,.72f,FREIGHT_JOIST);
     for(int q:{-1,1}){
       pipe(low+rail+Z*(q*.321f),top+rail+Z*(q*.321f),.142f,PATROL_ALLOY,12);
       pipe(low+rail+v(s*.471f,0,q*1.217f),top+rail+v(s*.471f,0,q*1.217f),.088f,FREIGHT_JOIST);
     }
     for(int i=0;i<17;i++){
       V base=low+rail+Y*(i*spacing);
       box(base+X*(s*.389f),.29f,1.28f,2.944f,FREIGHT_GATE);
       if(s<0&&base.y<shaftHigh)box(base-X*.904f,1.31f,.762f,1.52f,FREIGHT_JOIST);
       if(s>0){
         girder(base+X*.392f,base+X*63,1.272f,2.52f);
         m.beam(base+X*9,base+v(63,15,0),1.473f,FREIGHT_JOIST);
         if(i%4==0||i==11){
           box(base+X*18+Y*.403f,32.194f,.966f,12.7f,FREIGHT_WALL);
           box(base+X*24+Y*6.276f,22.641f,11.49f,12.6f,SHUTTER);
           loadingBay(base+X*12.453f+Y*5.91f);
           for(int j:{-1,1})box(base+v(8.27f,2.06f,6.12f*j),12.644f,2.32f,.26f,FREIGHT_YELLOW);
         }
       }
     }
   }
   for(float h:{shaftLow,railTop}){
     V p=v(0,h,carZ);
     girder(p-X*5.1f,p+X*5.1f,2.3f,1.92f);
     girder(p+X*5.1f,p+X*66,2.72f,2.81f);
     box(p+Y*1.47f,11.783f,2.17f,9.76f,FREIGHT_GATE);
     for(int s:{-1,1}){
       box(p+v(s*3.172f,2.735f,0),2.74f,.686f,8.81f,FREIGHT_JOIST);
       for(int j=0;j<4;j++){
         V a=p+v(s*3.171f,3.98f,j*1.844f-2.773f);
         pipe(a-Z*.49f,a+Z*.49f,1.142f,FREIGHT_WALL,18);
         pipe(a-Z*.54f,a+Z*.54f,.643f,BRONZE,16);
       }
     }
   }
 }
 void winchCover(V p,float t){
   float saved=m.seed;
   for(int s:{-1,1}){
     V base=p+v(0,4.758f,1.96f*s);
     box(base,4.2f,.37f,2.13f,FREIGHT_JOIST);
     for(int j:{-1,1}){
       V unit=base+X*(j*1.028f);
       m.drum(unit+Y*.164f,.28f,.858f,.852f,PATROL_RUBBER,18);
       m.drum(unit+Y*.44f,.083f,.841f,.844f,BRONZE,18);
       m.seed=j==s?motorGlow:warehouseLens;
       m.drum(unit+Y*.512f,.039f,.736f,.733f,FREIGHT_LIGHT,18);
       m.seed=saved;
       for(int k=0;k<11;k++){
         float a=k*2*PI/11+j*s*fanSpeed*t;
         V root=unit+Y*.564f,along=v(sinf(a),0,cosf(a)),across=cross(Y,along);
         m.beam(root+along*.084f,root+along*.684f+across*.146f,.136f,FREIGHT_GATE);
       }
       m.drum(unit+Y*.558f,.123f,.177f,.141f,PATROL_ALLOY,9);
       V contact=base+v(3.43f*j,-.116f,1.39f*s);
       box(contact,.87f,.522f,.77f,FREIGHT_YELLOW);
       m.drum(contact+Y*.262f,.087f,.257f,.241f,FREIGHT_JOIST);
     }
   }
   for(int j=-2;j<=2;j++){
     V a=p+v(-2.082f,4.983f,j*.259f);
     pipe(a,a+X*4.169f,.102f,j%2==0?BRONZE:FREIGHT_GATE);
     for(int s:{-1,1}){
       V end=a+X*(s>0?4.169f:0);
       pipe(end,end-Y*.467f,.104f,PATROL_ALLOY);
     }
   }
 }
 void ventStack(V p,float size){
   box(p+Y*(1.31f*size),4.8f*size,2.62f*size,6.712f*size,FREIGHT_JOIST);
   box(p+Y*(1.457f*size),5.31f*size,2.087f*size,6.98f*size,FREIGHT_GATE);
   for(int s:{-1,1}){
     for(int j=0;j<7;j++){
       V a=p+v(2.678f*s,.68f+.249f*j,0)*size;
       box(a,.142f*size,.118f*size,6.64f*size,FREIGHT_JOIST);
     }
     V q=p+v(0,2.58f,1.66f*s)*size;
     m.drum(q,.26f*size,1.593f*size,1.47f*size,FREIGHT_WALL,24);
     m.drum(q+Y*(.249f*size),.061f*size,1.34f*size,1.33f*size,INK,24);
     for(int j=-4;j<=4;j++){
       float dz=.291f*j,dx=sqrtf(1.967f-dz*dz);
       box(q+v(0,.348f,dz)*size,2*dx*size,.109f*size,.116f*size,FREIGHT_JOIST);
     }
     box(q+Y*(.414f*size),.213f*size,.197f*size,3.126f*size,FREIGHT_GATE);
   }
 }
 void switchhouse(V base){
   V o=base+v(9,1.62f,51.57f);
   box(o+Y*2.087f,45.581f,4.23f,7.88f,FREIGHT_WALL);
   box(o+v(0,2.64f,-3.95f),45.24f,2.139f,.248f,FREIGHT_JOIST);
   for(int j=-7;j<=7;j++){
     V a=o+v(j*2.936f,2.652f,-4.13f);
     box(a,2.68f,1.721f,.136f,j<-4||j>2?SHUTTER:BOILER_GLASS);
     for(int s:{-1,1})box(a+v(s*1.374f,0,-.116f),.117f,1.906f,.312f,FREIGHT_GATE);
     if(j%5==1||j==-4)box(a+v(.11f,-1.301f,-.2f),1.966f,.344f,.744f,FREIGHT_YELLOW);
     m.beam(a+v(1.416f,1.371f,-1.28f),a+v(1.416f,-.654f,.22f),.197f,FREIGHT_JOIST);
   }
   V eave=o+v(0,4.36f,-.717f);
   box(eave,47.763f,.422f,9.738f,FREIGHT_GATE);
   for(int j=-12;j<=12;j++)box(eave+X*(1.92f*j),.217f,.621f,9.87f,FREIGHT_JOIST);
   for(int k=-3;k<=3;k++){
     V head=eave+v(5.71f*k,-.437f,-4.483f);
     box(head,4.627f,.462f,.372f,FREIGHT_JOIST);
     lamp(head-Y*.245f,v(k==2?1.833f:4.08f,.116f,.212f),k==-3?.318f:.158f);
   }
   for(int i=0;i<3;i++)ventStack(eave+v(-19.86f+5.88f*i,.177f,-.693f),.871f);
   for(int i=0;i<5;i++){
     V a=eave+v(-7.23f,.564f,.847f+i*.761f);
     pipe(a,a+X*50,.258f,i==0?BRONZE:FREIGHT_JOIST);
     for(int j=0;j<6;j++){
       V b=a+X*(1.33f+j*5.49f);
       pipe(b,b+X*.638f,.316f,FREIGHT_GATE);
     }
   }
   for(int i=0;i<8;i++){
     V a=base+v(-38.f,1.6f,-35+9.318f*i);
     if(i!=5)ventStack(a,.75f+.564f*rnd(i+357));
   }
   for(int i=0;i<4;i++){
     V a=base+v(-52.f-i*1.696f,2.38f,54);
     pipe(a,a-Z*109,.47f+.06f*i,i==3?BRONZE:FREIGHT_GATE,14);
     for(int j=0;j<12;j++){
       V p=a-Z*(9.f*j+4.41f);
       box(p-Y*.457f,1.657f,1.278f,.843f,FREIGHT_JOIST);
       pipe(p,p+Z*.391f,.777f,FREIGHT_GATE,12);
     }
   }
   for(int i=0;i<3;i++){
     V a=base+v(36.f+i*2.211f,2.71f,34);
     pipe(a,a-Z*83,.743f,i?FREIGHT_JOIST:BRONZE,16);
     for(int j=0;j<9;j++){
       V p=a-Z*(9.361f*j+5.47f);
       box(p-Y*.564f,2.378f,1.536f,1.11f,FREIGHT_WALL);
       pipe(p,p+Z*.834f,.994f,FREIGHT_GATE);
     }
     pipe(a,a+v(6.84f,4.704f,0),.742f,FREIGHT_JOIST);
     pipe(a+v(6.84f,4.704f,0),a+v(23,4.704f,0),.742f,FREIGHT_JOIST);
   }
   for(int i=0;i<3;i++){
     V a=base+v(51,1.59f,30-8.f*i);
     box(a+Y*2.496f,9.84f,5.02f,7.71f,FREIGHT_GATE);
     box(a+Y*5.31f,11.081f,.693f,8.f,FREIGHT_JOIST);
     ventStack(a+v(1.724f,5.627f,-.196f),.744f);
   }
 }
 void trafficDeck(){
   V centre=throat();
   switchhouse(centre);
   auto point=[&](int i,float x,float z,float y,bool outer=false){
     float a=PI*i/32;
     float dx=sinf(a),dz=cosf(a);
     float reach=outer?1/fmaxf(fabsf(dx),fabsf(dz)):1;
     return centre+v(x*dx*reach,y,z*dz*reach);
   };
   for(int k=0;k<64;k++){
     m.seed=.14f+.74f*rnd(k+51913);
     auto section=[&](int j,int i){
       switch(j){
        case 0:return point(i,64,56,1.6f,true);
        case 1:return point(i,30,44,1.6f);
        case 2:return point(i,26,40,1.14f);
        case 3:return point(i,24,38,0);
        case 4:return point(i,24,38,-3.3f);
        case 5:return point(i,25.9f,40,-4.73f);
        case 6:return point(i,30,44,-4.73f);
        default:return point(i,64,56,-4.73f,true);
       }
     };
     constexpr U materials[]={FREIGHT_WALL,FREIGHT_GATE,FREIGHT_YELLOW,FREIGHT_JOIST,FREIGHT_GATE,FREIGHT_WALL,FREIGHT_JOIST};
     for(int j=0;j<7;j++){
       m.quad(section(j,k),section(j,k+1),section(j+1,k+1),section(j+1,k),j==2&&k%16>2?FREIGHT_JOIST:materials[j]);
     }
     m.quad(section(0,k),section(7,k),section(7,k+1),section(0,k+1),FREIGHT_WALL);
     m.beam(section(1,k),section(0,k),.343f,FREIGHT_JOIST);
     m.beam(section(4,k),section(3,k),.501f,FREIGHT_GATE);
     m.beam(section(5,k),section(7,k),.607f,FREIGHT_GATE);
     if(k%8<3){
       m.beam(point(k,23.89f,37.89f,-1.27f),point(k+1,23.89f,37.89f,-1.27f),.274f,FREIGHT_YELLOW);
     }
     for(int j=0;j<3;j++){
       V a=point(k,27.36f+1.287f*j,41.36f+1.287f*j,1.62f);
       V b=point(k+1,27.36f+1.287f*j,41.36f+1.287f*j,1.62f);
       pipe(a,b,.296f,j==0?BRONZE:FREIGHT_JOIST);
     }
     V inner=point(k,30.77f,44.77f,1.68f);
     V next=point(k+1,30.77f,44.77f,1.68f);
     pipe(inner,inner+Y*1.25f,.074f,FREIGHT_GATE);
     for(float y:{.65f,1.23f})pipe(inner+Y*y,next+Y*y,.067f,PATROL_ALLOY);
     if(k%4==0){
       V boxBase=point(k,32.734f,47.274f,1.576f);
       box(boxBase+Y*1.147f,2.84f,2.312f,2.63f,FREIGHT_GATE);
       box(boxBase+Y*2.35f,3.124f,.392f,2.916f,FREIGHT_JOIST);
       for(int s:{-1,1}){
         V p=boxBase+Z*(.675f*s)+Y*2.571f;
         box(p,2.314f,.16f,.66f,FREIGHT_GATE);
         if(k%16==0||k==36)lamp(p+Y*.116f,v(1.91f,.131f,.29f),k==0?.152f:.823f);
       }
       m.beam(boxBase,point(k,26,40,1.16f),.643f,FREIGHT_GATE);
     }
   }
   for(int s:{-1,1}){
     V foot=v(s*42.1f,735,-162);
     m.beam(foot+X*(s*14.f),foot+v(-s*19.f,57.4f,0),3.619f,FREIGHT_WALL);
     girder(foot+v(-s*23.f,55.81f,0),foot+v(s*22.f,55.81f,0),4.291f,4.126f);
     girder(v(s*52.8f,790.6f,-211),v(s*66.f,790.6f,-211),6.11f,5.183f);
   }
 }
 void cage(float t){
   V p=freightCar(t);
   auto at=[&](float x,float y,float z){return p+v(x,y,z);};
   m.seed=.59f;
   winchCover(p,t);
   hoistSignals(p);
   for(int s:{-1,1}){
     box(at(0,s*4.217f,0),7.93f,.657f,7.93f,FREIGHT_GATE);
     box(at(0,s*4.68f,0),6.951f,.301f,6.951f,FREIGHT_JOIST);
     if(s<0)for(int i=0;i<6;i++)box(at(0,s*4.908f,i*1.169f-2.92f),7.1f,.143f,.37f,FREIGHT_GATE);
     box(at(s*3.751f,0,0),.392f,8.17f,.623f,FREIGHT_JOIST);
     for(int k:{-1,1}){
       V column=at(s*3.764f,0,k*3.754f);
       box(column,.457f,8.43f,.448f,FREIGHT_YELLOW);
       box(column-X*(s*.221f),.247f,7.827f,.631f,FREIGHT_JOIST);
       for(float y:{-3.291f,3.287f}){
         V corner=column+Y*y;
         box(corner,.503f,.582f,.513f,FREIGHT_JOIST);
         box(corner-Z*(k*3.768f),.578f,.63f,1.27f,FREIGHT_GATE);
         V roller=at(s*4.016f,y,k*.397f);
         pipe(roller-Z*.122f,roller+Z*.122f,.269f,PATROL_RUBBER,16);
         pipe(roller-Z*.184f,roller+Z*.184f,.151f,PATROL_ALLOY);
       }
       V socket=at(s*2.761f,4.71f,k*2.517f);
       m.drum(socket,.269f,.259f,.152f,FREIGHT_YELLOW,12);
       V end=v(socket.x,railTop,socket.z);
       pipe(socket,end,.061f,FREIGHT_JOIST);
       pipe(socket+X*.19f,end+X*.19f,.047f,PATROL_ALLOY);
     }
     for(float y:{-3.11f,-.79f,1.437f,3.61f}){
       box(at(s*3.751f,y,0),.161f,.123f,7.44f,FREIGHT_JOIST);
       box(at(0,y,s*3.751f),7.44f,.13f,.161f,FREIGHT_JOIST);
     }
     for(int j=-7;j<=7;j++){
       box(at(s*3.749f,-2.262f,.467f*j),.063f,3.267f,.048f,FREIGHT_GATE);
       box(at(.467f*j,-2.262f,s*3.749f),.048f,3.267f,.063f,FREIGHT_GATE);
     }
     for(int j:{-1,1}){
       m.beam(at(s*3.7f,-3.824f,0),at(s*3.7f,-.642f,j*3.59f),.175f,FREIGHT_YELLOW);
       m.beam(at(0,-3.854f,s*3.654f),at(j*3.593f,-.642f,s*3.654f),.171f,FREIGHT_YELLOW);
     }
     for(int j=0;j<3;j++){
       V drum=at(s*1.914f,-3.886f,j*2.004f-2.06f);
       m.drum(drum,2.828f,.788f,.826f,FREIGHT_GATE,14);
       m.drum(drum+Y*2.823f,.371f,.824f,.334f,FREIGHT_YELLOW,14);
       for(float h:{.192f,1.653f,2.562f})m.drum(drum+Y*h,.15f,.887f,.887f,FREIGHT_JOIST,14);
       m.drum(drum+Y*3.169f,.412f,.21f,.19f,BRONZE);
     }
     box(at(s*3.624f,.429f,0),.509f,2.623f,7.21f,FREIGHT_GATE);
     for(int j:{-1,1})box(at(s*3.699f,.421f,j*1.72f),.535f,2.217f,3.061f,LOUVRE);
     box(at(s*3.612f,1.634f,0),.65f,.253f,7.29f,FREIGHT_YELLOW);
     box(at(s*3.612f,3.46f,0),.65f,.394f,7.29f,FREIGHT_JOIST);
     lamp(at(s*3.773f,3.21f,0),v(.268f,.139f,6.01f),.352f);
     lamp(at(0,3.26f,s*3.727f),v(6.39f,.17f,.178f),.31f);
     for(int j=-3;j<=3;j++)box(at(s*3.686f,2.489f,1.007f*j),.133f,1.673f,.069f,FREIGHT_JOIST);
   }
   box(at(0,.438f,0),7.083f,2.415f,7.377f,FREIGHT_JOIST);
   box(at(0,2.51f,.114f),2.534f,1.68f,6.849f,FREIGHT_JOIST);
   for(int j:{-1,1}){
     float sign=float(j);
     V bulkhead=at(1.279f*sign,2.538f,.114f);
     for(int i=-2;i<=2;i++){
       V panel=bulkhead+Z*(1.331f*i);
       lamp(panel,v(.105f,1.643f,1.24f),.369f);
       for(int k=-2;k<=2;k++)
         box(panel+v(.072f*sign,0,.235f*k),.061f,1.68f,.046f,FREIGHT_GATE);
       box(panel+X*(.093f*sign)-Y*.417f,.076f,.068f,1.379f,FREIGHT_JOIST);
     }
   }
   for(int j=0;j<4;j++){
     V a=at(-2.163f,1.6455f,j*1.294f-2.133f);
     wardrobe::person(m,a,1.745f+.093f*rnd(j+325),-.75f-1.024f*rnd(j+133),j+1337,0,0,t,true);
   }
 }
 void structure(){
   trafficDeck();
   trunk();
   guides();
 }
};
}
