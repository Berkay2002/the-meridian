#pragma once
#include "mesh.h"
#include "avenue_layout.h"
#include "localfleet.h"
#include "wardrobe.h"
#include <algorithm>

namespace avenue {
struct Outline{
 std::vector<V> p;
 static Outline block(float a0,float a1,float c0,float c1,float cut=0,int arc=1){
   Outline o;
   if(cut<=0){o.p={v(a0,0,c0),v(a1,0,c0),v(a1,0,c1),v(a0,0,c1)};return o;}
   V pivot[]={v(a0+cut,0,c0+cut),v(a1-cut,0,c0+cut),v(a1-cut,0,c1-cut),v(a0+cut,0,c1-cut)};
   for(int i=0;i<4;i++)for(int k=0;k<=arc;k++){
     float angle=PI+i*PI*.5f+k*PI*.5f/arc;
     o.p.push_back(pivot[i]+v(cosf(angle),0,sinf(angle))*cut);
   }
   return o;
 }
 static Outline cushion(float a,float c,float w,float ratio,int n=24){
   Outline o;
   auto corner=[](float x){return fabsf(x)<1.e-5f?0.f:copysignf(powf(fabsf(x),.323f),x);};
   for(int i=0;i<n;i++){float angle=2*PI*i/n;o.p.push_back(v(a+w*corner(cosf(angle)),0,c+w*ratio*corner(sinf(angle))));}
   return o;
 }
 static Outline drum(float a,float c,float r,int n){
   Outline o;
   for(int i=0;i<n;i++){float angle=2*PI*(i+.5f)/n;o.p.push_back(v(a+r*cosf(angle),0,c+r*sinf(angle)));}
   return o;
 }
 int size()const{return int(p.size());}
 V corner(int i)const{return p[(i+size())%size()];}
 V edge(int i)const{return corner(i+1)-corner(i);}
 V normal(int i)const{V e=edge(i);return unit(v(e.z,0,-e.x));}
 V centre()const{V sum=rgb(0);for(V q:p)sum=sum+q;return sum/float(size());}
 Outline inset(float e)const{
   Outline o;
   for(int i=0;i<size();i++){
     V n=normal(i-1),k=normal(i);
     o.p.push_back(p[i]-(n+k)*(e/(1+dot(n,k))));
   }
   return o;
 }
};

struct Rhythm{
 float reveal,band,lip,deep,ledge;
 int bays;float fin,proud;
 float pier;
 U frame,metal;
};

struct Mason{
 Mesh& m;Site place;int side,toward;U order,tone;Dice d;bool close,gallery;
 Grid g;V ax,az;
 Mason(Mesh& dst,Site where,int hand,int avenueSide,U kind,Dice dice,bool detailed,bool nearRail):
    m(dst),place(where),side(hand),toward(avenueSide),order(kind),tone(0),d(dice),close(detailed),gallery(nearRail),g(grid(kind)),
    ax(v(cosf(where.yaw),0,-sinf(where.yaw))),az(cross(ax,Y)){
   tone=U(d.choose(32));
 }
 Mason(Mesh& dst,int hand,float centre,U kind,Dice dice,bool detailed,bool nearRail):
    Mason(dst,{v(hand*lotCentre,0,centre),0},hand,1,kind,dice,detailed,nearRail){}
 bool seen(V n)const{return n.x*toward<-.2f||n.z<-.2f;}
 float up(float y)const{return g.storey*ceilf(y/g.storey-.002f);}
 float down(float y)const{return g.storey*floorf(y/g.storey+.002f);}
 V at(V q,float y)const{return place.centre+ax*(side*q.x)+az*q.z+Y*y;}
 V at(float a,float y,float c)const{return at(v(a,0,c),y);}
 V turned(V n)const{return v(side*n.x,n.y,n.z);}
 float mark(V q,V n)const{return along(turned(q),turned(n));}
 void coat(U mat){
   m.seed=surface(mat)?pack({order,tone,U(d.choose(1024))}):.17f+.019f*tone;
 }
 void sheet(V a,V b,float y0,float y1,U mat){if(y1-y0>.01f&&len(b-a)>.01f)m.quad(at(a,y0),at(b,y0),at(b,y1),at(a,y1),mat);}
 void walls(const Outline& o,float y0,float y1,U mat){
   coat(mat);
   for(int i=0;i<o.size();i++)sheet(o.corner(i),o.corner(i+1),y0,y1,mat);
 }
 void lid(const Outline& o,float y,U mat){
   coat(mat);
   V c=o.centre();
   for(int i=0;i<o.size();i++)m.tri(at(c,y),at(o.corner(i),y),at(o.corner(i+1),y),mat);
 }
 void mass(const Outline& o,float y0,float y1,U mat){walls(o,y0,y1,mat);lid(o,y0,mat);lid(o,y1,mat);}
 void funnel(const Outline& low,const Outline& high,float y0,float y1,U mat){
   coat(mat);
   for(int i=0;i<low.size();i++)
     m.quad(at(low.corner(i),y0),at(low.corner(i+1),y0),at(high.corner(i+1),y1),at(high.corner(i),y1),mat);
 }
 void band(const Outline& o,float y0,float y1,float in,float out,U mat,bool all=false){
   Outline a=o.inset(in),b=o.inset(-out);
   coat(mat);
   for(int i=0;i<o.size();i++){
     if(!all&&!seen(o.normal(i)))continue;
     sheet(b.corner(i),b.corner(i+1),y0,y1,mat);
     for(float y:{y0,y1})m.quad(at(a.corner(i),y),at(a.corner(i+1),y),at(b.corner(i+1),y),at(b.corner(i),y),mat);
     if(all)sheet(a.corner(i),a.corner(i+1),y0,y1,mat);
   }
 }
 void post(V q,V n,float width,float in,float out,float y0,float y1,U mat){
   V e=v(-n.z,0,n.x)*(.5f*width),a=q-n*in,b=q+n*out;
   sheet(b-e,b+e,y0,y1,mat);
   sheet(a-e,b-e,y0,y1,mat);
   sheet(b+e,a+e,y0,y1,mat);
 }
 template<class Visit> void marks(const Outline& o,float step,float phase,float margin,Visit visit){
   for(int i=0;i<o.size();i++){
     V n=o.normal(i);
     if(!seen(n))continue;
     V a=o.corner(i),b=o.corner(i+1);
     float s=mark(a,n),e=mark(b,n),lo=fminf(s,e)+margin,hi=fmaxf(s,e)-margin;
     for(int k=int(ceilf((lo-phase)/step));k*step+phase<=hi;k++)
       visit(mix(a,b,(k*step+phase-s)/(e-s)),n,k,i);
   }
 }
 void fins(const Outline& o,float y0,float y1,float step,float phase,float width,float in,float out,U mat){
   coat(mat);
   marks(o,step,phase,width,[&](V q,V n,int,int){post(q,n,width,in,out,y0,y1,mat);});
 }
 void piers(const Outline& o,float y0,float y1,float width,float in,float out,U mat){
   coat(mat);
   for(int i=0;i<o.size();i++){
     V n=o.normal(i),e=unit(o.edge(i));
     if(!seen(n)||len(o.edge(i))<2.6f*width)continue;
     post(o.corner(i)+e*(.5f*width),n,width,in,out,y0,y1,mat);
     post(o.corner(i+1)-e*(.5f*width),n,width,in,out,y0,y1,mat);
   }
 }
 void storeys(const Outline& o,float y0,float y1,const Rhythm& r){
   Outline glass=o.inset(r.reveal);
   walls(glass,y0,y1,AVENUE_ROOM);
   for(int k=int(floorf(y0/g.storey+.01f));k*g.storey<=y1+.01f;k++){
     bool heavy=k%g.group==0;
     if(!heavy&&!close)continue;
     float y=k*g.storey,h=heavy?r.deep:r.band;
     band(o,y-.72f*h,y+.28f*h,r.reveal,heavy?r.ledge:r.lip,r.frame);
   }
   if(r.bays)fins(o,y0,y1,g.bay*r.bays*(close?1:2),0,r.fin,r.reveal,r.proud,r.metal);
   if(r.pier>0)piers(o,y0,y1,r.pier,r.reveal,.37f*r.ledge,r.frame);
 }
 void beam(V a,V b,float width,U mat){m.beam(a,b,width,mat);}
 void cube(V c,V size,U mat){m.box(c,size,mat,place.yaw);}
 void crate(float a,float y,float c,float w,float h,float l,U mat){
   coat(mat);
   cube(at(a,y,c),v(w,h,l),mat);
 }
 void rail(const Outline& o,float y){
   coat(AVENUE_GLASS);
   for(int i=0;i<o.size();i++)if(seen(o.normal(i)))sheet(o.corner(i),o.corner(i+1),y+.09f,y+1.02f,AVENUE_GLASS);
   coat(AVENUE_METAL);
   for(int i=0;i<o.size();i++)if(seen(o.normal(i)))
     beam(at(o.corner(i),y+1.12f),at(o.corner(i+1),y+1.12f),beside(y)?.11f:.19f,AVENUE_METAL);
   if(beside(y))fins(o,y,y+1.1f,1.5f,0,.07f,.06f,.06f,AVENUE_METAL);
 }
 bool beside(float y)const{return gallery&&y<1737;}
 void figure(V foot){
   float h=1.58f+.27f*d();
   if(beside(foot.y)){wardrobe::person(m,foot,h,2*PI*d(),d.s+4471,0,0,0,true);return;}
   m.seed=d();
   m.drum(foot,.47f*h,.09f*h,.13f*h,CLOTH,6,.7f);
   m.drum(foot+Y*(.47f*h),.36f*h,.135f*h,.1f*h,CLOTH,6,.7f);
   m.drum(foot+Y*(.85f*h),.14f*h,.06f*h,.05f*h,SKIN,6);
 }
 void tree(V foot,float h){
   Dice leaf{hash32(++d.s)};
   coat(AVENUE_METAL);
   beam(foot,foot+Y*(.52f*h),.035f*h,WEATHERED);
   int leaves=beside(foot.y)?165:close?19:16,lobes=close?5:1;
   float size=h*(beside(foot.y)?.054f:close?.166f:.19f),spread=lobes>1?.19f:0;
   V tuft[5];
   for(int k=0;k<lobes;k++){
     float turn=2*PI*(k+.7f*leaf())/lobes;
     tuft[k]=v(cosf(turn)*spread,.68f+(lobes>1?.21f*leaf()-.08f:0),sinf(turn)*spread)*h;
     if(beside(foot.y))beam(foot+Y*(.43f*h),foot+tuft[k],.017f*h,WEATHERED);
   }
   float swell=lobes>1?.19f:.31f;
   for(int i=0;i<leaves;i++){
     float turn=2*PI*leaf(),rise=2*leaf()-1,flat=sqrtf(1-rise*rise);
     V out=v(cosf(turn)*flat,.83f*rise,sinf(turn)*flat);
     V q=foot+tuft[i%lobes]+out*(h*swell*(.52f+.61f*sqrtf(leaf())));
     V u=unit(cross(out,v(leaf()-.5f,.6f,leaf()-.5f))),w=unit(cross(out,u)+out*(1.4f*leaf()-.7f));
     coat(AVENUE_LEAF);
     m.panel(q,u*size,w*(.7f*size),AVENUE_LEAF);
   }
 }
 void planter(V a,V b,float y,float width){
   V l=at(a,y),r=at(b,y),e=(r-l)*.5f,k=unit(cross(e,Y))*(.5f*width),c=(l+r)*.5f;
   coat(AVENUE_STONE);
   m.panel(c+k+Y*.36f,e,Y*.36f,AVENUE_STONE);m.panel(c-k+Y*.36f,e,Y*.36f,AVENUE_STONE);
   coat(AVENUE_LEAF);
   for(float s:{-1.f,1.f})m.panel(c+k*(.8f*s)+Y*1.06f,e,Y*.41f+k*(.2f*s),AVENUE_LEAF);
   m.panel(c+Y*1.42f,e,k*.9f,AVENUE_LEAF);
 }
 void garden(const Outline& o,const Outline& core,float y,float tall){
   Outline path=o.inset(1.1f);
   for(int i=0;i<o.size();i++){
     V n=o.normal(i);
     if(!seen(n))continue;
     V a=path.corner(i),b=path.corner(i+1);
     float l=len(b-a),depth=fmaxf(2.2f,dot(o.corner(i)-core.corner(i),n));
     int count=std::max(1,int(l/7.3f));
     for(int j=0;j<count;j++){
       float s=(j+.18f)/count,e=(j+.79f)/count;
       if(d()<.21f)continue;
       planter(mix(a,b,s),mix(a,b,e),y,1.5f);
       V foot=mix(a,b,(j+.5f+.3f*(d()-.5f))/count)-n*(depth*(.12f+.33f*d()));
       tree(at(foot,y),tall*(.61f+.38f*d()));
       if(close&&d()<.6f)figure(at(mix(a,b,(j+.9f)/count)-n*(depth*(.2f+.4f*d())),y));
     }
   }
 }
 void court(const Outline& o,float y0,float y1,float depth,float columns){
   Outline core=o.inset(depth);
   walls(core,y0,y1,AVENUE_ROOM);
   mass(o.inset(-.6f),y0-1.4f,y0,AVENUE_STONE);
   mass(o.inset(-.4f),y1-1.1f,y1+.3f,AVENUE_STONE);
   band(o.inset(.36f*depth),y1-1.44f,y1-1.12f,.55f,0,AVENUE_LAMP);
   coat(AVENUE_STONE);
   marks(o.inset(.5f),columns,0,1.2f,[&](V q,V,int,int){
     m.drum(at(q,y0),y1-y0,.86f,.72f,AVENUE_STONE,10);
     m.drum(at(q,y0),1.1f,1.16f,1.05f,AVENUE_METAL,10);
     m.drum(at(q,y1-2.6f),1.6f,.8f,1.43f,AVENUE_METAL,10);
   });
   rail(o.inset(.1f),y0);
   garden(o,core,y0,fminf(9.2f,.72f*(y1-y0)));
 }
 void louvres(const Outline& o,float y0,float y1){
   coat(LOUVRE);
   walls(o.inset(2.6f),y0,y1,LOUVRE);
   lid(o.inset(-.5f),y0,AVENUE_STONE);
   lid(o,y1,AVENUE_STONE);
   band(o,y0-1.1f,y0+.6f,2.6f,.7f,AVENUE_STONE);
   band(o,y1-.7f,y1+.9f,2.6f,.7f,AVENUE_STONE);
   for(float y=y0+1.1f;y<y1-.8f;y+=close?.92f:1.9f)band(o.inset(.9f),y,y+.17f,1.1f,.2f,AVENUE_METAL);
   fins(o,y0,y1,g.bay*2,0,.46f,2.3f,.1f,AVENUE_METAL);
 }
 void porch(const Outline& o,float y0,float y1){
   Outline core=o.inset(3.7f);
   walls(core,y0,y1,AVENUE_ROOM);
   lid(o,y0+.12f,AVENUE_STONE);
   band(o,y1-1.7f,y1+.5f,3.7f,1.6f,AVENUE_STONE);
   band(o.inset(1.2f),y1-1.94f,y1-1.71f,.42f,0,AVENUE_LAMP);
   coat(AVENUE_STONE);
   marks(o,g.bay*2,g.bay,.9f,[&](V q,V n,int k,int){
     post(q,n,1.1f,1.1f,.3f,y0,y1,AVENUE_STONE);
     if(close&&k%2){
       coat(AVENUE_LAMP);
       cube(at(q+n*.62f,y0+3.4f),v(.34f,.74f,.34f),AVENUE_LAMP);
       coat(AVENUE_METAL);
       for(float h:{2.95f,3.84f})cube(at(q+n*.62f,y0+h),v(.46f,.13f,.46f),AVENUE_METAL);
     }
     if(gallery){
       if(d()<.62f)figure(at(q-n*(1.9f+1.1f*d())+v(-n.z,0,n.x)*(6*d()-3),y0+.12f));
       else tree(at(q-n*.4f+v(-n.z,0,n.x)*(g.bay*.9f),y0+.12f),3.4f+d());
     }
     coat(AVENUE_STONE);
   });
 }
 void balconies(const Outline& o,float y0,float y1,float reach,int pattern){
   float span=g.bay*g.suite;
   for(int i=0;i<o.size();i++){
     V n=o.normal(i);
     if(!seen(n))continue;
     V a=o.corner(i),b=o.corner(i+1);
     float s=mark(a,n),e=mark(b,n),lo=fminf(s,e),hi=fmaxf(s,e);
     auto on=[&](float u){return mix(a,b,(u-s)/(e-s));};
     for(int k=int(ceilf(y0/g.storey-.01f));(k+1)*g.storey<=y1+.1f;k++)
     for(int j=int(ceilf(lo/span));(j+1)*span<=hi+.1f;j++){
       int beat=(j+(pattern?k/pattern:0))&3;
       if(beat==3||(beat==1&&(k+j)%5<2))continue;
       float y=k*g.storey+.2f;
       V l=on(j*span+.5f),r=on((j+1)*span-.5f),out=n*reach;
       coat(AVENUE_STONE);
       sheet(l+out,r+out,y-.34f,y,AVENUE_STONE);
       for(float h:{y-.34f,y})m.quad(at(l,h),at(r,h),at(r+out,h),at(l+out,h),AVENUE_STONE);
       for(V q:{l,r})sheet(q,q+out,y-.34f,y,AVENUE_STONE);
       U panel=beat==0?AVENUE_METAL:AVENUE_GLASS;
       coat(panel);
       V in=n*.09f;
       sheet(l+out-in,r+out-in,y,y+.98f,panel);
       for(V q:{l,r})sheet(q,q+out-in,y,y+.98f,panel);
       if(!close)continue;
       coat(AVENUE_METAL);
       if(beside(y)){
         beam(at(l+out-in,y+1.09f),at(r+out-in,y+1.09f),.1f,AVENUE_METAL);
         for(V q:{l,r})beam(at(q,y+1.09f),at(q+out-in,y+1.09f),.1f,AVENUE_METAL);
         for(int t=0;t<=4;t++)beam(at(mix(l,r,t*.25f)+out-in,y),at(mix(l,r,t*.25f)+out-in,y+1.09f),.07f,AVENUE_METAL);
       }
       if(d()<.36f)planter(mix(l,r,.06f+.3f*d())+n*(reach-.55f),mix(l,r,.55f+.4f*d())+n*(reach-.55f),y,.62f);
       if(beside(y)&&d()<.24f)tree(at(mix(l,r,.15f+.7f*d())+n*(.45f*reach),y),1.7f+.7f*d());
       if(d()<(beside(y)?.115f:.05f))figure(at(mix(l,r,.2f+.6f*d())+n*(.6f*reach),y));
     }
   }
 }
 void lift(V q,V n,float y0,float y1){
   V e=v(-n.z,0,n.x);
   coat(AVENUE_METAL);
   for(float s:{-1.f,1.f})for(float t:{0.f,3.6f})post(q+e*(2.1f*s)+n*t,n,.42f,.21f,.21f,y0,y1,AVENUE_METAL);
   for(float y=y0;y<y1;y+=2*g.storey){
     V a=q+e*2.1f,b=q-e*2.1f,out=n*3.6f;
     beam(at(a+out,y),at(b+out,y),.31f,AVENUE_METAL);
     beam(at(a,y),at(a+out,y),.31f,AVENUE_METAL);
     beam(at(b,y),at(b+out,y),.31f,AVENUE_METAL);
     if(close)beam(at(a+out,y),at(b+out,fminf(y1,y+2*g.storey)),.17f,AVENUE_METAL);
   }
   int cars=2+int((y1-y0)/210);
   for(int k=0;k<cars;k++){
     float y=mix(y0+4,y1-5,(k+.15f+.7f*d())/cars);
     V c=at(q+n*1.8f,y);
     V size=v(fabsf(n.x)>.5f?2.9f:3.5f,3.1f,fabsf(n.x)>.5f?3.5f:2.9f);
     coat(AVENUE_ROOM);cube(c,size,AVENUE_ROOM);
     coat(AVENUE_METAL);
     for(float s:{-1.f,1.f})cube(c+Y*(1.67f*s),v(size.x+.4f,.36f,size.z+.4f),AVENUE_METAL);
     coat(AVENUE_LAMP);cube(c-Y*1.95f,v(size.x*.6f,.2f,size.z*.6f),AVENUE_LAMP);
   }
 }
 void cradle(V q,V n,float y,float roof){
   V e=v(-n.z,0,n.x)*4.4f,out=n*1.7f;
   coat(AVENUE_METAL);
   for(float s:{-1.f,1.f}){
     beam(at(q+e*s+out,y+1),at(q+e*s+out,roof+2.4f),.12f,INK);
     beam(at(q+e*s-n*4,roof+2.4f),at(q+e*s+out*1.2f,roof+2.4f),.62f,AVENUE_METAL);
     beam(at(q+e*s-n*3,roof),at(q+e*s-n*3,roof+2.4f),.72f,AVENUE_METAL);
   }
   beam(at(q+e+out,y),at(q-e+out,y),.94f,WEATHERED);
   for(float h:{.72f,1.31f})for(float s:{.45f,1.45f})beam(at(q+e+n*s*1.2f,y+h),at(q-e+n*s*1.2f,y+h),.13f,ENAMEL);
   for(int j=0;j<2;j++)figure(at(q+e*(.6f-1.1f*j)+out,y+.45f));
 }
 void blade(V q,V n,float y0,float y1,float reach){
   V a=q+n*.7f,b=q+n*reach;
   coat(AVENUE_SIGN);
   V e=v(-n.z,0,n.x)*.42f;
   for(float s:{-1.f,1.f})sheet(a+e*s,b+e*s,y0,y1,AVENUE_SIGN);
   coat(AVENUE_METAL);
   for(V p:{a,b})post(p,n,1.14f,.21f,.21f,y0-.5f,y1+.5f,AVENUE_METAL);
   for(float y:{y0-.3f,y1+.3f})beam(at(a,y),at(b,y),1.02f,AVENUE_METAL);
   for(float t:{.2f,.8f})beam(at(q-n,mix(y0,y1,t)),at(a,mix(y0,y1,t)),.52f,AVENUE_METAL);
 }
 void hangar(V q,V n,float y,float width,float h,float reach){
   V e=v(-n.z,0,n.x)*(.5f*width),in=-n*1.2f,out=n*reach;
   auto deck=[&](float lo,float hi,float run,U mat){
     coat(mat);
     V a=q-e+in,b=q+e+in,c=q+e+n*run,f=q-e+n*run;
     for(float s:{lo,hi})m.quad(at(a,s),at(b,s),at(c,s),at(f,s),mat);
     sheet(f,c,lo,hi,mat);sheet(a,f,lo,hi,mat);sheet(b,c,lo,hi,mat);
   };
   deck(y-1.6f,y,reach,AVENUE_STONE);
   deck(y+h,y+h+1.5f,.64f*reach,AVENUE_METAL);
   coat(AVENUE_LAMP);
   for(float s:{-.72f,0.f,.72f})beam(at(q+e*s,y+h-.2f),at(q+e*s+n*(.58f*reach),y+h-.2f),.42f,AVENUE_LAMP);
   coat(AVENUE_ROOM);
   sheet(q-e+n*.15f,q+e+n*.15f,y,y+h,AVENUE_ROOM);
   coat(AVENUE_METAL);
   for(float s:{-1.f,1.f}){
     post(q+e*s,n,.8f,.4f,.62f*reach,y,y+h,AVENUE_METAL);
     beam(at(q+e*s-n*.4f,y-.45f*reach-2),at(q+e*s+n*(.86f*reach),y-1.5f),.9f,AVENUE_METAL);
     beam(at(q+e*s+n*(.3f*reach),y+1.1f),at(q+e*s+out,y+1.1f),.17f,AVENUE_METAL);
     coat(AVENUE_LAMP);cube(at(q+e*s+out,y+.3f),v(.6f,.6f,.6f),AVENUE_LAMP);coat(AVENUE_METAL);
   }
   int cabs=width>19?2:1;
   for(int j=0;j<cabs;j++){
     m.seed=d();
     size_t first=m.faces.size();
     V aim=n+e*(.021f*(d()-.5f)),nose=unit(ax*(side*aim.x)+az*aim.z);
     float scale=1.24f+.31f*d();
     V o=at(q+e*(cabs>1?.94f*j-.47f:.1f)+n*(.55f*reach),y+.78f*scale);
     localfleet::place(m,{o,nose,cross(Y,nose),Y},scale);
     for(size_t i=first;i<m.faces.size();i++){
       auto& f=m.faces[i];
       if(f.mat==CAB_DRIVE||f.mat==CAB_LAMP||f.mat==TAIL)f.mat=INK;
     }
   }
   for(int j=0;j<2;j++)figure(at(q+e*(1.5f*d()-.75f)+n*(.86f*reach),y));
 }
 void mast(V foot,float h,float r){
   coat(AVENUE_METAL);
   m.tube(foot,foot+Y*(.44f*h),r,.72f*r,AVENUE_METAL,10);
   m.tube(foot+Y*(.44f*h),foot+Y*(.78f*h),.52f*r,.36f*r,AVENUE_METAL,8);
   m.tube(foot+Y*(.78f*h),foot+Y*h,.22f*r,.06f*r,WEATHERED,6);
   for(float t:{.2f,.44f,.78f}){
     m.drum(foot+Y*(t*h),.42f,1.9f*r,1.9f*r,AVENUE_METAL,12);
     m.box(foot+Y*(t*h+.9f)+X*(1.5f*r),rgb(.72f),BEACON);
   }
   m.box(foot+Y*h,rgb(fmaxf(.7f,.3f*r)),BEACON);
 }
 void dish(V centre,V aim,float r){
   V f=unit(aim),x=unit(cross(Y,f)),y=cross(f,x);
   auto rim=[&](int i,float t){
     float a=2*PI*i/20;
     return centre+(x*cosf(a)+y*sinf(a))*(r*t)+f*(r*.42f*t*t);
   };
   coat(CERAMIC);
   for(int i=0;i<20;i++)m.tri(centre,rim(i+1,.25f),rim(i,.25f),CERAMIC);
   for(int j=1;j<4;j++)for(int i=0;i<20;i++)
     m.quad(rim(i,j*.25f),rim(i+1,j*.25f),rim(i+1,(j+1)*.25f),rim(i,(j+1)*.25f),j==3?AVENUE_METAL:CERAMIC);
   coat(AVENUE_METAL);
   for(int i=0;i<3;i++)beam(rim(i*7,1),centre+f*(.93f*r),.045f*r,AVENUE_METAL);
   cube(centre+f*(.93f*r),rgb(.14f*r),AVENUE_METAL);
   beam(centre,centre-f*(.5f*r)-Y*(.6f*r),.17f*r,AVENUE_METAL);
 }
 void crane(V foot,float h,float reach,float turn){
   V f=v(cosf(turn),0,sinf(turn)),k=v(-f.z,0,f.x);
   m.seed=.13f;
   auto truss=[&](V a,V b,float w,int n){
     V dir=unit(b-a),p=unit(cross(dir,fabsf(dir.y)>.9f?X:Y))*(.5f*w),q=cross(dir,p);
     V c[]={p+q,p-q,-p-q,q-p};
     for(V e:c)beam(a+e,b+e,.13f*w,ENAMEL);
     for(int i=0;i<n;i++)for(int j=0;j<4;j++)
       beam(mix(a,b,float(i)/n)+c[(i+j)%4],mix(a,b,(i+1.f)/n)+c[(i+j+1)%4],.08f*w,ENAMEL);
   };
   truss(foot,foot+Y*h,2.1f,int(h/2.6f));
   V head=foot+Y*h;
   truss(head,head+f*reach+Y*(.06f*reach),1.7f,int(reach/2.3f));
   truss(head,head-f*(.34f*reach),1.7f,int(reach/7));
   cube(head-f*(.33f*reach)-Y*1.2f,v(3.4f,2.6f,3.4f),INK);
   beam(head+Y*(.2f*reach),head+f*(.7f*reach)+Y*(.05f*reach),.21f,INK);
   beam(head+Y*(.2f*reach),head-f*(.33f*reach),.21f,INK);
   beam(head,head+Y*(.2f*reach),.62f,ENAMEL);
   coat(AVENUE_ROOM);cube(head+k*1.9f-Y*.7f,v(1.9f,2.2f,1.9f),AVENUE_ROOM);
   V hook=head+f*(.62f*reach);
   beam(hook,hook-Y*(.4f*h),.1f,INK);
   cube(hook-Y*(.4f*h),v(1.1f,1.5f,1.1f),WEATHERED);
   cube(head+f*reach+Y*(.07f*reach+1),rgb(.8f),BEACON);
 }
 void tank(V foot,float r,float h,bool legs){
   float lift=legs?.42f*h:0;
   coat(AVENUE_METAL);
   if(legs)for(int j=0;j<6;j++){
     float a=j*PI/3;V e=v(cosf(a),0,sinf(a))*(.86f*r);
     beam(foot+e,foot+e+Y*lift,.15f*r,AVENUE_METAL);
     float b=a+PI/3;beam(foot+e,foot+v(cosf(b),0,sinf(b))*(.86f*r)+Y*lift,.07f*r,AVENUE_METAL);
   }
   m.seed=.21f+.5f*d();
   m.drum(foot+Y*lift,h-lift,r,r,WEATHERED,20);
   for(int j=0;j<4;j++)m.drum(foot+Y*(lift+(h-lift)*(j+.4f)/4),.34f,r*1.03f,r*1.03f,AVENUE_METAL,20);
   m.drum(foot+Y*h,.34f*r,1.06f*r,.14f*r,CUPOLA_COPPER,20);
 }
 void clutter(const Outline& o,float y,int count){
   V lo=rgb(1e6f),hi=rgb(-1e6f);
   for(V q:o.p){lo=v(fminf(lo.x,q.x),0,fminf(lo.z,q.z));hi=v(fmaxf(hi.x,q.x),0,fmaxf(hi.z,q.z));}
   for(int i=0;i<count;i++){
     float w=3+6*d(),l=3+8*d(),h=1.6f+3.4f*d();
     float a=mix(lo.x+w,hi.x-w,d()),c=mix(lo.z+l,hi.z-l,d());
     float pick=d();
     if(pick<.45f){
       crate(a,y+.5f*h,c,w,h,l,LOUVRE);
       crate(a,y+h+.2f,c,w+.5f,.4f,l+.5f,AVENUE_METAL);
       for(int j=0;j<2;j++)m.drum(at(a,y+h+.4f,c+(j-.5f)*.45f*l),.5f,.28f*w,.28f*w,INK,12);
     }else if(pick<.65f){
       crate(a,y+1.6f,c,w,3.2f,l,AVENUE_ROOM);
       crate(a,y+3.4f,c,w+1.2f,.5f,l+1.2f,AVENUE_STONE);
     }else if(pick<.82f)tank(at(a,y,c),1.4f+1.6f*d(),4+4*d(),d()<.5f);
     else{
       m.seed=.4f;
       for(int j=0;j<3;j++)m.tube(at(a-.4f*w,y+.8f+.7f*j,c-l),at(a-.4f*w,y+.8f+.7f*j,c+l),.27f,.27f,j%2?AVENUE_METAL:INK,8);
     }
   }
 }
 void parapet(const Outline& o,float y,U mat){
   lid(o,y,AVENUE_STONE);
   band(o,y-1.2f,y+1.25f,.55f,.45f,mat,true);
   band(o,y+1.25f,y+1.5f,.7f,.65f,AVENUE_METAL,true);
 }
 void dome(V foot,float r,float rise,int n,U skin,U rib){
   auto shell=[&](int i,int j,float lift){
     float a=2*PI*i/n,t=1.46f*j/7;
     return foot+v(cosf(a)*(r+lift)*cosf(t),(rise+lift)*sinf(t),sinf(a)*(r+lift)*cosf(t));
   };
   coat(skin);
   for(int i=0;i<n;i++)for(int j=0;j<7;j++)m.quad(shell(i,j,0),shell(i+1,j,0),shell(i+1,j+1,0),shell(i,j+1,0),skin);
   coat(rib);
   for(int i=0;i<n;i+=2)for(int j=0;j<7;j++)beam(shell(i,j,.1f),shell(i,j+1,.1f),fmaxf(.3f,.034f*r),rib);
 }
 void vault(float a,float c,float half,float length,float y,float rise,U skin){
   auto arch=[&](int i,float t,float lift){
     float q=PI*i/12;
     return at(a+t*length,y+(rise+lift)*sinf(q),c+(half+lift)*cosf(q));
   };
   coat(skin);
   for(int i=0;i<12;i++){
     m.quad(arch(i,-.5f,0),arch(i+1,-.5f,0),arch(i+1,.5f,0),arch(i,.5f,0),skin);
     for(float t:{-.5f,.5f})m.tri(at(a+t*length,y,c),arch(i,t,0),arch(i+1,t,0),AVENUE_ROOM);
   }
   coat(AVENUE_METAL);
   int ribs=std::max(3,int(length/6));
   for(int k=0;k<=ribs;k++)for(int i=0;i<12;i++)beam(arch(i,float(k)/ribs-.5f,.15f),arch(i+1,float(k)/ribs-.5f,.15f),.55f,AVENUE_METAL);
 }

