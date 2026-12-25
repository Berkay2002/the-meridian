#pragma once
#include "gestures.h"
#include "trading.h"
#include "view.h"

namespace traders {
struct Framing {
 float pixels=0;
 void include(Cam c,V p,float h){
   V d=p+Y*(.5f*h)-c.o;
   float z=dot(d,c.f),w=len(c.r),a=len(c.u);
   if(z<=.01f||fabsf(dot(d,c.r)/w)>z*w+.39f||fabsf(dot(d,c.u)/a)>z*a+h*.54f)return;
   pixels=fmaxf(pixels,540*h/(z*a));
 }
 bool nearFace()const{return pixels>=142;}
 bool fitted()const{return pixels>=67;}
 int detail()const{return fitted()?2:pixels>=26?1:0;}
};
template<class See> inline void screening(See see){
 for(auto reel:{std::pair<int,int>{1960,2363},std::pair<int,int>{2925,2945}})
   for(int frame=reel.first;frame<=reel.second;frame++){
     auto at=shot::moment(frame);
     see(filmView(at),float(at.story));
   }
}
enum Role {VENDOR,CUSTOMER};
enum Task {SERVE,POLISH,SORT};
struct Actor {
 V p;
 float h,yaw;
 U id;
 Role role;
 Task task;
 float beat,period,counterDistance;
 Framing size;
 V partner{};
 townsfolk::Act act=townsfolk::TRADE;
 townsfolk::Look look{};
 bool inConversation()const{return dot(partner,partner)>.01f;}
};
struct Gesture {
 float present,answer,attention;
 V object;
};
constexpr float sellerMark=.74f,serviceLine=1.239f;
inline Gesture exchange(const Actor& a,float t){
 float now=remainderf(t-a.beat,a.period);
 float lift=ease(-.77f,-.21f,now)*ease(.96f,.49f,now);
 float accept=ease(-.25f,.19f,now)*ease(1.48f,.89f,now);
 float look=ease(-1.11f,-.54f,now)*ease(1.61f,1.08f,now);
 float sweep=cosf(6.1f*now+.48f)*ease(-1.21f,-.61f,now)*ease(1.1f,.88f,now);
 float x=a.task==POLISH?.068f+.099f*sweep:.097f-.068f*lift;
 float y=(counterTop-a.p.y)/a.h+(a.task==POLISH?0:(a.task==SORT?.109f:.143f)*lift);
 float z=(serviceLine-sellerMark)/a.h-(a.task==POLISH?0:.039f*lift);
 return {lift,accept,look,v(x,y,z)};
}
inline townsfolk::Look shopperLook(const Actor& a,townsfolk::Deck& deck,int turn){
 using namespace townsfolk;
 Dice d{hash32(a.id+4409)};
 Outline o=a.h<1.3f?CHILD:deck.deal();
 Look look=lookOf(o,a.id);
 bool hands=freeHands(a.act);
 if(o==ELDER&&!hands)look.load=EMPTY;
 if(o!=CHILD&&o!=ELDER&&d()<.62f){
   constexpr Load bags[]={BASKET,PACK,BASKET,PACK,SACK,TOTE,LANTERN,HEADLOAD};
   look.load=bags[d.choose(hands&&a.act!=TRADE&&a.act!=INDICATE?8:4)];
 }
 if(o==CAPE&&look.load==BASKET)look.load=EMPTY;
 if(turn%11==3)brighten(look,turn/11*5+2);
 return look;
}
inline townsfolk::Look sellerLook(const Actor& a,townsfolk::Deck& deck){
 using namespace townsfolk;
 Outline o=deck.deal();
 Look look=lookOf(o,a.id);
 Dice d{hash32(a.id+977)};
 constexpr Cover covers[]={WRAP,KERCHIEF,CAP,BARE,SEDGE,WRAP};
 look.cover=covers[d.choose(6)];
 look.apron=true;
 look.load=EMPTY;
 look.gait.stoop=0;
 look.hem=fmaxf(look.hem,.2f);
 return look;
}
inline std::vector<Actor> cast(){
 using namespace townsfolk;
 std::vector<Actor> people;
 constexpr float streetEdge=6.36f,elbowRoom=.7f;
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Stand a=stand(i,side);
   U key=hash32(931*i+side*13);
   Dice d{key+32};
   float offset=1.9f*d()-.9f;
   U trade=stockKind(i,side);
   Task job=trade==0?SERVE:trade==1||trade==3?SORT:POLISH;
   float count=4.28f+2.42f*rnd(key+158);
   float peak=87.53f+1.168f*(i-6)+2.71f*(rnd(key+154)-.5f);
   float h=1.653f+.161f*rnd(key+152);
   if(side<0&&i==5)offset=-.89f;
   U first=10000+U(16*i+(side>0?256:0));
   V foot=a.p-X*(side*sellerMark)+Y*.2f+Z*offset;
   size_t seller=people.size();
   people.push_back({foot,h,-side*PI*.5f,first,VENDOR,job,peak,count,sellerMark,{}});
   U next=first+1;
   auto join=[&](float depth,float z,float stature,float turn,Act act){
     V q=a.p-X*(side*depth)+Z*z;
     if(fabsf(q.x)<streetEdge)return false;
     for(size_t k=seller+1;k<people.size();k++)if(len(people[k].p-q)<elbowRoom)return false;
     float start=peak+count*(.19f+.62f*rnd(next+187));
     people.push_back({q,stature,side*PI*.5f+turn,next++,CUSTOMER,job,start,count,depth,{},{},act});
     return true;
   };
   float tall=1.54f+.31f*d();
   join(3.09f+.07f*d(),offset+.5f*(d()-.5f),tall,0,TRADE);
   Actor& regular=people.back();
   regular.beat=peak;
   V eyes=foot-regular.p+Y*((h-regular.h)*.916f);
   regular.partner=eyes;
   people[seller].partner=-eyes;
   regular.yaw=side*PI*.5f+side*atanf((regular.p.z-foot.z)/fabsf(eyes.x));
   constexpr Act errands[]={PICK,INDICATE,PAY,PICK,LEAN,TRADE,PICK,PAY};
   int slots=a.length>7.6f?5:4;
   for(int k=0;k<slots;k++){
     Act act=errands[d.choose(8)];
     float stature=act==LEAN?1.79f+.08f*d():1.53f+.32f*d();
     float z=((k+.5f)/slots-.5f)*.88f*a.length+.52f*(d()-.5f);
     float depth=act==LEAN?2.79f:act==PICK?2.86f+.15f*d():2.98f+.31f*d();
     join(depth,z,stature,1.1f*(d()-.5f),act);
   }
   if(d()<.56f)join(2.93f+.12f*d(),(d()-.5f)*.8f*a.length,.98f+.24f*d(),.5f*(d()-.5f),PICK);
   float back=fmaxf(3.75f,fminf(5.4f,fabsf(a.p.x)-streetEdge));
   for(int k=0;k<3;k++){
     constexpr Act idle[]={WAIT,EAT,SLATE,WAIT,GAZE,WAIT};
     join(mix(3.72f,back,d()),(d()-.5f)*1.05f*a.length,1.54f+.32f*d(),(d()-.5f)*2.9f,idle[d.choose(6)]);
   }
   V circle=a.p-X*(side*mix(3.9f,back,.3f+.6f*d()))+Z*((d()-.5f)*a.length);
   float turn=2*PI*d();
   size_t pair=people.size();
   for(int k=0;k<2;k++){
     V arm=v(sinf(turn+k*PI),0,cosf(turn+k*PI))*.41f;
     V q=circle+arm;
     join((a.p.x-q.x)*side,q.z-a.p.z,1.56f+.3f*d(),0,CHAT);
   }
   if(people.size()==pair+2)for(int k=0;k<2;k++){
     Actor& one=people[pair+k];const Actor& other=people[pair+1-k];
     one.partner=other.p-one.p+Y*((other.h-one.h)*.916f);
     one.yaw=atan2f(one.partner.x,one.partner.z)+.5f*(rnd(one.id)-.5f);
   }else if(people.size()==pair+1)people[pair].act=SLATE;
 }
 screening([&](Cam camera,float){for(Actor& a:people)a.size.include(camera,a.p,a.h);});
 Deck shoppers({{COAT,18.f},{ROBE,14.f},{SKIRT,21.f},{CLOAK,11.f},{JACKET,10.f},{ELDER,9.f},{WORKER,7.f},{BRUTE,5.f},{FORMAL,4.f},{CAPE,5.f}},5519);
 Deck sellers({{COAT,3.f},{ROBE,3.f},{SKIRT,5.f},{BRUTE,4.f},{JACKET,2.f},{ELDER,2.f}},733);
 int turn=0;
 for(Actor& a:people)a.look=a.role==VENDOR?sellerLook(a,sellers):shopperLook(a,shoppers,turn++);
 return people;
}
struct Resident : townsfolk::Performer {
 const Actor& actor;
 float t;
 Gesture action;
 static townsfolk::Cue cueFor(const Actor& a){
   float side=a.p.x<0?-1.f:1.f;
   V aim=a.partner;
   if(!a.inConversation()){
     float along=2.2f*(rnd(a.id+71)-.5f);
     aim=v(side*1.6f,(counterTop+.15f)-a.h*.92f,along);
     if(a.act==townsfolk::INDICATE&&rnd(a.id+72)<.4f)aim=v(side*2.4f,1.5f,along);
     if(a.act==townsfolk::LEAN)aim=v(side*1.9f,.1f,along);
     if(a.act==townsfolk::WAIT)aim=v(side*(rnd(a.id+73)-.4f),-.05f,along);
   }
   return {a.act,a.beat,a.period,aim,counterTop/a.h,(a.counterDistance-outerEdge)/a.h};
 }
 Resident(Mesh& dst,const Actor& a,float seconds)
  :townsfolk::Performer(dst,a.p,a.h,a.yaw,a.look,a.size.detail(),a.size.nearFace(),cueFor(a)),
   actor(a),t(seconds),action(exchange(a,seconds)){}
 void goods(float hue){
   V bottom=action.object;
   m.seed=hue;
   if(actor.task==SERVE){
     loft<16>(5,POTTERY,[&](int j,float,float s,float c){
       constexpr float r[]={.021f,.024f,.027f,.032f,.031f,.026f};
       constexpr float y[]={0,.005f,.031f,.064f,.067f,.061f};
       return bottom+v(s*r[j],y[j],c*r[j]);
     },false);
     section(bottom,bottom+Y*.005f,.021f,.024f,BRONZE,1,16);
     section(bottom+Y*.055f,bottom+Y*.059f,.031f,.032f,BRONZE,1,16);
   }else if(actor.task==POLISH){
     m.seed=.414f;
     loft<14>(3,KNIT,[&](int j,float a,float s,float c){
       float f=1+.096f*sinf(5*a)-.136f*j;
       return bottom+v(.057f*s*f,.004f*j,.036f*c*f);
     });
   }else{
     V centre=bottom+Y*.041f;
     bead<14>(centre,v(.04f,.041f,.04f),PRODUCE);
     section(centre+Y*.039f,centre+Y*.055f+X*.004f,.006f,.0027f,BOOT);
   }
 }
 V palm()const{
   if(actor.task==POLISH)return action.object+v(.004f,.024f,-.008f);
   return action.object+v(.008f,.034f,actor.task==SERVE?-.033f:-.042f);
 }
 void grasp(V wrist,float skin){
   m.seed=skin;
   V base=palm();
   section(wrist,base,.019f,.021f,SKIN,1.12f);
   bead<8>(base,v(.026f,.014f,.017f),SKIN);
   if(actor.task==POLISH){
     for(int j=0;j<4;j++){
       V a=base+X*((j-1.5f)*.011f);
       section(a,a+v(-.003f,-.007f,.036f),.006f,.0047f,SKIN);
     }
     section(base,base+v(-.035f,-.008f,.008f),.007f,.005f,SKIN);
   }else{
     float r=actor.task==SERVE?.028f:.038f;
     for(int j=0;j<4;j++){
       V a=base+v(.011f,.01f*(j-1.5f),0);
       V b=action.object+v(r+.004f,.032f+.01f*(j-1.5f),-.011f);
       section(a,b,.0067f,.0052f,SKIN);
       section(b,b+v(-.003f,-.0009f,.026f),.0053f,.0049f,SKIN);
     }
     V thumb=base+v(-.015f,.011f,0);
     section(thumb,action.object+v(-r,.047f,-.008f),.008f,.0062f,SKIN);
   }
 }
 void restOnCounter(size_t first){
   constexpr float nap=.0005f,kept=.3f,free=.45f;
   float side=actor.p.x<0?-1.f:1.f;
   for(size_t k=first;k<m.vertices.size();k++){
     V& q=m.vertices[k];
     float inside=outerEdge+nap-(actor.p.x-q.x)*side-actor.counterDistance,below=counterTop+nap-q.y;
     float shift=fmaxf(0,fminf(inside,below))*ease(free,kept,below);
     q=q+v(-side*shift,shift,0);
   }
 }
 void perform(){
   using namespace townsfolk;
   Pose p=upright(a,0,0,t,true);
   if(actor.role==CUSTOMER){
     size_t first=m.vertices.size();
     play(p,t);
     restOnCounter(first);
     return;
   }
   float prior=m.seed;
   p.chest.z+=.028f;p.neck.z+=.037f;
   float glance=action.present;
   p.pitch-=.29f;
   if(actor.inConversation()){
     V facing=inward(actor.partner);
     p.yaw=mix(p.yaw,atan2f(facing.x,facing.z)+.033f*sinf(1.6f*t+a.key),glance);
     p.pitch=mix(p.pitch,atan2f(facing.y,hypotf(facing.x,facing.z)),glance)-.103f*action.answer*(1-glance);
   }
   p.wrist[1]=palm()+v(.012f,.045f,-.045f);
   p.wrist[0]=v(-.089f-.062f*glance,(counterTop-root.y+.164f+.122f*glance)/height,.114f+.087f*glance);
   for(int s:{-1,1})p.pole[s>0]=v(.8f*s,-1,-.2f);
   gripping=true;
   dress(p,t);
   grasp(p.wrist[1],a.skin);
   goods(fraction(a.key*7));
   m.seed=prior;
 }
 static float fraction(float x){return x-floorf(x);}
};
inline void attendants(Mesh& m,float time){
 static const auto people=cast();
 for(const Actor& a:people)Resident{m,a,time}.perform();
}
}
