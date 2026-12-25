#pragma once
#include "depths_kit.h"
#include <vector>

namespace depths {
constexpr int trainBulb=PENDANT;
inline void pierce(Mesh& m){
 const float lo[2]={-mouthX,-mouthZ},hi[2]={mouthX,mouthZ};
 size_t n=m.faces.size(),keep=0;
 std::vector<V> added;std::vector<Face> skin;
 for(size_t i=0;i<n;i++){
   V* q=&m.vertices[3*i];
   Face face=m.faces[i];
   bool flat=(face.mat==ROAD||face.mat==CITY)&&fabsf(face.normal.y)>.9f&&!face.smooth;
   float a=fminf(q[0].x,fminf(q[1].x,q[2].x)),b=fmaxf(q[0].x,fmaxf(q[1].x,q[2].x));
   float c=fminf(q[0].z,fminf(q[1].z,q[2].z)),e=fmaxf(q[0].z,fmaxf(q[1].z,q[2].z));
   bool level=fminf(q[0].y,fminf(q[1].y,q[2].y))>-9&&fmaxf(q[0].y,fmaxf(q[1].y,q[2].y))<.1f;
   if(!flat||!level||a>=hi[0]||b<=lo[0]||c>=hi[1]||e<=lo[1]){
     if(keep!=i){for(int k=0;k<3;k++)m.vertices[3*keep+k]=q[k];m.faces[keep]=face;}
     keep++;
     continue;
   }
   std::vector<V> inner(q,q+3);
   for(int side=0;side<4&&!inner.empty();side++){
     auto depth=[&](V p){float w=side<2?p.x:p.z;int axis=side/2;return side%2?w-hi[axis]:lo[axis]-w;};
     std::vector<V> out,in;
     for(size_t k=0;k<inner.size();k++){
       V u=inner[k],w=inner[(k+1)%inner.size()];
       float du=depth(u),dw=depth(w);
       (du>=0?out:in).push_back(u);
       if((du>=0)!=(dw>=0)){
         V p=mix(u,w,du/(du-dw));
         if(side<2)p.x=side%2?hi[0]:lo[0];else p.z=side%2?hi[1]:lo[1];
         out.push_back(p);in.push_back(p);
       }
     }
     for(size_t k=1;k+1<out.size();k++){added.insert(added.end(),{out[0],out[k],out[k+1]});skin.push_back(face);}
     inner=in;
   }
 }
 m.vertices.resize(3*keep);m.faces.resize(keep);
 m.vertices.insert(m.vertices.end(),added.begin(),added.end());
 m.faces.insert(m.faces.end(),skin.begin(),skin.end());
}

struct Well : Kit{
 static constexpr int OPEN=4;
 explicit Well(Mesh& mesh):Kit{mesh,Dice{771903}}{}
 template<class F> void around(float x,float z,float step,F place){
   for(int side=0;side<4;side++){
     bool lengthwise=side<2;
     float s=side%2?1.f:-1.f,span=lengthwise?z:x;
     int n=std::max(1,int(2*span/step+.5f));
     for(int i=0;i<n;i++){
       float t=-span+(i+.5f)*2*span/n;
       V p=lengthwise?v(s*x,0,t):v(t,0,s*z);
       place(p,lengthwise?v(-s,0,0):v(0,0,-s),2*span/n,side,i);
     }
   }
 }
 void mouth(){
   around(mouthX+.24f,mouthZ+.24f,.86f,[&](V p,V in,float w,int,int){
     Frame f=facing(p,in);
     tint();
     block(f,v(some(-.02f,.02f),.08f+some(-.03f,.02f),some(-.03f,0)),v(w-.02f,.3f,.46f),DEEP_STONE);
   });
   around(mouthX,mouthZ,1.3f,[&](V p,V in,float w,int,int){
     Frame f=facing(p,in);
     struct Course{float top,bottom;U mat;float set;};
     for(Course c:{Course{-.03f,-.34f,DEEP_PAVING,0},{-.34f,-.95f,DEEP_STONE,.07f},{-.95f,-1.62f,DEEP_BRICK,.02f},
                   {-1.62f,-1.95f,DEEP_STONE,.1f},{-1.95f,-2.62f,DEEP_BRICK,.05f}}){
       tint();
       float set=c.set+some(0,.05f);
       block(f,v(0,.5f*(c.top+c.bottom),-.4f-set),v(w+.01f,c.top-c.bottom,.8f),c.mat);
     }
     block(f,v(0,-2.68f,-.38f),v(w+.01f,.1f,.7f),DEEP_IRON);
     block(f,v(0,-3.05f,-.5f),v(w+.01f,.68f,.07f),DEEP_IRON);
     block(f,v(0,-3.4f,-.38f),v(w+.01f,.1f,.7f),DEEP_IRON);
     if(d()<.6f){V a=f.at(some(-.5f,.5f),-some(.4f,3),-.06f);rebar(a,in,some(.12f,.5f));}
     if(d()<.35f)dangle(f.at(some(-.4f,.4f),-3.3f,-.1f),some(1.2f,5.5f),.2f);
   });
   const float rx=railX,rz=railZ;
   V corner[4]={v(-rx,0,-rz),v(rx,0,-rz),v(rx,0,rz),v(-rx,0,rz)};
   for(int side=0;side<4;side++){
     V a=corner[side],b=corner[(side+1)%4];
     int n=int(len(b-a)/1.42f);
     V run=(b-a)/float(n),in=unit(cross(Y,b-a))*-1.f;
     for(int i=0;i<n;i++){
       V p=a+run*float(i),q=p+run;
       float lean=some(-.05f,.05f);
       V head=p+Y*1.12f+in*lean;
       tint();
       m.box(p+Y*.04f,v(.2f,.08f,.2f),DEEP_IRON);
       m.tube(p,head,.038f,.032f,DEEP_IRON,8);
       m.drum(head,.07f,.046f,.012f,DEEP_IRON,8);
       bool lost=side==0&&i==2;
       for(float h:{.24f,.62f,1.02f}){
         V u=mix(p,head,h/1.12f),w=q+Y*h+in*some(-.03f,.03f);
         if(lost&&h>.5f){wire(u,w,.17f,.013f,7,DEEP_IRON);continue;}
         m.tube(u,w,h>1?.026f:.017f,h>1?.026f:.017f,DEEP_IRON,7);
       }
       for(int k=1;k<8;k++){
         if(lost||d()<.09f)continue;
         V u=p+run*(k*.125f);
         m.tube(u+Y*.24f,u+Y*1.02f,.009f,.009f,DEEP_IRON,4);
       }
       if((side==1&&i==3)||(side==3&&i==7)){
         Frame f=facing(p+run*.5f+Y*.74f-in*.05f,-in);
         m.seed=.31f;
         block(f,rgb(0),v(.94f,.46f,.018f),DEEP_SIGN);
       }
     }
     m.tube(a+Y*1.1f,a+Y*1.34f,.03f,.03f,DEEP_IRON,8);
     m.drum(a+Y*1.34f,.11f,.055f,.05f,RED,10);
     m.drum(a+Y*1.45f,.03f,.075f,.02f,DEEP_IRON,10);
   }
   tint();
   for(int i=0;i<4;i++){
     float y=-.3f-.19f*i,z=mouthZ-.28f*i-.2f;
     m.box(v(-1.75f,y,z),v(1.7f,.07f,.31f),DEEP_STONE);
   }
   bar(v(-2.62f,-.1f,mouthZ),v(-2.62f,-1.15f,mouthZ-1.3f),.12f,DEEP_IRON);
   bar(v(-.88f,-.1f,mouthZ),v(-.88f,-1.15f,mouthZ-1.3f),.12f,DEEP_IRON);
 }
 void wall(V centre,V out,float width,float top,float bottom,U mat){wall(centre,out,width,top,bottom,mat,[](V){return false;});}
 template<class F> void wall(V centre,V out,float width,float top,float bottom,U mat,F open){
   Frame f=facing(centre,out);
   int rows=std::max(1,int((top-bottom)/1.3f+.5f)),cols=std::max(1,int(width/2.3f+.5f));
   float h=(top-bottom)/rows,w=width/cols;
   for(int r=0;r<rows;r++)for(int c=0;c<cols;c++){
     tint();
     float shift=some(-.05f,.03f),x=(c+.5f)*w-.5f*width,y=bottom+(r+.5f)*h;
     constexpr int parts=3;
     auto at=[&](int i,int j){return v(x+w*((i+.5f)/parts-.5f),y+h*((j+.5f)/parts-.5f),-.3f+shift);};
     int gone=0;
     for(int i=0;i<parts*parts;i++){V q=at(i%parts,i/parts);gone+=open(f.at(q.x,q.y,0));}
     if(!gone){block(f,v(x,y,-.3f+shift),v(w+.01f,h+.01f,.6f),mat);continue;}
     for(int i=0;i<parts*parts;i++){V q=at(i%parts,i/parts);if(!open(f.at(q.x,q.y,0)))block(f,q,v(w/parts+.01f,h/parts+.01f,.6f),mat);}
   }
 }
 void soffit(){
   for(int s:{-1,1}){
     slab(v(s>0?mouthX+.05f:-wellX-.6f,-3.72f,-wellZ-.6f),v(s>0?wellX+.6f:-mouthX-.05f,-3.42f,wellZ+.6f),DEEP_STONE);
     slab(v(-mouthX-.1f,-3.72f,s>0?mouthZ+.05f:-wellZ-.6f),v(mouthX+.1f,-3.42f,s>0?wellZ+.6f:-mouthZ-.05f),DEEP_STONE);
     for(float x:{mouthX+.5f,mouthX+2.2f}){
       girder(v(s*x,-4.2f,-wellZ),v(s*x,-4.2f,wellZ),.34f,.96f);
     }
     girder(v(-wellX,-4.1f,s*(mouthZ+.5f)),v(wellX,-4.1f,s*(mouthZ+.5f)),.32f,.8f);
     for(int i=-4;i<=4;i++)if(fabsf(i*2.4f)<mouthZ)bar(v(s*(mouthX+.5f),-4.6f,i*2.4f),v(s*wellX,-4.6f,i*2.4f),.22f,DEEP_IRON);
   }
 }
 void girder(V a,V b,float w,float h,U mat=DEEP_IRON){
   V u=unit(b-a);
   Frame f=facing((a+b)*.5f,unit(cross(u,fabsf(u.y)<.9f?Y:X)));
   Frame g{f.o,u,cross(f.z,u),f.z};
   float n=len(b-a);
   block(g,rgb(0),v(n,h,.09f*w),mat);
   for(int s:{-1,1})block(g,v(0,s*h*.5f,0),v(n,.075f*h,w),mat);
   int stiff=int(n/1.7f);
   for(int i=0;i<=stiff;i++)block(g,v((i-.5f*stiff)*n/(stiff+.6f),0,0),v(.05f,h*.9f,w*.86f),mat);
 }
 void services(){
   float top=-3.7f,bottom=-13.4f;
   constexpr float marketSees=-7.857f;
   wall(v(0,0,wellZ),-Z,2*wellX,marketSees,bottom,DEEP_STONE);
   wall(v(0,0,wellZ),-Z,2*wellX,top,marketSees,DEEP_BRICK);
   wall(v(0,0,-wellZ),Z,2*wellX,top,bottom,DEEP_STONE);
   for(int s:{-1,1})wall(v(s*wellX,0,0),X*float(-s),2*wellZ,top,bottom,DEEP_STONE);
   for(int i=0;i<7;i++){
     float r=some(.09f,.4f),y=-5.6f-i*1.04f+some(-.2f,.2f);
     tint();
     trunk(v(-wellX,y,wellZ-r-some(.1f,.35f)),v(wellX,y+some(-.12f,.12f),wellZ-r-.2f),r,DEEP_IRON,2.4f,14);
   }
   for(int s:{-1,1})for(int i=0;i<6;i++){
     float r=some(.07f,.3f),y=-5.2f-i*1.27f+some(-.3f,.3f);
     tint();
     trunk(v(s*(wellX-r-.12f),y,-wellZ),v(s*(wellX-r-.12f),y+some(-.2f,.2f),wellZ),r,DEEP_IRON,2.9f,12);
   }
   for(int s:{-1,1})for(int i=0;i<3;i++){
     V p=v(s*(wellX-.9f),some(-8.5f,-6),-6.f+5.6f*i);
     tint();
     trunk(p+Y*2.5f,p,.29f,DEEP_IRON,1.3f,14);
     m.tube(p,p+v(-s*.36f,-.32f,0),.29f,.31f,DEEP_IRON,14);
     m.tube(p+v(-s*.4f,-.5f,0),p+v(-s*.52f,-19,0),.05f,.13f,DEEP_WATER,6);
   }
   for(int i=0;i<16;i++){
     float z=some(3.4f,wellZ-1);
     wire(v(-wellX+.3f,some(-6,-4.8f),z),v(wellX-.3f,some(-9,-4.8f),z+some(-1.6f,1.6f)),some(.6f,3.3f),some(.012f,.045f),14);
   }
   for(int s:{-1,1})for(int i=0;i<13;i++)
     dangle(v(s*some(mouthX+.2f,wellX-.6f),-4.7f,some(-9.5f,9.5f)),some(1.5f,8),some(.1f,.7f),some(.01f,.03f));
 }
 void window(const Frame& f,float w,float h,int kind){
   tint(.3f,.9f);
   for(int s:{-1,1})block(f,v(s*(.5f*w+.14f),.5f*h,.08f),v(.28f,h+.1f,.34f),DEEP_STONE);
   block(f,v(0,-.12f,.16f),v(w+.72f,.2f,.5f),DEEP_STONE);
   for(int i=0;i<7;i++){
     float a=PI*(i+.5f)/7;
     Frame g=f.moved(-cosf(a)*(.5f*w+.13f),h+sinf(a)*.55f,.09f).tilted(Z,PI/2-a);
     block(g,rgb(0),v(.5f*w*.48f+.06f,.3f,.36f),DEEP_STONE);
   }
   tint();
   if(kind==OPEN)return;
   if(kind==0){
     block(f,v(0,.5f*h+.15f,-.14f),v(w,h+.7f,.2f),DEEP_BRICK);
   }else if(kind==1){
     block(f,v(0,.5f*h,-.17f),v(w,h+.6f,.06f),DEEP_PLATE);
     for(int k:{-1,1})for(int j=0;j<7;j++)m.box(f.at(k*(.5f*w-.12f),.25f+j*h/6.6f,-.1f),v(.07f,.07f,.07f),DEEP_IRON);
     block(f,v(0,h*.52f,-.12f),v(w,.13f,.06f),DEEP_IRON);
   }else{
     block(f,v(0,.5f*h,-.55f),v(w,h+.6f,.04f),DEEP_SHADE);
     for(int j=0;j<5;j++){
       tint();
       Frame g=f.moved(some(-.1f,.1f),.3f+j*h/4.7f,-.05f).tilted(Z,some(-.14f,.14f));
       block(g,rgb(0),v(w+some(-.2f,.24f),some(.2f,.36f),.045f),DEEP_TIMBER);
     }
     if(kind==3){
       V a=f.at(0,h*.9f,.1f);
       for(int j=0;j<8;j++){
         float t=j/8.f,u=t+.125f;
         auto rag=[&](float x,float s){return f.at(x*(1-.4f*s)+.2f*sinf(3*s),h*.9f-1.9f*s,.12f+.5f*s*s+.07f*sinf(9*x+4*s));};
         for(int k=0;k<5;k++){
           float x=(k-2.5f)*.16f;
           m.quad(rag(x,t),rag(x+.16f,t),rag(x+.16f,u),rag(x,u),DEEP_RAG);
         }
       }
     }
   }
 }
 void sealed(){
   float top=-13.4f,bottom=-26.6f;
   struct Side{V c,out;float w;int n;};
   for(Side s:{Side{v(0,0,wellZ),-Z,2*wellX,4},{v(0,0,-wellZ),Z,2*wellX,4},
               {v(-wellX,0,0),X,2*wellZ,6},{v(wellX,0,0),-X,2*wellZ,6}}){
     bool watched=s.c.z>0;
     wall(s.c-s.out*.35f,s.out,s.w,top,bottom,DEEP_PLASTER,[&](V p){return watched&&p.x>0&&p.x<2.3f&&p.y>-25.f&&p.y<-21.6f;});
     Frame f=facing(s.c,s.out);
     for(float y:{top,-20.1f,bottom}){
       tint(.2f,.7f);
       block(f,v(0,y,.1f),v(s.w,.34f,.62f),DEEP_STONE);
       block(f,v(0,y+.24f,.02f),v(s.w,.16f,.42f),DEEP_STONE);
     }
     for(int row=0;row<2;row++)for(int i=0;i<s.n;i++){
       float x=((i+.5f)/s.n-.5f)*s.w;
       int kind=d.choose(8);
       bool lit=watched&&row&&i==1;
       window(f.moved(x,(row?bottom:-20.1f)+1.15f,0),1.42f,3.5f,lit?OPEN:kind<3?0:kind<5?1:kind==7?3:2);
       if(d()<.4f&&!lit)for(int k=0;k<6;k++)m.tube(f.at(x-.75f+.3f*k,(row?bottom:-20.1f)+1.02f,.42f),f.at(x-.75f+.3f*k,(row?bottom:-20.1f)+1.8f,.42f),.012f,.012f,DEEP_IRON,4);
     }
   }
   for(int s:{-1,1})for(int i=0;i<4;i++){
     V p=v(s*(wellX-.32f),top,some(-9,9));
     tint();
     trunk(p,p+Y*(bottom-top),some(.06f,.15f),DEEP_IRON,2.6f,9);
   }
 }
 void mannequin(V p,float yaw,float tilt,bool arm){
   Frame f=level(p,yaw).tilted(Z,tilt);
   m.seed=.93f;
   auto limb=[&](V a,V b,float r,float q){m.tube(f.at(a.x,a.y,a.z),f.at(b.x,b.y,b.z),r,q,DEEP_FLESH,10);};
   for(int s:{-1,1}){limb(v(s*.08f,.86f,0),v(s*.1f,.46f,.02f),.078f,.05f);limb(v(s*.1f,.46f,.02f),v(s*.1f,.05f,0),.052f,.034f);}
   limb(v(0,.84f,0),v(0,1.06f,0),.13f,.1f);limb(v(0,1.06f,0),v(0,1.36f,0),.1f,.155f);
   limb(v(0,1.36f,0),v(0,1.44f,0),.155f,.05f);limb(v(0,1.42f,0),v(0,1.52f,0),.045f,.045f);
   limb(v(0,1.5f,.01f),v(0,1.62f,.02f),.07f,.092f);limb(v(0,1.62f,.02f),v(0,1.74f,.01f),.092f,.05f);
   limb(v(-.18f,1.36f,0),v(-.23f,1.08f,.03f),.045f,.036f);limb(v(-.23f,1.08f,.03f),v(-.2f,.84f,.13f),.036f,.025f);
   if(arm){limb(v(.18f,1.36f,0),v(.27f,1.13f,.1f),.045f,.036f);limb(v(.27f,1.13f,.1f),v(.24f,1.33f,.33f),.036f,.024f);}
 }
 void shops(){
   float top=-26.6f,bottom=wallEnd;
   for(int s:{-1,1}){
     float x=s*wellX;
     slab(v(s>0?wellX:-wellX-4.5f,bottom-.5f,-wellZ),v(s>0?wellX+4.5f:-wellX,bottom,wellZ),DEEP_STONE);
     slab(v(s>0?wellX:-wellX-4.5f,-33.4f,-wellZ),v(s>0?wellX+4.5f:-wellX,-32.9f,wellZ),DEEP_STONE);
     wall(v(s*(wellX+4.4f),0,0),X*float(-s),2*wellZ,top,bottom,DEEP_PLASTER);
     for(int i=0;i<=5;i++){
       V p=v(x+s*.35f,0,-wellZ+i*2*wellZ/5.f);
       tint(.2f,.8f);
       for(float y:{-33.f,bottom}){
         m.box(p+Y*(y+.35f),v(.98f,.7f,.98f),DEEP_STONE);
         m.drum(p+Y*(y+.7f),4.6f,.36f,.31f,DEEP_STONE,14);
         m.box(p+Y*(y+5.5f),v(.95f,.5f,.95f),DEEP_STONE);
       }
       if(i==5)continue;
       for(float y:{-33.f,bottom}){
         bool lost=d()<.34f;
         for(int k=1;k<11;k++){
           if(lost&&k>3&&k<8)continue;
           V q=p+Z*(k*.4f)+Y*y;
           m.tube(q,q+Y*.95f,.026f,.026f,DEEP_IRON,6);
         }
         if(lost)rebar(p+Z*1.6f+Y*(y+.9f),Z,1.1f);
         else bar(p+Y*(y+.98f),p+Z*4.4f+Y*(y+.98f),.09f,DEEP_IRON);
       }
       if(d()<.5f)slab(v(s*(wellX+4.05f)-.05f,bottom,p.z+.9f),v(s*(wellX+4.05f)+.05f,bottom+2.6f,p.z+2.1f),DEEP_SHADE);
     }
     girder(v(x,-27.2f,-wellZ),v(x,-27.2f,wellZ),.5f,1.1f);
     girder(v(x,-33.4f,-wellZ),v(x,-33.4f,wellZ),.46f,.8f);
   }
   wall(v(0,0,-wellZ),Z,2*wellX,top,bottom+1.5f,DEEP_PLASTER);
   for(int i=0;i<8;i++)rebar(v(-6+1.7f*i,bottom+1.6f+some(-.2f,.6f),-wellZ+.1f),-Y,some(.6f,1.9f));
   Frame f=facing(v(0,-39.2f,wellZ+2.6f),-Z);
   slab(v(-wellX,-39.7f,wellZ-.1f),v(wellX,-39.2f,wellZ+6),DEEP_STONE);
   slab(v(-wellX,-32.4f,wellZ-.1f),v(wellX,-31.9f,wellZ+6),DEEP_STONE);
   girder(v(-wellX,-32.7f,wellZ),v(wellX,-32.7f,wellZ),.5f,.9f);
   wall(v(0,0,wellZ),-Z,2*wellX,top,-31.9f,DEEP_PLASTER);
   for(int i=0;i<3;i++)window(facing(v(-4.4f+4.4f*i,-31.f,wellZ-.02f),-Z),1.5f,2.6f,i==1?3:2);
   for(int s:{-1,1})wall(v(s*wellX,0,wellZ+3),X*float(-s),6,-32,-39.4f,DEEP_PLASTER);
   wall(v(0,0,wellZ+6),-Z,2*wellX,-32,-39.4f,DEEP_PLASTER);
   tint();
   block(f,v(0,5.35f,.2f),v(11.6f,1.25f,.3f),DEEP_LIVERY);
   m.seed=.62f;
   block(f,v(-.35f,5.36f,.38f),v(9.9f,.92f,.05f),DEEP_SIGN);
   tint();
   for(float x:{-5.7f,-1.35f,1.35f,5.7f})block(f,v(x,2.35f,.1f),v(.3f,4.8f,.34f),DEEP_TIMBER);
   for(int s:{-1,1}){
     block(f,v(s*3.5f,.34f,.05f),v(4.2f,.7f,.3f),DEEP_TIMBER);
     block(f,v(s*3.5f,3.95f,.04f),v(4.2f,.14f,.14f),DEEP_TIMBER);
     block(f,v(s*3.5f,.72f,-.9f),v(4.2f,.08f,1.7f),DEEP_TIMBER);
     for(int k=-1;k<=1;k++)block(f,v(s*3.5f+k*1.05f,2.6f,.04f),v(.06f,3.8f,.08f),DEEP_TIMBER);
     for(int k=0;k<4;k++)for(int j=0;j<3;j++){
       if(d()<.45f)continue;
       V a=f.at(s*3.5f+(k-1.5f)*1.05f-.5f,.75f+j*1.05f,.03f),u=f.x*1.f,w=f.y*1.03f;
       V tip=a+u*some(.3f,1)+w*some(.3f,1);
       m.tri(a,a+u,tip,DEEP_GLASS);m.tri(a,tip,a+w,DEEP_GLASS);
     }
   }
   mannequin(f.at(-3.1f,.76f,-.75f),PI+.32f,.03f,true);
   mannequin(f.at(-4.6f,.76f,-1.05f),PI-.5f,-.11f,false);
   mannequin(f.at(3.9f,.8f,-.7f),PI-.15f,.36f,false);
   block(f.moved(0,0,0),v(.35f,2.f,-.6f),v(1.5f,4,.07f),DEEP_TIMBER);
   for(int i=0;i<9;i++)if(i<3||i>6)m.tube(v(-6.6f+1.6f*i,-39.2f,wellZ+.1f),v(-6.6f+1.6f*i,-38.2f,wellZ+.1f),.03f,.03f,DEEP_IRON,6);
   bar(v(-6.9f,-38.2f,wellZ+.1f),v(-3.f,-38.2f,wellZ+.1f),.09f,DEEP_IRON);
   bar(v(-3.f,-38.2f,wellZ+.1f),v(-1.2f,-39.7f,wellZ-.6f),.08f,DEEP_IRON);
   rubble(v(1.5f,-39.2f,wellZ+1.4f),2.1f,.5f,60,{DEEP_STONE,DEEP_TIMBER,DEEP_RUBBLE},.45f);
 }
 void carriage(const Frame& g){
   const float L=11.4f,W=2.9f,H=3.3f;
   auto skin=[&](float x0,float x1,float y0,float y1,float z,U mat){
     block(g,v(.5f*(x0+x1),.5f*(y0+y1),z),v(x1-x0,y1-y0,.09f),mat);
   };
   float nose=4.9f,tail=nose-L;
   for(int s:{-1,1}){
     float z=s*.5f*W;
     m.seed=.44f;
     skin(tail,nose,0,1.12f,z,DEEP_LIVERY);
     skin(tail,nose,2.28f,H,z,DEEP_LIVERY);
     block(g,v(.5f*(tail+nose),1.18f,z*1.035f),v(L,.09f,.06f),DEEP_IRON);
     block(g,v(.5f*(tail+nose),2.26f,z*1.035f),v(L,.07f,.06f),DEEP_IRON);
     for(int i=0;i<=8;i++){
       float x=tail+i*L/8;
       block(g,v(x,1.7f,z),v(.2f,1.2f,.1f),DEEP_LIVERY);
       if(i<8&&d()<.68f){
         V a=g.at(x+.1f,1.14f,z),u=g.x*(L/8-.2f),w=g.y*1.1f,tip=a+u*some(.2f,.8f)+w*some(.3f,1);
         m.tri(a,a+u,tip,DEEP_GLASS);m.tri(a,tip,a+w,DEEP_GLASS);
       }
     }
     for(int b:{0,1}){
       float x=b?nose-2.1f:tail+2.1f;
       for(int k:{-1,1}){V c=g.at(x+k*.95f,-.55f,s*.74f);m.tube(c-g.z*.07f,c+g.z*.07f,.44f,.44f,DEEP_IRON,18);}
       block(g,v(x,-.42f,s*.9f),v(2.7f,.24f,.16f),DEEP_IRON);
     }
   }
   block(g,v(.5f*(tail+nose),-.06f,0),v(L,.22f,W),DEEP_IRON);
   block(g,v(.5f*(tail+nose),H+.04f,0),v(L,.14f,W-.5f),DEEP_IRON);
   for(int s:{-1,1})block(g.moved(.5f*(tail+nose),H-.08f,s*(.5f*W-.2f)).tilted(X,-s*.7f),rgb(0),v(L,.1f,.5f),DEEP_LIVERY);
   for(int i=0;i<4;i++)block(g,v(tail+1.6f+2.7f*i,H+.2f,0),v(1.5f,.24f,1.3f),DEEP_IRON);
   m.seed=.44f;
   block(g,v(nose,.7f,0),v(.12f,1.5f,W),DEEP_LIVERY);
   block(g,v(nose,2.95f,0),v(.12f,.72f,W),DEEP_LIVERY);
   for(float z:{-1.38f,-.46f,.46f,1.38f})block(g,v(nose,1.95f,z),v(.12f,1.4f,.13f),DEEP_LIVERY);
   m.seed=.2f;
   block(g,v(nose+.07f,2.86f,0),v(.05f,.34f,1.7f),DEEP_SIGN);
   for(int s:{-1,1}){V c=g.at(nose+.05f,.72f,s*1.02f);m.tube(c,c+g.x*.09f,.17f,.19f,DEEP_IRON,14);m.tube(c+g.x*.05f,c+g.x*.06f,.15f,.15f,DEEP_GLASS,14);}
   m.tube(g.at(nose,-.1f,0),g.at(nose+.75f,-.2f,.05f),.13f,.09f,DEEP_IRON,8);
   for(int i=0;i<9;i++)for(int s:{-1,1}){
     block(g,v(tail+.9f+i*1.2f,.52f,s*1.04f),v(.95f,.12f,.62f),DEEP_LIVERY);
     block(g,v(tail+.5f+i*1.2f,.85f,s*1.04f),v(.1f,.72f,.62f),DEEP_LIVERY);
     m.tube(g.at(tail+.9f+i*1.2f,.1f,s*.7f),g.at(tail+.9f+i*1.2f,H,s*.7f),.018f,.018f,DEEP_IRON,6);
   }
 }
 void train(){
   Frame f=facing(v(7.2f,-46.8f,4.7f),Z).tilted(Z,.16f);
   Frame g{f.o,-X,Y,cross(-X,Y)};
   g=g.tilted(Z,-.17f).tilted(X,-.5f);
   carriage(g);
   lamp(trainLamp()+Y*.12f,v(.5f,.07f,.14f),trainBulb);
   for(int k:{-1,1}){
     girder(v(1.6f+some(-.5f,.4f),-48.1f,4.7f+k*.78f),v(16,-46.9f,4.7f+k*.78f),.3f,.62f);
     bar(v(.9f+.5f*k,-48.6f,4.7f+k*.72f),v(16,-46.65f,4.7f+k*.72f),.11f,DEEP_IRON);
   }
   for(int i=0;i<11;i++)block(level(v(3.4f+i*1.05f,-47.9f+.075f*i,4.7f),.02f),rgb(0),v(.26f,.17f,2.6f),DEEP_TIMBER);
   for(int k:{-1,1})trunk(v(wellX+.4f,-49,4.7f+k*2.1f),v(wellX+.4f,-41,4.7f+k*2.1f),.2f,DEEP_IRON,2,10);
 }
 float edge(float z,int s,int tier)const{
   float a=z*.83f+tier*3.7f+s;
   return tearX+1.25f*sinf(a)+.8f*sinf(2.37f*a+1.1f)+.55f*rnd(U(int(z*1.7f+300)*17+tier*5+s));
 }
 struct Flat{int side;float a,b,floor,ceiling;int look;};
 static constexpr float tubeY=-46.3f,tubeZ=4.7f,tubeR=3.3f;
 static constexpr Flat flats[5]={{-1,-10.4f,-4.2f,-61.5f,-56.8f,0},{-1,3.6f,10.2f,-71.6f,-66.9f,1},{1,-10.4f,-4.6f,-56.5f,-51.8f,2},{1,-10.4f,-3.8f,-71.6f,-66.9f,3},{1,2.6f,9.8f,-61.5f,-56.8f,1}};
 bool tornOpen(int s,V p)const{
   if(hypotf(p.z-tubeZ,p.y-tubeY)<tubeR+.1f)return true;
   for(const Flat& a:flats)if(a.side==s&&p.z>a.a&&p.z<a.b&&p.y>a.floor&&p.y<a.ceiling)return true;
   return false;
 }
 void lowerWalls(){
   for(int s:{-1,1})wall(v(s*wellX,0,0),X*float(-s),2*wellZ,wallEnd,vault,DEEP_BRICK,[&](V p){return tornOpen(s,p);});
   for(int s:{-1,1})for(int i=0;i<3;i++){
     tint();
     trunk(v(s*(wellX-.5f),wallEnd-1,-8.f+7.5f*i),v(s*(wellX-.5f),vault-1,-8.f+7.5f*i),some(.16f,.34f),DEEP_ARMOUR,3.3f,12);
   }
   for(float y:{-51.4f,-61.5f,-71.6f}){
     for(int s:{-1,1})girder(v(s*(wellX-.1f),y,-wellZ),v(s*(wellX-.1f),y,wellZ),.4f,.9f);
   }
 }
 static constexpr float brokenLow=-17,brokenHigh=-wellZ,brokenEdge=9.4f;
 static bool broken(int s,int tier,float z){return s<0&&tier==1&&z>brokenLow-.5f&&z<brokenHigh+.5f;}
 void storey(int s,float y,int tier){
   const float outer=14.5f;
   for(float z=-51;z<-wellZ-.01f;z+=1.f){
     bool bare=broken(s,tier,z)&&broken(s,tier,z+1);
     float a=bare?brokenEdge:edge(z,s,tier),b=bare?brokenEdge:edge(z+1,s,tier);
     tint();
     V p=v(s*a,y,z),q=v(s*b,y,z+1),r=v(s*outer,y,z+1),t=v(s*outer,y,z),down=-Y*.46f;
     m.quad(p,q,r,t,DEEP_TILE);
     m.quad(p+down,q+down,r+down,t+down,DEEP_STONE);
     m.quad(p,q,q+down,p+down,DEEP_STONE);
     for(int k=0;k<2;k++)if(d()<.62f)rebar(mix(p,q,d())-Y*some(.08f,.4f),v(-s,0,some(-.3f,.3f)),some(.3f,1.5f));
     if(d()<.24f)dangle(mix(p,q,.5f)-Y*.4f,some(1,5),some(.1f,.5f),.02f);
     if(d()<.3f)shard(mix(p,q,.5f)+v(s*some(.2f,1.2f),.1f,0),some(.2f,.55f),DEEP_RUBBLE);
   }
   for(int i=0;i<4;i++){
     float z=-46.5f+10.2f*i;
     girder(v(s*(edge(z,s,tier)-some(-.4f,.7f)),y-.75f,z),v(s*outer,y-.75f,z),.34f,.58f,DEEP_ARMOUR);
   }
   wall(v(s*outer,0,-31),X*float(-s),41,y+9.6f,y-.4f,DEEP_PLASTER);
   for(int i=0;i<5;i++){
     float z=-48.4f+7.6f*i+some(-.9f,.9f),in=edge(z,s,tier)+some(.3f,1.4f);
     Frame f=facing(v(s*.5f*(in+outer),y,z),Z);
     float w=outer-in,h=9.2f;
     m.seed=rnd(U(tier*31+i*7+(s>0)));
     block(f,v(-s*0.f,h-3.3f,0),v(w,6.6f,.2f),DEEP_PLASTER);
     float gap=some(1.3f,w-2.2f);
     block(f,v(-.5f*w+.5f*(gap-.55f),1.3f,0),v(gap-.55f,2.65f,.2f),DEEP_PLASTER);
     block(f,v(.5f*w-.5f*(w-gap-.55f),1.3f,0),v(w-gap-.55f,2.65f,.2f),DEEP_PLASTER);
     for(int k:{-1,1})block(f,v(-.5f*w+gap+k*.55f,1.35f,0),v(.12f,2.7f,.28f),DEEP_TIMBER);
   }
   for(int i=0;i<6;i++){
     float z=some(-46,-15),x=s*(edge(z,s,tier)+some(.6f,1.6f));
     if(s>0&&tier==2&&z>-18)x=13.2f;
     furniture(v(broken(s,tier,z)?-brokenEdge-1.2f:x,y,z),d.choose(5),some(0,2*PI));
   }
 }
 void furniture(V p,int kind,float yaw){
   Frame f=level(p,yaw);
   tint();
   if(kind==0){
     for(int s:{-1,1}){
       for(int k:{-1,1})block(f,v(s*.98f,.4f,k*.42f),v(.05f,.85f,.05f),DEEP_IRON);
       for(int k=-2;k<=2;k++)m.tube(f.at(s*.98f,.3f,k*.17f),f.at(s*.98f,.8f,k*.17f),.012f,.012f,DEEP_IRON,5);
       bar(f.at(s*.98f,.82f,-.42f),f.at(s*.98f,.82f,.42f),.045f,DEEP_IRON);
     }
     block(f,v(0,.38f,0),v(1.95f,.16f,.86f),DEEP_RAG);
   }else if(kind==1){
     block(f,v(0,.46f,0),v(.44f,.05f,.44f),DEEP_TIMBER);
     for(int a:{-1,1})for(int b:{-1,1})block(f,v(a*.19f,.23f,b*.19f),v(.045f,.46f,.045f),DEEP_TIMBER);
     for(int a:{-1,1})block(f,v(a*.19f,.76f,-.2f),v(.045f,.6f,.04f),DEEP_TIMBER);
     for(int a=0;a<3;a++)block(f,v(0,.66f+.15f*a,-.2f),v(.38f,.07f,.025f),DEEP_TIMBER);
   }else if(kind==2){
     block(f,v(0,1.02f,0),v(1.2f,2.04f,.6f),DEEP_TIMBER);
     block(f.moved(-.3f,1.02f,.31f).tilted(Y,.7f),v(.28f,0,0),v(.56f,1.9f,.035f),DEEP_TIMBER);
   }else if(kind==3){
     m.drum(f.o+Y*.12f,.5f,.3f,.42f,DEEP_FLESH,14,1.9f);
     m.drum(f.o+Y*.56f,.075f,.45f,.45f,DEEP_FLESH,14,1.85f);
   }else{
     Frame g=f.moved(0,.3f,0).tilted(X,1.5f);
     block(g,v(0,0,0),v(1.3f,.05f,.8f),DEEP_TIMBER);
     for(int a:{-1,1})for(int b:{-1,1})block(g,v(a*.55f,-.35f,b*.3f),v(.06f,.7f,.06f),DEEP_TIMBER);
   }
 }
 void tear(){
   for(int tier=0;tier<3;tier++)for(int s:{-1,1})storey(s,-51.5f-10.1f*tier,tier);
   wall(v(0,0,-52),Z,30,wallEnd,vaultTop,DEEP_BRICK);
   slab(v(-15,wallEnd-.2f,-52.5f),v(15,wallEnd+1.2f,-wellZ-.6f),DEEP_STONE);
   for(int i=0;i<5;i++)girder(v(-14,wallEnd-.7f,-48.f+8*i),v(14,wallEnd-.7f,-48.f+8*i),.4f,.8f);
   for(int i=0;i<13;i++){
     float z=some(-47,-21);
     wire(v(-some(7,11),some(-58,-44),z),v(some(7,11),some(-58,-44),z-some(0,3)),some(.5f,2),.02f,12);
   }
 }
 static constexpr float fissureX=6,fissureLow=-24,fissureHigh=-12;
 static float crack(int i,float z){
   if(i)return .1f+.2f*sinf(1.1f*z+2)+.12f*sinf(2.7f*z);
   return -3.75f+.45f*sinf(.9f*z)+.22f*sinf(2.3f*z+1);
 }
 static float gape(int i,float z){
   float u=sat((z-fissureLow)/(fissureHigh-fissureLow));
   return i?.52f*powf(1-u,1.15f)-.02f:.74f*powf(1-u,1.4f)-.03f;
 }
 static bool fallen(float x,float z){
   if(fabsf(x)>fissureX||z<fissureLow||z>fissureHigh)return false;
   for(int i=0;i<2;i++)if(fabsf(x-crack(i,z))<gape(i,z)+.15f)return true;
   return x<-.5f&&fabsf(z+16.75f)<.42f;
 }
 void ragged(){
   for(int s:{-1,1})for(int i=0;i<9;i++){
     float z=tearLow+i*2.4f;
     V a=v(s*(tearX+.4f),vault-.5f,z);
     bool besideGlide=s<0&&z<-30;
     dangle(a,some(2,10)*(besideGlide?.35f:1.f),some(.2f,1.1f),some(.012f,.03f));
     if(d()<.6f)rebar(a,v(-s,-.5f,some(-.4f,.4f)),some(.8f,2.4f));
   }
 }
 void vaultPlates(){
   const float step=3;
   for(int i=-9;i<9;i++)for(int j=-26;j<19;j++){
     float x0=i*step,z0=j*step,x1=x0+step,z1=z0+step;
     bool shaft=x1>-wellX+.4f&&x0<wellX-.4f&&z1>-wellZ+.4f&&z0<wellZ-.4f;
     float jag=1.1f*sinf(j*2.1f+i);
     bool hole=x1>-tearX+jag&&x0<tearX+jag&&z1>tearLow&&z0<tearHigh;
     bool cracked=x0>-fissureX-.1f&&x1<fissureX+.1f&&z0>fissureLow-.1f&&z1<fissureHigh+.1f;
     if(shaft||hole||cracked)continue;
     tint();
     float sagging=some(-.05f,.05f);
     slab(v(x0+.02f,vault+sagging,z0+.02f),v(x1-.02f,vaultTop,z1-.02f),DEEP_PLATE);
     for(int k:{-1,0,1})m.box(v(.5f*(x0+x1)+k*.95f,vault-.08f,.5f*(z0+z1)),v(.09f,.22f,step),DEEP_IRON);
   }
   for(int j=-12;j<=9;j++){
     float z=j*6.f;
     if(z>tearLow-.5f&&z<tearHigh+.5f){
       for(int s:{-1,1})girder(v(s*(tearX+some(.4f,1.6f)),vault-.75f,z),v(s*27,vault-.75f,z),.5f,1.2f);
       continue;
     }
     if(fabsf(z)<wellZ+.4f){
       for(int s:{-1,1})girder(v(s*(wellX+.3f),vault-.75f,z),v(s*27,vault-.75f,z),.5f,1.2f);
       continue;
     }
     girder(v(-27,vault-.75f,z),v(27,vault-.75f,z),.5f,1.2f);
   }
   for(int i=0;i<14;i++){
     float z=mix(tearLow,tearHigh,(i+.5f)/14);
     for(int s:{-1,1}){
       Frame f=level(v(s*(tearX+1.1f*sinf(z)+.9f),vault-.4f,z),0).tilted(Z,s*some(.5f,1.35f));
       tint();
       if(d()<.7f)block(f,v(-s*.6f,-.3f,0),v(some(.8f,2.2f),.05f,some(.7f,1.8f)),DEEP_PLATE);
     }
   }
 }
 void bright(V p,V size,int kind){m.seed=cavern::fitting(kind);m.box(p,size,CAVERN_LAMP);}
 void gate(){
   constexpr float top=vault-1.3f;
   struct Course{float top,bottom,set,deep;U mat;};
   around(gateX,gateZ,2.1f,[&](V p,V in,float w,int,int){
     Frame f=facing(p,in);
     for(Course c:{Course{top,-83.4f,1.1f,2.2f,DEEP_PLATE},{-83.4f,-85.7f,.5f,3.4f,DEEP_STONE},{-85.7f,gateLow,0,4.6f,DEEP_PLATE}}){
       tint();
       block(f,v(0,.5f*(c.top+c.bottom),-c.set-.5f*c.deep+some(-.06f,0)),v(w-.05f,c.top-c.bottom-.06f,c.deep),c.mat);
     }
     block(f,v(-.5f*w+.1f,.5f*(top+gateLow)-.2f,-2.4f),v(.34f,top-gateLow+.4f,5.f),DEEP_IRON);
     if(d()<.66f)bright(p+Y*(gateLow-.12f)-in*.5f,fabsf(in.x)>.5f?v(.3f,.16f,w*.86f):v(w*.86f,.16f,.3f),cavern::TUBE);
   });
   for(int s:{-1,1})for(int k:{-1,1}){
     V p=v(s*(gateX+2.3f),0,k*(gateZ+2.3f));
     tint();slab(p+v(-2.5f,gateLow-1.7f,-2.5f),p+v(2.5f,top,2.5f),DEEP_STONE);
     tint();slab(p+v(-1.6f,gateLow-4.1f,-1.6f),p+v(1.6f,gateLow-1.7f,1.6f),DEEP_PLATE);
     bright(p+Y*(gateLow-4.5f),rgb(.8f),cavern::WARNING);
   }
   auto arm=[&](V a,V b){
     girder(a,b,.9f,2.1f);
     int n=int(len(b-a)/3.1f);
     for(int i=0;i<n;i++)if(d()<.42f)bright(mix(a,b,(i+.5f)/n)-Y*1.2f,v(.42f,.24f,.42f),cavern::BULB);
   };
   constexpr float y=vault-2.5f;
   for(int s:{-1,1}){
     for(float z:{-9.f,0.f,9.f})arm(v(s*(gateX+4.6f),y,z),v(s*26.f,y,z));
     arm(v(s*6.4f,y,gateZ+4.6f),v(s*6.4f,y,55));
     arm(v(s*6.4f,y,tearLow-3),v(s*6.4f,y,-76));
   }
 }
 void shell(){
   m.seed=.3f;
   constexpr float low=vault+.5f,top=vault+1;
   for(int k:{-1,1}){
     slab(k<0?v(-31,low,-82):v(26,low,-82),k<0?v(-26,top,61):v(31,top,61),DEEP_SHADE);
     slab(k<0?v(-26,low,-82):v(-26,low,56),k<0?v(26,top,-77):v(26,top,61),DEEP_SHADE);
   }
   const V lo=v(-40,vaultTop,-78),hi=v(40,-4.05f,58);
   V c=(lo+hi)*.5f,h=(hi-lo)*.5f;
   for(int s:{-1,1}){
     m.panel(c+X*(s*h.x),Y*h.y,Z*h.z,DEEP_SHADE);
     m.panel(c+Z*(s*h.z),X*h.x,Y*h.y,DEEP_SHADE);
     m.box(v(s*23.5f,-3.9f,-10),v(33,.2f,137),DEEP_SHADE);
     m.box(v(0,-3.9f,s>0?33.5f:-52.f),v(14.2f,.2f,s>0?44.6f:42),DEEP_SHADE);
   }
 }
 void wetMain(V a,V b){
   m.seed=.4f;
   V way=unit(b-a);
   m.tube(a,b,.13f,.13f,DEEP_SUIT,24);
   for(float s=.6f;s<len(b-a);s+=1.9f)m.tube(a+way*s,a+way*(s+.13f),.19f,.19f,DEEP_IRON,16);
 }
 static constexpr U lipDice=791622;
 void lip(){
   d=Dice{lipDice};
   around(mouthX,mouthZ,1.7f,[&](V p,V in,float w,int side,int){
     Frame f=facing(p,in);
     tint(.4f,1);
     block(f,v(0,-3.78f+some(-.03f,.03f),-.42f-some(0,.07f)),v(w-.03f,.6f,.8f),DEEP_STONE);
     if(d()<.7f)rebar(f.at(some(-.6f,.6f),-4.f,-.05f),in,some(.2f,.6f));
     for(int i=0;i<(side==3?6:2);i++)dangle(f.at(some(-.8f,.8f),-4.05f,-some(.08f,.6f)),some(.7f,3.1f),some(.1f,.45f),some(.012f,.036f),DEEP_TIMBER);
   });
   tint();
   trunk(v(-wellX,-5.05f,mouthZ+1.35f),v(wellX,-4.85f,mouthZ+1.2f),.25f,DEEP_IRON,2.3f,16);
   trunk(v(-wellX,-5.7f,mouthZ+.95f),v(wellX,-5.85f,mouthZ+1.f),.09f,DEEP_PLATE,1.9f,10);
   for(float x:{-4.9f,-1.6f,1.7f,5.f})bar(v(x,-3.7f,mouthZ+1.f),v(x,-5.95f,mouthZ+1.f),.07f,DEEP_IRON);
 }
 void siding(){
   wetMain(v(-5.4f,vaultTop+.15f,-24.9f),v(5.6f,vaultTop+.15f,-24.6f));
   wetMain(v(-4.7f,vaultTop+.3f,-19.9f),v(4.9f,vaultTop+.3f,-19.3f));
   const float bed=vaultTop,from=-25.2f,to=-11.2f;
   for(int k=0;k<20;k++){
     float z=from+.7f*(k+.5f);
     tint(0,.6f);
     if(d()<.86f)block(level(v(some(-.12f,.12f),bed+.07f,z),some(-.09f,.09f)),rgb(0),v(2.5f*some(.8f,1.05f),.14f,.24f),DEEP_TIMBER);
   }
   for(int s:{-1,1}){
     float x=s*.74f;
     V last=v(x,bed+.23f,to);
     for(int k=1;k<=9;k++){
       V next=v(x+.05f*sinf(1.3f*k+s),bed+.23f+.02f*sinf(2.1f*k),mix(to,from,k/9.f));
       bar(last,next,.09f,DEEP_IRON);
       last=next;
     }
     for(int k=1;k<=5;k++){
       V next=last+v(.1f*s,-.13f*k,-.42f);
       bar(last,next,.09f,DEEP_IRON);
       last=next;
     }
   }
   Frame cart=level(v(2.75f,bed+.62f,-16.4f),.35f).tilted(Z,-1.05f);
   tint();
   block(cart,rgb(0),v(1.5f,.08f,2.5f),DEEP_PLATE);
   for(int a:{-1,1}){
     block(cart,v(a*.74f,.38f,0),v(.05f,.72f,2.5f),DEEP_PLATE);
     block(cart,v(0,.38f,a*1.24f),v(1.5f,.72f,.05f),DEEP_PLATE);
     bar(cart.at(-.8f,-.2f,a*.8f),cart.at(.8f,-.2f,a*.8f),.08f,DEEP_IRON);
     for(int b:{-1,1})m.tube(cart.at(b*.68f,-.24f,a*.8f),cart.at(b*.78f,-.24f,a*.8f),.27f,.27f,DEEP_IRON,16);
   }
   V b=bulkheadLamp();
   m.seed=.4f;
   m.box(b+X*.2f,v(.16f,.42f,.6f),DEEP_IRON);
   lamp(b+X*.1f,v(.06f,.3f,.46f),BULKHEAD);
   for(int k=-1;k<=1;k++)m.box(b+v(.05f,.1f*k,0),v(.02f,.014f,.5f),DEEP_IRON);
   Frame hood=level(b+v(.12f,.24f,0)).tilted(Z,.3f);
   block(hood,v(-.24f,0,0),v(.62f,.03f,.7f),DEEP_SHADE);
   for(int s:{-1,1})block(hood,v(-.16f,-.19f,s*.335f),v(.4f,.36f,.03f),DEEP_SHADE);
   for(int k=0;k<3;k++)bar(b+v(.2f,-.2f,0),v(b.x+.2f+.62f*cosf(2.1f*k),bed,b.z+.62f*sinf(2.1f*k)),.045f,DEEP_IRON);
   wire(b+v(.3f,-.1f,0),v(5.4f,bed+.04f,b.z+1.6f),.3f,.018f,10);
   trunk(v(-3.3f,bed+.3f,to),v(-3.f,bed+.26f,from+.6f),.26f,DEEP_IRON,2.6f,14);
   trunk(v(-3.95f,bed+.18f,to),v(-3.8f,bed+.16f,from-.3f),.13f,DEEP_IRON,2.2f,10);
   for(int i=0;i<4;i++)wire(v(some(-4.6f,4.6f),bed+.05f,to-some(0,2)),v(some(-4.6f,4.6f),bed+.05f,from+some(-.4f,3)),-.01f,some(.014f,.034f),10);
   m.seed=.5f;
   for(V a:{v(-1.9f,1.15f,-20.6f),v(1.7f,.95f,-13.6f),v(1.85f,.75f,-22.8f)}){
     auto rim=[&](int k){float t=2*PI*k/22;float r=a.y*(1+.22f*sinf(3*t+a.z)+.12f*sinf(5*t+a.x));return v(a.x+r*cosf(t),bed+.012f,a.z+1.7f*r*sinf(t));};
     for(int k=0;k<22;k++)m.tri(v(a.x,bed+.012f,a.z),rim(k+1),rim(k),DEEP_WATER);
   }
   rubble(v(3.9f,bed,-20.8f),1.9f,.9f,90,{DEEP_BRICK,DEEP_RUBBLE,DEEP_TIMBER,DEEP_PLATE},.55f);
   rubble(v(-3.3f,bed,-23.4f),1.8f,.5f,60,{DEEP_BRICK,DEEP_RUBBLE,DEEP_RAG},.4f);
   for(int i=0;i<150;i++){
     tint();
     U kinds[]={DEEP_RUBBLE,DEEP_BRICK,DEEP_TIMBER,DEEP_RAG,DEEP_IRON};
     V p=v(some(-5,5),bed+.03f,some(from,to));
     float size=some(.05f,.26f);
     U kind=kinds[d.choose(5)];
     if(!fallen(p.x,p.z))shard(p,size,kind,.4f);
   }
 }
 void build();
};
}
#include "depths_ruin.h"
