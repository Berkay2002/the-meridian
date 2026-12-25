#pragma once
#include "nightliner_lines.h"

namespace port {
constexpr int services=17;
enum Class{Nightliner,Freight,Waterbus,Inspector};
struct Pose{
 Cam frame;float scale;int model;
 FN V point(V p)const{return frame.o+(frame.r*p.x+frame.u*p.y+frame.f*p.z)*scale;}
 FN V local(V a)const{return v(dot(a,frame.r),dot(a,frame.u),dot(a,frame.f));}
};
FN Pose aim(V centre,V aft,float tilt,float scale,int model){
 V x=unit(aft),z=unit(cross(x,v(0,1,0))),y=cross(z,x);
 V up=y*cosf(tilt)+z*sinf(tilt);
 return {{centre,cross(x,up),x,up},scale,model};
}
FN Pose pose(int service,float t,float terminal){
 float dt=t-113.4f;
 V centre=v(0,0,terminal);
 if(service==0){
   float gather=sat((t-112.2f)/5),way=8.5f*(t-111)+110*(5*gather*gather*gather*(1-.5f*gather)+fmaxf(0,t-117.2f));
   float slew=.29f+.0008f*way;
   V course=v(-cosf(slew),.075f,sinf(slew));
   return aim(v(-257,5344,363)+v(-.957f,.1f,.29f)*way,-course,.045f+.03f*sinf(.35f*dt),1,Nightliner);
 }
 if(service<4){
   int i=service-1;
   float d=t-115.6f-i*1.16f;
   float slope=18.f-4.f*i,speed=208.f+19.f*i;
   float grade=tanhf(d/14.f);
   V b=v(speed*d,5550+78*i+slope*14*grade,1361-43*d+248*i);
   return aim(centre+b,v(-speed,-slope*(1-grade*grade),43),.187f-.08f*i,i==0?.56f:i==1?.374f:.311f,
              i==0?Freight:i==1?Waterbus:Inspector);
 }
 int i=service-4;
 float sense=i%3?1.f:-1.f;
 float radius=(sense>0?871:986)+36*rnd(i+75);
 float speed=(sense>0?81:59)+11*rnd(i+347);
 float a=2*PI*(i+.116f*rnd(i+159))/13+sense*speed*dt/radius;
 float y=(sense>0?4906:4759)+91*sinf(a+.16f);
 V b=v(cosf(a)*radius,y,sinf(a)*radius);
 V axis=v(radius*sinf(a),-91*cosf(a+.16f),-radius*cosf(a))*sense;
 return aim(centre+b,axis,sense*.228f,.135f+.116f*rnd(i+16),
            sense<0?Freight:i%3==1?Waterbus:Inspector);
}
}
