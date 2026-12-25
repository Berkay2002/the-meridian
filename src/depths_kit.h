#pragma once
#include "mesh.h"
#include "depths_layout.h"
#include <array>
#include <initializer_list>

namespace depths {
struct Frame{
 V o,x,y,z;
 V at(float a,float b,float c)const{return o+x*a+y*b+z*c;}
 V turn(V a)const{return x*a.x+y*a.y+z*a.z;}
 Frame moved(float a,float b,float c)const{return {at(a,b,c),x,y,z};}
 Frame tilted(V axis,float angle)const{
   V k=unit(turn(axis));
   auto spin=[&](V a){return a*cosf(angle)+cross(k,a)*sinf(angle)+k*(dot(k,a)*(1-cosf(angle)));};
   return {o,spin(x),spin(y),spin(z)};
 }
};
inline Frame level(V o,float yaw=0){
 V z=v(sinf(yaw),0,cosf(yaw));
 return {o,cross(Y,z),Y,z};
}
inline Frame facing(V o,V out){
 V z=unit(out);
 V x=unit(cross(Y,z));
 return {o,x,cross(z,x),z};
}
struct Kit{
 Mesh& m;
 Dice d;
 float some(float a,float b){return a+(b-a)*d();}
 void tint(float a=0,float b=1){m.seed=some(a,b);}
 void block(const Frame& f,V c,V size,U mat){
   V o=f.at(c.x,c.y,c.z),x=f.x*(size.x*.5f),y=f.y*(size.y*.5f),z=f.z*(size.z*.5f);
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);
   m.panel(o-y,x,z,mat);m.panel(o+z,x,y,mat);m.panel(o-z,y,x,mat);
 }
 void slab(V lo,V hi,U mat){m.box((lo+hi)*.5f,hi-lo,mat);}
 void bar(V a,V b,float w,U mat){m.beam(a,b,w,mat);}
 void pipe(V a,V b,float r,U mat,int n=10){m.tube(a,b,r,r,mat,n);}
 void hose(V a,V b,float r,float end,U mat,int n=5){
   V u=unit(b-a),x=unit(cross(u,fabsf(u.y)<.98f?Y:X)),y=cross(u,x),last=x;
   for(int k=1;k<=n;k++){
     float t=2*PI*k/n;
     V p=k==n?x:x*cosf(t)+y*sinf(t);
     m.quad(a+last*r,a+p*r,b+p*end,b+last*end,mat);
     last=p;
   }
 }
 void trunk(V a,V b,float r,U mat,float pitch=3.1f,int n=16){
   V run=b-a;float length=len(run);V u=run/length;
   pipe(a,b,r,mat,n);
   int count=std::max(1,int(length/pitch));
   for(int i=0;i<=count;i++){
     V c=a+u*(length*(i+.5f)/(count+1));
     pipe(c-u*.07f,c-u*.012f,r*1.2f+.02f,mat,n);
     pipe(c+u*.012f,c+u*.07f,r*1.2f+.02f,mat,n);
     if(r<.22f)continue;
     V side=unit(cross(u,fabsf(u.y)<.9f?Y:X)),up=cross(side,u);
     for(int k=0;k<8;k++){
       float t=k*PI/4+.2f;
       V p=c+(side*cosf(t)+up*sinf(t))*(r*1.11f+.01f);
       bar(p-u*.1f,p+u*.1f,.045f,DEEP_IRON);
     }
   }
 }
 void wire(V a,V b,float sag,float r=.016f,int n=12,U mat=DEEP_CABLE){
   V last=a;
   for(int i=1;i<=n;i++){
     float t=float(i)/n;
     V p=mix(a,b,t)-Y*(4*sag*t*(1-t));
     hose(last,p,r,r,mat);
     last=p;
   }
 }
 void dangle(V a,float length,float sway,float r=.014f,U mat=DEEP_CABLE){
   V last=a;
   float turn=some(0,2*PI);
   for(int i=1;i<=7;i++){
     float t=i/7.f;
     V p=a+v(cosf(turn)*sway*t*t,-length*t,sinf(turn)*sway*t*t+.05f*sinf(5*t+turn));
     hose(last,p,r,i==7?r*.4f:r,mat);
     last=p;
   }
 }
 void shard(V p,float size,U mat,float flat=1){
   Frame f=level(p,some(0,2*PI)).tilted(v(some(-1,1),.01f,some(-1,1)),some(0,.9f)*flat);
   block(f,rgb(0),v(size*some(.7f,1.6f),size*some(.14f,.6f),size*some(.5f,1.2f)),mat);
 }
 void rubble(V centre,float reach,float height,int count,std::initializer_list<U> stuff,float coarse=.5f){
   auto kinds=stuff.begin();
   for(int i=0;i<count;i++){
     float a=some(0,2*PI),r=sqrtf(d())*reach;
     float h=height*sat(1-r/reach)*some(.2f,1);
     float size=coarse*(.13f+.87f*powf(d(),2.4f));
     tint();
     shard(centre+v(cosf(a)*r,h,sinf(a)*r*1.2f),size,kinds[d.choose(int(stuff.size()))]);
   }
 }
 void rebar(V a,V along,float length){
   V b=a+along*(length*some(.4f,1))+Y*some(-.3f,.1f);
   V c=b+along*some(.05f,.35f)-Y*some(.1f,.7f);
   hose(a,b,.017f,.017f,DEEP_IRON);
   hose(b,c,.017f,.014f,DEEP_IRON);
 }
 void sheet(const Frame& f,float w,float h,U mat=DEEP_SHEET,float pitch=.15f){
   int n=std::max(3,int(w/pitch));
   float curl=some(-.05f,.05f);
   auto p=[&](int i,float y){
     float u=float(i)/n-.5f;
     return f.at(u*w,y*h,(i%2?.022f:-.022f)+curl*(4*u*u)*(y<0?1.f:.4f));
   };
   for(int i=0;i<n;i++){
     m.quad(p(i,-.5f),p(i+1,-.5f),p(i+1,.5f),p(i,.5f),mat);
     m.quad(p(i+1,-.5f)-f.z*.004f,p(i,-.5f)-f.z*.004f,p(i,.5f)-f.z*.004f,p(i+1,.5f)-f.z*.004f,mat);
   }
 }
 void lamp(V p,V size,int which){
   float saved=m.seed;
   m.seed=(which+.5f)/16;
   m.box(p,size,DEEP_LAMP);
   m.seed=saved;
 }
};
}
