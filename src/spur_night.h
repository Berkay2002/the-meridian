#pragma once
#include "survey.h"

namespace survey::spur {
FN float hub(int k){return k==0?-6559.f:k==1?81.f:6721.f;}
constexpr float hubAcross=5230,hubReach=640;

FN float mottled(float a,float b,float width,float depth,float px){
 return mix(.5f,hash2(a/width,b/depth),ease(.74f,.31f,px/fminf(width,depth)));
}
FN float sparse(float a,float b,float size,float share,float px){
 return mix(share,float(hash2(a/size,b/size)<share),ease(.74f,.31f,px/size));
}
FN float lampLine(float x,float halfWidth,float px){
 float reach=2*halfWidth+.72f*px;
 return ease(reach,0,fabsf(x))*2*halfWidth/reach;
}
FN float rows(float a,float pitch,float halfWidth,float px){
 float gap=a-pitch*floorf(a/pitch+.5f);
 return mix(2*halfWidth/pitch,lampLine(gap,halfWidth,px),ease(.61f,.24f,px/pitch));
}
FN V stationNight(float along,float across,float height,bool wall,U material,float seed,float px){
 float inside=fabsf(across),reach=width(along);
 float halls=ease(-10300,-9900,along);
 V amber=v(1,.53f,.2f),straw=v(1,.76f,.47f),cool=v(.59f,.81f,1.f);
 float beads=.45f+1.1f*mottled(along,across,190,4000,px);
 if(material==SPUR_GLASS){
   float hall=mottled(along+410,across>0?1.f:-1.f,1730,1730,px);
   float platforms=rows(across-167,334,61,px);
   float trains=mottled(along,across,410,334,px);
   V lamp=seed>.81f?mix(straw,cool,.45f):mix(straw,amber,.3f+.6f*mottled(along,across,870,1300,px));
   return lamp*((.21f+.61f*platforms)*(.51f+.98f*trains)*(.55f+.9f*hall));
 }
 if(material==SPUR_LAMP)return amber*(1.9f*beads);
 if(material==SPUR_BEACON)return cool*.6f;
 if(wall){
   float storeys=rows(height,46,13,px);
   float rooms=sparse(along+across,floorf(height/46)*97,83,.41f,px);
   float bays=.17f+1.66f*sparse(along+across,293*floorf(31*seed),293,.5f,px);
   return mix(amber,straw,seed)*(.47f*storeys*rooms*bays);
 }
 float promenade=lampLine(inside-1812,31,px)+lampLine(inside-3672,31,px)+.8f*lampLine(inside-4334,27,px);
 float concourse=lampLine(along-7012,58,px)*ease(4700,4300,inside);
 float lanes=.9f*rows(along-330,1093,27,px)*ease(4300,4450,inside)*ease(7300,6900,along);
 float canopies=.8f*rows(across-253,506,23,px)*ease(7580,7640,along)*ease(8640,8560,along)*ease(3300,3200,inside);
 float nave=ease(1690,1590,inside)+ease(2180,2280,inside)*ease(3560,3460,inside);
 float roof=.43f*sparse(along,across,71,.08f,px)+(.02f+.09f*seed)*nave*ease(6600,6400,along);
 V hallRoof=amber*((1.1f*promenade+1.4f*concourse+lanes+canopies)*beads+roof);
 float mast=fabsf(inside-.749f*reach),track=lampLine(inside-.41f*reach,17,px)+lampLine(inside-.1f*reach,15,px);
 float signals=rows(along,730,90,px);
 V causeway=amber*(.47f*expf(-mast/115)*beads)+mix(straw,cool,signals)*(.39f*track*(.3f+1.4f*mottled(along,across,1270,900,px)));
 return mix(causeway,hallRoof,halls);
}
FN float forecourt(V chart,float px){
 if(clear(chart)>9000)return 0;
 V b=coordinates(chart);
 float beside=fabsf(b.z),hall=ease(-10900,-9700,b.x)*ease(12200,11500,b.x);
 float light=.9f*lampLine(beside-6420,150,px)*hall;
 for(int k=0;k<3;k++)light+=.8f*lampLine(b.x-hub(k),83,px)*ease(6000,6500,beside)*ease(15600,8200,beside);
 return light;
}
}
