#pragma once
#include "cavern_towers.h"
#include "cavern_life_layout.h"

namespace cavern {
struct Smith : Mason{
 using Mason::Mason;
 static Frame across(V o,V axis){return fabsf(axis.y)>.98f?Frame{o,X,-Z,Y}:depths::facing(o,axis);}
 void rod(V a,V b,float w){
   V run=b-a,side=unit(cross(run,fabsf(run.y)<.98f*len(run)?Y:X)),up=unit(cross(side,run));
   V rim[3]={up*(.66f*w),side*(.58f*w)-up*(.33f*w),side*(-.58f*w)-up*(.33f*w)};
   for(int k=0;k<3;k++)m.quad(a+rim[k],b+rim[k],b+rim[(k+1)%3],a+rim[(k+1)%3],CAVERN_MASS);
 }
 void strut(V a,V b,float w,float lo=0,float hi=.6f){
   if(w>.62f){Mason::strut(a,b,w,lo,hi);return;}
   cut(STEEL,lo,hi);rod(a,b,w);
 }
 void band(const Frame& f,float inner,float outer,float thick,int n,int from=0,int to=999){
   to=std::min(to,n);
   auto rim=[&](int k,float r,float z){float a=2*PI*k/n;return f.at(cosf(a)*r,sinf(a)*r,z);};
   float z=.5f*thick;
   for(int k=from;k<to;k++){
     m.quad(rim(k,outer,-z),rim(k+1,outer,-z),rim(k+1,outer,z),rim(k,outer,z),CAVERN_MASS);
     m.quad(rim(k+1,inner,-z),rim(k,inner,-z),rim(k,inner,z),rim(k+1,inner,z),CAVERN_MASS);
     m.quad(rim(k,inner,z),rim(k,outer,z),rim(k+1,outer,z),rim(k+1,inner,z),CAVERN_MASS);
     m.quad(rim(k+1,inner,-z),rim(k+1,outer,-z),rim(k,outer,-z),rim(k,inner,-z),CAVERN_MASS);
   }
 }
 void hoop(const Frame& f,float inner,float outer,float thick,int n){cut(STEEL,0,.5f);band(f,inner,outer,thick,n);}
 void wheel(const Frame& f,float r,float thick,int spokes,int n=16){
   hoop(f,.82f*r,r,thick,n);
   column(f.at(0,0,-.7f*thick),f.at(0,0,.7f*thick),.2f*r,.2f*r,STEEL,8,0,.4f);
   for(int k=0;k<spokes;k++){float a=2*PI*(k+.3f)/spokes;strut(f.o,f.at(cosf(a)*.84f*r,sinf(a)*.84f*r,0),.1f*r+.1f);}
 }
 void gear(const Frame& f,float r,float thick,int teeth,int spokes,float lost=0){
   wheel(f,r,thick,spokes,teeth);
   float pitch=2*PI*r/teeth;
   for(int k=0;k<teeth;k++){
     if(chance(lost))continue;
     Frame q=f.tilted(Z,2*PI*(k+.5f)/teeth);
     slabOn(q,v(0,r+.3f*pitch,0),v(.52f*pitch,.7f*pitch,thick),STEEL,0,.5f);
   }
 }
 void oval(const Frame& f,float length,float wide,float w){
   constexpr int half=4,n=2*(half+1);
   V p[n];
   float r=.5f*(wide-w),straight=.5f*(length-w)-r;
   for(int k=0;k<n;k++){
     bool top=k<=half;
     float a=PI*(k-(top?0:half+1))/half+(top?0:PI);
     p[k]=v(cosf(a)*r,sinf(a)*r+(top?straight:-straight),0);
   }
   for(int k=0;k<n;k++){
     V a=p[k],b=p[(k+1)%n],before=unit(a-p[(k+n-1)%n]),along=unit(b-a),after=unit(p[(k+2)%n]-b);
     V na=unit(cross(unit(before+along),Z))*(.5f*w),nb=unit(cross(unit(along+after),Z))*(.5f*w),z=Z*(.5f*w);
     auto at=[&](V q){return f.at(q.x,q.y,q.z);};
     m.quad(at(a+na-z),at(b+nb-z),at(b+nb+z),at(a+na+z),CAVERN_MASS);m.quad(at(b-nb-z),at(a-na-z),at(a-na+z),at(b-nb+z),CAVERN_MASS);
     m.quad(at(a-na+z),at(a+na+z),at(b+nb+z),at(b-nb+z),CAVERN_MASS);m.quad(at(b-nb-z),at(b+nb-z),at(a+na-z),at(a-na-z),CAVERN_MASS);
   }
 }
 void links(V top,V end,int count,float wide,float w){
   V run=end-top,down=unit(run),side=unit(cross(down,fabsf(down.y)>.9f?Z:Y)),other=cross(side,down);
   float pitch=len(run)/count;
   for(int i=0;i<count;i++){
     cut(STEEL,0,.4f);
     V x=i%2?side:other,z=cross(x,down*-1.f);
     oval({top+run*((i+.5f)/count),x,down*-1.f,z},pitch+2*w,wide,w);
   }
 }
 void ram(V a,V b,float r,float share=.58f){
   V c=mix(a,b,share);
   column(a,c,r,r,STEEL,8,0,.4f);column(mix(a,c,.93f),mix(a,c,1.02f),1.25f*r,1.25f*r,STEEL,8,0,.4f);
   column(c,b,.5f*r,.5f*r,STEEL,6,.6f,1);column(b-unit(b-a)*r,b+unit(b-a)*(.6f*r),1.1f*r,1.1f*r,STEEL,6,0,.4f);
 }
 void rail(V a,V b,float high,float pitch,float w,float lost=.15f){
   int posts=std::max(1,int(len(b-a)/pitch+.5f));
   for(int i=0;i<=posts;i++){
     V c=mix(a,b,float(i)/posts),e=mix(a,b,float(std::min(posts,i+1))/posts);
     bool gone=chance(lost);
     V lean=v(some(-.12f,.12f),0,some(-.12f,.12f))*high;
     strut(c,c+Y*high+lean,w);
     if(i==posts||gone)continue;
     strut(c+Y*high,e+Y*high,w);strut(c+Y*(.52f*high),e+Y*(.52f*high),.7f*w);
   }
 }
 void rungs(V a,V b,V side,float pitch,float w){
   strut(a-side,b-side,w);strut(a+side,b+side,w);
   int n=int(len(b-a)/pitch);
   for(int i=1;i<n;i++)if(!chance(.12f)){V c=mix(a,b,float(i)/n);strut(c-side,c+side,.8f*w);}
 }
 void flight(V a,V b,V side,float w){
   strut(a-side,b-side,1.4f*w);strut(a+side,b+side,1.4f*w);
   int n=std::max(2,int(len(b-a)/1.5f));
   cut(STEEL,0,.5f);
   for(int i=0;i<n;i++){V c=mix(a,b,(i+.5f)/n);m.quad(c-side-v(b.x-a.x,0,b.z-a.z)*(.4f/n),c-side+v(b.x-a.x,0,b.z-a.z)*(.4f/n),c+side+v(b.x-a.x,0,b.z-a.z)*(.4f/n),c+side-v(b.x-a.x,0,b.z-a.z)*(.4f/n),CAVERN_MASS);}
   strut(a+side+Y*1.3f,b+side+Y*1.3f,.7f*w);
 }
 void lattice(V a,V b,float wide,float end,int bays,float w,float lost=.05f){
   V run=unit(b-a),side=unit(cross(run,fabsf(run.y)<.95f?Y:X)),up=cross(side,run);
   auto at=[&](int i,int k){float t=float(i)/bays,s=.5f*mix(wide,end,t);return mix(a,b,t)+side*(k==0||k==3?-s:s)+up*(k<2?-s:s);};
   for(int k=0;k<4;k++)strut(at(0,k),at(bays,k),1.4f*w);
   for(int i=0;i<=bays;i++)for(int k=0;k<4;k++){
     if(i%2==0||i==bays)strut(at(i,k),at(i,(k+1)%4),w);
     if(i<bays&&!chance(lost))strut(at(i,(k+i)%2?k:(k+1)%4),at(i+1,(k+i)%2?(k+1)%4:k),w);
   }
 }
 void net(V a,V b,V c,V e,float sag,int n,float r){
   auto at=[&](int i,int k){float s=float(i)/n,t=float(k)/n;return mix(mix(a,b,s),mix(e,c,s),t)-Y*(16*sag*s*(1-s)*t*(1-t));};
   cut(STEEL,0,.3f);
   for(int i=0;i<=n;i++)for(int k=0;k<n;k++){rod(at(i,k),at(i,k+1),2*r);rod(at(k,i),at(k+1,i),2*r);}
 }
 void hook(V p,float size){
   slabOn(level(p,some(0,3)),v(0,-.6f*size,0),v(.7f*size,1.2f*size,.45f*size),STEEL,0,.4f);
   Frame f=level(p-Y*(1.9f*size),some(0,3));
   cut(STEEL,0,.4f);band(f,.42f*size,.78f*size,.35f*size,10,3,11);
 }
 void person(V foot,float yaw,float tall,int load,float stride=.1f){
   Frame f=level(foot,yaw);
   for(int s:{-1,1})strut(f.at(s*.09f*tall,0,s*stride*tall),f.at(s*.05f*tall,.46f*tall,0),.13f*tall,0,.2f);
   column(f.at(0,.3f*tall,-.02f*tall),f.at(0,.84f*tall,.03f*tall),.2f*tall,.11f*tall,STONE,6,0,.25f);
   column(f.at(0,.82f*tall,.05f*tall),f.at(0,tall,.07f*tall),.075f*tall,.06f*tall,STONE,6,0,.3f);
   if(load==1)slabOn(f,v(0,.68f*tall,-.24f*tall),v(.42f*tall,.5f*tall,.3f*tall),STONE,0,.3f);
   if(load==2){strut(f.at(-.8f*tall,.8f*tall,0),f.at(.8f*tall,.8f*tall,0),.06f*tall);for(int s:{-1,1})slabOn(f,v(s*.75f*tall,.42f*tall,0),v(.3f*tall,.34f*tall,.3f*tall),STONE,0,.3f);}
   if(load==3)strut(f.at(.24f*tall,0,.2f*tall),f.at(.24f*tall,1.25f*tall,.2f*tall),.05f*tall);
 }
};
}
