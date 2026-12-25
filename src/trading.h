#pragma once
#include "mesh.h"

namespace traders {
constexpr float counterTop=1.31f,innerEdge=1.13f,outerEdge=2.43f;
inline bool teaBell(int index,int side){return (side<0&&index==6)||(side>0&&index==10);}
inline U stockKind(int index,int side){return teaBell(index,side)?0:hash32(3148*index+side)%5;}
inline V worktop(Stand shop,int side,int row){
 return shop.p+v(-1.83f*side,counterTop,row*shop.length*.102f);
}
inline bool weighedHere(int index,int side,int row){return index==5&&side>0&&row==3;}
inline float settle(float t){
 auto spring=[](float q){
   return q<=0?0:expf(-q*10)*sinf(41*q)*ease(0,.026f,q);
 };
 return spring(t-87.761f)+.486f*spring(t-87.091f)+.237f*spring(t-88.302f);
}
inline V scales(float t){
 return worktop(stand(5,1),1,3)+Y*(.394f-.082f*settle(t));
}
inline void basket(Mesh& m,float t){
  V p=scales(t);
  m.seed=.237f;
  m.drum(p-Y*.214f,.211f,.051f,.047f,BRASS,16);
  m.drum(p-Y*.039f,.046f,.109f,.149f,BRONZE,16);
  m.drum(p,.108f,.136f,.243f,BRASS,20);
  m.drum(p+Y*.104f,.013f,.249f,.252f,BRONZE,20);
  for(int i=0;i<5;i++){
    float a=2*PI*i/5;
    V q=p+v(.131f*sinf(a),.109f,.131f*cosf(a));
    m.seed=.263f+i*.022f;
    m.drum(q,.074f,.039f,.076f,PRODUCE,12);
    m.drum(q+Y*.071f,.072f,.076f,.046f,PRODUCE,12);
    m.drum(q+Y*.139f,.037f,.014f,.004f,BOOT,6);
  }
}
struct Booth {
 Mesh& m;Stand shop;int side,index;
 V pt(float across,float up,float z)const{return shop.p+v(across*side,up,z);}
 void bell(){
   V cup=counterBell(shop,side),rod=counterLamp(shop,side)+Z*(.24f*shop.length);
   m.tube(rod,cup+Y*.23f,.028f,.037f,INK,7);
   m.drum(cup,.132f,.167f,.121f,BRONZE,10);
   m.drum(cup+Y*.126f,.11f,.125f,.044f,BRASS,10);
   m.drum(cup-Y*.026f,.034f,.17f,.17f,BRASS,10);
   m.drum(cup-Y*.125f,.178f,.031f,.016f,INK,8);
   m.drum(cup-Y*.142f,.064f,.059f,.052f,BRONZE,8);
 }
 void standScale(V q){
   m.seed=.322f;
   m.box(q+Y*.124f,v(.503f,.102f,.432f),BRONZE);
   m.box(q+Y*.19f,v(.452f,.059f,.391f),INK);
   m.drum(q+Y*.182f,.087f,.172f,.111f,ALLOY);
   V lens=q+v(-.21f,.197f,-.027f);
   m.box(lens,v(.061f,.081f,.271f),INK);
   for(int k=-2;k<=2;k++)
     m.box(lens+v(-.033f,0,k*.041f),v(.008f,.032f,.018f),k==-2?RED:WARM);
   V post=q+X*.296f;
   m.drum(post+Y*.074f,.962f,.034f,.028f,BRONZE);
   m.box(post+Y*.971f,v(.159f,.177f,.299f),INK);
   m.box(post+Y*.971f-X*.084f,v(.018f,.089f,.222f),SMOKEGLASS);
 }
 void grille(float time){
   V bank=condenserBank();
   float pitch=shop.length*.301f/15;
   for(int j=0;j<15;j++){
     float dt=time-condenserStrike(j);
     float angle=.013f-(.475f+.011f*j)*ease(-.097f,0,dt)+.049f*ease(0,.061f,dt);
     angle*=ease(98,97,time);
     V a=bank+Z*((j-7)*pitch);
     V b=(Y*sinf(angle)+Z*cosf(angle))*(pitch*.483f);
     V c=(Y*cosf(angle)-Z*sinf(angle))*.007f;
     m.panel(a+c,X*1.13f,b,j%3?CLADDING:WEATHERED);
     m.panel(a-c,X*1.13f,b,BRONZE);
     m.panel(a-b,c,X*1.13f,BRONZE);
     m.panel(a+b,c,X*1.13f,INK);
     for(int s:{-1,1})m.panel(a+X*(1.13f*s),b,c,INK);
   }
 }
 void refrigeration(V c,int k){
   V s=X*float(side);
   float depth=shop.length*.35f;
   m.box(c+Y*.175f,v(2.4f,.42f,depth),WEATHERED);
   m.box(c+Y*.452f,v(2.31f,.164f,depth-.213f),INK);
   for(int j:{-1,1}){
     m.box(c+Y*.579f+s*(1.17f*j),v(.116f,.387f,depth),CLADDING);
     m.box(c+Y*.579f+Z*(depth*.471f*j),v(2.39f,.39f,.176f),CLADDING);
     m.box(c+Y*.041f+Z*(depth*.387f*j),v(2.73f,.167f,.18f),BRONZE);
     for(int f:{-1,1}){
       V lug=c+Y*.79f+Z*(depth*.462f*j)+s*(1.15f*f);
       m.drum(lug,.059f,.073f,.065f,BOOT,6);
     }
   }
   if(k<0&&side>0&&index==10){
     for(int j=-4;j<=4;j++)m.box(c+Y*.549f+X*(.218f*j),v(.101f,.052f,depth-.42f),SIGN_TUBE);
   }else{
     for(int j=-5;j<=5;j++){
       V a=c+Y*.636f+Z*(j*.027f*shop.length);
       m.box(a,v(2.28f,.118f,.119f),INK);
       m.box(a+Y*.081f-Z*.04f,v(2.27f,.045f,.064f),CLADDING);
     }
   }
   auto onRoof=[&](float down,float z,float lift){return c-s*down+Y*(lift-.148f*down)+Z*z;};
   m.box(onRoof(1.93f,0,.12f),v(.31f,.24f,.52f),WEATHERED);
   m.box(onRoof(1.93f,0,.255f),v(.37f,.034f,.58f),CLADDING);
   for(int j=-1;j<2;j++)m.tube(onRoof(1.15f,.14f*j,.13f),onRoof(1.79f,.14f*j,.13f),.034f,.034f,ALLOY,10);
   m.box(onRoof(1.47f,0,.13f),v(.071f,.094f,.43f),INK);
 }
};
}
