#pragma once
#include "mesh.h"
#include "interurban.h"
namespace flight {
using interurban::Frame;
struct Feeder : interurban::Vessel {
 void outlet(float x,float y,float z,float radius){
   auto ring=[&](float a,float b,float w,float h,U mat,float key){
     m.seed=key;
     skin({x+a,y,z,w,w},{x+b,y,z,h,h},mat,14,.91f);
   };
   ring(-1.61f,1.39f,1.02f*radius,1.18f*radius,HULL,.145f);
   ring(-1.77f,-1.03f,.914f*radius,.963f*radius,INK,.18f);
   ring(-1.84f,-1.69f,.733f*radius,.779f*radius,DRIVE,.71f);
   ring(-1.88f,-1.745f,.46f*radius,.551f*radius,ENGINE,.27f);
 }
 void passenger(){
   Frame car[]={{-42,1.33f,0,1.48f,3.8f},{-34,1.76f,0,3.61f,6.52f},
        {-23,1.27f,0,5.63f,7.28f},{-14,.648f,0,5.93f,8.15f},
        {13,.648f,0,5.93f,8.15f},{24,.32f,0,4.76f,7.2f},
        {32,-.291f,0,3.31f,6.4f},{41,-.719f,0,1.75f,4.35f},
        {44,-.817f,0,1.21f,3.19f}};
   shell(car,HULL,16,.701f);
   Frame lounge[]={{-29,5.21f,0,1.25f,3.92f},{-18,6.36f,0,2.77f,5.23f},
         {1,6.08f,0,2.58f,5.86f},{14,5.41f,0,1.66f,4.78f}};
   shell(lounge,WINDSCREEN,12,.73f);
   m.seed=.69f;
   skin({-22,8.46f,0,.81f,4.11f},{6,8.23f,0,.6f,4.45f},HULL,12);
   skin({14,4.3f,0,2.51f,5.98f},{37,.23f,0,1.53f,5.38f},WINDSCREEN,12);
   for(int s:{-1,1}){
     auto at=[&](float x,float y,float z){return v(x,y,z*s);};
     rib(at(9,6.37f,4.33f),at(37,1.63f,3.87f),.811f,HULL);
     rib(at(15,6.77f,0),at(36,1.89f,1.04f),.544f,OXIDE);
     m.seed=.07f;
     skin({-27,1.23f,6.73f*s,1.69f,1.23f},{-14,1.19f,7.64f*s,1.83f,1.32f},INK,10);
     skin({-14,1.19f,7.64f*s,1.83f,1.32f},{16,1.19f,7.48f*s,1.81f,1.35f},WINDSCREEN,10);
     skin({16,1.19f,7.48f*s,1.81f,1.35f},{32,.11f,5.71f*s,.98f,1.17f},INK,10);
     for(int i=-6;i<=6;i++){
       float x=i*2.31f;
       if(i==-3||i==3){
         plate(at(x,.862f,8.49f),v(2.4f,5.03f,1.14f),HULL,.18f);
         plate(at(x,.262f,9.015f),v(1.81f,3.29f,.22f),OXIDE);
         plate(at(x,1.05f,9.14f),v(.87f,.88f,.11f),WINDSCREEN);
         continue;
       }
       U glass=d()>.31f?STRIPLIGHT:WINDSCREEN;
       plate(at(x,1.45f,8.933f-.005f*x),v(1.54f,1.17f,.191f),glass,.06f+.32f*d());
     }
     rib(at(-23,3.27f,7.48f),at(18,3.42f,7.74f),.793f,HULL);
     rib(at(-21,-1.272f,7.52f),at(27,-1.47f,6.64f),.872f,OXIDE);
     for(int k=0;k<8;k++)rib(at(-19+3.46f*k,5.36f,5.59f),
         at(-21+3.46f*k,8.51f,4.29f),.462f,HULL);
     rib(at(-28,3.68f,3.74f),at(-42,10.43f,9.58f),1.284f,HULL);
     rib(at(-18,3.98f,4.48f),at(-40,9.92f,9.74f),1.921f,HULL);
     plate(at(-41,10.4f,9.63f),v(2.37f,.386f,.479f),BEACON);
     float z=10.6f*s;
     Frame pod[]={{-44,-.47f,z,2.86f,3.07f},{-39,-.61f,z,3.57f,3.62f},
        {-28,-.71f,z,3.16f,3.52f},{-21,-1.2f,z,3.62f,3.76f},
        {-11,-1.47f,z,2.73f,2.82f},{-7,-1.67f,z,1.91f,2.32f}};
     shell(pod,HULL,12);
     m.seed=.19f;
     skin(pod[1].lift(.224f),span(pod[1],pod[2],.54f).lift(.249f),OXIDE,12);
     skin(pod[2].lift(.18f),span(pod[2],pod[3],.412f).lift(.152f),INK,12);
     outlet(-44,-.47f,z,2.73f);
     for(float x:{-31.f,-17.f})
       rib(at(x+4,-.79f,5.31f),at(x,-.64f,10.11f),2.28f,INK);
     plate(at(-16,-1.49f,13.63f),v(5.89f,.491f,.26f),DRIVE);
     plate(at(39,.21f,4.55f),v(2.22f,.591f,.42f),WARM);
   }
 }
 void freighter(){
   Frame spine[]={{-42,2.1f,0,2.73f,5.62f},{-32,3.98f,0,5.63f,7.23f},
         {-21,4.17f,0,4.83f,6.37f},{-15,4.4f,0,1.9f,4.87f},
         {16,4.4f,0,1.9f,4.87f},{26,2.59f,0,5.68f,6.61f},
         {37,1.48f,0,5.88f,6.97f},{43,1.19f,0,3.33f,5.46f}};
   shell(spine,HULL,12,.56f);
   outlet(-42,2.1f,0,2.73f);
   Frame prow[]={{23,5.84f,0,2.f,5.43f},{29,7.68f,0,2.63f,6.73f},
       {34,7.48f,0,2.81f,6.62f},{44,4.f,0,1.41f,4.88f}};
   shell(prow,WINDSCREEN,12,.59f);
   plate(v(31.3f,10.12f,0),v(9.71f,1.38f,12.41f),HULL,.79f);
   plate(v(25.46f,10.24f,0),v(1.37f,1.68f,10.27f),OXIDE);
   plate(v(29.35f,11.43f,-1.84f),v(5.2f,1.54f,5.133f),HULL,.23f);
   plate(v(-29,9.82f,0),v(10.24f,1.83f,9.3f),INK);
   for(int k=-2;k<=2;k++)plate(v(-29,10.8f,1.81f*k),v(7.84f,1.14f,.624f),HULL,.42f);
   plate(v(.57f,6.17f,0),v(36.17f,.945f,5.62f),INK);
   for(int k=0;k<4;k++){
     float x=k*8.179f-12.31f;
     plate(v(x,6.82f,0),v(7.741f,.82f,4.14f),HULL,k==2?.09f:.311f+.291f*d());
     plate(v(x-.8f,7.311f,0),v(2.94f,.318f,2.77f),INK);
   }
   for(float h:{-1.f,1.f})
      pipe(v(-23,6.284f,4.03f*h),v(22,6.284f,4.03f*h),.52f,HULL,6);
   plate(v(-15.354f,7.59f,0),v(2.11f,3.98f,7.34f),HULL,.61f);
   plate(v(-15.354f,9.43f,0),v(1.634f,1.67f,5.29f),INK);
   plate(v(-15.354f,10.451f,-1.7f),v(.97f,.61f,.935f),BEACON);
   for(int s:{-1,1}){
     auto at=[&](float x,float y,float z){return v(x,y,z*s);};
     rib(at(35.5f,10.68f,5.11f),at(44,4.1f,4.39f),.917f,HULL);
     rib(at(22,-2.36f,4.81f),at(36,-4.97f,6.13f),1.857f,INK);
     plate(at(41,1.67f,5.85f),v(3.21f,.548f,.78f),WARM);
     rib(at(-28,3.45f,5.22f),at(-35,3.57f,16.3f),4.3f,HULL);
     rib(at(-17,5.64f,3.23f),at(-26,5.51f,15.78f),2.88f,OXIDE);
     rib(at(-12,4.11f,3.38f),at(19,3.87f,4.16f),2.819f,INK);
     rib(at(-17,5.21f,4.12f),at(25,4.71f,4.76f),1.71f,HULL);
     float z=15.34f*s;
     Frame pod[]={{-46,4.23f,z,3.87f,3.91f},{-41,4.19f,z,5.f,4.99f},
           {-35,4.11f,z,4.68f,4.71f},{-32,4.08f,z,4.52f,4.76f},
           {-24,4.01f,z,4.78f,4.56f},{-18,3.54f,z,2.43f,3.76f}};
     shell(pod,INK,12);
     m.seed=.59f;
     skin(pod[1].lift(.21f),pod[2].lift(.16f),OXIDE,12);
     skin(pod[3].lift(.23f),pod[4].lift(.29f),HULL,12);
     skin(pod[4].lift(.24f),span(pod[4],pod[5],.741f).lift(.12f),HULL,12);
     outlet(-46,4.23f,z,3.83f);
     plate(at(-32,4.52f,20.05f),v(4.53f,.767f,.398f),BEACON);
     rib(at(-29,3.4f,9.29f),at(29,1.95f,6.34f),1.7f,HULL);
     for(int k=0;k<4;k++){
       float x=-15.43f+10.2f*k;
       float h=k==2&&s==1?3.11f:5.54f+.91f*d();
       float z0=5.81f*s;
       float y=2.98f-h;
       U paint=k%3?HULL:OXIDE;
       Frame crate[]={{x-4.48f,y,z0,h-.84f,4.33f},{x-3.68f,y,z0,h,5.19f},
                      {x+3.68f,y,z0,h,5.19f},{x+4.48f,y,z0,h-.84f,4.33f}};
       m.seed=.12f+.55f*d();
       skin(crate[0],crate[1],INK,8,.53f);
       skin(crate[1],crate[2],paint,8,.53f);
       skin(crate[2],crate[3],INK,8,.53f);
       plate(at(x,y,10.98f),v(6.48f,.78f,.21f),HULL,.141f);
       plate(at(x,3.18f,6.13f),v(5.12f,.88f,7.36f),HULL,.147f);
       for(int r:{-1,1}){
         rib(at(x+3.75f*r,y-h+.89f,10.17f),at(x+3.75f*r,3.11f,10.24f),.69f,INK);
         rib(at(x+3.75f*r,3.11f,10.24f),at(x+2.6f*r,5.41f,3.62f),.81f,HULL);
       }
     }
   }
 }
 void tanker(){
   Frame spine[]={{-43,2.4f,0,3.8f,5.1f},{-36,4.35f,0,6.45f,7.3f},
      {-27,4.51f,0,4.91f,6.9f},{-22,5.5f,0,2.92f,3.4f},
      {20,5.5f,0,2.48f,3.5f},{28,4.3f,0,4.38f,6.54f},
      {36,2.4f,0,5.4f,6.03f},{42,1.31f,0,2.44f,2.43f}};
   shell(spine,HULL,16,.63f);
   Frame pilot[]={{25,6.16f,0,1.68f,3.7f},{29,7.46f,0,2.6f,5.41f},
       {34,7.11f,0,2.16f,5.08f},{39,4.57f,0,.81f,3.73f}};
   shell(pilot,WINDSCREEN,14,.64f);
   plate(v(30.41f,9.78f,0),v(6.6f,.87f,8.43f),HULL,.65f);
   plate(v(-4,8.31f,0),v(52,1.29f,3.43f),INK);
   plate(v(-26.1f,11.3f,1.47f),v(4.7f,5.6f,2.7f),LOUVRE);
   plate(v(-26.1f,14.53f,1.47f),v(3.82f,1.02f,3.49f),HULL,.63f);
   plate(v(-26.1f,15.17f,1.47f),v(1.38f,.46f,1.13f),BEACON);
   for(int side:{-1,1}){
     float z=7.43f*side;
     Frame cylinder[]={{-27,-2,z,2.41f,2.41f},{-24,-2,z,5.47f,5.47f},
         {-20,-2,z,6.78f,6.78f},{18,-2,z,6.78f,6.78f},
         {22,-2,z,5.67f,5.67f},{25,-2,z,2.11f,2.11f}};
     shell(cylinder,HULL,20,1);
     m.seed=.083f;
     skin(cylinder[1].lift(.28f),cylinder[2].lift(.31f),INK,20,1);
     skin(cylinder[3].lift(.31f),cylinder[4].lift(.28f),WEATHERED,20,1);
     for(int k=0;k<4;k++){
       float x=-18.7f+11.65f*k;
       m.seed=.08f+.19f*k;
       Frame a{x-1.42f,-2,z,7.11f,7.11f};
       skin(a,a.along(2.84f),k%3?LOUVRE:WEATHERED,20,1);
       rib(v(x,8.13f,1.93f*side),v(x,3.04f,11.98f*side),1.68f,HULL);
       plate(v(x,-2,14.61f*side),v(1.74f,.79f,.427f),k==0?WARM:INK);
     }
     pipe(v(-31,8.87f,side*2.7f),v(27,8.87f,side*2.7f),.581f,BRONZE,8);
     for(int h:{-1,1}){
       pipe(v(-31,1.2f*h,14.37f*side),v(15,1.2f*h,14.37f*side),.424f,INK,7);
       rib(v(15,1.2f*h,14.37f*side),v(26,3.7f,4.12f*side),1.08f,INK);
     }
     Frame pod[]={{-45,.41f,z,4.15f,3.74f},{-40,.64f,z,5.52f,4.83f},
                   {-31,.67f,z,5.28f,4.65f},{-26,1.34f,z,3.76f,3.24f}};
     shell(pod,INK,12);
     m.seed=.26f;
     skin(pod[1].lift(.26f),pod[2].lift(.23f),HULL,12);
     outlet(-45,.41f,z,3.46f);
     rib(v(-37,5.63f,z),v(-41,12.41f,12.31f*side),2.11f,HULL);
     rib(v(-32,3.91f,z),v(-40,11.36f,11.91f*side),1.78f,INK);
     rib(v(-31,.6f,z),v(-31,0,14.37f*side),2.81f,WEATHERED);
     plate(v(37,3.87f,5.07f*side),v(2.72f,.81f,.81f),WARM);
   }
 }
 void clipper(){
   Frame shellLine[]={{-39,-.74f,0,1.07f,3.36f},{-30,-1.23f,0,2.84f,4.73f},
       {-11,-1.66f,0,4.63f,7.48f},{8,-1.85f,0,5.36f,7.76f},
       {22,-1.32f,0,4.19f,6.27f},{31,-.34f,0,2.37f,4.91f},
       {38,1.15f,0,1.26f,2.84f},{42,2.12f,0,.64f,1.29f}};
   shell(shellLine,HULL,16);
   Frame canopy[]={{-20,1.01f,0,1.94f,3.26f},{-6,2.8f,0,2.63f,5.11f},
      {8,3.18f,0,3.76f,5.91f},{15,3.32f,0,3.09f,5.27f},{26,1.36f,0,.81f,4.27f}};
   shell(canopy,WINDSCREEN,14);
   m.seed=.49f;
   skin(canopy[0].lift(.3f),canopy[1].lift(.3f),HULL,14);
   rib(v(-11,4.5f,0),v(10,6.44f,0),1.86f,HULL);
   rib(v(-20,-2,0),v(7,-7,0),1.67f,INK);
   rib(v(7,-7,0),v(34,-1,0),1.64f,OXIDE);
   for(int s:{-1,1}){
      auto point=[&](float x,float y,float z){return v(x,y,z*s);};
      float z=17.88f*s;
      Frame pod[]={{-41,7.26f,z,2.31f,2.53f},{-36,7.01f,z,3.47f,3.02f},
           {-27,6.5f,z,2.9f,2.88f},{-23,6.13f,z,1.72f,2.04f},{-18,5.7f,z,.72f,.84f}};
      shell(pod,HULL,12);
      skin(pod[2].lift(.43f),pod[3].lift(.27f),INK,12);
      outlet(-41,7.26f,z,2.36f);
      Frame blade[]={{-30,.19f,4.43f*s,.91f,2.63f},{-20,.3f,6.97f*s,1.71f,5.36f},
                     {-8,.26f,9.87f*s,1.54f,5.11f},{21,.31f,5.73f*s,.62f,.72f}};
      shell(blade,INK,12,.51f);
      rib(point(-35,6.71f,17.41f),point(-11,1.32f,10.22f),2.71f,HULL);
      rib(point(-26,5.26f,17.19f),point(-6,.96f,12.81f),1.64f,OXIDE);
      rib(point(-28,5.26f,17.28f),point(-32,-.64f,3.63f),1.39f,LOUVRE);
      rib(point(-9,1.76f,13.07f),point(24,.07f,5.61f),1.35f,HULL);
      for(int k=0;k<8;k++){
        float x=-11.76f+3.82f*k;
        plate(point(x,-2.36f,7.43f-.0029f*x*x),v(2.44f,1.67f,.933f),k==5?HULL:CABIN);
      }
      rib(point(-9,-4.59f,6.11f),point(12,-5.7f,5.78f),.78f,HULL);
      rib(point(9,6.63f,1.41f),point(18,2.54f,5.01f),.751f,HULL);
      plate(point(-37,9.98f,18.42f),v(2.4f,.655f,.98f),BEACON);
      plate(point(34,.8f,3.51f),v(3.04f,.78f,.81f),STRIPLIGHT);
   }
 }
 void gantry(){
    Frame block[]={{-38,.43f,0,4.87f,7.17f},{-32,.87f,0,6.12f,8.36f},
                   {-22,1.14f,0,6.55f,7.38f},{-16,2.94f,0,4.54f,5.75f}};
    shell(block,HULL,12,.46f);
    Frame cabin[]={{19,-1,0,6.6f,6.51f},{25,.44f,0,9.34f,7.96f},
                    {35,.84f,0,8.11f,7.16f},{44,-1.62f,0,3.54f,5.93f}};
    shell(cabin,HULL,12,.59f);
    Frame pilot[]={{22,8.08f,0,2.18f,4.59f},{25,9.18f,0,4.47f,6.14f},
                   {33,8.35f,0,4.03f,5.84f},{42,3.19f,0,1.71f,5.13f}};
    shell(pilot,WINDSCREEN,12,.63f);
    plate(v(27.5f,13.33f,0),v(10.43f,.98f,11.3f),HULL,.32f);
    plate(v(21.3f,9.74f,-3.37f),v(3.21f,13.92f,3.62f),INK);
    plate(v(21.3f,17.13f,-3.37f),v(3.98f,1.27f,4.02f),HULL);
    plate(v(-3,6.12f,0),v(54,4.32f,9.14f),INK);
    plate(v(-4,8.7f,0),v(32,1.44f,4.63f),WEATHERED);
    for(int s:{-1,1}){
       auto at=[&](float x,float y,float z){return v(x,y,z*s);};
       Frame engine[]={{-44,3.56f,s*9.7f,3.63f,3.41f},{-37,3.7f,s*9.7f,4.51f,4.56f},
                       {-30,3.7f,s*9.7f,4.58f,4.82f},{-24,2.57f,s*9.7f,3.93f,3.76f}};
       shell(engine,INK,12);
       m.seed=.61f;
       skin(engine[1].lift(.26f),engine[2].lift(.26f),HULL,12);
       outlet(-44,3.56f,s*9.7f,3.49f);
       rib(at(-30,7.28f,9.09f),at(-28,3.8f,3.16f),2.48f,WEATHERED);
       rib(at(-32,3.63f,6.49f),at(-8,7.18f,5.59f),2.43f,HULL);
       rib(at(-22,8.45f,5.71f),at(27,8.45f,5.71f),2.04f,HULL);
       rib(at(-25,2.86f,6.72f),at(27,2.86f,6.72f),1.25f,INK);
       for(int j=0;j<7;j++){
          float x=-22+6*j;
          rib(at(x,8.23f,5.82f),at(x+3.16f,2.95f,6.71f),1.27f,WEATHERED);
          rib(at(x+3.16f,2.95f,6.71f),at(x+6,8.23f,5.82f),1.31f,HULL);
       }
       for(int j:{-1,1}){
          float x=j*11.41f;
          plate(at(x,4.13f,6.39f),v(3.61f,6.31f,3.14f),LOUVRE);
          for(int q:{-1,1})pipe(at(x+1.23f*q,1.58f,6.52f),at(x+2.42f*q,-8.6f,7.15f),.311f,INK,6);
          plate(at(x,-8.71f,7.21f),v(7.67f,2.78f,2.72f),WEATHERED);
          rib(at(x+2.74f,-9.41f,7.14f),at(x+2.03f,-13.1f,5.3f),1.62f,INK);
          plate(at(x,-8.58f,8.67f),v(4.44f,.67f,.42f),WARM);
       }
       plate(at(30,-3.72f,7.39f),v(8.63f,5.17f,1.47f),INK);
       for(int j=0;j<5;j++)plate(at(26.87f+j*1.54f,-3.31f,8.28f),v(.96f,4.26f,.42f),HULL,.29f);
       rib(at(35,10.3f,4.77f),at(40,4.72f,5.09f),.83f,HULL);
       plate(at(41,1.59f,5.68f),v(3.13f,.61f,.93f),WARM);
    }
 }
};

struct Crossing{
 V p,velocity;
 float bank,scale,key;
 int pattern;
};

inline Crossing crossing(int lane,int slot,float t){
 U id=U(211+lane*43+slot);
 float key=rnd(id);
 float phase=2*PI*rnd(id+3139);
 float speed=(lane==1?1.f:-1.f)*(84.f+13*lane);
 float x=(slot+.64f*key)*412+speed*(t-38);
 float turn=.00117f*x+lane*1.27f;
 float rise=.0014f*x+phase;
 float y=3341+108*lane+76*sinf(phase)+30*cosf(rise);
 float z=-2180+463.f*lane+61*cosf(phase)+74*sinf(turn);
 V velocity=v(speed,-.042f*speed*sinf(rise),.08658f*speed*cosf(turn));
 int route=(slot+7+3*lane)%9;
 constexpr int service[]={4,2,0,5,1,3,4,0,1};
 int pattern=service[route];
 float scale=pattern==0?1.47f+1.11f*key:.208f+.421f*key;
 if(pattern==3||pattern==5)scale*=1.23f;
 return {v(x,y,z),velocity,.128f*sinf(turn)+.043f*sinf(rise),scale,key,pattern};
}
inline bool onDuty(int lane,int slot){
 return (slot+14+5*lane)%6!=0;
}

inline Mesh ferry(int pattern){
 if(pattern==0)return interurban::ferry();
 Feeder route;
 switch(pattern){
 case 1:route.passenger();break;
 case 2:route.freighter();break;
 case 3:route.tanker();break;
 case 4:route.clipper();break;
 case 5:route.gantry();break;
 default:throw std::runtime_error("Unknown feeder ship");
 }
 return std::move(route.m);
}
inline void express(Mesh& m,Cam basis,float scale,int pattern){
 static const std::array<Mesh,6> models={ferry(0),ferry(1),ferry(2),ferry(3),ferry(4),ferry(5)};
 if(size_t(pattern)>=models.size())throw std::runtime_error("Unknown route");
 const Mesh& a=models[pattern];
 auto pose=[&](V pt){return basis.r*pt.x+basis.u*pt.y+basis.f*pt.z;};
 for(V q:a.vertices)m.vertices.push_back(basis.o+pose(q)*scale);
 if(m.smoothing.size()+a.smoothing.size()>0xffffffu)throw std::runtime_error("Corner table is full");
 U first=U(m.smoothing.size());
 for(const auto& n:a.smoothing)m.smoothing.push_back({pose(n.a),pose(n.b),pose(n.c)});
 for(Face f:a.faces){
    f.normal=pose(f.normal);
    if(pattern&&f.mat==HULL)f.seed=sat(f.seed*(.733f+.511f*m.seed));
    if(pattern&&f.mat==OXIDE&&m.seed<.364f){f.mat=HULL;f.seed=.13f+.27f*m.seed;}
    if(f.smooth)f.smooth+=first;
    m.faces.push_back(f);
 }
}
inline void express(Mesh& m,V p,float scale,V velocity,float bank,int pattern){
 V x=unit(velocity),z=unit(cross(x,Y)),y=cross(z,x);
 V up=y*cosf(bank)+z*sinf(bank);
 express(m,{p,cross(x,up),x,up},scale,pattern);
}
}
