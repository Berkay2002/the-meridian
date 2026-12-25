#pragma once
#include "mesh.h"
#include "port_motion.h"

namespace port {
struct Station{float x,y,h,w,z=0;};
struct Yard{
 Mesh m;
 int facets;
 Dice d;
 Yard(int sides,U seed):facets(sides),d{seed}{}
 void box(V p,V size,U mat,float shade=.43f){
   m.seed=shade;m.box(p,size,mat);
 }
 void bar(V a,V b,float w,U mat,float shade=.41f){
   m.seed=shade;m.beam(a,b,w,mat);
 }
 void round(V a,V b,float lo,float hi,U mat,float shade=.42f,int sides=12){
   m.seed=shade;m.tube(a,b,lo,hi,mat,sides);
 }
 V locate(Station s,float a){
   auto arc=[](float x){return copysignf(powf(fabsf(x),.704f),x);};
   return v(s.x,s.y+s.h*arc(sinf(a)),s.z+s.w*arc(cosf(a)));
 }
 void mould(std::initializer_list<Station> stations,U mat,float shade,int edge=0){
   int steps=edge?edge:facets;
   auto previous=*stations.begin();
   for(auto it=stations.begin()+1;it!=stations.end();++it){
     Station a=previous,b=*it;
     for(int k=0;k<steps;k++){
       float phi=2*PI*k/steps,angle=2*PI*((k+1)%steps)/steps;
       V l=locate(a,phi),r=locate(b,phi),u=locate(b,angle),q=locate(a,angle);
       m.seed=shade;
       m.quad(l,r,u,q,mat);
       if(it==stations.begin()+1)m.tri(l,q,v(a.x,a.y,a.z),mat);
       if(it+1==stations.end())m.tri(r,v(b.x,b.y,b.z),u,mat);
     }
     previous=*it;
   }
 }
 void vane(V a,V b,V c,V e,V thick,U mat,float shade){
   m.seed=shade;
   m.quad(a,b,c,e,mat);m.quad(e+thick,c+thick,b+thick,a+thick,mat);
   m.quad(a,a+thick,b+thick,b,PORT_DARK);m.quad(c,c+thick,e+thick,e,mat);
   m.quad(a,e,e+thick,a+thick,mat);m.quad(c,b,b+thick,c+thick,PORT_DARK);
 }
 void pod(float x,float y,float z,float scale,bool primary,float paint){
   auto p=[&](float a,float b,float c){return v(x,y,z)+v(a,b,c)*scale;};
   auto station=[&](float a,float b,float r,float w){
     V q=p(a,b,0);
     return Station{q.x,q.y,r*scale,w*scale,z};
   };
   mould({station(-45,2,2,2),station(-32,1,7,7),station(-7,0,10,9),
          station(13,0,10,9),station(26,0,8,7)},PORT_TILE,paint);
   mould({station(24,0,8.2f,7.3f),station(34,0,7.9f,7.2f),station(39,0,7.1f,6.6f)},PORT_DARK,.231f);
   float sign=z<0?-1.f:1.f;
   round(p(30,0,0),p(42,0,0),6.2f*scale,5.9f*scale,PORT_BRONZE,.38f,16);
   round(p(41,0,0),p(43,0,0),5.41f*scale,5.12f*scale,PORT_DARK,.11f,16);
   round(p(42,0,0),p(43.2f,0,0),4.56f*scale,4.71f*scale,PORT_MOTOR,.41f,16);
   round(p(42,0,0),p(43.9f,0,0),2.72f*scale,2.1f*scale,PORT_DARK,.23f);
   for(int j=0;j<(primary?14:7);j++){
     float a=2*PI*j/(primary?14:7);
     bar(p(21,sinf(a)*8.35f,cosf(a)*7.22f),p(38,sinf(a)*6.81f,cosf(a)*6.33f),
         1.49f*scale,PORT_TILE,.225f+.21f*d());
   }
   box(p(1,1,8.92f*sign),v(36,5.6f,1.3f)*scale,PORT_DARK,.346f);
   for(int j=0;j<(primary?6:3);j++){
     V a=p(13-j*(primary?4.1f:7.f),1.2f,9.61f*sign);
     bar(a-Y*scale*2,a+(Y+X*.54f)*scale*2,1.08f*scale,PORT_BRONZE);
   }
   bar(p(-28,-2,7.07f*sign),p(17,-4,8.57f*sign),1.63f*scale,PORT_WINE,.52f);
   bar(p(15,4,8*sign),p(36,3,7.16f*sign),1.23f*scale,PORT_DARK);
   box(p(32,3.54f,7.52f*sign),v(6.7f,1.26f,1.1f)*scale,PORT_MOTOR,.16f);
   if(primary){
     box(p(-3,9,0),v(29,3.6f,8.2f)*scale,PORT_DARK,.19f);
     for(int i=0;i<6;i++)box(p(-15+i*4.4f,11.02f,.26f),v(2.21f,1.2f,7.7f)*scale,PORT_TILE,.43f);
     for(int s:{-1,1})round(p(-22,8,s*4),p(14,9.6f,s*4),.62f*scale,.69f*scale,PORT_BRONZE,.26f,8);
     round(p(-38,-1,0),p(-33,-1,0),3.7f*scale,6.27f*scale,PORT_DARK);
   }
 }
 void wheelhouse(float x,float y,float z,float size,int side){
   auto q=[&](float a,float b,float c){return v(x+size*a,y+size*b,z+size*c*side);};
   auto section=[&](float a,float b,float h,float w){return Station{x+size*a,y+size*b,h*size,w*size,z};};
   mould({section(-24,-4,1.53f,5),section(-11,1,6,11),section(14,1,6,12),section(22,-2,2,9)},PORT_TILE,.648f);
   mould({section(-19,-1,1.28f,9),section(-11,4.1f,3.21f,11.72f),section(5,4.3f,3,12.73f)},PORT_GLASS,.76f);
   mould({section(-15,7.27f,.61f,10.81f),section(2,8.3f,1.81f,13.07f),section(18,6.52f,1,10.97f)},PORT_TILE,.481f);
   for(int s:{-1,1}){
     bar(q(-13,6.6f,11*s),q(-17,1,10*s),1.05f*size,PORT_DARK);
     for(int k=0;k<3;k++){
       bar(q(-6+4*k,1.62f,12.53f*s),q(-3+4*k,7.31f,12.47f*s),.669f*size,PORT_TILE);
       if(k!=1)box(q(-8+4*k,4.36f,12.55f*s),v(2.35f,1.74f,.883f)*size,PORT_WINDOW,.63f);
     }
   }
 }
 void freight(){
   mould({{-124,9,4,9},{-103,10,12,16},{-68,7,17,22},{-55,7,12,17}},
          PORT_TILE,.338f);
   mould({{-89,10,10,14},{-59,12,11,23},{75,9,8,21},{117,7,6,14}},PORT_DARK,.38f);
   wheelhouse(-79,22,0,1.14f,1);
   for(int k=0;k<4;k++){
     float x=-47+33*k;
     float height=18+4*d();
     float shade=.322f+.473f*d();
     U material=k==1?PORT_WINE:PORT_TILE;
     mould({{x-14,-8,14,18},{x-11,-8,height,25},{x+10,-8,height,25},
            {x+14,-8,14,18}},material,shade,12);
     box(v(x,-8-height,0),v(18,3,27),PORT_DARK);
     for(int s:{-1,1}){
       box(v(x,-6,25*s),v(15,21,2.1f),PORT_DARK,.652f);
       for(int j:{-1,1})box(v(x+j*4,-5,26.16f*s),v(5.5f,14,.91f),material,shade);
       box(v(x,7,24*s),v(17,1.89f,1.61f),PORT_WINDOW,.44f);
       V tie=v(x-16,16,s*25);
       bar(tie,v(x-16,-29,s*20),3.7f,PORT_BRONZE);
       bar(tie,tie-Z*(25*s),3.7f,PORT_TILE);
       bar(tie+X*3,tie+v(13,-39,-5*s),2.3f,PORT_DARK);
       box(tie+Y*4,v(6,7,6),PORT_TILE);
     }
   }
   for(int s:{-1,1}){
     bar(v(-88,9,18*s),v(102,8,29*s),4.3f,PORT_TILE,.32f);
     bar(v(-55,18,24*s),v(73,18,24*s),2.4f,PORT_BRONZE);
     box(v(-66,11,s*22),v(16,4,2),PORT_WINDOW,.23f);
     box(v(-104,6,s*16),v(6,2,2),PORT_NAV);
     pod(91,6,27.f*s,.96f,false,.33f);
   }
   box(v(91,10,0),v(39,29,39),PORT_DARK);
   for(int j=-1;j<2;j++)box(v(94,25,11*j),v(31,5,8),PORT_TILE,.594f);
 }
 void local(bool civil){
   float span=civil?25:38;
   mould({{-111,1,3,5},{-91,0,8,13},{-63,0,11,19},{-31,-2,16,19},
          {43,-2,13,16},{73,2,9,14},{87,3,5,6}},PORT_TILE,civil?.51f:.341f);
   mould({{-79,7,1,11},{-46,11,8,16},{11,10,7,16},{26,6,3,9}},PORT_DARK,.54f);
   wheelhouse(civil?-48:-18,14,0,.852f,1);
   for(int s:{-1,1}){
     auto p=[&](float x,float y,float z){return v(x,y,z*s);};
     bar(p(-87,3,12),p(-33,4,19),3.17f,PORT_WINE);
     bar(p(-47,0,15),p(54,0,16),7.1f,PORT_DARK);
     for(int j=0;j<12;j++){
       V a=p(j*7-44,2,19);
       box(a,v(4.8f,3.8f,1.61f),j%5==1?PORT_TILE:PORT_WINDOW,.26f+.6f*d());
     }
     if(civil){
       for(int k=0;k<2;k++){
         V a=p(-39+k*31,-9,16);
         box(a,v(22,16,12),PORT_TILE,.36f+.31f*k);
         box(a+Z*(s*6),v(16,7,2),PORT_WINE,.29f);
         box(a+Z*(s*7),v(8,3,1),PORT_WINDOW,.13f);
       }
       bar(p(1,11,15),p(41,7,span),4.32f,PORT_DARK);
       bar(p(32,-7,14),p(48,-6,span),4.32f,PORT_TILE);
     }else{
       vane(p(-37,1,12),p(24,-6,10),p(73,-1,span),p(29,6,span),Y*3,PORT_WINE,.58f);
       vane(p(18,9,13),p(44,8,14),p(79,35,22),p(68,36,22),Z*(2.f*s),PORT_TILE,.74f);
       bar(p(20,6,13),p(74,34,22),1.9f,PORT_BRONZE);
       box(p(71,36,23),v(4.2f,2.9f,3.2f),PORT_NAV);
     }
     pod(49,civil?4:-2,span*s,civil?.72f:.883f,false,civil?.37f:.698f);
   }
   bar(v(55,4,0),v(94,4,0),10,PORT_DARK);
   box(v(94,4,0),v(2.6f,6,9),PORT_MOTOR);
 }
};
}
#include "nightliner.h"
namespace port {
inline Mesh assemble(int model){
 if(model==Nightliner){Nightship ship;ship.build();return std::move(ship.m);}
 Yard yard(12,41957+model);
 switch(model){
 case Freight:yard.freight();break;
 default:yard.local(model==Waterbus);break;
 }
 return std::move(yard.m);
}
inline const Mesh& asset(int model){
 static const Mesh fleet[]={assemble(Nightliner),assemble(Freight),assemble(Waterbus),assemble(Inspector)};
 return fleet[model];
}
inline void traffic(Mesh& dst,float t,float terminal){
 for(int i=0;i<services;i++){
   Pose k=pose(i,t,terminal);
   const Mesh& m=asset(k.model);
   auto turn=[&](V n){return k.frame.r*n.x+k.frame.u*n.y+k.frame.f*n.z;};
   U corners=U(dst.smoothing.size());
   for(V p:m.vertices)dst.vertices.push_back(k.point(p));
   for(const auto& n:m.smoothing)dst.smoothing.push_back({turn(n.a),turn(n.b),turn(n.c)});
   for(auto f:m.faces){
     f.seed=float(i)+f.seed*.992f;
     f.normal=turn(f.normal);
     if(f.smooth)f.smooth+=corners;
     dst.faces.push_back(f);
   }
 }
}
}
