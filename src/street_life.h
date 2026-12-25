#pragma once
#include "market_people.h"
#include "depths_layout.h"

namespace streetlife {
using namespace townsfolk;
struct Bystander{
 V p;float h,yaw;Act act;V aim;
 float ledge,reach;
 traders::Framing size;
 Look look;
 Cue cue()const{return {act,86.2f+5*look.key,3.1f+2.3f*look.key,aim,ledge,reach};}
 void emit(Mesh& m,float t)const{
   Performer figure(m,p,h,yaw,look,size.detail(),size.nearFace(),cue());
   figure.play(upright(look,0,0,t,true),t);
 }
};
struct Visit{float from=1e9f,to=-1e9f,pixels=0;};
constexpr float legible=22;
inline Visit visit(V p){
 Visit seen;
 traders::screening([&](Cam camera,float t){
   traders::Framing now;
   now.include(camera,p,1.7f);
   seen.pixels=fmaxf(seen.pixels,now.pixels);
   if(now.pixels<legible)return;
   seen.from=fminf(seen.from,t);seen.to=fmaxf(seen.to,t);
 });
 return seen;
}
inline bool pavingFree(V p){
 if(fabsf(p.x)<depths::railX+.62f&&fabsf(p.z)<depths::railZ+.62f)return false;
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Stand a=stand(i,side);
   if(p.x*side>a.p.x*side-3.6f&&p.x*side<a.p.x*side+3.2f&&fabsf(p.z-a.p.z)<.5f*a.length+.85f)return false;
 }
 return fabsf(p.x)<11.4f;
}
struct Company{
 std::vector<Bystander> people;
 std::vector<V> taken;
 bool alone(V p,float room)const{
   for(V q:taken)if(len(q-p)<room)return false;
   return true;
 }
 void place(V p,float h,float yaw,Outline kind,U id,Act act,V aim=rgb(0),float ledge=0,float reach=0){
   Look look=lookOf(kind,id);
   if(kind==ELDER&&!freeHands(act))look.load=EMPTY;
   people.push_back({p,h,yaw,act,aim,ledge,reach,{},look});
   taken.push_back(p);
 }
 bool circle(V centre,int n,Dice& d,Deck& deck,U id){
   static constexpr V sky={0,1,0};
   float turn=2*PI*d(),radius=n==2?.39f:n==3?.52f:.63f;
   bool wonder=d()<.4f;
   float tall[4];
   V spot[4];
   for(int k=0;k<n;k++){
     float phi=turn+2*PI*(k+.24f*(d()-.5f))/n;
     spot[k]=centre+v(sinf(phi),0,cosf(phi))*radius;
     tall[k]=1.55f+.31f*d();
     if(!pavingFree(spot[k]))return false;
   }
   V marvel=v((d()-.5f)*9,11+5*d(),9*(d()-.5f)+6);
   for(int k=0;k<n;k++){
     V mate=centre-spot[k]+Y*(.93f*(tall[(k+1)%n]-tall[k]));
     float yaw=atan2f(mate.x,mate.z)+.34f*(d()-.5f);
     Act act=k==0?CHAT:d()<.4f?CHAT:d()<.7f?WAIT:EAT;
     V aim=mate;
     if(wonder&&k<2){
       act=k?GAZE:INDICATE;
       aim=marvel-spot[k]-sky*(.8f*tall[k]);
     }
     place(spot[k],tall[k],yaw,deck.deal(),id+k,act,aim);
     if(k==1&&d()<.4f&&people.back().look.person())people.back().look.load=TOTE;
   }
   return true;
 }
 template<class Clear> void gather(Clear clear){
   Deck deck({{COAT,16.f},{ROBE,12.f},{SKIRT,18.f},{CLOAK,12.f},{JACKET,10.f},{WORKER,8.f},{ELDER,7.f},{FORMAL,6.f},{BRUTE,5.f},{CAPE,4.f},{QUILL,4.f},{SHELLBACK,3.f}},9107);
   Dice d{40823};
   U id=20000;
   std::vector<V> rounds;
   for(int trial=0;trial<1400&&rounds.size()<20;trial++){
     V centre=v((d()-.5f)*10.6f,0,mix(-97.f,31.f,d()));
     int n=2+d.choose(3);
     float radius=n==2?.39f:n==3?.52f:.63f,room=radius+.52f;
     bool lonely=true;
     for(V q:rounds)lonely=lonely&&len(q-centre)>5.2f;
     if(!lonely||!pavingFree(centre)||!alone(centre,radius+.75f))continue;
     Visit seen=visit(centre);
     if(seen.pixels<58||!clear(centre,room,seen))continue;
     if(!circle(centre,n,d,deck,id))continue;
     id+=8;
     rounds.push_back(centre);
   }
   for(int side:{-1,1})for(int i=3;i<15;i++){
     Stand a=stand(i,side),b=stand(i+1,side);
     float from=a.p.z+.5f*a.length+.9f,to=b.p.z-.5f*b.length-.9f;
     if(to-from<.5f)continue;
     for(int k=0;k<3;k++){
       V centre=v(side*mix(6.5f,10.2f,d()),0,mix(from,to,d()));
       if(!pavingFree(centre)||!alone(centre,1.45f))continue;
       Visit seen=visit(centre);
       if(!clear(centre,1.1f,seen))continue;
       float facing=-side*PI*.5f+1.7f*(d()-.5f);
       float choice=d();
       if(choice<.34f)circle(centre,2+d.choose(2),d,deck,id);
       else if(choice<.6f){
         Outline kind=d()<.5f?WORKER:d()<.5f?JACKET:BRUTE;
         place(centre,1.62f+.2f*d(),facing,kind,id,SIT,v(-side*2.f,-.1f,d()-.5f));
         V mate=centre+v(sinf(facing+.9f),0,cosf(facing+.9f))*.92f;
         if(d()<.6f&&pavingFree(mate)&&alone(mate,.7f))
           place(mate,1.6f+.2f*d(),facing+PI+.9f,deck.deal(),id+1,EAT,centre-mate-Y*.4f);
       }else if(choice<.78f){
         V marvel=v(-side*9.f,12,4+8*d());
         place(centre,1.63f+.2f*d(),atan2f(marvel.x,marvel.z),deck.deal(),id,GAZE,marvel);
         V kid=centre+v(.45f,0,.42f);
         if(pavingFree(kid)&&alone(kid,.55f))place(kid,1.05f+.15f*d(),atan2f(marvel.x,marvel.z)+.3f,CHILD,id+1,INDICATE,marvel);
       }else place(centre,1.58f+.25f*d(),facing,deck.deal(),id,d()<.5f?SLATE:EAT);
       id+=8;
     }
   }
   constexpr float bar=1.02f,stance=.29f;
   for(int k=0;k<52;k++){
     int face=k%4;
     float along=(d()-.5f)*2;
     V p=face<2?v((face?1:-1)*(depths::railX+stance),0,along*(depths::railZ-.6f)):
                v(along*(depths::railX-.5f),0,(face==3?1:-1)*(depths::railZ+stance));
     Visit seen=visit(p);
     if(!alone(p,.64f+1.3f*d()*d())||!clear(p,.5f,seen))continue;
     float h=1.6f+.24f*d(),yaw=face==0?PI*.5f:face==1?-PI*.5f:face==2?0:PI;
     Outline kind=deck.deal();
     if(kind==ELDER||kind==CAPE)kind=JACKET;
     place(p,h,yaw+.2f*(d()-.5f),kind,id++,PEER,rgb(0),bar/h,(stance-.02f)/h);
   }
   traders::screening([&](Cam camera,float){for(auto& a:people)a.size.include(camera,a.p,a.h);});
   int turn=0;
   for(auto& a:people)if(turn++%9==2)brighten(a.look,turn/9*3+1);
 }
};
}
