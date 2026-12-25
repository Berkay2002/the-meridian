#pragma once
#include "mesh.h"
#include <algorithm>
#include <array>
namespace interurban {

struct Frame{
 float x,y,z,h,w;
 V centre()const{return v(x,y,z);}
 Frame lift(float offset)const{return {x,y,z,h+offset,w+offset};}
 Frame along(float shift)const{return {x+shift,y,z,h,w};}
 static float curved(float f,float exponent){
   return copysignf(powf(fabsf(f),exponent),f);
 }
 V edge(float angle,float exp=.753f)const{
   return centre()+v(0,curved(sinf(angle),exp)*h,curved(cosf(angle),exp)*w);
 }
 V normal(float angle,float exp)const{
   return unit(v(0,curved(sinf(angle),2-exp)/h,curved(cosf(angle),2-exp)/w));
 }
};
inline Frame span(Frame a,Frame b,float u){
 return {mix(a.x,b.x,u),mix(a.y,b.y,u),mix(a.z,b.z,u),mix(a.h,b.h,u),mix(a.w,b.w,u)};
}

struct Vessel {
 Mesh m;
 Dice d{9853171};
 void plate(V p,V dim,U mat,float key=.43f){
   m.seed=key;
   m.box(p,dim,mat);
 }
 void pipe(V a,V b,float r,U mat,int steps=9){
   m.seed=.19f+.62f*d();
   m.tube(a,b,r,r,mat,steps);
 }
 void rib(V a,V b,float w,U mat){
   m.seed=.13f+.74f*d();
   m.beam(a,b,w,mat);
 }
 void skin(Frame a,Frame b,U mat,int count=32,float exp=.753f,
           float from=0,float to=2*PI,bool closed=true){
   auto panelNormal=[&](Frame f,float phi,V course){
     V outward=f.normal(phi,exp);
     return unit(outward-X*(dot(outward,course)/(b.x-a.x)));
   };
   float key=m.seed;
   V start=a.edge(from,exp),end=b.edge(from,exp);
   V l=start,r=end;
   V na=panelNormal(a,from,r-l),nb=panelNormal(b,from,r-l);
   for(int i=1;i<=count;i++){
     float theta=mix(from,to,float(i)/count);
     bool seam=i==count&&fabsf(to-from-2*PI)<1.e-5f;
     V q=seam?end:b.edge(theta,exp),s=seam?start:a.edge(theta,exp);
     V nc=panelNormal(b,theta,q-s),nd=panelNormal(a,theta,q-s);
     m.seed=key;
     m.smoothTri(l,r,q,mat,na,nb,nc);
     m.smoothTri(q,s,l,mat,nc,nd,na);
     if(closed){
       m.tri(l,s,a.centre(),mat);
       m.tri(r,b.centre(),q,mat);
     }
     l=s;r=q;na=nd;nb=nc;
   }
 }
 void strip(Frame a,Frame b,float u,float w,float lift,U mat,int steps=5,float exp=.753f){
   Frame c=a.lift(lift),e=b.lift(lift);
   m.seed=.134f+.78f*d();
   skin(c,e,mat,steps,exp,u,w,false);
   for(float angle:{u,w})
      m.quad(a.edge(angle,exp),b.edge(angle,exp),e.edge(angle,exp),c.edge(angle,exp),FERRY_GRAPHITE);
   for(Frame p:{a,b})for(int i=0;i<steps;i++){
     float l=mix(u,w,float(i)/steps),r=mix(u,w,float(i+1)/steps);
     m.quad(p.edge(l,exp),p.edge(r,exp),p.lift(lift).edge(r,exp),p.lift(lift).edge(l,exp),
            p.x==a.x?FERRY_DARK:mat);
   }
 }
 template<size_t N>void shell(const Frame (&hull)[N],U mat,int count=32,float exp=.753f){
   for(size_t i=1;i<N;i++){
     m.seed=.26f+.41f*d();
     skin(hull[i-1],hull[i],mat,count,exp,0,2*PI,false);
   }
   for(Frame p:{hull[0],hull[N-1]}){
     for(int i=0;i<count;i++){
       m.tri(p.centre(),p.edge(i*2*PI/count,exp),p.edge(((i+1)%count)*2*PI/count,exp),mat);
     }
   }
 }
 void barrel(V p,float r,float end,float extent,U mat){
   m.seed=d();
   m.tube(p,p+X*extent,r,end,mat,32);
 }
 void lug(V p,float radius,U mat,float length){
   m.seed=.14f+.74f*d();
   m.drum(p,length,radius,radius*.861f,mat,16);
 }
 void fuselage(){
   const Frame hull[]={
      {-44,.49f,0,1.98f,3.54f},{-40,.76f,0,3.12f,4.76f},
      {-34,.74f,0,4.61f,6.85f},{-26,.73f,0,5.48f,7.63f},
      {-16,.65f,0,6.03f,7.97f},{-4,.59f,0,6.11f,8.11f},
      {8,.46f,0,5.91f,7.92f},{17,.42f,0,5.47f,7.43f},
      {28,.31f,0,4.33f,6.97f},{36,.03f,0,3.02f,5.57f},
      {43,-.11f,0,1.88f,3.96f},{47,-.26f,0,.91f,2.38f},
      {48,-.38f,0,.49f,1.64f}};
   shell(hull,FERRY_GRAPHITE,40);
   for(int j=0;j<12;j++){
     auto from=hull[j],to=hull[j+1];
     Frame a=span(from,to,.017f),b=span(from,to,.986f);
     for(int k=0;k<8;k++){
       float phi=.78539816f*k;
       U paint=k==0||k==3?FERRY_INDIGO:k>3?FERRY_STEEL:FERRY_PORCELAIN;
       if(j==1||j==7)paint=k>=4?FERRY_DARK:j==1?FERRY_COPPER:FERRY_GRAPHITE;
       if(j==10&&k<4)paint=FERRY_INDIGO;
       strip(a,b,phi+.011f,phi+.769f,.123f+.051f*d(),paint);
     }
   }
   Frame keel[]={{-40,-1.62f,0,.98f,2.41f},{-29,-3.39f,0,2.26f,5.26f},
       {-13,-4.01f,0,2.71f,5.63f},{16,-4.08f,0,2.86f,5.43f},
       {31,-2.62f,0,1.893f,4.23f},{42,-1.21f,0,.82f,2.01f}};
   shell(keel,FERRY_STEEL,24,.694f);
   for(int s:{-1,1}){
     rib(v(-34,-3.8f,3.94f*s),v(-12,-5.7f,4.72f*s),.62f,FERRY_DARK);
     rib(v(-12,-5.7f,4.72f*s),v(16,-5.6f,4.58f*s),.59f,FERRY_DARK);
     rib(v(16,-5.6f,4.58f*s),v(36,-3.11f,2.77f*s),.47f,FERRY_DARK);
     for(int j=0;j<12;j++){
       float x=j*4.f-27;
       plate(v(x,-5.86f,.83f*s),v(3.69f,1.84f,1.53f),FERRY_GRAPHITE);
       plate(v(x-.49f,-6.84f,.83f*s),v(1.42f,.17f,.68f),
             j%4==0?FERRY_BOARDING:FERRY_DARK);
     }
   }
 }

