#pragma once
#include "depths_kit.h"
#include "cavern_layout.h"
#include <vector>

namespace cavern {
using depths::Frame;
using depths::level;

inline float keyed(int skin,float tone){return (skin+.02f+.96f*sat(tone))/SKINS;}

struct Mason : depths::Kit{
 float care,bold=1;
 Mason(Mesh& mesh,U seed,float detail):Kit{mesh,Dice{hash32(seed)}},care(detail){}
 bool chance(float share){return d()<share;}
 void cut(int skin,float a=0,float b=1){m.seed=keyed(skin,some(a,b));}
 void slabOn(const Frame& f,V c,V size,int skin,float a=0,float b=1){cut(skin,a,b);block(f,c,size,CAVERN_MASS);}
 static float wearAt(V p){
   auto cell=[&](float pitch,U salt){return rnd(U(int(floorf(p.x/pitch)))*73856093u^U(int(floorf(p.y/pitch)))*19349663u^U(int(floorf(p.z/pitch)))*83492791u^salt);};
   return cell(17,7)<.34f?.1f:cell(.4f,3);
 }
 void glowAt(V p,float size,int kind){m.seed=(kind+.02f+.96f*wearAt(p))/FITTINGS;m.box(p,rgb(size),CAVERN_LAMP);}

 void lampLine(V a,V b,float pitch,float size,int kind,float lost=.25f){
   int count=int(len(b-a)/pitch),dark=0;
   for(int i=0;i<=count;i++){
     if(dark){dark--;continue;}
     if(chance(lost*.3f)){dark=1+d.choose(5);continue;}
     glowAt(mix(a,b,count?float(i)/count:.5f),size,kind);
   }
 }
 void rope(V a,V b,float sag,float r,int parts=8){
   cut(STEEL,0,.2f);
   auto at=[&](int i){float t=float(i)/parts;return mix(a,b,t)-Y*(4*sag*t*(1-t));};
   V side=unit(cross(b-a,fabsf(b.x-a.x)+fabsf(b.z-a.z)>.2f?Y:X)),up=unit(cross(side,b-a));
   V rim[3]={side*r,side*(-.5f*r)+up*(.87f*r),side*(-.5f*r)-up*(.87f*r)};
   for(int i=0;i<parts;i++){
     V p=at(i),q=at(i+1);
     for(int k=0;k<3;k++)m.quad(p+rim[k],q+rim[k],q+rim[(k+1)%3],p+rim[(k+1)%3],CAVERN_MASS);
   }
 }
 void trail(V a,float length,float r){
   float turn=some(0,2*PI),drift=length*some(.02f,.11f);
   V b=a+v(cosf(turn)*drift,-length,sinf(turn)*drift);
   rope(a,b,-.4f*drift,r,5);
 }
 void column(V a,V b,float r,float end,int skin,int n=10,float lo=0,float hi=1){
   cut(skin,lo,hi);m.tube(a,b,r,end,CAVERN_MASS,n);
 }
 void conduit(V a,V b,float r,float pitch,int n=8){
   float tone=some(0,1);
   m.seed=keyed(STEEL,tone);
   m.tube(a,b,r,r,CAVERN_MASS,n);
   V run=b-a;float length=len(run);
   int joints=int(length/pitch);
   m.seed=keyed(STEEL,sat(tone+some(-.3f,.3f)));
   for(int i=1;i<=joints;i++){
     V c=a+run*((i-.5f)/joints),h=run*(.35f*r/length);
     m.tube(c-h,c+h,r*1.28f,r*1.28f,CAVERN_MASS,n);
   }
 }
 void strut(V a,V b,float w,float lo=0,float hi=.6f){cut(STEEL,lo,hi);bar(a,b,w,CAVERN_MASS);}
 void truss(V a,V b,float high,float wide,int bays,float w){
   V run=unit(b-a),side=unit(cross(run,Y))*(.5f*wide),up=unit(cross(side,run))*(.5f*high);
   for(int s:{-1,1})for(int t:{-1,1})strut(a+side*float(s)+up*float(t),b+side*float(s)+up*float(t),w*1.5f);
   for(int i=0;i<=bays;i++){
     V c=mix(a,b,float(i)/bays),e=mix(a,b,float(std::min(bays,i+1))/bays);
     for(int s:{-1,1}){
       strut(c+side*float(s)-up,c+side*float(s)+up,w);
       if(i<bays&&!chance(.06f))strut(c+side*float(s)+up*(i%2?1.f:-1.f),e+side*float(s)-up*(i%2?1.f:-1.f),w);
     }
     for(int t:{-1,1})strut(c-side+up*float(t),c+side+up*float(t),w);
   }
 }

