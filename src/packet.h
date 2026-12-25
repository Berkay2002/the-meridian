#pragma once
#include "mesh.h"
#include "packet_layout.h"
#include <initializer_list>

namespace packet {
struct Frame { float x,y,z,h,w; };
inline float signedRound(float a,float exponent){
 return fabsf(a)<1.e-6f?0.f:copysignf(powf(fabsf(a),exponent),a);
}
inline V skin(Frame f,float a,float power){
 return v(f.x,f.y+f.h*signedRound(cosf(a),power),f.z+f.w*signedRound(sinf(a),power));
}
inline void loft(Mesh& m,std::initializer_list<Frame> rings,U material,float power=.615f,int steps=40){
 auto start=rings.begin(),end=rings.end()-1;
 for(auto i=start;i<=end;i++){
   for(int j=0;j<steps;++j){
     float a=(2*PI/steps)*j,b=(2*PI/steps)*((j+1)%steps);
     V p=skin(*i,a,power),q=skin(*i,b,power);
     if(i==start)m.tri(v(i->x,i->y,i->z),q,p,material);
     if(i!=end)m.quad(p,q,skin(i[1],b,power),skin(i[1],a,power),material);
     else m.tri(v(i->x,i->y,i->z),p,q,material);
   }
 }
}
inline V spoke(V u,V w,float a){return u*cosf(a)+w*sinf(a);}
inline void turn(Mesh& m,V o,V axis,V u,float h,float r,float end,float top,U mat,
                 int steps=64,float a=0,float angle=2*PI){
 V w=cross(axis,u);
 auto ring=[&](int i){return spoke(u,w,(angle==2*PI&&i==steps)?a:a+angle*(i/float(steps)));};
 for(int i=0;i<steps;i++){
    V p=ring(i),q=ring(i+1);
    m.quad(o+axis*h+p*r,o+axis*h+q*r,o+axis*end+q*top,o+axis*end+p*top,mat);
 }
}
inline void band(Mesh& m,V o,V axis,V u,float h,float end,float r,float inner,U mat,int steps=64){
 turn(m,o,axis,u,h,r,end,r,mat,steps);
 turn(m,o,axis,u,end,r,end,inner,mat,steps);
 turn(m,o,axis,u,end,inner,h,inner,mat,steps);
 turn(m,o,axis,u,h,inner,h,r,mat,steps);
}
inline void trunk(Mesh& m,V a,V b,float r,U mat,int collars=2){
 m.tube(a,b,r,r,mat,10);
 for(int j=0;j<collars;j++){
   V p=mix(a,b,(j+.51f)/collars),d=unit(b-a)*r*.42f;
   m.tube(p-d,p+d,r*1.35f,r*1.35f,LINER_GUNMETAL,10);
 }
}
inline void propulsion(Mesh& m,int index){
 auto drive=packet::drive(index);
 V o=drive.lip;
 float r=drive.size;
 Dice rng{U(index*5797+4271)};
 auto profile=[&](float x,float a,float y,float b,U mat){
    turn(m,o,X,Y,x*r,a*r,y*r,b*r,mat,96);
 };
 m.tube(o-X*(3.52f*r),o-X*(1.64f*r),1.24f*r,.88f*r,LINER_GUNMETAL,48);
 m.tube(o-X*(1.65f*r),o-X*(1.15f*r),.84f*r,.712f*r,LINER_GRAPHITE,64);
 profile(-1.16f,.712f,-.79f,.695f,LINER_GRAPHITE);
 profile(-2.87f,1.18f,-1.92f,1.169f,LINER_PLATE);
 profile(-1.92f,1.169f,-1.57f,.972f,LINER_IVORY);
 profile(-1.57f,.972f,-1.55f,.793f,LINER_GRAPHITE);
 for(int k=0;k<8;k++){
    float q=-1.52f+k*.105f;
    band(m,o,X,Y,q*r,(q+.049f)*r,(.973f-k*.014f)*r,.78f*r,k%4==0?LINER_BRONZE:LINER_GUNMETAL,48);
 }
 profile(-.83f,.723f,-.21f,.979f,LINER_RADIATOR);
 profile(-.21f,.979f,-.058f,.994f,LINER_PLATE);
 profile(-.058f,.994f,0,.952f,LINER_GUNMETAL);
 profile(0,.952f,0,.908f,LINER_BRONZE);
 profile(0,.908f,-.092f,.841f,LINER_GRAPHITE);
 profile(-.092f,.841f,-.64f,.623f,LINER_GRAPHITE);
 profile(-.64f,.623f,-.759f,.588f,LINER_GUNMETAL);
 profile(-.759f,.588f,-.806f,.527f,LINER_PLASMA);
 profile(-.806f,.527f,-1.03f,.486f,LINER_PLASMA);
 m.tube(o-X*(r*1.072f),o-X*(r*1.029f),.509f*r,.495f*r,LINER_HOT,64);
 profile(-1.024f,.177f,-.48f,.221f,LINER_GRAPHITE);
 profile(-.48f,.221f,-.344f,.114f,LINER_GUNMETAL);
 m.tube(o-X*(r*.35f),o-X*(r*.309f),.119f*r,.069f*r,LINER_BRONZE,48);
 for(int j=0;j<24;++j){
    float angle=2*PI*j/24;
    V u=spoke(Y,Z,angle),w=spoke(Y,Z,angle+.129f);
    V a=o+(u*.529f-X*.89f)*r,b=o+(w*.217f-X*.548f)*r;
    m.beam(a,b,r*(j%3?.026f:.043f),LINER_GRAPHITE);
    m.beam(b,o+(w*.171f-X*.392f)*r,r*.025f,LINER_PLATE);
    if(j%3==0)m.beam(o+(u*.884f-X*.082f)*r,o+(u*.579f-X*.598f)*r,
                  .047f*r,LINER_GUNMETAL);
    turn(m,o,X,Y,-.023f*r,.911f*r,-.008f*r,.961f*r,
         j%4?LINER_PLATE:LINER_GUNMETAL,4,angle+.008f,.231f);
    turn(m,o,X,Y,-.013f*r,.903f*r,-.155f*r,.788f*r,LINER_RADIATOR,4,angle+.008f,.231f);
    m.beam(o+(u*1.004f-X*.086f)*r,o+(u*.973f+X*.017f)*r,.042f*r,LINER_PLATE);
    m.beam(o+(u*.973f+X*.017f)*r,o+(u*.928f+X*.024f)*r,.041f*r,LINER_GUNMETAL);
 }
 for(int j=0;j<4;j++){
    float q=.24f+.091f*j;
    float t=.841f-(q-.092f)*.398f;
    profile(-q,t-.009f,-q-.017f,t-.019f,LINER_GUNMETAL);
    for(int s=0;s<8;s++){
       float phi=2*PI*s/8;
       if(j==1||j==3)turn(m,o,X,Y,(-q-.025f)*r,(t-.023f)*r,(-q-.041f)*r,(t-.031f)*r,
                 s%2?LINER_PLASMA:LINER_BRONZE,7,phi+.066f,.479f);
    }
 }
 for(int i=0;i<32;++i){
   float a=2*PI*i/32;
   V u=spoke(Y,Z,a);
   m.seed=rng();
   turn(m,o,X,Y,-.727f*r,.806f*r,-.075f*r,1.015f*r,
        i%8==0?LINER_BRONZE:LINER_GUNMETAL,3,a+.009f,.173f);
   m.beam(o+(u*.849f-X*.084f)*r,o+(u*.61f-X*.634f)*r,.03f*r,LINER_RADIATOR);
   if(i%2==0){
      m.beam(o+(u*1.146f-X*2.15f)*r,o+(u*1.022f-X*1.38f)*r,.117f*r,LINER_PLATE);
      m.tube(o+(u*1.024f-X*1.426f)*r,o+(u*.93f-X*.54f)*r,.037f*r,.032f*r,LINER_BRONZE,8);
      m.beam(o+(u*.931f-X*.574f)*r,o+(u*1.016f-X*.346f)*r,.069f*r,LINER_PLATE);
   }
   if((i+index)%7==0){
     turn(m,o,X,Y,-.072f*r,1.001f*r,-.042f*r,.989f*r,LINER_GUIDE,4,a,.12f);
   }
 }
}
inline void stern(Mesh& m){
 loft(m,{{78,3,0,31,42},{122,0,0,35,49},{149,1,0,33,51},{166,0,0,27,42},{169,1,0,24,39}},
       LINER_GRAPHITE,.565f);
 for(int k=0;k<drives;k++)propulsion(m,k);
 for(int s:{-1,1}){
    float side=float(s);
    loft(m,{{53,0,39*side,16,6},{91,-3,44*side,20,12},{136,-4,45*side,22,14},
            {163,-11,42*side,15,12},{176,-15,37*side,8,7}},LINER_PLATE,.545f);
    loft(m,{{89,-12,28*side,12,16},{122,-18,28*side,21,24},{151,-18,28*side,19,23},
            {166,-17,28*side,14,20}},LINER_GUNMETAL,.49f);
    for(int k=0;k<2;k++){
       float x=108+20.f*k;
       loft(m,{{x,-20,29*side,19,22},{x+1,-20,29*side,20,23},{x+17,-20,29*side,20,23},
               {x+18,-20,29*side,19,22}},k?LINER_IVORY:LINER_PLATE,.57f,32);
    }
    for(int j=0;j<5;j++){
       float z=(19.f+j*3.23f)*side;
       trunk(m,v(125,-37,z),v(158,-37,z),.87f,j==1?LINER_BRONZE:LINER_GUNMETAL,4);
       m.tube(v(158,-37,z),v(169,-29,z),.87f,.62f,LINER_PLATE,10);
    }
    for(int j=0;j<11;j++){
       float x=109.f+j*3.71f;
       m.beam(v(x,-14,54*side),v(x+3.1f,11,57.4f*side),1.28f,LINER_GRAPHITE);
       m.beam(v(x,-14,54*side),v(x-2,-20,48*side),1.28f,LINER_BRONZE);
    }
    for(int j=0;j<22;j++){
       float x=98+j*2.55f,z=(j<11?40.f:38.f)*side;
       V a=v(x,-32,z),b=v(x+2.52f,-44.3f,z+side*7);
       m.beam(a,b,1.55f,LINER_RADIATOR);
       m.beam(b,b+Z*(7.1f*side),1.3f,LINER_GUNMETAL);
       m.beam(b+Z*(7.1f*side),a+Z*(7.1f*side),1.21f,LINER_GRAPHITE);
    }
    m.beam(v(98,-43.1f,48*side),v(157,-43.1f,47.5f*side),1.14f,LINER_BRONZE);
 }
}

inline void serviceKeel(Mesh& m){
 loft(m,{{90,-29,0,5,7},{106,-34,0,6,9},{143,-36,0,5,9.3f},
          {158,-33,0,3.8f,6},{172,-25,0,2.4f,3}},LINER_GRAPHITE,.48f,32);
 Dice dice{49330};
 for(float s:{-1.f,1.f}){
    for(int j=0;j<4;j++){
       float z=s*(2.15f+1.12f*j);
       auto a=v(92,-33,z),b=v(118,-40.46f,z),c=v(143,-41.24f,z),d=v(165,-31,z);
       float r=j?.363f:.581f;
       auto mat=j==2?LINER_BRONZE:LINER_GUNMETAL;
       trunk(m,a,b,r,mat,6);trunk(m,b,c,r,mat,6);trunk(m,c,d,r,mat,5);
    }
    for(int j=0;j<4;j++){
       V p=v(110+10.1f*j,-39.91f-.52f*j,8.5f*s);
       m.box(p,v(9.86f,2.81f,2.91f),LINER_PLATE);
       m.box(p-Y*1.41f,v(9.24f,.37f,2.37f),LINER_CABINS);
       for(float a:{-1.f,1.f}){
          V b=p+v(a*4.06f,-2.16f,1.81f*s);
          m.beam(p+X*(4.08f*a),b,.324f,LINER_RADIATOR);
          m.beam(b,b-Z*(3.46f*s),.311f,LINER_IVORY);
       }
       if(j==0||j==3){
          m.beam(p,p+v(0,-1.34f,1.81f*s),.34f,LINER_GRAPHITE);
          m.box(p+v(0,-1.54f,1.81f*s),v(.92f,.27f,.43f),LINER_WORK);
       }
       V q=p+Z*(7.98f*s)+Y*.69f;
       m.beam(p,q,.78f,LINER_GUNMETAL);
       trunk(m,q,v(q.x,-30,25*s),.45f,LINER_BRONZE);
    }
    for(int j=0;j<2;j++){
       float x=108+20*j;
       for(int k=0;k<4;k++){
          V p=v(x+2.42f+4.23f*k,-40.02f,31*s);
          m.seed=dice();
          m.box(p,v(3.91f,.41f,17.1f),k==0?LINER_GUNMETAL:LINER_PLATE);
          if(k==0||k==3){
             m.box(p-Y*.27f,v(3.23f,.25f,13.43f),LINER_GRAPHITE);
             for(int z=0;z<9;z++){
                V a=p+v(-1.51f,-.41f,z*1.421f-6.02f);
                m.beam(a,a+v(3.02f,-.22f,.33f),.25f,LINER_RADIATOR);
             }
          }else{
             for(int z=0;z<3;z++){
                m.box(p+v(0,-.31f,s*(z*4.06f-2.76f)),v(3.47f,.36f,3.79f),LINER_IVORY);
             }
          }
       }
       V o=v(x+7.82f,-40.56f,29.3f*s);
       m.beam(o-v(1.71f,0,4.91f),o+v(1.31f,0,0),.426f,LINER_OXIDE);
       m.beam(o+v(1.31f,0,0),o+v(-1.71f,0,4.91f),.426f,LINER_OXIDE);
    }
 }
 for(int j=0;j<10;j++){
    float x=103.f+5.23f*j;
    float y=(j<3?-37.3f-1.42f*j:j<8?-41.41f:-41.41f+(j-7)*2.1f);
    V a=v(x,y,0);
    m.box(a,v(5.1f,2.31f,3.3f),LINER_GUNMETAL);
    m.box(a-Y*1.17f,v(4.62f,.34f,2.61f),LINER_CABINS);
    if(j==3||j==8)m.box(a-Y*1.44f,v(1.84f,.26f,.24f),LINER_GUIDE);
 }
}

inline void tender(Mesh& m,V o,float side,float k){
 auto f=[&](float x,float h,float w){return Frame{o.x+x*k,o.y,o.z,h*k,w*k};};
 loft(m,{f(-5.3f,.21f,.31f),f(-3.9f,.81f,1.05f),f(-1.1f,1.16f,1.36f),
         f(3.35f,.83f,1.12f),f(4.09f,.48f,.79f)},LINER_IVORY,.78f,16);
 m.box(o+v(0,1.65f,0)*k,v(.89f,1.56f,.76f)*k,LINER_RADIATOR);
 m.box(o+v(-2.2f,-.89f,0)*k,v(1.7f,.26f,1.25f)*k,LINER_GLASS);
 for(int s:{-1,1}){
    float z=1.77f*s;
    m.beam(o-X*k,o+v(2.84f,-.35f,z)*k,.55f*k,LINER_GUNMETAL);
    m.tube(o+v(1,-.28f,z)*k,o+v(4.28f,-.28f,z)*k,.42f*k,.32f*k,LINER_OXIDE,10);
    m.tube(o+v(4.29f,-.28f,z)*k,o+v(4.42f,-.28f,z)*k,.22f*k,.21f*k,LINER_GUIDE,8);
 }
 m.beam(o+Y*(1.9f*k),o+v(0,1.9f*k,side*9.41f),.61f,LINER_PLATE);
}
inline void hotel(Mesh& m,float x,float y,float z,float side,int bays){
 for(int j=0;j<bays;j++){
   V o=v(x+5.23f*j,y,z);
   m.box(o,v(5.1f,2.1f,1.12f),LINER_CABINS);
   m.box(o+Y*1.14f+Z*(.27f*side),v(5.21f,.32f,1.53f),LINER_IVORY);
   m.box(o-Y*1.18f+Z*(.25f*side),v(5.21f,.43f,1.38f),LINER_GUNMETAL);
   m.box(o-X*2.35f+Z*(side*.57f),v(.49f,2.4f,.55f),LINER_PLATE);
 }
}
inline void wharf(Mesh& m,float s){
 Dice d{s>0?37421u:87421u};
 loft(m,{{-158,-10,24*s,8,7},{-141,-15,29*s,15,12},{-116,-22,35*s,17.4f,17},
          {-85,-23,38*s,18,19.5f},{79,-23,38*s,18,19.5f},{111,-19,34*s,17,18},
          {139,-15,29*s,11,12}},LINER_GRAPHITE,.5f,48);
 m.box(v(-10,-25,19.91f*s),v(205,16,2.42f),LINER_GRAPHITE);
 for(int j=0;j<piers;j++){
    float x=pier(j);m.seed=d();
    bool heavy=(j==0||j==3||j==7);
    V a=v(x,-26,18.3f*s),b=v(x,-41,25*s),c=v(x,-42,44*s);
    float w=heavy?3.11f:1.55f;
    m.beam(a,b,w,LINER_PLATE);m.beam(b,c,w,LINER_PLATE);
    m.beam(c,v(x,-30,57*s),w,LINER_PLATE);
    m.beam(v(x,-30,57*s),v(x,-7,47*s),w,LINER_GUNMETAL);
    m.beam(a,v(x,-14,10*s),w,LINER_BRONZE);
    m.beam(b,v(x+7,-37,17*s),1.01f,LINER_GUNMETAL);
    if(heavy){
       m.box(c-Y*1.32f,v(5.31f,1.91f,5.6f),LINER_RADIATOR);
       m.box(c-Y*2.36f,v(3.31f,.17f,1.56f),LINER_GLASS);
       for(int l=0;l<4;l++)m.box(c+v(-1.3f+l*.74f,-2.46f,.15f),v(.4f,.14f,.46f),l==0?LINER_RED:LINER_WORK);
    }
    V p=flood(j,s);
    m.beam(a,p+Y*.72f,.92f,LINER_PLATE);
    m.box(p+Y*.56f,v(2.56f,1,1.41f),LINER_GUNMETAL);
    m.box(p+Y*.036f,v(2.05f,.17f,.82f),j==0||j==3||j==6?LINER_GUIDE:LINER_WORK);
    if(j==piers-1)continue;
    bool closed=(s<0?(j==1||j==2||j==5):(j==0||j==4||j==5));
    float e=(j==0||j==6)?5.f:0.f;
    float y=-21+.48f*e,z=(38-e*.47f)*s,h=20.7f-e*.38f;
    if(closed){
       loft(m,{{x+2,y,z,h-.3f,17},{x+4.8f,y,z,h+1.9f,20.72f},{x+21.4f,y,z,h+2.35f,20.72f},
                {x+26,y,z,h,17}},j==4?LINER_OXIDE:LINER_IVORY,.48f,32);
       for(int k=0;k<4;k++){
          float q=x+6.6f+4.4f*k;
          m.box(v(q,y-h-2.27f,z+1.2f*s),v(3.76f,1.05f,14.f),k==0?LINER_GUNMETAL:LINER_PLATE);
          if(k==0||k==2)m.box(v(q,y-h-2.85f,z+1.2f*s),v(2.21f,.43f,10.6f),LINER_RADIATOR);
       }
       trunk(m,v(x+3,y-h-1,z+9*s),v(x+23,y-h-1.6f,z+9*s),.61f,LINER_BRONZE,4);
    }else{
       m.box(v(x+14,-38.88f,35*s),v(26.4f,4.32f,21),LINER_GUNMETAL);
       for(int k=0;k<3;k++){
          float q=x+6+7.82f*k;
          V u=v(q,-41.24f,35.65f*s);
          m.box(u,v(7.46f,1.51f,17.32f),LINER_GRAPHITE);
          m.box(u-Y*.86f,v(5.81f,.87f,11.44f),k%2?LINER_RADIATOR:LINER_GUNMETAL);
          for(int l=0;l<7;l++){
             m.box(u+v(0,-1.47f,(l-3)*1.44f),v(6.39f,.48f,.32f),LINER_PLATE);
          }
          m.box(u+v(0,-1.04f,-7*s),v(5.31f,1.05f,1.86f),LINER_CABINS);
          m.beam(u+v(-2,-.69f,7*s),u+v(3,-4.05f,9*s),1.21f,LINER_BRONZE);
          m.beam(u+v(3,-4.05f,9*s),u+v(3,-3.93f,2*s),.81f,LINER_PLATE);
       }
       loft(m,{{x+4,-13,46*s,6,6},{x+9,-15,49*s,8,12.5f},{x+18,-15,49*s,8,12.5f},
                {x+24,-13,46*s,6,6}},LINER_PLATE,.54f,24);
       hotel(m,x+9,-16.f,61.32f*s,s,3);
    }
    V apron=v(x+14.25f,-30,18.47f*s);
    m.box(apron,v(21,8.5f,2.67f),LINER_GUNMETAL);
    m.box(apron-Z*(s*1.234f),v(16,6.17f,.79f),LINER_GRAPHITE);
    m.box(apron+v(0,2.12f,-1.73f*s),v(14,.46f,.45f),j%3?LINER_WORK:LINER_GUIDE);
    m.box(apron-v(0,4.52f,1.53f*s),v(21.3f,1.78f,5),LINER_PLATE);
    for(int k=0;k<5;k++){
       m.box(apron+v(-7.f+3.4f*k,-4.59f,-4*s),v(2.21f,.57f,.44f),LINER_CABINS);
    }
    if(!closed&&j!=6)tender(m,apron+v(.66f,-5.7f,-10.54f*s),s,.79f+.37f*d());
    for(int k=0;k<3;k++){
       V u=v(x+8+6*k,-21.5f,(9.f+.7f*k)*s);
       m.box(u,v(5.66f,7.81f,9.3f),LINER_RADIATOR);
       m.box(u-Y*4.1f,v(5.52f,1.4f,9.16f),LINER_PLATE);
       m.box(u-Y*4.85f,v(4.78f,.42f,7.23f),LINER_CABINS);
    }
 }
 for(int k=0;k<2;k++){
    float z=(3.42f+.91f*k)*s;
    trunk(m,v(-110,-24.12f,z),v(107,-24.12f,z),.38f,LINER_BRONZE,31);
 }
 for(int i=0;i<2;i++){
   float z=(48.3f+i*2.16f)*s;
   trunk(m,v(-89,-39.81f,z),v(84,-39.81f,z),.72f,i?LINER_PLATE:LINER_BRONZE,19);
   m.beam(v(-89,-39.81f,z),v(-116,-33,41*s),1.38f,LINER_GUNMETAL);
   m.beam(v(84,-39.81f,z),v(117,-33,41*s),1.38f,LINER_GUNMETAL);
 }
}

inline void spans(Mesh& m){
 for(int j:{0,3,7}){
    float x=pier(j);V o=v(x,-41,0);
    for(int q:{-1,1}){
       float u=float(q);
       V toe=o+v(u*2.7f,-5.24f,0),cap=o+v(u*2.7f,1.64f,0);
       m.beam(toe-Z*22,toe+Z*22,1.12f,LINER_PLATE);
       m.beam(cap-Z*22,cap+Z*22,1.12f,LINER_GUNMETAL);
       for(int a=-5;a<5;a++){
          m.beam(toe+Z*(a*4.4f),cap+Z*((a+1)*4.4f),.39f,LINER_BRONZE);
          m.beam(cap+Z*(a*4.4f),toe+Z*((a+1)*4.4f),.42f,LINER_PLATE);
       }
       V tail=toe+Z*(22*u);
       m.beam(tail,o+Z*(31*u),1.71f,LINER_PLATE);
       m.beam(tail,o+Z*(18*u)+Y*10,1.73f,LINER_GRAPHITE);
       m.beam(cap+Z*(21.9f*u),o+Z*(25*u),1.31f,LINER_PLATE);
       m.box(tail,v(4.1f,2.4f,3.8f),LINER_GRAPHITE);
       m.box(tail-Y*1.16f,v(2.32f,.48f,1.93f),LINER_PLATE);
       for(int l=-1;l<=1;++l)
          m.box(tail-Y*1.412f+X*(.5f*l),v(.29f,.19f,.81f),LINER_RED);
    }
    m.tube(o-Z*23,o+Z*23,2.17f,2.17f,LINER_CABINS,16);
    m.box(o-Y*5.41f,v(4.66f,1.51f,43),LINER_GUNMETAL);
    m.box(o-Y*6.28f,v(3.21f,.54f,33.2f),LINER_RADIATOR);
    for(int k=-3;k<=3;k++){
       m.box(o+v(0,-6.61f,k*4.98f),v(4.85f,.42f,1.12f),LINER_PLATE);
       for(float side:{-1.f,1.f})
          m.box(o+v(side*.69f,-6.86f,k*4.98f),v(.92f,.15f,.19f),j==3?LINER_GUIDE:LINER_WORK);
    }
 }
}
inline void rotunda(Mesh& m){
 const V o=terminal();
 auto ring=[&](float h,float r,float end,float top,U mat){
    turn(m,o,-Y,X,h,r,end,top,mat,128);
 };
 auto trim=[&](float h,float end,float r,float inner,U mat){
    band(m,o,-Y,X,h,end,r,inner,mat,128);
 };
 m.tube(o+Y*23,o-Y*5,35,23,LINER_GUNMETAL,96);
 ring(-10,36,0,40,LINER_PLATE);
 ring(0,40,1.71f,40,LINER_BRONZE);
 ring(1.71f,40,2.68f,36,LINER_GRAPHITE);
 ring(2.68f,36,11.31f,34,LINER_CABINS);
 trim(6.7f,7.44f,36.73f,34,LINER_PLATE);
 ring(11.31f,34,13.16f,30,LINER_PLATE);
 ring(13.16f,30,13.16f,16.9f,LINER_GRAPHITE);
 ring(13.16f,16.9f,9.76f,14.4f,LINER_CABINS);
 trim(12.38f,13.81f,23.44f,21.32f,LINER_BRONZE);
 trim(13.45f,13.73f,21.44f,20.98f,LINER_WORK);
 trim(12.24f,14.01f,29.52f,29,LINER_PLATE);
 trim(13.24f,14.25f,17.92f,16.91f,LINER_IVORY);
 m.tube(o-Y*4,o-Y*10,15.2f,14.56f,LINER_GLASS,72);
 m.tube(o-Y*10,o-Y*14,10.18f,9.21f,LINER_RADIATOR,72);
 trim(13.44f,14.57f,9.41f,8.35f,LINER_IVORY);
 m.tube(o-Y*14,o-Y*15,6.83f,6.01f,LINER_GLASS,64);
 trim(14.98f,15.17f,4.87f,4.52f,LINER_GUIDE);
 Dice rng{431};
 for(int j=0;j<36;j++){
    float a=2*PI*j/36;
    V u=spoke(X,Z,a),w=cross(-Y,u);
    m.seed=rng();
    V p=o+u*39.54f-Y*1.32f,q=o+u*34.74f-Y*11.38f;
    m.beam(p,q,j%3?1.02f:2.27f,LINER_GUNMETAL);
    m.beam(q,o+u*29.31f-Y*13.38f,1.42f,LINER_PLATE);
    if(j%3==1){
       turn(m,o,-Y,X,.96f,39.99f,11.57f,35.42f,j==28?LINER_OXIDE:LINER_IVORY,4,a,.163f);
       turn(m,o,-Y,X,11.57f,35.42f,13.86f,28.77f,LINER_PLATE,4,a,.163f);
    }else{
       turn(m,o,-Y,X,13.18f,28,13.25f,24.21f,LINER_RADIATOR,4,a+.028f,.112f);
       turn(m,o,-Y,X,13.23f,19.78f,13.31f,18.33f,LINER_CABINS,4,a+.028f,.125f);
       m.beam(p,p+w*4.13f,.61f,LINER_BRONZE);
    }
    if(j%3==0){
       m.beam(o+u*28.7f-Y*13.67f,o+u*11.55f-Y*12.33f,1.24f,LINER_PLATE);
       m.beam(o+u*11.55f-Y*12.33f,o+u*8.81f-Y*14.15f,.68f,LINER_BRONZE);
       m.beam(o+u*9.5f-Y*14.21f,o+u*5.1f-Y*15.25f,.31f,LINER_GUNMETAL);
       m.beam(p,p+u*2.41f-Y*3,1.26f,LINER_PLATE);
       m.beam(p+u*2.41f-Y*3,p+u*2.41f-Y*4,.62f,LINER_WORK);
    }
 }
 trim(7.7f,8.89f,43.32f,41.28f,LINER_GUNMETAL);
 trim(7.84f,8.02f,43.49f,43.23f,LINER_BRONZE);
 for(int j=0;j<12;j++){
    V u=spoke(X,Z,2*PI*j/12);
    m.beam(o+u*34.73f-Y*10.1f,o+u*42.46f-Y*8,1.86f,LINER_PLATE);
    m.beam(o+u*38.68f,o+u*42.46f-Y*8,1.17f,LINER_BRONZE);
 }
}
inline void bow(Mesh& m){
 loft(m,{{-273,1,0,3.1f,5.1f},{-261,-4,0,9,16},{-234,-7,0,14,26},
          {-199,-8,0,17,34},{-158,-10,0,13,39},{-122,-6,0,12,24}},LINER_GRAPHITE,.7f,56);
 loft(m,{{-267,-6,0,1.47f,8},{-256,-12,0,4.31f,16},{-233,-16,0,7.81f,25},
          {-206,-17,0,5.41f,28}},LINER_PLATE,.61f,48);
 for(float s:{-1.f,1.f}){
    loft(m,{{-264,-6,12*s,1.79f,1.51f},{-251,-9,21*s,4.7f,4.21f},
            {-219,-8,32*s,8.14f,6.44f},{-165,-3,43*s,14,7},
            {-130,1,46*s,19,6},{-97,2,47*s,13,5}},LINER_IVORY,.53f);
    loft(m,{{-253,0,13*s,2.21f,1.6f},{-221,2,32*s,6.81f,4.06f},
            {-174,3,42*s,9.36f,5.82f},{-126,7,48*s,8.21f,4.82f}},LINER_OXIDE,.52f);
    for(int j=0;j<6;j++){
       float x=-255+5.33f*j,z=(14+1.64f*j)*s;
       V a=v(x,-14.f-1.42f*j,z),b=v(x+5,-22.3f-.43f*j,z);
       m.beam(a,b,1.04f,LINER_GUNMETAL);m.beam(b,b-Z*(8*s),1.01f,LINER_PLATE);
    }
    m.beam(v(-244,-7,12*s),v(-267,-11,11*s),2.32f,LINER_PLATE);
    V tip=v(s>0?-285.f:-277.f,-13,11*s);
    m.tube(v(-267,-11,11*s),tip,1.11f,.41f,LINER_GUNMETAL,12);
    m.tube(tip,tip-X*.68f,.36f,.33f,LINER_RED,12);
    m.beam(v(-265,-11,11*s),v(-268,-7,0),1.18f,LINER_GUNMETAL);
 }
 loft(m,{{-254,-15,0,2.2f,4.6f},{-237,-22,0,4.42f,10.8f},{-209,-27,0,6.25f,13.3f},
          {-188,-29,0,4.38f,10}},LINER_GUNMETAL,.62f,36);
 for(int k=0;k<8;k++){
    V q=v(-239+3.32f*k,-25.15f-.81f*k,0);
    m.box(q,v(2.82f,1.26f,13.21f),LINER_IVORY);
    m.box(q-Y*.78f,v(1.5f,.5f,11.56f),k%3?LINER_CABINS:LINER_RADIATOR);
 }
 rotunda(m);
}

inline Mesh assemble(){
 Mesh m;m.vertices.reserve(720000);m.faces.reserve(240000);
 loft(m,{{-272,3,0,2.1f,5.3f},{-252,4,0,9.1f,17},{-205,6,0,17,33},
          {-155,7,0,21,45},{-74,8,0,25.4f,49},{51,6,0,26,52},
          {107,4,0,29,51},{143,5,0,26,44}},LINER_PLATE,.59f,64);
 loft(m,{{-241,11,0,2,17},{-206,15,0,7.44f,34},{-158,17,0,11.43f,44},
          {-101,18,0,9,47},{-76,20,0,11,37}},LINER_IVORY,.535f,48);
 loft(m,{{-110,24,0,3.8f,15},{-69,27,0,9.23f,28},{32,28,0,12,30},
          {81,31,0,11,26},{114,29,0,6,20}},LINER_GUNMETAL,.49f,40);
 for(float side:{-1.f,1.f}){
    for(int j=0;j<5;j++){
       float x=-90+j*38.f;
       loft(m,{{x,11,43*side,6,7},{x+12,12,45*side,13,13},
               {x+26,12,45*side,13,13},{x+35,11,43*side,8,7}},LINER_PLATE,.52f,24);
       hotel(m,x+14.2f,9,57.81f*side,side,3);
       m.beam(v(x+3,17,42*side),v(x+12,34,32*side),3.12f,LINER_BRONZE);
       m.beam(v(x+12,34,32*side),v(x+33,30,27*side),3.12f,LINER_GUNMETAL);
    }
    wharf(m,side);
 }
 for(int j=0;j<4;j++){
    float x=17.f+17.61f*j;
    m.box(v(x,38,0),v(16.33f,9.54f,33.2f),LINER_PLATE);
    m.box(v(x,43,0),v(13.45f,3.31f,26.8f),LINER_CABINS);
    m.box(v(x,45,0),v(15.7f,1.3f,28.5f),LINER_IVORY);
    if(j==1||j==3){
       m.tube(v(x,45,0),v(x,54,0),2.1f,1.12f,LINER_RADIATOR,12);
       m.tube(v(x,54,0),v(x,61,0),.67f,.28f,LINER_PLATE,12);
       m.box(v(x,61,0),v(.51f,.74f,.51f),LINER_RED);
    }
 }
 m.box(v(0,-18,0),v(243,9,27),LINER_GRAPHITE);
 for(int j=-7;j<=7;j++){
    m.box(v(j*15.3f,-22.94f,0),v(13.61f,2.06f,7.44f),LINER_RADIATOR);
    m.box(v(j*15.3f,-24.12f,0),v(11.9f,.36f,4.38f),LINER_CABINS);
 }
 spans(m);
 bow(m);
 stern(m);
 serviceKeel(m);
 return m;
}
}
