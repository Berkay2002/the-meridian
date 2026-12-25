#pragma once
#include "shared.h"

namespace underworld {
constexpr float deck=6.07f,lip=-11.3f,back=-19.12f,first=-112.f,last=-86.f;
constexpr float gateZ=-90.4f,gateX=-15.93f;
constexpr int accessBay=6,rings=12;
constexpr float spacing=29.5f;
constexpr float shaftLeft=-25,shaftRight=-6,shaftNear=-150,shaftEnd=-102;
constexpr float shaftLow=66,shaftHigh=400,carZ=-135,railTop=560;
constexpr float warningGlass=.823f,approachLens=.326f,clearanceLamp=.176f,warehouseLens=.291f;
constexpr float pass=82.49f,speed=48,gateStart=86.14f;
constexpr float walkEpoch=87,walkSpeed=1.25f,gateTravel=1.553f;
constexpr float dispatch=86.16f,streetTurn=87.28f,rollerSpeed=6.32f;
constexpr float runnerLamp=.211f,runnerTail=.865f;
FN float rollDistance(float t,float span){
 float u=sat(t/span);
 return fmaxf(0,t-span)+span*u*u*u*(1-.5f*u);
}
struct BarrowPose {
 V base,axis,right,up;
 float run,lean,push;
 FN V direction(V p)const{return right*p.x+up*p.y+axis*p.z;}
 FN V point(V p)const{return base+direction(p);}
 FN V inverse(V p)const{return v(dot(p,right),dot(p,up),dot(p,axis));}
 FN V local(V p)const{return inverse(p-base);}
 FN V motor()const{return point(v(0,-.17f,-.627f));}
};
constexpr float porterHeight=1.773f,stepBoard=-.584f,tillerLens=.558f;
FN V gripPoint(int side){return v(side*.161f,.611f,.228f);}
FN V handle(){return gripPoint(0)*porterHeight+v(0,0,stepBoard);}
FN V tillerLight(){return handle()+v(0,.056f,-.002f);}
FN V tillerHue(){return v(.331f,.736f,.856f);}
constexpr float crossing=13.21f,crossTime=3.31f,surge=1.79f,brake=96.45f,brakeTime=2.52f;
FN float glide(float span,float time){
 float u=sat(time/span);
 return u*u*u*(10+u*(6*u-15));
}
FN float crossSpeed(float time){
 float u=sat(time/crossTime);
 return (crossing*30/crossTime)*u*u*(1-u)*(1-u);
}
FN float rollSpeed(float time){
 return rollerSpeed*(ease(streetTurn,streetTurn+surge,time)-ease(brake,brake+brakeTime,time));
}
FN float rollImpulse(float time,float span){
 float u=sat(time/span);
 return (6*rollerSpeed/span)*u*(1-u);
}
FN V acceleration(float t){
 float u=sat((t-dispatch)/crossTime);
 float ax=(crossing*60/(crossTime*crossTime))*u*(1-u)*(1-2*u);
 return v(ax,0,rollImpulse(t-streetTurn,surge)-rollImpulse(t-brake,brakeTime));
}
FN BarrowPose barrowAt(float t){
 float t0=t-dispatch;
 float dx=crossSpeed(t0),dz=rollSpeed(t);
 float run=sat(sqrtf(dx*dx+dz*dz)/7.47f);
 float advance=rollDistance(t-streetTurn,surge)-rollDistance(t-brake,brakeTime);
 float ride=.043f*sinf(t0*4.3f)+.013f*sinf(t0*6.82f);
 float y=6.418f+.31f*glide(2.32f,t0+.42f)-2.34f*glide(3.08f,t-88.52f)+ride*(.28f+.72f*run);
 V base=v(-16.58f+crossing*glide(crossTime,t0),y,-83.53f+rollerSpeed*advance);
 V tangent=t<=streetTurn?v(1,0,0):t>=dispatch+crossTime?v(0,0,1):unit(v(dx,0,dz));
 V side=v(tangent.z,0,-tangent.x),vertical=v(0,1,0);
 V force=acceleration(t);
 V cue=force*.46f+acceleration(t+.116f)*.38f+acceleration(t-.102f)*.16f;
 float age=t0-crossTime;
 float rebound=.642f*ease(-.094f,.163f,age)*ease(.546f,.163f,age);
 float bank=dot(cue,side)*.566f+rebound;
 float pitch=dot(cue,tangent)*.635f;
 V rolled=unit(vertical*9.81f+side*bank);
 V right=cross(rolled,tangent);
 V up=unit(rolled*9.81f+tangent*pitch);
 V axis=cross(right,up);
 V load=vertical*9.81f+force;
 float normal=dot(load,up);
 return {base,axis,right,up,run,dot(load,right)/normal,dot(load,axis)/normal};
}
FN V patrolMark(int id){return v(id?-13.3f:-12.2f,deck,-91.4f-(id?.45f:0));}
FN float patrolFinish(int id){return id?.74f:.23f;}
FN float patrolTime(float t){
 float limit=t<walkEpoch?2.54f:12.9f;
 float age=fabsf(t-walkEpoch);
 float fade=sat(age-limit);
 float dt=fminf(age,limit)+fade*(1-fade*fade*(1-.5f*fade));
 return walkEpoch+copysignf(dt,t-walkEpoch);
}
FN float gateOpen(float t){return ease(gateStart,gateStart+.96f,t)*(1-ease(90.35f,91.46f,t));}
FN V doorLeaf(int s,float t){return v(gateX-.034f,deck+1.457f,gateZ+s*(.802f+gateTravel*gateOpen(t)));}
FN float collarHeight(int i){return shaftLow+spacing*i;}
FN float hoistTime(float t){
 float limit=t<pass?2.54f:6.14f;
 float age=fabsf(t-pass);
 float fade=sat((age-limit)/1.2f);
 float dt=fminf(age,limit)+1.2f*fade*(1-fade*fade*(1-.5f*fade));
 return copysignf(dt,t-pass);
}
FN V freightCar(float t){return v(0,402-speed*hoistTime(t),carZ);}
FN V throat(){return v(-9,796,-202);}
FN V guideLight(float h){return v(shaftRight-.816f,h,shaftEnd-1.39f);}
constexpr float inspectionLens=.537f,passLens=.527f,cabinLens=.052f;
FN V passLight(){return v(lip-.207f,deck+.834f,-95.193f);}
FN V passHue(){return v(.704f,.847f,1.046f);}
FN V cabinLight(){return v(gateX-1.307f,deck+2.612f,gateZ);}
FN V cabinHue(){return v(.992f,.83f,.582f);}
FN V inspectionHue(){return v(.942f,.927f,.841f);}
FN V inspectionLight(){return v(-12.993f,deck+3.073f,-94.276f);}
FN V passageLight(int k){return v(-14.76f,deck+3.355f,-108.9f+5.12f*k);}
FN V archLight(int s){return v(gateX+.23f,deck+1.94f,gateZ+s*1.613f);}
FN V ticketLight(){return v(-13.25f,deck+2.457f,last-.32f);}
FN V lanternWhite(){return v(.678f,.943f,.971f);}
FN V sodium(){return v(1.11f,.501f,.193f);}
FN V glassLight(float key){
 return key<.25f?lanternWhite():key<.5f?sodium():key<.75f?v(.117f,.59f,.419f):v(.89f,.139f,.052f);
}
FN bool onPatrol(U m){return m>=PATROL_COAT&&m<=PATROL_LENS;}
FN bool inFreight(U m){return m>=FREIGHT_WALL&&m<=FREIGHT_NUMBER;}
FN float corridor(V p){
 return ease(-194,-147,p.z)*ease(-64,-94,p.z)*ease(-44,-19,p.x)*ease(6,-6,p.x)*ease(7,46,p.y)*ease(510,380,p.y);
}
}
