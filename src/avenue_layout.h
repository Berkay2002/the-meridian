#pragma once
#include "shared.h"

namespace avenue {
enum Order:U{TENEMENT,BANK,TWIN,RIGGERS,CLINIC,SIGNAL,WORKS,HOTEL,REGISTRY};
constexpr U lotOrders=8;
struct Grid{float storey,bay;int suite;float room;int group;};
FN Grid grid(U order){
 switch(order){
 case TENEMENT:return {3.6f,4.f,2,5.4f,4};
 case BANK:return {4.8f,3.f,4,8.2f,3};
 case TWIN:return {4.2f,2.4f,5,9.1f,6};
 case RIGGERS:return {4.8f,4.f,3,9.7f,4};
 case CLINIC:return {4.2f,3.f,2,5.1f,1};
 case SIGNAL:return {4.8f,2.4f,4,6.3f,5};
 case WORKS:return {6.f,4.f,3,8.4f,2};
 case REGISTRY:return {4.8f,3.f,4,7.6f,4};
 default:return {4.2f,3.f,2,5.7f,6};
 }
}
constexpr float lotCentre=116,lotPitch=120,uptown=175;
struct Site{V centre;float yaw;};
FN Site block(int k,int j){return {v(k*345.f,0,j*323.f-1600),k*(j==-2?.11f:-.074f)};}
FN float lotOrigin(float z,float origin){return origin+lotPitch*roundf((z-origin)/lotPitch);}
FN Site site(V p,float origin){
 int k=p.x<0?-1:1;
 return fabsf(p.x)<uptown?Site{v(k*lotCentre,0,lotOrigin(p.z,origin)),0}:block(k,p.z<-2407.5f?-3:-2);
}
FN V turn(V a,float yaw){
 float c=cosf(yaw),s=sinf(yaw);
 return v(a.x*c-a.z*s,a.y,a.x*s+a.z*c);
}
FN V plot(V p,float origin){Site s=site(p,origin);return turn(p-s.centre,s.yaw);}
FN float along(V q,V n){return q.x*n.z-q.z*n.x;}
struct Finish{U order,tone,key;};
FN float pack(Finish f){return (f.order|f.tone<<4|f.key<<9)*(1.f/16777216);}
FN Finish unpack(float seed){
 U c=U(seed*16777216.f+.5f);
 return {c&15,c>>4&31,c>>9&1023};
}
FN bool surface(U m){return m>=AVENUE_ROOM&&m<=AVENUE_SIGN;}
FN bool lit(U m){return m==AVENUE_ROOM||m==AVENUE_LAMP||m==AVENUE_SIGN;}
}