 void tenement(float base,float top){
   Rhythm r{1.7f,.5f,.1f,.95f,.55f,2,.62f,.41f,2.3f,AVENUE_STONE,AVENUE_STONE};
   float y=up(base),end=down(top-fminf(44,.2f*(top-base)));
   float hall=y+3*g.storey;
   Outline foot=Outline::block(-55,49,-52,52);
   porch(foot,y,hall);
   lid(foot,hall+.5f,AVENUE_STONE);
   rail(foot.inset(-1.2f),hall+.5f);
   int parts=std::max(1,int(roundf((end-hall)/112)));
   float low=hall;
   for(int s=0;s<parts;s++){
     float high=s==parts-1?end:up(mix(hall,end,(s+1.f)/parts));
     float shelf=high>2080&&s?6.f*std::min(s,3):0;
     float flank=4.f*std::min(s,4);
     constexpr float slot=12;
     float neck=s<parts-1?4*g.storey:0;
     float stop=high-neck;
     Outline wings[]={Outline::block(-55+shelf,49,-52+flank,-slot),Outline::block(-55+shelf,49,slot,52-.5f*flank)};
     Outline spine=Outline::block(-41+shelf,45,-slot-1,slot+1);
     storeys(spine,low,high,{.8f,.6f,.2f,.9f,.3f,1,.24f,.2f,0,AVENUE_STONE,AVENUE_METAL});
     for(float h=low+6*g.storey;h<stop-g.storey;h+=8*g.storey){
       Outline walk=Outline::block(-52+shelf,-46+shelf,-slot-.6f,slot+.6f);
       mass(walk,h-.9f,h,AVENUE_STONE);
       rail(walk,h);
       band(walk.inset(.8f),h-1.1f,h-.91f,.4f,0,AVENUE_LAMP);
       for(float c:{-7.4f,-1.3f,5.2f})if(d()<.8f)tree(at(-48+shelf,h,c),3.1f+1.4f*d());
       if(close)figure(at(-50+shelf,h,3*d()));
     }
     if(s==0)lift(v(-41+shelf,0,0),v(-1,0,0),low,high);
     for(auto& w:wings){
       storeys(w,low,stop,r);
       balconies(w,low+g.storey,stop-g.storey,1.75f,s%2?3:0);
       if(neck>0)court(w,stop,high,7.2f,2*g.bay);
     }
     low=high;
   }
   float room=top-end;
   Outline roof=Outline::block(-55+(parts>1?6.f*std::min(parts-1,3):0),49,-52+4.f*std::min(parts-1,4),52-2.f*std::min(parts-1,4));
   parapet(roof,end,AVENUE_STONE);
   garden(roof.inset(1),roof.inset(9),end,6.2f);
   Outline step=roof.inset(9);
   float level=end;
   for(int k=0;k<3;k++){
     float next=fminf(top-.18f*room,up(level+.23f*room));
     if(next-level<3)break;
     storeys(step,level,next,r);
     parapet(step,next,AVENUE_STONE);
     garden(step.inset(.6f),step.inset(7),next,4.4f);
     step=Outline::block(step.p[0].x+9,step.p[1].x-5,step.p[0].z+(k%2?3:12),step.p[2].z-(k%2?12:3));
     level=next;
   }
   V mid=step.centre();
   tank(at(mid.x-3,level,mid.z-6),4.6f,fminf(17,.8f*(top-level)),true);
   tank(at(mid.x+7,level,mid.z+7),3.4f,fminf(13,.6f*(top-level)),true);
   mast(at(mid.x+4,level,mid.z),top-level,.7f);
   if(close)cradle(v(-55+(parts>1&&end>2080?6.f*std::min(parts-1,3):0),0,30),v(-1,0,0),mix(hall,end,.63f),end);
 }

