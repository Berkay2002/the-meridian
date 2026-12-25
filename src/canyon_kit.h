#pragma once
#include "mesh.h"
#include "view.h"
#include "canyon_layout.h"
#include <algorithm>

namespace canyon {
struct Sight {
 static constexpr int spans=372,rows=42;
 static constexpr float from=-3180,step=10,foot=940,rise=20;
 std::vector<float> size;
 Sight():size(2*spans*rows,1e3f){
   for(int f=984;f<=1908;f+=4){
     Cam a=view(f/24.),b=view(f/24.+.6/48);
     float wide=len(a.r),high=len(a.u);
     for(int side:{0,1})for(int i=0;i<spans;i++)for(int j=0;j<rows;j++){
       V p=v(side?51.f:-51.f,foot+j*rise,from+i*step);
       float x0,y0,x1,y1,depth;
       if(!shown(a,p,x0,y0,depth)||!shown(b,p,x1,y1,depth))continue;
       float blur=hypotf((x1-x0)*wide,(y1-y0)*high)*depth;
       float& best=size[(side*spans+i)*rows+j];
       best=fminf(best,hypotf(depth*high/1080,blur));
     }
   }
 }
 static bool shown(const Cam& c,V p,float& x,float& y,float& depth){
   V d=p-c.o;depth=dot(d,c.f);
   if(depth<8)return false;
   x=dot(d,c.r)/(dot(c.r,c.r)*depth);y=dot(d,c.u)/(dot(c.u,c.u)*depth);
   return fabsf(x)<1.08f&&fabsf(y)<1.08f;
 }
 float at(V p)const{
   int i=int(roundf((p.z-from)/step)),j=int(roundf((p.y-foot)/rise));
   if(i<0||i>=spans||j>=rows)return .9f;
   float below=j<0?-.0024f*j*rise:0;
   return size[((p.x>0?spans:0)+i)*rows+(j<0?0:j)]+below;
 }
};
inline const Sight& sight(){static const Sight map;return map;}

struct Grid {
 U storey,bay;float a,y,w,h;int n,k;
 float mid(int i)const{return a+(i+.5f)*w;}
 float line(int i)const{return a+i*w;}
 float floor(int j)const{return y+j*h;}
 float top()const{return y+k*h;}
 float end()const{return a+n*w;}
};
struct Coat {
 U mat=CANYON_STONE,palette=LIME,tone=16,wet=2;
 Coat shade(int by)const{Coat c=*this;c.tone=U(std::clamp(int(tone)+by,0,31));return c;}
};
struct Bays {
 Coat wall,trim{CANYON_STEEL,SOOT,12,2};
 U storey=1,bay=2,use=HOME,hue=TUNGSTEN,level=4;
 float pier=.8f,sill=.7f,head=.35f,reveal=.6f,proud=.15f,ledge=.3f;
 int panes=2,rails=1;
 float shut=.12f;
 U shutter=CANYON_SHUTTER;
};

inline bool taken(int side,float z0,float z1,float y0,float y1){
 auto meets=[&](float z,float w,float lo,float hi){return z1>z-w&&z0<z+w&&y1>lo&&y0<hi;};
 for(int lot=-23;lot<=2;lot++){V a=serviceLight(lot,side);if(meets(a.z,4.2f,a.y-7,a.y+15))return true;}
 for(int k=0;k<7;k++){V a=steamOutlet(k);if((a.x>0)==(side>0)&&meets(a.z,6.6f,a.y-14,a.y+2))return true;}
 for(int k:{2,8,11})if((k==8?-1:1)==side&&meets(-2390+170.f*k,11,1427,1493))return true;
 return false;
}

struct Kit {
 Mesh& m;int side;Dice d;V o,u,n;

