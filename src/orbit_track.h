#pragma once
#include "mesh.h"

inline Cam linerFrame(){
 return {v(-301091.375f,789161.75f,-2422510.f),
         v(.655100346f,.596518636f,-.463690698f),
         v(-.620037198f,.0737594664f,-.781097591f),
         v(-.431737661f,.79920274f,.418183565f)};
}
constexpr float berthRoll=.32f;
inline Cam berthFrame(float t){
 Cam start{v(-63914.15625f,742138.75f,-1656944.375f),
           v(.0550069846f,-.324067533f,.944433451f),
           v(.56154567f,.274185687f,-.616278768f),Y};
 return coast(start,v(2620,2330,6640),t-6);
}
inline Cam stationPose(){
 V mast=unit(v(.2f,.76f,-.62f)),r=unit(X-mast*mast.x);
 return {rgb(0),cross(r,mast),r,mast};
}
inline Cam stationFrame(float t){
 Cam berth=berthFrame(t),pose=stationPose();
 V x=unit(berth.r),side=unit(cross(x,berth.u));
 V y=cross(side,x)*cosf(berthRoll)+side*sinf(berthRoll),z=cross(x,y);
 auto turn=[&](V q){return x*q.x+y*q.y+z*q.z;};
 return {berth.o,turn(pose.f),turn(pose.r),turn(pose.u)};
}
inline Cam cargoFrame(float t){
 V drift=packetVelocity()+linerFrame().r*21000;
 V velocity=v(-56000,11500,66000);
 Cam start{v(-82080,938949,-1345290),v(.026925197f,-.37813458f,.92535895f),-unit(velocity-drift),Y};
 return coast(start,velocity,t-14);
}
inline V satelliteCentre(int id){
 return id?v(-14468739.f,-5135650.f,57576700.f):v(27035496.f,-6747679.5f,33986556.f);
}