 void arcade(const Outline& o,float y0,float y1,float width){
   Outline core=o.inset(6.4f);
   walls(core,y0,y1,AVENUE_ROOM);
   mass(o.inset(-1.4f),y0-2,y0,AVENUE_STONE);
   mass(o.inset(-1.4f),y1-.6f,y1+2,AVENUE_STONE);
   band(o.inset(3),y1-.9f,y1-.61f,.7f,0,AVENUE_LAMP);
   float spring=y1-.5f*width-1.6f;
   coat(AVENUE_STONE);
   marks(o,width,.5f*width,.2f,[&](V q,V n,int,int){post(q,n,2.1f,2.2f,.4f,y0,y1,AVENUE_STONE);});
   marks(o,width,0,.4f*width,[&](V q,V n,int k,int){
     V e=v(-n.z,0,n.x)*(.5f*width);
     coat(AVENUE_STONE);
     auto arc=[&](int i,float grow){float a=PI*i/10;return at(q+e*(cosf(a)*(.82f+grow))+n*.3f,spring+.5f*width*(.82f+grow)*sinf(a));};
     for(int i=0;i<10;i++){
       float a=PI*i/10,b=PI*(i+1)/10;
       V lo=at(q+e*cosf(a)+n*.3f,y1),hi=at(q+e*cosf(b)+n*.3f,y1);
       m.quad(arc(i,0),arc(i+1,0),hi,lo,AVENUE_STONE);
       m.beam(arc(i,-.03f),arc(i+1,-.03f),.7f,AVENUE_METAL);
     }
     if(k%2==0){
       coat(AVENUE_LAMP);
       m.drum(at(q-n*3,spring-3.4f),2.1f,.62f,.9f,AVENUE_LAMP,8);
       beam(at(q-n*3,spring-1.3f),at(q-n*3,y1-.6f),.14f,AVENUE_METAL);
     }
   });
   rail(o.inset(.3f),y0);
   if(close)for(int i=0;i<9;i++)figure(at(-52+3*d(),y0,-40+80*d()));
 }
 void bank(float base,float top){
   Rhythm r{2.3f,.62f,.05f,1.9f,1.7f,4,1.7f,1.1f,5.2f,AVENUE_STONE,AVENUE_STONE};
   float y=up(base),H=top-base;
   float hall=y+3*g.storey,attic=down(top-fminf(92,.26f*H));
   Outline o=Outline::block(-55,50,-51,51,7);
   porch(o,y,hall);
   mass(o.inset(-2),hall-.4f,hall+2,AVENUE_STONE);
   float loggia=H>430?down(mix(hall,attic,.61f)):attic;
   if(loggia<2085)loggia=fminf(attic,up(2085));
   auto trunk=[&](const Outline& p,float a,float b){
     storeys(p,a,b,r);
     fins(p,a,b,g.bay*4,0,.5f,-1.1f,1.52f,AVENUE_METAL);
     if(close)fins(p,a,b,g.bay,0,.26f,2.3f,-1.7f,AVENUE_METAL);
     coat(AVENUE_LAMP);
     marks(p,g.bay*4,0,2,[&](V q,V n,int,int){
       for(float h=b-3*g.storey;h>a;h-=9*g.storey)cube(at(q+n*1.72f,h),v(.5f,3.1f,.5f),AVENUE_LAMP);
     });
   };
   trunk(o,hall+2,loggia);
   Outline upper=o;
   if(loggia<attic){
     arcade(o.inset(1),loggia+2,loggia+2+4*g.storey,g.bay*4);
     upper=Outline::block(-48,44,-44,44,7);
     parapet(o,loggia+4+4*g.storey,AVENUE_STONE);
     garden(o.inset(.8f),upper,loggia+4+4*g.storey,5.6f);
     trunk(upper,loggia+4+4*g.storey,attic);
   }
   float room=top-attic;
   parapet(upper,attic,AVENUE_STONE);
   for(int i=0;i<upper.size();i+=2){
     V q=mix(upper.corner(i),upper.corner(i+1),.5f),in=unit(upper.centre()-q);
     V foot=at(q+in*4,attic);
     coat(AVENUE_STONE);
     m.drum(foot,.23f*room,3.3f,2.7f,AVENUE_STONE,8);
     m.drum(foot+Y*(.23f*room),.05f*room,3.5f,3.5f,AVENUE_METAL,8);
     coat(AVENUE_LAMP);m.drum(foot+Y*(.28f*room),.07f*room,2.1f,2.1f,AVENUE_LAMP,8);
     coat(CUPOLA_COPPER);m.drum(foot+Y*(.35f*room),.13f*room,3.1f,.2f,CUPOLA_COPPER,8);
   }
   Outline hallPlan=upper.inset(11);
   float eaves=attic+.36f*room;
   walls(hallPlan.inset(5),attic,eaves,AVENUE_ROOM);
   coat(AVENUE_STONE);
   marks(hallPlan,g.bay*2,0,1.5f,[&](V q,V,int,int){
     m.drum(at(q,attic),eaves-attic,1.5f,1.24f,AVENUE_STONE,12);
     m.drum(at(q,eaves-2.2f),2,1.3f,2.2f,AVENUE_METAL,12);
   });
   mass(hallPlan.inset(-2.2f),eaves,eaves+.045f*room,AVENUE_STONE);
   band(hallPlan.inset(-2.2f),eaves+.045f*room,eaves+.06f*room,1,.8f,AVENUE_METAL,true);
   float deck=eaves+.05f*room;
   V mid=hallPlan.centre();
   vault(mid.x,mid.z,24,54,deck,.31f*room,CUPOLA_COPPER);
   Outline lantern=Outline::drum(mid.x,mid.z,8.5f,12);
   float neck=deck+.27f*room;
   walls(lantern,neck,neck+.14f*room,CUPOLA_GLASS);
   coat(AVENUE_METAL);
   for(int i=0;i<12;i++)beam(at(lantern.corner(i),neck),at(lantern.corner(i),neck+.14f*room),.8f,AVENUE_METAL);
   mass(lantern.inset(-1.2f),neck+.14f*room,neck+.155f*room,AVENUE_METAL);
   dome(at(mid,neck+.155f*room),8.6f,.07f*room,16,CUPOLA_COPPER,AVENUE_METAL);
   mast(at(mid,neck+.21f*room),top-neck-.21f*room,.9f);
 }

