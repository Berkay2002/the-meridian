#pragma once
#include "survey.h"
#include "mesh.h"

namespace survey {
inline V cutPoint(int k,float t,float ratio,float h){
 float b=spine(k,t)+reserve(k,t)*ratio;
 return alongZ(k)?project(b,t,h):project(t,b,h);
}
struct Cutting {
 Mesh& m;int k;
 void ribbon(float t,float end,float left,float right,float lo,float hi,U mat,bool cap=true){
    if(left>right)std::swap(left,right);
    V a=cutPoint(k,t,left,hi),b=cutPoint(k,t,right,hi);
    V c=cutPoint(k,end,left,hi),d=cutPoint(k,end,right,hi);
    V y=Y*(hi-lo);
    m.quad(a,b,d,c,mat);
    m.quad(a,c,c-y,a-y,mat);
    m.quad(d,b,b-y,d-y,mat);
    if(cap){m.quad(b,a,a-y,b-y,mat);m.quad(c,d,d-y,c-y,mat);}
 }
 void bay(float t,float span,float grade,float side,Dice& rng){
    float s=side,edge=grade+141+rng()*309;
    float start=t+23,end=t+span-23;
    m.seed=.19f+.27f*rng();
    ribbon(start,end,s*.815f,s*1.77f,grade-31,edge,TRACKBED);
    for(int j=0;j<3;j++){
       float l=start+j*.31f*span;
       float w=(j==0?.74f:.91f)+.031f*rng();
       float h=edge+119+394*rng();
       m.seed=.41f+.43f*rng();
       ribbon(l+13,l+.28f*span,s*w,s*1.7f,edge-12,h,j==0?EXCHANGE:WAREHOUSE);
       ribbon(l+52,l+.17f*span,s*(w+.15f),s*1.63f,h-19,h+65,DISTRICT);
    }
    ribbon(start,end,.84f*s,.893f*s,edge-12,edge+32,RAILWAY);
 }
 void build(){
    float grade=alongZ(k)?246.f:71.f;
    float length=1160;
    for(int i=-579;i<579;i++){
       float a=length*i,b=a+length;
       V p=cutPoint(k,a+length*.5f,0,grade);
       V q=chart(p);
       float other=fminf(corridor(q),freightClear(q,k));
       float deck=other<3700?grade-77:-202;
       Dice d{hash32(3199+i+k*9989)};
       m.seed=.11f+.27f*d();
       ribbon(a,b,-1.02f,1.02f,deck,grade,TRACKBED,false);
       ribbon(a,b,-.095f,.095f,grade-29,grade+31,WAREHOUSE,false);
       for(float s:{-1.f,1.f}){
          ribbon(a,b,s*.12f,s*.51f,grade-19,grade+17,TRACKBED,false);
          ribbon(a,b,s*.52f,s*.55f,grade-12,grade+37,EXCHANGE,false);
          ribbon(a,b,s*.65f,s*.92f,grade-19,grade+34,WAREHOUSE,false);
          ribbon(a,b,s*.59f,s*.65f,grade-11,grade+48,d()>.68f?RAILWAY:DISTRICT,false);
          float head=d();
          if(head>.69f){
             float x=a+21+168*d(),extent=276+593*d();
             m.seed=d();
             ribbon(x,x+extent,s*.19f,s*.348f,grade+6,grade+69,EXCHANGE);
             ribbon(x+24,x+extent*.69f,s*.194f,s*.235f,grade+63,grade+76,TRANSFORMER);
          }
          if(other<2400)continue;
          float top=grade+230+471*d();
          if(d()>.69f)bay(a,length,grade,s,d);
          else{
             m.seed=.18f+.36f*d();
             ribbon(a,b,s*.91f,s*1.33f,-200,top,WAREHOUSE);
             if(d()>.37f)ribbon(a+91,b-71,s*.967f,s*1.17f,top-12,top+96,DISTRICT);
          }
       }
       if((i+594)%18==k&&other>7300){
          float h=grade+769+733*d();
          m.seed=.52f+.28f*d();
          for(float s:{-1.f,1.f}){
             ribbon(a,b,.773f*s,1.22f*s,-185,h+57,EXCHANGE);
             ribbon(a+313,b-332,.79f*s,1.09f*s,h+23,h+268,WAREHOUSE);
          }
          ribbon(a+184,b-280,-.89f,.89f,h-212,h,DISTRICT);
          ribbon(a+251,a+393,-.76f,.76f,h-50,h+71,TRACKBED);
       }
    }
 }
};
inline void freight(Mesh& m){
 for(int i=0;i<cuts;i++)Cutting{m,i}.build();
}
}
