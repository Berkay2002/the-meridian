#pragma once
#include "skyline.h"

namespace cityworks {
struct Roundhouse {
 Mesh& m; V o,x,z; float yaw; int bays;
 V dir(float q)const{return x*cosf(q)+z*sinf(q);}
 V at(float angle,float r,float y)const{return o+dir(angle)*r+Y*y;}
 float step()const{return 2*PI/bays;}
 void strip(float r,float y,float end,float top,U mat,int perBay=3){
   int n=bays*perBay;
   V a=at(0,r,y),b=at(0,end,top);
   for(int i=1;i<=n;i++){
      float q=2*PI*(i%n)/n;
      V c=at(q,end,top),d=at(q,r,y);
      m.quad(a,b,c,d,mat);a=d;b=c;
   }
 }
 void cornice(float foot,float radius,float y,float height,U mat){
    strip(foot,y,radius,y+.29f*height,mat);
    strip(radius,y+.29f*height,radius,y+.87f*height,mat);
    strip(radius,y+.87f*height,foot,y+height,mat);
 }
 void bar(float start,float finish,float radius,float y,float width,U mat){
    m.beam(at(start,radius,y),at(finish,radius,y),width,mat);
 }
 void terrace(float base,float r,float extension,int j){
    float out=r+extension,inner=r-1;
    cornice(inner,out,base-1.42f,1.66f,BASALT);
    strip(out-.05f,base-.29f,out+.08f,base+.14f,BRONZE);
    float angle=step();
    for(int i=0;i<bays;i++){
       float q=i*angle;
       V foot=at(q,r-.2f,base-5.3f),edge=at(q,out-.68f,base-.84f);
       m.beam(foot,edge,.78f,WEATHERED);
       for(int k=0;k<3;k++){
          float a=q+k*angle/3,b=q+(k+1)*angle/3;
          m.beam(at(a,out-.49f,base-.44f),at(a,out-.49f,base+1.79f),.224f,INK);
          bar(a,b,out-.49f,base+1.73f,.236f,ALLOY);
          bar(a,b,out-.49f,base+.93f,.143f,BRONZE);
          if((i+j)%5==0&&k==1)
            bar(a+.021f,b-.021f,out+.055f,base-.21f,.226f,SERVICE_LENS);
       }
    }
 }
 void shaft(float radius,float h,U skin,int style){
    float angle=step();
    float top=.968f*radius;
    m.drum(o,h,radius,top,skin,bays*4,1,-yaw);
    for(int i=0;i<bays;i++){
       float q=i*angle;
       float w=(i%5==0?1.54f:1)*radius*.062f;
       auto post=[&](float a,float offset,float width,U mat,float low,float high){
          m.beam(at(a,mix(radius,top,low/h)+offset,low),
                 at(a,mix(radius,top,high/h)+offset,high),width,mat);
       };
       post(q,w*.29f,w,BASALT,0,h);
       post(q,w*.81f,w*.31f,(i+style)%5==0?CUPOLA_COPPER:LOUVRE,1,h);
       for(int s:{-1,1}){
          post(q+s*.41f*w/radius,w*.648f,w*.19f,CUPOLA_COPPER,0,h);
          post(q+s*.295f*angle,.23f,.622f,WEATHERED,0,h-4);
       }
       if((i+style)%5==0){
          post(q,w*.998f,.35f,SERVICE_LENS,h-28,h-7);
          for(int k=1;k<=4;k++)
             m.box(at(q,top+w*.96f,h-k*5.61f),v(.65f,.7f,1.04f),BRONZE,yaw-q);
       }
       int offices=int(h/8.43f);
       for(int j=1;j<offices;j++){
          float y=h*j/offices,r=mix(radius,top,y/h);
          float offset=(i%5<2?.61f:0);
          for(int k=0;k<2;k++){
             float a=q+k*.5f*angle,b=a+.5f*angle;
             bar(a,b,r+.529f,y+offset,j%3?.55f:1.034f,j%3?LOUVRE:BASALT);
          }
          if(j%3==2&&(i+style)%4==2){
             float a=q+.17f*angle,b=q+.83f*angle;
             bar(a,b,r+1.18f,y+1.63f,.19f,BRONZE);
             for(int sign:{-1,1}){
                float k=q+angle*(.5f+.33f*sign);
                m.beam(at(k,r+1.18f,y+1.69f),at(k,r-.25f,y-.42f),.236f,ALLOY);
             }
          }
       }
    }
    int levels=h>200?4:3;
    for(int j=1;j<levels;j++){
       float y=h*j/levels,r=mix(radius,top,y/h);
       if((j+style)%2==0)terrace(y,r,5.29f,j);
       else {
          strip(r-.3f,y-2.7f,r+1.47f,y-2,LOUVRE);
          strip(r+1.47f,y-2,r+1.52f,y+1.27f,LOUVRE);
          cornice(r-.37f,r+2.6f,y+.72f,1.46f,BRONZE);
       }
    }
 }
 void ringHall(float r,float y,int style){
    float pitch=step();
    float skirt=r*1.065f;
    m.drum(o+Y*(y-.74f),12,r*.921f,r*.921f,CUPOLA_GLASS,bays*4,1,-yaw);
    strip(r*.94f,y-2,skirt,y+.4f,LOUVRE);
    strip(skirt,y+.4f,skirt,y+1.8f,BASALT);
    strip(skirt,y+1.8f,r*.89f,y+2,WEATHERED);
    cornice(skirt-.46f,skirt+.64f,y+.691f,.83f,CUPOLA_COPPER);
    for(int j=0;j<bays;j++){
       float a=j*pitch,b=(j+1)*pitch;
       V left=at(a,r*1.009f,y+1.51f),right=at(b,r*1.009f,y+1.51f);
       V mid=(left+right)*.5f,span=(left-right)*.5f,f=dir((a+b)*.5f);
       m.beam(at(a,r*.957f,y-6),at(a,skirt-.59f,y+.51f),1.84f,BRONZE);
       m.beam(left,left+Y*9.38f,1.452f,CLADDING);
       m.beam(left+dir(a)*.842f,left+dir(a)*.842f+Y*9.74f,.524f,BRONZE);
       m.beam(left+Y*8,at(a,r*.91f,y+13),1.37f,INK);
       for(int k=0;k<8;k++){
          auto arc=[&](int u){
             float q=PI*u/8;
             return mid+span*cosf(q)+Y*(4.161f+4.704f*sinf(q));
          };
          V p=arc(k),q=arc(k+1);
          m.beam(p,q,.964f,WEATHERED);
          m.beam(p+f*.466f,q+f*.466f,.327f,CUPOLA_COPPER);
       }
       if((j+style)%4!=0){
          V lamp=mid+Y*6.86f-f*2.7f;
          m.beam(lamp+span*.43f,lamp-span*.43f,.276f,SERVICE_LENS);
          for(int s:{-1,1}){
             V end=lamp+span*(.41f*s);
             m.beam(end,end-f*2.51f,.217f,INK);
          }
       }
       for(int i=0;i<4;i++){
          float t=a+i*.25f*pitch;
          m.beam(at(t,skirt-.64f,y+1.61f),at(t,skirt-.64f,y+3.46f),.223f,INK);
          bar(t,t+pitch*.25f,skirt-.64f,y+3.46f,.249f,ALLOY);
       }
    }
    strip(r*.9f,y+10.4f,skirt,y+10.7f,INK);
    strip(skirt,y+10.7f,skirt,y+12.21f,BASALT);
    strip(skirt,y+12.21f,r-.31f,y+13.3f,CUPOLA_COPPER);
    cornice(skirt-.4f,skirt+.43f,y+11.42f,.74f,BRONZE);
 }

