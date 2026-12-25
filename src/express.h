#pragma once
#include "coachwork.h"

namespace coachwork {
inline float brake(int s,float t){
    float delay=s>0?-.19f:.19f;
    float x0=t+delay-57.898f;
    return .165f+.531f*expf(-x0*x0*5.13f);
}
struct ExpressBody : Fittings {
 struct Station {float at,offset,rise,width,depth;};
 V point(Station k,float theta) const {
    auto curve=[](float f){return copysignf(powf(fabsf(f),.816f),f);};
    return pos(k.offset+k.width*curve(cosf(theta)),k.rise+k.depth*curve(sinf(theta)),k.at);
 }
 void skin(Station a,Station b,U material,float start=0,float finish=2*PI,int count=44){
    V u=point(a,start),v0=point(b,start);
    for(int k=1;k<=count;k++){
       float q=mix(start,finish,k/float(count));
       V l=point(a,q),r=point(b,q);
       m.quad(u,l,r,v0,material);
       u=l;v0=r;
    }
 }
 void cap(Station a,U material,int count=44){
    V c=pos(a.offset,a.rise,a.at);
    for(int j=0;j<count;j++)m.tri(c,point(a,j*2*PI/count),point(a,(j+1)*2*PI/count),material);
 }
 void fuselage(){
    Station shell[]={{-2.283f,0,.033f,.464f,.203f},{-2.207f,0,.054f,.647f,.264f},
       {-1.996f,0,.068f,.766f,.311f},{-1.6f,0,.039f,.812f,.376f},
       {-.895f,0,.009f,.789f,.422f},{-.142f,0,-.013f,.688f,.408f},
       {.733f,0,-.043f,.629f,.362f},{1.21f,0,-.062f,.557f,.274f},
       {1.86f,0,-.094f,.449f,.178f},{2.36f,0,-.106f,.338f,.132f},
       {2.68f,0,-.095f,.221f,.089f},{2.78f,0,-.085f,.096f,.044f}};
    cap(shell[0],INK);cap(shell[11],ALLOY);
    for(int j=0;j<11;j++){
       skin(shell[j],shell[j+1],j==0?HULL:j==1?ALLOY:j>6?BODY:LACQUER,0,PI,32);
       skin(shell[j],shell[j+1],j==10?BRASS:HULL,PI,2*PI,32);
       for(float q:{-.082f,PI+.082f}){
          line(point(shell[j],q),point(shell[j+1],q),.018f,ALLOY);
       }
    }
    for(int s:{-1,1}){
       line(pos(s*.226f,-.21f,-2.14f),pos(s*.389f,-.361f,-.77f),.058f,INK);
       line(pos(s*.389f,-.361f,-.77f),pos(s*.31f,-.306f,1.26f),.066f,ALLOY);
       line(pos(s*.31f,-.306f,1.26f),pos(s*.15f,-.14f,2.617f),.051f,HULL);
       plate(s*.149f,.016f,2.378f,.119f,.059f,.166f,WARM);
       for(int j=0;j<5;j++)plate(s*.219f,-.39f,-1.03f+j*.244f,.317f,.074f,.047f,HULL);
    }
    plate(0,.026f,-2.287f,.488f,.245f,.056f,HULL);
    plate(0,.056f,-2.319f,.366f,.127f,.031f,INK);
    for(int g=-4;g<=4;g++)plate(g*.038f,.048f,-2.342f,.021f,.064f+.015f*(g&1),.019f,g==-4?BRASS:ALLOY);
    for(int s:{-1,1}){
       V carry=pos(s*.118f,.144f,-2.317f);
       for(int j=0;j<=12;j++){
          float r=j/12.f;
          V at=pos(s*(.161f+.467f*r),.146f-.135f*r*r,-2.324f+.158f*r*r);
          bar(carry,at,.042f,j==3||j==9?BRASS:TAIL);
          carry=at;
       }
    }
 }
 void bead(float x0,float h,float z0,float r,U mat){
    Station last{};
    for(int i=1;i<12;i++){
       float q=i*PI/12;
       Station next={z0-r*cosf(q),x0,h,r*sinf(q),r*sinf(q)};
       if(i==1||i==11){
          V pole=pos(x0,h,z0+(i==1?-r:r));
          for(int k=0;k<22;k++)m.tri(pole,point(next,k*PI/11),point(next,(k+1)*PI/11),mat);
       }
       if(i>1)skin(last,next,mat,0,2*PI,22);
       last=next;
    }
 }
 void cabin(){
    float a=-.063f;
    Station hood[]={{-.899f,a,.323f,.303f,.158f},{-.689f,a,.343f,.444f,.369f},
        {-.415f,a,.361f,.509f,.465f},{-.127f,a,.358f,.526f,.509f},
        {.201f,a,.343f,.522f,.502f},{.525f,a,.289f,.497f,.426f},
        {.836f,a,.232f,.472f,.332f},{1.121f,a,.184f,.395f,.204f},
        {1.338f,a,.119f,.297f,.093f},{1.409f,a,.073f,.173f,.036f}};
    plate(a,.386f,.078f,.723f,.081f,1.211f,INK);
    plate(a,.487f,-.336f,.494f,.313f,.196f,HULL);
    plate(a,.648f,-.34f,.286f,.179f,.167f,INK);
    bead(a,.525f,-.049f,.183f,HULL);
    bead(a,.698f,-.026f,.131f,BODY);
    plate(a,.709f,.076f,.204f,.063f,.091f,WINDSCREEN);
    for(int s:{-1,1}){
       V shoulder=pos(a+s*.156f,.562f,-.052f),elbow=pos(a+s*.214f,.458f,.128f);
       line(shoulder,elbow,.067f,HULL);
       line(elbow,pos(a+s*.087f,.546f,.257f),.047f,INK);
    }
    plate(a,.438f,.487f,.571f,.161f,.174f,INK);
    for(int i=-3;i<=3;i++)plate(a+i*.062f,.519f,.432f,.034f,.015f,.04f,i%3?DRIVE:BRASS);
    for(int j=0;j<9;j++){
       U mat=j<2?(j==1?HULL:LACQUER):j==8?ALLOY:PANE;
       skin(hood[j],hood[j+1],mat,0,PI,30);
       for(float q:{.032f,PI-.032f})line(point(hood[j],q),point(hood[j+1],q),.027f,ALLOY);
    }
    for(int j:{1,2,6,8})for(int g=0;g<22;g++){
       line(point(hood[j],PI*g/22.f),point(hood[j],PI*(g+1)/22.f),j==2?.023f:.012f,j==6?BRASS:HULL,6);
    }
    for(int j=2;j<8;j++)line(point(hood[j],1.348f),point(hood[j+1],1.348f),.013f,INK);
    Station aft[]={{-2.118f,0,.199f,.267f,.097f},{-1.94f,0,.206f,.447f,.211f},
       {-1.538f,0,.236f,.544f,.317f},{-1.147f,0,.237f,.548f,.351f},
       {-.899f,0,.253f,.506f,.367f},{-.637f,-.028f,.302f,.438f,.372f}};
    for(int j=0;j<5;j++){
       auto k=aft[j],l=aft[j+1];
       skin(k,l,j==0?HULL:BODY,0,PI,30);
       k.depth+=.011f;l.depth+=.011f;
       skin(k,l,j==2?HULL:LACQUER,1.431f,1.82f,5);
       for(float q:{.768f,2.374f}){
          line(point(k,q),point(l,q),.022f,HULL);
          if(j<3)line(point(k,q+.092f),point(l,q+.092f),.012f,BRASS);
       }
    }
    for(int s:{-1,1}){
       float edge=s*.292f;
       for(int j=0;j<3;j++){
          V root=pos(edge,.489f+j*.013f,-1.471f+j*.28f);
          line(root,root+y*.089f,.036f,INK);
          line(root+y*.089f,root+y*.104f,.022f,BRASS);
       }
       line(pos(edge,.582f,-1.471f),pos(edge,.608f,-.91f),.021f,ALLOY);
       V origin=pos(s*.165f,.555f,-1.644f);
       line(origin,pos(s*.14f,.649f,-1.213f),.019f,INK);
       bar(pos(s*.165f,.649f,-1.213f),pos(s*.103f,.637f,-.911f),.022f,HULL);
    }
    plate(-.094f,.611f,-1.187f,.243f,.063f,.264f,HULL);
    plate(-.094f,.649f,-1.187f,.201f,.016f,.204f,INK);
    for(int g=-2;g<=2;g++)
       plate(-.094f+.032f*g,.661f,-1.187f,.014f,.019f,g==1?.058f:.136f,g==-2?BRASS:ALLOY);
    for(int j:{2,4})for(int k=0;k<28;k++){
       float q0=k*PI/28,q1=(k+1)*PI/28;
       bar(point(aft[j],q0),point(aft[j],q1),.031f,(k%9==0)?ALLOY:INK);
    }
    for(int s:{-1,1})for(int k=0;k<6;k++){
       float z0=-1.751f+.129f*k;
       bar(pos(s*.534f,.397f,z0),pos(s*.372f,.482f+.014f*k,z0-.046f),.035f,HULL);
    }
 }
 void sponson(int s){
    auto k=[=](float at,float a,float b,float w,float h){return Station{at,a*s,b,w,h};};
    Station shell[]={
      k(-2.486f,1.017f,-.062f,.171f,.141f),k(-2.412f,1.017f,-.062f,.229f,.172f),
      k(-2.254f,1.018f,-.042f,.281f,.234f),k(-2.036f,1.02f,-.019f,.312f,.321f),
      k(-1.719f,1.043f,.007f,.342f,.343f),k(-1.302f,1.072f,.035f,.319f,.328f),
      k(-.772f,1.104f,.072f,.266f,.28f),k(-.125f,1.146f,.089f,.194f,.21f),
      k(.562f,1.153f,.098f,.094f,.12f),k(.78f,1.12f,.103f,.04f,.04f)};
    cap(shell[9],HULL);
    for(int j=0;j<9;j++){
       auto a=shell[j],b=shell[j+1];
       skin(a,b,j==0?BRASS:j==1?HULL:j<4?LACQUER:j==7?BRASS:BODY,.045f,PI-.045f,22);
       skin(a,b,j==1?ALLOY:INK,PI-.045f,2*PI+.045f,22);
       float q=s<0?PI-.098f:.098f;
       line(point(a,q),point(b,q),.016f,HULL);
       if(j>=4&&j<=7){
          q=s<0?1.977f:1.166f;
          a.depth+=.009f;b.depth+=.009f;
          skin(a,b,j==6?INK:LACQUER,q-.13f,q+.13f,5);
       }
    }
    Station trim[]={shell[0],k(-2.507f,1.017f,-.062f,.166f,.132f),
       k(-2.49f,1.017f,-.062f,.124f,.094f),k(-2.35f,1.017f,-.062f,.084f,.063f)};
    skin(trim[0],trim[1],ALLOY);skin(trim[1],trim[2],INK);skin(trim[2],trim[3],DRIVE);
    cap(trim[3],ENGINE);
    for(int g=-1;g<=1;g++){
       plate(s*1.017f,-.061f+g*.054f,-2.493f,.26f-.031f*abs(g),.014f,.064f,HULL);
       plate(s*1.017f,-.051f+g*.054f,-2.522f,.214f-.042f*abs(g),.017f,.028f,g?DRIVE:ENGINE);
    }
    for(int j=0;j<6;j++){
       float q=j*2*PI/6;
       line(point(trim[1],q),point(trim[2],q+.09f),.014f,ALLOY,6);
    }
    for(int j=0;j<20;j++){
       float angle=2*PI*j/20;
       line(point(shell[1],angle),point(shell[2],angle+.165f*s),.014f,j%4==0?BRASS:INK,6);
    }
    for(int j=0;j<9;j++){
       float q=1.015f+.142f*j;
       bar(point(shell[3],q),point(shell[4],q-.106f*s),.035f,HULL);
    }
    for(int j=0;j<4;j++){
       float at=-.26f+j*.296f,edge=.982f+.06f*j;
       line(pos(s*.61f,.037f,at-.139f),pos(s*edge,.099f,at),.032f,j==2?BRASS:HULL);
    }
    Station rail[]={
      k(.492f,1.12f,.088f,.101f,.143f),k(.836f,1.001f,.105f,.141f,.167f),
      k(1.284f,.872f,.087f,.181f,.156f),k(1.643f,.697f,.057f,.174f,.157f),
      k(2.032f,.477f,.019f,.174f,.128f),k(2.324f,.339f,-.011f,.159f,.079f),
      k(2.617f,.192f,-.014f,.069f,.043f)};
    for(int j=0;j<6;j++){
       Station a=rail[j],b=rail[j+1];
       skin(a,b,j==1?HULL:j==2?LACQUER:BODY,0,2*PI,24);
       a.depth+=.008f;b.depth+=.008f;
       skin(a,b,j==5?WARM:BRASS,1.41f,1.72f,4);
    }
    cap(rail[0],HULL,24);cap(rail[6],ALLOY,24);
    line(pos(s*.43f,.049f,1.246f),pos(s*.927f,.022f,1.045f),.084f,INK);
    line(pos(s*.623f,.042f,-1.7f),pos(s*1.091f,.116f,-1.596f),.141f,HULL);
    for(int r:{-1,1}){
       V last=pos(s*(.718f+.046f*r),.088f,-1.481f);
       for(int j=1;j<=10;j++){
          float q=j*.1f;
          V at=pos(s*(.718f+.046f*r+.148f*sinf(PI*q)),.088f-.167f*sinf(PI*q)+.044f*r,-1.481f+1.605f*q);
          line(last,at,j==2||j==9?.058f:.032f,j==2||j==9?ALLOY:r>0?BRASS:INK);
          last=at;
       }
    }
 }
 void vane(int s,float t){
    float r=brake(s,t);
    auto at=[&](float u,float v0,float offset){
       float edge=.771f+u*.468f+.051f*v0;
       float l=.77f*v0*(1-.35f*u);
       return pos(s*edge,.396f-.049f*u+sinf(r)*l+cosf(r)*offset,-1.411f-cosf(r)*l+sinf(r)*offset);
    };
    line(pos(s*.678f,.336f,-1.411f),at(1,0,0),.049f,HULL);
    line(at(.56f,.71f,-.027f),pos(s*.932f,.138f,-1.832f),.053f,INK);
    line(at(.63f,.79f,-.018f),pos(s*.997f,.249f,-1.761f),.027f,ALLOY);
    for(int j=0;j<6;j++){
       float l=j/6.f,h=(j+1)/6.f;
       for(int k:{-1,1}){
          float z=k*.019f;
          m.quad(at(l,0,z),at(h,0,z),at(h,1,z),at(l,1,z),k<0?INK:j==0?BRASS:j==5?HULL:LACQUER);
       }
       bar(at(l,1,0),at(h,1,0),.039f,j>0&&j<5?TAIL:ALLOY);
    }
    for(int j:{0,1})bar(at(float(j),0,0),at(float(j),1,0),.044f,HULL);
    for(int j=0;j<4;j++){
       float l=.269f+.121f*j;
       line(at(l,.185f,.028f),at(l,.623f,.028f),.014f,INK,6);
    }
 }
 void build(float t){
    fuselage();cabin();
    for(int s:{-1,1}){sponson(s);vane(s,t);}
 }
};
inline void express(Mesh& m,V p,float scale,float t){
    ExpressBody ship{{m,p,X*scale,Y*scale,Z*scale,scale}};
    ship.build(t);
}
}
