#pragma once
#include "mesh.h"
#include <algorithm>

namespace cityworks {
inline bool pairedSite(V p,float height,int style,int lod){
 if(style!=1&&style!=5)return false;
 if(height<1190||fabsf(p.x)>4270||p.z< -3900||p.z>3920)return false;
 return !lod||((int(fabsf(p.x)*31)^int(p.z*17))&1);
}

struct Conservatory{
 Mesh& m;
 V p,east,north;
 float yaw,r,rise;
 int lod;
 Dice d;
 Conservatory(Mesh& dst,V start,float width,float height,float angle,int detail,Dice site):
     m(dst),p(start),east(v(cosf(angle),0,-sinf(angle))),north(cross(east,Y)),
     yaw(angle),r(width),rise(height),lod(detail),d(site){}
 V at(float x,float y,float z)const{return p+east*(x*r)+north*(z*r)+Y*(y*rise);}
 void part(float x,float y,float z,float w,float h,float depth,U mat){
    m.box(at(x,y,z),v(r*w,rise*h,depth*r),mat,yaw);
 }
 void bar(float x,float y,float z,float u,float v,float w,float size,U mat){
    m.beam(at(x,y,z),at(u,v,w),r*size,mat);
 }
 void section(float x,float y,float z,float width,float depth,float top,float end,float shear,U mat){
    V base=at(x,y,z),cap=at(x+shear,top,z);
    int n=lod?12:24;
    auto edge=[&](float a){
       auto bend=[](float v){return fabsf(v)<1.e-5f?0.f:copysignf(powf(fabsf(v),.538f),v);};
       return (east*(width*bend(cosf(a)))+north*(depth*bend(sinf(a))))*r;
    };
    for(int j=0;j<n;j++){
       V a=edge(2*PI*j/n),b=edge(2*PI*((j+1)%n)/n);
       m.quad(base+a,cap+a*end,cap+b*end,base+b,mat);
       m.tri(cap,cap+b*end,cap+a*end,mat);
       m.tri(base,base+a,base+b,mat);
    }
 }
 void roof(float x,float y,float z,float a,float depth,float height){
    int n=lod?8:16,bays=lod?3:7;
    auto arch=[&](int i,float side){
       float q=i*PI/n;
       return at(x+a*cosf(q),y+height*sinf(q),z+side*depth);
    };
    part(x,y-.009f,z,2.1f*a,.019f,2.04f*depth,LOUVRE);
    for(int k=0;k<n;k++){
       m.quad(arch(k,-1),arch(k+1,-1),arch(k+1,1),arch(k,1),k<n/4||k>=n*3/4?CUPOLA_COPPER:CUPOLA_GLASS);
       for(int s:{-1,1}){
          V apex=at(x,y,z+depth*s);
          m.tri(apex,arch(k,float(s)),arch(k+1,float(s)),SMOKEGLASS);
       }
       for(int i=0;i<=bays;i++){
          float w=2.f*i/bays-1.f;
          m.beam(arch(k,w),arch(k+1,w),r*(i==0||i==bays?.037f:.017f),i%3?BASALT:BRONZE);
       }
    }
    for(int s:{-1,1})for(int j=-2;j<=2;j++){
       float u=.34f*j;
       float h=height*sqrtf(1-u*u);
       part(x+a*u,y+.5f*h,z+s*depth,.021f,h,.034f,WEATHERED);
    }
    part(x,y+height,z,.044f,.017f,depth*2.08f,BRONZE);
 }
 void ear(float x,float y,float z,float w,float height){
    m.drum(at(x,y,z),rise*height*.43f,w*r,w*r*.7f,LOUVRE,12);
    m.drum(at(x,y+height*.43f,z),rise*height*.32f,w*r*.6f,w*r*.42f,BRONZE,10);
    m.drum(at(x,y+height*.75f,z),rise*height*.25f,w*r*.33f,w*r*.16f,CLADDING,8);
    m.box(at(x,y+height,z),rgb(fmaxf(.61f,r*w*.48f)),BEACON);
 }
 void frame(float x,float depth,float width,float top,float shear,U wall){
    section(x,0,0,width,depth,top,.89f,shear,BAY_GLASS);
    int storeys=lod?4:std::max(4,int(rise*top/44.f));
    for(int j=1;j<=storeys;j++){
       float u=float(j)/storeys;
       float w=(1.03f-.11f*u),c=x+u*shear;
       float y=top*u,band=fminf(top/(storeys*6),.007f);
       section(c,y-band,0,w*width,w*depth,y,1,0,j%3?BASALT:BRONZE);
       if(!lod&&j%3==0)
          section(c,y-2.7f*band,0,w*width,w*depth,y-band,1.022f,0,LOUVRE);
    }
    for(int face:{-1,1}){
       for(int sign:{-1,1}){
          float offset=sign*.74f*width;
          bar(x+offset,-.024f,face*.901f*depth,x+shear+offset*.89f,top,face*.798f*depth,.065f,wall);
          bar(x+sign*width,.01f,face*.58f*depth,x+shear+sign*width*.89f,top,face*.474f*depth,.041f,BRONZE);
       }
       if(!lod){
          for(int j=-2;j<=2;j++){
             float dx=width*.214f*j;
             bar(x+dx,0,depth*face,x+shear+dx*.89f,top,.89f*depth*face,j?.017f:.038f,j?BASALT:wall);
          }
       }
    }
    section(x+shear,top,0,width*.967f,depth*.96f,top+.011f,.996f,0,LOUVRE);
    section(x+shear,top+.011f,0,width,depth,top+.017f,.981f,0,wall);
    section(x+shear,top+.017f,0,width*.94f,depth*.94f,top+.022f,.98f,0,WEATHERED);
 }
 void suspended(int side){
    float wing=.667f+.103f*d();
    float span=.89f+.11f*d();
    float sx=.445f*side;
    U stone=d()>.36f?TRAVERTINE:WEATHERED;
    frame(sx,.676f*span,.36f,.886f,.117f*side,stone);
    frame(-sx,.512f,.305f,wing,-.081f*side,CLADDING);
    roof(.562f*side,.908f,0,.276f,.487f*span,.074f);
    roof(-.526f*side,wing+.022f,0,.247f,.346f,.057f);
    float bridge=wing*.764f;
    part(0,bridge,0,.78f,.101f,.611f,SMOKEGLASS);
    part(0,bridge+.054f,0,.82f,.014f,.684f,BRONZE);
    part(0,bridge-.052f,0,.82f,.019f,.712f,LOUVRE);
    for(int s:{-1,1}){
       float outside=s*.327f;
       for(int j=0;j<7;j++){
          float dx=(j-3)*.092f;
          bar(dx,bridge-.051f,outside,dx,bridge+.063f,outside,.023f,CLADDING);
       }
       for(int h:{-1,1}){
          bar(.31f*h,bridge-.217f,outside,.109f*h,bridge-.046f,outside,.052f,BRONZE);
          bar(.335f*h,bridge-.109f,outside,.036f*h,bridge-.057f,outside,.042f,stone);
          bar(.28f*h,.04f,outside,.052f*h,.226f,outside,.041f,BASALT);
       }
    }
    section(0,.01f,0,.337f,.628f,.218f,.76f,0,LOUVRE);
    section(0,.212f,0,.294f,.493f,.251f,.954f,0,CUPOLA_COPPER);
    roof(0,.251f,0,.203f,.431f,.081f);
    ear(.569f*side,.896f,.53f*span,.055f,.179f);
    for(int h:{-1,1}){
       float z=.18f*h;
       bar(-.761f*side,.147f,z,-.913f*side,wing*.884f,z,.062f,WEATHERED);
       part(-.888f*side,wing*.879f,z,.147f,.104f,.151f,CLADDING);
       part(-.89f*side,wing*.847f,z,.164f,.018f,.174f,BRONZE);
    }
 }
 void terraces(int side){
    float offset=.12f*d();
    float spine=side*(.291f+offset);
    frame(spine,.57f,.396f,.819f,-.076f*side,WEATHERED);
    section(spine-.076f*side,.84f,0,.287f,.442f,.955f,.762f,-.061f*side,SMOKEGLASS);
    section(spine-.137f*side,.951f,0,.237f,.346f,.98f,.84f,0,CUPOLA_COPPER);
    for(int k=0;k<3;k++){
       float x=-(.151f+.231f*k)*side;
       float height=.677f-.182f*k+(.047f*d()-.023f);
       float width=.298f-.037f*k,depth=.689f-.043f*k;
       float lean=-side*.061f*(2-k);
       U wall=k==1?BRONZE:CLADDING;
       section(x,0,0,width,depth,height,.921f,lean,k==1?BAY_GLASS:SMOKEGLASS);
       float cx=x+lean;
       section(cx,height-.041f,0,width,.951f*depth,height-.018f,1.076f,0,LOUVRE);
       section(cx,height-.021f,0,width*1.11f,depth,height+.004f,.983f,0,wall);
       section(cx,height+.004f,0,width,depth*.96f,height+.016f,.97f,0,BASALT);
       for(int z:{-1,1}){
          for(int j=-1;j<=1;j++){
             float dx=width*.524f*j;
             bar(x+dx,0,z*depth,cx+.92f*dx,height,z*depth*.922f,j?.024f:.054f,j?wall:BRONZE);
          }
          for(int i=1;i<=5;i++){
             float u=i/6.f;
             part(x+lean*u,u*height,z*depth*(1-.08f*u),width*1.33f,.008f,.041f,LOUVRE);
          }
       }
       if(!k)roof(cx,height+.016f,0,.173f,.513f,.049f);
       else{
          for(int j=-1;j<=1;j++){
             float lon=j*.29f;
             part(cx,height+.043f,lon,.156f,.057f,.231f,LOUVRE);
             part(cx,height+.073f,lon,.163f,.008f,.256f,WEATHERED);
          }
       }
    }
    for(int h:{-1,1}){
       bar(spine+.334f*side,0,.32f*h,spine+.294f*side,.599f,.32f*h,.064f,CLADDING);
       bar(spine+.294f*side,.599f,.32f*h,spine-.05f*side,.955f,.318f*h,.075f,BRONZE);
    }
    ear(spine-.143f*side,.98f,.076f,.064f,.12f);
 }
 void build(int style,int side){
    float prev=m.seed;
    m.seed=.13f+.49f*d();
    if(style==1)suspended(side);
    else terraces(side);
    m.seed=prev;
 }
};
}