 void roof(float r,float y,int style,Dice dice){
    float angle=step(),rise=r*(style==0?.52f:style==1?.69f:.431f);
    constexpr int n=12;
    constexpr float end=1.3118f;
    float saved=m.seed;
    auto tile=[&](float a,int row,float relief){
       float q=end*row/n;
       return at(a,(r+relief)*cosf(q),y+(rise+relief)*sinf(q));
    };
    for(int j=0;j<bays;j++){
       float a=j*angle;
       bool gutter=(j+style)%5==0;
       bool clear=style==1?j%4!=3:(j+style)%5<3;
       float width=gutter?1.64f:.81f;
       m.seed=.245f+.51f*dice();
       for(int k=0;k<n;k++){
          bool opening=clear&&k>=2&&k<=(style==1?9:7);
          bool vent=k==10||(!clear&&k==4);
          U skin=opening?CUPOLA_GLASS:vent?LOUVRE:CUPOLA_COPPER;
          for(int u=0;u<4;u++){
             float p=a+u*.25f*angle,q=p+.25f*angle;
             V v0=tile(p,k,0),v1=tile(p,k+1,0),v2=tile(q,k+1,0),v3=tile(q,k,0);
             m.quad(v0,v1,v2,v3,skin);
             if(u==0){
                m.beam(tile(p,k,.16f),tile(p,k+1,.16f),width,gutter?WEATHERED:BASALT);
                m.beam(tile(p,k,width*.51f),tile(p,k+1,width*.51f),width*.49f,CUPOLA_COPPER);
             }else if(opening||u==2)
                m.beam(v0,v1,opening?.342f:.231f,opening?WEATHERED:BRONZE);
             if(opening||vent||k==2||k==8||k==10)
                m.beam(v0,v3,opening?.298f:.44f,opening?BRONZE:WEATHERED);
          }
       }
       if(gutter){
          for(int side:{-1,1}){
             V end=at(a,r*1.042f,y-1.11f)+cross(dir(a),Y)*(side*.57f);
             m.tube(tile(a,2,.61f),end,.44f,.421f,BRONZE,7);
             m.tube(end,end-Y*1.92f,.473f,.49f,CLADDING,7);
          }
       }
    }
    m.seed=saved;
    float neck=r*cosf(end),top=y+rise*sinf(end);
    m.drum(o+Y*(top-2),3.1f,neck*.98f,neck*1.21f,BASALT,bays);
    m.drum(o+Y*(top+1.04f),6.29f,neck*.923f,neck*.904f,CUPOLA_GLASS,bays);
    cornice(neck*.954f,neck*1.17f,top+.41f,1.36f,CUPOLA_COPPER);
    for(int j=0;j<bays;j++){
       float q=angle*j;
       m.beam(at(q,neck*.94f,top+1.04f),at(q,neck*.91f,top+7.61f),.561f,BRONZE);
       m.beam(at(q,neck*1.104f,top+.9f),at(q,neck*1.104f,top+3.26f),.206f,INK);
       bar(q,q+angle,neck*1.104f,top+3.26f,.208f,ALLOY);
       m.beam(at(q,neck*1.104f,top+7.34f),at(q,neck*.39f,top+10.54f),.409f,WEATHERED);
    }
    m.drum(o+Y*(top+7.02f),.84f,neck*1.12f,neck*1.1f,INK,bays);
    m.drum(o+Y*(top+7.83f),2.72f,neck*1.07f,neck*.39f,CUPOLA_COPPER,bays);
    m.drum(o+Y*(top+10.53f),1.2f,neck*.43f,neck*.39f,LOUVRE,bays);
    beaconTower(m,o+Y*(top+11.64f),neck*1.29f,r*(style==1?.88f:.646f),dice,0);
 }
 void garden(float r,float h,U skin,int style,Dice d){
    shaft(r,h,skin,style);
    ringHall(r,h,style);
    roof(r,h+13,style,d);
 }