 void twin(float base,float top){
   Rhythm r{.55f,.42f,.16f,1.1f,.5f,1,.16f,.42f,.9f,AVENUE_METAL,AVENUE_METAL};
   float y=up(base),H=top-base,hall=y+3*g.storey;
   float roof[]={down(top-fminf(34,.12f*H)),down(base+(.71f+.11f*d())*H)};
   if(d()<.5f)std::swap(roof[0],roof[1]);
   Outline podium=Outline::block(-55,50,-54,54);
   porch(podium,y,hall);
   parapet(podium,hall,AVENUE_METAL);
   garden(podium.inset(1),podium.inset(6),hall,4.6f);
   float low=fminf(roof[0],roof[1]);
   Outline slot=Outline::block(-40,38,-10,10);
   storeys(slot,hall,low+3*g.storey,{.4f,.5f,.1f,.9f,.2f,2,.3f,.2f,0,AVENUE_STONE,AVENUE_METAL});
   parapet(slot,low+3*g.storey,AVENUE_METAL);
   for(float c:{-5.f,5.f})lift(v(-40,0,c),v(-1,0,0),hall,low);
   for(int k=0;k<2;k++){
     float s=k?1.f:-1.f;
     float c0=k?9.f:-54.f,c1=k?54.f:-9.f;
     float height=roof[k],from=hall;
     int parts=std::max(1,int((height-hall)/178));
     for(int j=0;j<parts;j++){
       float to=j==parts-1?height:up(mix(hall,height,(j+1.f)/parts));
       Outline o=Outline::block(-55,46,c0,c1,3.4f);
       float gap=j<parts-1?3*g.storey:0;
       storeys(o,from,to-gap,r);
       if(gap>0)(j+k)%2?louvres(o,to-gap,to):court(o,to-gap,to,8.4f,g.bay*5);
       from=to;
     }
     Outline o=Outline::block(-55,46,c0,c1,3.4f);
     parapet(o,height,AVENUE_METAL);
     V mid=o.centre();
     bool lead=height>low;
     if(lead){
       Outline house=Outline::block(-30,30,c0+9,c1-9);
       storeys(house,height,height+3*g.storey,r);
       parapet(house,height+3*g.storey,AVENUE_METAL);
       clutter(house.inset(2),height+3*g.storey,9);
       crane(at(-33,height,mid.z+9*s),fminf(24,.7f*(top-height)),31,PI*(side>0?.86f:.14f)+.3f);
       mast(at(12,height+3*g.storey,mid.z),top-height-3*g.storey,1.1f);
     }else{
       garden(o.inset(1.4f),o.inset(13),height,6.4f);
       Outline pad=Outline::drum(-26,mid.z,14,24);
       mass(pad,height+1.2f,height+2.6f,AVENUE_METAL);
       lid(pad.inset(.7f),height+2.7f,APRON);
       band(pad.inset(1.6f),height+2.7f,height+2.86f,.7f,0,AVENUE_LAMP,true);
       Outline house=Outline::block(-4,36,c0+8,c1-8);
       storeys(house,height,height+2*g.storey,r);
       parapet(house,height+2*g.storey,AVENUE_METAL);
       clutter(house.inset(2),height+2*g.storey,6);
     }
     if(close)cradle(v(-55,0,mid.z),v(-1,0,0),mix(hall,height,.35f+.4f*d()),height);
   }
   for(float h=up(hall+.24f*(low-hall));h<low-20;h+=up(.29f*(low-hall))){
     Outline link=Outline::block(-52,-41,-10,10);
     mass(link,h-1.4f,h,AVENUE_METAL);
     walls(link.inset(.7f),h,h+2*g.storey,AVENUE_ROOM);
     mass(link,h+2*g.storey,h+2*g.storey+1.3f,AVENUE_METAL);
     coat(AVENUE_METAL);
     for(int j=0;j<4;j++){
       float a=-10+j*5.f;
       beam(at(-52,h,a),at(-52,h+2*g.storey,a+(j%2?0.f:5.f)),.62f,AVENUE_METAL);
       beam(at(-52,h,a+5),at(-52,h+2*g.storey,a+(j%2?0.f:5.f)),.62f,AVENUE_METAL);
     }
     band(link,h-1.7f,h-1.41f,.6f,-.4f,AVENUE_LAMP);
   }
 }

