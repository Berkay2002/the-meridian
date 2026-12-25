#pragma once
#include "depths_shaft.h"
#include "depths_street.h"
#include "depths_people.h"
#include "depths_hanging.h"
#include "depths_craft.h"

namespace depths {
constexpr double opens=94,closes=126.5;
struct Life : Kit{
 float t,beat;
 Life(Mesh& mesh,double film):Kit{mesh,Dice{551207}},t(float(film)),beat(float(floor(film*24+.01)/24)){}
 float cycle(float period,float phase){return t/period+phase-floorf(beat/period+phase);}
 void fire(){
   V b=barrel();
   m.seed=.9f;
   for(int i=0;i<34;i++){
     float u=cycle(1.1f+1.7f*rnd(i+400),rnd(i+500)),a=6.28f*rnd(i+600);
     V p=b+v(.12f*cosf(a)+(.25f+.5f*u)*u*sinf(3*u+a),.15f+2.6f*u*(.5f+rnd(i+700)),.12f*sinf(a)+(.2f+.4f*u)*u*cosf(4*u+a));
     m.box(p,rgb(.013f*sat(4*(1-u))+.0005f),DEEP_FIRE);
   }
 }
 void drops(){
   m.seed=.5f;
   for(int i=0;i<150;i++){
     bool shaft=i<84;
     float x=(rnd(i+1000)-.5f)*(shaft?7.4f:9.4f),z=shaft?(rnd(i+1200)-.5f)*17:mix(back+4,-15.f,rnd(i+1300));
     float top=shaft?eaves-2-5*rnd(i+1400):ground+mix(6,17,rnd(i+1500));
     if(shaft&&fabsf(x)<1&&fabsf(z)<1.6f)x+=copysignf(1.6f,x);
     float h=top-ground,period=sqrtf(h/4.9f)+.9f+2.4f*rnd(i+1600);
     float age=cycle(period,rnd(i+1700))*period;
     float y=fmaxf(ground-.2f,top-4.9f*age*age);
     m.box(v(x,y,z),v(.007f,.05f+.012f*age,.007f),DEEP_WATER);
   }
 }
 void search(){
   Frame above=patrol();
   V o=mix(searchLamp(t),above.at(0,-2.85f,0),ease(118.2f,119.4f,t)),aim=unit(searchAim(t)-o);
   Frame f=facing(o,aim);
   m.seed=.4f;
   m.tube(f.at(0,0,-.42f),f.at(0,0,-.05f),.17f,.26f,DEEP_ARMOUR,22);
   m.tube(f.at(0,0,-.05f),f.at(0,0,.02f),.29f,.29f,DEEP_ARMOUR,22);
   for(int k=0;k<5;k++)m.tube(f.at(0,0,-.36f+.06f*k),f.at(0,0,-.34f+.06f*k),.21f+.018f*k,.21f+.018f*k,DEEP_IRON,20);
   m.seed=(SEARCH+.5f)/16;
   m.tube(f.at(0,0,.021f),f.at(0,0,.03f),.075f,.075f,DEEP_LAMP,22);
   m.seed=.4f;
   for(int s:{-1,1}){
     block(level(o,atan2f(aim.x,aim.z)),v(s*.33f,.13f,-.15f),v(.04f,.52f,.07f),DEEP_ARMOUR);
     m.tube(f.at(s*.27f,0,-.15f),f.at(s*.36f,0,-.15f),.045f,.045f,DEEP_IRON,10);
   }
   block(level(o,atan2f(aim.x,aim.z)),v(0,.4f,-.15f),v(.72f,.05f,.12f),DEEP_ARMOUR);
   m.tube(o+v(0,.42f,0),o+v(0,.62f,0),.1f,.07f,DEEP_IRON,12);
   V head=above.at(0,-2.1f,0);
   m.tube(o+v(0,.6f,0),head,.022f,.022f,DEEP_CABLE,8);
   for(int k=0;k<14;k++){
     auto p=[&](float u){float a=3*PI*2*u*2;return mix(o+v(.03f,.6f,0),head+X*.12f,u)+v(.06f*cosf(a),0,.06f*sinf(a));};
     m.tube(p(k/14.f),p((k+1)/14.f),.013f,.013f,DEEP_CABLE,6);
   }
 }
 Frame patrol()const{
   float pace=(patrolCraft(t+.1f).z-patrolCraft(t-.1f).z)*5;
   return level(patrolCraft(t),PI).tilted(X,-.012f*pace).tilted(Z,.03f*sinf(1.1f*t));
 }
 void swinging(){
   for(int i=0;i<5;i++){
     m.seed=.3f;
     V last=hangingCable(i,t,0);
     for(int k=1;k<=8;k++){
       V p=hangingCable(i,t,k/8.f);
       m.tube(last,p,.019f,.019f,DEEP_CABLE,6);
       last=p;
     }
     Salvage end{m,U(8123+i)};
     if(i<4){
       end.lathe(level(last-Y*.34f),{{0,0},{.05f,.01f},{.085f,.08f},{.085f,.24f},{.05f,.3f},{.03f,.34f},{0,.35f}},12,DEEP_IRON);
       V hook=last-Y*.34f;
       for(int k=0;k<9;k++){auto p=[&](int n){float a=n*.5f;return hook+v(.09f*sinf(a),-.03f-.11f*(1-cosf(a))*.9f,0);};m.tube(p(k),p(k+1),.02f-.0012f*k,.0188f-.0012f*k,DEEP_IRON,7);}
       for(int k=0;k<4;k++){float a=1.6f*k+i;V p=last+Y*.05f,q=p+v(.07f*cosf(a),.09f,.07f*sinf(a));m.tube(p,q,.005f,.004f,DEEP_CABLE,5);m.tube(q,q+v(.05f*cosf(a+1),-.08f,.05f*sinf(a+1)),.004f,.002f,DEEP_CABLE,5);}
       continue;
     }
     m.tube(last,last-Y*.1f,.05f,.07f,DEEP_IRON,12);
     m.tube(last-Y*.1f,last-Y*.24f,.07f,.31f,DEEP_SHEET,18);
     m.seed=(PENDANT+.5f)/16;
     m.tube(last-Y*.25f,last-Y*.43f,.045f,.085f,DEEP_LAMP,12);
     m.tube(last-Y*.43f,last-Y*.48f,.085f,.02f,DEEP_LAMP,12);
   }
 }
 void door(){
   V hinge=doorway()+v(-.17f,0,.53f);
   float a=1.72f*doorOpen(t);
   Frame f=level(hinge,0);
   f.x=v(-sinf(a),0,-cosf(a));f.z=cross(f.x,f.y);
   m.seed=.35f;
   Salvage leaf{m,8117};
   for(int k=0;k<7;k++){m.seed=1.2f+.5f*rnd(k+811);leaf.lump(f.moved(.08f+.15f*k,1.1f,.006f*(k&1)),v(.144f,2.17f-.03f*rnd(k+821),.045f),DEEP_TIMBER,.006f);}
   m.seed=.3f;
   for(float y:{.35f,1.1f,1.85f}){
     block(f,v(.53f,y,.036f),v(1,.13f,.024f),DEEP_IRON);block(f,v(.53f,y,-.036f),v(1,.13f,.024f),DEEP_IRON);
     for(int k=0;k<7;k++)for(int s:{-1,1})leaf.bolt(f.at(.08f+.15f*k,y,s*.048f),f.z*float(s),.017f,.014f);
     m.tube(f.at(0,y-.09f,.03f),f.at(0,y+.09f,.03f),.024f,.024f,DEEP_IRON,9);
   }
   for(int s:{-1,1}){m.tube(f.at(.95f,1.02f,s*.02f),f.at(.95f,1.02f,s*.1f),.016f,.016f,DEEP_IRON,8);m.tube(f.at(.95f,1.02f,s*.09f),f.at(.83f,1.f,s*.09f),.014f,.012f,DEEP_IRON,8);}
   block(f,v(.95f,1.0f,.03f),v(.09f,.24f,.02f),DEEP_PLATE);
 }
 void people(){
   {
     V p=v(2.35f,ground+.07f,-40.6f),to=barrel()-p;
     Soul{m,p,1.71f,atan2f(to.x,to.z),7,t}.build(hunched(t));
   }
   {
     float back=ease(stepBack,stepBack+.42f,t);
     float stride=PI*back;
     Pose a=standing(19,t);
     a.foot[0].z-=.12f*sinf(stride);a.foot[0].y+=.03f*sinf(stride);a.turn=mix(-.5f,.1f,back);
     V p=doorway()+v(-.12f-1.15f*back,.09f,.02f);
     Soul{m,p,1.76f,PI/2,19,t}.build(a);
   }
   {
     float down=ease(childDrops,childDrops+.24f,t);
     Pose a=standing(23,t);
     a.turn=.16f*sinf(.9f*t);
     for(int k:{0,1})a.hand[k]=mix(v((k?1:-1)*.12f,.92f,.33f),v((k?1:-1)*.08f,.6f,.12f),down);
     V p=slit()-Y*1.32f+v(-.46f,.24f-.8f*down,.66f);
     Soul{m,p,1.19f,2.42f,23,t}.build(a);
   }
   for(int k:{0,1}){
     Pose a=crouched(41+k,t);
     float look=ease(strike,strike+.3f,t);
     a.turn=mix(-.1f,k?-.7f:-.75f,look);a.nod=mix(-.35f,.2f,look*(1-ease(113.6f,113.9f,t)));
     Soul{m,k?v(-3.42f,ground+.07f,-15.72f):v(-2.68f,ground+.07f,-15.5f),k?1.28f:1.68f,k?2.85f:2.6f,U(41+k),t}.build(a);
   }
   {
     float dt=t-flees;
     V from=v(2.5f,ground+.07f,-18.3f),way=unit(v(-9.1f,0,2.7f));
     float span=fled(t),settle=ease(8.2f,8.8f,span);
     Pose run=running(span);
     Pose rest=standing(31,t);
     Pose a=blend(rest,run,ease(-.05f,.25f,dt)*(1-settle));
     a=blend(a,crouched(31,t),settle*.6f);
     Soul{m,from+way*span,flight.tall,atan2f(way.x,way.z),31,t}.build(a);
   }
   {
     float dt=t-farWalks,go=1.02f*fmaxf(0,dt)*ease(-.2f,.9f,dt);
     float span=fminf(go,5.6f),moving=ease(0,.5f,dt)*(1-ease(5.2f,5.6f,go));
     Pose a=standing(53,t);
     for(int k:{0,1}){
       a.foot[k]=mix(a.foot[k],tread(trudge,span,k),moving);
       a.hand[k].z-=.05f*moving*cosf(stepPhase(trudge,span,k));
     }
     float yaw=mix(PI,1.5f*PI-.1f,ease(-.5f,.35f,dt));
     Soul{m,v(-.55f-span,ground+.07f,-3.1f-.1f*span),trudge.tall,yaw,53,t}.build(a);
   }
   for(int k=0;k<folk::strangers;k++){
     const auto& at=folk::posts[k];
     Soul{m,v(at.x,ground+at.above,at.z),at.tall,PI-.2f+.4f*rnd(U(k)+5407),folk::stranger+U(k),t}.stranger(posted(k,t));
   }
   lookout(m);
   for(int id:{0,1})Warden(m,id,t).build();
 }
 void animal(){
   float along=scurry(t),step=1/24.f;
   float moving=sat(9*fabsf(scurry(t+step)-scurry(t-step)));
   V way=vermin(1)-vermin(0);
   float phase=along*len(way)*2*PI/.36f,bound=moving*sinf(phase),sniff=(1-moving)*(.006f*sinf(23*t)+.012f*sinf(2.3f*t));
   wardrobe::Form b{{m,vermin(along),1.4f,cosf(atan2f(way.x,way.z)),sinf(atan2f(way.x,way.z))}};
   m.seed=.1f;
   V rump=v(0,.056f+.01f*bound,-.05f),ribs=v(0,.052f-.007f*bound,.028f),head=v(0,.064f-.006f*bound+sniff,.1f);
   b.oval<14>(rump,X*.034f,Y*.039f,Z*.07f,DEEP_RAG,8);
   b.oval<14>(mix(rump,ribs,.55f),X*.031f,Y*.034f,Z*.074f,DEEP_RAG,8);
   b.oval<14>(ribs,X*.027f,Y*.029f,Z*.07f,DEEP_RAG,8);
   b.oval<10>(head,X*.019f,Y*.02f,Z*.036f,DEEP_RAG,6);
   b.section(head+v(0,-.004f,.022f),head+v(0,-.01f,.052f),.013f,.005f,DEEP_RAG);
   for(int s:{-1,1}){
     b.oval<8>(head+v(s*.016f,.018f,-.012f),X*.009f,Y*.012f,Z*.004f,DEEP_FLESH,4);
     for(int hind:{0,1}){
       float q=phase+hind*2.2f+s*.35f;
       V hip=(hind?rump+v(0,-.012f,0):ribs+v(0,-.012f,.03f))+X*(s*.02f);
       V paw=v(s*.024f,.006f+.022f*moving*sat(cosf(q)),hip.z+.012f+.052f*moving*sinf(q));
       b.section(hip,paw,.013f,.006f,DEEP_RAG);
     }
   }
   V last=rump+v(0,-.006f,-.052f);
   for(int k=1;k<=9;k++){
     V p=v(.012f*sqrtf(float(k))*sinf(.75f*k-.5f*phase-1.7f*t),fmaxf(.006f,rump.y-.006f-.007f*k+.02f*moving*k/9.f),rump.z-.052f-.024f*k);
     b.section(last,p,.0062f-.0005f*(k-1),.0062f-.0005f*k,DEEP_FLESH);
     last=p;
   }
 }
 void looseSheet(){
   m.seed=.17f;
   Frame f=facing(v(-2.5f,ground+.08f,-41.f),v(1,0,-.3f)).tilted(X,rattle(t)-.43f);
   Salvage{m,8111}.corrugated(f.moved(0,1.2f,0),1.12f,2.4f,11,3.7f);
 }
 void build(){
   fire();drops();search();Hunter{m,patrol(),t}.build();swinging();door();people();animal();looseSheet();
 }
};
inline void build(Mesh& m){
 float saved=m.seed;
 pierce(m);
 Well{m}.build();
 Quarter{m}.build();
 m.seed=saved;
}
inline void scene(Mesh& m,double film){
 if(film<opens||film>=closes)return;
 float saved=m.seed;
 Life{m,film}.build();
 hanging(m,film);
 m.seed=saved;
}
}
