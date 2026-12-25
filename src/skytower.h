#pragma once
#include "mesh.h"
#include "roofs.h"
#include "skytower_layout.h"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace skytower {
enum Type:int{LATTICE,GARDENS,BUNDLE,SAIL,BELFRY,WATERWORKS,MOORING,OBSERVATORY,PORTAL,ORGAN,SOLAR,MAST,CRYSTAL,types,KEPT=types,HALLS,STEPS,SUSPENDED,TERRACED};
using Plan=std::vector<V>;
inline Plan turned(int n,float w,float depth,float phase=0){
 Plan o;
 for(int i=0;i<n;i++){float a=phase+2*PI*i/n;o.push_back(v(w*cosf(a),0,depth*sinf(a)));}
 return o;
}
inline Plan bounds(float x0,float x1,float z0,float z1,float c=0){
 if(c<=0)return {v(x1,0,z0),v(x1,0,z1),v(x0,0,z1),v(x0,0,z0)};
 return {v(x1,0,z0+c),v(x1,0,z1-c),v(x1-c,0,z1),v(x0+c,0,z1),v(x0,0,z1-c),v(x0,0,z0+c),v(x0+c,0,z0),v(x1-c,0,z0)};
}
inline Plan block(float w,float depth,float c=0){return bounds(-w,w,-depth,depth,c);}
inline Plan scaled(Plan a,float s){for(V& p:a)p=p*s;return a;}
inline Plan moved(Plan a,V by){for(V& p:a)p=p+by;return a;}
inline Plan blend(const Plan& a,const Plan& b,float s){
 Plan o;
 for(size_t i=0;i<a.size();i++)o.push_back(mix(a[i],b[i],s));
 return o;
}
inline V outward(const Plan& a,size_t i){V e=unit(a[(i+1)%a.size()]-a[i]);return v(e.z,0,-e.x);}
inline Plan grown(const Plan& a,float by){
 Plan o;
 size_t n=a.size();
 for(size_t i=0;i<n;i++){
   V p=outward(a,(i+n-1)%n),q=outward(a,i);
   o.push_back(a[i]+(p+q)*(by/(1+fmaxf(-.5f,dot(p,q)))));
 }
 return o;
}
struct Dress{U skin;float spacing,width,proud;int run,ledge;float lip;U rib;};

