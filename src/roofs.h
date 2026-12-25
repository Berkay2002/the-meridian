#pragma once
#include "mesh.h"

namespace cityworks {
struct Penthouse {
 Mesh& m; V centre; float w,depth,yaw; V x,z;
 Penthouse(Mesh& m,V p,float size,float ratio,float theta):m(m),centre(p),
   w(size),depth(ratio),yaw(theta),x(v(cosf(yaw),0,-sinf(yaw))),z(cross(x,Y)){}
 V at(float a,float b,float c)const{return centre+(x*a+Y*b+z*(c*depth))*w;}
 void part(float a,float b,float c,float width,float height,float length,U mat){
   m.box(at(a,b,c),v(width,height,length*depth)*w,mat,yaw);
 }
 void pipe(V a,V b,float r,U mat){m.tube(a,b,w*r,w*r,mat,8);}
 void intake(Dice& d,int lod){
   for(int s:{-1,1}){
     float lift=.15f+.32f*d(),length=.78f+.45f*d();
     m.seed=d();
     float x0=.438f*s;
     part(x0,lift*.495f,0,.523f,lift*1.11f,length,LOUVRE);
     part(x0,lift,0,.563f,.067f,length+.048f,WEATHERED);
     part(x0,lift+.04f,0,.42f,.042f,length*.89f,INK);
     if(lod)continue;
     int vents=2+(length*depth>1.17f);
     for(int j=0;j<vents;j++){
       V b=at(x0,lift+.061f,length*((j+.5f)/vents-.5f)*.866f);
       m.drum(b,.06f*w,.145f*w,.141f*w,WEATHERED,16);
       m.drum(b+Y*(.059f*w),.015f*w,.114f*w,.112f*w,GRATING,16);
       m.drum(b+Y*(.071f*w),.025f*w,.027f*w,.019f*w,INK,10);
     }
     for(int i:{-1,1})part(x0,lift*.446f,i*length*.451f,.55f,lift*1.09f,.04f,CLADDING);
     pipe(at(.061f*s,.049f,-.613f),at(.061f*s,.049f,.6f),.037f,BRONZE);
   }
 }
 void vault(Dice& d,int lod){
   float span=.425f+.13f*d(),shift=-.127f,run=.637f;
   part(shift,.093f,0,2*span+.094f,.206f,2*run,BASALT);
   part(shift,.196f,0,2*span+.024f,.043f,2*run+.085f,BRONZE);
   int n=lod?6:14,frames=lod?2:9;
   auto rim=[&](int j,float face,float outset=0.f){
     float theta=PI*j/n;
     return at(shift+(span+outset)*cosf(theta),.19f+(.33f+outset)*sinf(theta),face);
   };
   m.seed=.73f;
   for(int j=0;j<n;j++){
     m.quad(rim(j,-run),rim(j+1,-run),rim(j+1,run),rim(j,run),j==0||j==n-1?BRONZE:SMOKEGLASS);
     for(int s:{-1,1})m.tri(at(shift,.19f,s*run),rim(j,s*run),rim(j+1,s*run),CABIN);
     if(!lod)for(int k=0;k<=frames;k++){
       float face=-run+k*2*run/frames;
       m.beam(rim(j,face,.003f),rim(j+1,face,.003f),w*(k%3?.015f:.031f),k%3?WEATHERED:BRONZE);
     }
   }
   for(int s:{-1,1}){
     part(shift+s*span,.141f,0,.084f,.272f,1.31f,WEATHERED);
     if(!lod)for(int j=-3;j<=3;j++){
       float t=j*.227f;
       m.beam(at(shift+t*span,.21f,s*run),at(shift+t*span,.19f+.33f*sqrtf(1-t*t),s*run),
              w*.021f,BRONZE);
     }
   }
   part(shift,.524f,0,.177f,.087f,1.12f,LOUVRE);
   part(shift,.568f,0,.209f,.029f,1.15f,BRONZE);
   part(.563f,.141f,.167f,.32f,.298f,.97f,CABIN);
   part(.563f,.301f,.167f,.375f,.048f,1.03f,CLADDING);
   if(lod)return;
   for(int k=0;k<6;k++){
     part(.553f,.368f,-.229f+k*.146f,.211f,.093f,.103f,LOUVRE);
     part(.553f,.411f,-.229f+k*.146f,.244f,.026f,.113f,WEATHERED);
   }
   for(int k=1;k<5;k++)pipe(at(.45f+.071f*k,.061f,-.74f),at(.45f+.071f*k,.061f,-.265f),.027f,k%2?BRONZE:INK);
 }
 void chimneys(Dice& d,int lod){
   float base=.176f+.083f*d();
   part(0,base*.47f,.16f,1.23f,base*1.04f,.93f,WEATHERED);
   part(0,base,.16f,1.274f,.077f,.99f,BRONZE);
   int n=lod?8:18;
   for(int i=0;i<3;i++){
     float r=i==0?.291f:.188f,h=i==0?.687f:.32f+d()*.27f;
     V a=at(i==0?-.3f:.31f,base,i==0?.091f:i==1?.36f:-.213f);
     auto course=[&](float t,float len,float w0,float w1,U mat){
       m.drum(a+Y*(h*w*t),len*w*h,r*w*w0,r*w*w1,mat,n);
     };
     course(0.f,.67f,1,.71f,LOUVRE);
     course(.645f,.172f,.74f,.95f,WEATHERED);
     course(.81f,.19f,.967f,.967f,BASALT);
     course(1.f,.036f,.9f,.895f,BRONZE);
     course(1.03f,.012f,.724f,.724f,INK);
     if(lod)continue;
     for(int j=0;j<=4;j++)course(j*.113f+.087f,.039f,1.026f-.049f*j,1.026f-.049f*j,j%2?BRONZE:WEATHERED);
     for(int j=0;j<8;j++){
       float theta=j*PI*.25f;
       V radial=(X*cosf(theta)+Z*sinf(theta))*(w*r);
       m.beam(a+radial*.98f,a+radial*.72f+Y*(w*h*.694f),.034f*w,CLADDING);
     }
     V stem=at(-.28f+i*.29f,.078f,-.71f);
     m.tube(stem,a+Y*(w*h*.087f),w*.047f,w*.047f,BRONZE,10);
     m.tube(stem-Y*(w*.1f),stem,w*.066f,w*.062f,INK,8);
   }
   part(.064f,.056f,-.569f,.991f,.125f,.348f,BASALT);
 }
 void annex(Dice& d,int lod){
   float h=.37f+.33f*d();
   part(-.218f,h*.48f,.033f,.694f,h,1.23f,SMOKEGLASS);
   part(-.218f,h,.033f,.801f,.068f,1.348f,CLADDING);
   part(-.214f,h+.053f,.089f,.521f,.074f,1.08f,GRATING);
   part(.367f,.162f,-.166f,.543f,.356f,.99f,LOUVRE);
   part(.367f,.343f,-.166f,.571f,.054f,1.06f,WEATHERED);
   part(.385f,.151f,.483f,.56f,.342f,.19f,BRONZE);
   if(lod)return;
   for(int i=0;i<7;i++){
     part(-.218f,h*.5f,-.587f+.204f*i,.765f,h,.031f,BRONZE);
     part(.368f,.407f,-.599f+.143f*i,.463f,.105f,.066f,INK);
   }
   for(int i=0;i<3;i++){
     V along=at(-.516f+i*.14f,h+.061f,-.551f);
     pipe(along,along+z*(.74f*w*depth),.042f,WEATHERED);
   }
 }
};
inline void roofPlant(Mesh& m,V top,float w,float depth,float yaw,Dice site,int lod,int type=-1){
 float prev=m.seed;
 U k=hash32(site.s^hash32(U(int(top.x*8)))^U(int(top.z*16)));
 Dice d{k};
 if(type<0)type=d.choose(4);
 Penthouse head{m,top,.9f*w,depth,yaw};
 head.part(0,.021f,0,1.52f,.081f,1.49f,BASALT);
 if(type==0)head.intake(d,lod);
 if(type==1)head.vault(d,lod);
 if(type==2)head.chimneys(d,lod);
 if(type==3)head.annex(d,lod);
 m.seed=prev;
}
}