 void riggers(float base,float top){
   Rhythm r{1.1f,1.21f,.1f,2.1f,.42f,1,.26f,.34f,0,AVENUE_STONE,AVENUE_METAL};
   float y=up(base),H=top-base,hall=y+2*g.storey;
   float end=down(top-fminf(96,.24f*H));
   Outline o=Outline::block(-52,46,-49,49,13);
   porch(o,y,hall);
   storeys(o,hall,end,r);
   Outline cage=o.inset(-2.6f);
   float module=8*g.storey;
   int rows=std::max(2,int(roundf((end-hall)/module)));
   module=(end-hall)/rows;
   coat(AVENUE_METAL);
   for(int i=0;i<cage.size();i++){
     V n=cage.normal(i);
     if(!seen(n))continue;
     V a=cage.corner(i),b=cage.corner(i+1);
     int cells=len(b-a)>40?2:1;
     for(int j=0;j<rows;j++){
       float lo=hall+j*module,hi=lo+module;
       for(int c=0;c<cells;c++){
         V p=mix(a,b,float(c)/cells),q=mix(a,b,(c+1.f)/cells),x=mix(p,q,.5f);
         bool flip=(j+c)%2;
         beam(at(p,flip?hi:lo),at(q,flip?lo:hi),1.9f,AVENUE_METAL);
         if(close){
           beam(at(p+n*1.05f,flip?hi:lo),at(q+n*1.05f,flip?lo:hi),.42f,WEATHERED);
           cube(at(x+n*.4f,.5f*(lo+hi)),v(3.2f,3.2f,3.2f),WEATHERED);
         }
       }
       beam(at(a,hi),at(b,hi),1.5f,WEATHERED);
       if(j%2==0){
         coat(AVENUE_LAMP);
         beam(at(mix(a,b,.04f)+n*.5f,hi-1.1f),at(mix(a,b,.96f)+n*.5f,hi-1.1f),.29f,AVENUE_LAMP);
         coat(AVENUE_METAL);
       }
       if(close)for(int c=0;c<=cells;c++){
         V p=mix(a,b,float(c)/cells);
         beam(at(p,hi),at(p-n*2.8f,hi),.8f,WEATHERED);
         cube(at(p+n*.7f,hi),v(2.9f,3.4f,2.9f),AVENUE_METAL);
         if(d()<.4f){coat(AVENUE_LAMP);cube(at(p+n*2.1f,hi-2.2f),v(.5f,.8f,.5f),AVENUE_LAMP);coat(AVENUE_METAL);}
       }
     }
     post(a,n,2.3f,1.1f,1.1f,y,end,AVENUE_METAL);
     post(b,n,2.3f,1.1f,1.1f,y,end,AVENUE_METAL);
   }
   for(int j=1;j<rows;j++){
     float level=hall+(j+.12f)*module;
     if(level<2075)continue;
     if((j+order)%3==1)hangar(v(-52,0,j%2?-15.f:16.f),v(-1,0,0),up(level),21,8.4f,10.5f);
     if((j+order)%3==0)hangar(v(j%2?-12.f:18.f,0,-49),v(0,0,-1),up(level),19,8.4f,9.5f);
   }
   parapet(o,end,AVENUE_METAL);
   clutter(o.inset(16),end,6);
   float room=top-end,ring=end+.52f*room;
   V mid=o.centre();
   coat(AVENUE_METAL);
   Outline hoop=Outline::drum(mid.x,mid.z,20,8),belt=Outline::drum(mid.x,mid.z,33,8);
   for(int i=0;i<8;i++){
     V a=cage.corner(i),b=belt.corner(i+4),c=hoop.corner(i+4);
     beam(at(a,end),at(b,mix(end,ring,.55f)),2.1f,AVENUE_METAL);
     beam(at(b,mix(end,ring,.55f)),at(c,ring),1.8f,AVENUE_METAL);
     beam(at(b,mix(end,ring,.55f)),at(belt.corner(i+5),mix(end,ring,.55f)),1.2f,WEATHERED);
     beam(at(a,end),at(belt.corner(i+5),mix(end,ring,.55f)),.9f,WEATHERED);
     beam(at(b,mix(end,ring,.55f)),at(hoop.corner(i+5),ring),.8f,WEATHERED);
     beam(at(c,ring),at(mid,end+.86f*room),1.1f,AVENUE_METAL);
     beam(at(c,ring),at(hoop.corner(i+5),ring),1.7f,AVENUE_METAL);
   }
   Outline pod=Outline::drum(mid.x,mid.z,14,16);
   float hang=end+.16f*room;
   mass(pod,hang-1.5f,hang,AVENUE_METAL);
   walls(pod.inset(.8f),hang,hang+2*g.storey,AVENUE_ROOM);
   mass(pod,hang+2*g.storey,hang+2*g.storey+1.4f,AVENUE_METAL);
   dome(at(mid,hang+2*g.storey+1.4f),13,.08f*room,16,CUPOLA_GLASS,AVENUE_METAL);
   coat(AVENUE_METAL);
   for(int i=0;i<8;i++)beam(at(pod.corner(2*i),hang+2*g.storey),at(hoop.corner(i),ring),.34f,INK);
   mast(at(mid,ring),top-ring,1.7f);
   crane(at(mid.x-27,end,mid.z+24),.36f*room,34,side>0?2.5f:.6f);
 }

