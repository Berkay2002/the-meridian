#pragma once
#include "mesh.h"

namespace passage {
struct Front {
 Mesh& m;int side;float z;Dice d;V s;
 V at(float x,float y,float a)const{return s*x+Y*y+Z*(z+a);}
 void block(float x,float y,float a,float w,float h,float depth,U mat){
    m.box(at(x,y,a),v(w,h,depth),mat);
 }
 void wall(float nearFace,float back,float low,float top,float a,float width,U mat){
    block((nearFace+back)*.5f,(low+top)*.5f,a,back-nearFace,top-low,width,mat);
 }
 void deck(float edge,float back,float y,float a,float width,bool publicWay){
    float delta=width*.5f;
    m.seed=d();
    wall(edge,back,y-1.81f,y-.17f,a,width,INK);
    wall(edge-.14f,back,y-.17f,y,a,width,publicWay?BASALT:GRATING);
    block(edge-.1f,y-.93f,a,.58f,.78f,width,publicWay?BRONZE:CLADDING);
    int posts=2+int(width/3);
    for(int k=0;k<=posts;k++){
      float r=a-delta+width*(k/(float)posts);
      block(edge+.42f,y+.63f,r,.1f,1.31f,.1f,BRONZE);
      if(k%4==0){
        V point=at(edge+.51f,y-1.25f,r);
        V anchor=at(back-.35f,y-9.61f,r);
        m.beam(point,anchor,.69f,CLADDING);
        m.beam(anchor,anchor+Y*8,.72f,WEATHERED);
        m.beam(mix(point,anchor,.46f),mix(point,anchor,.46f)+Y*4,.25f,WEATHERED);
        block(edge-.47f,y-.84f,r,.46f,.65f,.78f,INK);
        block(edge-.69f,y-.89f,r,.1f,.27f,.51f,STRIPLIGHT);
      }
    }
    for(float h:{.41f,.84f,1.22f})block(edge+.42f,y+h,a,.077f,.081f,width,ALLOY);
    for(int e:{-1,1}){
       float r=a+delta*e;
       for(float h:{.58f,1.22f})block(.5f*(edge+back),y+h,r,back-edge,.096f,.096f,BRONZE);
    }
    if(publicWay){
      int count=1+d.choose(6);
      for(int k=0;k<count;k++){
        float r=a+width*((k+.55f)/count-.5f)+d()*.55f;
        V p=at(edge+1.6f+1.94f*d(),y+.02f,r);
        person(m,p,1.53f+.39f*d(),d()*.19f,d()*4.f,d.s);
      }
    }
 }
 void arch(float x,float y,float a,float width,float height,float depth,U mat,int steps=16){
    float radius=width*.5f;
    auto arc=[&](int i,float r){float u=i*PI/steps;return at(x,y+height+r*sinf(u),a+r*cosf(u));};
    V b=s*depth;
    for(int j=0;j<steps;j++){
      V p=arc(j,radius),q=arc(j+1,radius),r=arc(j,radius*.81f),u=arc(j+1,radius*.81f);
      m.quad(p,q,u,r,mat);
      m.quad(p,p+b,q+b,q,mat);
      m.quad(r,u,u+b,r+b,mat);
      m.quad(p+b,r+b,u+b,q+b,mat);
      m.beam(p-s*.29f,q-s*.29f,.42f,BRONZE);
      if(j%4==0)m.beam(p-s*.41f,r-s*.41f,.72f,mat);
    }
    for(int e:{-1,1}){
      V c=at(x,y,a+e*.905f*radius);
      m.box(c+s*(depth*.5f)+Y*(height*.5f),v(depth,height,.19f*radius),mat);
      m.beam(c,c+Y*height,.53f,BRONZE);
      m.box(c+Y*(height-.88f)+s*1.1f,v(4.1f,1.72f,.28f*radius),BRONZE);
    }
 }
 void column(float x,float start,float end,float a,float r,U metal){
    V foot=at(x,start,a);
    m.drum(foot,end-start,r,r,metal,18);
    float pitch=15.f+14.f*d();
    for(float y=start+2;y<end-2;y+=pitch){
      V p=at(x,y,a);
      m.drum(p,.86f,r+.44f,r+.44f,INK,18);
      m.drum(p+Y*.23f,.31f,r+.64f,r+.64f,CLADDING,18);
      if(r>2.4f){
        for(int i=-3;i<=3;i++){
           float u=.41f*i;
           V q=p+Y*.45f+(-s*cosf(u)+Z*sinf(u));
           V offset=unit(q-p-Y*.45f);
           m.tube(p+Y*.45f+offset*(r+.53f),p+Y*.45f+offset*(r+.79f),.142f,.123f,WEATHERED,6);
        }
      }
    }
 }
};
}
