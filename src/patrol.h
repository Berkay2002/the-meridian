#pragma once
#include "tailoring.h"
#include "freight_track.h"

namespace underworld {
struct Beat {
 V centre;
 float heading,height,pace,period,offset,epoch;
 V across()const{return v(cosf(heading),0,-sinf(heading));}
 V forward()const{return v(sinf(heading),0,cosf(heading));}
 V world(V a,float t)const{
   return centre+forward()*(pace*(t-epoch)+a.z*height)+(across()*a.x+Y*a.y)*height;
 }
 float cycle(float t,int side)const{
   return (t-epoch)/period+offset+(side<0?.5f:0);
 }
 float contact(int k,int side)const{
   return epoch+(k-offset-(side<0?.5f:0))*period;
 }
};
inline Beat patrol(int id){
 return {patrolMark(id),PI,id?1.732f:1.858f,
         walkSpeed,id?1.054f:1.101f,id?.36f:.17f,walkEpoch};
}
struct Boot {
 V sole,forward,up;
 V at(float x,float y,float z)const{return sole+v(x,0,0)+up*y+forward*z;}
 V ankle()const{return at(0,.049f,0);}
};
inline Boot bootAt(const Beat& b,int s,float t){
 float phase=b.cycle(t,s),a=phase-floorf(phase);
 float u=sat((a-.6f)*2.5f);
 float reach=u*u*u*(10+u*(6*u-15));
 float step=b.period*b.pace/b.height;
 float tilt=.198f*(1-ease(0,.112f,a))-.479f*ease(.414f,.65f,a)*(1-ease(.65f,.843f,a))
            +.198f*ease(.843f,1,a);
 float rise=.048f*sinf(PI*u)*sinf(PI*u);
 float pivot=tilt>0?-.043f:.103f;
 V forward=v(0,sinf(tilt),cosf(tilt)),up=cross(forward,X);
 V sole=v(s*(.055f+.008f*sinf(PI*u)),rise,(.288f-a+reach)*step)+(Z-forward)*pivot;
 return {sole,forward,up};
}
template<class Emit> inline void contacts(Emit emit){
 for(int id:{0,1}){
   Beat beat=patrol(id);
   for(int side:{-1,1})for(int k=-3;k<=13;k++){
     float time=beat.contact(k,side);
     if(time<84.46f||time>=99.9f)continue;
     Boot boot=bootAt(beat,side,time);
     emit(time,id,side,beat.world(boot.at(0,0,-.043f),time));
   }
 }
}
inline V joint(V a,V b,V bend,float upper,float lower){
 V link=b-a;
 float length=len(link);
 V axis=link/length,side=unit(bend-axis*dot(bend,axis));
 float run=.5f*(length+(upper*upper-lower*lower)/length);
 return a+axis*run+side*sqrtf(fmaxf(0,upper*upper-run*run));
}
struct Stance {
 V pelvis,chest,neck,right,front;
 float twist,sway,turn,tilt,scan;
 explicit Stance(const Beat& b,int id,float t){
   float p=2*PI*b.cycle(t,1),age=t-b.epoch;
   twist=cosf(p-.32f);
   sway=sinf(p-.17f);
   scan=id?ease(-1.567f,-1.022f,age)*(1-ease(-.619f,.094f,age)):0;
   float mass=.016f*sway;
   float rise=.013f*(1-cosf(2*p-.78f));
   pelvis=v(mass,.489f+rise,0);
   chest=pelvis+v(-mass*.44f,.212f+.0022f*sinf(2*t+id),.019f);
   neck=chest+v(-mass*.23f,.088f,.008f);
   float glance=ease(-.969f,-.315f,age)*(1-ease(.525f,1.19f,age));
   float counter=.142f*twist+.023f*sinf(age*2.7f)-(id?-.134f*scan:.192f*glance);
   front=v(sinf(counter),0,cosf(counter));
   right=cross(Y,front);
   float look=ease(-1.073f,-.619f,age)*(1-ease(.547f,1.21f,age));
   float partner=ease(-2.37f,-1.583f,age)*(1-ease(-.81f,-.17f,age));
   float track=.285f+.149f*ease(-.684f,.102f,age)+.174f*ease(-.206f,.417f,age)+.363f*ease(.137f,.712f,age);
   float horizontal=mix(.051f+.416f*partner,-track,look);
   float vertical=mix(-.037f-.097f*partner,.11f+.091f*ease(-.413f,.45f,age),look);
   float settle=id?1:1-.716f*look;
   turn=(.041f*sinf(p*.5f)+.031f*twist)*settle+(id?.134f+.37f*scan+.323f*ease(-1.32f,.11f,age):horizontal);
   tilt=.017f*cosf(2*p+.66f)*settle+(id?-.068f+.113f*ease(.15f,.89f,age):vertical);
 }
 V sightLine()const{
   return v(sinf(turn)*cosf(tilt),sinf(tilt),cosf(turn)*cosf(tilt));
 }
 V headTop()const{
   V front=sightLine();
   return cross(front,unit(cross(Y,front)));
 }
 V visor()const{
   return neck+headTop()*.082f+sightLine()*.016f;
 }
 V hip(int s)const{
   return pelvis+v(.055f*s,.008f*s*sway,.019f*s*twist);
 }
 V shoulder(int s)const{return chest+right*(s*.101f)+Y*(.035f-.006f*s*sway);}
 V wrist(int s,int id)const{
   V a=shoulder(s);
   float swing=-s*(.87f*twist+.13f*sway);
   V rest=v(s*(.051f+.006f*sway),-.292f+.024f*swing*swing,.036f+.127f*swing);
   if(id&&s==-1)rest=v(-.043f-.007f*sway,-.194f+.012f*swing,.149f+.018f*swing);
   return a+mix(rest,v(.127f,-.176f,.182f),s>0?scan:0.f);
 }
 V elbow(int s,int id)const{
   V a=shoulder(s),w=wrist(s,id);
   V outward=right*float(s);
   float swing=.027f+.005f*s*twist;
   float gap=dot(w-a,outward)-swing;
   float upper=sqrtf(.177f*.177f-swing*swing),lower=sqrtf(.164f*.164f-gap*gap);
   return joint(a+outward*swing,w-outward*gap,-front,upper,lower);
 }
};
}