 void clinic(float base,float top){
   Rhythm r{.5f,1.62f,.12f,1.62f,.12f,6,.42f,.06f,0,AVENUE_STONE,AVENUE_METAL};
   float y=up(base),H=top-base,hall=y+2*g.storey;
   float end=down(top-fminf(66,.24f*H));
   Outline o=Outline::block(-55,48,-52,52,19,6);
   porch(o,y,hall);
   int parts=std::max(1,int((end-hall)/104));
   float low=hall;
   for(int s=0;s<parts;s++){
     float high=s==parts-1?end:up(mix(hall,end,(s+1.f)/parts));
     float gap=s<parts-1?3*g.storey:0;
     Outline p=high>2085?o.inset(4.f*std::min(s,3)):o;
     storeys(p,low,high-gap,r);
     if(close)for(float h=low+g.storey;h<high-gap;h+=g.storey)band(p,h+.62f,h+.8f,.1f,1.25f,AVENUE_METAL);
     if(gap>0)s%2?louvres(p,high-gap,high):court(p,high-gap,high,8,g.bay*4);
     low=high;
   }
   float room=top-end;
   Outline crown=end>2085?o.inset(4.f*std::min(parts-1,3)):o;
   parapet(crown,end,AVENUE_STONE);
   garden(crown.inset(1),crown.inset(8),end,4.8f);
   V mid=crown.centre();
   float level=end;
   for(int k=0;k<3;k++){
     float radius=34-7.5f*k,next=level+.2f*room;
     Outline ward=Outline::drum(mid.x+3*k,mid.z+(k%2?4:-3),radius,36);
     mass(ward.inset(4),level,next,AVENUE_ROOM);
     mass(ward,next-1.7f,next+.4f,AVENUE_STONE);
     band(ward,next-2,next-1.71f,.8f,-.5f,AVENUE_LAMP);
     rail(ward.inset(.4f),next+.4f);
     level=next+.4f;
   }
   Outline pad=Outline::drum(mid.x+6,mid.z-3,15,32);
   funnel(pad.inset(8),pad,level,level+3.2f,AVENUE_METAL);
   mass(pad,level+3.2f,level+4.2f,AVENUE_STONE);
   lid(pad.inset(.4f),level+4.3f,APRON);
   band(pad.inset(1.2f),level+4.3f,level+4.5f,.6f,0,AVENUE_LAMP,true);
   mast(at(mid.x+26,end,mid.z+20),top-end,1.2f);
   if(close)cradle(v(-55+(end>2085?4.f*std::min(parts-1,3):0),0,-14),v(-1,0,0),mix(hall,end,.57f),end);
 }

