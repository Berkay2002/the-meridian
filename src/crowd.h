#pragma once
#include "street_life.h"
#include <array>

struct MarketCrowd {
 static constexpr int count=216, hz=12, steps=36*hz;
 struct Agent {V p,velocity;float walk;};
 using State=std::array<Agent,count>;
 static constexpr float kerbX=depths::railX+depths::elbow,kerbZ=depths::railZ+depths::elbow;
 static float aroundOpening(float x,float z,float choice){
   if(fabsf(x)>kerbX+.2f)return x;
   return mix(x,copysignf(kerbX+.2f+1.3f*choice,x),ease(kerbZ+11,kerbZ+1.5f,fabsf(z)));
 }
 static V clearOfRail(V p){
   if(fabsf(p.x)>=kerbX||fabsf(p.z)>=kerbZ)return p;
   if(kerbX-fabsf(p.x)<kerbZ-fabsf(p.z))p.x=copysignf(kerbX,p.x);
   else p.z=copysignf(kerbZ,p.z);
   return p;
 }
 std::vector<State> samples;
 struct Walker{
   townsfolk::Look look;
   int partner=-1;
   float child=0;
   townsfolk::Look kid;
 };
 std::array<traders::Framing,count> framing{};
 std::array<Walker,count> cast{};
 streetlife::Company company;
 MarketCrowd():samples(steps+1){
   Dice d{991812};
   std::array<float,count> speed{},goal{};
   for(int i=0;i<count;i++){
     bool pair=i>0&&i%3==1&&d()<.71f;
     float dir=d()<.51f?-1.f:1.f;
     speed[i]=dir*(.64f+.89f*d());
     V q=v(d()*10.7f-5.35f,0,-184+d()*253);
     if(pair){
       speed[i]=speed[i-1];
       q=samples[0][i-1].p+v(q.x>0?-.94f:.94f,0,d()-.5f);
     }
     goal[i]=q.x;
     if(fabsf(q.z)<kerbZ)q.x=aroundOpening(q.x,q.z,rnd(i*19));
     samples[0][i]={q,Z*speed[i],d()*6};
   }
   constexpr float dt=1.f/hz;
   for(int k=1;k<=steps;k++){
     auto& last=samples[k-1];auto& next=samples[k];
     for(int i=0;i<count;i++){
       Agent a=last[i];
       float drift=.51f*sinf(k*.031f+int(i/3)*3.78f);
       V target=v((aroundOpening(goal[i]+drift,a.p.z,rnd(i*19))-a.p.x)*.46f,0,speed[i]);
       V force=(target-a.velocity)*2.1f;
       for(int j=0;j<count;j++){
         if(i==j)continue;
         V gap=a.p-last[j].p;
         if(fabsf(gap.z)>3.4f||fabsf(gap.x)>2)continue;
         V closing=a.velocity-last[j].velocity;
         float look=.82f*sat(-dot(gap,closing)/(.01f+dot(closing,closing)));
         V future=gap+closing*look;
         float nearDist=len(future);
         if(nearDist<.97f){
           float bias=fabsf(future.x)<.035f?(j>i?1.f:-1.f):copysignf(1.f,future.x);
           force=force+X*(bias*2.7f*(.97f-nearDist));
         }
         float r=len(gap);
         if(r<.89f)force=force+unit(gap)*((.89f-r)*9);
       }
       a.velocity=a.velocity+force*dt;
       a.p=a.p+a.velocity*dt;
       a.p.x=fminf(5.72f,fmaxf(-5.72f,a.p.x));
       a.walk+=len(a.velocity)*dt;
       next[i]=a;
     }
     for(int iter=0;iter<3;iter++)for(int i=0;i<count;i++)for(int j=0;j<i;j++){
       V gap=next[i].p-next[j].p;
       if(dot(gap,gap)>=.54f*.54f)continue;
       V shift=unit(gap)*(.5f*(.54f-len(gap)));
       next[i].p=next[i].p+shift;
       next[j].p=next[j].p-shift;
     }
     for(auto& a:next)a.p=clearOfRail(a.p);
   }
   traders::screening([&](Cam camera,float t){
     for(int i=0;i<count;i++)framing[i].include(camera,pose(i,t).p,stature(i));
   });
   for(const auto& a:traders::cast())company.taken.push_back(a.p);
   company.gather([&](V p,float room,streetlife::Visit seen){return passes(p,room,seen);});
   dressWalkers();
 }
 static constexpr int busyFrom=(84-74)*hz,busyTo=(99-74)*hz;
 Agent pose(int i,float t)const{
   float at=sat((t-74)/36)*steps;
   int k=std::min(int(at),steps-1);
   const Agent& a=samples[k][i];const Agent& b=samples[k+1][i];
   return {mix(a.p,b.p,at-k),mix(a.velocity,b.velocity,at-k),mix(a.walk,b.walk,at-k)};
 }
 bool passes(V p,float room,streetlife::Visit seen)const{
   int first=std::max(0,int((seen.from-74.4f)*hz)),last=std::min(steps,int((seen.to-73.6f)*hz));
   for(int k=first;k<=last;k++)for(const Agent& a:samples[k])if(len(a.p-p)<room)return false;
   return true;
 }
 struct Room{float ahead=9,behind=9,left=9,right=9,around=9;};
 Room roomFor(int i)const{
   Room r;
   for(int k=busyFrom;k<=busyTo;k+=2){
     const Agent& a=samples[k][i];
     V f=unit(a.velocity),side=v(f.z,0,-f.x);
     auto meet=[&](V q){
       V d=q-a.p;
       float along=dot(d,f),across=dot(d,side);
       if(fabsf(along)>3||fabsf(across)>3)return;
       r.around=fminf(r.around,len(d));
       if(fabsf(across)<.56f)(along>0?r.ahead:r.behind)=fminf(along>0?r.ahead:r.behind,fabsf(along));
       V hand=side*childAside+f*childAhead;
       r.right=fminf(r.right,len(d-hand));
       r.left=fminf(r.left,len(d-f*childAhead+side*childAside));
     };
     for(int j=0;j<count;j++)if(j!=i)meet(samples[k][j].p);
     for(const auto& b:company.people)meet(b.p);
   }
   return r;
 }
 static constexpr float childAside=.44f,childAhead=.05f;
 float meanSpeed(int i)const{return (samples[busyTo][i].walk-samples[busyFrom][i].walk)*hz/(busyTo-busyFrom);}
 float sharpestTurn(int i)const{
   float sharpest=0;
   for(int k=busyFrom;k<busyTo;k++){
     V now=unit(samples[k][i].velocity),then=unit(samples[k+1][i].velocity);
     sharpest=fmaxf(sharpest,acosf(fminf(1.f,fmaxf(-1.f,dot(now,then)))));
   }
   return sharpest;
 }
 void dressWalkers(){
   using namespace townsfolk;
   std::array<int,count> order;
   for(int i=0;i<count;i++)order[i]=i;
   std::sort(order.begin(),order.end(),[&](int a,int b){return samples[busyFrom][a].p.z<samples[busyFrom][b].p.z;});
   std::array<Room,count> room;
   std::array<bool,count> sudden;
   for(int i=0;i<count;i++){room[i]=roomFor(i);sudden[i]=sharpestTurn(i)>.35f;}
   std::array<bool,count> dressed{};
   auto wear=[&](int i,Outline kind,Load load){
     Look& a=cast[i].look;
     a=lookOf(kind,U(i+1));
     if(load!=EMPTY)a.load=load;
     dressed[i]=true;
   };
   auto scout=[&](Outline kind,Load load,int wanted,float apart,auto fits){
     std::vector<float> spots;
     for(int step=0;step<count&&int(spots.size())<wanted;step++){
       int i=order[(step*89+int(kind)*37+int(load)*53)%count];
       float z=samples[(busyFrom+busyTo)/2][i].p.z;
       if(dressed[i]||sudden[i]||framing[i].pixels<74||!fits(i))continue;
       bool lonely=true;
       for(float q:spots)lonely=lonely&&fabsf(q-z)>apart;
       if(!lonely)continue;
       spots.push_back(z);
       wear(i,kind,load);
     }
   };
   auto steady=[&](int i){return meanSpeed(i)>.72f;};
   scout(WORKER,TRUCK,3,20,[&](int i){return steady(i)&&room[i].ahead>1.18f;});
   scout(CAPE,YOKE,2,30,[&](int i){return room[i].ahead>1.12f&&room[i].behind>1.12f;});
   scout(BRUTE,YOKE,1,30,[&](int i){return room[i].ahead>1.12f&&room[i].behind>1.12f;});
   scout(SHELLBACK,EMPTY,2,34,[&](int i){return room[i].around>.66f&&stature(i)>1.68f;});
   scout(QUILL,EMPTY,3,22,[&](int i){return stature(i)>1.74f;});
   scout(COURIER,EMPTY,3,24,[&](int i){return room[i].around>.6f&&stature(i)<1.78f;});
   scout(COAT,RIDER,2,34,[&](int i){return stature(i)>1.7f;});
   scout(JACKET,RIDER,1,34,[&](int i){return stature(i)>1.7f;});
   scout(WORKER,ROLL,2,26,[&](int i){return room[i].ahead>.86f&&room[i].behind>.86f;});
   scout(BRUTE,BOX,2,26,[&](int i){return stature(i)>1.6f;});
   scout(WORKER,BOX,3,18,[&](int){return true;});
   scout(CLOAK,FRAME,2,28,[&](int i){return room[i].behind>.62f;});
   scout(CAPE,FRAME,2,28,[&](int i){return room[i].behind>.62f;});
   scout(SKIRT,HEADLOAD,5,13,[&](int){return true;});
   auto covered=[&](int i){return room[i].around>.56f&&stature(i)>1.58f;};
   scout(COAT,UMBRELLA,5,12,covered);
   scout(ROBE,UMBRELLA,3,19,covered);
   scout(SKIRT,UMBRELLA,4,15,covered);
   scout(FORMAL,UMBRELLA,2,30,covered);
   scout(ELDER,STICK,6,9,[&](int i){return meanSpeed(i)<1.05f&&stature(i)<1.76f;});
   std::vector<float> families;
   for(int i:order){
     Look& a=cast[i].look;
     constexpr Outline parents[]={SKIRT,COAT,ROBE,JACKET};
     bool parent=!dressed[i]||std::count(parents,parents+4,a.outline);
     float side=room[i].right>room[i].left?1.f:-1.f,free=fmaxf(room[i].right,room[i].left);
     if(!parent||sudden[i]||free<.44f||framing[i].pixels<48||meanSpeed(i)>1.42f||fabsf(samples[busyFrom][i].p.x)>5.2f)continue;
     if(a.load==HEADLOAD||a.load==RIDER||(a.load==UMBRELLA&&side>0))continue;
     float z=samples[(busyFrom+busyTo)/2][i].p.z;
     bool lonely=families.size()<12;
     for(float q:families)lonely=lonely&&fabsf(q-z)>4.5f;
     if(!lonely)continue;
     if(!dressed[i])wear(i,parents[families.size()%4],families.size()%3==1?TOTE:EMPTY);
     families.push_back(z);
     if(a.load!=UMBRELLA&&(a.load!=TOTE||side>0))a.load=EMPTY;
     cast[i].child=side;
     cast[i].kid=lookOf(CHILD,U(i+1201));
     if(families.size()%3==0){cast[i].kid.load=side<0?LANTERN:EMPTY;}
   }
   Deck deck({{COAT,20.f},{ROBE,13.f},{SKIRT,20.f},{CLOAK,15.f},{JACKET,12.f},{WORKER,7.f},{FORMAL,5.f},{BRUTE,4.f},{CAPE,5.f}},3301);
   constexpr Load bags[]={TOTE,PACK,BASKET,TOTE,SACK,LANTERN,PACK};
   int lit=0,lead=0;
   for(int i:order){
     Dice d{U(i*71+13)};
     if(!dressed[i]){
       Outline kind=deck.deal();
       wear(i,kind,d()<.52f?bags[d.choose(7)]:EMPTY);
       if((kind==CAPE||kind==CLOAK)&&(cast[i].look.load==PACK||cast[i].look.load==SACK||cast[i].look.load==BASKET))cast[i].look.load=EMPTY;
     }
     Look& a=cast[i].look;
     if(a.load==RIDER)a.cover=BARE;
     if(a.load==UMBRELLA){
       a.lit=lit++%5<3;
       a.accent=vividDye(a.lit?(lit%3==0?2:lit%2):lit*3+1);
     }else if(a.person()&&framing[i].pixels>60&&lead++%11==3)brighten(a,lead/11*3+2);
     if(i%3==1&&len(samples[busyFrom][i].p-samples[busyFrom][i-1].p)<1.5f&&len(samples[busyTo][i].p-samples[busyTo][i-1].p)<1.6f){
       cast[i].partner=i-1;cast[i-1].partner=i;
     }
   }
 }
 static float childHeight(int i){return 1.0f+.2f*rnd(i*17+5);}
 static float stature(int i){return 1.53f+.39f*rnd(i*13);}
 static float stride(float walk,float height){return walk*wardrobe::phaseScale/height;}
 template<class F> void contacts(F emitContact)const{
   for(int k=0;k<steps;k++)for(int i=0;i<count;i++){
     auto& a=samples[k][i];auto& b=samples[k+1][i];
     float h=stature(i),pa=stride(a.walk,h),pb=stride(b.walk,h);
     for(int s:{-1,1}){
       float ca=wardrobe::cycleAt(pa,s),cb=wardrobe::cycleAt(pb,s);
       float hit=floorf(ca-.5f)+1.5f;
       if(cb<hit||cb<=ca)continue;
       float u=sat((hit-ca)/(cb-ca));
       V motion=mix(a.velocity,b.velocity,u);
       float speed=len(motion),weight=ease(.03f,.59f,speed);
       if(weight<=0)continue;
       V f=unit(motion),r=v(f.z,0,-f.x);
       V foot=wardrobe::ankleAt(mix(pa,pb,u),s,weight);
       V p=mix(a.p,b.p,u)+(r*foot.x+f*(foot.z-.039f))*h;
       emitContact(74.+(double(k)+u)/hz,i,s,p,speed,h);
     }
   }
 }
 static float handHeight(int i){return .795f*childHeight(i);}
 void walker(Mesh& m,int i,float t)const{
   using namespace townsfolk;
   Agent now=pose(i,t);
   const Walker& who=cast[i];
   float height=stature(i),phase=stride(now.walk,height);
   float activity=ease(.03f,.59f,len(now.velocity)),yaw=atan2f(now.velocity.x,now.velocity.z);
   Pose p=upright(who.look,phase,activity,t,false);
   Performer figure(m,now.p,height,yaw,who.look,framing[i].detail(),framing[i].nearFace()&&who.look.person(),{});
   if(who.partner>=0){
     V aim=pose(who.partner,t).p-now.p+Y*(.92f*(stature(who.partner)-height));
     float warmth=.5f+.5f*sinf(.9f*t+PI*(i%2)+(i/3)*1.7f);
     figure.cue.aim=aim;
     figure.regard(p,.2f+.72f*warmth);
     if(who.look.load==EMPTY&&who.child<=0){
       V right=shoulderOf(who.look,p,1);
       p.wrist[1]=mix(p.wrist[1],right+v(.02f,-.13f+.03f*sinf(4*t+i),.19f),.85f*ease(.55f,.95f,warmth));
     }
   }else if(i%11==4)p.pitch+=.42f*ease(-.2f,.5f,sinf(.55f*t+i));
   if(who.child!=0){
     int s=who.child>0;
     p.wrist[s]=v(who.child*.225f,handHeight(i),.03f)/height;
     p.pole[s]=v(who.child*.6f,-.4f,-1);
   }
   figure.play(p,t);
   if(who.child==0)return;
   float tall=childHeight(i);
   V f=v(sinf(yaw),0,cosf(yaw)),r=v(f.z,0,-f.x);
   Pose q=upright(who.kid,stride(now.walk,tall)+1.7f,activity,t,false);
   int inner=who.child<0;
   q.wrist[inner]=v(who.child*(.225f-childAside),handHeight(i),.03f-childAhead)/tall;
   q.pole[inner]=v(-who.child*.5f,-.6f,-.6f);
   q.pitch+=.16f*sinf(.8f*t+i);
   Performer{m,now.p+r*(who.child*childAside)+f*childAhead,tall,yaw,who.kid,framing[i].detail(),false,{}}.play(q,t);
 }
 void emit(Mesh& m,float t)const{
   for(int i=0;i<count;i++)walker(m,i,t);
   for(const auto& a:company.people)a.emit(m,t);
 }
};
