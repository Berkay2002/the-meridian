#pragma once
#include "mesh.h"
#include "trade_layout.h"
#include <array>
#include <initializer_list>

namespace trade {
struct Knot{float r,y;};
struct Kit{
 Mesh& m;
 Stand s;
 int side,index;
 Dice d;
 Kit(Mesh& mesh,int i,int sd,int salt):m(mesh),s(stand(i,sd)),side(sd),index(i),d{keyOf(i,sd,salt)}{}

 V at(float u,float y,float z)const{return place(s,side,u,y,z);}
 V street()const{return X*float(-side);}
 float swing(float a){return a*(2*d()-1);}
 void ware(Ware kind,float tone){m.seed=float(kind)+.02f+.96f*sat(tone);}
 void glow(Part part,int id){m.seed=code(part,id);}
 void slab(V o,V x,V y,V z,U mat=TRADE_WARE){
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);
   m.panel(o-y,x,z,mat);m.panel(o+z,x,y,mat);m.panel(o-z,y,x,mat);
 }
 void box(V o,float du,float dy,float dz,float turn=0){m.box(o,v(du,dy,dz),TRADE_WARE,turn);}
 void bar(V a,V b,float w){m.beam(a,b,w,TRADE_WARE);}
 void pipe(V a,V b,float r,float end,int n=8){m.tube(a,b,r,end,TRADE_WARE,n);}
 void cord(V a,V b,float droop,float r,int steps=5,int n=4){
   auto p=[&](int k){float t=float(k)/steps;return mix(a,b,t)-Y*(4*droop*t*(1-t));};
   for(int k=0;k<steps;k++)m.tube(p(k),p(k+1),r,r,TRADE_WARE,n);
 }
 void turned(V o,V axis,const Knot* knots,int count,int n,U mat=TRADE_WARE){
   V x=unit(cross(axis,fabsf(axis.y)<.9f?Y:X)),z=cross(axis,x);
   auto spoke=[&](int i){float a=2*PI*i/n;return x*cosf(a)+z*sinf(a);};
   auto slope=[&](int k){
     int a=k?k-1:0,b=k+1<count?k+1:k;
     return unit(v(knots[b].y-knots[a].y,knots[a].r-knots[b].r,0));
   };
   for(int k=0;k+1<count;k++){
     V lo=slope(k),hi=slope(k+1);
     for(int i=0;i<n;i++){
       V p=spoke(i),q=spoke(i+1);
       V a=o+axis*knots[k].y,b=o+axis*knots[k+1].y;
       V na=p*lo.x+axis*lo.y,nb=q*lo.x+axis*lo.y,nc=q*hi.x+axis*hi.y,nd=p*hi.x+axis*hi.y;
       if(knots[k].r>0)m.smoothTri(a+p*knots[k].r,b+q*knots[k+1].r,a+q*knots[k].r,mat,na,nc,nb);
       if(knots[k+1].r>0)m.smoothTri(a+p*knots[k].r,b+p*knots[k+1].r,b+q*knots[k+1].r,mat,na,nd,nc);
     }
   }
 }
 void turned(V o,std::initializer_list<Knot> knots,int n=10){turned(o,Y,knots.begin(),int(knots.size()),n);}
 void turned(V o,V axis,std::initializer_list<Knot> knots,int n=10){turned(o,axis,knots.begin(),int(knots.size()),n);}
 void disc(V o,float r,int n=10){
   for(int i=0;i<n;i++){
     float a=2*PI*i/n,b=2*PI*(i+1)/n;
     m.tri(o,o+v(cosf(b)*r,0,sinf(b)*r),o+v(cosf(a)*r,0,sinf(a)*r),TRADE_WARE);
   }
 }
 void ball(V c,float r,float squash=1,int n=7){
   turned(c,{{.77f*r,-.64f*r*squash},{r,0},{.71f*r,.71f*r*squash},{0,r*squash}},n);
 }
 void heap(V o,float du,float dz,float r,int layers,Ware kind,float tone,float spread,float squash=1){
   int nu=int(du/(2.07f*r)),nz=int(dz/(2.07f*r));
   for(int k=0;k<layers;k++)for(int i=0;i<nu-k;i++)for(int j=0;j<nz-k;j++){
     if(k&&d()<.17f*k)continue;
     float x=(i-.5f*(nu-k-1))*2.07f*r+swing(.17f*r),z=(j-.5f*(nz-k-1))*2.07f*r+swing(.17f*r);
     ware(kind,tone+swing(spread));
     float size=r*(.87f+.21f*d());
     ball(o+v(x,.71f*r+1.31f*r*k,z),size,squash,6);
   }
 }
 void tray(V o,float du,float dz,float h,Ware kind,float tone){
   ware(kind,tone);
   box(o+Y*.011f,du,.022f,dz);
   for(int e:{-1,1}){
     ware(kind,tone+swing(.13f));
     box(o+v(e*.5f*du,.5f*h,0),.021f,h,dz);
     box(o+v(0,.5f*h,e*.5f*dz),du,h,.021f);
   }
 }
 void crate(V o,float du,float h,float dz,float tone,float turn=0){
   V x=v(cosf(turn),0,-sinf(turn)),z=v(sinf(turn),0,cosf(turn));
   ware(TIMBER,tone);
   slab(o+Y*.03f,x*(.48f*du),Y*.013f,z*(.48f*dz));
   for(int a:{-1,1})for(int b:{-1,1})slab(o+x*(a*(.5f*du-.03f))+z*(b*(.5f*dz-.03f))+Y*(.5f*h),x*.021f,Y*(.5f*h),z*.021f);
   for(int j=0;j<3;j++){
     ware(TIMBER,tone+swing(.27f));
     float y=h*(.18f+.32f*j);
     for(int e:{-1,1}){
       slab(o+x*(e*.5f*du)+Y*y,x*.009f,Y*(.117f*h),z*(.5f*dz));
       slab(o+z*(e*.5f*dz)+Y*y,x*(.5f*du),Y*(.117f*h),z*.009f);
     }
   }
 }
 void price(V o,float tall=.27f){
   ware(IRONWORK,.4f);
   bar(o,o+Y*tall,.013f);
   ware(CARD,d());
   V face=unit(street()+v(0,.37f,-.71f)),x=unit(cross(Y,face)),y=cross(face,x);
   slab(o+Y*(tall+.05f),x*.093f,y*.067f,face*.006f);
 }
 void jar(V o,float r,float h,Ware kind,float tone,int n=9){
   ware(kind,tone);
   turned(o,{{.83f*r,0},{r,.13f*h},{r,.68f*h},{.73f*r,.84f*h},{.71f*r,.9f*h}},n);
   ware(d()<.5f?BRASSWARE:TIMBER,d());
   turned(o+Y*(.89f*h),{{.79f*r,0},{.79f*r,.11f*h},{0,.13f*h}},n);
 }
 void bottle(V o,float r,float h,float tone){
   ware(GLAZE,tone);
   turned(o,{{r,0},{r,.54f*h},{.36f*r,.73f*h},{.31f*r,.95f*h}},8);
   ware(IRONWORK,.8f);
   turned(o+Y*(.94f*h),{{.39f*r,0},{.39f*r,.06f*h},{0,.065f*h}},8);
 }
 void bowl(V o,float r,float tone,int stack=1,int n=12){
   for(int k=0;k<stack;k++){
     ware(GLAZE,tone+.07f*(k%3));
     V p=o+Y*(.31f*r*k)+v(swing(.05f*r),0,swing(.05f*r));
     turned(p,{{.41f*r,0},{.47f*r,.11f*r},{.83f*r,.43f*r},{r,.77f*r},{.93f*r,.77f*r},{.61f*r,.36f*r},{0,.27f*r}},n);
   }
 }
 void sack(V o,float r,float h,float tone){
   ware(LINEN,tone);
   turned(o,{{.83f*r,0},{1.04f*r,.21f*h},{r,.61f*h},{.89f*r,.91f*h},{.97f*r,h},{.81f*r,.96f*h}},11);
 }
 void cup(V o,float r,float tone){
   ware(GLAZE,tone);
   turned(o,{{.67f*r,0},{r,1.7f*r},{.88f*r,1.7f*r},{.61f*r,.4f*r},{0,.38f*r}},8);
 }
};
}