 void signal(float base,float top){
   Rhythm r{1.5f,.7f,.1f,1.5f,.8f,0,0,0,0,AVENUE_STONE,AVENUE_METAL};
   float y=up(base),H=top-base,hall=y+3*g.storey;
   float end=down(top-fminf(118,.3f*H));
   Outline o=Outline::drum(-1,0,53,24);
   Outline skirt=Outline::block(-55,50,-54,54,16);
   porch(skirt,y,hall);
   parapet(skirt,hall,AVENUE_STONE);
   garden(skirt.inset(1),skirt.inset(5),hall,4.7f);
   int parts=std::max(1,int(roundf((end-hall)/148)));
   float low=hall;
   for(int s=0;s<parts;s++){
     float high=s==parts-1?end:up(mix(hall,end,(s+1.f)/parts));
     float gap=4*g.storey;
     Outline p=Outline::drum(-1,0,53-(high>2085?5.5f*std::min(s,3):0),24);
     storeys(p,low,high-gap,r);
     coat(AVENUE_METAL);
     for(int i=0;i<p.size();i++){
       V q=p.corner(i),n=unit(q-v(-1,0,0));
       if(!seen(n))continue;
       bool main=i%3==0;
       post(q,n,main?1.9f:.8f,1.6f,main?2.2f:.9f,low,high-gap,main?AVENUE_STONE:AVENUE_METAL);
       if(main)post(q+n*2.3f,n,.5f,.2f,.3f,low,high-gap,AVENUE_METAL);
     }
     Outline belt=p.inset(-3.4f);
     funnel(p,belt,high-gap-4,high-gap,AVENUE_METAL);
     lid(belt,high-gap,AVENUE_STONE);
     walls(belt.inset(.5f),high-gap,high-1,AVENUE_ROOM);
     band(belt,high-gap-.6f,high-gap+.7f,.8f,.3f,AVENUE_METAL);
     band(belt,high-gap+2*g.storey-.3f,high-gap+2*g.storey+.3f,.6f,.2f,AVENUE_METAL);
     band(belt.inset(-.2f),high-gap+.72f,high-gap+.98f,.3f,0,AVENUE_LAMP);
     mass(belt,high-1,high+.6f,AVENUE_METAL);
     coat(AVENUE_METAL);
     for(int i=0;i<belt.size();i++)if(seen(belt.normal(i)))beam(at(belt.corner(i),high-gap),at(belt.corner(i),high-1),.6f,AVENUE_METAL);
     low=high;
   }
   float room=top-end,radius=43-(end>2085?5.5f*std::min(parts-1,3):0);
   Outline deck=Outline::drum(-1,0,radius,24);
   lid(deck.inset(-4),end+.7f,AVENUE_STONE);
   rail(deck.inset(-4),end+.7f);
   float cap=end+.34f*room;
   walls(deck.inset(12),end,cap,AVENUE_ROOM);
   coat(AVENUE_STONE);
   for(int i=0;i<24;i++){
     V a=deck.corner(i),b=deck.inset(3).corner(i);
     beam(at(a,end),at(b,cap),1.7f,i%3?AVENUE_METAL:AVENUE_STONE);
     beam(at(b,cap),at(deck.inset(12).corner(i),cap+.06f*room),1.1f,AVENUE_METAL);
   }
   mass(deck.inset(1.4f),cap,cap+1.8f,AVENUE_METAL);
   funnel(deck.inset(3),deck.inset(20),cap+1.8f,cap+.16f*room,CUPOLA_COPPER);
   float peak=cap+.16f*room;
   mass(deck.inset(19),peak,peak+1.1f,AVENUE_STONE);
   for(int i=0;i<5;i++){
     float a=.6f+i*2*PI/5,l=radius-15;
     V q=at(-1+l*cosf(a),cap+.09f*room,l*sinf(a));
     dish(q+Y*7,v(-side*(.6f+.4f*cosf(a)),.44f,-.4f+.8f*sinf(a)),6.4f-.5f*(i%3));
   }
   for(int k=0;k<4;k++){
     Outline hoop=Outline::drum(-1,0,7.4f-1.4f*k,8);
     float a=mix(peak,top,.13f*k),b=mix(peak,top,.13f*(k+1));
     coat(AVENUE_METAL);
     Outline next=Outline::drum(-1,0,7.4f-1.4f*(k+1),8);
     for(int i=0;i<8;i++){
       beam(at(hoop.corner(i),a),at(next.corner(i),b),.62f,AVENUE_METAL);
       beam(at(hoop.corner(i),a),at(next.corner(i+1),b),.31f,AVENUE_METAL);
     }
     mass(next.inset(-1.2f),b,b+.6f,AVENUE_METAL);
   }
   mast(at(-1,mix(peak,top,.52f),0),.48f*(top-peak),1.5f);
 }

 void works(float base,float top){
   Rhythm r{.9f,.8f,.1f,1.4f,.7f,2,.6f,.5f,3,AVENUE_STONE,AVENUE_METAL};
   float y=up(base),H=top-base,hall=y+2*g.storey;
   float offices=up(hall+.3f*H),end=down(top-fminf(88,.36f*H));
   Outline o=Outline::block(-55,50,-52,52);
   porch(o,y,hall);
   storeys(o,hall,offices,r);
   float low=offices;
   Outline p=Outline::block(-52,46,-48,48);
   int parts=std::max(1,int((end-offices)/64));
   for(int s=0;s<parts;s++){
     float high=s==parts-1?end:up(mix(offices,end,(s+1.f)/parts));
     float middle=down(mix(low,high,.62f));
     louvres(p,low,middle);
     storeys(p,middle,high,r);
     low=high;
   }
   coat(AVENUE_METAL);
   for(int j=0;j<7;j++){
     float c=-40+j*4.7f+(j>3?22:0),radius=j%3==0?1.9f:1.1f;
     V foot=at(-54.2f-radius,hall,c);
     m.seed=.2f+.09f*j;
     m.tube(foot,foot+Y*(end-hall+9),radius,radius,j%3==0?CLADDING:j%2?AVENUE_METAL:ENAMEL,14);
     for(float h=hall+6;h<end;h+=19){
       V q=at(-54.2f-radius,h,c);
       m.drum(q,.8f,1.22f*radius,1.22f*radius,WEATHERED,14);
       beam(q,at(-50,h,c),.5f,WEATHERED);
     }
     V bend=at(-54.2f-radius,end+9,c);
     m.tube(bend,at(-40,end+12,c),radius,radius,WEATHERED,14);
   }
   for(float h=offices;h<end-10;h+=5*g.storey){
     Outline walk=Outline::block(-56.5f,-51,-51,51);
     mass(walk,h-.4f,h,GRATING);
     rail(walk,h);
   }
   for(int k=0;k<2;k++){
     float h=mix(offices,end,.3f+.42f*k);
     V hub=at(-52.4f,h,k?22.f:-30.f),n=v(-side,0,0);
     coat(AVENUE_METAL);
     m.tube(hub,hub+n*3.2f,11.6f,11.6f,AVENUE_STONE,32);
     m.tube(hub+n*3.1f,hub+n*3.4f,10.4f,10.4f,INK,32);
     m.tube(hub+n*3.2f,hub+n*4.6f,2.1f,1.4f,AVENUE_METAL,16);
     for(int i=0;i<9;i++){
       float a=i*2*PI/9;
       V e=Y*cosf(a)+Z*sinf(a),t=Y*-sinf(a)+Z*cosf(a),c=hub+n*3.8f;
       m.quad(c+e*2,c+e*9.8f-t*1.3f,c+e*9.8f+t*1.7f+n*.7f,c+e*2+t*1.2f+n*.7f,CLADDING);
     }
     for(int i=-3;i<=3;i++)beam(hub+n*5+Y*(i*3.1f)-Z*sqrtf(116-9.6f*i*i),hub+n*5+Y*(i*3.1f)+Z*sqrtf(116-9.6f*i*i),.3f,WEATHERED);
   }
   parapet(p,end,AVENUE_STONE);
   clutter(p.inset(4),end,10);
   float room=top-end;
   for(int k=0;k<3;k++){
     float radius=k==1?17.f:13.f,rise=room*(k==1?.86f:.61f+.1f*k);
     V foot=at(k==1?18.f:-22.f,end,k==0?-29.f:k==1?4.f:30.f);
     for(int j=0;j<7;j++){
       auto waist=[&](float t){return radius*(.74f+.62f*(t-.68f)*(t-.68f));};
       float a=j/7.f,b=(j+1)/7.f;
       m.seed=.31f+.05f*(j%3);
       m.drum(foot+Y*(6+rise*a*.92f),rise*.92f/7,waist(a),waist(b),j==6?AVENUE_STONE:CLADDING,28);
       m.drum(foot+Y*(6+rise*b*.92f-.5f),.9f,waist(b)+.5f,waist(b)+.5f,WEATHERED,28);
     }
     m.drum(foot+Y*(6+.92f*rise+.45f),.1f,.7f*radius,.7f*radius,INK,28);
     coat(AVENUE_METAL);
     for(int j=0;j<14;j++){
       float a=j*PI/7;V e=v(cosf(a),0,sinf(a));
       beam(foot+e*(1.14f*radius),foot+e*(1.02f*radius)+Y*7,.9f,AVENUE_METAL);
     }
     cube(foot+Y*(7+.92f*rise)+X*(.75f*radius),rgb(.8f),BEACON);
   }
   mast(at(34,end,-34),room,1);
 }

