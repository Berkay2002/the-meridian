#pragma once
#include "depths_kit.h"
#include <vector>

namespace depths {
inline float field(float x,float z,U key){
 float a=floorf(x),b=floorf(z),u=x-a,w=z-b;
 auto at=[&](int i,int j){return rnd(U(int(a)+i)*2246822519u+U(int(b)+j)*3266489917u+key*668265263u);};
 u=u*u*(3-2*u);w=w*w*(3-2*w);
 return mix(mix(at(0,0),at(1,0),u),mix(at(0,1),at(1,1),u),w);
}
inline void grained(Mesh& m,size_t from){
 for(size_t k=from;k<m.faces.size();k++){
   Face& f=m.faces[k];
   if(f.mat!=DEEP_TIMBER||f.seed>=1)continue;
   const V* p=&m.vertices[3*k];
   V along=p[1]-p[0];
   for(V e:{p[2]-p[1],p[0]-p[2]})if(dot(e,e)>dot(along,along))along=e;
   if(fabsf(f.normal.y)>.62f?fabsf(along.z)>fabsf(along.x):fabsf(along.y)>.7f*len(along))f.seed+=1;
 }
}
struct Ruin : Kit{
 struct Corner{V p;float rough;};
 using Outline=std::vector<Corner>;
 struct Ring{float r,y;};
 Ruin(Mesh& mesh,U key):Kit{mesh,Dice{hash32(key)}}{}

 V any(float flat=1){return unit(v(some(-1,1),flat*some(-1,1)+.001f,some(-1,1)));}
 Frame strewn(V p,float tilt){return level(p,some(0,2*PI)).tilted(v(some(-1,1),0,some(-1,1.01f)),tilt);}
 static Frame along(V a,V b,V up=Y){
   V x=unit(b-a),z=cross(x,up);
   z=len(z)<.02f?unit(cross(x,X)):unit(z);
   return {(a+b)*.5f,x,cross(z,x),z};
 }

