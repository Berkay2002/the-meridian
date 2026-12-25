#pragma once
#include "architecture.h"
inline void attitude(Mesh& m,size_t start,Cam frame){
 V p=frame.o;
 auto align=[&](V u){return frame.r*u.x+frame.u*u.y+frame.f*u.z;};
 for(size_t j=start;j<m.vertices.size();j++)m.vertices[j]=p+align(m.vertices[j]-p);
 for(size_t j=start/3;j<m.faces.size();j++){
    Face& f=m.faces[j];
    f.normal=align(f.normal);
    if(!f.smooth)continue;
    CornerNormals& n=m.smoothing[f.smooth-1];
    n={align(n.a),align(n.b),align(n.c)};
 }
}
inline void attitude(Mesh& m,size_t start,V p,V forward,V vertical,float tilt){
 attitude(m,start,rolledFrame(p,forward,vertical,tilt));
}
#include "airliner.h"
#include "bodywork.h"
#include "courier.h"
inline V skiffMotor(bool freight){
 return freight?v(1.48f,0,-7.12f):v(1.02f,-.037f,-2.42f);
}
void skiff(Mesh& m,V p,float scale,int dir,bool freight,bool featured=false,bool closePass=false){
 V x=X*scale,y=Y*scale,z=Z*(scale*dir);
 if(!featured){
    if(freight)coachwork::Haulage{{{m,p,x,y,z,scale},closePass}}.build();
    else coachwork::Runabout{{{m,p,x,y,z,scale},closePass}}.build();
    return;
 }
 coachwork::Fittings mount{m,p,x,y,z,scale};
 auto block=[&](float a,float b,float c,float w,float h,float l,U mat){
   m.box(p+x*a+y*b+z*c,v(w,h,l)*scale,mat);
 };
 auto nacelle=[&](float a,float b,float c,float r,float aspect){
   auto point=[&](float q,float radius,float depth){
     return p+x*(a+cosf(q)*r*radius*aspect)+y*(b+sinf(q)*r*radius)+z*(c+depth*r);
   };
   mount.shroud(a,b,c,r,aspect);
   struct Lip{float radius,depth;U mat;};
   Lip lip[]={{1.13f,1.3f,BODY},{1.12f,.23f,ALLOY},{1.01f,-.16f,BRASS},
              {.89f,-.15f,INK},{.81f,.15f,DRIVE},{.707f,.15f,INK},
              {.64f,.37f,ALLOY},{.41f,.26f,INK},{.33f,.22f,ENGINE},
              {.14f,.22f,DRIVE},{0,.23f,DRIVE}};
   for(int k=0;k<48;k++){
     float q=k*PI/24,q1=(k+1)*PI/24;
     for(int j=0;j<10;j++){
       auto l=lip[j],h=lip[j+1];
       V A=point(q,l.radius,l.depth),B=point(q1,l.radius,l.depth),C=point(q1,h.radius,h.depth);
       U mat=j==4&&k%8==0?INK:j==6&&k%2?BRASS:l.mat;
       m.tri(A,B,C,mat);
       if(j!=9)m.tri(C,point(q,h.radius,h.depth),A,mat);
     }
     if(k%2==0){
       m.beam(point(q,1.13f,.21f),point(q,1.13f,1.6f),scale*r*.063f,INK);
       m.beam(point(q,1.07f,-.19f),point(q+.062f,.91f,-.26f),scale*r*.074f,ALLOY);
       m.beam(point(q,.45f,.16f),point(q+.24f,.68f,.13f),scale*r*.047f,INK);
     }
   }
 };
 auto loft=[&](float a,float b,float w0,float w1,float h0,float h1,float y0,float y1,U mat){
    for(int k=0;k<8;k++){
       auto at=[&](int j,float c,float w,float h,float dy){
         float q=(j+.5f)*PI*.25f;
         return p+x*(cosf(q)*w)+y*(sinf(q)*h+dy)+z*c;
       };
       m.quad(at(k,a,w0,h0,y0),at(k+1,a,w0,h0,y0),at(k+1,b,w1,h1,y1),at(k,b,w1,h1,y1),mat);
    }
 };
 mount.cargo(true,false,true);
 loft(-7,4.8f,2.43f,2.38f,.76f,.72f,0,0,INK);
 loft(4.8f,7.36f,2.38f,1.52f,.72f,.41f,0,.24f,PAINT);
 block(0,.22f,7.32f,2.84f,.76f,.22f,INK);
 loft(3.21f,4.76f,1.52f,2.02f,.81f,1.13f,1.05f,1.11f,PAINT);
 loft(4.76f,6.78f,2.02f,1.47f,1.13f,.61f,1.11f,.88f,WINDSCREEN);
 block(0,.88f,6.78f,2.72f,1.09f,.05f,WINDSCREEN);
 loft(-6.88f,-4.41f,1.37f,2.02f,.66f,1.34f,1.18f,1.48f,PAINT);
 loft(-4.41f,1.9f,2.02f,1.96f,1.34f,1.36f,1.48f,1.46f,ALLOY);
 loft(1.9f,4.14f,1.96f,1.18f,1.36f,.61f,1.46f,1.25f,INK);
 block(0,2.47f,-1.05f,1.68f,.61f,7.19f,INK);
 for(int k=0;k<8;k++)block(0,2.8f,-4.13f+k*.82f,1.52f,.12f,.47f,k==2?BRASS:ALLOY);
 for(int k=0;k<2;k++){
   float f=k?1:-1;
   V a=p+x*(f*1.95f)+y*1.44f;
   for(int j=0;j<12;j++){
     auto point=[&](int i,float u,float r){return a+z*u+x*(r*cosf(PI*i/6))+y*(r*sinf(PI*i/6));};
     for(int n=0;n<3;n++){
       float d[]={-6.57f,-5.17f,1.78f,2.29f},r[]={.28f,.61f,.61f,.22f};
       m.quad(point(j,d[n],r[n]),point(j+1,d[n],r[n]),point(j+1,d[n+1],r[n+1]),point(j,d[n+1],r[n+1]),n==1?BODY:ALLOY);
     }
     m.tri(a-z*6.57f,point(j,-6.57f,.28f),point(j+1,-6.57f,.28f),INK);
   }
   block(f*1.95f,1.44f,-6.59f,.27f,.077f,.09f,TAIL);
 }
 for(int s:{-1,1}){
   nacelle(1.49f*s,-.04f,-7.39f,.49f,1.32f);
   block(s*.64f,1.17f,-6.87f,1.28f,1.19f,.22f,INK);
   for(int j=0;j<6;j++)
     block(s*.61f,.73f+.17f*j,-6.99f,1.14f-.049f*j,.048f,.07f,ALLOY);
   m.beam(p+x*(1.55f*s)+y*.49f-z*7.02f,p+x*(.91f*s)+y*1.91f-z*7.02f,.15f*scale,BRASS);
   block(s*1.05f,1.55f,-7.13f,.096f,.42f,.08f,RED);
   for(int j=0;j<3;j++){
     block(s*(1.71f+j*.14f),.61f,-7.23f,.083f,.13f,.08f,WARM);
     block(s*2.19f,1.75f,-5.f+3.46f*j,.1f,.43f,3.21f,PAINT);
   }
   for(int j=0;j<7;j++)
     m.beam(p+x*(s*(.12f+j*.195f))+y*.52f-z*7.05f,
            p+x*(s*(.26f+j*.195f))+y*.73f-z*7.05f,.093f*scale,BRASS);
   block(s*.63f,-.05f,-7.09f,.15f,1.24f,.22f,ALLOY);
   block(s*.47f,-.73f,-7.05f,.92f,.12f,.21f,INK);
   for(int k=0;k<4;k++)block(s*(.19f+.188f*k),-.73f,-7.171f,.152f,.046f,.06f,TAIL);
   block(s*1.51f,.742f,-7.07f,1.28f,.428f,.526f,HULL);
   for(int k=0;k<6;k++)block(s*(1.013f+.189f*k),.723f,-7.35f,.078f,.284f,.094f,ALLOY);
   for(int k=0;k<2;k++){
      float u=s*(1.318f+.401f*k);
      V a=p+x*u+y*1.528f-z*6.67f,b=p+x*(u-.08f*s)+y*1.163f-z*7.179f;
      mount.line(a,b,.071f,BRASS);
      mount.line(b,p+x*(u+.152f*s)+y*.737f-z*7.189f,.068f,INK);
   }
   for(int j=0;j<5;j++){
      float q=-5.14f+1.67f*j;
      block(2.48f*s,1.1f,q,.21f,1.69f,.19f,INK);
      block(2.34f*s,0,q,.065f,.084f,.55f,WARM);
      m.beam(p+x*(2.48f*s)+y*1.94f+z*q,p+x*(1.02f*s)+y*2.67f+z*(q+.61f),.15f*scale,BRASS);
   }
 }
 coachwork::Tug{{{m,p,x,y,z,scale},true}}.build();
}
#include "localfleet.h"
#include "carrier.h"