 void chimney(float r,float h,U skin,int variant){
    float saved=m.seed;
    float rim=h+fminf(6.3f,.61f*r),lip=fminf(1.09f,.12f*r);
    float pitch=step();
    m.drum(o,h,r,r,skin,bays*2);
    int tiers=std::max(2,int(h/(r*1.6f+4)));
    for(int i=1;i<=tiers;i++){
       float y=(h-3)*i/tiers;
       cornice(r-.19f,r+lip*.71f,y-1.25f,1.68f,LOUVRE);
       strip(r+lip*.635f,y-.684f,r+lip*.834f,y-.288f,CUPOLA_COPPER);
    }
    strip(r-.06f,h-.11f,r+lip,h+.26f,BASALT);
    strip(r+lip,h+.26f,r*.874f,rim,variant==0?CLADDING:CUPOLA_COPPER);
    strip(r*.874f,rim,r*.568f,rim,WEATHERED);
    strip(r*.568f,rim,r*.568f,h,LOUVRE);
    strip(r*.568f,h+.24f,.122f*r,h+.24f,INK);
    cornice(r*.858f,.958f*r,rim-lip,lip+.06f,BRONZE);
    float length=rim-h;
    for(int j=0;j<bays;j++){
       float a=j*pitch;
       V foot=at(a,r+lip*.821f,h+.175f),end=at(a,r*.864f,rim-.08f);
       m.beam(foot,end,lip*.769f,BASALT);
       if(r>8){
          m.beam(at(a,r+.14f,h*.23f),at(a,r+.24f,h+.24f),.604f,BRONZE);
          m.beam(at(a,r+.56f,h-.9f),foot,.57f,WEATHERED);
          if(j%3==0)
             for(int k=0;k<tiers;k++){
                float level=(h-3)*(k+.69f)/tiers;
                m.beam(at(a,r+.354f,level),at(a,r+.354f,level+3.09f),.283f,SERVICE_LENS);
             }
       }
       V inner=at(a,r*.12f,h+.61f*length),outer=at(a+pitch*.45f,r*.581f,h+.73f*length);
       V low=at(a+pitch*.61f,r*.12f,h+.41f*length),high=at(a+pitch*.97f,r*.582f,h+.51f*length);
       m.quad(inner,outer,high,low,ALLOY);
       m.beam(inner,outer,fminf(.19f,.027f*r),WEATHERED);
       if(variant%3==1&&j%3==0)
          m.beam(at(a,r*.69f,rim-.26f),at(a,r*.69f,rim+lip*1.104f),lip*.529f,BRONZE);
    }
    m.drum(o+Y*h,.776f*length,.185f*r,.139f*r,INK,bays);
    m.drum(o+Y*(h+.743f*length),.165f*length,.15f*r,.083f*r,BRONZE,bays);
    if(variant%3==1){
       for(int j=0;j<bays;j++)bar(j*pitch,(j+1)*pitch,r*.69f,rim+lip,.19f,ALLOY);
    }
    m.seed=saved;
 }
};
}
