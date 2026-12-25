#pragma once
#include "depths_rooms.h"

namespace depths {
inline float grain(float x,float y,U key){
 float a=floorf(x),b=floorf(y),u=x-a,w=y-b;
 u=u*u*(3-2*u);w=w*w*(3-2*w);
 auto at=[&](float i,float j){return rnd(U(int(a+i)+4096)*2246822519u+U(int(b+j)+4096)*3266489917u+key*668265263u);};
 return mix(mix(at(0,0),at(1,0),u),mix(at(0,1),at(1,1),u),w);
}
enum Skin{PLASTERED,PRECAST,BRICKWORK,STEELWORK};
enum Street{SHOPS,GRILLES,ASHLAR,ROLLERS,WORKSHOP};
enum Extra{NO_EXTRA=0,STAIRS=1,ORIEL=2,CAGES=4,BALCONIES=8,BIG_PIPES=16,BLADE=32,JOISTS=64,STACKS=128,CALM=256};
struct Plan{int skin,street,extras;float bay,tone;};
struct Tenant{Address at;Lodging room;};

struct Lodgers{const Tenant* list;int count;};

struct Mason : Kit{
 struct Edge{float out,up;};
 struct Wound{float x,y,rx,ry;};
 std::vector<Window>& windows;
 std::vector<Roof>& roofs;
 int care=2;
 bool roofless=false,calm=false;
 float tone=.5f;
 static constexpr float wall=.36f,coat=.045f;

 Mason(Mesh& mesh,U key,std::vector<Window>& w,std::vector<Roof>& r):Kit{mesh,Dice{key}},windows(w),roofs(r){}
 bool chance(float p){return d()<p;}
 void pale(){tint(.68f,1);}
 void paint(){m.seed=(d.choose(5)+tone+some(-.02f,.02f))/5.3f;}

