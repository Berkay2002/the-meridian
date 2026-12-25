#pragma once
#include "shared.h"

namespace marketwall {
enum Kind{PLANT,HOMES,WORKSHOP,TEAROOM,STAIRWAY,BARE};
constexpr int bays=20,storeys=6;
constexpr float pitch=14,deck=6.067f,ceiling=5.41f,oldWall=25.5f,shopLine=23.7f,parapetLine=19.22f;
constexpr unsigned long long leftPlan =0'10213'41213'14005'55555ull;
constexpr unsigned long long rightPlan=0'10231'41301'21425'55555ull;
FN Kind kind(int bay,int side){return Kind(((side<0?leftPlan:rightPlan)>>(3*bay))&7);}
FN float turnover(float a){return a-floorf(a);}
FN bool surface(U m){return m>=MARKETWALL_PLASTER&&m<=MARKETWALL_LAMP;}
FN bool lit(U m){return m==MARKETWALL_GLASS||m==MARKETWALL_SIGN||m==MARKETWALL_LAMP;}
FN V place(int bay,int side,V q){return v(side*q.x,q.y,arcadeLight(bay,side).z+q.z);}
FN V local(int bay,int side,V p){return v(side*p.x,p.y,p.z-arcadeLight(bay,side).z);}
FN int bayAt(V p){return int(roundf((p.z-arcadeLight(0,p.x>0?1:-1).z)/pitch));}
FN U key(int bay,int side,int salt){return hash32(U(bay*613+(side+1)*7919+salt*104729+577));}
FN float pick(int bay,int side,int salt){return rnd(key(bay,side,salt));}

struct House{
 float z,half;
 float floor[storeys+1],front[storeys];
 int levels,rooms;
};
FN int houses(Kind type){return type==HOMES?2:1;}
FN House house(int bay,int side,int j){
 Kind type=kind(bay,side);
 House h{};
 auto r=[=](int salt){return pick(bay,side,salt+31*j);};
 h.z=type==HOMES?(j?3.06f:-3.06f):0;
 h.half=type==HOMES?2.95f:5.98f;
 h.rooms=type==HOMES?(r(3)<.5f?1:2):3;
 h.floor[0]=0;h.front[0]=shopLine;
 h.floor[1]=deck;h.front[1]=23.35f;
 switch(type){
 case HOMES:{
   h.levels=r(4)<.23f?3:r(4)<.71f?4:5;
   if((bay+j)%2)h.levels=h.levels>3?h.levels-1:4;
   h.floor[2]=deck+3.31f+.29f*r(5);
   float jetty=r(6)<.57f?1.27f+.31f*r(7):.21f;
   h.front[2]=h.front[1]-jetty;
   for(int k=3;k<=h.levels;k++)h.floor[k]=h.floor[k-1]+2.93f+.31f*r(5+k);
   h.front[3]=r(8)<.44f?h.front[2]-.31f:r(8)<.72f?h.front[2]:h.front[2]+.96f;
   h.front[4]=fmaxf(h.front[3]+.21f,23.93f);
   break;}
 case TEAROOM:
   h.levels=4;
   h.floor[2]=10.41f;h.front[2]=21.54f;
   h.floor[3]=14.13f;h.front[3]=23.62f;
   h.floor[4]=17.21f;
   break;
 case WORKSHOP:
   h.levels=3;
   h.floor[2]=15.43f;h.front[2]=22.71f;
   h.floor[3]=18.91f;
   break;
 case STAIRWAY:
   h.levels=4;
   h.front[1]=h.front[2]=h.front[3]=24.31f;
   h.floor[2]=9.77f;h.floor[3]=13.31f;h.floor[4]=16.73f;
   break;
 default:
   h.levels=2;h.front[1]=24.43f;
   h.floor[2]=17.33f;
 }
 return h;
}
FN int houseAt(Kind type,float z){return type==HOMES&&z>0?1:0;}
FN int storeyAt(const House& h,float y){
 int k=0;
 while(k+1<h.levels&&y>=h.floor[k+1]-.12f)k++;
 return k;
}

enum Upper{BALCONY,ORIEL,PAIR};
FN Upper upper(int bay,int side,int j,int k){
 float a=pick(bay,side,111+2*k+j);
 return a<.41f?BALCONY:a<.67f?ORIEL:PAIR;
}
FN float turned(int bay,int side,int j,int k){return pick(bay,side,131+2*k+j)<.5f?-1.f:1.f;}
struct Fixture{V p,hue;float power;};
FN V tungsten(){return v(1.13f,.571f,.207f);}
FN V paperLight(){return v(1.21f,.413f,.127f);}
FN V workWhite(){return v(.81f,.876f,.842f);}
FN int fixtures(Kind type){return type==HOMES?6:type==TEAROOM?7:type==WORKSHOP||type==STAIRWAY?5:type==PLANT?4:0;}
constexpr float shopPower=19.3f,keeperFloor=13.71f;
FN float doorway(int bay,int side,int j){
 House h=house(bay,side,j);
 return h.z+(pick(bay,side,41+j)<.5f?-1:1)*(h.half-1.23f);
}
FN float streetDoor(int bay,int side,int j){
 return (j?1.f:-1.f)*(1.37f+3.f*float(pick(bay,side,53+j)<.5f));
}
FN Fixture fixture(int bay,int side,int k){
 Kind type=kind(bay,side);
 V p=v(0,0,0),hue=tungsten();
 float power=12.9f;
 if(type==HOMES){
   if(k<2)p=v(23.02f,deck+2.61f,doorway(bay,side,k));
   else if(k<4){p=v(23.31f,3.13f,streetDoor(bay,side,k-2));power=shopPower;}
   else {
     House h=house(bay,side,k-4);
     float shift=turned(bay,side,k-4,2)*(upper(bay,side,k-4,2)==ORIEL?1.97f:-.05f);
     p=v(h.front[2]-.33f,h.floor[2]+2.23f,h.z+shift);
   }
 }else if(type==TEAROOM){
   if(k<3){p=v(25.93f,deck+2.72f,(k-1)*3.62f);power=16.3f;}
   else if(k<5){p=v(21.83f,deck+2.63f,k==3?-3.19f:3.19f);hue=paperLight();power=14.1f;}
   else {p=v(23.31f,3.13f,streetDoor(bay,side,k-5));power=shopPower;}
 }else if(type==WORKSHOP){
   if(k<2){p=v(25.61f,11.83f,k?2.79f:-2.79f);hue=workWhite();power=33;}
   else if(k==2){p=v(28.17f,deck+2.31f,3.33f);power=7.9f;}
   else {p=v(23.31f,3.13f,streetDoor(bay,side,k-3));power=shopPower;}
 }else if(type==STAIRWAY){
   if(k==0)p=v(23.93f,deck+2.69f,-4.13f);
   else if(k==1)p=v(23.93f,15.93f,5.03f);
   else if(k==2)p=v(23.93f,12.39f,-.91f);
   else {p=v(23.31f,3.13f,streetDoor(bay,side,k-3));power=shopPower;}
 }else{
   if(k==0){p=v(24.03f,deck+2.93f,3.77f);hue=workWhite();power=9.7f;}
   else if(k==3)p=v(24.03f,keeperFloor+2.27f,-4.21f);
   else {p=v(23.31f,3.13f,streetDoor(bay,side,k-1));power=shopPower;}
 }
 return {place(bay,side,p),hue,power};
}
FN bool within(V p){
 float x=fabsf(p.x);
 return x>12.4f&&x<30.2f&&p.y>-.2f&&p.y<24&&p.z>-193&&p.z<94;
}

constexpr U leftFlights=1u<<11|1u<<14|1u<<17,rightFlights=1u<<9|1u<<12|1u<<14;
constexpr float flightInner=16.81f,flightOuter=18.69f,flightRun=9.86f,landing=1.93f;
FN bool hasFlight(int bay,int side){return ((side<0?leftFlights:rightFlights)>>bay)&1;}
FN int climb(int bay,int side){return pick(bay,side,71)<.5f?-1:1;}
FN float headOfFlight(int bay,int side){return climb(bay,side)*(.5f*flightRun);}

struct Emblem{V p;float wide,tall;int design;};
FN bool hasEmblem(int bay,int side){
 Kind type=kind(bay,side);
 return type==TEAROOM||type==WORKSHOP||(type==HOMES&&pick(bay,side,61)<.62f);
}
FN Emblem emblem(int bay,int side){
 Kind type=kind(bay,side);
 float z=type==TEAROOM?-5.37f:type==WORKSHOP?-6.09f:0;
 float x=type==WORKSHOP?19.61f:20.71f,y=type==HOMES?8.67f:type==TEAROOM?12.31f:12.87f;
 int design=type==TEAROOM?0:type==WORKSHOP?1:2+int(3*pick(bay,side,62));
 return {place(bay,side,v(x,y,z)),type==HOMES?1.07f:1.31f,type==HOMES?1.07f:2.17f,design};
}
struct Plate{V p;int number;};
constexpr float plateWide=.47f,plateTall=.37f;
FN Plate plate(int bay,int side,int j){
 float z=doorway(bay,side,j);
 float x=house(bay,side,j).front[1];
 return {place(bay,side,v(x-.09f,deck+1.87f,z+(z<house(bay,side,j).z?.93f:-.93f))),2*bay+j};
}

constexpr float cabinWide=3.3f,crossingHalf=4.11f,towerLine=16.95f,towerHalf=2.1f,bridgeEnd=27.4f;
FN float spanZ(int row){return 66.3f+7.9f*row;}
FN float spanDeck(int row){return 9.83f+16.9f*row;}
FN bool spanned(V p){return fabsf(p.x)<20.4f&&p.z>60.9f&&p.z<79&&p.y>1.7f;}
FN int spanAt(V p){return p.y>24?1:0;}
FN int cellAt(float x){return int(fmaxf(-4,fminf(4,floorf(x/cabinWide+.5f))));}
FN bool pavilion(int cell){return cell>-2&&cell<2;}
FN int cabinLevels(int row,int cell){
 if(row==0)return 2;
 return cell==3||cell==-3?0:cell==-1||cell==0||cell==2?2:1;
}
struct Cabin{float left,right,low,high,front;};
FN Cabin cabin(int row,int level,int cell){
 float y=spanDeck(row);
 Cabin c={cabinWide*(cell-.5f),cabinWide*(cell+.5f),y,y+2.93f,-2.19f};
 if(row==0){
   if(level){c.low=y+3.17f;c.high=y+(pavilion(cell)?6.43f:5.79f);c.front=pavilion(cell)?-3.61f:-3.27f;}
   return c;
 }
 float a=pick(cell+20,2,1),b=pick(cell+20,2,3);
 c.high=y+2.57f+.29f*a;c.front=-2.23f+.47f*b;
 if(level){c.low=c.high+.17f;c.high=c.low+2.29f+.31f*b;c.front-=.43f;}
 return c;
}
FN bool inTower(V p){return fabsf(p.x)>towerLine-towerHalf&&p.y<spanDeck(0);}
FN Cabin towerHall(float x){
 float middle=x<0?-towerLine:towerLine;
 return {middle-towerHalf,middle+towerHalf,.05f,4.31f,-4.05f};
}
FN float underArch(float x){float t=x/(towerLine-towerHalf);return spanDeck(0)-1.53f-2.41f*t*t;}
FN float bowstring(float x){float t=x/18.9f;return spanDeck(1)+.23f+7.63f*(1-t*t);}
FN int crossingLamps(int rank){return rank==0?8:rank==1?4:5;}
FN Fixture crossingLamp(int rank,int k){
 if(rank==0)return {v(cabinWide*(k-3.5f),spanDeck(0)+2.31f,spanZ(0)-3.03f),k>1&&k<6?paperLight():tungsten(),13.1f};
 if(rank==1)return {v(cabinWide*(2.5f*k-3.75f),spanDeck(1)+2.29f,spanZ(1)-2.93f),tungsten(),12.3f};
 float x=4.95f*(k-2);
 return {v(x,underArch(x)-.93f,spanZ(0)),workWhite(),24.1f};
}
}