 void oriels(const Outline& o,float y0,float y1,float step){
   marks(o,step,0,4,[&](V q,V n,int,int i){
     V e=unit(o.edge(i));
     Outline bay;
     bay.p={q-e*3.6f-n*.2f,q-e*2.1f+n*1.9f,q+e*2.1f+n*1.9f,q+e*3.6f-n*.2f};
     auto side3=[&](float lo,float hi,float grow,U mat){
       coat(mat);
       V c=q+n*.5f;
       for(int k=0;k<3;k++){
         V a=c+(bay.p[k]-c)*grow,b=c+(bay.p[k+1]-c)*grow;
         sheet(a,b,lo,hi,mat);
         if(mat!=AVENUE_ROOM)for(float h:{lo,hi})m.tri(at(c,h),at(a,h),at(b,h),mat);
       }
     };
     side3(y0,y1,1,AVENUE_ROOM);
     for(float h=y0;h<=y1+.1f;h+=g.storey)side3(h-.42f,h+.2f,1.09f,AVENUE_STONE);
     side3(y1+.2f,y1+1.1f,.95f,CUPOLA_COPPER);
     coat(AVENUE_METAL);
     for(V k:bay.p)beam(at(k,y0),at(k,y1),.3f,AVENUE_METAL);
   });
 }
 void hotel(float base,float top){
   Rhythm r{1.1f,.42f,.12f,1.2f,1.1f,3,.8f,.5f,2.4f,AVENUE_STONE,AVENUE_STONE};
   float y=up(base),H=top-base,hall=y+3*g.storey;
   float end=down(top-fminf(84,.31f*H));
   Outline o=Outline::block(-53,49,-50,50);
   porch(o,y,hall);
   mass(o.inset(-1.6f),hall-.3f,hall+1,AVENUE_STONE);
   float lounge=down(mix(hall,end,.57f));
   if(lounge<2085)lounge=end;
   Outline upper=lounge<end?Outline::block(-45,45,-42,42):o;
   storeys(o,hall+1,lounge,r);
   for(float s=hall+4*g.storey;s+9*g.storey<lounge;s+=12*g.storey)oriels(o,s,s+9*g.storey,g.bay*6);
   if(lounge<end){
     court(o,lounge,lounge+4*g.storey,9,g.bay*3);
     storeys(upper,lounge+4*g.storey,end,r);
     for(float s=lounge+7*g.storey;s+9*g.storey<end;s+=12*g.storey)oriels(upper,s,s+9*g.storey,g.bay*6);
   }
   float room=top-end;
   for(float s:{-1.f,1.f}){
     float a=upper.p[0].x+4,c=s*(upper.p[2].z-4);
     Outline turret=Outline::drum(a,c,8.2f,14);
     float from=lounge<end?lounge+4*g.storey:hall+1,head=end+.2f*room;
     walls(turret.inset(.4f),from,head,AVENUE_ROOM);
     for(float h=up(from);h<head;h+=g.storey*(close?1:3))band(turret,h-.4f,h+.18f,.5f,.1f,AVENUE_STONE);
     coat(AVENUE_STONE);
     for(int i=0;i<14;i++)if(seen(unit(turret.corner(i)-turret.centre())))post(turret.corner(i),unit(turret.corner(i)-turret.centre()),.7f,.5f,.35f,from,head,AVENUE_STONE);
     mass(turret.inset(-1.3f),head,head+1.4f,AVENUE_STONE);
     band(turret.inset(-1),head-.3f,head-.02f,.5f,0,AVENUE_LAMP);
     dome(at(turret.centre(),head+1.4f),8.6f,.17f*room,14,CUPOLA_COPPER,AVENUE_METAL);
     mast(at(turret.centre(),head+.16f*room),.2f*room,.45f);
   }
   parapet(upper,end,AVENUE_STONE);
   Outline attic=upper.inset(3);
   float eaves=end+2*g.storey;
   storeys(attic,end,eaves,r);
   band(attic,eaves-.6f,eaves+.9f,1,1.6f,AVENUE_STONE,true);
   float ridge=eaves+.34f*room;
   Outline crest=attic.inset(13);
   funnel(attic,crest,eaves+.9f,ridge,CUPOLA_COPPER);
   coat(AVENUE_METAL);
   for(int i=0;i<4;i++){
     beam(at(attic.corner(i),eaves+.9f),at(crest.corner(i),ridge),1.1f,AVENUE_METAL);
     V n=attic.normal(i);
     if(!seen(n))continue;
     int count=int(len(attic.edge(i))/9);
     for(int j=1;j<count;j++){
       float t=float(j)/count;
       V a=mix(attic.corner(i),attic.corner(i+1),t),b=mix(crest.corner(i),crest.corner(i+1),t);
       beam(at(a,eaves+.9f),at(b,ridge),.4f,AVENUE_METAL);
       V q=mix(a,b,.23f);
       float h=mix(eaves+.9f,ridge,.23f);
       crate(q.x+n.x*2,h+1.5f,q.z+n.z*2,3.2f,3.6f,3.2f,AVENUE_ROOM);
       crate(q.x+n.x*2,h+3.6f,q.z+n.z*2,4,.7f,4,CUPOLA_COPPER);
     }
   }
   parapet(crest,ridge,AVENUE_METAL);
   V mid=crest.centre();
   float level=ridge;
   for(int k=0;k<3;k++){
     Outline tier=Outline::drum(mid.x,mid.z,17-4.6f*k,16);
     float next=level+.105f*room;
     walls(tier,level,next,k==1?CUPOLA_GLASS:AVENUE_ROOM);
     coat(AVENUE_METAL);
     for(int i=0;i<16;i++)beam(at(tier.corner(i),level),at(tier.corner(i),next),.62f,AVENUE_METAL);
     mass(tier.inset(-1.2f),next-.4f,next+.8f,AVENUE_STONE);
     band(tier.inset(-1),next-.62f,next-.41f,.4f,0,AVENUE_LAMP,true);
     level=next+.8f;
   }
   dome(at(mid,level),7.4f,fmaxf(2,.36f*(top-level)),16,CUPOLA_COPPER,AVENUE_METAL);
   mast(at(mid,level+.3f*(top-level)),.7f*(top-level),.8f);
   blade(v(upper.p[0].x,0,0),v(-1,0,0),mix(hall,end,.44f),mix(hall,end,.44f)+34,5.4f);
 }
};

inline U orderOf(int side,int lot){
 constexpr U right[]={SIGNAL,TENEMENT,HOTEL,BANK,WORKS,SIGNAL,CLINIC,TENEMENT,TWIN,CLINIC,RIGGERS,HOTEL,BANK,TWIN};
 constexpr U left[]={BANK,WORKS,CLINIC,RIGGERS,HOTEL,BANK,TENEMENT,TWIN,SIGNAL,BANK,HOTEL,CLINIC,TWIN,RIGGERS};
 constexpr U eastRise[]={BANK,RIGGERS,WORKS,HOTEL,CLINIC,TENEMENT,SIGNAL};
 constexpr U westRise[]={HOTEL,TENEMENT,CLINIC,BANK,TWIN,SIGNAL,WORKS};
 int k=lot+24;
 if(k>=0&&k<14)return side>0?right[k]:left[k];
 k=lot+1;
 if(k>=0&&k<7)return side>0?eastRise[k]:westRise[k];
 return U(3*lot+2+(side>0?4:0))%lotOrders;
}
inline void tower(Mesh& m,V base,float height){
 const float saved=m.seed;
 int side=base.x<0?-1:1,lot=int(roundf(base.z/lotPitch));
 U order=orderOf(side,lot);
 bool close=(lot>=-24&&lot<=-9)||(lot>=-2&&lot<=6);
 bool rail=lot>=-23&&lot<=-21;
 Mason hand{m,side,base.z,order,Dice{hash32(U(lot+313)*92821u+U(side+1)*6007u)},close,rail};
 float top=base.y+height;
 switch(order){
 case TENEMENT:hand.tenement(base.y,top);break;
 case BANK:hand.bank(base.y,top);break;
 case TWIN:hand.twin(base.y,top);break;
 case RIGGERS:hand.riggers(base.y,top);break;
 case CLINIC:hand.clinic(base.y,top);break;
 case SIGNAL:hand.signal(base.y,top);break;
 case WORKS:hand.works(base.y,top);break;
 default:hand.hotel(base.y,top);
 }
 m.seed=saved;
}
}