 void mast(V foot,float high,float wide,int bays,float w){
   V at[4]={v(-wide,0,-wide)*.5f,v(wide,0,-wide)*.5f,v(wide,0,wide)*.5f,v(-wide,0,wide)*.5f};
   for(V c:at)strut(foot+c,foot+c+Y*high,1.5f*w);
   for(int i=0;i<=bays;i++){
     float y=high*i/bays,up=high*std::min(bays,i+1)/bays;
     for(int k=0;k<4;k++){
       V a=foot+at[k],b=foot+at[(k+1)%4];
       strut(a+Y*y,b+Y*y,w);
       if(i<bays&&!chance(.08f))strut((i+k)%2?a+Y*y:b+Y*y,(i+k)%2?b+Y*up:a+Y*up,w);
     }
   }
 }

 void hole(const Frame& f,float x,float y,float w,float h){
   slabOn(f,v(x,y,.02f),v(w,h,.12f),HOLLOW,0,.4f);
   int bits=2+d.choose(4);
   for(int k=0;k<bits;k++){
     float a=x+w*some(-.5f,.5f),drop=h*some(.1f,.45f);
     bool top=chance(.7f);
     slabOn(f,v(a,y+(top?.5f*h-.5f*drop:-.5f*h+.5f*drop),.1f),v(w*some(.05f,.17f),drop,.22f),STONE,0,.7f);
   }
 }
 void balcony(const Frame& f,float x,float y,float w){
   float deep=some(1.6f,3.2f);
   slabOn(f,v(x,y,.5f*deep),v(w,.35f,deep),STONE);
   strut(f.at(x-.5f*w,y+1.1f,deep),f.at(x+.5f*w,y+1.1f,deep),.14f);
   int posts=1+int(w/2.4f);
   for(int k=0;k<=posts;k++)strut(f.at(x-.5f*w+k*w/posts,y,deep),f.at(x-.5f*w+k*w/posts,y+1.1f,deep),.11f);
   for(int s:{-1,1})strut(f.at(x+s*.38f*w,y-2.1f,.1f),f.at(x+s*.38f*w,y,.8f*deep),.3f);
 }
 void cabin(const Frame& f,float x,float y,float w,float h,float deep){
   m.seed=keyed(d.choose(SKINS),d());
   block(f,v(x,y,.5f*deep),v(w,h,deep),CAVERN_WALL);
   slabOn(f,v(x,y+.5f*h+.15f,.5f*deep+.2f),v(w+.9f,.3f,deep+.8f),STEEL);
   slabOn(f,v(x,y-.5f*h-.2f,.5f*deep),v(w+.3f,.4f,deep+.2f),STONE);
   if(chance(.5f))strut(f.at(x,y-.5f*h-some(2,5),.1f),f.at(x,y-.5f*h,.8f*deep),.35f);
 }
 void fittings(const Frame& f,float w,float h){
   int count=int(care*w*h/210);
   for(int k=0;k<count;k++){
     float x=w*some(-.44f,.44f),y=h*some(.04f,.96f),pick=d();
     if(pick<.24f){
       float bw=fminf(.5f*w,some(1.4f,4.6f));
       slabOn(f,v(x,y,.45f),v(bw,some(1.2f,3.1f),some(.7f,1.7f)),STEEL);
     }else if(pick<.4f){
       float run=fminf(h-y,some(9,58)),r=some(.22f,.75f);
       conduit(f.at(x,y,r+.25f),f.at(x,y+run,r+.25f),r,some(7,13),6);
     }else if(pick<.54f)balcony(f,x,y,fminf(.6f*w,some(3,11)));
     else if(pick<.68f)hole(f,x,y,fminf(.6f*w,some(2.5f,9.5f)),some(3.2f,11));
     else if(pick<.82f)cabin(f,x,y,fminf(.6f*w,some(3.4f,9)),some(3.3f,7.2f),some(1.6f,4.6f));
     else if(pick<.92f)slabOn(f,v(x,y,.12f),v(fminf(.7f*w,some(4,15)),some(3.4f,13),.24f),chance(.5f)?STEEL:STONE);
     else{
       float reach=some(2,7);
       strut(f.at(x,y,0),f.at(x,y+.4f*reach,reach),.28f);
       trail(f.at(x,y+.4f*reach,reach),some(4,26),.09f);
     }
   }
 }
 void facade(const Frame& f,float w,float h,int style,float tone){
   if(w<.5f||h<.5f)return;
   float shade=keyed(style,tone+some(-.08f,.08f));
   m.seed=shade;
   if(bold<=1||care<=0)m.panel(f.at(0,.5f*h,0),f.x*(.5f*w),f.y*(.5f*h),CAVERN_WALL);
   if(care<=0)return;
   int bays=std::max(1,int(w/some(6,12)*(.35f+.65f*care)));
   float post=some(.6f,1.3f)*bold,proud=some(.5f,1.5f)*bold,mass=some(0,1),sunk=bold>1?1.5f*bold:0;
   if(bold>1){
     Dice own{hash32(U(m.faces.size())*31u+7u)};
     for(int k=0;k<bays;k++)m.panel(f.at(w*((k+.5f)/bays-.5f),.5f*h,bays>1&&own()<.45f?-sunk:0),f.x*(.5f*w/bays),f.y*(.5f*h),CAVERN_WALL);
   }
   int skin=chance(.45f)?STEEL:STONE;
   for(int k=1;k<bays;k++){
     float x=-.5f*w+w*k/bays,top=h,low=0;
     if(chance(.13f))(chance(.5f)?top:low)=h*some(.2f,.8f);
     if(top-low<1)continue;
     slabOn(f,v(x,.5f*(top+low),.5f*(proud-sunk)),v(post,top-low,proud+sunk),skin,mass-.1f,mass+.1f);
   }
   float step=3.4f*(3+d.choose(5))/(.3f+.7f*care);
   for(float y=step*some(.4f,1);y<h-1;y+=step*some(.8f,1.3f)){
     float left=chance(.12f)?some(0,.6f):0,right=chance(.12f)?some(0,.35f):0;
     slabOn(f,v(.5f*w*(left-right),y,.4f*proud-.5f*sunk),v(w*(1-left-right),some(.5f,1.3f)*bold,.8f*proud+.3f+sunk),skin,mass-.15f,mass+.1f);
   }
   fittings(f,w,h);
 }