 V at(float a,float y,float e=0)const{return o+u*a+Y*y+n*e;}
 float fine(float a,float y)const{return sight().at(at(a,y));}
 float fine(float a,float b,float y)const{
   return fminf(fine(.5f*(a+b),y),fminf(fine(a,y),fine(b,y)));
 }
 bool clear(float a0,float a1,float y0,float y1)const{
   V p=at(a0,0),q=at(a1,0);
   return !taken(side,fminf(p.z,q.z),fmaxf(p.z,q.z),y0,y1);
 }
 Kit face(V origin,V run,V out)const{return {m,side,Dice{hash32(d.s+U(int(origin.z*7+origin.x*131)))},origin,run,out};}
 bool hidden(V face,V p)const{
   if(face.y<-.6f)return p.y<1437&&p.z<-345;
   bool climb=p.z>-170&&p.z<70;
   return !climb&&-side*face.x<.02f&&face.z>-.02f&&fabsf(face.y)<.05f;
 }
 void plate(V c,V x,V y,V out,U mat){if(!hidden(out,c))m.panel(c,x,y,mat);}
 void slab(V c,V x,V y,V z,U mat){
   V a=unit(x),b=unit(y),e=unit(z);
   plate(c+x,y,z,a,mat);plate(c-x,z,y,-a,mat);
   plate(c+y,z,x,b,mat);plate(c-y,x,z,-b,mat);
   plate(c+z,x,y,e,mat);plate(c-z,y,x,-e,mat);
 }
 void box(float a0,float a1,float y0,float y1,float e0,float e1,U mat){
   slab(at(.5f*(a0+a1),.5f*(y0+y1),.5f*(e0+e1)),u*(.5f*(a1-a0)),Y*(.5f*(y1-y0)),n*(.5f*(e1-e0)),mat);
 }
 void bar(V p,V q,float w,float h,U mat){
   V axis=q-p,t=unit(axis),x=unit(cross(t,fabsf(t.y)<.98f?Y:Z)),y=cross(x,t);
   slab((p+q)*.5f,axis*.5f,x*(.5f*w),y*(.5f*h),mat);
 }
 void bar(V p,V q,float w,U mat){
   if(w>.105f)return bar(p,q,w,w,mat);
   V axis=(q-p)*.5f,t=unit(axis),c=(p+q)*.5f,lane=X*float(-side);
   V view=fabsf(dot(lane,t))>.9f?-Z:lane,a=unit(view-t*dot(view,t)),b=unit(cross(t,a));
   if(b.z>0||(fabsf(b.z)<.1f&&b.y<0))b=-b;
   m.panel(c+a*(.5f*w),axis,b*(.5f*w),mat);m.panel(c+b*(.5f*w),axis,a*(.5f*w),mat);
 }
 void pipe(V p,V q,float r,U mat,int steps=10,float last=-1){
   if(last<0)last=r;
   V t=unit(q-p),x=unit(cross(t,fabsf(t.y)<.98f?Y:X)),y=cross(t,x);
   auto rim=[&](int k){float a=k*2*PI/steps;return x*cosf(a)+y*sinf(a);};
   for(int k=0;k<steps;k++){
     V a=rim(k),b=rim(k+1),out=unit(a+b);
     if(hidden(out,p))continue;
     m.quad(p+a*r,p+b*r,q+b*last,q+a*last,mat);
   }
 }
 void ring(V c,V axis,float r,float w,U mat,int steps=10){
   axis=unit(axis)*(.5f*w);
   V x=unit(cross(axis,fabsf(unit(axis).y)<.98f?Y:X)),y=cross(unit(axis),x);
   auto rim=[&](int k){float a=k*2*PI/steps;return x*cosf(a)+y*sinf(a);};
   for(int k=0;k<steps;k++){
     V a=rim(k)*r,b=rim(k+1)*r;
     if(!hidden(unit(a+b),c))m.quad(c-axis+a,c-axis+b,c+axis+b,c+axis+a,mat);
     for(int s:{-1,1})if(!hidden(unit(axis)*float(s),c))m.tri(c+axis*float(s),c+axis*float(s)+a,c+axis*float(s)+b,mat);
   }
 }
 void disc(V c,V out,float r,U mat,int steps=14){
   V x=unit(cross(out,fabsf(out.y)<.98f?Y:X)),y=cross(out,x);
   for(int k=0;k<steps;k++){
     float a=k*2*PI/steps,b=(k+1)*2*PI/steps;
     m.tri(c,c+(x*cosf(a)+y*sinf(a))*r,c+(x*cosf(b)+y*sinf(b))*r,mat);
   }
 }
 void cable(V p,V q,float sag,float r,int steps=8){
   V last=p;
   for(int k=1;k<=steps;k++){
     float t=float(k)/steps;
     V next=mix(p,q,t)-Y*(4*sag*t*(1-t));
     bar(last,next,r,INK);last=next;
   }
 }

