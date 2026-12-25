#pragma once
#include "wardrobe.h"
#include <array>

namespace wardrobe {
struct Course {
 std::array<V,5> knot;
 std::array<float,5> reach{};
 int last;float bend;
 Course(std::initializer_list<V> points,float round):last(int(points.size())-1),bend(round){
   int i=0;
   for(V p:points){
     knot[i]=p;
     if(i)reach[i]=reach[i-1]+len(p-knot[i-1]);
     ++i;
   }
 }
 float mark(int i)const{return reach[i]/reach[last];}
 V at(float u)const{
   float d=u*reach[last];
   int i=1;
   while(i<last&&d>reach[i])++i;
   V p=mix(knot[i-1],knot[i],(d-reach[i-1])/(reach[i]-reach[i-1]));
   for(int j:{i-1,i}){
     float a=j>0&&j<last?(d-reach[j])/bend:1;
     if(fabsf(a)>=1)continue;
     V in=knot[j]+unit(knot[j-1]-knot[j])*bend,out=knot[j]+unit(knot[j+1]-knot[j])*bend;
     float w=.5f+.5f*a;
     p=mix(mix(in,knot[j],w),mix(knot[j],out,w),w);
   }
   return p;
 }
};
inline float crest(float x){float a=.5f+.5f*cosf(x);return 1.85f*a*a*sqrtf(a)-.60f;}
inline float bell(float x){return expf(-x*x);}
inline float creases(float u,float phi,float c,float joint,float slack,float key){
 float around=bell((u-joint)/.115f);
 float pinch=around*sat(.35f-c)*crest(61*(u-joint)+1.7f*sinf(phi+key)+key);
 float pull=(1-.7f*around*sat(c))*crest(2*phi+13*u+2.3f*sinf(7*u+key)+key)*(.5f+.5f*sinf(9*u+3*key));
 float slump=ease(.72f,.97f,u)*crest(74*u+1.9f*sinf(phi+2*key));
 return .215f*pinch+slack*(.125f*pull+.125f*slump)+.05f*around*sat(c);
}
struct Form : Wardrobe {
 V hinge(V a,V b,V pole,float upper,float lower){
   V line=unit(b-a);
   float length=fmaxf(.001f,len(b-a));
   float along=(length*length+upper*upper-lower*lower)/(2*length);
   V radial=unit(pole-line*dot(pole,line));
   return a+line*along+radial*sqrtf(fmaxf(.00012f,upper*upper-along*along));
 }
 V rotate(V p)const{return v(cs*p.x+sn*p.z,p.y,cs*p.z-sn*p.x);}
 void creased(V a,V b,V c,U mat,V na,V nb,V nc){
   if(len(cross(b-a,c-a))<1.e-9f){
     const V edge=len(b-a)>len(c-a)?b-a:c-a,open=unit(cross(edge,na)+Y*1.e-6f)*.0005f;
     b=b+open;c=c-open;
   }
   if(len(na+nb+nc)<1.2f){
     V lie=unit(cross(b-a,c-a))*1.5f;
     na=unit(na+lie);nb=unit(nb+lie);nc=unit(nc+lie);
   }
   m.smoothTri(a,b,c,mat,na,nb,nc);
 }
 template<int N,class Sample>
 void loft(int last,U mat,Sample sample,bool closed=true){
   static_assert(N>=3,"Closed surface needs at least three vertices per ring");
   using Ring=std::array<V,N>;
   Ring row[3],pos[2],nor[2];
   auto scan=[&](int j){
     for(int i=0;i<N;i++){
       float phi=2*PI*i/N;
       row[j%3][i]=sample(j,phi,sinf(phi),cosf(phi));
     }
   };
   scan(0);
   for(int j=0;j<=last;++j){
     if(j<last)scan(j+1);
     auto& r=row[j%3];
     auto& above=row[(j<last?j+1:j)%3];
     auto& below=row[(j?j-1:j)%3];
     auto& a=pos[j%2];auto& u=nor[j%2];
     auto& b=pos[1-j%2];auto& w=nor[1-j%2];
     V mid=rgb(0);
     for(int i=0;i<N;i++){
       V side=r[(i+1)%N]-r[(i+N-1)%N];
       V up=above[i]-below[i];
       u[i]=rotate(unit(cross(side,up)));
       a[i]=world(r[i]);
       mid=mid+r[i];
     }
     mid=world(mid/float(N));
     for(int i=0;i<N;i++){
       int k=(i+1)%N;
       if(j){
         creased(b[i],b[k],a[k],mat,w[i],w[k],u[k]);
         creased(a[k],a[i],b[i],mat,u[k],u[i],w[i]);
       }
       if(closed&&j==0)m.tri(mid,a[k],a[i],mat);
       if(closed&&j==last)m.tri(mid,a[i],a[k],mat);
     }
   }
 }