 static Outline oblong(float w,float l){
   float a=.5f*w,b=.5f*l;
   return {{v(-a,0,-b),0},{v(-a,0,b),0},{v(a,0,b),0},{v(a,0,-b),0}};
 }
 static Outline cut(const Outline& s,V p,V n){
   Outline out;
   int count=int(s.size());
   for(int i=0;i<count;i++){
     const Corner &a=s[i],&b=s[(i+1)%count];
     float g=dot(a.p-p,n),h=dot(b.p-p,n);
     if(g>=0)out.push_back(a);
     if((g>=0)!=(h>=0))out.push_back({mix(a.p,b.p,g/(g-h)),g>=0?1.f:a.rough});
   }
   return out;
 }
 Outline chipped(const Outline& s,float step,float chip){
   Outline out;
   int count=int(s.size());
   for(int i=0;i<count;i++){
     V a=s[i].p,b=s[(i+1)%count].p,e=b-a;
     float length=len(e),rough=s[i].rough;
     if(length<1e-4f)continue;
     e=e/length;
     V in=cross(Y,e);
     int n=std::max(1,int(length/step));
     for(int k=0;k<n;k++){
       float t=k?(k+some(-.32f,.32f))/n:0;
       float bite=rough>0?chip*some(-.9f,1.1f):k==0?chip*some(.05f,.8f):d()<.2f?chip*some(.4f,1.3f):chip*some(0,.16f);
       out.push_back({a+e*(t*length)+in*bite+(k?rgb(0):e*(chip*some(0,.6f))),rough});
     }
   }
   return out;
 }
 void stone(const Frame& f,const Outline& s,float thick,U mat,float worn,bool whole=false){
   int n=int(s.size());
   if(n<3)return;
   V c=rgb(0);
   for(const Corner& a:s)c=c+a.p/float(n);
   std::vector<V> top(n),rim(n),waist(n),foot(n);
   for(int i=0;i<n;i++){
     V p=s[i].p,out=unit(p-c);
     float r=s[i].rough;
     top[i]=f.at(p.x-out.x*worn*some(.6f,1.4f),worn*some(-.1f,.1f),p.z-out.z*worn*some(.6f,1.4f));
     rim[i]=f.at(p.x,-worn*some(.5f,1.2f),p.z);
     V q=p+out*(r>0?some(-.3f,.5f)*thick:some(-.02f,.01f));
     waist[i]=f.at(q.x,-thick*some(.42f,.6f),q.z);
     q=p+out*(r>0?some(-.5f,.4f)*thick:some(-.04f,0));
     foot[i]=f.at(q.x,-thick*some(.94f,1.04f),q.z);
   }
   V up=f.at(c.x,0,c.z),down=f.at(c.x,-thick,c.z);
   for(int i=0;i<n;i++){
     int j=(i+1)%n;
     m.tri(up,top[i],top[j],mat);
     m.quad(top[i],rim[i],rim[j],top[j],mat);
     m.quad(rim[i],waist[i],waist[j],rim[j],mat);
     m.quad(waist[i],foot[i],foot[j],waist[j],mat);
     if(whole)m.tri(down,foot[j],foot[i],mat);
   }
 }
 void tablet(const Frame& f,const Outline& s,float thick,U mat){
   int n=int(s.size());
   for(int i=0;i<n;i++){
     V a=s[i].p,b=s[(i+1)%n].p;
     if(i>1)m.tri(f.at(s[0].p.x,0,s[0].p.z),f.at(s[i-1].p.x,0,s[i-1].p.z),f.at(a.x,0,a.z),mat);
     m.quad(f.at(a.x,0,a.z),f.at(a.x,-thick,a.z),f.at(b.x,-thick,b.z),f.at(b.x,0,b.z),mat);
   }
 }
 void fragment(const Frame& f,float w,float l,float thick,U mat,float chip){
   Outline s=oblong(w,l);
   int cuts=1+d.choose(3);
   for(int k=0;k<cuts;k++){
     float a=some(0,2*PI);
     V n=v(cosf(a),0,sinf(a));
     s=cut(s,-n*(some(.2f,.46f)*(fabsf(n.x)*w+fabsf(n.z)*l)),n);
   }
   stone(f,chipped(s,.24f*(w+l)*.5f+.05f,chip),thick,mat,.3f*chip,true);
 }
 void lump(const Frame& f,V size,U mat,float jag){
   V c[8];
   for(int i=0;i<8;i++)c[i]=f.at(size.x*(i&1?.5f:-.5f)*some(1-jag,1),size.y*(i&2?.5f:-.5f)*some(1-jag,1),size.z*(i&4?.5f:-.5f)*some(1-jag,1));
   m.quad(c[1],c[3],c[7],c[5],mat);m.quad(c[0],c[4],c[6],c[2],mat);m.quad(c[2],c[6],c[7],c[3],mat);
   m.quad(c[0],c[1],c[5],c[4],mat);m.quad(c[4],c[5],c[7],c[6],mat);m.quad(c[0],c[2],c[3],c[1],mat);
 }
 void grit(V p,float size,U mat){
   Frame f=strewn(p,some(0,1));
   V q[6];
   for(int i=0;i<6;i++){
     float s=size*some(.3f,.62f)*(i&1?1:-1);
     q[i]=f.at(i/2==0?s:size*some(-.14f,.14f),i/2==1?s*.6f:size*some(-.1f,.1f),i/2==2?s:size*some(-.14f,.14f));
   }
   for(int i=0;i<8;i++)m.tri(q[i&1],q[2+(i>>1&1)],q[4+(i>>2&1)],mat);
 }
 void stud(V p,V n,float r,U mat=DEEP_IRON){
   V x=unit(cross(n,fabsf(n.y)<.9f?Y:X))*r,y=cross(n,x),tip=p+n*(.75f*r);
   V q[4]={p+x,p+y,p-x,p-y};
   for(int i=0;i<4;i++)m.tri(q[i],q[(i+1)%4],tip,mat);
 }
 void bolt(V p,V n,float r,float high,U mat=DEEP_IRON){
   V x=unit(cross(n,fabsf(n.y)<.9f?Y:X)),y=cross(n,x),top=p+n*high;
   auto at=[&](int i){return x*(r*cosf(i*PI/3))+y*(r*sinf(i*PI/3));};
   for(int i=0;i<6;i++){m.quad(p+at(i),p+at(i+1),top+at(i+1),top+at(i),mat);m.tri(top,top+at(i),top+at(i+1),mat);}
 }
 void studs(V a,V b,V n,int count,float r,U mat=DEEP_IRON){for(int i=0;i<count;i++)stud(mix(a,b,(i+.5f)/count),n,r,mat);}