struct Mason{
 Mesh& m;V p;float r,q,h,yaw;int lod;Dice d;U palette;V east,south;
 V at(V a,float y)const{return p+east*a.x+south*a.z+Y*y;}
 V at(float x,float y,float z)const{return p+east*x+south*z+Y*y;}
 void coat(U skin){m.seed=pack({skin,palette,U(d.choose(4096))});}
 float snap(float y)const{return roundf((p.y+y)/group)*group-p.y;}
 void wall(const Plan& a,float y0,const Plan& b,float y1,U mat){
   size_t n=a.size();
   for(size_t i=0;i<n;i++){
     size_t j=(i+1)%n;
     m.quad(at(a[i],y0),at(b[i],y1),at(b[j],y1),at(a[j],y0),mat);
   }
 }
 void lid(const Plan& a,float y,U mat,bool up=true){
   V mid=rgb(0);
   for(V q:a)mid=mid+q/float(a.size());
   for(size_t i=0;i<a.size();i++){
     V s=at(a[i],y),t=at(a[(i+1)%a.size()],y);
     if(up)m.tri(at(mid,y),t,s,mat);
     else m.tri(at(mid,y),s,t,mat);
   }
 }
 void solid(const Plan& a,float y0,const Plan& b,float y1,U mat){wall(a,y0,b,y1,mat);lid(b,y1,mat);}
 void slab(const Plan& a,float y0,float y1,U mat){wall(a,y0,a,y1,mat);lid(a,y1,mat);lid(a,y0,mat,false);}
 void cone(const Plan& a,float y0,V tip,float y1,U mat){
   for(size_t i=0;i<a.size();i++)m.tri(at(a[(i+1)%a.size()],y0),at(a[i],y0),at(tip,y1),mat);
 }
 void bar(V a,V b,float w,U mat,float flat=1){
   V f=unit(b-a),x=unit(cross(f,fabsf(f.y)<.98f?Y:X))*(w*.5f),y=cross(f,x)*flat,o=(a+b)*.5f,z=(b-a)*.5f;
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);m.panel(o-y,x,z,mat);
 }
 void rib(V a,V b,V n,float w,float proud,U mat){
   V t=v(-n.z,0,n.x)*(.5f*w),e=n*proud;
   m.quad(a-t+e,a+t+e,b+t+e,b-t+e,mat);
   m.quad(a-t,a-t+e,b-t+e,b-t,mat);
   m.quad(a+t+e,a+t,b+t,b+t+e,mat);
   m.quad(b-t,b-t+e,b+t+e,b+t,mat);
 }
 V world(V n)const{return east*n.x+south*n.z;}
 void ribs(const Plan& a,float y0,const Plan& b,float y1,float spacing,float w,float proud,U mat){
   if(spacing<=0)return;
   for(size_t i=0;i<a.size();i++){
     size_t j=(i+1)%a.size();
     float l=len(a[j]-a[i]);
     V n=world(outward(a,i));
     int count=std::max(1,int(roundf(l/spacing)));
     for(int k=0;k<count;k++){
       float s=(k+.5f)/count;
       rib(at(mix(a[i],a[j],s),y0),at(mix(b[i],b[j],s),y1),n,w,proud,mat);
     }
   }
 }
 void shaft(const Plan& a,float y0,const Plan& b,float y1,Dress s){
   auto ring=[&](float y){return blend(a,b,sat((y-y0)/(y1-y0)));};
   int first=int(ceilf((p.y+y0)/group+.3f)),last=int(floorf((p.y+y1)/group-.3f));
   int run=lod?2*s.run:s.run,ledge=lod?2*s.ledge:s.ledge;
   float y=y0;
   U shade=s.skin;
   for(int k=first;k<=last+1;k++){
     bool plant=k<=last&&k%run==0,top=k==last+1;
     if(!plant&&!top)continue;
     float up=top?y1:k*group-p.y;
     if(up>y+1){
       coat(shade);
       wall(ring(y),y,ring(up),up,SKYTOWER_FACADE);
       ribs(ring(y),y,ring(up),up,lod?1.7f*s.spacing:s.spacing,s.width,s.proud,s.rib);
     }
     if(plant){
       float over=fminf(y1,up+group*.5f);
       coat(k%(2*run)?PLANT:LOBBY);
       wall(grown(ring(up),-2.6f),up,grown(ring(over),-2.6f),over,SKYTOWER_FACADE);
       coat(0);
       slab(grown(ring(over),s.lip),over-1.3f,over+2.9f,SKYTOWER_STONE);
       slab(grown(ring(up),s.lip),up-2.9f,up+1.3f,SKYTOWER_STONE);
       up=over;
     }
     y=up;
   }
   coat(0);
   for(int k=first;k<=last;k++)if(k%ledge==0&&k%run)slab(grown(ring(k*group-p.y),.61f*s.lip),k*group-p.y-1.7f,k*group-p.y+1.7f,s.rib);
 }
 void parapet(const Plan& a,float y,float rise,float lip=2.4f){
   coat(0);
   wall(grown(a,lip),y-3.1f,grown(a,lip),y+rise,SKYTOWER_STONE);
   lid(grown(a,lip),y-3.1f,SKYTOWER_STONE,false);
   lid(grown(a,lip),y+.6f*rise,SKYTOWER_STONE);
 }
 void drum(V c,float y,float rise,float w,float top,U mat,int n=0){
   if(!n)n=lod?8:14;
   Plan a=moved(turned(n,w,w),c),b=moved(turned(n,top,top),c);
   wall(a,y,b,y+rise,mat);lid(b,y+rise,mat);
 }
 void mast(V c,float y,float rise,float w){
   coat(0);
   drum(c,y,rise*.3f,w,w*.62f,SKYTOWER_METAL,6);
   drum(c,y+rise*.3f,rise*.45f,w*.49f,w*.31f,SKYTOWER_METAL,6);
   drum(c,y+rise*.75f,rise*.25f,w*.2f,w*.09f,SKYTOWER_METAL,5);
   m.box(at(c,y+rise),rgb(fmaxf(1.7f,.13f*w)),BEACON,yaw);
 }
 void trees(V a,V b,float y,float size){
   int count=std::max(1,int(len(b-a)/(1.3f*size)));
   for(int i=0;i<count;i++){
     if(d()<.17f)continue;
     V c=mix(a,b,(i+.3f+.4f*d())/count);
     float s=size*(.7f+.6f*d());
     coat(0);
     drum(c,y,.55f*s,.31f*s,.52f*s,SKYTOWER_LEAF,5);
     drum(c,y+.55f*s,.47f*s,.52f*s,.17f*s,SKYTOWER_LEAF,5);
   }
 }
 void landing(V n,float reach,float y,float size){
   V c=n*(reach+.55f*size);
   coat(0);
   drum(c,y-.33f*size,.33f*size-3,.21f*size,.93f*size,SKYTOWER_METAL,8);
   drum(c,y-3,3,size,size,SKYTOWER_STONE,lod?8:12);
   bar(at(n*(reach*.8f),y-.5f*size),at(c,y-4),.23f*size,SKYTOWER_METAL);
   if(lod)return;
   for(int j=0;j<8;j++){
     float a=PI*(j+.5f)/4;
     m.box(at(c+v(cosf(a),0,sinf(a))*(.93f*size),y+.9f),rgb(1.9f),SKYTOWER_LAMP,yaw);
   }
 }
 V aside()const{return v(p.x*east.x>0?1.f:-1.f,0,0);}
 void hedge(V a,V b,float y,float size){
   coat(0);
   V n=unit(b-a)*2.f,t=v(-n.z,0,n.x)*(.21f*size);
   Plan bed{a+n-t,b-n-t,b-n+t,a+n+t};
   slab(bed,y,y+.43f*size,SKYTOWER_LEAF);
   trees(a,b,y,size);
 }
 void hoist(V a,V b,V n,float y0,float y1,float w){
   V o=world(n),t=v(-n.z,0,n.x)*(.5f*w);
   coat(LOBBY);
   m.quad(at(a-t+n,y0),at(a+t+n,y0),at(b+t+n,y1),at(b-t+n,y1),SKYTOWER_FACADE);
   coat(0);
   for(float s:{-1.f,1.f})rib(at(a+t*(1.3f*s),y0),at(b+t*(1.3f*s),y1),o,.41f*w,.33f*w,SKYTOWER_METAL);
   for(int k=0;k<3;k++){
     float u=(k+d())/3;
     m.box(at(mix(a,b,u)+n*2.4f,mix(y0,y1,u)),v(.7f*w,.43f*w,.7f*w),SKYTOWER_LAMP,yaw);
   }
   m.box(at(b+n*(.2f*w),y1+.4f*w),v(2.1f*w,1.1f*w,2.1f*w),SKYTOWER_METAL,yaw);
 }
 void annex(float reach,float half,float top,Dress s){
   V n=aside();
   float a=.42f*reach,b=1.17f*r;
   top=snap(top);
   Plan wing=n.x>0?bounds(a,b,-half,half,.07f*r):bounds(-b,-a,-half,half,.07f*r);
   shaft(wing,-14,wing,top,s);
   parapet(wing,top,5.3f);
   V c=n*(.5f*(fmaxf(a,.86f*reach)+b));
   cityworks::roofPlant(m,at(c,top+3),.33f*half,1.7f,yaw,Dice{d.s+9},lod);
   if(!lod)hedge(n*(b-6)-v(0,0,.8f*half),n*(b-6)+v(0,0,.8f*half),top+3.2f,9);
 }
 void lattice(){
   int n=lod?12:20,spokes=lod?8:12;
   float waist=.71f+.08f*d(),roof=h-.62f*r,module=lod?6*group:4*group;
   float w=lod?.052f*r:.043f*r;
   Plan foot=turned(n,.79f*r,.79f*r*q),head=scaled(foot,waist);
   shaft(foot,-14,head,roof,{CURTAIN,0,0,0,8,3,2.7f,SKYTOWER_METAL});
   auto node=[&](float i,int k){
     float y=fminf(k*module,h),a=2*PI*(i+.5f*(k&1))/spokes,s=r*mix(1.f,waist,y/h);
     return at(v(s*cosf(a),0,s*q*sinf(a)),y);
   };
   int rows=std::max(2,int(roundf(h/module)));
   module=h/rows;
   coat(0);
   for(int k=0;k<rows;k++)for(int i=0;i<spokes;i++){
     float turn=k&1?1.f:0.f;
     bar(node(float(i),k),node(i+turn,k+1),w,SKYTOWER_STONE);
     bar(node(float(i),k),node(i+turn-1,k+1),w,SKYTOWER_STONE);
     if(k&1||k==rows-1)bar(node(float(i),k+1),node(i+1.f,k+1),.8f*w,SKYTOWER_STONE);
   }
   for(int k=1;k<rows;k+=2){
     float y=k*module;
     if(y<roof)slab(turned(n,.93f*r*mix(1.f,waist,y/h),.93f*r*q*mix(1.f,waist,y/h)),y-2.6f,y+2.6f,SKYTOWER_METAL);
   }
   parapet(head,roof,4);
   coat(LOBBY);
   drum(rgb(0),roof,.13f*r,.37f*r,.37f*r,SKYTOWER_FACADE);
   coat(0);
   drum(rgb(0),roof+.13f*r,.71f*r,.071f*r,.057f*r,SKYTOWER_METAL);
   for(int j=0;j<6;j++){
     V a=v(cosf(j*PI/3),0,q*sinf(j*PI/3));
     bar(at(a*(.36f*r),roof+.19f*r),at(a*(.36f*r),h+.09f*r),.061f*r,SKYTOWER_METAL,.31f);
     for(float y:{.23f,.61f})bar(at(rgb(0),roof+y*r),at(a*(.36f*r),roof+y*r),.029f*r,SKYTOWER_METAL);
   }
   mast(rgb(0),roof+.84f*r,.47f*r,.06f*r);
 }
 void gardens(){
   int side=d.choose(4),tiers=lod?5:7;
   float x0=-.89f*r,x1=.89f*r,z0=-.89f*r*q,z1=.89f*r*q;
   float y=-14,step=(h*.61f-.4f*r)/tiers;
   Dress homes{GRID,0,0,0,9,2,2.3f,SKYTOWER_STONE};
   for(int k=0;k<=tiers;k++){
     float up=k==tiers?h-.41f*r:snap(h*.39f+k*step);
     Plan a=bounds(x0,x1,z0,z1);
     shaft(a,y,a,up,homes);
     ribs(a,fmaxf(y,0.f),a,up,lod?51.f:33.6f,4.6f,2.6f,SKYTOWER_STONE);
     parapet(a,up,5.1f,2.9f);
     if(k==tiers)break;
     float cut=.29f;
     V s,t;
     int turn=(side+k)&3;
     float wx=x1-x0,wz=z1-z0;
     if(turn==0){x1-=cut*wx;s=v(x1+.5f*cut*wx,0,z0);t=v(x1+.5f*cut*wx,0,z1);}
     if(turn==1){z1-=cut*wz;s=v(x0,0,z1+.5f*cut*wz);t=v(x1,0,z1+.5f*cut*wz);}
     if(turn==2){x0+=cut*.7f*wx;s=v(x0-.35f*cut*wx,0,z0);t=v(x0-.35f*cut*wx,0,z1);}
     if(turn==3){z0+=cut*.7f*wz;s=v(x0,0,z0-.35f*cut*wz);t=v(x1,0,z0-.35f*cut*wz);}
     hedge(s,t,up+3,lod?17.f:14.f);
     y=up-2;
   }
   float roof=h-.41f*r,wx=.5f*(x1-x0),wz=.5f*(z1-z0),ridge=h;
   V c=v(.5f*(x0+x1),0,.5f*(z0+z1));
   Plan base=moved(block(.81f*wx,.81f*wz),c);
   m.seed=.6f;
   wall(base,roof+2,base,roof+.17f*r,CUPOLA_GLASS);
   Plan top=moved(block(.81f*wx,.7f),c);
   wall(base,roof+.17f*r,top,ridge,CUPOLA_GLASS);
   lid(top,ridge,SKYTOWER_METAL);
   coat(0);
   int bays=lod?3:6;
   for(int j=0;j<=bays;j++){
     float x=c.x+wx*.81f*(2.f*j/bays-1);
     for(float s:{-1.f,1.f}){
       V foot=v(x,0,c.z+s*.82f*wz),eave=foot;
       bar(at(foot,roof),at(eave,roof+.17f*r),.027f*r,SKYTOWER_METAL);
       bar(at(eave,roof+.17f*r),at(v(x,0,c.z),ridge),.027f*r,SKYTOWER_METAL);
     }
   }
   bar(at(c-v(.82f*wx,0,0),ridge),at(c+v(.82f*wx,0,0),ridge),.047f*r,SKYTOWER_METAL);
 }
 void bundle(){
   float cell=.357f*r,phase=PI/6;
   float order=float(d.choose(6)),turn=d()<.5f?-1.f:1.f;
   Dress office{PIERS,lod?0.f:.5f*cell,.079f*cell,.066f*cell,6,3,2.1f,SKYTOWER_METAL};
   for(int j=0;j<7;j++){
     float a=PI/3*(order+turn*j);
     V c=j==6?rgb(0):v(cosf(a),0,q*sinf(a))*(1.75f*cell);
     float top=j==6?h:h*(.96f-.053f*j-.021f*d());
     top=snap(top);
     if(j==6)top=h;
     Plan tube=moved(turned(6,cell,cell*fminf(1.f,q*1.06f),phase),c);
     shaft(tube,-14,tube,top,office);
     coat(0);
     for(int i=0;i<6;i++)rib(at(tube[i],-14),at(tube[i],top+4),world(unit(tube[i]-c)),.17f*cell,.09f*cell,SKYTOWER_STONE);
     parapet(tube,top,6.2f,2.8f);
     coat(PLANT);
     Plan plant=moved(turned(6,.61f*cell,.61f*cell*q,phase),c);
     solid(plant,top+3,plant,top+.34f*cell,SKYTOWER_FACADE);
     coat(0);
     slab(grown(plant,2.2f),top+.34f*cell,top+.34f*cell+2.8f,SKYTOWER_METAL);
   }
   for(float s:{-1.f,1.f})mast(v(.29f*cell*s,0,0),h+.35f*cell,s<0?.93f*r:.61f*r,.031f*r);
 }
 void sail(){
   int n=lod?8:14;
   float lean=d()<.5f?-1.f:1.f,girth=.55f*q*r,low=h*.79f;
   auto half=[&](int i){
     float x=-1+2.f*i/n;
     return v(.93f*r*x,0,girth*powf(fmaxf(0,1-x*x),.73f)+.055f*r);
   };
   auto crest=[&](float x){return low+2+(h-low-2)*powf(.5f*(1+lean*x/(.93f*r)),1.9f);};
   Plan body;
   for(int i=n;i>=0;i--){V a=half(i);a.z=-a.z;body.push_back(a);}
   for(int i=0;i<=n;i++)body.push_back(half(i));
   std::reverse(body.begin(),body.end());
   shaft(scaled(body,1.04f),-14,body,low,{CURTAIN,0,0,0,9,2,1.9f,SKYTOWER_METAL});
   coat(CURTAIN);
   size_t count=body.size();
   for(size_t i=0;i<count;i++){
     V a=body[i],b=body[(i+1)%count];
     m.quad(at(a,low),at(a,crest(a.x)),at(b,crest(b.x)),at(b,low),SKYTOWER_FACADE);
   }
   for(int i=0;i<n;i++){
     V a=half(i),b=half(i+1),a1=v(a.x,0,-a.z),b1=v(b.x,0,-b.z);
     m.seed=.7f;
     m.quad(at(a,crest(a.x)-3),at(b,crest(b.x)-3),at(b1,crest(b.x)-3),at(a1,crest(a.x)-3),CUPOLA_GLASS);
     coat(0);
     for(float s:{-1.f,1.f}){
       V u=v(a.x,0,s*a.z),w=v(b.x,0,s*b.z);
       bar(at(u,crest(u.x)),at(w,crest(w.x)),.047f*r,SKYTOWER_STONE);
     }
     bar(at(a,crest(a.x)),at(a1,crest(a.x)),.026f*r,SKYTOWER_METAL);
     for(float s:{-1.f,1.f}){
       V u=v(a.x,0,s*a.z);
       V out=world(v(0,0,s));
       if(i&&(!lod||i&1))rib(at(u*1.02f,h*.21f),at(u,crest(u.x)),out,.031f*r,.033f*r,SKYTOWER_STONE);
     }
   }
   Plan spine=bounds(lean>0?.88f*r:-1.02f*r,lean>0?1.02f*r:-.88f*r,-.15f*r,.15f*r,.03f*r);
   coat(0);
   solid(spine,-14,spine,h+.19f*r,SKYTOWER_STONE);
   for(int k=1;k<(lod?4:8);k++){
     float y=snap(h*(.3f+.085f*k));
     coat(LOBBY);
     Plan pod=bounds(lean>0?.97f*r:-1.09f*r,lean>0?1.09f*r:-.97f*r,-.1f*r,.1f*r);
     slab(pod,y,y+9,SKYTOWER_FACADE);
   }
   mast(v(lean*.95f*r,0,0),h+.19f*r,.41f*r,.034f*r);
 }
 void arch(V a,V b,float spring,float top,float thick,U mat){
   int n=lod?5:8;
   V mid=(a+b)*.5f,half=(b-a)*.5f;
   V out=unit(world(v(half.z,0,-half.x)));
   auto rim=[&](int i){float t=PI*i/n;return at(mid+half*-cosf(t),spring+(top-spring)*.86f*sinf(t));};
   for(int i=0;i<n;i++){
     V s=rim(i),t=rim(i+1);
     V hs=v(s.x,p.y+top,s.z),ht=v(t.x,p.y+top,t.z);
     for(float side:{0.f,-thick}){V e=out*side;m.quad(s+e,hs+e,ht+e,t+e,mat);}
     m.quad(s,t,t-out*thick,s-out*thick,mat);
   }
 }
 void belfry(){
   float w=.83f*r,z=.83f*r*fmaxf(.78f,q),c=.13f*r,top=.86f;
   float loggia=snap(h-1.71f*r),eave=loggia+.71f*r;
   Plan foot=block(w,z,c),head=scaled(foot,top);
   shaft(foot,-14,head,loggia,{PIERS,25.2f,4.9f,3.6f,7,2,2.6f,SKYTOWER_STONE});
   coat(0);
   for(int i=0;i<8;i+=2){
     V a=(foot[i]+foot[(i+7)%8])*.5f;
     V b=a*top;
     rib(at(a*.985f,-14),at(b*.985f,loggia),world(unit(v(a.x>0?1.f:-1.f,0,a.z>0?1.f:-1.f))),.19f*r,.071f*r,SKYTOWER_STONE);
   }
   parapet(head,loggia,5,.07f*r);
   annex(w,.66f*z,h*.53f,{PIERS,lod?0.f:25.2f,4.9f,3.6f,7,2,2.6f,SKYTOWER_STONE});
   Plan inner=scaled(head,.66f);
   coat(LOBBY);
   wall(inner,loggia,inner,eave,SKYTOWER_FACADE);
   float x=w*top,y=z*top,t=.115f*r;
   coat(0);
   for(float s:{-1.f,1.f})for(float u:{-1.f,1.f}){
     Plan pier=bounds(s>0?x-2*t:-x,s>0?x:-x+2*t,u>0?y-2*t:-y,u>0?y:-y+2*t);
     wall(pier,loggia,pier,eave,SKYTOWER_STONE);
   }
   for(float s:{-1.f,1.f}){
     for(int j=0;j<3;j++){
       float a=mix(-x+2*t,x-2*t,j/3.f),b=mix(-x+2*t,x-2*t,(j+1)/3.f);
       V l=v(a,0,s*y),e=v(b,0,s*y);
       if(s>0)std::swap(l,e);
       arch(l,e,loggia+.41f*r,eave,.09f*r,SKYTOWER_STONE);
       if(j)rib(at(v(a,0,s*(y-.07f*r)),loggia),at(v(a,0,s*(y-.07f*r)),loggia+.46f*r),world(v(0,0,s)),.055f*r,.066f*r,SKYTOWER_STONE);
       a=mix(-y+2*t,y-2*t,j/3.f);b=mix(-y+2*t,y-2*t,(j+1)/3.f);
       l=v(s*x,0,a);e=v(s*x,0,b);
       if(s<0)std::swap(l,e);
       arch(l,e,loggia+.41f*r,eave,.09f*r,SKYTOWER_STONE);
       if(j)rib(at(v(s*(x-.07f*r),0,a),loggia),at(v(s*(x-.07f*r),0,a),loggia+.46f*r),world(v(s,0,0)),.055f*r,.066f*r,SKYTOWER_STONE);
     }
   }
   Plan roof=grown(head,.06f*r);
   coat(0);
   slab(roof,eave,eave+.055f*r,SKYTOWER_STONE);
   Plan mid=scaled(head,.67f),high=scaled(head,.31f);
   wall(head,eave+.055f*r,mid,eave+.39f*r,SKYTOWER_METAL);
   wall(mid,eave+.39f*r,high,h-.12f*r,SKYTOWER_METAL);
   slab(grown(high,.025f*r),h-.12f*r,h-.08f*r,SKYTOWER_STONE);
   cone(high,h-.08f*r,rgb(0),h+.08f*r,SKYTOWER_METAL);
   for(int i=0;i<8;i++){
     bar(at(head[i],eave+.06f*r),at(mid[i],eave+.4f*r),.026f*r,SKYTOWER_STONE);
     bar(at(mid[i],eave+.4f*r),at(high[i],h-.11f*r),.022f*r,SKYTOWER_STONE);
   }
   mast(rgb(0),h+.05f*r,.43f*r,.029f*r);
 }
 void waterworks(){
   float deck=snap(h-1.43f*r),w=.85f*r;
   Plan foot=turned(8,w,w*q,PI/8),head=scaled(foot,.83f);
   shaft(foot,-14,head,deck,{RIBBON,lod?0.f:31.f,4.7f,2.9f,7,2,2.4f,SKYTOWER_STONE});
   coat(0);
   for(int i=0;i<4;i++){
     V a=(foot[2*i]+foot[2*i+1])*.5f,b=a*.83f;
     V n=unit(a);
     for(float s:{-.08f,.08f}){
       V t=v(-n.z,0,n.x)*(s*r);
       m.tube(at(a+t+n*(.031f*r),-14),at(b+t+n*(.031f*r),deck+.24f*r),.051f*r,.047f*r,SKYTOWER_METAL,lod?5:8);
     }
     for(int k=1;k<(lod?5:11);k++){
       float y=deck*k/(lod?5:11);
       V c=mix(a,b,y/deck);
       bar(at(c-v(-n.z,0,n.x)*(.16f*r)+n*(.05f*r),y),at(c+v(-n.z,0,n.x)*(.16f*r)+n*(.05f*r),y),.041f*r,SKYTOWER_STONE);
     }
   }
   parapet(grown(head,.05f*r),deck,5.4f);
   float ring=.53f*r*.83f,size=.243f*r;
   for(int i=0;i<=5;i++){
     float a=2*PI*(i+.25f)/5;
     V c=i==5?rgb(0):v(cosf(a),0,sinf(a)*fmaxf(.86f,q))*ring;
     float foot=i==5?deck+.55f*r:deck+.19f*r,tall=i==5?.54f*r:.61f*r-.06f*r*(i%3),width=i==5?1.13f*size:size;
     coat(0);
     drum(c,foot,tall,width,width,SKYTOWER_METAL,lod?10:16);
     drum(c,foot+tall,.12f*r,width*1.04f,.21f*width,SKYTOWER_METAL,lod?10:16);
     drum(c,foot-.05f*r,.05f*r,.7f*width,width,SKYTOWER_STONE,lod?10:16);
     for(int k=0;k<3;k++){
       float y=foot+tall*(.17f+.33f*k);
       slab(moved(turned(lod?10:16,1.045f*width,1.045f*width),c),y,y+.028f*r,SKYTOWER_STONE);
     }
     for(int k=0;k<4;k++){
       float t=PI*(k+.5f)/2;
       V o=v(cosf(t),0,sinf(t))*(.74f*width);
       bar(at(c+o,deck),at(c+o,foot),.043f*r,SKYTOWER_STONE);
     }
   }
   drum(rgb(0),h-.22f*r,.22f*r,.071f*r,.058f*r,SKYTOWER_STONE);
   mast(rgb(0),h,.51f*r,.036f*r);
   landing(v(0,0,-1),.7f*r*q,snap(h*.71f),.29f*r);
 }
 void mooring(){
   int n=lod?10:18;
   float neck=snap(h-1.37f*r),w=.76f*r;
   Plan foot=turned(n,w,w*fmaxf(.86f,q)),head=scaled(foot,.71f);
   shaft(foot,-14,head,neck,{CURTAIN,lod?0.f:42.f,5.2f,3.4f,6,2,2.2f,SKYTOWER_STONE});
   float level[3]={neck,neck+.45f*r,neck+.85f*r},wide[3]={.97f,.79f,.6f};
   for(int k=0;k<3;k++){
     float y=level[k],s=wide[k]*r,rise=k==2?.29f*r:.45f*r;
     coat(k==1?LOBBY:RIBBON);
     Plan core=turned(n,.53f*r-.06f*r*k,.53f*r-.06f*r*k);
     wall(core,y,core,y+rise,SKYTOWER_FACADE);
     coat(0);
     Plan deck=turned(n,s,s);
     wall(turned(n,.58f*s,.58f*s),y-.21f*r,deck,y-.045f*r,SKYTOWER_METAL);
     slab(deck,y-.045f*r,y+.012f*r,SKYTOWER_STONE);
     for(int i=0;i<n;i+=lod?2:1){
       float a=2*PI*i/n;
       V o=v(cosf(a),0,sinf(a));
       bar(at(o*(.57f*s),y-.24f*r),at(o*(.97f*s),y-.05f*r),.031f*r,SKYTOWER_STONE);
       if(!lod)m.box(at(o*(.96f*s),y+.026f*r),rgb(.019f*r),SKYTOWER_LAMP,yaw);
     }
   }
   coat(0);
   drum(rgb(0),neck+1.14f*r,.23f*r,.44f*r,.17f*r,SKYTOWER_METAL,n);
   mast(rgb(0),h,.73f*r,.047f*r);
   float a=2*PI*d();
   V out=v(cosf(a),0,sinf(a));
   bar(at(out*(.3f*r),neck+1.09f*r),at(out*(1.21f*r),neck+1.01f*r),.053f*r,SKYTOWER_METAL);
   bar(at(rgb(0),h+.21f*r),at(out*(1.07f*r),neck+1.03f*r),.019f*r,SKYTOWER_METAL);
   m.box(at(out*(1.21f*r),neck+1.01f*r),v(.12f*r,.07f*r,.07f*r),SKYTOWER_LAMP,yaw);
 }
 void observatory(){
   int n=lod?12:24;
   float dome=.61f*r,crown=h-dome,arcade=snap(crown-.55f*r);
   Plan foot=turned(n,.87f*r,.87f*r*fmaxf(.88f,q)),head=scaled(foot,.83f);
   shaft(foot,-14,head,arcade,{PIERS,lod?46.f:29.f,5.3f,3.7f,7,2,2.6f,SKYTOWER_STONE});
   parapet(head,arcade,4.6f,.05f*r);
   coat(LOBBY);
   Plan inner=turned(n,.55f*r,.55f*r);
   wall(inner,arcade,inner,crown,SKYTOWER_FACADE);
   coat(0);
   Plan ring=turned(n,.73f*r,.73f*r);
   for(int i=0;i<n;i+=lod?1:2)drum(ring[i]*.955f,arcade,crown-arcade-.08f*r,.036f*r,.031f*r,SKYTOWER_STONE,6);
   slab(ring,crown-.09f*r,crown+.02f*r,SKYTOWER_STONE);
   slab(scaled(ring,.93f),crown+.02f*r,crown+.06f*r,SKYTOWER_METAL);
   int rows=lod?4:7,slit=d.choose(n);
   for(int j=0;j<rows;j++){
     float a=.5f*PI*j/rows,b=.5f*PI*(j+1)/rows;
     auto rim=[&](int i,float t,float s){
       float q=2*PI*i/n;
       return at(v(cosf(q)*cosf(t),0,sinf(q)*cosf(t))*(.64f*r*s),crown+.06f*r+(dome-.06f*r)*s*sinf(t));
     };
     for(int i=0;i<n;i++){
       bool open=i==slit;
       coat(open?LOBBY:0);
       float s=open?.95f:1.f;
       U mat=open?SKYTOWER_FACADE:SKYTOWER_METAL;
       if(j<rows-1)m.quad(rim(i,a,s),rim(i,b,s),rim(i+1,b,s),rim(i+1,a,s),mat);
       else m.tri(rim(i,a,s),at(rgb(0),h),rim(i+1,a,s),mat);
       if(j<rows-1&&(i%3==0||open||i==slit+1))bar(rim(i,a,1),rim(i,b,1),.024f*r,SKYTOWER_STONE);
     }
   }
   float a=2*PI*(slit+.5f)/n;
   V look=v(cosf(a),0,sinf(a));
   coat(0);
   m.tube(at(look*(.21f*r),crown+.31f*r),at(look*(.83f*r),crown+.66f*r),.071f*r,.083f*r,SKYTOWER_METAL,lod?6:10);
   landing(look*-1,.72f*r,snap(h*.76f),.26f*r);
   annex(.8f*r,.47f*r,h*.57f,{PIERS,lod?0.f:29.f,5.3f,3.7f,7,2,2.6f,SKYTOWER_STONE});
 }
 void portal(){
   float w=.93f*r,z=.77f*r*q,gap=.39f*r,c=.05f*r;
   float base=snap(h*(.33f+.07f*d())),head=snap(h-.93f*r),top=h-.21f*r;
   Dress plain{RIBBON,lod?0.f:33.6f,4.4f,2.7f,7,2,2.3f,SKYTOWER_STONE};
   Plan whole=block(w,z,c);
   shaft(whole,-14,whole,base,plain);
   parapet(whole,base,5);
   for(float s:{-1.f,1.f}){
     Plan leg=s>0?bounds(gap,w,-z,z,c):bounds(-w,-gap,-z,z,c);
     shaft(leg,base,leg,head,plain);
     for(float u:{-1.f,1.f}){
       coat(0);
       bar(at(v(s*gap*1.05f,0,u*z*.8f),head-.61f*r),at(v(s*gap*.09f,0,u*z*.8f),head-3),.073f*r,SKYTOWER_METAL);
       rib(at(v(s*(gap+.3f*(w-gap)),0,u*z),base),at(v(s*(gap+.3f*(w-gap)),0,u*z),head),world(v(0,0,u)),.071f*r,.041f*r,SKYTOWER_METAL);
     }
   }
   coat(LOBBY);
   Plan bar0=block(w,z,c);
   coat(0);
   slab(grown(bar0,3.7f),head-4,head+3.4f,SKYTOWER_STONE);
   shaft(bar0,head,bar0,top,{CURTAIN,lod?0.f:25.2f,5.1f,3.4f,9,1,2.4f,SKYTOWER_METAL});
   parapet(bar0,top,6.4f,3.4f);
   coat(LOBBY);
   Plan hall=block(.55f*w,.61f*z,c);
   wall(hall,top,hall,h-.05f*r,SKYTOWER_FACADE);
   coat(0);
   slab(grown(hall,.06f*r),h-.05f*r,h,SKYTOWER_METAL);
   for(float s:{-1.f,1.f})trees(v(s*.79f*w,0,-.8f*z),v(s*.79f*w,0,.8f*z),top+3,lod?14.f:11.f);
   int decks=lod?1:2;
   for(int k=0;k<decks;k++){
     float y=snap(mix(base,head,k?.71f:.36f));
     coat(0);
     Plan deck=block(gap+3,.31f*z);
     slab(deck,y-5,y,SKYTOWER_METAL);
     trees(v(-gap,0,0),v(gap,0,0),y,10);
     for(float u:{-1.f,1.f})for(float s:{-1.f,1.f})
       bar(at(v(s*gap,0,u*.27f*z),y-.27f*r),at(v(0,0,u*.27f*z),y-4),.041f*r,SKYTOWER_STONE);
   }
 }
 void organ(){
   float w=.86f*r,z=.86f*r*q,c=.1f*r;
   float y0=snap(h-2.71f*r),y1=snap(h-1.63f*r),y2=snap(h-.79f*r);
   Dress tight{GRID,25.2f,6.1f,4.3f,8,2,2.6f,SKYTOWER_STONE};
   Plan a=block(w,z,c),b=scaled(a,.79f),e=scaled(a,.57f);
   shaft(a,-14,a,y0,tight);
   ribs(a,y0,a,y0+.047f*r,25.2f,6.1f,4.3f,SKYTOWER_STONE);
   parapet(a,y0,5);
   hoist(v(0,0,-z),v(0,0,-z),v(0,0,-1),h*.17f,y0-.1f*r,.12f*r);
   shaft(b,y0,b,y1,tight);
   ribs(b,y1,b,y1+.055f*r,25.2f,6.1f,4.3f,SKYTOWER_STONE);
   parapet(b,y1,5);
   shaft(e,y1,e,y2,tight);
   parapet(e,y2,4);
   int pipes=lod?5:7;
   for(int i=0;i<pipes;i++){
     float x=2.f*i/(pipes-1)-1,top=mix(h,y2+.17f*r,fabsf(x)*.9f);
     coat(0);
     Plan pipe=moved(block(.5f*w*.57f/pipes*1.3f,.47f*z,.012f*r),v(x*.49f*w,0,0));
     solid(pipe,y2,pipe,top,SKYTOWER_METAL);
     if(i<pipes-1){
       float u=x+1.f/(pipes-1);
       coat(LOBBY);
       Plan slot=moved(block(.5f*w*.57f/pipes,.39f*z),v(u*.49f*w,0,0));
       solid(slot,y2,slot,mix(h,y2+.17f*r,fabsf(u)*.9f)-.16f*r,SKYTOWER_FACADE);
     }
   }
   for(float s:{-1.f,1.f}){
     landing(v(s,0,0),w*.94f,snap(h*(s<0?.63f:.55f)),.21f*r);
     coat(0);
     drum(v(s*.91f*.79f*w,0,0),y0+3,.13f*r,.11f*r,.1f*r,SKYTOWER_METAL);
   }
 }
 void solar(){
   float w=.89f*r,z=.85f*r*q,low=snap(h-.99f*r),c=0;
   float s=1;
   Plan a=block(w,z,c),b=scaled(a,.93f);
   Dress racks{RIBBON,lod?50.4f:33.6f,5.3f,3.1f,6,2,2.5f,SKYTOWER_METAL};
   shaft(a,-14,b,low,racks);
   annex(w,.71f*z,h*.61f,racks);
   hoist(v(0,0,-z),v(0,0,-.93f*z),v(0,0,-1),h*.13f,low-.2f*r,.11f*r);
   w*=.93f;z*=.93f;
   V f0=v(-w,0,-s*z),f1=v(w,0,-s*z),k0=v(-w,0,s*z),k1=v(w,0,s*z);
   coat(RIBBON);
   float rise=h-low;
   m.quad(at(k1,low),at(k1,h),at(k0,h),at(k0,low),SKYTOWER_FACADE);
   m.tri(at(f0,low),at(k0,low),at(k0,h),SKYTOWER_FACADE);
   m.tri(at(f1,low),at(k1,h),at(k1,low),SKYTOWER_FACADE);
   coat(0);
   m.quad(at(f0,low),at(k0,h),at(k1,h),at(f1,low),SKYTOWER_METAL);
   int rows=lod?5:9,cols=lod?2:4;
   for(int i=0;i<rows;i++)for(int j=0;j<cols;j++){
     float t=(i+.5f)/rows,x=mix(-w,w,(j+.5f)/cols);
     V o=at(v(x,0,mix(-s*z,s*z,t)),low+rise*t+.035f*r);
     V along=unit(at(k0,h)-at(f0,low)),normal=unit(cross(along,east));
     if(normal.y<0)normal=-normal;
     V tilt=unit(along*.94f-normal*.17f);
     m.seed=pack({0,6,U(d.choose(4096))});
     m.panel(o+normal*(.02f*r),east*(.43f*2*w/cols),tilt*(.39f*rise*1.7f/rows),SKYTOWER_METAL);
     coat(0);
     bar(o-east*(.43f*2*w/cols),o+east*(.43f*2*w/cols),.019f*r,SKYTOWER_METAL);
   }
   for(float x:{-1.f,1.f}){
     bar(at(v(x*w,0,-s*z),low),at(v(x*w,0,s*z),h),.059f*r,SKYTOWER_STONE);
     rib(at(v(x*.99f*w,0,s*z),low-.3f*r),at(v(x*.99f*w,0,s*z),h+.11f*r),world(v(0,0,s)),.073f*r,.05f*r,SKYTOWER_STONE);
   }
   bar(at(k0,h),at(k1,h),.071f*r,SKYTOWER_STONE);
   parapet(bounds(-w,w,-z-.09f*r,-z+.05f*r),low,5);
   trees(v(-.9f*w,0,-z-.03f*r),v(.9f*w,0,-z-.03f*r),low+3,9);
   mast(v(.77f*w,0,s*.9f*z),h,.67f*r,.031f*r);
   mast(v(.53f*w,0,s*.9f*z),h,.37f*r,.025f*r);
 }
 void signal(){
   int n=lod?9:18;
   float w=.69f*r,neck=snap(h-1.49f*r);
   Plan foot=turned(n,w,w*fmaxf(.86f,q)),head=scaled(foot,.69f);
   shaft(foot,-14,head,neck,{RIBBON,0,0,0,6,2,2.2f,SKYTOWER_METAL});
   coat(PLANT);
   solid(head,neck,scaled(head,.66f),neck+.2f*r,SKYTOWER_FACADE);
   float phase=2*PI*d()/3;
   for(int j=0;j<3;j++){
     float a=phase+2*PI*j/3;
     V o=v(cosf(a),0,sinf(a)*fmaxf(.86f,q)),t=v(-o.z,0,o.x);
     coat(0);
     auto fin=[&](float in0,float out0,float y0,float in1,float out1,float y1,float half){
       V e=t*half;
       V c0=o*in0,d0=o*out0,c1=o*in1,d1=o*out1;
       m.quad(at(d0+e,y0),at(d1+e,y1),at(d1-e,y1),at(d0-e,y0),SKYTOWER_STONE);
       m.quad(at(c0+e,y0),at(c1+e,y1),at(d1+e,y1),at(d0+e,y0),SKYTOWER_STONE);
       m.quad(at(d0-e,y0),at(d1-e,y1),at(c1-e,y1),at(c0-e,y0),SKYTOWER_STONE);
       m.quad(at(c1+e,y1),at(c1-e,y1),at(d1-e,y1),at(d1+e,y1),SKYTOWER_STONE);
     };
     fin(.5f*r,1.01f*r,-14,.4f*r,.71f*r,neck,.067f*r);
     fin(.4f*r,.71f*r,neck,.07f*r,.17f*r,h-.11f*r,.049f*r);
     for(int k=1;k<(lod?4:8);k++){
       float y=snap(neck*k/(lod?4.f:8.f)),s=mix(1.02f,.72f,y/neck)*r;
       coat(LOBBY);
       bar(at(o*s,y-19),at(o*s,y+19),.031f*r,SKYTOWER_FACADE);
     }
   }
   coat(0);
   for(int k=0;k<3;k++){
     float y=neck+(.43f+.33f*k)*r,s=(.45f-.093f*k)*r;
     Plan hoop=turned(lod?10:18,s,s);
     wall(hoop,y,hoop,y+.052f*r,SKYTOWER_METAL);
     Plan inside=scaled(hoop,.87f);
     for(size_t i=0;i<hoop.size();i++){
       size_t j=(i+1)%hoop.size();
       m.quad(at(hoop[i],y+.052f*r),at(inside[i],y+.052f*r),at(inside[j],y+.052f*r),at(hoop[j],y+.052f*r),SKYTOWER_METAL);
       m.quad(at(inside[i],y),at(hoop[i],y),at(hoop[j],y),at(inside[j],y),SKYTOWER_METAL);
     }
     wall(Plan(inside.rbegin(),inside.rend()),y,Plan(inside.rbegin(),inside.rend()),y+.052f*r,SKYTOWER_METAL);
   }
   coat(LOBBY);
   drum(rgb(0),neck+.2f*r,.33f*r,.29f*r,.25f*r,SKYTOWER_FACADE);
   coat(0);
   drum(rgb(0),neck+.53f*r,h-neck-.53f*r,.13f*r,.06f*r,SKYTOWER_METAL);
   mast(rgb(0),h,1.03f*r,.049f*r);
 }
 void crystal(){
   float w=.86f*r,neck=snap(h-1.23f*r);
   Plan foot=turned(8,w,w*q,PI/8),head=scaled(foot,.86f);
   shaft(foot,-14,head,neck,{PIERS,lod?42.f:28.f,4.8f,3.3f,6,2,2.5f,SKYTOWER_METAL});
   parapet(head,neck,6,3.1f);
   Plan low=scaled(head,.86f),mid=turned(8,.71f*w,.71f*w*q,0);
   float y1=neck+.37f*r,y2=neck+.81f*r;
   V tip0=v(.19f*r,0,0),tip1=v(-.13f*r,0,0);
   m.seed=.77f;
   wall(low,neck,low,y1,CUPOLA_GLASS);
   for(int i=0;i<8;i++){
     V a=low[i],b=low[(i+1)%8],c=mid[(i+1)%8]*.93f,e=mid[(i+2)%8]*.93f;
     m.seed=.5f+.5f*d();
     m.tri(at(b,y1),at(a,y1),at(c,y2),CUPOLA_GLASS);
     m.seed=.3f+.5f*d();
     m.tri(at(b,y1),at(c,y2),at(e,y2),CUPOLA_GLASS);
     V tip=c.x+e.x>0?tip0:tip1;
     float peak=c.x+e.x>0?h:h-.17f*r;
     m.seed=.4f+.6f*d();
     m.tri(at(e,y2),at(c,y2),at(tip,peak),CUPOLA_GLASS);
     coat(0);
     float t=.027f*r;
     bar(at(a,neck),at(a,y1),t,SKYTOWER_METAL);
     bar(at(a,y1),at(b,y1),t,SKYTOWER_METAL);
     bar(at(a,y1),at(c,y2),t,SKYTOWER_METAL);
     bar(at(b,y1),at(c,y2),t,SKYTOWER_METAL);
     bar(at(c,y2),at(e,y2),t,SKYTOWER_METAL);
     bar(at(c,y2),at(tip,peak),t,SKYTOWER_METAL);
   }
   m.seed=.6f;
   m.tri(at(mid[2]*.93f,y2),at(tip0,h),at(tip1,h-.17f*r),CUPOLA_GLASS);
   m.tri(at(mid[6]*.93f,y2),at(tip1,h-.17f*r),at(tip0,h),CUPOLA_GLASS);
   coat(0);
   bar(at(tip0,h),at(tip1,h-.17f*r),.031f*r,SKYTOWER_METAL);
   landing(v(0,0,-1),.8f*r*q,snap(h*.66f),.27f*r);
   annex(.8f*r,.44f*r*q,h*.64f,{PIERS,lod?0.f:28.f,4.8f,3.3f,6,2,2.5f,SKYTOWER_METAL});
 }
 void build(int type){
   switch(type){
   case LATTICE:lattice();break;
   case GARDENS:gardens();break;
   case BUNDLE:bundle();break;
   case SAIL:sail();break;
   case BELFRY:belfry();break;
   case WATERWORKS:waterworks();break;
   case MOORING:mooring();break;
   case OBSERVATORY:observatory();break;
   case PORTAL:portal();break;
   case ORGAN:organ();break;
   case SOLAR:solar();break;
   case MAST:signal();break;
   default:crystal();
   }
 }
};
struct Address{int k,j;bool known;};
constexpr U inverse(U a){U x=a;for(int i=0;i<5;i++)x*=2-a*x;return x;}
inline Address address(Dice building){
 U x=building.s-4;
 x^=x>>16;x*=inverse(0x846ca68bu);
 x^=x>>15^x>>30;x*=inverse(0x7feb352du);
 x^=x>>16;
 int k=int(x)/281-53,j=int(x)%281-53;
 return {k,j,x<281u*107&&abs(k)<20&&abs(j)<20&&k};
}
struct Pick{int k,j,type;U palette;};
constexpr Pick chosen[]={
 {2,0,KEPT,0},{2,2,LATTICE,4},{1,2,BELFRY,1},{2,-2,GARDENS,1},{4,2,CRYSTAL,6},
 {10,7,MAST,6},{11,9,PORTAL,0},{11,10,BUNDLE,2},{12,10,ORGAN,7},{10,10,OBSERVATORY,3},{9,12,MOORING,0},
 {-3,6,SAIL,3},{-2,4,WATERWORKS,6},{-2,2,OBSERVATORY,4},{-17,15,MAST,3},{-16,12,CRYSTAL,3},{-10,6,GARDENS,7},{-12,7,ORGAN,2},
 {-2,6,HALLS,0},{-1,2,HALLS,0},{-8,1,TERRACED,0},{-6,9,STEPS,0},{-4,4,TERRACED,0},{-3,0,SUSPENDED,0},{3,1,SUSPENDED,0},{4,-1,TERRACED,0},{5,1,TERRACED,0},{3,-5,SUSPENDED,0},{4,-6,HALLS,0},{6,-3,HALLS,0},{7,-2,SUSPENDED,0},
};
struct Town{
 static constexpr int reach=19,side=2*reach+1;
 Pick lots[side][side];
 Pick& lot(int k,int j){return lots[k+reach][j+reach];}
 U around(int k,int j,int wide){
   U used=0;
   for(int a=-wide;a<=wide;a++)for(int b=-wide;b<=wide;b++){
     if(abs(k+a)>reach||abs(j+b)>reach)continue;
     int type=lot(k+a,j+b).type;
     if(type>=0)used|=1u<<type;
   }
   return used;
 }
 Town(){
   for(int k=-reach;k<=reach;k++)for(int j=-reach;j<=reach;j++)lot(k,j)={k,j,-1,0};
   for(const Pick& q:chosen)lot(q.k,q.j)=q;
   for(int k=-reach;k<=reach;k++)for(int j=-reach;j<=reach;j++){
     if(lot(k,j).type>=0)continue;
     Dice d{hash32(U((k+reach)*97+j+reach)+5077)};
     U used=around(k,j,2);
     if((used&((1u<<types)-1))==(1u<<types)-1)used=around(k,j,1);
     int type=d.choose(types);
     while(used>>type&1)type=(type+1)%types;
     lot(k,j)={k,j,type,U(d.choose(palettes))};
   }
 }
};
inline Pick assigned(Address a){
 static Town town;
 return a.known?town.lot(a.k,a.j):Pick{0,0,KEPT,0};
}
inline void build(Mesh& m,V p,float r,float h,float yaw,float ratio,Dice d,int lod,Pick plan){
 V east=v(cosf(yaw),0,-sinf(yaw)),south=cross(east,Y);
 float reach=r*(fabsf(east.x)+ratio*fabsf(south.x))+9;
 r*=fminf(1.f,(fabsf(p.x)-184)/reach);
 float saved=m.seed;
 Mason{m,p,r,ratio,h,yaw,lod,d,plan.palette,east,south}.build(plan.type);
 m.seed=saved;
}
struct Link{int k0,j0,k1,j1;float y;};
constexpr Link links[]={
 {1,2,2,2,1915},{2,-1,2,0,2540},{-2,2,-1,2,1625},{-2,7,-2,8,1760},{2,5,3,5,1710},{2,6,2,7,1530},{-4,12,-3,12,1540},{10,10,10,11,1560},
};
inline void bridge(Mesh& m,V a,V b,float y,U palette){
 V f=unit(v(b.x-a.x,0,b.z-a.z)),t=v(-f.z,0,f.x);
 float length=hypotf(b.x-a.x,b.z-a.z);
 Mason hand{m,v(a.x,0,a.z),length,1,y,0,0,Dice{hash32(U(int(y))+U(int(length)))},palette,f,t};
 y=roundf(y/group)*group;
 float w=9.5f,tall=16.8f,module=length/roundf(length/21);
 hand.coat(LOBBY);
 hand.wall(bounds(0,length,-w,w),y+2,bounds(0,length,-w,w),y+tall,SKYTOWER_FACADE);
 hand.coat(0);
 hand.slab(bounds(0,length,-w-1.7f,w+1.7f),y-2.7f,y+2.1f,SKYTOWER_METAL);
 hand.slab(bounds(0,length,-w-1.7f,w+1.7f),y+tall,y+tall+3.1f,SKYTOWER_METAL);
 for(float x=0;x<length-1;x+=module)for(float s:{-1.f,1.f}){
   float z=s*(w+1.1f);
   hand.bar(hand.at(x,y,z),hand.at(x+.5f*module,y+tall,z),2.3f,SKYTOWER_STONE);
   hand.bar(hand.at(x+.5f*module,y+tall,z),hand.at(x+module,y,z),2.3f,SKYTOWER_STONE);
 }
 for(float s:{-1.f,1.f}){
   int n=10;
   auto sag=[&](int i){float u=2.f*i/n-1;return hand.at(length*i/n,y-7-.21f*length*u*u,s*w*.8f);};
   for(int i=0;i<n;i++){
     hand.bar(sag(i),sag(i+1),4.3f,SKYTOWER_STONE);
     V top=sag(i+1);top.y=y-1;
     if(i<n-1)hand.bar(sag(i+1),top,2.1f,SKYTOWER_STONE);
   }
 }
 hand.hedge(v(.12f*length,0,0),v(.88f*length,0,0),y+tall+3,8);
}
template<class Lots> inline void bridges(Mesh& m,Lots lots){
 constexpr int count=sizeof(links)/sizeof(links[0]);
 V ends[count][2];
 int found=0;
 lots([&](int k,int j,V base,auto&&...){
   for(int i=0;i<count;i++){
     if(links[i].k0==k&&links[i].j0==j){ends[i][0]=base;found++;}
     if(links[i].k1==k&&links[i].j1==j){ends[i][1]=base;found++;}
   }
 });
 if(found!=2*count)throw std::runtime_error("A sky bridge lost one of its towers");
 float saved=m.seed;
 for(int i=0;i<count;i++)bridge(m,ends[i][0],ends[i][1],links[i].y,U(3*i+1)%palettes);
 m.seed=saved;
}
}