 struct Plan{V c;float yaw,hx,hz;int sides;};
 static V corner(const Plan& p,int k,float grown=0){
   float x,z;
   if(p.sides==4){
     x=(k%4==0||k%4==3?-1.f:1.f)*(p.hx+grown);z=(k%4<2?-1.f:1.f)*(p.hz+grown);
   }else{
     float a=2*PI*(k%p.sides+.5f)/p.sides,r=1/cosf(PI/p.sides);
     x=(p.hx+grown)*r*sinf(a);z=(p.hz+grown)*r*cosf(a);
   }
   return p.c+v(x*cosf(p.yaw)+z*sinf(p.yaw),0,z*cosf(p.yaw)-x*sinf(p.yaw));
 }
 static Frame side(const Plan& p,int k,float y,float& width){
   V a=corner(p,k),b=corner(p,k+1),x=b-a,mid=(a+b)*.5f;
   width=len(x);x=x/width;
   V z=cross(Y,x);
   if(dot(z,mid-p.c)<0)z=-z;
   return {mid+Y*y,x,Y,z};
 }
 void deck(const Plan& p,float grown,float y,float thick,int skin,float lo=0,float hi=1){
   cut(skin,lo,hi);
   V middle=p.c+Y*y;
   for(int k=0;k<p.sides;k++){
     V a=corner(p,k,grown)+Y*y,b=corner(p,k+1,grown)+Y*y,drop=Y*thick;
     m.quad(a,b,b-drop,a-drop,CAVERN_MASS);
     m.tri(middle,a,b,CAVERN_MASS);m.tri(middle-drop,b-drop,a-drop,CAVERN_MASS);
   }
 }
 void deckLamps(const Plan& p,float grown,float y,float pitch,float size,int kind){
   if(care<=0)return;
   for(int k=0;k<p.sides;k++)if(!chance(.3f))lampLine(corner(p,k,grown)+Y*y,corner(p,k+1,grown)+Y*y,pitch,size,kind);
 }
 void stage(const Plan& p,float lo,float hi,float tone,float blind=.18f){
   int style=d.choose(SKINS);
   for(int k=0;k<p.sides;k++){
     float width;
     Frame f=side(p,k,lo,width);
     if(chance(blind)){
       slabOn(f,v(0,.5f*(hi-lo),-.05f),v(width,hi-lo,.1f),chance(.6f)?STONE:STEEL,tone-.1f,tone+.1f);
       fittings(f,width,hi-lo);
     }else facade(f,width,hi-lo,style,tone);
     if(care>0&&(p.sides<=8||k%2==0))strut(corner(p,k,.2f)+Y*lo,corner(p,k,.2f)+Y*hi,some(1.1f,2.1f));
   }
 }
 void joists(const Plan& p,float y,int count){
   if(care<=0)return;
   V a=corner(p,0),b=corner(p,1),c=corner(p,p.sides==4?2:p.sides/2+1),e=corner(p,p.sides==4?3:p.sides/2);
   for(int k=0;k<count;k++){
     float t=(k+.5f)/count;
     strut(mix(a,b,t)+Y*(y-.5f),mix(e,c,t)+Y*(y-.5f),some(.7f,1.3f));
   }
 }
 void torn(const Plan& p,float y,float reach){
   int around=int(9+31*care);
   for(int i=0;i<around;i++){
     float t=float(i)*p.sides/around;int k=int(t);
     V a=mix(corner(p,k,-.4f),corner(p,k+1,-.4f),t-k);
     float drop=reach*(.12f+.88f*d()*d()),wide=2.2f*(p.hx+p.hz)*PI/around*some(.5f,1);
     Frame f=level(a+Y*y,p.yaw+some(-.2f,.2f)+(k%2?PI/2:0));
     f=f.tilted(X,some(-.12f,.12f));
     m.seed=keyed(chance(.5f)?STONE:STEEL,d());
     block(f,v(0,-.5f*drop,0),v(wide,drop,some(.5f,1.4f)),CAVERN_MASS);
     if(chance(.5f*care))trail(a+Y*(y-drop),some(3,reach*1.6f),.1f);
   }
   for(int i=0;i<int(6*care);i++)
     strut(p.c+v(p.hx*some(-.6f,.6f),y+2,p.hz*some(-.6f,.6f)),p.c+v(p.hx*some(-.8f,.8f),y-reach*some(.3f,1.1f),p.hz*some(-.8f,.8f)),some(.5f,1.1f));
 }
 void roots(const Plan& p,float y,float spread){
   for(int k=0;k<p.sides;k++){
     float width;
     Frame f=side(p,k,y,width);
     int fins=std::max(1,int(width/(14-8*care)));
     for(int i=0;i<fins;i++){
       float x=width*((i+.5f)/fins-.5f),out=spread*some(.7f,1.2f),down=out*some(1.3f,2.3f);
       cut(chance(.5f)?STEEL:STONE,0,.7f);
       V a=f.at(x-.5f,0,0),b=f.at(x-.5f,0,out),c=f.at(x-.5f,-down,0),wide=f.x*some(.8f,1.5f);
       m.tri(a,b,c,CAVERN_MASS);m.tri(a+wide,c+wide,b+wide,CAVERN_MASS);
       m.quad(b,b+wide,c+wide,c,CAVERN_MASS);
     }
   }
   deck(p,spread*.8f,y,some(2,5),STONE);
   deck(p,spread*.35f,y-some(5,9),some(1.5f,3),STEEL);
 }
};

inline void place(Mesh& dst,const Mesh& part,V o,float yaw,V scale,float shift){
 float c=cosf(yaw),s=sinf(yaw),saved=dst.seed;
 auto at=[&](V p){p=p*scale;return o+v(p.x*c+p.z*s,p.y,p.z*c-p.x*s);};
 for(size_t i=0;i<part.faces.size();i++){
   const Face& f=part.faces[i];
   const V* q=&part.vertices[3*i];
   float skin=floorf(f.seed*SKINS),tone=f.seed*SKINS-skin+shift;
   dst.seed=lit(f.mat)?f.seed:keyed(int(skin),tone-floorf(tone));
   dst.tri(at(q[0]),at(q[1]),at(q[2]),f.mat);
 }
 dst.seed=saved;
}
inline float pierGap(float x,float z){
 float best=1e9f;
 for(int i=0;i<piers;i++){Pier p=pier(i);best=fminf(best,hypotf(x-p.x,z-p.z)-p.r);}
 return best;
}
inline float wellGap(float x,float z){V s=skylight();return hypotf(x-s.x,z-s.z)-skylightR;}


inline float viewGap(float x,float z){
 return fmaxf(fmaxf(-180-z,.67f*(fabsf(x+35)-35)-.74f*(z+180)),hypotf(x+35,z+140)-330);
}

}
