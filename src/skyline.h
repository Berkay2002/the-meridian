#pragma once
#include "mesh.h"
#include "roofs.h"
#include "lantern.h"
#include "guildhall.h"
#include "conservatory.h"
#include "canyon_layout.h"
#include "avenue.h"
#include "skytower.h"

namespace cityworks {
struct Plan {
 V axis,fore;
 float depth,exponent,flute;
 int count,lobes;
 Plan(float angle,float depth,float power,float recess,int steps,int ribs):
    axis(v(cosf(angle),0,-sinf(angle))),fore(cross(axis,Y)),depth(depth),
    exponent(power),flute(recess),count(steps),lobes(ribs){}
 V edge(int j)const{
   float a=2*PI*(j%count)/count;
   float x=cosf(a),z=sinf(a);
   auto corner=[&](float x){
     return fabsf(x)<1.e-5f?0.f:copysignf(powf(fabsf(x),exponent),x);
   };
   return (axis*corner(x)+fore*(corner(z)*depth))*(1-flute*(.5f+.5f*cosf(lobes*a)));
 }
 void loft(Mesh& m,V low,V high,float width,float tip,U mat,bool bottom=true,bool roof=true)const{
   V prev=edge(0);
   for(int i=1;i<=count;i++){
     V u=edge(i);
     V a=low+prev*width,b=high+prev*tip,c=high+u*tip,d=low+u*width;
     m.quad(a,b,c,d,mat);
     if(roof)m.tri(high,c,b,mat);
     if(bottom)m.tri(low,a,d,mat);
     prev=u;
   }
 }
};

inline void beaconTower(Mesh& m,V top,float w,float h,Dice d,int lod){
 m.drum(top-Y*1,h*.28f+1,.136f*w,.082f*w,LOUVRE,8);
 m.drum(top+Y*(h*.28f),h*.46f,.074f*w,.026f*w,CLADDING,8);
 m.drum(top+Y*(h*.74f),h*.26f,.032f*w,.34f,WEATHERED,6);
 m.box(top+Y*h,rgb(1.38f),BEACON);
 if(lod)return;
 for(int j=0;j<3;j++){
   float t=(j+d()*.035f)*PI*2/3;
   V f=v(cosf(t),0,sinf(t));
   m.beam(top+f*(.29f*w),top+Y*(h*.32f)+f*(.05f*w),.039f*w,CLADDING);
   V a=top+f*(w*.08f)+Y*(h*(.41f+.11f*j));
   m.beam(a-f*(w*.08f),a,.045f*w,INK);
   m.tube(a-Y*(.06f*h),a+Y*(.06f*h),.021f*w,.021f*w,CLADDING,6);
 }
}

inline void porch(Mesh& m,V c,float w,V dir,float yaw,Dice d,int lod){
 V base=c+dir*(w*.79f);
 float reach=w*(.36f+.21f*d());
 m.beam(c-Y*(w*.29f),base,w*.37f,INK);
 m.drum(base-Y*(.28f*w),w*.234f,reach*.43f,reach*.97f,WEATHERED,12);
 m.drum(base-Y*(.056f*w),w*.068f,reach,reach,CLADDING,16);
 m.drum(base+Y*(.012f*w),w*.042f,reach*.9f,reach*.9f,INK,16);
 m.drum(base+Y*(.054f*w),w*.033f,reach*1.07f,reach*1.04f,CERAMIC,16);
 m.drum(base+Y*(.087f*w),w*.021f,reach*.87f,reach*.87f,GRATING,16);
 if(lod)return;
 V across=cross(dir,Y);
 for(int j=-5;j<=5;j++){
   float a=j*.3926991f;
   V t=dir*cosf(a)+across*sinf(a);
   V p=base+t*reach;
   m.box(p+Y*(.103f*w),v(1,.9f,1),j==0?BEACON:STRIPLIGHT);
   if(j%2==0)m.beam(p-t*(reach*.06f),base-t*(-.44f*reach)-Y*(.26f*w),w*.047f,CLADDING);
 }
 m.box(base-dir*(.56f*reach)+Y*(w*.14f),v(reach*.56f,.2f*w,reach*1.32f),CABIN,yaw);
 m.box(base-dir*(.54f*reach)+Y*(w*.25f),v(reach*.71f,.021f*w,reach*1.41f),CLADDING,yaw);
}

inline int buildingStyle(V p,Dice& d,float& age){
 age=.5f+.23f*sinf(.0021f*p.x+.0018f*p.z)+.27f*cosf(.0014f*p.z-.0011f*p.x);
 return (d.choose(7)+int(4*age))%7;
}
inline int family(V p,float h,int style,int lod,const skytower::Pick& plot){
 using namespace skytower;
 bool named=plot.type>KEPT;
 if(guildSite(p,h,style,lod))return named?plot.type:style==4?HALLS:STEPS;
 if(pairedSite(p,h,style,lod))return named?plot.type:style==1?SUSPENDED:TERRACED;
 return named?KEPT:plot.type;
}
inline void highrise(Mesh& m,V p,float r,float h,Dice d,int lod,bool avenue=false){
 if(avenue){avenue::tower(m,p,h);return;}
 const float prev=m.seed;
 const skytower::Pick plot=skytower::assigned(skytower::address(d));
 float age;
 int style=buildingStyle(p,d,age);
 const int kind=family(p,h,style,lod,plot);
 if(kind==skytower::HALLS||kind==skytower::STEPS){
    if(kind==skytower::HALLS)style=4;
    else if(style==4)style=2;
    GuildHall(m,p,r,h,style,lod,d).build();
    return;
 }
 bool paired=kind==skytower::SUSPENDED||kind==skytower::TERRACED;
 if(paired)style=kind==skytower::SUSPENDED?1:5;
 float angle=.27f*sinf(p.x*.0031f+p.z*.0014f)+(d()-.5f)*1.3f;
 float depth=.63f+.34f*d();
 bool square=style==1||style==4||style==5;
 float power=square?.26f+.21f*d():style==3?.74f:1.f;
 int cnt=lod?12:24;
 Plan plan(angle,depth,power,style==6?.124f:style==2?.081f:0.f,cnt,style==6?6:4);
 V right=plan.axis,fore=plan.fore;
 int side=d()<.5f?-1:1;
 float tint=.36f*age+.64f*d();
 U skin=(style==0||style==3||style==5)?GLASS:WALL;
 if(kind<skytower::types){
   skytower::build(m,p,r,h,angle,depth,d,lod,plot);
   return;
 }
 U stone=age>.71f?(tint>.57f?TRAVERTINE:CERAMIC):CLADDING;
 U spine=(style==4||style==0)?WEATHERED:paired?BASALT:stone;
 if(paired)skin=style==1?BAY_GLASS:SMOKEGLASS;
 float height=h;
 float shoulder=height*(.73f+.132f*d());
 float setback=.032f+.091f*d();
 float mid=.91f+.08f*d();
 V shift=right*(side*r*setback);
 V b=p+Y*shoulder+shift;
 float topWidth=r*(.71f+.131f*d());
 const bool placed=plot.k;
 if(placed)skin=SKYTOWER_FACADE;
 const U tones[]={3,6,2};
 const U tone=kind==skytower::KEPT?3:tones[abs(plot.k+2*plot.j)%3];
 auto glaze=[&](auto draw){
   const float own=m.seed;
   if(placed)m.seed=skytower::pack({kind==skytower::SUSPENDED?skytower::PIERS:skytower::CURTAIN,tone,U(977+37*plot.k+plot.j)});
   draw();
   m.seed=own;
 };
 int floors=lod?2:height>800?4:2;
 float last=-12,width=r;
 V foot=p+Y*last;
 for(int k=0;k<floors;k++){
   float level=shoulder*(k+1)/floors;
   V centre=p+Y*level+shift*((k+1.f)/floors);
   float tip=k==floors-1?topWidth:r*(mid-.043f*k);
   float storey=fminf(8.f,.135f*(level-last));
   V soffit=centre-Y*storey;
   glaze([&]{plan.loft(m,foot,soffit,width,tip,skin,k==0,false);});
   plan.loft(m,soffit,centre,tip*.977f,tip*.979f,LOUVRE,false,false);
   if(paired){
      plan.loft(m,centre-Y*(.63f*storey),centre-Y*(.27f*storey),tip*1.028f,tip*1.064f,LOUVRE);
      plan.loft(m,centre-Y*(.27f*storey),centre+Y*1.6f,tip*1.064f,tip*1.049f,k%2?BRONZE:WEATHERED);
   }else plan.loft(m,centre-Y*(.32f*storey),centre+Y*1.6f,tip*1.047f,tip*1.029f,spine);
   int stride=3;
   for(int j=0;j<cnt;j+=stride){
     V radial=plan.edge(j),a=foot+radial*(width*.981f),c=centre+radial*(tip*.991f);
     float beam=(j%6==0?.127f:.066f)*r;
     m.beam(a,c,beam,j%6?spine:paired&&j%12?BRONZE:stone);
     if(!lod&&j%6==0){
       V inner=unit(radial)*(.47f*beam);
       m.beam(a+inner,c+inner,beam*.32f,LOUVRE);
       if(k==floors-1&&tint>.57f)m.beam(mix(a,c,.76f)+inner*1.37f,c+inner*1.37f,1.15f,STRIPLIGHT);
     }
   }
   if(!lod){
     int n=int((level-last)/(38+19*d()));
     for(int j=1;j<=n;j++){
       float u=j/(n+1.f),w=mix(width,tip,u);
       V a=mix(foot,soffit,u);
       U band=j%4?(paired?BASALT:CLADDING):WEATHERED;
       if(avenue){band=CANYON_CONCRETE;m.seed=canyon::ledge(tint);}
       plan.loft(m,a,a+Y*2.7f,w*1.038f,w*1.024f,band);
       m.seed=tint;
     }
   }
   last=level;foot=centre;width=tip;
 }
 if(d()>.64f)porch(m,p+Y*(shoulder*(.62f+.31f*d())),r,right*side,angle,d,lod);
 V start=b+Y*1.6f;
 float lift=fmaxf(18.f,h-shoulder);
 float w=topWidth;
 if(style%3!=0){
    float u=.33f+.29f*d(),h0=shoulder*u,h1=shoulder*(.79f+.19f*d());
    V sideCar=p+right*(r*.809f*side)+fore*(r*.23f)+Y*h0;
    glaze([&]{m.drum(sideCar,h1-h0,.337f*r,.257f*r,skin,lod?8:16);});
    m.drum(sideCar+Y*(h1-h0),.128f*r,.269f*r,.15f*r,spine,12);
    if(!lod)roofPlant(m,sideCar+Y*(h1-h0+.128f*r),r*.139f,1,angle,d,1);
 }
 m.seed=tint;
 V cap=start+Y*lift;
 if(paired){
   Conservatory(m,start,w,lift,angle,lod,d).build(style,side);
 }else if(style==0||style==6){
   float radius=w*(style==0?.75f:.55f);
   glaze([&]{plan.loft(m,start,cap-Y*(lift*.33f),w*.95f,radius,skin);});
   V spring=cap-Y*(lift*.33f);
   bool detailed=!lod&&p.z<1230&&p.z>-3680&&fabsf(p.x)<2360&&h>1310;
   if(detailed){
     Lantern{m,spring,radius,lift*.33f,angle,18,style==6}.build(tint,d);
   }else{
     m.drum(spring,lift*.154f,radius*.98f,radius*.98f,GLASS,cnt);
     for(int j=0;j<(lod?6:12);j++){
       float a=2*PI*j/(lod?6:12);
       V radial=v(cosf(a),0,sinf(a));
       m.beam(spring+radial*radius,spring+Y*(lift*.17f)+radial*(radius*1.051f),w*.062f,spine);
     }
     V crown=spring+Y*(lift*.154f);
     m.drum(crown,lift*.034f,radius*1.103f,radius*1.086f,spine,cnt);
     m.drum(crown+Y*(lift*.034f),lift*.081f,radius,radius*.74f,CLADDING,cnt);
     m.drum(crown+Y*(lift*.115f),lift*.061f,radius*.74f,radius*.34f,LOUVRE,cnt);
     m.drum(cap,3.f,radius*.38f,radius*.37f,WEATHERED,cnt);
     roofPlant(m,cap+Y*3,radius*.33f,.92f,angle,d,1);
   }
   if(style==6)beaconTower(m,cap,w*.71f,w*(1.15f+.61f*d()),d,lod);
 }else if(style==1||style==5){
   Plan pier(angle,1.73f,.39f,0,lod?8:16,4);
   float lower=.69f+.19f*d();
   for(int k:{-1,1}){
     float rise=lift*(k==side?1.f:lower);
     V a=start+right*(w*.46f*k);
     float span=.392f*w;
     int stacks=style==5?3:2;
     for(int i=0;i<stacks;i++){
       V q=a+Y*(rise*i/stacks);
       float length=rise/stacks;
       pier.loft(m,q,q+Y*length,span,span*.962f,i==0?skin:GLASS);
       pier.loft(m,q+Y*(length-2.2f),q+Y*(length+.91f),span*1.04f,span*1.045f,spine);
       for(int l:{-1,1}){
         V s=fore*(l*1.64f*span);
         m.beam(q+s,q+Y*length+s,span*.192f,stone);
       }
       span*=.83f;
     }
     roofPlant(m,a+Y*rise,span,1.43f,angle,d,lod);
     if(k==side&&style==5)beaconTower(m,a+Y*rise,span,w*1.29f,d,lod);
   }
   V bridge=start+Y*(lift*lower*.78f);
   m.box(bridge,v(1.02f*w,.083f*lift,w*.44f),CABIN,angle);
   m.box(bridge+Y*(lift*.0415f),v(w,.027f*lift,w*.47f),spine,angle);
 }else if(style==2){
   m.drum(start,lift*.54f,w*.713f,w*.627f,GLASS,cnt);
   V a=start+Y*(lift*.54f);
   m.drum(a,lift*.091f,w*.66f,w,WEATHERED,cnt);
   m.drum(a+Y*(lift*.091f),lift*.181f,w*.961f,w*.961f,GLASS,cnt);
   m.drum(a+Y*(lift*.272f),lift*.037f,w*1.02f,w,stone,cnt);
   m.drum(a+Y*(lift*.309f),lift*.061f,w*.83f,w*.826f,INK,cnt);
   m.drum(a+Y*(lift*.37f),lift*.09f,w*.81f,w*.64f,CLADDING,cnt);
   m.drum(cap-Y*2.4f,3.2f,w*.672f,w*.656f,WEATHERED,cnt);
   for(int j=0;j<(lod?6:16);j++){
     float q=2*PI*j/(lod?6:16);
     V dir=X*cosf(q)+Z*sinf(q);
     V foot=a+Y*(lift*.314f)+dir*(w*.88f);
     V top=cap+dir*(w*.63f);
     m.beam(foot,top,w*.056f,WEATHERED);
     if(!lod)m.beam(foot+Y*1.6f,foot+dir*(w*.037f)+Y*1.6f,w*.022f,STRIPLIGHT);
   }
   int steps=lod?8:20;
   for(int j=0;j<steps;j++){
     V u=v(cosf(2*PI*j/steps),0,sinf(2*PI*j/steps));
     m.beam(a+u*(w*.671f),a+Y*(lift*.118f)+u*w,w*.054f,CLADDING);
     m.beam(a+u*w+Y*(lift*.118f),a+Y*(lift*.293f)+u*w,w*.05f,stone);
   }
   roofPlant(m,cap,w*.69f,1.f,angle,d,lod);
 }else{
   V offset=fore*(w*.23f*side);
   V a=start;
   int count=style==3?5:3;
   for(int k=1;k<=count;k++){
     float u=k/float(count);
     float l=w*(1-.63f*(u-1.f/count)),t=w*(1-.63f*u);
     V e=mix(start,cap+offset,u);
     plan.loft(m,a,e,l,style==3?t:l*.956f,GLASS);
     plan.loft(m,e-Y*3,e,t*1.21f,t*1.22f,spine);
     for(int j:{-1,1}){
       V rim=right*j;
       m.beam(a+rim*l,e+rim*(style==3?t:l*.956f),w*.097f,spine);
     }
     a=e;
   }
   cap=cap+offset;
   roofPlant(m,cap,w*.38f,.76f,angle,d,lod);
   beaconTower(m,cap,w*.61f,w*(.43f+1.12f*d()),d,lod);
 }
 m.seed=prev;
}
}