 void fibre(size_t first,V run){
   constexpr float shaderCallsFlat=.62f;
   for(size_t i=first;i<m.faces.size();i++){
     Face& face=m.faces[i];
     if(face.mat!=DEEP_TIMBER)continue;
     V n=face.normal,level=fabsf(n.y)>shaderCallsFlat?unit(X-n*n.x):unit(v(n.z,0,-n.x));
     if(fabsf(dot(run,cross(n,level)))>fabsf(dot(run,level)))face.seed+=1;
   }
 }
 static V longest(const Frame& f,V size){return size.y>fmaxf(size.x,size.z)?f.y:size.x>size.z?f.x:f.z;}
 void block(const Frame& f,V c,V size,U mat){
   size_t first=m.faces.size();
   V o=f.at(c.x,c.y,c.z),x=f.x*(size.x*.5f),y=f.y*(size.y*.5f),z=f.z*(size.z*.5f);
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);m.panel(o-y,x,z,mat);m.panel(o+z,x,y,mat);
   fibre(first,longest(f,size));
 }
 void whole(const Frame& f,V c,V size,U mat){size_t first=m.faces.size();Kit::block(f,c,size,mat);fibre(first,longest(f,size));}
 void lath(const Frame& f,V c,V size,U mat){
   size_t first=m.faces.size();
   V o=f.at(c.x,c.y,c.z),x=f.x*(size.x*.5f),y=f.y*(size.y*.5f),z=f.z*(size.z*.5f);
   m.panel(o+z,x,y,mat);
   if(size.y>size.x){m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);}
   else{m.panel(o+y,z,x,mat);m.panel(o-y,x,z,mat);}
   fibre(first,longest(f,size));
 }
 void pipe(V a,V b,float r,U mat,int n=8,float end=-1){
   if(end<0)end=r;
   size_t first=m.faces.size();
   V u=unit(b-a),x=unit(cross(u,fabsf(u.y)<.98f?Y:X)),y=cross(u,x),last=x;
   for(int k=1;k<=n;k++){
     float t=k*(2*PI/n);
     V next=k==n?x:x*cosf(t)+y*sinf(t);
     m.quad(a+last*r,a+next*r,b+next*end,b+last*end,mat);
     last=next;
   }
   fibre(first,u);
 }
 void bar(V a,V b,float w,U mat){pipe(a,b,w*(w<.05f?.6f:.7f),mat,w<.05f?3:4);}
 void collar(V a,V u,float r,float grow,U mat,int n){
   if(!care)return;
   float big=r*1.18f+grow;
   pipe(a-u*.07f,a-u*.045f,r,mat,n,big);pipe(a-u*.045f,a+u*.045f,big,mat,n);pipe(a+u*.045f,a+u*.07f,big,mat,n,r);
 }
 void trunk(V a,V b,float r,U mat,float pitch,int n){
   float length=len(b-a);
   V u=(b-a)/length;
   pipe(a,b,r,mat,n);
   int count=std::max(1,int(length/pitch));
   for(int i=0;i<=count;i++)collar(a+u*(length*(i+.5f)/(count+1)),u,r,.02f,mat,n);
 }
 void wire(V a,V b,float sag,float r=.016f,int n=12){
   V last=a;
   for(int i=1;i<=n;i++){float t=float(i)/n;V p=mix(a,b,t)-Y*(4*sag*t*(1-t));pipe(last,p,r,DEEP_CABLE,3);last=p;}
 }
 void dangle(V a,float length,float sway,float r=.014f){
   V last=a;
   float turn=some(0,2*PI);
   constexpr int n=5;
   for(int i=1;i<=n;i++){
     float t=float(i)/n;
     V p=a+v(cosf(turn)*sway*t*t,-length*t,sinf(turn)*sway*t*t+.05f*sinf(5*t+turn));
     pipe(last,p,r,DEEP_CABLE,3);last=p;
   }
 }
 void rebar(V a,V along,float length){
   V b=a+along*(length*some(.4f,1))+Y*some(-.3f,.1f),c=b+along*some(.05f,.35f)-Y*some(.1f,.7f);
   pipe(a,b,.018f,DEEP_IRON,3);pipe(b,c,.018f,DEEP_IRON,3);
 }
 void sheet(const Frame& f,float w,float h,U mat,float pitch){
   int n=std::max(3,int(w/pitch));
   float curl=some(-.05f,.05f);
   auto p=[&](int i,float y){float u=float(i)/n-.5f;return f.at(u*w,y*h,(i%2?.022f:-.022f)+curl*(4*u*u)*(y<0?1.f:.4f));};
   for(int i=0;i<n;i++)m.quad(p(i,-.5f),p(i+1,-.5f),p(i+1,.5f),p(i,.5f),mat);
 }

 void strip(const Frame& f,float x0,float x1,std::initializer_list<Edge> profile,U mat){
   const Edge* p=profile.begin();
   int n=int(profile.size());
   for(int i=0;i+1<n;i++)m.quad(f.at(x0,p[i].up,p[i].out),f.at(x1,p[i].up,p[i].out),f.at(x1,p[i+1].up,p[i+1].out),f.at(x0,p[i+1].up,p[i+1].out),mat);
   for(float x:{x0,x1})for(int i=1;i+1<n;i++)m.tri(f.at(x,p[0].up,p[0].out),f.at(x,p[i].up,p[i].out),f.at(x,p[i+1].up,p[i+1].out),mat);
 }
 void course(const Frame& f,float w,std::initializer_list<Edge> profile,U mat,float lost=.07f){
   float x=-.5f*w;
   while(x<.5f*w-.02f){
     float span=fminf(some(.9f,2.1f),.5f*w-x);
     if(.5f*w-x-span<.35f)span=.5f*w-x;
     pale();
     if(chance(lost)){
       for(int k=0;k<3;k++){tint();block(f.moved(x+some(.1f,.9f)*span,some(-.04f,.06f),.03f).tilted(Z,some(-.4f,.4f)),rgb(0),v(some(.12f,.3f),some(.06f,.12f),some(.08f,.2f)),DEEP_BRICK);}
       if(care>1)for(int k=0;k<2;k++)rebar(f.at(x+some(.1f,.9f)*span,0,.04f),f.z,some(.2f,.5f));
     }else strip(f.moved(0,some(-.012f,.012f),some(-.014f,.014f)),x+.006f,x+span-.006f,profile,mat);
     x+=span;
   }
 }
 template<class Field> void plate(const Frame& f,float w,float h,float cell,float thick,U mat,Field solid,bool both=false){
   int nx=std::max(1,int(w/cell+.5f)),ny=std::max(1,int(h/cell+.5f));
   auto grid=[&](int i,int j){return v((float(i)/nx-.5f)*w,float(j)/ny*h,0);};
   std::vector<float> s(size_t(nx+1)*(ny+1));
   for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){V p=grid(i,j);s[size_t(j)*(nx+1)+i]=solid(p.x,p.y);}
   auto face=[&](V a,V b,V c){
     m.tri(f.at(a.x,a.y,thick),f.at(b.x,b.y,thick),f.at(c.x,c.y,thick),mat);
     if(both)m.tri(f.at(c.x,c.y,0),f.at(b.x,b.y,0),f.at(a.x,a.y,0),mat);
   };
   for(int j=0;j<ny;j++){
     int start=-1;
     auto flush=[&](int end){
       if(start<0)return;
       V a=grid(start,j),b=grid(end,j),c=grid(end,j+1),e=grid(start,j+1);
       face(a,b,c);face(c,e,a);start=-1;
     };
     for(int i=0;i<nx;i++){
       float k[5]={s[size_t(j)*(nx+1)+i],s[size_t(j)*(nx+1)+i+1],s[size_t(j+1)*(nx+1)+i+1],s[size_t(j+1)*(nx+1)+i],0};
       k[4]=k[0];
       int full=0;
       for(int e=0;e<4;e++)full+=k[e]>0;
       if(full==4){if(start<0)start=i;continue;}
       flush(i);
       if(!full)continue;
       V corner[5]={grid(i,j),grid(i+1,j),grid(i+1,j+1),grid(i,j+1),grid(i,j)},ring[8],cut[4];
       int n=0,c=0;
       for(int e=0;e<4;e++){
         if(k[e]>0)ring[n++]=corner[e];
         if((k[e]>0)!=(k[e+1]>0)){V q=mix(corner[e],corner[e+1],k[e]/(k[e]-k[e+1]));ring[n++]=q;cut[c++]=q;}
       }
       for(int e=1;e+1<n;e++)face(ring[0],ring[e],ring[e+1]);
       for(int e=0;e+1<c;e+=2)m.quad(f.at(cut[e].x,cut[e].y,0),f.at(cut[e+1].x,cut[e+1].y,0),f.at(cut[e+1].x,cut[e+1].y,thick),f.at(cut[e].x,cut[e].y,thick),mat);
     }
     flush(nx);
   }
 }
 Frame hinged(const Frame& f,float x,float z,int s,float span,float a)const{
   V along=f.x*(-s*cosf(a))+f.z*sinf(a);
   return {f.at(x,0,z)+along*(.5f*span),along,f.y,cross(along,f.y)};
 }
 void bolt(const Frame& f,float x,float y,float z,float size=.035f){
   if(care<2)return;
   float a=.6f*size;
   V tip=f.at(x,y,z+.02f),ring[4]={f.at(x-a,y-a,z-.01f),f.at(x+a,y-a,z-.01f),f.at(x+a,y+a,z-.01f),f.at(x-a,y+a,z-.01f)};
   for(int k=0;k<4;k++)m.tri(ring[k],ring[(k+1)%4],tip,DEEP_IRON);
 }

 void pane(const Frame& f,float x0,float x1,float y0,float y1){
   float state=d();
   tint(.1f,.9f);
   V ring[5]={f.at(x0,y0,0),f.at(x1,y0,0),f.at(x1,y1,0),f.at(x0,y1,0),f.at(x0,y0,0)};
   if(state<.34f)m.quad(ring[0],ring[1],ring[2],ring[3],DEEP_GLASS);
   else if(state<.62f){
     V hole=f.at(mix(x0,x1,some(.25f,.75f)),mix(y0,y1,some(.35f,.8f)),0);
     for(int k=0;k<4;k++)if(chance(.7f))m.tri(ring[k],ring[k+1],mix((ring[k]+ring[k+1])*.5f,hole,some(.3f,.95f)),DEEP_GLASS);
   }else if(state<.7f)block(f,v(.5f*(x0+x1),.5f*(y0+y1),.012f),v(x1-x0+.03f,(y1-y0)*some(.7f,1.05f),.016f),chance(.5f)?DEEP_TIMBER:DEEP_PLATE);
 }
 void leaf(const Frame& f,float w,float h,int across,int down,U mat=DEEP_TIMBER,float stile=.06f){
   for(int s:{-1,1}){
     lath(f,v(s*.5f*(w-stile),.5f*h,0),v(stile,h,.05f),mat);
     lath(f,v(0,s>0?h-.5f*stile:.65f*stile,0),v(w-2*stile,s>0?stile:1.3f*stile,.046f),mat);
   }
   for(int i=1;i<across;i++)lath(f,v((float(i)/across-.5f)*w,.5f*h,0),v(.026f,h-2*stile,.034f),mat);
   for(int j=1;j<down;j++)lath(f,v(0,h*j/down,0),v(w-2*stile,.026f,.03f),mat);
   for(int i=0;i<across;i++)for(int j=0;j<down;j++)pane(f,(float(i)/across-.5f)*w,(float(i+1)/across-.5f)*w,h*j/down,h*(j+1)/down);
 }
 void casing(const Frame& f,float w,float h,U mat,float proud,bool heavy){
   if(heavy)pale();else tint(.4f,1);
   float board=heavy?.17f:.11f;
   for(int s:{-1,1})lath(f,v(s*.5f*(w+board),.5f*h,.5f*proud-.03f),v(board,h,proud+.06f),mat);
   strip(f,-.5f*w-board-.07f,.5f*w+board+.07f,{{-.05f,0},{.1f+proud,-.012f},{.11f+proud,-.06f},{.07f+proud,-.075f},{.04f,-.11f},{-.05f,-.11f}},heavy?DEEP_STONE:mat);
   if(heavy){
     strip(f.moved(0,h,0),-.5f*w-board-.05f,.5f*w+board+.05f,{{-.05f,0},{proud+.02f,0},{proud+.03f,.17f},{proud+.1f,.2f},{proud+.12f,.26f},{-.05f,.3f}},DEEP_STONE);
     for(int s:{-1,1})block(f,v(s*(.5f*w+.4f*board),-.19f,.05f),v(.11f,.18f,.1f+proud),DEEP_STONE);
   }else block(f,v(0,h+.06f,.5f*proud-.02f),v(w+2*board+.06f,.12f,proud+.08f),mat);
 }
 void fanArch(const Frame& f,float w,float h){
   constexpr int stones=9;
   for(int i=0;i<stones;i++){
     float u=(i+.5f)/stones-.5f;
     tint();
     if(chance(.05f))continue;
     block(f.moved(u*(w+.16f),h+.13f,.02f).tilted(Z,-.62f*u),rgb(0),v((w+.16f)/stones-.014f,i==stones/2?.36f:.28f,.13f),i==stones/2?DEEP_STONE:DEEP_BRICK);
   }
 }
 void sash(const Frame& f,float w,float h,bool working){
   tint();
   for(int s:{-1,1})lath(f,v(s*(.5f*w-.03f),.5f*h,-.2f),v(.06f,h,.09f),DEEP_TIMBER);
   for(float y:{.03f,h-.03f})lath(f,v(0,y,-.2f),v(w,.06f,.09f),DEEP_TIMBER);
   bool light=h>1.5f;
   float top=light?.74f*h:h-.06f,own=.5f*w-.07f;
   if(light){lath(f,v(0,top+.03f,-.2f),v(w,.07f,.1f),DEEP_TIMBER);leaf(f.moved(0,top+.06f,-.2f),w-.12f,h-top-.12f,care>0?4:2,1);}
   for(int s:{-1,1}){
     float pick=d();
     if(pick<.13f&&!working)continue;
     float a=pick<.42f?some(.3f,1.7f):working&&pick<.6f?some(.1f,.35f):0;
     Frame g=hinged(f.moved(0,.06f,0),s*(.5f*w-.065f),a>0?-.15f:-.2f,s,own,a);
     if(pick<.2f)g=g.tilted(Z,some(-.09f,.09f));
     tint();
     leaf(g,own-.01f,top-.07f,care>1?2:1,care>1?3:2);
   }
 }
 void louvre(const Frame& f,float w,float h){
   U mat=chance(.55f)?DEEP_TIMBER:DEEP_PLATE;
   tint();
   for(int s:{-1,1})whole(f,v(s*(.5f*w-.03f),.5f*h,0),v(.06f,h,.042f),mat);
   for(float y:{.05f,.5f*h,h-.04f})whole(f,v(0,y,0),v(w-.1f,.09f,.036f),mat);
   if(!care){whole(f,v(0,.5f*h,-.004f),v(w-.1f,h-.1f,.014f),mat);return;}
   float pitch=care>1?.082f:.15f,wild=some(0,.35f);
   int n=int((h-.2f)/pitch);
   for(int i=0;i<n;i++){
     float y=.12f+pitch*(i+.5f);
     if(fabsf(y-.5f*h)<.07f||chance(wild*.55f))continue;
     bool loose=chance(wild*.4f);
     tint();
     Frame g=f.moved(0,y,0).tilted(X,-.62f).tilted(Z,loose?some(-.2f,.2f):0);
     m.panel(g.o,g.x*(.5f*w-.055f),g.y*(.56f*pitch),mat);
   }
 }
 void shutters(const Frame& f,float w,float h,bool open){
   for(int s:{-1,1}){
     float pick=d(),span=.5f*w;
     if(pick<.16f){for(float y:{.2f*h,.8f*h})block(f,v(s*(.5f*w+.02f),y,.08f),v(.1f,.05f,.05f),DEEP_IRON);continue;}
     float a=open||pick<.56f?some(1.9f,2.75f):pick<.8f?some(.35f,1.5f):some(0,.1f);
     Frame g=hinged(f,s*(.5f*w+.015f),.09f,s,span,a);
     if(pick>.9f)g=g.moved(0,-.1f,.02f).tilted(Z,s*some(.09f,.2f));
     louvre(g,span-.02f,h);
     for(float y:{.16f*h,.84f*h})block(f,v(s*(.5f*w+.03f),y,.07f),v(.12f,.045f,.05f),DEEP_IRON);
   }
 }
 void planks(const Frame& f,float w,float h,int count,float z=.1f){
   for(int i=0;i<count;i++){
     float y=h*(i+some(.25f,.75f))/count,tall=some(.13f,.23f),wide=w+some(.16f,.5f);
     tint();
     Frame g=f.moved(some(-.08f,.08f),y,z+.034f*(i%2)).tilted(Z,some(-.2f,.2f)+(chance(.2f)?some(-.4f,.4f):0));
     if(chance(.18f)){
       float cut=some(.45f,.7f)*wide;
       block(g,v(.5f*(cut-wide),0,0),v(cut,tall,.032f),DEEP_TIMBER);
       m.tri(g.at(cut-.5f*wide,-.5f*tall,.012f),g.at(cut-.5f*wide+.14f,-.2f*tall,.012f),g.at(cut-.5f*wide,.1f*tall,.012f),DEEP_TIMBER);
     }else block(g,rgb(0),v(wide,tall,.032f),DEEP_TIMBER);
     for(int s:{-1,1})for(int k:{-1,1})bolt(g,s*(.5f*wide-.07f),k*.25f*tall,.02f,.022f);
   }
 }
 void grille(const Frame& f,float w,float h,float out){
   float gap=care>1?.125f:.2f;
   int n=std::max(3,int(w/gap));
   for(int i=0;i<=n;i++){
     if(chance(.07f))continue;
     float x=(float(i)/n-.5f)*w;
     bool bent=chance(.12f);
     tint(0,.6f);
     if(bent){V mid=f.at(x+some(-.09f,.09f),h*some(.35f,.65f),out+some(-.03f,.12f));bar(f.at(x,0,out),mid,.026f,DEEP_IRON);bar(mid,f.at(x,h,out),.026f,DEEP_IRON);}
     else bar(f.at(x,-.04f,out),f.at(x,h+.05f,out),.026f,DEEP_IRON);
   }
   for(float y:{.12f*h,.5f*h,.88f*h}){
     tint(0,.6f);
     lath(f,v(0,y,out),v(w+.1f,.045f,.018f),DEEP_IRON);
     for(int s:{-1,1})lath(f,v(s*(.5f*w+.05f),y,.5f*out),v(.05f,.05f,out+.04f),DEEP_IRON);
   }
 }
 void bricked(const Frame& f,float w,float h){
   block(f,v(0,.5f*h,-.5f),v(w+.2f,h+.2f,.04f),DEEP_SHADE);
   if(!care||calm){block(f,v(0,.5f*h,-.17f),v(w,h,.12f),DEEP_BRICK);return;}
   constexpr float tall=.2f,wide=.42f;
   int rows=int(h/tall+.5f);
   float gone=chance(.45f)?some(.2f,.8f):-9;
   for(int j=0;j<rows;j++){
     float x=-.5f*w-(j%2)*.5f*wide;
     while(x<.5f*w-.02f){
       float lo=fmaxf(x,-.5f*w),hi=fminf(x+wide,.5f*w);
       x+=wide;
       if(hi-lo<.06f)continue;
       float y=(j+.5f)*h/rows;
       if(hypotf((lo+hi)*.5f/w-gone+.5f,1.4f*(y/h-.72f))<.2f)continue;
       tint();
       block(f,v(.5f*(lo+hi),y,-.17f+some(-.03f,.02f)),v(hi-lo-.016f,h/rows-.016f,.16f),j%5?DEEP_BRICK:DEEP_STONE);
     }
   }
 }
 void roller(const Frame& f,float w,float h,float drop,float slope){
   tint();
   strip(f.moved(0,h,0),-.5f*w-.1f,.5f*w+.1f,{{-.05f,-.04f},{.2f,-.04f},{.3f,.04f},{.3f,.22f},{.22f,.3f},{-.05f,.3f}},DEEP_PLATE);
   for(int s:{-1,1}){
     block(f,v(s*(.5f*w+.05f),.5f*h,.02f),v(.03f,h,.12f),DEEP_IRON);
     for(float z:{-.035f,.075f})block(f,v(s*(.5f*w+.015f),.5f*h,z),v(.07f,h,.014f),DEEP_IRON);
   }
   int slats=std::max(3,int(drop*h/(care>1?.085f:.17f))),columns=care>1?8:4;
   float phase=some(0,6),belly=some(.02f,.3f)*(1.2f-drop);
   auto at=[&](float u,float t,float proud){
     float low=t*t*t,y=h-drop*h*t*(1+slope*u);
     return f.at(u*w*(1-.03f*low)+slope*.3f*low,y,.02f+proud+low*(belly*(1+.6f*sinf(5*u+phase))+.05f*sinf(9*t+phase)));
   };
   for(int j=0;j<slats;j++){
     tint(.3f,.7f);
     float a=float(j)/slats,b=float(j+1)/slats,c=.5f*(a+b);
     if(j>.6f*slats&&chance(.07f))continue;
     for(int i=0;i<columns;i++){
       float x0=float(i)/columns-.5f,x1=float(i+1)/columns-.5f;
       m.quad(at(x0,c,.022f),at(x1,c,.022f),at(x1,a,0),at(x0,a,0),DEEP_PLATE);
       m.quad(at(x0,b,0),at(x1,b,0),at(x1,c,.022f),at(x0,c,.022f),DEEP_PLATE);
     }
   }
   bar(at(-.5f,1,.02f),at(.5f,1,.02f),.05f,DEEP_IRON);
 }
 void pileOfSlats(const Frame& f,float w){
   for(int i=0;i<5;i++){tint();block(f.moved(some(-.3f,.3f)*w,.1f+.05f*i,some(.25f,.6f)).tilted(Y,some(-.4f,.4f)).tilted(Z,some(-.14f,.14f)),rgb(0),v(w*some(.5f,.95f),.012f,.09f),DEEP_PLATE);}
 }
 void latticeWindow(const Frame& f,float w,float h){
   tint(0,.5f);
   leaf(f.moved(0,0,-.16f),w,h,std::max(2,int(w/.36f)),std::max(2,int(h/.4f)),DEEP_IRON,.05f);
 }
 void cage(const Frame& f,float w,float h,float out){
   float x=.5f*w;
   int n=int(w/(care>1?.15f:.24f)),k=care>1?4:2;
   tint(0,.5f);
   for(int s:{-1,1}){
     bar(f.at(s*x,-.02f,out),f.at(s*x,h,out),.035f,DEEP_IRON);
     bar(f.at(s*x,-.5f,.04f),f.at(s*x,-.03f,out-.03f),.04f,DEEP_IRON);
     for(int i=1;i<k;i++)bar(f.at(s*x,0,out*i/k),f.at(s*x,h,out*i/k),.018f,DEEP_IRON);
     for(float y:{0.f,.5f*h,h})bar(f.at(s*x,y,.02f),f.at(s*x,y,out),.028f,DEEP_IRON);
   }
   for(int i=1;i<n;i++){
     float at=(float(i)/n-.5f)*w;
     if(chance(.06f))continue;
     bar(f.at(at,0,out),f.at(at+(chance(.1f)?some(-.08f,.08f):0),h,out),.018f,DEEP_IRON);
     if(i%2)bar(f.at(at,0,.02f),f.at(at,0,out),.018f,DEEP_IRON);
   }
   for(float y:{0.f,.5f*h,h})bar(f.at(-x,y,out),f.at(x,y,out),.03f,DEEP_IRON);
   tint();
   sheet(f.moved(some(-.06f,.06f),h+.07f,.5f*out).tilted(X,PI/2+some(.06f,.2f)),w+.24f,out+.3f,DEEP_SHEET,.11f);
   for(int i=0;i<4;i++){
     tint();
     V s=v(some(.16f,.42f),some(.14f,.4f),some(.16f,.3f));
     U kinds[]={DEEP_TIMBER,DEEP_PLATE,DEEP_SHEET,DEEP_RAG};
     if(chance(.75f))block(f.moved(some(-.38f,.38f)*w,.02f+.5f*s.y,.5f*out),rgb(0),s,kinds[d.choose(4)]);
   }
   if(chance(.5f))cloth(f.at(some(-.4f,0)*w,h*.94f,out+.03f),f.x,some(.35f,.7f),some(.5f,1.1f));
 }
 void cloth(V a,V along,float w,float h,bool sail=false){
   constexpr float canvas=.79f;
   if(sail)m.seed=canvas;else tint();
   const int n=sail?30:care>1?10:6,rows=sail?9:care>1?7:4;
   float phase=some(0,6),torn=some(.1f,.35f);
   V out=cross(along,Y);
   auto p=[&](int i,int j){
     float u=float(i)/n,s=float(j)/rows;
     float hem=1-torn*(.5f+.5f*sinf(phase+9*u))*(.5f+.5f*sinf(23*u+2*phase));
     float slack=sail?.09f*fabsf(sinf(3*PI*u)):.05f*sinf(PI*u),fold=sail?.075f*sinf(phase+31*u+1.2f*s)+.05f*sinf(13*u):.05f*sinf(phase+8*u+1.5f*s);
     return a+along*(w*(u+.05f*s*sinf(phase+4*u)))-Y*(h*s*hem+slack*h*(1-s))+out*(fold*(.25f+s));
   };
   for(int i=0;i<n;i++)for(int j=0;j<rows;j++)m.quad(p(i,j+1),p(i+1,j+1),p(i+1,j),p(i,j),DEEP_RAG);
 }
 void rusted(const Frame& f,float w,float deep,float gone){
   U key=U(4096*d());
   plate(f.tilted(X,PI/2),w,deep,care>1?.13f:.24f,.014f,DEEP_PLATE,[&](float x,float y){
     float edge=fminf(.5f*w-fabsf(x),fminf(y,deep-y));
     return .62f*grain(3.1f*x+9,3.1f*y,key)+.38f*grain(8*x,8*y+5,key)-gone+.3f*sat(.12f-edge);
   },true);
 }
 void balcony(const Frame& f,float w,float reach,bool fallen){
   Frame g=fallen?f.moved(0,-.1f,0).tilted(Z,some(-.14f,.14f)).tilted(X,some(.08f,.2f)):f;
   tint(0,.6f);
   for(int s:{-1,1})block(g,v(s*.5f*w,-.03f,.5f*reach),v(.05f,.1f,reach),DEEP_IRON);
   block(g,v(0,-.03f,reach),v(w+.05f,.11f,.05f),DEEP_IRON);
   for(int i=1;i<4;i++)block(g,v((i*.25f-.5f)*w,-.045f,.5f*reach),v(.035f,.05f,reach),DEEP_IRON);
   tint();rusted(g,w,reach,some(.36f,.5f));
   for(int s:{-1,1}){
     tint(0,.6f);
     float x=s*.42f*w;
     bar(f.at(x,-.95f,.03f),f.at(x,0,.03f),.055f,DEEP_IRON);
     if(care>1){
       V last=f.at(x,-.9f,.04f);
       for(int k=1;k<=6;k++){float t=k/6.f;V p=f.at(x,-.9f+.84f*t*t,.04f+.86f*reach*sinf(.5f*PI*t));bar(last,p,.045f,DEEP_IRON);last=p;}
     }else bar(f.at(x,-.9f,.04f),f.at(x,-.05f,.86f*reach),.045f,DEEP_IRON);
   }
   float gap=care>1?.125f:.25f;
   auto rail=[&](V a,V b){
     int n=std::max(2,int(len(b-a)/gap));
     V bow=g.z*some(-.05f,.12f);
     auto top=[&](float t){return mix(a,b,t)+g.y*(1.02f-.1f*sinf(PI*t)*(fallen?1.f:.25f))+bow*sinf(PI*t);};
     for(int i=0;i<4;i++){tint(0,.6f);bar(top(i*.25f),top((i+1)*.25f),.05f,DEEP_IRON);}
     bar(a+g.y*.13f,b+g.y*.13f,.028f,DEEP_IRON);
     for(int i=0;i<=n;i++){
       float t=float(i)/n;
       if(chance(.1f))continue;
       V foot=mix(a,b,t);
       if(care>1&&i%4==2){V mid=foot+g.y*.55f+g.z*.07f;bar(foot,mid,.018f,DEEP_IRON);bar(mid,top(t),.018f,DEEP_IRON);}
       else bar(foot,top(t),.018f,DEEP_IRON);
     }
   };
   float x=.5f*w;
   rail(g.at(-x,0,reach),g.at(x,0,reach));rail(g.at(-x,0,.05f),g.at(-x,0,reach));rail(g.at(x,0,reach),g.at(x,0,.05f));
   for(int s:{-1,1}){bar(g.at(s*x,0,reach),g.at(s*x,1.14f,reach),.06f,DEEP_IRON);m.box(g.at(s*x,1.19f,reach),rgb(.1f),DEEP_IRON);}
   if(chance(.55f))cloth(g.at(some(-.42f,-.1f)*w,1.02f,reach+.05f),g.x,some(.5f,1),some(.6f,1.3f));
   if(!fallen)for(int k=0;k<3;k++)if(chance(.6f)){tint();V s=v(some(.2f,.45f),some(.2f,.5f),some(.2f,.35f));block(g,v(some(-.38f,.38f)*w,.5f*s.y+.02f,some(.3f,.7f)*reach),s,k?DEEP_TIMBER:DEEP_PLATE);}
   for(int k=0;k<2;k++)dangle(g.at(some(-.45f,.45f)*w,-.05f,some(.2f,1)*reach),some(.3f,1.4f),some(.05f,.2f),.01f);
 }
 void downpipe(const Frame& f,float x,float top,float foot,float r){
   float out=r+.13f;
   tint(0,.8f);
   block(f,v(x,top+.14f,out),v(3.6f*r,.3f,3.2f*r),DEEP_IRON);
   strip(f.moved(0,top,0),x-2.1f*r,x+2.1f*r,{{out-1.9f*r,.27f},{out+1.9f*r,.27f},{out+2.1f*r,.36f},{out-1.9f*r,.36f}},DEEP_IRON);
   int sides=care>1?8:care?6:4;
   float y=top,at=x;
   bool gap=chance(.6f);
   float broken=mix(foot,top,some(.3f,.7f));
   while(y>foot+.25f){
     float next=fmaxf(foot+.2f,y-some(1.3f,2.3f)),shift=at+some(-.035f,.035f);
     tint(0,.9f);
     if(gap&&y>broken&&next<broken+.6f){
       V a=f.at(at,y,out),b=f.at(at+some(-.5f,.5f),next+.3f,out+some(.15f,.4f));
       pipe(a,b,r,DEEP_IRON,sides);gap=false;
     }else pipe(f.at(at,y,out),f.at(shift,next,out),r,DEEP_IRON,sides);
     collar(f.at(shift,next+.06f,out),f.y,r,.012f,DEEP_IRON,sides);
     lath(f,v(shift,next+.3f,.5f*(out+r)),v(2*r+.1f,.045f,out+r),DEEP_IRON);
     y=next;at=shift;
   }
   pipe(f.at(at,y+.04f,out),f.at(at+.05f,y-.1f,out+.26f),r,DEEP_IRON,sides);
 }
 void mains(const Frame& f,float x0,float x1,float y,float r){
   float out=r+.2f;
   tint(0,.7f);
   trunk(f.at(x0,y,out),f.at(x1,y+some(-.05f,.05f),out),r,DEEP_IRON,2.1f,care>1?10:6);
   int n=std::max(2,int((x1-x0)/1.9f));
   for(int i=0;i<=n;i++){
     float x=mix(x0+.15f,x1-.15f,float(i)/n);
     block(f,v(x,y-r-.03f,.5f*(out+r)),v(.07f,.06f,out+r),DEEP_IRON);
     bar(f.at(x,y-r-.45f,.02f),f.at(x,y-r-.05f,out),.045f,DEEP_IRON);
     bar(f.at(x-.035f,y+r+.01f,out),f.at(x+.035f,y+r+.01f,out),.05f,DEEP_IRON);
   }
   float at=mix(x0,x1,some(.25f,.75f));
   pipe(f.at(at,y,out),f.at(at,y,out+r+.16f),.5f*r,DEEP_IRON,8);
   for(int k=0;k<8;k++){float a=k*PI/4,b=a+PI/4;bar(f.at(at+.17f*cosf(a),y+.17f*sinf(a),out+r+.15f),f.at(at+.17f*cosf(b),y+.17f*sinf(b),out+r+.15f),.024f,DEEP_IRON);if(k%2)bar(f.at(at,y,out+r+.15f),f.at(at+.17f*cosf(a),y+.17f*sinf(a),out+r+.15f),.018f,DEEP_IRON);}
   for(int k=0;k<3;k++){tint();dangle(f.at(mix(x0,x1,d()),y-r,out),some(.1f,.6f),.03f,.012f);}
 }
 void bundle(const Frame& f,float x0,float x1,float y){
   int strands=care>1?4:2,clips=std::max(1,int((x1-x0)/1.6f));
   for(int k=0;k<strands;k++){
     float high=y+.05f*k,r=some(.014f,.028f),loose=chance(.4f)?some(.1f,.5f):.03f;
     tint();
     for(int i=0;i<clips;i++)wire(f.at(mix(x0,x1,float(i)/clips),high,.075f),f.at(mix(x0,x1,float(i+1)/clips),high,.075f),chance(.3f)?loose:.035f,r,3);
   }
   for(int i=0;i<=clips;i++)lath(f,v(mix(x0,x1,float(i)/clips),y+.02f*strands,.065f),v(.035f,.05f*strands+.05f,.13f),DEEP_IRON);
 }
 void meters(const Frame& f,int count){
   for(int i=0;i<count;i++){
     float x=(i-.5f*(count-1))*.46f,y=some(-.05f,.05f),w=.38f,h=some(.5f,.62f);
     tint();
     Frame g=f.moved(x,y,0);
     for(int s:{-1,1}){block(g,v(s*.5f*w,.5f*h,.09f),v(.018f,h,.18f),DEEP_PLATE);block(g,v(0,s>0?h:0,.09f),v(w,.018f,.18f),DEEP_PLATE);}
     block(g,v(0,.5f*h,.02f),v(w,h,.02f),DEEP_IRON);
     block(g,v(0,.62f*h,.07f),v(.2f,.17f,.09f),DEEP_IRON);
     m.tube(g.at(0,.62f*h,.115f),g.at(0,.62f*h,.13f),.07f,.07f,DEEP_GLASS,6);
     for(int k=0;k<3;k++)wire(g.at(-.1f+.1f*k,.4f*h,.08f),g.at(-.12f+.11f*k,.04f,.07f),some(-.02f,.08f),.009f,4);
     if(chance(.25f))continue;
     float a=chance(.6f)?.03f:some(.5f,1.9f);
     Frame door=hinged(g,-.5f*w,.185f,-1,w,a);
     tint();whole(door,v(0,.5f*h,0),v(w,h,.016f),DEEP_PLATE);block(door,v(.36f*w,.5f*h,.02f),v(.03f,.09f,.03f),DEEP_IRON);for(float y:{.25f,.75f})block(door,v(0,y*h,.012f),v(.7f*w,.3f*h,.012f),DEEP_PLATE);
   }
   for(int i=0;i<count;i++){
     Frame g=f.moved((i-.5f*(count-1))*.46f,0,0);
     constexpr float h=.55f;
     for(int k:{-1,1})pipe(g.at(k*.07f,h,.09f),g.at(k*.07f+some(-.02f,.02f),h+some(1.1f,2.4f),.07f),.021f,DEEP_IRON,4);
   }
 }
 void cooler(const Frame& f){
   float w=some(.7f,1),h=some(.5f,.7f),deep=some(.4f,.6f);
   tint();
   Frame g=f.moved(0,0,.1f);
   block(g,v(0,.5f*h,.5f*deep),v(w,h,deep-.05f),DEEP_PLATE);
   for(int s:{-1,1}){bar(g.at(s*.4f*w,-.04f,-.08f),g.at(s*.4f*w,-.04f,deep),.045f,DEEP_IRON);bar(g.at(s*.4f*w,-.5f,-.08f),g.at(s*.4f*w,-.06f,.8f*deep),.04f,DEEP_IRON);}
   for(int k=0;k<(care>1?7:3);k++)block(g.moved(0,.1f+(h-.16f)*k/(care>1?7:3)+.03f,deep-.01f).tilted(X,-.5f),rgb(0),v(w-.1f,.06f,.012f),DEEP_IRON);
   for(int s:{-1,1})block(g,v(s*(.5f*w-.025f),.5f*h,deep-.01f),v(.05f,h,.03f),DEEP_IRON);
   dangle(g.at(.3f*w,0,.3f*deep),some(.7f,2.5f),.12f,.014f);
 }
 void blade(const Frame& f,float high,float reach){
   tint();
   float x=0;
   for(int s:{-1,1})block(f,v(x+s*.11f,.5f*high,.35f+.5f*reach),v(.02f,high,reach),DEEP_PLATE);
   for(float z:{.35f,.35f+reach})block(f,v(x,.5f*high,z),v(.26f,high+.06f,.05f),DEEP_IRON);
   for(float y:{0.f,high})block(f,v(x,y,.35f+.5f*reach),v(.26f,.05f,reach+.05f),DEEP_IRON);
   for(float y:{.12f*high,.88f*high}){bar(f.at(x,y,0),f.at(x,y,.36f),.06f,DEEP_IRON);bar(f.at(x,y+.5f,0),f.at(x,y,.35f+reach*.6f),.022f,DEEP_IRON);}
   int marks=std::max(2,int(high/(.95f*reach)));
   for(int i=0;i<marks;i++)for(int s:{-1,1}){
     if(chance(.25f))continue;
     float cy=high*(i+.5f)/marks,cz=.35f+.5f*reach,u=.3f*reach;
     tint();
     for(int k=0;k<4;k++){
       float a=some(-.8f,.8f)*u,b=some(-1,1)*u,l=some(.6f,1.5f)*u;
       bool up=k%2;
       block(f,v(x+s*.135f,cy+a,cz+(up?b:0)),up?v(.03f,l,.05f):v(.03f,.05f,l*1.2f),k==3?DEEP_GLASS:DEEP_TIMBER);
     }
   }
   for(int k=0;k<3;k++)dangle(f.at(x,.02f,.35f+reach*some(.1f,.9f)),some(.4f,1.6f),.1f,.011f);
 }
 void awning(const Frame& f,float w,float reach,bool canvas){
   int ribs=std::max(2,int(w/1.1f));
   float fall=.38f*reach;
   for(int i=0;i<=ribs;i++){
     float x=(float(i)/ribs-.5f)*w;
     tint(0,.6f);
     bar(f.at(x,0,.03f),f.at(x,-fall,reach),.035f,DEEP_IRON);
     bar(f.at(x,-fall-.45f,.03f),f.at(x,-fall,reach),.028f,DEEP_IRON);
   }
   bar(f.at(-.5f*w,-fall,reach),f.at(.5f*w,-fall+some(-.1f,.05f),reach),.04f,DEEP_IRON);
   Frame g{f.at(0,-fall,reach),f.x,unit(f.at(0,0,.03f)-f.at(0,-fall,reach)),rgb(0)};
   g.z=cross(g.x,g.y);
   float slope=len(f.at(0,0,.03f)-f.at(0,-fall,reach));
   U key=U(4096*d());
   tint();
   if(canvas)plate(g.moved(0,0,.02f),w+.1f,slope,care>1?.16f:.3f,.01f,DEEP_RAG,[&](float x,float y){return .6f*grain(1.7f*x+7,2.3f*y,key)+.4f*grain(5*x,3*y,key)-.4f+.12f*y;},true);
   else for(int i=0;i<3;i++)if(chance(.86f)){tint();sheet(g.moved((i-1)*w/3,.5f*slope,.03f+.02f*(i%2)).tilted(Z,some(-.05f,.05f)),w/3+.12f,slope+.2f,DEEP_SHEET,.13f);}
   if(canvas)cloth(f.at(-.45f*w,-fall,reach+.02f),f.x,.9f*w*some(.5f,1),some(.2f,.4f));
 }
 void door(const Frame& f,float w,float h,int state){
   tint();
   for(int k=0;k<2;k++)block(f,v(0,.09f-.09f*k,.2f+.3f*k),v(w+.5f+.3f*k,.18f,.4f+.3f*k),DEEP_STONE);
   Frame g=f.moved(0,.18f,0);
   casing(g,w,h,chance(.5f)?DEEP_STONE:DEEP_TIMBER,.08f,true);
   m.panel(g.at(0,.5f*h,-1.1f),g.x*(.5f*(w+.5f)),g.y*(.5f*(h+.4f)),DEEP_SHADE);
   float leafHigh=h>2.4f?2.05f:h-.05f;
   if(h>2.4f){block(g,v(0,leafHigh+.05f,-.2f),v(w,.1f,.14f),DEEP_TIMBER);leaf(g.moved(0,leafHigh+.1f,-.2f),w-.04f,h-leafHigh-.12f,3,1);}
   if(state==0){planks(g,w,leafHigh,4,.06f);}
   Frame l=hinged(g,.5f*w-.02f,-.16f,1,w-.05f,state==1?some(.3f,1.2f):0);
   if(state==2)l=g.moved(-.2f,-.02f,.32f).tilted(X,-.17f).tilted(Z,.12f);
   constexpr int boards=6;
   float span=w-.06f;
   for(int i=0;i<boards;i++){tint();float top=leafHigh-.03f;whole(l,v(((i+.5f)/boards-.5f)*span,.5f*top,0),v(span/boards-.008f,top-(chance(.2f)?some(.05f,.2f):0),.045f),DEEP_TIMBER);}
   for(float y:{.22f,.95f,1.72f}){tint(0,.5f);block(l,v(0,y,.035f),v(span-.04f,.14f,.03f),DEEP_TIMBER);block(l,v(.12f*span,y,.056f),v(.76f*span,.05f,.014f),DEEP_IRON);for(int k=0;k<4;k++)bolt(l,(-.2f+.2f*k)*span,y,.068f,.026f);}
   block(l,v(-.38f*span,1.02f,.05f),v(.09f,.24f,.03f),DEEP_IRON);m.tube(l.at(-.38f*span,1.06f,.05f),l.at(-.38f*span,1.06f,.13f),.018f,.03f,DEEP_IRON,8);
 }
 void jetty(const Frame& f,float w,float out){
   int n=int(w/.52f);
   for(int i=0;i<=n;i++){
     if(chance(.06f))continue;
     tint();
     block(f.moved((float(i)/n-.5f)*(w-.16f),some(-.015f,.015f),0),v(0,0,.5f*out-.06f),v(.13f,.19f,out+.22f+some(-.05f,.08f)),DEEP_TIMBER);
   }
 }
 void gutter(const Frame& f,float w){
   float x=-.5f*w;
   while(x<.5f*w-.1f){
     float span=fminf(some(1.6f,2.8f),.5f*w-x);
     tint();
     Frame g=f.moved(x+.5f*span,0,0);
     if(chance(.2f))g=g.moved(0,-.18f,.05f).tilted(Z,some(-.22f,.22f));
     if(chance(.9f))strip(g,-.5f*span+.01f,.5f*span-.01f,{{.06f,.02f},{.07f,-.08f},{.13f,-.14f},{.21f,-.14f},{.27f,-.08f},{.28f,.02f}},DEEP_IRON);
     for(float u:{-.35f,.2f})block(f,v(x+(.5f+u)*span,-.17f,.13f),v(.03f,.03f,.3f),DEEP_IRON);
     x+=span;
   }
 }
 void girder(V a,V b,V out,float deep,float flange){
   V u=unit(b-a),n=unit(out-u*dot(out,u));
   Frame g{(a+b)*.5f,u,cross(n,u),n};
   float l=len(b-a);
   for(int s:{-1,1})block(g,v(0,0,s*.5f*deep),v(l,flange,.03f),DEEP_IRON);
   block(g,rgb(0),v(l,.022f,deep),DEEP_IRON);
   if(care>1)for(int i=0;i<int(l/.32f);i++)for(int s:{-1,1})bolt(g,(i+.5f)*.32f-.5f*l,s*.36f*flange,.5f*deep+.02f,.03f);
 }
 void stairs(const Frame& f,float x,float h,int first,int last){
   constexpr float run=2.5f,out=.95f,land=.95f;
   for(int j=first;j<last;j++){
     float y=j*h,way=j%2?1.f:-1.f;
     tint(0,.6f);
     Frame g=f.moved(x,y,.15f);
     for(int s:{-1,1}){
       float px=s*(.5f*run+.45f);
       for(int k=0;k<7;k++)if(!chance(.08f))block(g,v(px,0,.08f+out*k/7.f),v(land,.03f,.05f),DEEP_IRON);
       for(int k:{-1,1})block(g,v(px+k*.5f*land,-.04f,.5f*out),v(.05f,.12f,out+.05f),DEEP_IRON);
       block(g,v(px,-.04f,out),v(land,.12f,.04f),DEEP_IRON);
       bar(g.at(px+s*.4f*land,-1,-.12f),g.at(px+s*.4f*land,-.08f,.85f*out),.06f,DEEP_IRON);
       bar(g.at(px+s*.5f*land,0,out),g.at(px+s*.5f*land,1.05f,out),.045f,DEEP_IRON);
       for(float t:{.55f,1.05f}){bar(g.at(px-.5f*land,t,out),g.at(px+.5f*land,t,out),.032f,DEEP_IRON);bar(g.at(px+s*.5f*land,t,.02f),g.at(px+s*.5f*land,t,out),.032f,DEEP_IRON);}
     }
     if(j+1==last)continue;
     bool lost=chance(.22f);
     for(float z:{.12f,out-.08f}){
       V a=g.at(-way*.5f*run,0,z),b=g.at(way*.5f*run,h,z);
       if(lost)b=mix(a,b,.55f);
       bar(a,b,.09f,DEEP_IRON);
       if(z>.5f){for(float t:{.5f,1.f})bar(a+f.y*t,b+f.y*t,.03f,DEEP_IRON);for(int k=0;k<6;k++)if(!lost||k<4)bar(mix(a,b,lost?k/4.f:k/6.f),mix(a,b,lost?k/4.f:k/6.f)+f.y,.024f,DEEP_IRON);}
     }
     int steps=int(h/.24f);
     for(int k=1;k<steps;k++)if((!lost||k<.55f*steps)&&!chance(.09f)){float t=float(k)/steps;block(g,v(way*(t-.5f)*run,t*h,.52f),v(.25f,.03f,out-.22f),DEEP_IRON);}
   }
 }
 void bay(const Frame& f,float w,float h,const Opening& o,U mat){
   float x=.5f*o.width,low=o.sill,top=o.sill+o.height,side=.5f*w+.002f;
   auto wallOf=[&](float x0,float x1,float y0,float y1){if(x1-x0>.01f&&y1-y0>.01f)m.quad(f.at(x0,y0,0),f.at(x1,y0,0),f.at(x1,y1,0),f.at(x0,y1,0),mat);};
   wallOf(-side,-x,0,h+.002f);wallOf(x,side,0,h+.002f);wallOf(-x,x,0,low);wallOf(-x,x,top,h+.002f);
   for(int s:{-1,1})m.quad(f.at(s*x,low,-s*.5f*wall-.5f*wall),f.at(s*x,low,s*.5f*wall-.5f*wall),f.at(s*x,top,s*.5f*wall-.5f*wall),f.at(s*x,top,-s*.5f*wall-.5f*wall),mat);
   m.quad(f.at(-x,low,0),f.at(x,low,0),f.at(x,low,-wall),f.at(-x,low,-wall),mat);
   m.quad(f.at(-x,top,-wall),f.at(x,top,-wall),f.at(x,top,0),f.at(-x,top,0),mat);
 }
 void gloom(const Frame& f,const Opening& o,float deep=.95f){m.panel(f.at(0,.5f*o.height,-deep),f.x*(.5f*o.width+.55f),f.y*(.5f*o.height+.55f),DEEP_SHADE);}
 void letLight(const Frame& f,const Opening& o,float bayWide,float storey,const Lodging& who){
   float across=fminf(3.4f,fmaxf(o.width+.3f,bayWide-.04f)),high=fminf(storey-.12f,o.sill+o.height+.5f);
   Room{m,Dice{U(int(97*f.o.x+4096))*7919u+U(int(89*f.o.y+99999))*31u+U(int(83*f.o.z+4096))},f.moved(0,0,-wall),across,high,some(2.2f,2.9f),who}.build(o,wall-.02f);
 }
 void window(const Frame& f,float bayWide,float storey,Opening o,int skin,const Lodging* who,Address at={-1,0,0}){
   Frame g=f.moved(0,o.sill,skin==PLASTERED?coat:0);
   bool heavy=(skin==PLASTERED||skin==PRECAST)&&!calm;
   if(skin==BRICKWORK){if(care)fanArch(g,o.width,o.height);casing(g,o.width,o.height,DEEP_TIMBER,.02f,false);}
   else casing(g,o.width,o.height,skin==STEELWORK?DEEP_IRON:chance(.5f)?DEEP_STONE:DEEP_TIMBER,heavy?.07f:.03f,heavy&&care>0);
   windows.push_back({f.moved(0,o.sill,0),o,at,who!=nullptr});
   if(who){
     letLight(f,o,bayWide,storey,*who);
     if(o.kind==BARRED)grille(g,o.width,o.height,.07f);
     else if(o.kind==SHUTTERED)shutters(g,o.width,o.height,true);
     if(skin==STEELWORK)latticeWindow(g,o.width,o.height);else{tint();leafless(g,o.width,o.height,who->guest==NOBODY);}
     return;
   }
   if(o.kind==BLOCKED){bricked(g,o.width,o.height);return;}
   if(!roofless)gloom(f.moved(0,o.sill,0),o);
   if(skin==STEELWORK)latticeWindow(g,o.width,o.height);
   else if(o.kind!=HOLLOW||chance(.6f))sash(g,o.width,o.height,o.kind==CURTAINED);
   switch(o.kind){
   case BOARDED:planks(g,o.width,o.height,care>1?2+d.choose(4):3);break;
   case PLATED:tint();sheet(g.moved(some(-.05f,.05f),.5f*o.height,.1f).tilted(Z,some(-.12f,.12f)),o.width+.24f,o.height*some(.6f,1.06f),DEEP_SHEET,.11f);for(int s:{-1,1})block(g,v(s*.4f*o.width,.5f*o.height,.135f),v(.07f,o.height*.96f,.03f),DEEP_TIMBER);break;
   case BARRED:grille(g,o.width,o.height,.07f);break;
   case SHUTTERED:shutters(g,o.width,o.height,false);break;
   case CURTAINED:cloth(g.at(-.46f*o.width,o.height-.08f,-.29f),g.x,o.width*some(.4f,.9f),o.height*some(.6f,.95f));break;
   default:break;
   }
 }
 void leafless(const Frame& f,float w,float h,bool post){
   for(int s:{-1,1})block(f,v(s*(.5f*w-.025f),.5f*h,-.2f),v(.05f,h,.07f),DEEP_TIMBER);
   for(float y:{.025f,.7f*h,h-.025f})block(f,v(0,y,-.2f),v(w,.05f,.07f),DEEP_TIMBER);
   if(!post)return;
   block(f,v(0,.35f*h,-.2f),v(.05f,.7f*h,.06f),DEEP_TIMBER);
   for(int s:{-1,1})block(f,v(s*.25f*w,.85f*h,-.2f),v(.024f,.3f*h,.03f),DEEP_TIMBER);
   if(care>1)block(f,v(.25f*w,.36f*h,-.2f),v(.5f*w,.024f,.03f),DEEP_TIMBER);
 }
 struct Hole{float x,y,w,h;};
 static float outside(const std::vector<Hole>& holes,float x,float y){
   float gap=9;
   for(const Hole& a:holes)gap=fminf(gap,fmaxf(fabsf(x-a.x)-.5f*a.w,fabsf(y-a.y)-.5f*a.h));
   return gap;
 }
 void plaster(const Frame& f,float w,float h,const std::vector<Hole>& holes,int wounds){
   std::vector<Wound> torn;
   for(int i=0;i<wounds;i++)torn.push_back({some(-.5f,.5f)*w,some(0,1)*h,some(.35f,1.7f),some(.3f,1.1f)});
   U key=U(65536*d());
   paint();
   plate(f,w,h,care>1?.17f:care?.3f:.6f,coat,DEEP_PLASTER,[&](float x,float y){
     float skin=9;
     for(const Wound& a:torn)skin=fminf(skin,(hypotf((x-a.x)/a.rx,(y-a.y)/a.ry)-1)*fminf(a.rx,a.ry));
     skin+=.55f*(grain(2.3f*x+17,2.3f*y,key)-.5f)+.3f*(grain(6.1f*x+17,6.1f*y,key)-.5f);
     return fminf(skin,outside(holes,x,y));
   });
   if(!care)return;
   for(const Wound& a:torn){
     float lo=fmaxf(-.5f*w+.05f,a.x-1.25f*a.rx),hi=fminf(.5f*w-.05f,a.x+1.25f*a.rx),y=fminf(h-.12f,fmaxf(.12f,a.y+some(-.3f,.3f)*a.ry));
     if(outside(holes,.5f*(lo+hi),y)>.12f){tint();block(f,v(.5f*(lo+hi),y,.0f),v(hi-lo,.16f,.05f),DEEP_TIMBER);}
     for(int k=0;k<2;k++){
       float x=mix(lo,hi,some(.15f,.85f)),low=fmaxf(.02f,a.y-1.1f*a.ry),top=fminf(h-.02f,a.y+1.1f*a.ry);
       if(outside(holes,x,.5f*(low+top))<.25f)continue;
       tint();bar(f.at(x,low,.0f),f.at(x+some(-.5f,.5f),top,.0f),.1f,DEEP_TIMBER);
     }
     if(care>1)for(int k=0;k<9;k++){
       float t=some(0,2*PI),x=a.x+cosf(t)*a.rx*.8f,yy=a.y+sinf(t)*a.ry*.8f;
       if(fabsf(x)>.5f*w-.15f||yy<.1f||yy>h-.1f||outside(holes,x,yy)<.15f)continue;
       tint();block(f.moved(x,yy,some(.0f,.03f)).tilted(Y,some(-.2f,.2f)),rgb(0),v(.23f,.07f,.07f),DEEP_BRICK);
     }
   }
 }
 void panels(const Frame& f,float w,float h){
   U key=U(65536*d());
   float slip=some(-.012f,.02f);
   m.seed=sat(tone+some(-.16f,.16f));
   plate(f.moved(0,.012f,slip),w-.034f,h-.03f,care>1?.16f:.34f,.07f,DEEP_STONE,[&](float x,float y){
     float edge=hypotf(fmaxf(0,.34f-(.5f*w-fabsf(x))),fmaxf(0,.34f-fminf(y,h-y)));
     return .3f*grain(4*x+31,4*y,key)+.25f-1.1f*edge*grain(1.3f*x+5,1.3f*y,key+1);
   });
 }
 void precast(const Frame& f,float w,float h,const Opening& o){
   float side=.5f*(w-o.width),head=h-o.sill-o.height;
   for(int s:{-1,1})if(side>.12f)panels(f.moved(s*(.5f*w-.5f*side),0,0),side,h);
   if(o.sill>.2f)panels(f,o.width,o.sill);
   if(head>.2f)panels(f.moved(0,o.sill+o.height,0),o.width,head);
 }
 void brickSkin(const Frame& f,float w,float h,const std::vector<Hole>& holes,const std::vector<float>& piers){
   if(!care)return;
   for(float x:piers){
     tint(.2f,.7f);
     if(calm){block(f,v(x,.5f*h,.06f),v(.46f,h,.13f),DEEP_BRICK);continue;}
     int blocks=care>1?int(h/.42f):3;
     for(int j=0;j<blocks;j++){if(chance(.05f))continue;m.seed=some(.1f,.9f);block(f,v(x,(j+.5f)*h/blocks,.06f),v(j%2?.52f:.44f,h/blocks-.012f,.13f),j%6==5?DEEP_STONE:DEEP_BRICK);}
   }
   if(care<2||calm)return;
   int n=int(w*h*1.6f);
   for(int i=0;i<n;i++){
     float x=some(-.48f,.48f)*w,y=floorf(some(.1f,h-.1f)/.075f)*.075f+.037f;
     if(outside(holes,x,y)<.2f)continue;
     tint();
     block(f,v(x,y,some(-.02f,.012f)),v(.215f,.064f,.06f),chance(.2f)?DEEP_SHADE:DEEP_BRICK);
   }
 }
 void corbels(const Frame& f,float w,float y){
   int n=int(w/(care>1?.32f:.6f));
   for(int row=0;row<2;row++)for(int i=0;i<n;i++){
     if(chance(.05f))continue;
     tint();
     block(f,v(((i+.5f*(row+1))/n-.5f)*w*.98f,y+.13f*row,.05f+.045f*row),v(w/n*.52f,.12f,.1f+.09f*row),DEEP_BRICK);
   }
 }
 void rusticated(const Frame& f,float w,float h,const std::vector<Hole>& holes){
   int rows=int(h/.46f+.5f);
   for(int j=0;j<rows;j++){
     float x=-.5f*w-(j%2)*.42f,y=(j+.5f)*h/rows;
     while(x<.5f*w-.02f){
       float span=some(.72f,1.05f),lo=fmaxf(x,-.5f*w),hi=fminf(x+span,.5f*w);
       x+=span;
       for(const Hole& a:holes)if(fabsf(y-a.y)<.5f*a.h+.1f){
         if(lo<a.x-.5f*a.w&&hi>a.x-.5f*a.w)hi=a.x-.5f*a.w;
         else if(lo<a.x+.5f*a.w&&hi>a.x+.5f*a.w)lo=a.x+.5f*a.w;
         else if(lo>=a.x-.5f*a.w&&hi<=a.x+.5f*a.w)hi=lo;
       }
       if(hi-lo<.1f||chance(.025f))continue;
       tint();
       float proud=some(.05f,.1f);
       strip(f.moved(.5f*(lo+hi),y,0),-.5f*(hi-lo)+.014f,.5f*(hi-lo)-.014f,{{-.02f,-.5f*h/rows+.012f},{proud-.03f,-.5f*h/rows+.014f},{proud,-.5f*h/rows+.05f},{proud,.5f*h/rows-.05f},{proud-.03f,.5f*h/rows-.014f},{-.02f,.5f*h/rows-.012f}},DEEP_STONE);
     }
   }
 }
 void steelFrame(const Frame& f,float w,float h,const std::vector<float>& piers,const std::vector<Hole>& holes){
   for(float x:piers)girder(f.at(x,0,.02f),f.at(x,h,.02f),f.z,.2f,.22f);
   girder(f.at(-.5f*w,h-.12f,.02f),f.at(.5f*w,h-.12f,.02f),f.z,.18f,.24f);
   for(const Hole& a:holes){
     float low=a.y-.5f*a.h;
     if(low>.4f){tint();sheet(f.moved(a.x,.5f*low,.04f),a.w+.3f,low-.1f,chance(.5f)?DEEP_SHEET:DEEP_PLATE,chance(.5f)?.12f:.4f);bar(f.at(a.x-.5f*a.w,.1f,.08f),f.at(a.x+.5f*a.w,low-.12f,.08f),.05f,DEEP_IRON);}
   }
 }
 void shop(const Frame& f,float w,float h,int state){
   float wide=w-.5f,sill=state==1?.5f:.12f,high=fminf(2.75f,h-.95f);
   Frame g=f.moved(0,sill,0);
   m.panel(f.at(0,.5f*high+sill,-1.5f),f.x*(.5f*(w+1.5f)),f.y*(.5f*(high+1)),DEEP_SHADE);
   for(int s:{-1,1}){
     tint();
     block(f,v(s*(.5f*w-.12f),.5f*(sill+high),.04f),v(.24f,sill+high,.5f),DEEP_STONE);
     block(f,v(s*(.5f*w-.12f),.16f,.08f),v(.32f,.32f,.6f),DEEP_STONE);
     strip(f.moved(0,sill+high-.2f,0),s*(.5f*w-.12f)-.18f,s*(.5f*w-.12f)+.18f,{{-.05f,0},{.32f,0},{.38f,.08f},{.38f,.18f},{-.05f,.2f}},DEEP_STONE);
   }
   if(sill>.3f)for(int i=0;i<4;i++){tint();block(f,v((i-1.5f)*wide/4,.5f*sill,.02f),v(wide/4-.03f,sill,.1f),DEEP_TILE);}
   Frame sign=f.moved(0,sill+high,.02f);
   if(chance(.3f))sign=sign.moved(0,-.12f,.06f).tilted(Z,some(-.09f,.09f)).tilted(X,.1f);
   tint();
   strip(sign,-.5f*w+.05f,.5f*w-.05f,{{-.05f,0},{.2f,.02f},{.26f,.06f},{.18f,.1f},{.24f,.56f},{.34f,.6f},{.34f,.68f},{-.05f,.72f}},DEEP_TIMBER);
   int letters=int(wide/.42f);
   for(int i=0;i<letters;i++){
     if(chance(.35f))continue;
     Frame l=sign.moved((i+.5f-.5f*letters)*.42f,.33f,.225f).tilted(Z,chance(.2f)?some(-.5f,.5f):some(-.04f,.04f));
     tint();
     int form=d.choose(5);
     block(l,v(form%2?-.09f:0,0,0),v(.05f,.32f,.04f),DEEP_PLATE);
     if(form!=3)block(l,v(.02f,form>2?.14f:-.14f,0),v(.22f,.05f,.04f),DEEP_PLATE);
     if(form<3)block(l,v(.03f,.02f*form,0),v(.2f,.05f,.04f),DEEP_PLATE);
     if(form==4)block(l,v(.1f,0,0),v(.05f,.32f,.04f),DEEP_PLATE);
   }
   if(state==0)roller(g,wide,high-.24f,some(.35f,.8f),some(-.24f,.24f));
   else if(state==1){leaf(g.moved(0,0,-.08f),wide,high-.2f,4,2,DEEP_TIMBER,.07f);if(chance(.5f))planks(g,wide*.8f,high-.3f,3,.04f);}
   else if(state==2){grille(g,wide,high-.2f,.05f);leaf(g.moved(0,0,-.2f),wide,high-.2f,3,2);}
   else roller(g,wide,high-.24f,1,some(-.02f,.02f));
   if(state==0)pileOfSlats(f,wide);
 }
 void oriel(const Frame& f,float w,float h,int storeys){
   float out=.85f,slant=.42f;
   for(int j=0;j<storeys;j++){
     Frame g=f.moved(0,j*h,0);
     float sill=.95f,high=h-1.6f;
     auto side=[&](V a,V b){
       V u=unit(b-a);
       Frame q{(a+b)*.5f,u,g.y,cross(u,g.y)};
       float span=len(b-a);
       tint();
       int n=std::max(2,int(span/.24f));
       for(int i=0;i<n;i++){m.seed=some(0,1);block(q,v(((i+.5f)/n-.5f)*span,.5f*sill,0),v(span/n-.01f,sill-.02f,.04f),DEEP_TIMBER);block(q,v(((i+.5f)/n-.5f)*span,h-.5f*(h-sill-high),0),v(span/n-.01f,h-sill-high-.02f,.04f),DEEP_TIMBER);}
       strip(q.moved(0,sill,0),-.5f*span-.03f,.5f*span+.03f,{{-.03f,0},{.09f,-.01f},{.09f,-.06f},{-.03f,-.08f}},DEEP_TIMBER);
       tint();leaf(q.moved(0,sill,-.01f),span-.02f,high,std::max(1,int(span/.45f)),3);
       if(chance(.4f))planks(q.moved(0,sill,0),span*.8f,high,2,.05f);
     };
     float x=.5f*w;
     side(g.at(-x,0,.02f),g.at(-x+slant,0,out));side(g.at(-x+slant,0,out),g.at(x-slant,0,out));side(g.at(x-slant,0,out),g.at(x,0,.02f));
     block(g,v(0,.5f*h,.1f),v(w-.5f,h-.2f,.03f),DEEP_SHADE);
     for(float y:{0.f,h-.06f}){tint();block(g,v(0,y,.5f*out),v(w-1.6f*slant,.1f,out+.12f),DEEP_TIMBER);block(g,v(0,y,.25f*out),v(w+.06f,.1f,.5f*out),DEEP_TIMBER);}
   }
   for(int s:{-1,0,1}){tint();bar(f.at(s*.32f*w,-.95f,.02f),f.at(s*.3f*w,-.04f,out-.12f),.12f,DEEP_TIMBER);block(f,v(s*.32f*w,-.55f,.06f),v(.14f,1.0f,.12f),DEEP_TIMBER);}
   tint();
   sheet(f.moved(0,storeys*h+.2f,.5f*out).tilted(X,PI/2+.3f),w+.4f,out+.5f,DEEP_SHEET,.14f);
 }
 void brokenTop(const Frame& f,float w){
   int n=std::max(2,int(w/.5f));
   for(int i=0;i<n;i++){
     float x=(i+.5f)/n*w-.5f*w,high=some(0,.8f)*some(.2f,1.f);
     int rows=int(high/.14f);
     for(int j=0;j<rows;j++){tint();block(f,v(x+some(-.04f,.04f),(j+.5f)*.14f,-.18f),v(w/n*(1-.4f*j/rows)-.01f,.13f,.32f),j%4==3?DEEP_STONE:DEEP_BRICK);}
     if(i%2)rebar(f.at(x,-.1f,-.18f),unit(v(some(-.4f,.4f),1.6f,some(-.4f,.4f))),some(.5f,1.7f));
   }
 }
 Opening openingFor(int skin,float w,float h,int kind){
   if(skin==STEELWORK)return {w*some(.66f,.8f),h*some(.5f,.62f),h*some(.2f,.28f),kind};
   if(skin==PRECAST)return {w*some(.44f,.6f),h*some(.42f,.52f),h*some(.26f,.3f),kind};
   if(skin==BRICKWORK)return {w*some(.38f,.48f),h*some(.5f,.62f),h*some(.2f,.26f),kind};
   return {w*some(.4f,.54f),h*some(.48f,.6f),h*some(.2f,.27f),kind};
 }
 int fateOf(int skin){
   float pick=d();
   if(calm)return pick<.34f?BLOCKED:pick<.56f?PLATED:pick<.7f?SHUTTERED:HOLLOW;
   if(skin==STEELWORK)return pick<.3f?PLATED:pick<.45f?BOARDED:pick<.55f?BLOCKED:HOLLOW;
   return pick<.2f?SHUTTERED:pick<.36f?BOARDED:pick<.46f?PLATED:pick<.58f?BARRED:pick<.7f?CURTAINED:pick<.8f?BLOCKED:HOLLOW;
 }
 void storey(const Frame& f,float w,float h,const std::vector<float>& cuts,int skin,U base,int house,int level,int extras,Lodgers in){
   int bays=int(cuts.size())-1;
   std::vector<Hole> holes;
   tint(.15f,.85f);
   float shade=m.seed;
   struct Cell{Frame g;float w;Opening o;const Lodging* who;int bay;};
   std::vector<Cell> cells;
   for(int i=0;i<bays;i++){
     float wide=cuts[i+1]-cuts[i],x=.5f*(cuts[i]+cuts[i+1]);
     const Lodging* who=nullptr;
     for(int k=0;k<in.count;k++)if(in.list[k].at.house==house&&in.list[k].at.storey==level&&in.list[k].at.bay==i)who=&in.list[k].room;
     Opening o=openingFor(skin,wide,h,who?(chance(.3f)?BARRED:CURTAINED):fateOf(skin));
     if(who){o.width*=.9f;o.height*=.9f;}
     Frame g=f.moved(x,0,0);
     m.seed=shade;
     bay(g,wide,h,o,base);
     holes.push_back({x,o.sill+.5f*o.height,o.width+.03f,o.height+.03f});
     cells.push_back({g,wide,o,who,i});
   }
   std::vector<float> piers(cuts.begin(),cuts.end());
   piers.front()+=.24f;piers.back()-=.24f;
   if(skin==PLASTERED)plaster(f,w,h,holes,calm?1:care>1?2+d.choose(3):1+d.choose(2));
   else if(skin==BRICKWORK)brickSkin(f,w,h,holes,piers);
   else if(skin==STEELWORK)steelFrame(f,w,h,piers,holes);
   for(const Cell& c:cells){
     if(skin==PRECAST&&care)precast(c.g,c.w,h,c.o);
     window(c.g,c.w,h,c.o,skin==PRECAST?PLASTERED:skin,c.who,{house,level,c.bay});
     Frame at=c.g.moved(0,c.o.sill,coat);
     if(c.who||c.o.kind==SHUTTERED)continue;
     if((extras&CAGES)&&chance(.4f))cage(at.moved(0,-.05f,0),c.o.width+.24f,c.o.height+.1f,some(.4f,.62f));
     else if((extras&BALCONIES)&&chance(.42f))balcony(c.g.moved(0,.32f,0),c.w*.86f,some(.65f,.95f),chance(.3f));
     else if(chance(.13f)&&care&&!calm)cooler(c.g.moved(some(-.2f,.2f)*c.w,.12f,0));
   }
 }
 std::vector<float> divide(float w,float ideal){
   int n=std::max(2,int(w/ideal+.5f));
   std::vector<float> share(n),cuts{-.5f*w};
   float sum=0;
   for(float& s:share){s=some(.78f,1.25f);sum+=s;}
   for(float s:share)cuts.push_back(cuts.back()+w*s/sum);
   cuts.back()=.5f*w;
   return cuts;
 }
 void groundFloor(const Frame& f,float w,float h,const Plan& p,const std::vector<float>& cuts){
   int bays=int(cuts.size())-1,entry=d.choose(bays);
   std::vector<Hole> holes;
   struct Cell{float x,w;int use;Opening o;};
   std::vector<Cell> cells;
   for(int i=0;i<bays;i++){
     float wide=cuts[i+1]-cuts[i],x=.5f*(cuts[i]+cuts[i+1]);
     int use=i==entry?1:p.street==SHOPS?2:p.street==ROLLERS?(chance(.7f)?3:4):p.street==GRILLES?4:p.street==WORKSHOP?(i%2?3:5):(chance(.4f)?2:4);
     Opening o=use==1?Opening{fminf(1.25f,.6f*wide),2.6f,.2f,HOLLOW}:use==2||use==3?Opening{wide-.3f,fminf(3.1f,h-.6f),.02f,HOLLOW}:use==5?Opening{wide*.8f,fminf(2.2f,h*.55f),1,HOLLOW}:Opening{wide*.6f,fminf(2.1f,h*.52f),.95f,BARRED};
     tint(.2f,.8f);
     bay(f.moved(x,0,0),wide,h,o,DEEP_STONE);
     holes.push_back({x,o.sill+.5f*o.height,o.width+(use==1?.44f:.1f),o.height+.2f});
     cells.push_back({x,wide,use,o});
   }
   if(care&&!calm)rusticated(f,w,h-.3f,holes);
   for(const Cell& c:cells){
     Frame g=f.moved(c.x,0,0);
     if(c.use==1)door(g.moved(0,.02f,0),c.o.width,c.o.height-.12f,d.choose(3));
     else if(c.use==2)shop(g,c.w,h,d.choose(4));
     else if(c.use==3){m.panel(g.at(0,.5f*c.o.height,-1.2f),g.x*(.5f*(c.w+1)),g.y*(.5f*(c.o.height+1)),DEEP_SHADE);roller(g,c.o.width-.2f,c.o.height-.32f,chance(.5f)?1:some(.45f,.9f),some(-.16f,.16f));}
     else if(c.use==5){Opening o=c.o;window(g,c.w,h,o,STEELWORK,nullptr);}
     else{Opening o=c.o;window(g.moved(0,0,.03f),c.w,h,o,PLASTERED,nullptr);}
     if(c.use==2&&chance(.45f)&&care)awning(g.moved(0,fminf(3.35f,h-.3f),.05f),c.w*.92f,some(.8f,1.2f),chance(.6f));
   }
   if(care>1)meters(f.moved(cuts[entry+1]-.1f,1.25f,.08f),1+d.choose(2));
 }
 void crown(const Frame& f,float w,float h,int floors,const Plan& p,int house,int storeys,Lodgers in){
   std::vector<float> cuts=divide(w,p.bay*1.18f);
   int bays=int(cuts.size())-1,least=floors;
   float bite=some(0,float(bays));
   std::vector<int> tops;
   for(int i=0;i<bays;i++){int top=std::max(1,floors-int(3.4f*expf(-fabsf(i+.5f-bite))+some(0,1.4f)));tops.push_back(top);least=std::min(least,top);}
   int skin=p.skin==PLASTERED?BRICKWORK:p.skin==STEELWORK?PRECAST:PLASTERED;
   int whole=care;
   for(int j=0;j<floors;j++){
     care=std::min(whole,j<2?1:0);
     bool all=j<least;
     if(all){storey(f.moved(0,j*h,0),w,h,cuts,skin,skin==PRECAST?DEEP_STONE:DEEP_BRICK,house,storeys+j,p.extras,in);}
     else for(int i=0;i<bays;i++)if(j<tops[i]){
       float wide=cuts[i+1]-cuts[i];
       std::vector<float> own{-.5f*wide,.5f*wide};
       roofless=true;
       storey(f.moved(.5f*(cuts[i]+cuts[i+1]),j*h,0),wide,h,own,skin,DEEP_BRICK,-1,j,0,{});
       roofless=false;
     }
     care=whole;
     if(all&&j&&j%2==0)course(f.moved(0,j*h,0),w,{{-.02f,-.16f},{.1f,-.14f},{.16f,-.04f},{.3f,0},{.3f,.09f},{-.02f,.12f}},DEEP_STONE,.12f);
   }
   for(int i=0;i<bays;i++)brokenTop(f.moved(.5f*(cuts[i]+cuts[i+1]),tops[i]*h,0),cuts[i+1]-cuts[i]);
   care=std::min(whole,1);
   for(int k=0;k<2;k++)downpipe(f,some(-.44f,.44f)*w,least*h-.4f,.2f,some(.07f,.13f));
   if(least>2)for(int k=0;k<1+least/3;k++){
     float y=some(.8f,least-.6f)*h;
     tint();
     if(k%2)cage(f.moved(some(-.3f,.3f)*w,y,.05f),some(1.5f,2.3f),some(1.5f,2),some(.6f,.9f));
     else balcony(f.moved(some(-.32f,.32f)*w,y,.05f),some(1.7f,2.6f),some(.7f,1.1f),chance(.35f));
   }
   care=whole;
   float roof=(least-.4f)*h;
   tint(.1f,.5f);
   block(f,v(0,.5f*roof,-7.4f),v(w-.1f,roof,13.4f),DEEP_BRICK);
   roofs.push_back({f,w-.1f,roof,-1,-14.1f});
   for(int k:{-1,1})block(f,v(k*(.5f*w-.16f),.5f*least*h,-1.2f),v(.32f,least*h,2.4f),DEEP_BRICK);
   for(int k=0;k<5;k++){
     tint();
     V q=f.at(some(-.4f,.4f)*w,roof,some(-12.5f,-2.5f));
     float r=some(.5f,1.3f);
     if(k<2)m.drum(q,some(1.4f,3.4f),r,r,DEEP_PLATE,14);
     else if(k<4)m.box(q+Y*.8f,v(some(1.5f,4),1.8f,some(1.5f,3)),DEEP_SHEET);
     else bar(q,q+v(some(-.6f,.6f),some(5,11),some(-.6f,.6f)),.16f,DEEP_IRON);
   }
 }
 void corner(const Frame& f,float high,int skin){
   if(skin==STEELWORK){girder(f.at(0,0,.04f),f.at(0,high,.04f),f.z,.26f,.3f);return;}
   if(skin==PRECAST){
     float y=0;
     while(y<high-.3f){float tall=fminf(some(1.4f,2.6f),high-y);tint();if(!chance(.12f))block(f,v(some(-.02f,.02f),y+.5f*tall,.02f),v(.34f,tall-.03f,.2f),DEEP_STONE);y+=tall;}
     return;
   }
   int n=int(high/.55f);
   for(int j=0;j<n;j++){
     tint();
     if(chance(.07f))continue;
     if(skin==PLASTERED)strip(f.moved(0,(j+.5f)*.55f,0),j%2?-.31f:-.2f,j%2?.31f:.2f,{{-.02f,-.262f},{.09f,-.25f},{.12f,-.2f},{.12f,.2f},{.09f,.25f},{-.02f,.262f}},DEEP_STONE);
     else block(f,v(0,(j+.5f)*.55f,0),v(j%2?.62f:.4f,.53f,.22f),j%2?DEEP_BRICK:DEEP_STONE);
   }
 }
 void body(const Frame& f,float w,float h,int storeys,const Plan& p,const std::vector<float>& cuts,int number,Lodgers in){
   int whole=care;
   bool leaning=p.extras&JOISTS;
   auto jut=[&](int j){return leaning?.09f*j:0;};
   for(int j=1;j<storeys;j++){
     care=std::min(whole,j<4?2:1);
     Frame g=f.moved(0,j*h,jut(j));
     storey(g,w,h,cuts,p.skin,p.skin==PRECAST?DEEP_STONE:DEEP_BRICK,number,j,p.extras&~(j==1?BALCONIES:0),in);
     if(leaning)jetty(g.moved(0,-.12f,0),w,.24f);
     if(calm){if(j==1)course(g,w,{{-.02f,-.17f},{.07f,-.17f},{.07f,.15f},{-.02f,.17f}},DEEP_STONE,0);}
     else if(p.skin==BRICKWORK){corbels(g.moved(0,-.42f,leaning?-.09f:0),w,0);course(g,w,{{-.02f,-.14f},{.14f,-.13f},{.2f,-.02f},{.2f,.05f},{-.02f,.09f}},DEEP_STONE);}
     else if(p.skin==PLASTERED)course(g,w,{{-.02f,-.17f},{.07f,-.16f},{.12f,-.07f},{.23f,-.03f},{.25f,.07f},{-.02f,.12f}},DEEP_STONE,.1f);
     else if(p.skin==PRECAST)course(g,w,{{-.02f,-.12f},{.17f,-.12f},{.17f,.1f},{-.02f,.1f}},DEEP_STONE,.06f);
     if(j>1&&care>1&&chance(.7f))bundle(g,-.48f*w,.48f*w,some(.15f,.4f));
   }
   care=whole;
   Frame eave=f.moved(0,h*storeys,jut(storeys-1));
   course(eave,w+.2f,{{-.02f,-.62f},{.1f,-.6f},{.12f,-.36f},{.3f,-.26f},{.34f,-.12f},{.52f,-.05f},{.54f,.08f},{-.02f,.16f}},DEEP_STONE,.09f);
   for(int i=0,n=int(w/.62f);i<n;i++)if(!chance(.07f)){tint();block(eave,v(((i+.5f)/n-.5f)*w,-.34f,.19f),v(.16f,.28f,.34f),DEEP_STONE);}
   gutter(eave.moved(0,.05f,.42f),w);
   int pipes=1+d.choose(2);
   for(int i=0;i<pipes;i++)downpipe(f.moved(0,0,leaning?.12f:.1f),(i?-1:1)*some(.4f,.47f)*w,h*storeys-.9f,.4f,some(.06f,.11f));
   if(p.extras&BIG_PIPES)for(int i=0;i<2;i++)mains(f.moved(0,0,.06f),-.49f*w,.49f*w,h*(1+i*2)+some(-.6f,-.4f),some(.12f,.2f));
   if(p.extras&STACKS)for(int i=0;i<3;i++){float x=(-.4f+.055f*i*i+.05f*i)*w;trunk(f.at(x,h*storeys-.8f,.34f),f.at(x,.3f,.34f),.11f+.03f*i,DEEP_IRON,2.4f,10);}
   if(p.extras&STAIRS)stairs(f.moved(0,0,.1f),some(-.12f,.12f)*w,h,1,storeys);
   if(p.extras&ORIEL)oriel(f.moved(some(-.2f,.2f)*w,h*2,leaning?.18f:.04f),2.7f,h,2);
   if(p.extras&BLADE)blade(f.moved(some(.2f,.4f)*w,h*1.2f,.05f),some(2.4f,4),some(.6f,.9f));
   for(int i=0;i<3;i++){
     float y=some(3.2f,14);
     wire(f.at(-.5f*w,y,.3f),f.at(.5f*w,y+some(-.7f,.7f),.3f),some(.05f,.35f),.017f,9);
   }
   for(int i=0;i<4;i++)dangle(f.at(some(-.5f,.5f)*w,some(5,17),.45f),some(1.2f,5),some(.05f,.3f),some(.008f,.022f));
   for(int k:{-1,1}){
     tint(.1f,.5f);
     block(f,v(k*.5f*w,.5f*h*storeys,-1.62f),v(.3f,h*storeys,3.2f),DEEP_BRICK);
     corner(f.moved(k*(.5f*w-.02f),0,0),h*storeys,p.skin);
   }
   tint(.1f,.5f);
   block(f,v(0,.5f*h*storeys,-10.2f),v(w-.1f,h*storeys,11.4f),DEEP_BRICK);
   for(int j=1;j<=storeys;j++)block(f,v(0,j*h-.1f,-2.4f),v(w-.1f,.16f,4.2f),DEEP_SHADE);
 }
 void house(int s,float z0,float z1,float x,float lean,int storeys,int floors,const Plan& p,int number,Lodgers in){
   float w=z1-z0,h=(eaves-ground+.4f)/storeys;
   tone=p.tone;calm=p.extras&CALM;
   Frame f=facing(v(s*x,ground-.35f,.5f*(z0+z1)),v(-s,-lean,0)).tilted(Z,some(-.012f,.012f));
   std::vector<float> cuts=divide(w,p.bay);
   groundFloor(f.moved(0,.35f,0),w,h-.35f,p,cuts);
   body(f,w,h,storeys,p,cuts,number,in);
   if(care>1)plaster(facing(f.at(-s*(.5f*w+.15f),0,-.55f),f.x*float(-s)),1.1f,h*storeys-.5f,{},5);
   V top=f.at(0,h*storeys,0);
   crown(facing(top,v(-s,0,0)),w,3.6f,floors,p,number,storeys,in);
 }
 void shopWindow(const Frame& f,float w,float h){
   constexpr float post=.11f,fascia=.52f;
   m.panel(f.at(0,.5f*h,-.9f),f.x*(.5f*w+.5f),f.y*(.5f*h+.5f),DEEP_SHADE);
   pale();
   for(float t:{-.5f,.08f,.5f})block(f,v(t*(w-post),.5f*h,.02f),v(post,h,.16f),DEEP_TIMBER);
   block(f,v(0,-.05f,.06f),v(w+.24f,.12f,.24f),DEEP_STONE);
   tint(.2f,.6f);
   m.panel(f.at(-.21f*w,.5f*h,-.04f),f.x*(.27f*w),f.y*(.5f*h),DEEP_GLASS);
   block(f.moved(-.2f*w,.52f*h,.12f).tilted(Z,.32f),rgb(0),v(.66f*w,.24f,.035f),DEEP_TIMBER);
   m.seed=.98f;
   block(f,v(0,h+.5f*fascia,.08f),v(w+.34f,fascia,.12f),DEEP_STONE);
   tint(0,.2f);
   for(int i:{-3,-2,0,3})block(f,v(.25f*i,h+.5f*fascia,.15f),v(i%2?.05f:.17f,.27f,.03f),DEEP_CABLE);
 }
 void walledUp(const Frame& f,float w,float h){
   constexpr float jamb=.19f;
   tint(.1f,.5f);
   bricked(f,w,h);
   pale();
   for(int s:{-1,1})block(f,v(s*.5f*(w+jamb),.5f*h,.02f),v(jamb,h,.16f),DEEP_STONE);
   block(f,v(0,h+.14f,.03f),v(w+2.6f*jamb,.28f,.18f),DEEP_STONE);
 }
 void gatehouse(const Frame& f,float w,float door,int storeys,const Plan& p,int number,Lodgers in){
   constexpr float high=3.5f,jamb=.55f,lintel=2.6f;
   tone=p.tone;calm=p.extras&CALM;
   float left=.5f*w+door-jamb,right=.5f*w-door-jamb,farther=-.5f*w+.5f*left,nearer=.5f*w-.5f*right;
   Opening shown{left-.75f,1.75f,.72f,HOLLOW},closed{right-.85f,2.25f,.42f,BLOCKED};
   tint(.2f,.8f);
   bay(f.moved(farther,0,0),left,high,shown,DEEP_STONE);
   bay(f.moved(nearer,0,0),right,high,closed,DEEP_STONE);
   block(f,v(door,.5f*(high+lintel),-.5f*wall),v(2*jamb,high-lintel,wall),DEEP_STONE);
   auto hole=[](float x,const Opening& o){return Hole{x,o.sill+.5f*o.height,o.width+.06f,o.height+.06f};};
   plaster(f.moved(0,.3f,0),w,high-.5f,{{door,.5f*lintel-.3f,2*jamb+.06f,lintel+.02f},hole(farther,{shown.width,shown.height,shown.sill-.3f,HOLLOW}),hole(nearer,{closed.width,closed.height,closed.sill-.3f,BLOCKED})},1);
   shopWindow(f.moved(farther,shown.sill,coat),shown.width,shown.height);
   walledUp(f.moved(nearer,closed.sill,coat),closed.width,closed.height);
   windows.push_back({f.moved(farther,shown.sill,0),shown,{-1,0,0},false});
   pale();
   for(int s:{-1,1})block(f,v(door+s*(jamb+.12f),.5f*lintel+.05f,.06f),v(.22f,lintel-.1f,.17f),DEEP_STONE);
   block(f,v(door,lintel+.21f,.07f),v(2*jamb+.62f,.34f,.2f),DEEP_STONE);
   for(int k=0;k<2;k++)wire(f.at(.5f*w-.2f*right,high-.25f,.1f),f.at(door+.7f,lintel+.3f+.05f*k,.18f),some(.1f,.3f),.013f,8);
   body(f,w,high,storeys,p,divide(w,p.bay),number,in);
 }
};
}
