#pragma once
#include "market_walls.h"

namespace pumping {
inline void mezzanine(Mesh& m){marketwall::build(m);}
inline void millSupport(Mesh& m,int s){
 V hub=fanHub(s),face=fanAxis(s),ax=cross(Y,face);
 V light=inspectionLight(s);
 V socket=hub+ax*(1.94f*s)+Y*4.8f-face*1.24f;
 m.seed=s<0?.29f:.72f;
 m.beam(socket,hub+ax*(3.4f*s)+Y*4.02f-face*1.32f,.355f,CLADDING);
 m.tube(socket,light+Y*.18f,.15f,.14f,INK,10);
 m.beam(socket-Y*.51f,light+Y*.18f-face*1.19f,.126f,WEATHERED);
 m.drum(light+Y*.063f,.382f,.53f,.21f,CLADDING,14);
 m.drum(light-Y*.138f,.25f,.361f,.42f,SIGN_TUBE,14);
 m.drum(light-Y*.176f,.074f,.37f,.37f,INK,14);
 for(int j:{-1,1}){
   V p=hub+ax*(3.4f*j)-face*1.34f;
   V end=p+X*(10.21f*s);
   m.box(end,v(1.33f,13,.83f),WEATHERED);
   for(int k:{-1,1}){
     m.beam(end+Y*(4.9f*k),p+Y*(5.17f*k),.639f,CLADDING);
     m.beam(end+Y*(2.41f*k),p+Y*(5.17f*k),.298f,BRONZE);
     m.box(end+Y*(5.04f*k),v(2.35f,1.29f,1.42f),INK);
   }
   V line=hub+ax*(4.75f*j)-face*1.12f-Y*1.26f;
   V port=line+X*(s*12.f);
   m.tube(line,port,.37f,.37f,WEATHERED,14);
   for(int k=0;k<8;k++){
     V a=line+X*((.72f+1.4f*k)*s);
     m.tube(a-X*.103f,a+X*.102f,.467f,.467f,BRONZE,12);
   }
 }
}
inline void festoons(Mesh& m,int i,int row){
 auto pt=[&](int k){return festoon(i,row,k);};
 for(int s:{-1,1}){
   V end=pt(18*s),post=end+v(2.66f*s,1.42f,s*.8f);
   V axis=unit(post-end);
   m.box(post+X*(s*.87f),v(2.35f,1.86f,1.6f),BASALT);
   m.box(post+X*(s*.02f),v(.92f,1.42f,1.19f),WEATHERED);
   m.tube(end,post,.092f,.092f,INK,10);
   for(int k=0;k<6;k++){
     V q=end+axis*(.12f+k*.289f);
     m.tube(q,q+axis*.127f,.206f,.187f,k==0?BRONZE:CERAMIC,10);
   }
   m.beam(post-Y*.54f,post-X*(s*1.24f),.184f,INK);
   m.beam(post-X*(s*1.24f),post,.19f,INK);
 }
 for(int k=-18;k<18;k++){
   V q=pt(k);
   m.tube(q,pt(k+1),.064f,.064f,INK,8);
   if(k%3!=0||k==-18)continue;
   float oxide=lanternGrade(i,row,k);
   m.seed=oxide;
   V cap=q-Y*.76f;
   m.box(q,v(.371f,.261f,.234f),WEATHERED);
   m.drum(q-Y*.27f,.25f,.122f,.152f,BRASS,8);
   m.drum(q-Y*.781f,.549f,.061f,.063f,INK,8);
   for(int s:{-1,1}){
     m.beam(q-Y*.076f+X*(.12f*s),cap+X*(.27f*s),.097f,INK);
   }
   m.drum(cap-Y*.107f,.216f,.463f,.181f,INK,14);
   m.drum(cap-Y*.153f,.059f,.45f,.46f,BRONZE,14);
   m.seed=(row?.5f:0)+oxide*.49f;
   m.drum(cap-Y*.762f,.642f,.291f,.342f,FROSTED,14);
   m.drum(cap-Y*.816f,.079f,.302f,.34f,INK,14);
   m.drum(cap-Y*.873f,.066f,.138f,.31f,BRASS,14);
   for(int a=0;a<4;a++){
     V v0=X*cosf(a*PI/2+.643f)+Z*sinf(a*PI/2+.643f);
     m.beam(cap-Y*.124f+v0*.386f,cap-Y*.79f+v0*.326f,.031f,INK);
   }
 }
}
}
