#pragma once
#include "mesh.h"

namespace coachwork {
inline void bind(Mesh& m,size_t start,Cam frame,float units,int dir,Kind kind){
 frame.f=frame.f*float(dir);
 float key=float(m.paint.size());
 m.paint.push_back({frame,m.seed,units,kind});
 for(size_t j=start/3;j<m.faces.size();++j){
    Face& f=m.faces[j];
    switch(f.mat){
      case BODY:f.mat=VAN_SHELL;break;
      case INK:f.mat=VAN_FRAME;break;
      case ALLOY:f.mat=VAN_STEEL;break;
      case BRASS:f.mat=VAN_BRASS;break;
      case LACQUER:case PAINT:f.mat=VAN_LACQUER;break;
      case WINDSCREEN:f.mat=VAN_GLASS;break;
      case WARM:f.mat=VAN_LIGHT;break;
      case RED:case TAIL:f.mat=VAN_TAIL;break;
      case DRIVE:f.mat=VAN_IRIS;break;
      case ENGINE:f.mat=VAN_CORE;break;
      case HULL:f.mat=VAN_COWL;break;
      default:continue;
    }
    f.seed=key;
 }
}
struct Fittings{
 Mesh& m;V p,x,y,z;float units;
 V pos(float a,float b,float c)const{return p+x*a+y*b+z*c;}
 void plate(float a,float b,float c,float w,float h,float l,U mat){
    m.box(pos(a,b,c),v(w,h,l)*units,mat);
 }
 void bar(V a,V b,float w,U mat){m.beam(a,b,w*units,mat);}
 void line(V a,V b,float r,U mat,int n=8){m.tube(a,b,r*units,r*units,mat,n);}
 void cargo(bool tug,bool tanker,bool closePass){
    float h=tug?-.71f:-.64f,w=tug?1.87f:1.52f;
    plate(0,h+.016f,-.21f,w*1.08f,.23f,11.86f,INK);
    for(int s:{-1,1}){
       plate(s*w*.755f,h+.132f,-.39f,.21f,.31f,11.64f,HULL);
       plate(s*w*.767f,h-.025f,-.39f,.129f,.06f,11.52f,ALLOY);
       if(!tug){
         plate(s*1.37f,0,-7.109f,1.14f,.846f,.23f,HULL);
         plate(s*1.37f,0,-7.239f,1.023f,.723f,.066f,INK);
         for(int j=-1;j<2;j++)plate(s*1.37f,j*.181f,-7.273f,.72f,.063f,.056f,j?DRIVE:ENGINE);
       }
       if(!closePass)continue;
       float rail=s*w*.945f;
       for(int j=0;j<4;j++){
          float q=-4.85f+j*3.06f;
          plate(rail,h+.195f,q,.252f,.466f,2.77f,INK);
          plate(rail,h-.047f,q,.189f,.077f,2.36f,j==1?ALLOY:BODY);
          for(int side:{-1,1}){
             float at=q+.895f*side;
             bar(pos(rail,h+.106f,at),pos(.31f*s,h-.203f,at-.48f*side),.116f,HULL);
             plate(rail,h-.085f,at,.214f,.083f,.147f,BRASS);
             plate(s*w*.744f,h+.076f,at,.237f,.36f,.134f,ALLOY);
          }
       }
       float pipe=s*(tug?.665f:.576f);
       line(pos(pipe,h-.161f,-5.27f),pos(pipe,h-.161f,4.35f),.078f,s==1?BRASS:ALLOY);
       line(pos(pipe,h-.161f,4.35f),pos(pipe*.71f,h+.1f,4.96f),.074f,INK);
       line(pos(pipe,h-.161f,-5.27f),pos(s*1.17f,h+.16f,-6.32f),.092f,HULL);
       for(int j=0;j<5;j++){
          float q=-4.43f+2.01f*j+.04f*s;
          line(pos(pipe,h-.16f,q),pos(pipe,h-.16f,q+.126f),.113f,INK);
          plate(pipe,h-.086f,q+.06f,.249f,.177f,.117f,ALLOY);
       }
       if(!tug){
          for(int j=0;j<6;j++){
             float q=(j-2.5f)*.164f;
             plate(s*1.37f+q,0,-7.322f,.029f,.63f,.143f,HULL);
          }
          for(int k:{-1,1})plate(s*1.37f,k*.352f,-7.244f,1.124f,.094f,.25f,ALLOY);
          bar(pos(s*1.73f,-.29f,-7.06f),pos(s*1.11f,h-.043f,-6.51f),.142f,INK);
          plate(s*.77f,h-.023f,-6.54f,.43f,.123f,.54f,HULL);
          plate(s*.77f,h-.13f,-6.7f,.28f,.124f,.11f,TAIL);
       }
    }
    int bays=tanker?2:3;
    float span=9.4f/bays;
    for(int j=0;j<bays;j++){
       float q=-5.66f+(j+.5f)*span;
       plate(0,h-.134f,q,.88f,.174f,span-.21f,HULL);
       plate(0,h-.212f,q,.66f,.084f,span-.47f,INK);
       if(!closePass)continue;
       float a=q-.29f*span;
       plate(0,h-.259f,q+.151f*span,.556f,.071f,span*.492f,j==0?BODY:ALLOY);
       for(int g=0;g<5;g++){
          float k=a+.131f*(g-2);
          bar(pos(-.32f,h-.252f,k),pos(.32f,h-.252f,k+.103f),.068f,g==1?BRASS:ALLOY);
       }
       for(int s:{-1,1}){
          plate(s*.178f,h-.306f,q+.15f*span,.048f,.017f,span*.43f,INK);
          line(pos(s*.32f,h+.164f,q+.43f*span),pos(s*.32f,h-.339f,q+.43f*span),.083f,BRASS);
       }
    }
    if(!closePass)return;
    plate(0,h-.156f,4.59f,1.35f,.159f,1.54f,HULL);
    plate(0,h-.243f,4.59f,.893f,.081f,1.14f,INK);
    for(int j=-3;j<=3;j++)plate(0,h-.295f,4.59f+.133f*j,.861f,.064f,.059f,ALLOY);
    for(int s:{-1,1}){
       bar(pos(s*.73f,h-.174f,5.19f),pos(s*.412f,-.03f,6.99f),.166f,tug?PAINT:BODY);
       plate(s*.96f,h-.047f,4.71f,.116f,.097f,.214f,WARM);
    }
 }
 void shroud(float a,float b,float c,float r,float aspect){
    auto ring=[&](float q,float radius,float depth){
       return pos(a+cosf(q)*r*radius*aspect,b+sinf(q)*r*radius,c+depth*r);
    };
    float spin=a>0?.227f:-.227f;
    constexpr int count=3,n=10;
    for(int k=0;k<count;k++){
       float start=spin+k*2*PI/count,arc=(2*PI/count)*.817f;
       for(int j=0;j<n;j++){
          float q=start+arc*j/n,l=start+arc*(j+1)/n;
          auto band=[&](float u,float v0,float s,float t,U mat){
             m.quad(ring(q,u,v0),ring(l,u,v0),ring(l,s,t),ring(q,s,t),mat);
          };
          band(1.121f,1.43f,1.236f,.4f,PAINT);
          band(1.236f,.4f,1.202f,-.236f,HULL);
          band(1.202f,-.236f,.914f,-.339f,(j==n-2||j==1)?BRASS:ALLOY);
          band(.914f,-.339f,.812f,-.232f,INK);
          band(.812f,-.232f,.814f,.16f,HULL);
       }
       for(float q:{start,start+arc}){
          m.quad(ring(q,1.121f,1.43f),ring(q,1.202f,-.236f),
                 ring(q,.914f,-.339f),ring(q,.814f,.16f),INK);
          bar(ring(q,1.22f,.72f),ring(q,1.238f,-.226f),r*.087f,BRASS);
       }
       float mid=start+.49f*arc;
       for(int j:{-1,1}){
          float q=mid+j*.108f;
          line(ring(q,1.073f,-.308f),ring(q,1.073f,-.387f),r*.055f,INK);
       }
    }
    for(int j=-1;j<2;j++){
       float h=j*.417f;
       plate(a,b+h*r,c-.37f*r,(2.21f-.42f*fabsf(h))*r,.116f*r,.648f*r,INK);
       plate(a,b+(h+.046f)*r,c-.678f*r,(2.14f-.42f*fabsf(h))*r,.045f*r,.078f*r,ALLOY);
    }
 }
};
}