 void powerCar(int side){
   V engine=ferryMotor(side);
   auto at=[&](float x,float y,float z){return engine+v(x,y,z*side);};
   float z=engine.z;
   Frame fan[]={
    {-48.46f,1,z,3.11f,3.42f},{-45.33f,1,z,3.72f,3.94f},
    {-43.76f,1,z,3.86f,4.14f},{-40.9f,1,z,3.89f,4.165f},
    {-38,1,z,3.73f,4.07f},{-33,.91f,z,3.27f,3.48f},
    {-28,1.01f,z,3.43f,3.69f},{-21,1.26f,z,3.81f,4.09f},
    {-15,1.22f,z,3.68f,3.83f},{-9,1.31f,z,3.08f,3.12f},
    {-6.55f,1.13f,z,2.77f,2.93f}};
   shell(fan,FERRY_DARK,36,.93f);
   constexpr U finish[]={FERRY_STEEL,FERRY_INDIGO,FERRY_COPPER,FERRY_INDIGO,
                         FERRY_DARK,FERRY_GRAPHITE,FERRY_STEEL,FERRY_PORCELAIN,
                         FERRY_STEEL,FERRY_GRAPHITE};
   for(int ring=0;ring<10;ring++){
     auto p=fan[ring],q=fan[ring+1];
     int sectors=ring==0?24:ring==4||ring==5?17:9;
     float pitch=2*PI/sectors;
     for(int i=0;i<sectors;i++){
       float phi=pitch*i;
       if(ring==4||ring==5){
          V l=p.lift(.21f).edge(phi,.93f),r=q.lift(.227f).edge(phi,.93f);
          pipe(l,r,i%4==0?.21f:.111f,i%4==0?FERRY_COPPER:FERRY_STEEL);
          if(i%3==0)pipe(mix(l,r,.24f),mix(l,r,.37f),.246f,FERRY_GRAPHITE);
          continue;
       }
       if(ring==7&&i==2)continue;
       float width=ring==0?.65f:.956f;
       U paint=finish[ring];
       if(i%5==1&&ring==3)paint=FERRY_RED;
       if(i%3==0&&ring==2)paint=FERRY_GRAPHITE;
       strip(span(p,q,.021f),span(p,q,.966f),phi+.012f,phi+width*pitch,
             .135f+.121f*d(),paint,4,.93f);
     }
   }
   for(float h:{-1.f,1.f}){
     float phi=1.571f+h*.27f;
     pipe(fan[6].lift(.19f).edge(phi,.93f),fan[7].lift(.228f).edge(phi,.93f),.159f,FERRY_STEEL);
     pipe(fan[7].lift(.228f).edge(phi,.93f),fan[8].lift(.2f).edge(phi,.93f),.153f,FERRY_GRAPHITE);
     for(int k=0;k<6;k++){
        V p=at(22.5f+.817f*k,3.746f,h*.39f);
        plate(p,v(.394f,.609f,.786f),FERRY_GRAPHITE,.159f+.48f*d());
     }
   }
   for(int i:{1,3,7,8}){
     const Frame a=fan[i],b=fan[i+1];
     for(int k=0;k<8;k++){
       float phi=k*PI*.25f+.18f;
       V p=span(a,b,.079f).lift(.325f).edge(phi,.93f);
       V q=span(a,b,.962f).lift(.31f).edge(phi,.93f);
       rib(p,q,.183f,i==3&&k%3==1?FERRY_COPPER:FERRY_GRAPHITE);
       if(i==7){
         V u=span(a,b,.421f).lift(.373f).edge(phi+.16f,.93f);
         V w=span(a,b,.819f).lift(.366f).edge(phi+.16f,.93f);
         pipe(u,w,.127f,k%2?FERRY_COPPER:FERRY_STEEL,6);
       }
     }
   }
   for(float angle:{.291f,1.541f,2.793f,4.661f}){
      V p=fan[4].lift(.378f).edge(angle,.93f);
      V q=fan[5].lift(.54f).edge(angle,.93f);
      V r=fan[6].lift(.385f).edge(angle,.93f);
      pipe(p,q,.221f,FERRY_STEEL);
      pipe(q,r,.221f,FERRY_STEEL);
      pipe(mix(p,q,.71f),mix(p,q,.88f),.367f,FERRY_COPPER);
      pipe(mix(q,r,.23f),mix(q,r,.59f),.311f,FERRY_INDIGO);
   }
   V intake=at(36.43f,.135f,0);
   barrel(intake,2.79f,2.64f,.65f,FERRY_STEEL);
   barrel(intake+X*.57f,2.36f,2.31f,.26f,FERRY_DARK);
   for(int i=0;i<22;i++){
      float t=i*PI/11;
      V u=Y*cosf(t)+Z*sinf(t),p=intake+X*.852f;
      V v0=cross(X,u);
      m.quad(p+u*.58f,p+u*2.18f+v0*.32f,p+u*2.04f+v0*.61f,p+u*.62f+v0*.14f,FERRY_GRAPHITE);
   }
   barrel(intake+X*.82f,.83f,.32f,.74f,FERRY_COPPER);
   V tail=ferryLip(side);
   barrel(tail-X*.49f,3.07f,3.02f,.729f,FERRY_STEEL);
   barrel(tail-X*.58f,2.73f,2.76f,.19f,FERRY_DARK);
   barrel(tail-X*.67f,2.493f,2.49f,.12f,FERRY_THRUST);
   barrel(tail-X*.75f,1.958f,1.99f,.115f,FERRY_DARK);
   barrel(tail-X*.79f,1.667f,1.71f,.088f,FERRY_HOT);
   barrel(tail-X*.89f,1.013f,1.02f,.13f,FERRY_GRAPHITE);
   barrel(tail-X*.98f,.667f,.747f,.198f,FERRY_THRUST);
   for(int i=0;i<32;i++){
      float t=i*PI/16;
      V u=Y*cosf(t)+Z*sinf(t),v0=cross(X,u);
      V p=tail-X*.93f+u*2.94f;
      V q=tail+X*.785f+u*3.47f;
      float extension=.39f+.422f*ease(.08f,.83f,sinf(t*3));
      V top=p-X*extension;
      U material=i%4==0?FERRY_COPPER:FERRY_GRAPHITE;
      m.seed=d();
      m.quad(q-v0*.286f,top-v0*.211f,top+v0*.211f,q+v0*.286f,material);
      m.quad(top-v0*.211f,top+v0*.211f,top+v0*.211f-u*.314f,top-v0*.211f-u*.314f,FERRY_DARK);
      if(i%4==0)rib(tail-X*.926f+u*1.04f,p,.105f,FERRY_STEEL);
      if(i%8==2){
          V strip=p+u*.285f+X*.479f;
          rib(strip,strip+u*.48f+X*1.761f,.241f,FERRY_THRUST);
      }
   }
   plate(at(2.42f,.016f,4.11f),v(4.76f,.783f,.43f),FERRY_DARK);
   for(int k=0;k<5;k++)plate(at(.91f+.484f*k,0,4.347f),v(.301f,.239f,.141f),FERRY_THRUST);
   plate(at(23.86f,.27f,3.99f),v(9.71f,.428f,.384f),FERRY_GRAPHITE);
   plate(at(24.1f,.29f,4.19f),v(4.15f,.144f,.112f),FERRY_COPPER);
   for(int j=0;j<4;j++)plate(at(18.9f+j*.717f,.34f,4.21f),v(.309f,.26f,.11f),FERRY_BOARDING);
 }
 void strake(int sign){
   auto p=[&](float x,float y,float z){return v(x,y,z*sign);};
   auto wedge=[&](V a,V b,V c,V e,float width,U mat){
     V h=Y*width;
     m.quad(a,b,c,e,mat);m.quad(e-h,c-h,b-h,a-h,FERRY_GRAPHITE);
     m.quad(a,a-h,b-h,b,FERRY_STEEL);m.quad(c,c-h,e-h,e,FERRY_GRAPHITE);
     m.quad(b,b-h,c-h,c,FERRY_INDIGO);m.quad(e,e-h,a-h,a,FERRY_DARK);
   };
   wedge(p(-31,3,5.1f),p(-18,3.83f,6.2f),p(-24,2.23f,15.2f),p(-39,2.72f,15),2.61f,FERRY_INDIGO);
   wedge(p(-11,1.57f,6.4f),p(5,1.9f,5.9f),p(-12,.76f,15.1f),p(-18,.85f,15),2.46f,FERRY_STEEL);
   wedge(p(-24,2.32f,6),p(-9,.47f,6.3f),p(-15,.83f,15),p(-31,1.89f,15),1.46f,FERRY_GRAPHITE);
   for(int k=0;k<5;k++){
      float x=-29+1.93f*k;
      rib(p(x,3.32f+.1f*k,6.57f),p(x-6,2.846f,14.18f),.211f,k?FERRY_STEEL:FERRY_COPPER);
   }
   for(int k=0;k<4;k++){
      float x=-8+k*2.71f;
      rib(p(x,1.93f,6.83f),p(-16+.956f*k,1.071f,14.69f),.341f,FERRY_GRAPHITE);
   }
   pipe(p(-33,4.72f,5.221f),p(-36,2.96f,14.693f),.14f,FERRY_COPPER);
   V a=p(-37,3.38f,4.49f),b=p(-46,10.96f,9.12f);
   V c=p(-42,10.959f,9.119f),e=p(-17,5.12f,5.107f);
   V thickness=Z*(.623f*sign);
   m.quad(a,b,c,e,FERRY_GRAPHITE);
   m.quad(e+thickness,c+thickness,b+thickness,a+thickness,FERRY_INDIGO);
   m.quad(a,a+thickness,b+thickness,b,FERRY_STEEL);
   m.quad(c,c+thickness,e+thickness,e,FERRY_STEEL);
   m.quad(b,b+thickness,c+thickness,c,FERRY_COPPER);
   for(int k=0;k<3;k++){
      float h=.63f+.103f*k;
      rib(mix(b,a,h)+thickness,mix(c,e,h)+thickness,.196f,FERRY_COPPER);
   }
   V point=b+thickness*.54f;
   rib(point,point-X*2.69f,.235f,FERRY_GRAPHITE);
   plate(point-X*2.59f,v(.531f,.227f,.241f),FERRY_BOARDING);
 }