 Grid grid(float a0,float a1,float y0,float y1,U storey,U bay)const{
   float w=canyon::bay(bay),h=canyon::storey(storey);
   int wide=std::max(1,int((a1-a0-.16f)/w)),high=std::max(1,int((y1-y0)/h+.02f));
   float a=roundf((a0+.5f*(a1-a0-wide*w))*32/w)*w/32;
   return {storey,bay,a,roundf(y0*32/h)*h/32,w,h,wide,high};
 }
 static U phase(float x,float cell){float f=x/cell;return U(int(roundf((f-floorf(f))*32)))&31u;}
 float rooms(const Grid& g,U use,U hue,U level)const{
   return pack(Lattice{g.storey,phase(g.y,g.h),g.bay,phase(along(at(g.a,0),n),g.w),use,hue,level});
 }
 float street(const Grid& g,U hue,U level)const{
   bool across=fabsf(u.x)>.5f;V p=at(g.a,0);
   return pack(Lattice{g.storey,phase(g.y,g.h),g.bay,phase(across?p.x:p.z,g.w),U(across),hue,level});
 }
 float coat(const Grid& g,Coat c){
   return pack(Skin{g.storey,phase(g.y,g.h),c.palette,c.tone,U(d.choose(32)),c.wet});
 }
 float plain(Coat c){return pack(Skin{0,0,c.palette,c.tone,U(d.choose(32)),c.wet});}

 Grid facade(float a0,float a1,float y0,float y1,Bays b){
   Grid g=grid(a0,a1,y0,y1,b.storey,b.bay);
   float finest=fine(a0,a1,.5f*(y0+y1)),deep=-b.reveal;
   m.seed=rooms(g,b.use,b.hue,b.level);
   plate(at(.5f*(a0+a1),.5f*(y0+g.top()),deep),u*(.5f*(a1-a0)),Y*(.5f*(g.top()-y0)),n,CANYON_ROOM);
   for(int i=0;i<=g.n;i++){
     float l=i?g.line(i)-.5f*b.pier:a0,r=i<g.n?g.line(i)+.5f*b.pier:a1;
     if(r-l<.05f)continue;
     m.seed=coat(g,b.wall.shade(d.choose(5)-2));
     box(l,r,y0,y1,deep-.05f,b.proud,b.wall.mat);
   }
   for(int j=0;j<=g.k;j++){
     float lo=j?g.floor(j)-b.head:y0,hi=j<g.k?g.floor(j)+b.sill:y1;
     if(hi-lo<.05f)continue;
     m.seed=coat(g,b.wall.shade(d.choose(7)-3));
     box(a0,a1,lo,hi,deep-.05f,0,b.wall.mat);
     if(j<g.k&&b.ledge>0&&finest<.9f){
       m.seed=coat(g,b.trim);
       box(a0,a1,hi-.05f,hi+.13f,deep,b.ledge,b.trim.mat);
     }
   }
   if(finest<.34f){
     m.seed=coat(g,b.trim);
     for(int i=0;i<g.n;i++)for(int k=0;k<b.panes;k++){
       float a=g.line(i)+.5f*b.pier+(g.w-b.pier)*(k+1)/(b.panes+1);
       box(a-.05f,a+.05f,y0,g.top(),deep,deep+.14f,b.trim.mat);
     }
     if(finest<.27f)for(int j=0;j<g.k;j++)for(int k=0;k<b.rails;k++){
       float y=g.floor(j)+b.sill+(g.h-b.sill-b.head)*(b.rails==1?.68f:(k+1.f)/(b.rails+1));
       box(a0,a1,y-.045f,y+.045f,deep,deep+.11f,b.trim.mat);
     }
   }
   if(b.shut>0)for(int j=0;j<g.k;j++)for(int i=0;i<g.n;i++)if(d()<b.shut){
     float drop=d()<.4f?.35f+.4f*d():1.f;
     float hi=g.floor(j+1)-b.head,lo=mix(hi,g.floor(j)+b.sill,drop);
     m.seed=coat(g,{b.shutter,U(d.choose(8)),U(6+d.choose(18)),3});
     plate(at(g.mid(i),.5f*(lo+hi),deep+.2f),u*(.5f*(g.w-b.pier)),Y*(.5f*(hi-lo)),n,b.shutter);
     if(drop<1)plate(at(g.mid(i),lo,deep+.1f),u*(.5f*(g.w-b.pier)),n*.1f,-Y,b.shutter);
   }
   return g;
 }
 void cornice(float a0,float a1,float y,float size,Coat c){
   m.seed=plain(c);
   box(a0-.2f*size,a1,y-.9f*size,y-.45f*size,-.1f,.34f*size,c.mat);
   box(a0-.6f*size,a1,y-.45f*size,y-.12f*size,-.1f,.72f*size,c.mat);
   box(a0-.8f*size,a1,y-.12f*size,y,-.1f,.98f*size,c.mat);
   if(fine(a0,a1,y)<.5f*size)for(float a=a0+.4f*size;a<a1;a+=.8f*size)
     box(a-.17f*size,a+.17f*size,y-.8f*size,y-.45f*size,.1f,.64f*size,c.mat);
 }
};
}
