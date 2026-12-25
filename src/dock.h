#pragma once
#include "airliner.h"
#include "cupola.h"

namespace cityworks {
struct Quay {
 Mesh& m; V centre,x,z; float yaw; int side,index; float reach;
 V at(float a,float y,float b)const{return centre+x*(side*a)+Y*y+z*b;}
 void box(float a,float y,float b,float w,float h,float depth,U mat){
    m.box(at(a,y,b),v(w,h,depth),mat,yaw);
 }
 void launch(float pad,float scale,int facing){
    size_t start=m.faces.size();
    float keel=3.2f+8.41f*scale;
    V front=z*float(facing);
    flight::express(m,{at(pad,keel,0),cross(front,Y),front,Y},scale,1);
    for(size_t i=start;i<m.faces.size();i++){
       Face& f=m.faces[i];
       if(f.mat==DRIVE||f.mat==ENGINE||f.mat==BEACON)f.mat=LOUVRE;
    }
    for(int j:{-1,1}){
       float delta=4.5f*j*scale;
       V foot=at(pad+delta,3.37f,-15.f*scale*facing);
       V nose=at(pad,3.4f,22.f*scale*facing);
       m.beam(foot,at(pad+delta*.55f,keel-2.28f*scale,-15.f*scale*facing),.622f,WEATHERED);
       m.beam(nose,at(pad+delta*.51f,keel-2.27f*scale,21.f*scale*facing),.5f,INK);
       m.box(foot,v(1.43f,.42f,2.1f),GRATING,yaw);
       if(j==1)m.box(nose,v(1.9f,.53f,2.1f),ALLOY,yaw);
    }
    float end=pad-8.67f*scale,y=keel+.73f*scale;
    float mid=.5f*(5+end);
    float along=6.9f*scale*facing;
    box(mid,y-.08f,along,end-5,.74f,3.49f,CLADDING);
    box(mid,y+.97f,along,end-5,1.63f,3.37f,CABIN);
    box(mid,y+1.92f,along,end-4.83f,.413f,3.73f,BRONZE);
    for(int k=0;k<6;k++){
       float a=end-(k+.5f)*.581f;
       box(a,y+.87f,along,.314f,2.66f,3.71f,LOUVRE);
    }
    for(int s:{-1,1})
       m.beam(at(mid,3.11f,along+s*2.51f),at(mid,y,along+s*.36f),.51f,WEATHERED);
 }
 void garden(avenue::Mason& hand,float r){
    for(int i=-3;i<=3;i++){
       float t=i*.41f;
       for(float s:{.47f,.76f}){
          if(i==0&&s<.6f)continue;
          V bed=at(cosf(t)*r*s,3.2f,sinf(t)*r*s);
          hand.coat(AVENUE_STONE);
          m.drum(bed,.7f,2.7f,2.5f,AVENUE_STONE,14);
          hand.coat(AVENUE_LEAF);
          m.drum(bed+Y*.7f,.5f,2.4f,1.4f,AVENUE_LEAF,14);
          hand.tree(bed+Y*.6f,5.2f+3.1f*hand.d());
       }
    }
    V heart=at(r*.44f,3.2f,0);
    hand.coat(AVENUE_STONE);
    m.drum(heart,.6f,6.3f,6.3f,AVENUE_STONE,24);
    m.drum(heart+Y*.6f,.12f,5.7f,5.7f,CUPOLA_GLASS,24);
    m.drum(heart+Y*.6f,1.9f,.9f,.5f,AVENUE_METAL,12);
    m.drum(heart+Y*2.5f,.4f,2.2f,2.4f,AVENUE_METAL,16);
 }
 void bazaar(avenue::Mason& hand,float r){
    for(int row=0;row<2;row++)for(int i=-3;i<=3;i++){
       float a=r*(.38f+.27f*row),b=i*r*.17f;
       if(hypotf(a,b)>.79f*r)continue;
       m.seed=hand.d();
       box(a,4.21f,b,3.1f,2,3.6f,WEATHERED);
       for(int s:{-1,1}){
          m.quad(at(a-2.9f,6.1f,b),at(a+2.9f,6.1f,b),at(a+2.9f,5.3f,b+s*2.7f),at(a-2.9f,5.3f,b+s*2.7f),i%3?AWNING:AWNING_TRIM);
          for(float e:{-2.8f,2.8f})m.beam(at(a+e,3.2f,b+s*2.6f),at(a+e,5.4f,b+s*2.6f),.16f,WEATHERED);
       }
       hand.coat(AVENUE_LAMP);
       box(a,5.31f,b,4.4f,.18f,.22f,AVENUE_LAMP);
    }
 }
 void deck(){
    float saved=m.seed;
    int key=index*3+side+(centre.x>0?2:0);
    int scene=(index*2+(side>0?1:0)+(centre.x>0?3:0))%5;
    float r=reach*(.88f+.12f*rnd(key*71+5));
    centre=centre+z*(5*(rnd(key*83+9)-.5f))+Y*(5*(rnd(key*97+3)-.5f));
    auto shelf=[&](float a,float b,float w,float h,U mat){
       m.drum(centre+Y*a,b,w,h,mat,40,1,-yaw);
    };
    shelf(-10,6.99f,r*.63f,r*.93f,LOUVRE);
    shelf(-3.11f,4.12f,r,r,BASALT);
    shelf(1,1,r,r*.98f,BRONZE);
    shelf(2,.7f,r*.901f,r*.901f,INK);
    shelf(2.7f,.5f,r*.869f,r*.869f,APRON);
    constexpr int n=20;
    for(int i=-9;i<9;i++){
       float a=PI*i/n,b=PI*(i+1)/n;
       auto rim=[&](float t,float inset,float y){return at(cosf(t)*(r-inset),y,sinf(t)*(r-inset));};
       for(float y:{2.16f,3.38f})
          m.beam(rim(a,1.9f,y),rim(b,1.9f,y),y<3?.43f:.217f,y<3?WEATHERED:ALLOY);
       m.beam(rim(a,1.9f,1.6f),rim(a,1.9f,3.48f),.23f,WEATHERED);
       if(i%3==0){
          V along=rim(a,2.23f,2.79f);
          m.box(along,v(1.02f,1.78f,1.02f),LOUVRE,yaw);
          m.box(along+Y*.991f,v(.81f,.38f,.81f),i==0?WARM:SERVICE_LENS,yaw);
       }
       if(i%2==0){
          V foot=at(.97f,-18,sinf(a)*r*.78f);
          V mid=rim(a,r*.451f,-11.27f);
          V tip=rim(a,1.64f,-2.14f);
          m.beam(foot,mid,2.54f,CLADDING);
          m.beam(mid,tip,2.44f,BRONZE);
          m.beam(mid,rim(a,.251f*r,-4.41f),1.01f,ALLOY);
          m.beam(mid,rim(b,r*.451f,-9.6f),.772f,INK);
       }
    }
    m.beam(at(cosf(9*PI/n)*(r-1.9f),1.6f,sinf(9*PI/n)*(r-1.9f)),
           at(cosf(9*PI/n)*(r-1.9f),3.48f,sinf(9*PI/n)*(r-1.9f)),.23f,ALLOY);
    float pad=r*.482f;
    for(int s:{-1,1}){
       box(pad+s*3.71f,3.239f,0,.49f,.142f,r*.87f,GRATING);
       box(pad+s*6.79f,3.227f,0,.354f,.116f,r*.81f,NUMBER);
       for(int j=-4;j<=4;j++){
          box(pad+s*10,3.25f,j*r*.093f,.49f,.14f,2.16f,INK);
          box(pad+s*10,3.343f,j*r*.093f,.282f,.096f,1.39f,ENAMEL);
       }
       box(pad,3.23f,s*r*.398f,13.69f,.12f,.46f,NUMBER);
       for(int k=0;k<3;k++){
          float q=(.433f+k*.031f)*r;
          m.beam(at(pad-4,3.262f,s*(q-2)),at(pad,3.262f,s*q),.398f,STRIPE);
          m.beam(at(pad+4,3.262f,s*(q-2)),at(pad,3.262f,s*q),.398f,STRIPE);
       }
    }
    int facing=(index+side)%2?1:-1;
    m.seed=key%2?.326f:.63f;
    box(6.7f,6.98f,0,9.3f,7.63f,40,SMOKEGLASS);
    box(7.7f,11.31f,0,11.79f,1.643f,42.71f,BASALT);
    box(8.7f,12.31f,0,10.43f,.498f,43.67f,CUPOLA_COPPER);
    for(int k=-3;k<=3;k++)box(11.6f,6.93f,k*6.085f,1.55f,7.48f,.931f,BRONZE);
    avenue::Mason hand{m,avenue::site(centre,0),1,centre.x>0?1:-1,avenue::REGISTRY,Dice{hash32(U(key+61)*7331u)},true,false};
    auto stroll=[&](int count){
       for(int i=0;i<count;i++){
          float t=(hand.d()-.5f)*2.5f,s=r*(.31f+.53f*hand.d());
          hand.figure(at(cosf(t)*s,3.2f,sinf(t)*s));
       }
    };
    if(scene==2)garden(hand,r);
    else if(scene==3)bazaar(hand,r);
    stroll(scene==2||scene==3?26:11);
    if(scene==0||scene==4)launch(pad,.287f+.027f*(key&3),facing);
    else if(scene==1)for(int i=0;i<3;i++){
       float b=facing*(i*6.7f-7.5f);
       box(pad+1.7f,3.84f,b,3.92f,1.3f,6.12f,LOUVRE);
       box(pad+1.7f,5.17f,b,3.57f,2.041f,5.3f,i==0?ENAMEL:WEATHERED);
       if(i==0)box(pad+1.7f,6.4f,b+1.13f*facing,3.18f,1.12f,2.54f,WINDSCREEN);
       for(int j:{-1,1})box(pad+1.7f+1.36f*j,5.46f,b, .18f,1.72f,5.52f,BRONZE);
       if(i>0)box(pad+1.7f,3.88f,b-3.34f*facing,.77f,.451f,1.43f,ALLOY);
    }
    m.seed=saved;
 }
};
}