 void cabin(int side){
    auto p=[&](float x,float y,float z){return v(x,y,z*side);};
    Frame belt[]={{-29,1,6.037f*side,1.37f,1.76f},{-20,1.17f,7.357f*side,2.24f,1.65f},
                 {-12,1.271f,7.881f*side,2.19f,1.82f},{14,.929f,7.883f*side,2.19f,1.88f},
                 {22,.821f,7.149f*side,1.92f,1.964f},{32,.693f,5.668f*side,1.44f,1.68f},
                 {41,.342f,3.98f*side,.828f,1.084f}};
    shell(belt,FERRY_GLASS,20,.694f);
    for(int k=0;k<6;k++){
       auto a=belt[k],b=belt[k+1];
       float phi=side>0?0:PI;
       float w=side>0?1.f:-1.f;
       int panels=int((b.x-a.x)/3.72f)+1;
       for(int l=0;l<panels;l++){
         Frame u=span(a,b,(l+.028f)/panels);
         Frame e=span(a,b,(l+.975f)/panels);
         U metal=k==4?FERRY_INDIGO:(l+k*9)%5==0?FERRY_STEEL:FERRY_PORCELAIN;
         strip(u,e,phi+w*.48f,phi+w*1.684f,.328f,metal,6,.694f);
         if((l+2*k)%3!=0)
            strip(u,e,phi+w*.628f,phi+w*.788f,.446f,(l+k)%4?FERRY_GRAPHITE:FERRY_COPPER,2,.694f);
       }
       strip(a,b,phi-w*1.441f,phi-w*.479f,.296f,FERRY_INDIGO);
       strip(a,b,phi-w*.472f,phi-w*.373f,.153f,FERRY_COPPER,2);
       int count=int((b.x-a.x)/1.605f);
       for(int j=0;j<count;j++){
         float u=(j+.5f)/count;
         Frame pos=span(a,b,u);
         V at=pos.centre()+Z*((pos.w-.051f)*side);
         if((j+3*k)%11==1){
           plate(at,v(1.48f,pos.h*1.19f,.44f),FERRY_GRAPHITE);
           plate(at+Z*(.253f*side),v(1.13f,pos.h*.99f,.17f),FERRY_STEEL);
           plate(at+Z*(.352f*side)+Y*.21f,v(.69f,.593f,.094f),FERRY_GLASS);
           plate(at+Z*(.36f*side)-Y*.417f,v(.34f,.084f,.11f),FERRY_BOARDING);
           continue;
         }
         m.seed=.73f*d()+.15f;
         float width=(b.x-a.x)/count;
         V mid=at+Y*.114f;
         plate(mid,v(.95f*width,pos.h*.761f,.253f),FERRY_DARK);
         float key=d();
         float group=rnd(U(146+(side>0?134:0)+k*17+j/3));
         bool dark=(group<.174f||k==5||j+1==count)&&key<.84f;
         float clear=dark?.12f:.375f+.585f*group;
         plate(mid+Z*(.151f*side),v(.722f*width,pos.h*.581f,.101f),
               !dark&&key>.303f?FERRY_CABIN:FERRY_GLASS,.76f*clear+.24f*key);
         plate(mid+Z*(.219f*side)+Y*(pos.h*.27f),v(.723f*width,.073f,.104f),
               !dark&&group>.636f&&key>.636f?FERRY_BOARDING:FERRY_STEEL);
         plate(mid+Z*(.224f*side)+Y*(pos.h*-.263f),v(.838f*width,.136f,.147f),FERRY_GRAPHITE);
         if(key>.628f){
           V body=mid+X*(width*(d()-.51f)*.42f)+Z*(.227f*side)-Y*.283f;
           plate(body,v(.391f,.647f,.093f),FERRY_DARK);
           pipe(body+Y*.28f,body+Y*.525f,.129f,FERRY_DARK,8);
         }
         if((j+k)%5==0)rib(at+Z*(.27f*side)+p(.661f,1.17f,-.41f),
                           at+Z*(.26f*side)+p(.781f,-1.45f,-.33f),.157f,FERRY_STEEL);
       }
    }
    V base=p(23,1.14f,8.059f);
    for(int k=0;k<4;k++){
       float dz=k*.238f;
       rib(base+p(0,.237f*k-.31f,.794f),p(42-.29f*k,-.045f+.241f*k,4.983f-dz),
           .149f,k%2?FERRY_INDIGO:FERRY_COPPER);
    }
    pipe(p(29,-1.184f,6.641f),p(37,-.653f,5.576f),.211f,FERRY_GRAPHITE);
    for(int j=0;j<13;j++){
       float x=j*2.821f-18;
       V foot=p(x,-2.16f,7.582f);
       plate(foot,v(2.46f,1.054f,1.069f),FERRY_INDIGO);
       plate(foot+p(0,-.153f,.443f),v(1.967f,.591f,.297f),FERRY_DARK);
       for(int k=0;k<3;k++){
          U mat=d()>.661f?FERRY_CABIN:FERRY_STEEL;
          plate(foot+p(-.661f+k*.60f,-.16f,.627f),v(.384f,.337f,.162f),mat,.59f*d());
       }
    }
 }
 void upperDeck(){
    Frame skylight[]={
       {-31,5.218f,0,.701f,2.04f},{-24,6.014f,0,1.483f,4.37f},
       {-11,6.441f,0,1.866f,5.164f},{3,6.48f,0,2.13f,5.138f},
       {14,5.803f,0,2.42f,5.069f},{23,5.415f,0,2.142f,4.816f},
       {29,4.616f,0,1.552f,4.171f},{33,3.062f,0,.812f,3.41f}};
    shell(skylight,FERRY_GRAPHITE,32,.817f);
    for(int i=1;i<=7;i++){
       Frame a=skylight[i-1],b=skylight[i];
       int n=std::max(2,int((b.x-a.x)/1.941f));
       for(int k=0;k<n;k++){
          Frame l=span(a,b,(k+.021f)/n),r=span(a,b,(k+.978f)/n);
          bool glass=i==4||i==6||i==7;
          for(int sign:{-1,1}){
             float g=sign>0?0:PI;
             float slope=sign>0?1.f:-1.f;
             strip(l,r,g-.19f*slope,g+.671f*slope,.137f,
                   i<3||k%7==5?FERRY_STEEL:(d()<.34f?FERRY_CABIN:FERRY_GLASS),5,.817f);
             strip(l,r,g+.736f*slope,g+1.236f*slope,.168f,
                   glass?FERRY_GLASS:FERRY_PORCELAIN,4,.817f);
          }
          strip(l,r,1.267f,1.882f,.194f,glass?FERRY_GLASS:FERRY_INDIGO,4,.817f);
          if(glass){
             for(int sign:{-1,1}){
                float p=PI*.5f+sign*.643f;
                rib(l.lift(.21f).edge(p,.817f),r.lift(.21f).edge(p,.817f),.173f,FERRY_STEEL);
             }
          }
       }
    }
    for(int s:{-1,1}){
       for(int j=1;j<=6;j++){
          V a=skylight[j].lift(.183f).edge(s>0?.572f:PI-.572f,.817f);
          V b=skylight[j+1].lift(.183f).edge(s>0?.572f:PI-.572f,.817f);
          rib(a,b,.264f,FERRY_COPPER);
       }
       pipe(v(14,8.19f,2.34f*s),v(28,6.07f,2.71f*s),.201f,FERRY_GRAPHITE);
       pipe(v(-27,5.221f,5.7f*s),v(-12,5.68f,6.37f*s),.196f,FERRY_GRAPHITE);
       for(int n=0;n<3;n++){
          V a=v(-17+n*10,5.474f,5.84f*s);
          plate(a,v(8.709f,.56f,1.76f),FERRY_INDIGO);
          plate(a+Y*.32f,v(6.141f,.167f,.979f),FERRY_DARK);
          for(int j=0;j<7;j++){
             V p=a+v(-2.797f+j*.854f,.41f,0);
             plate(p,v(.29f,.387f,.931f),j==0?FERRY_COPPER:FERRY_STEEL);
          }
       }
    }
    V dock=v(-9.1f,8.22f,0);
    lug(dock-Y*.27f,3.437f,FERRY_DARK,.77f);
    lug(dock+Y*.43f,3.134f,FERRY_STEEL,.51f);
    lug(dock+Y*.91f,2.822f,FERRY_GRAPHITE,.226f);
    lug(dock+Y*1.103f,2.038f,FERRY_COPPER,.185f);
    lug(dock+Y*1.164f,1.887f,FERRY_DARK,.301f);
    lug(dock+Y*1.417f,1.488f,FERRY_PORCELAIN,.181f);
    for(int k=0;k<18;k++){
      float t=k*PI/9;
      V spoke=X*cosf(t)+Z*sinf(t);
      rib(dock+Y*1.18f+spoke*2.179f,dock+Y*.815f+spoke*3.052f,.271f,k%4==0?FERRY_BOARDING:FERRY_STEEL);
    }
    for(int s:{-1,1}){
      V p=dock-X*8+Z*(s*1.418f);
      plate(p,v(7.14f,1.074f,1.441f),FERRY_STEEL);
      plate(p+Y*.673f,v(6.331f,.538f,1.186f),FERRY_DARK);
      for(int k=0;k<6;k++)plate(p+v(-2.87f+k*1.035f,.949f,0),
                            v(.65f,.253f,1.258f),FERRY_STEEL,.143f+d()*.641f);
      pipe(p+X*3.46f+Y*.745f,dock+Y*1.006f+Z*s*1.393f-X*2.44f,.13f,FERRY_COPPER);
    }
 }