 template<class Sample>
 void sheet(int rows,int columns,U mat,Sample sample){
   const int stride=columns+1;
   std::vector<V> at((rows+1)*stride),facing(at.size());
   for(int j=0;j<=rows;j++)for(int i=0;i<=columns;i++)at[j*stride+i]=sample(float(j)/rows,float(i)/columns);
   auto p=[&](int j,int i){return at[(j<0?0:j>rows?rows:j)*stride+(i<0?0:i>columns?columns:i)];};
   for(int j=0;j<=rows;j++)for(int i=0;i<=columns;i++)
     facing[j*stride+i]=rotate(unit(cross(p(j,i+1)-p(j,i-1),p(j+1,i)-p(j-1,i))));
   for(V& q:at)q=world(q);
   for(int j=0;j<rows;j++)for(int i=0;i<columns;i++){
     int a=j*stride+i,b=a+1,c=a+stride,d=c+1;
     creased(at[a],at[b],at[d],mat,facing[a],facing[b],facing[d]);
     creased(at[d],at[c],at[a],mat,facing[d],facing[c],facing[a]);
   }
 }
 template<int N,class Shape>
 void limb(const Course& path,int rings,V pole,U mat,Shape radius){
   loft<N>(rings,mat,[&](int j,float phi,float s,float c){
     float u=float(j)/rings;
     V axis=unit(path.at(fminf(1,u+.02f))-path.at(fmaxf(0,u-.02f)));
     V across=unit(cross(axis,pole)),outward=cross(across,axis);
     return path.at(u)+(across*s+outward*c)*radius(u,phi,s,c);
   });
 }

 template<int N=10>
 void oval(V centre,V right,V up,V front,U mat,int bands=6){
   loft<N>(bands,mat,[&](int j,float,float s,float c){
     float a=1.264f*(2.f*j/bands-1);
     return centre+up*sinf(a)+(right*s+front*c)*cosf(a);
   });
 }
 template<int N=10>
 void bead(V centre,V dimensions,U mat){
   oval<N>(centre,X*dimensions.x,Y*dimensions.y,Z*dimensions.z,mat);
 }
 template<int N=12>
 void sleeve(V a,V b,float r,float end,U mat,float pressure,float pitch,float depth=1){
   V axis=unit(b-a),back=unit(cross(X,axis)),across=cross(axis,back);

   loft<N>(10,mat,[&](int j,float phi,float s,float c){
     float u=j*.1f;
     float fold=.42f*sinf(4*phi+pitch+2*u)+.27f*cosf(7*phi-pitch+3*u);
     float ripple=(.19f+.81f*pressure)*sinf(23*u+1.79f*c+3.1f*s+pitch);
     float scale=1+.101f*sinf(PI*u)+.079f*fold+.083f*ripple;
     float radius=mix(r,end,u)*scale;
     return mix(a,b,u)+across*(s*radius)+back*(c*radius*depth);
   });
 }
 void cord(V a,V b,float r,U mat){
   m.tube(world(a),world(b),r*height,r*height,mat,7);
 }

 void boot(V ankle,V knee,float leather,float pitch){
   m.seed=leather;
   V shin=unit(knee-ankle);
   sleeve(ankle-Y*.021f,ankle+shin*.091f,.028f,.033f,BOOT,.77f,pitch);
   sleeve(ankle+shin*.074f,ankle+shin*.096f,.036f,.036f,BOOT,0,pitch);
   struct Last{float y,width,heel,nose;};
   constexpr Last last[]={
    {-.049f,.033f,-.044f,.105f},{-.043f,.035f,-.045f,.106f},
    {-.038f,.035f,-.044f,.105f},{-.028f,.032f,-.043f,.102f},
    {-.018f,.031f,-.041f,.097f},{-.009f,.029f,-.038f,.067f},
    {.007f,.028f,-.032f,.037f},{.021f,.027f,-.026f,.031f}};
   auto lastPoint=[&](int j,float s,float c){
      const auto& a=last[j];
      float l=1+.106f*c+.18f*c*c;
      return ankle+v(a.width*s*l,a.y,mix(a.heel,a.nose,.5f+.5f*c));
   };
   loft<16>(2,BOOT,[&](int j,float,float s,float c){return lastPoint(j,s,c);});
   m.seed=.73f*leather+.12f;
   loft<16>(5,BOOT,[&](int j,float,float s,float c){return lastPoint(j+2,s,c);},false);
   for(int i=0;i<3;i++){
     V p=ankle+v(0,-.004f+i*.009f,.053f-i*.009f);
     cord(p-X*.019f,p+X*.019f,.0022f,INK);
   }
 }
};
}