 template<class F,class K> void skin(int n,int k,U mat,F point,K keep,float back=0,U under=0){
   std::vector<V> p(size_t(n+1)*(k+1)),q(p.size());
   auto id=[&](int i,int j){return size_t(j)*(n+1)+i;};
   for(int j=0;j<=k;j++)for(int i=0;i<=n;i++)p[id(i,j)]=point(i,j);
   for(int j=0;j<=k;j++)for(int i=0;i<=n;i++)
     q[id(i,j)]=unit(cross(p[id(i,std::min(k,j+1))]-p[id(i,std::max(0,j-1))],p[id(std::min(n,i+1),j)]-p[id(std::max(0,i-1),j)]));
   auto cell=[&](int i,int j,float off,U skinMat,float side){
     size_t a=id(i,j),b=id(i,j+1),c=id(i+1,j+1),e=id(i+1,j);
     auto at=[&](size_t s){return p[s]-q[s]*off;};
     if(side>0){m.smoothTri(at(a),at(b),at(c),skinMat,q[a],q[b],q[c]);m.smoothTri(at(c),at(e),at(a),skinMat,q[c],q[e],q[a]);}
     else{m.smoothTri(at(a),at(c),at(b),skinMat,-q[a],-q[c],-q[b]);m.smoothTri(at(c),at(a),at(e),skinMat,-q[c],-q[a],-q[e]);}
   };
   for(int j=0;j<k;j++)for(int i=0;i<n;i++){
     if(!keep(i,j))continue;
     cell(i,j,0,mat,1);
     if(back<=0)continue;
     cell(i,j,back,under?under:mat,-1);
     auto lip=[&](int i0,int j0,int i1,int j1,bool open){
       if(!open)return;
       size_t a=id(i0,j0),b=id(i1,j1);
       m.quad(p[a],p[b],p[b]-q[b]*back,p[a]-q[a]*back,mat);
     };
     lip(i,j,i,j+1,i==0||!keep(i-1,j));lip(i+1,j+1,i+1,j,i==n-1||!keep(i+1,j));
     lip(i+1,j,i,j,j==0||!keep(i,j-1));lip(i,j+1,i+1,j+1,j==k-1||!keep(i,j+1));
   }
 }
 template<class W> void lathe(const Frame& f,std::initializer_list<Ring> profile,int n,U mat,W warp){
   const Ring* s=profile.begin();
   int count=int(profile.size());
   std::vector<V> p(size_t(count)*(n+1));
   for(int j=0;j<count;j++)for(int i=0;i<=n;i++){
     float a=2*PI*(i%n)/n;
     V q=warp(v(s[j].r*cosf(a),s[j].y,s[j].r*sinf(a)),a);
     p[size_t(j)*(n+1)+i]=f.at(q.x,q.y,q.z);
   }
   for(int j=0;j+1<count;j++){
     float dr=s[j+1].r-s[j].r,dy=s[j+1].y-s[j].y;
     auto out=[&](int i){float a=2*PI*i/n;return unit(f.turn(v(dy*cosf(a),-dr,dy*sinf(a))));};
     for(int i=0;i<n;i++){
       V a=p[size_t(j)*(n+1)+i],b=p[size_t(j+1)*(n+1)+i],c=p[size_t(j+1)*(n+1)+i+1],e=p[size_t(j)*(n+1)+i+1],u=out(i),w=out(i+1);
       if(s[j+1].r>1e-5f)m.smoothTri(a,b,c,mat,u,u,w);
       if(s[j].r>1e-5f)m.smoothTri(c,e,a,mat,w,w,u);
     }
   }
 }
 void lathe(const Frame& f,std::initializer_list<Ring> profile,int n,U mat){lathe(f,profile,n,mat,[](V p,float){return p;});}

