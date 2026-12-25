#pragma once
#include "shared.h"

namespace crown {
constexpr int courses=35,rootCourses=9,flutes=20,storeys=10;
constexpr float base=4190,foot=3450;
FN int side(int id){return (id&1)?-1:1;}
FN int face(int id){return id<3?-1:1;}
FN float peak(int id){
 return id==1?6050.f:id==2?6160.f:id==3?5890.f:5980.f;
}
FN float level(int id,int k){return mix(base,peak(id),float(k)/courses);}
FN float rootLean(float y){float t=1-sat((y-foot)/(base-foot));return t*t;}
FN V axis(int id,float y){
 if(id>4)return v(9.f*(id-5),y,-18.f*(id-5));
 float u=sat((y-4840)/(peak(id)-4840)),lean=1-.46f*rootLean(y);
 return v(side(id)*(313+114*sinf(u*PI)-93*u)*lean,y,(face(id)*(212-126*u)+side(id)*32)*lean);
}
FN float radius(int id,float y){return 133-96*rootLean(y)-99*ease(4970,peak(id),y);}
FN V section(int id,float y){
 if(id>4)return axis(id,y);
 float k=fminf(courses,fmaxf(-rootCourses,(y-base)/(peak(id)-base)*courses));
 int j=int(fminf(courses-1,floorf(k)));
 return mix(axis(id,level(id,j)),axis(id,level(id,j+1)),k-j);
}
FN V polar(float a,float ratio=1){return v(cosf(a),0,ratio*sinf(a));}
constexpr float lampLine=2.9f;
FN float dimmed(float tone,float width){return roundf(16*width/lampLine)+.99f*(tone-floorf(tone));}
FN float dimming(float seed){return seed<1?1.f:floorf(seed)/16;}

enum Use{Office,Home,Lobby,Plant};
constexpr int transfers=6,unused=99;
FN int transfer(int id,int n){
 const int cuts[4][transfers]={{-6,3,12,21,28,unused},{-4,5,12,20,29,unused},{-7,2,9,16,24,30},{-5,6,16,23,30,unused}};
 return cuts[id-1][n];
}
FN int zone(int id,int course){
 int n=0;
 while(n<transfers&&course>transfer(id,n)+1)n++;
 return n;
}
FN Use use(int id,int course){
 int n=zone(id,course);
 if(n<transfers&&course>=transfer(id,n))return course==transfer(id,n)?Plant:Lobby;
 return (n+id)%2?Home:Office;
}
FN float setback(int id,float course){
 int n=zone(id,int(floorf(course)));
 if(n<transfers&&course>=transfer(id,n))return 1;
 float from=n?transfer(id,n-1)+2.f:-rootCourses;
 float to=n<transfers&&transfer(id,n)<unused?transfer(id,n):courses;
 return sat((course-from)/(to-from));
}
FN int around(int k){return (k%flutes+flutes)%flutes;}
FN int handedBay(int id,int bay){return around(side(id)<0?bay:2*flutes-11-bay);}
FN int handedFlute(int id,int flute){return around(side(id)<0?flute:2*flutes-10-flute);}
FN bool liftBay(int id,int bay){
 int k=handedBay(id,bay);
 return k==3||k==13;
}
FN bool pylon(int id,int flute){
 int k=handedFlute(id,flute);
 return k==0||k==3||k==4||k==10||k==13||k==14;
}
struct Notch{int bay,wide,low,tall;};
constexpr int notches=4;
FN Notch notch(int id,int n){
 const Notch cuts[4][notches]={
   {{15,3,6,4},{14,2,15,4},{16,2,23,4},{10,2,16,3}},
   {{16,2,8,3},{14,3,15,4},{16,2,23,4},{10,3,1,3}},
   {{14,2,5,3},{16,2,11,4},{14,3,19,3},{0,2,12,3}},
   {{15,3,1,3},{14,2,9,4},{16,2,19,3},{0,2,18,4}}};
 return cuts[id-1][n];
}
FN bool garden(int id,int course,int bay){
 int k=handedBay(id,bay);
 for(int n=0;n<notches;n++){
   Notch q=notch(id,n);
   if(k>=q.bay&&k<q.bay+q.wide&&course>=q.low&&course<q.low+q.tall)return true;
 }
 return false;
}
constexpr int landings=12;
FN float ringRadius(float a){return 586+17*cosf(3*a);}
FN V ringPoint(float a,float r,float y){return v(cosf(a)*r,5010+y+111*sinf(a+.16f),sinf(a)*r);}
}
