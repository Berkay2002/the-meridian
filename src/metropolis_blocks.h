#pragma once
#include "mesh.h"
#include "metropolis.h"
#include "outskirts.h"
#include <future>

namespace metropolis {
constexpr float approachStart=-1390000;
inline bool unseen(V p,V n){
 V a=v(p.x,0,p.z),b=v(p.x,0,p.z-approachStart);
 return dot(a,a)>60000.f*60000.f&&dot(n,unit(a))>.2f&&dot(n,unit(b))>.2f;
}
struct Block {
 Mesh& m;V o,x,z,up;float tone;Dice d;
 void mass(float a,float b,float w,float l,float lo,float hi,float shade){
   V c=o+x*a+z*b+up*(.5f*(lo+hi)),u=x*(.5f*w),n=z*(.5f*l),h=up*(.5f*(hi-lo));
   m.seed=sat(shade);
   if(!unseen(c,x))m.panel(c+u,h,n,METROPOLIS);
   if(!unseen(c,x*-1.f))m.panel(c-u,n,h,METROPOLIS);
   if(!unseen(c,z))m.panel(c+n,u,h,METROPOLIS);
   if(!unseen(c,z*-1.f))m.panel(c-n,h,u,METROPOLIS);
   m.panel(c+h,n,u,METROPOLIS);
 }
 float hue(){return tone+.3f*(d()-.5f);}
 void low(float w,float l,float h,bool plain){
   float style=plain?0:d();
   mass(0,0,w,l,-90,h*(style<.4f?1.f:.62f),hue());
   if(style<.4f)return;
   if(style<.7f){
     float s=d()>.5f?1.f:-1.f;
     mass(s*.23f*w,0,.4f*w,.86f*l,.6f*h,h*1.15f,hue());
     mass(-s*.24f*w,.2f*l,.34f*w,.42f*l,.6f*h,h*(.8f+.5f*d()),hue());
   }else for(int k=0;k<4;k++)
     mass((k&1?.24f:-.24f)*w,(k&2?.24f:-.24f)*l,.36f*w,.37f*l,.6f*h,h*(.75f+.7f*d()),hue());
 }
 void sheds(float w,float l,float h){
   mass(0,0,w,l,-90,.35f*h,hue());
   int n=2+d.choose(3);
   float reach=.66f+.26f*d();
   for(int k=0;k<n;k++)mass(w*((k+.5f)/n-.5f),l*(.5f*reach-.47f),.72f*w/n,l*reach,.3f*h,h*(.8f+.5f*d()),hue());
 }
 void stepped(float w,float l,float h){
   float lo=-90,size=1,turn=.05f*(d()-.5f);
   int n=4+d.choose(2);
   for(int k=0;k<n;k++){
     float hi=h*powf((k+1.f)/n,1.18f);
     mass(turn*k*w,-turn*k*l,w*size,l*size,lo,hi,hue());
     lo=hi-20;size*=.7f+.09f*d();
   }
 }
 void cluster(float w,float l,float h){
   float deck=h*(.1f+.08f*d());
   mass(0,0,w,l,-90,deck,hue());
   int n=3+d.choose(4);
   float spin=6.28f*d();
   for(int k=0;k<n;k++){
     float a=spin+k*2*PI/n,reach=k?.29f:.05f,top=h*(k?.42f+.45f*d():1.f),size=k?.17f+.09f*d():.26f;
     float px=reach*cosf(a)*w,pz=reach*sinf(a)*l,side=size*fminf(w,l);
     mass(px,pz,side,side,deck-15,.72f*top,hue());
     mass(px,pz,.66f*side,.66f*side,.72f*top-15,top,hue());
   }
 }
 void slabs(float w,float l,float h){
   float deck=.16f*h;
   mass(0,0,w,l,-90,deck,hue());
   for(int s:{-1,1})mass(.24f*s*w,0,.24f*w,.78f*l,deck-10,h*(s>0?1.f:.66f+.2f*d()),hue());
   mass(0,.1f*l,.3f*w,.2f*l,deck-10,.45f*h,hue());
 }
};
struct Builder {
 Mesh& m;
 static bool open(V q,V x,V z,const Ward& home,bool free){
   float reach=fminf(len(x),len(z)),corner=len(x+z);
   if(len(q)>innerReach&&trunk(q).gap<reach)return false;
   if(outskirts::landmarkGap(q)<corner+120)return false;
   if(claimed(q)<2*corner||len(q)>640000){
     if(claimed(q)<reach+60)return false;
     for(float s:{-1.f,-.5f,0.f,.5f,1.f})for(float t:{-1.f,-.5f,0.f,.5f,1.f})if(claimed(q+x*s+z*t)<60)return false;
   }
   Ward here=ward(q);
   return here.id==home.id&&here.edge>(free?.62f:.8f)*reach+120&&here.gorge>reach+80;
 }
 void raise(const Ward& w,const Weave& s,V q,float yaw,float a,float b,float h,U code,int depth){
   float range=len(q);
   if(range<19000)return;
   V base=ground(q);
   if(survey::claimed(base))return;
   V east=v(cosf(yaw),0,-sinf(yaw)),north=v(sinf(yaw),0,cosf(yaw));
   float broad=w.nature==Terrace?.75f:.5f;
   if(!open(q,east*(broad*a),north*(broad*b),w,depth>0)){
     if(depth||range>meshReach||w.round)return;
     for(int k=0;k<4;k++)
       raise(w,s,q+east*((k&1?.25f:-.25f)*a)+north*((k&2?.25f:-.25f)*b),yaw,.5f*a,.5f*b,.7f*fminf(h,2*s.height),code*4+U(k)+77,1);
     return;
   }
   V up=unit(base+Y*R),x=unit(east-up*dot(east,up)),z=cross(x,up);
   float road=depth?26.f:avenueHalf(w.nature);
   Block k{m,base,x,z,up,.18f+.6f*rnd(code+3),Dice{hash32(code+11)}};
   float width=a-2*road,length=b-2*road;
   float style=k.d();
   bool tall=h>1.7f*s.height+60;
   if(w.nature==Terrace&&tall)width*=1.5f,length*=1.5f;
   if(w.nature==Plant&&!tall)k.sheds(width,length,h);
   else if(!tall)k.low(width,length,h,range>innerReach+60000);
   else if(w.nature==Terrace||style<.24f)k.stepped(width,length,h);
   else if(style<.74f)k.cluster(width,length,h);
   else k.slabs(width,length,h);
 }
 void fill(const Ward& w,float size){
   Weave s=weave(w);
   bool complete=len(w.site)<meshReach;
   auto place=[&](const Plot& p,V q,float yaw){
     float h=relief(w,s,p);
     if(h<30||(!complete&&h<430))return;
     raise(w,s,q,yaw,p.spanU,p.spanW,h,p.id,0);
   };
   if(w.round){
     for(int i=0;i<int(w.reach/s.pitch);i++)for(int j=0,n=sectors(i);j<n;j++){
       float range=(i+.5f)*s.pitch,angle=((j+.5f)/n-.5f)*2*PI;
       V q=w.site+v(cosf(angle),0,sinf(angle))*range;
       place(plot(w,s,q),q,-angle);
     }
     return;
   }
   int nu=int(.95f*size/s.pitch)+1,nw=int(.95f*size/(s.pitch*s.aspect))+1;
   for(int i=-nu;i<=nu;i++)for(int j=-nw;j<=nw;j++){
     V l=v((i+.5f)*s.pitch,0,(j+.5f)*s.pitch*s.aspect);
     Plot p=plot(w,s,w.site+turn(l,-s.yaw));
     if(p.i!=i||p.j!=j)continue;
     place(p,w.site+turn(v(p.centreU,0,p.centreW),-s.yaw),s.yaw);
   }
 }
};
inline Mesh column(int i){
 Mesh m;Builder build{m};
 int far0=int(towerReach/wardSize)+1;
 for(int j=-far0;j<=far0;j++){
   V site=siteOf(i,j,wardSize,40127u);
   float range=len(site);
   if(range>towerReach||range<innerReach)continue;
   V q=site;
   for(int k=0;k<6;k++)q=q+(site-bend(q));
   Ward w=ward(q);
   if(w.round||len(w.site-site)>1)continue;
   if(range>meshReach&&(w.nature==Old||w.nature==Plant||w.nature==Basin))continue;
   build.fill(w,wardSize);
 }
 return m;
}
inline Mesh nearby(int i){
 Mesh m;Builder build{m};
 int n=int(1.35f*innerReach/innerWard);
 for(int j=-n;j<=n;j++){
   V site=siteOf(i,j,innerWard,77101u);
   if(len(site)>1.35f*innerReach||len(site)<14000)continue;
   V q=site;
   for(int k=0;k<6;k++)q=q+(site-bend(q));
   Ward w=ward(q);
   if(!w.round&&len(w.site-site)<1&&rnd(w.id+91)<ease(21000,37000,len(site)))build.fill(w,innerWard);
 }
 return m;
}
inline Mesh precincts(int i){
 Mesh m;Builder build{m};
 int n=int(towerReach/regionSize)+1;
 for(int j=-n;j<=n;j++){
   V site=siteOf(i,j,regionSize,1u);
   if(len(site)>towerReach||(!i&&!j))continue;
   Ward w=ward(site+v(300,0,0));
   if(w.round)build.fill(w,0);
 }
 return m;
}
inline void append(Mesh& m,const Mesh& part){
 m.vertices.insert(m.vertices.end(),part.vertices.begin(),part.vertices.end());
 m.faces.insert(m.faces.end(),part.faces.begin(),part.faces.end());
}
inline void blocks(Mesh& m){
 std::vector<std::future<Mesh>> parts;
 int wide=int(towerReach/wardSize)+1,close=int(1.35f*innerReach/innerWard),whole=int(towerReach/regionSize)+1;
 for(int i=-wide;i<=wide;i++)parts.push_back(std::async(std::launch::async,column,i));
 for(int i=-close;i<=close;i++)parts.push_back(std::async(std::launch::async,nearby,i));
 for(int i=-whole;i<=whole;i++)parts.push_back(std::async(std::launch::async,precincts,i));
 for(auto& part:parts)append(m,part.get());
}
}