 void rod(V a,V way,float length,float r=.013f,float droop=.5f,int steps=5){
   V p=a,u=unit(way);
   float turn=some(-.35f,.35f);
   for(int i=0;i<steps;i++){
     V q=p+u*(length/steps);
     hose(p,q,r,r,DEEP_IRON);
     p=q;
     u=unit(u-Y*(droop*some(.1f,.9f))+cross(u,Y)*turn*some(0,1));
   }
 }
 void joist(V a,V b,float high,float wide,float t=.02f){
   Frame f=along(a,b);
   float n=len(b-a);
   block(f,v(0,0,0),v(n,high-2*t,t),DEEP_IRON);
   for(int s:{-1,1})block(f,v(0,s*.5f*(high-t),0),v(n,t,wide),DEEP_IRON);
 }
 void bentJoist(V a,V b,V sway,float high,float wide,int steps=6){
   V last=a;
   for(int i=1;i<=steps;i++){
     float t=float(i)/steps;
     V p=mix(a,b,t)+sway*(t*t*(1.6f-.6f*t));
     joist(last,p+unit(p-last)*.012f,high,wide);
     last=p;
   }
 }
 void spar(V a,V b,float wide,float high,U mat=DEEP_TIMBER,float split=1){
   Frame f=along(a,b);
   float n=len(b-a);
   tint();
   lump(f,v(n,high,wide),mat,.03f);
   if(split<=0)return;
   for(int s:{-1,1}){
     int prongs=2+d.choose(2);
     for(int k=0;k<prongs;k++){
       float z=((k+.5f)/prongs-.5f)*wide,half=.5f*wide/prongs,reach=split*wide*some(.3f,1.8f);
       V tip=f.at(s*(.5f*n+reach),some(-.35f,.35f)*high,z+some(-.5f,.5f)*half);
       V q[4]={f.at(s*(.5f*n-.01f),.46f*high,z-half),f.at(s*(.5f*n-.01f),.46f*high,z+half),f.at(s*(.5f*n-.01f),-.46f*high,z+half),f.at(s*(.5f*n-.01f),-.46f*high,z-half)};
       for(int i=0;i<4;i++)m.tri(q[i],q[(i+1)%4],tip,mat);
     }
   }
 }
 void brick(const Frame& f,bool broken){
   tint();
   lump(f,v(broken?some(.08f,.16f):.225f,.068f,.107f),DEEP_BRICK,broken?.16f:.05f);
 }
 void pantile(const Frame& f){
   tint(.2f,.6f);
   auto p=[&](int i,float z,float r){float a=PI*(.12f+.76f*i/4);return f.at(r*cosf(a),r*sinf(a)-.045f,z);};
   for(int i=0;i<4;i++){
     m.quad(p(i,-.18f,.1f),p(i,.18f,.088f),p(i+1,.18f,.088f),p(i+1,-.18f,.1f),DEEP_BRICK);
     m.quad(p(i+1,-.18f,.084f),p(i+1,.18f,.072f),p(i,.18f,.072f),p(i,-.18f,.084f),DEEP_BRICK);
     m.quad(p(i,-.18f,.084f),p(i,-.18f,.1f),p(i+1,-.18f,.1f),p(i+1,-.18f,.084f),DEEP_BRICK);
   }
 }
 void can(const Frame& f,float r,float h){
   tint();
   float crush=some(0,.5f),turn=some(0,6);
   lathe(f,{{0,.012f},{r*.9f,.012f},{r,0},{r,.5f*h},{r,h},{r*.9f,h-.01f},{.88f*r,.3f*h},{0,.3f*h}},9,DEEP_PLATE,[&](V p,float a){
     float k=1-crush*sat(p.y/h)*(.5f+.5f*cosf(a-turn));return v(p.x*k,p.y*(1-.3f*crush*sat(cosf(a-turn))),p.z*k);});
 }
 void bottle(const Frame& f,float h){
   tint();
   lathe(f,{{0,0},{.036f,0},{.037f,.55f*h},{.014f,.75f*h},{.013f,.97f*h},{.017f,h},{0,h}},8,DEEP_GLASS);
 }
 void bucket(const Frame& f,float r){
   tint();
   float dent=some(0,.24f),turn=some(0,6);
   auto warp=[&](V p,float a){float k=1-dent*ease(.5f,1,cosf(a-turn));return v(p.x*k,p.y,p.z*k);};
   lathe(f,{{0,.02f},{.72f*r,0},{.75f*r,.02f},{.96f*r,1.55f*r},{1.05f*r,1.56f*r},{1.05f*r,1.62f*r},{.95f*r,1.62f*r},{.72f*r,.05f},{0,.05f}},16,DEEP_PLATE,warp);
   V last=f.at(-r,1.5f*r,0);
   for(int i=1;i<=8;i++){float a=PI*i/8;V p=f.at(-r*cosf(a),1.5f*r-.2f*r*sinf(a),1.05f*r*sinf(a));hose(last,p,.006f,.006f,DEEP_IRON);last=p;}
 }
 void sack(const Frame& f,V half){
   tint(.05f,.4f);
   constexpr int around=10,rings=5;
   float sag=some(.1f,.3f),key=some(0,6);
   auto p=[&](int i,int j){
     float a=2*PI*(i%around)/around,b=PI*j/rings-PI/2;
     float cb=copysignf(powf(fabsf(cosf(b)),.45f),cosf(b)),sx=copysignf(powf(fabsf(sinf(b)),.8f),sinf(b));
     float y=copysignf(powf(fabsf(sinf(a)),.7f),sinf(a))*cb,z=copysignf(powf(fabsf(cosf(a)),.6f),cosf(a))*cb;
     float k=1+.07f*sinf(3*a+key+2.3f*j)+.05f*sinf(5*b+key);
     return f.at(half.x*sx,half.y*y*k*(1-sag*sx*sx),half.z*z*k*(1-.25f*powf(fabsf(sx),4)));
   };
   skin(around,rings,DEEP_RAG,p,[](int,int){return true;});
 }
 void cloth(const Frame& f,float w,float l,float lift,float seedLow=0,float seedHigh=.86f){
   m.seed=some(seedLow,seedHigh);
   float key=some(0,40);
   auto p=[&](int i,int j){
     float u=i/9.f-.5f,q=j/9.f-.5f;
     float e=field(9*u+key,9*q,3)-.5f;
     float y=lift*(field(3.1f*u+key,3.1f*q+key,7)*sat(1.7f-3*(u*u+q*q)))+.35f*lift*fabsf(sinf(7*u+5*q+key+3*e));
     return f.at(w*(u+.06f*e),y,l*(q+.07f*sinf(5*u+key)));
   };
   skin(9,9,DEEP_RAG,p,[&](int i,int j){return field(i*.8f+key,j*.8f+key,11)>.13f;});
 }
 void leaf(const Frame& f,float w,float l){
   float curl=some(-.3f,.3f),fold=some(-.5f,.5f);
   auto p=[&](int i,int j){float u=i-.5f,q=j/2.f-.5f;return f.at(w*u,w*(curl*q*q*2+fold*u*q*.5f),l*q);};
   for(int j=0;j<2;j++)m.quad(p(0,j),p(0,j+1),p(1,j+1),p(1,j),DEEP_RAG);
 }
 void insulator(V a,V b,float r){
   m.seed=.35f;
   Frame f=facing(a,Y);
   V u=unit(b-a);
   f.y=u;f.x=unit(cross(u,fabsf(u.y)<.9f?Y:X));f.z=cross(f.x,f.y);
   float n=len(b-a);
   lathe(f,{{0,0},{.35f*r,0},{.4f*r,.12f*n},{r,.2f*n},{.95f*r,.27f*n},{.4f*r,.34f*n},{.4f*r,.44f*n},{r,.52f*n},{.95f*r,.59f*n},{.4f*r,.66f*n},{.4f*r,.76f*n},{.86f*r,.84f*n},{.3f*r,.94f*n},{0,n}},8,DEEP_TILE);
 }
};
}