 void boarding(){
   V at=v(-30,4.99f,0);
   Frame walk[]={{-43,2.1f,0,1.367f,2.55f},{-36,4.431f,0,1.761f,3.719f},
                 {-24,5.673f,0,2.03f,3.849f},{-18,6.481f,0,1.396f,3.665f}};
   shell(walk,FERRY_GRAPHITE);
   for(int s:{-1,1}){
     V fore=at+v(7.7f,1.87f,2.814f*s);
     V stern=at+v(-7.93f,-.41f,2.311f*s);
     pipe(stern,fore,.412f,FERRY_STEEL);
     for(int k=0;k<8;k++){
        V p=mix(stern,fore,(k+.21f)/8);
        V q=mix(stern,fore,(k+.58f)/8);
        pipe(p,q,.493f,k==4?FERRY_COPPER:FERRY_INDIGO);
     }
     plate(at+v(3,2.38f,1.07f*s),v(4.708f,1.25f,1.68f),FERRY_PORCELAIN);
     plate(at+v(2.34f,3,.94f*s),v(2.419f,.461f,1.133f),FERRY_INDIGO);
     V forklift=at+v(3.018f,3.1f,s*1.456f);
     rib(forklift,forklift+v(-4.274f,1.622f,.511f*s),.291f,FERRY_STEEL);
     plate(forklift+v(-4.316f,1.611f,.522f*s),v(.264f,.235f,.314f),FERRY_BOARDING);
     for(int h=0;h<3;h++){
        V p=v(-34.61f+2.158f*h,1.237f,s*6.738f);
        plate(p,v(1.667f,2.343f,.611f),FERRY_DARK);
        plate(p+Z*(.289f*s),v(1.128f,1.912f,.422f),FERRY_RED);
        plate(p+Z*(.502f*s)+Y*.356f,v(.69f,.422f,.088f),FERRY_GLASS);
     }
   }
   for(float h:{-.74f,.74f}){
     V p=v(-44.14f,.38f+h,0);
     plate(p,v(.528f,1.09f,5.838f),FERRY_DARK);
     for(int i=-4;i<=4;i++)plate(p+v(-.29f,0,.644f*i),
                          v(.272f,.472f,.317f),i%4?FERRY_GRAPHITE:FERRY_COPPER);
   }
 }
 void assemble(){
   fuselage();
   upperDeck();
   boarding();
   for(int side:{-1,1}){
      strake(side);
      powerCar(side);
      cabin(side);
   }
 }
};
inline Mesh ferry(){
  Vessel v;
  v.assemble();
  return std::move(v.m);
}
}
