#pragma once
#include "cavern_layout.h"
#include "typeface.h"

namespace cavern {
constexpr float lifeOpens=98,lifeCloses=123;
enum Trace{TAIL,CABIN,FLARE,SICK,POOL,BOARD,SHOP,CRACK,ROOM,HULL,TRACES};
FN float traced(int kind,float key){return (kind+.02f+.96f*sat(key))/TRACES;}
FN int traceKind(float seed){return int(seed*TRACES);}
FN float traceKey(float seed){float a=seed*TRACES;return sat((a-floorf(a)-.02f)/.96f);}

enum Look{UPRIGHT,ROW,UPRIGHT_PANEL,ROW_PANEL,EMBLEM};
struct Hoarding{float x,y,z,yaw,wide,high;int tint,look;script::Word word;};
constexpr int shining=42,gantries=14,hoardings=shining+gantries;
TABLE Hoarding boards[shining]={
 {-333.9f,-469.9f,88.6f,-2.79f,9,46,CYAN,UPRIGHT,script::spell(2,17,11,9,14)},
 {-272.9f,-456.6f,243.9f,-2.94f,17,9,SODIUM,ROW_PANEL,script::spell(11,8)},
 {320.1f,-474.6f,310.1f,2.64f,8,33,ACID,UPRIGHT,script::spell(16,4,8,22)},
 {347.3f,-506.1f,497.9f,2.84f,21,12,ROSE,ROW_PANEL,script::spell(20,2)},
 {-435.1f,-476.8f,475.8f,-2.74f,8,40,ROSE,UPRIGHT,script::spell(13,5,18,3,21)},
 {-58,-470.1f,746.5f,PI,13,8,BLOOD,ROW,script::spell(7,16)},
 {-344.9f,-533,629.5f,-2.84f,16,10,CYAN,ROW_PANEL,script::spell(19,4)},
 {26.7f,-523.2f,636.6f,3.04f,8,52,ROSE,UPRIGHT,script::spell(5,12,3,18,9,1)},
 {-584.5f,-444.2f,621.7f,-2.64f,24,13,SODIUM,ROW,script::spell(12,20)},
 {-728.6f,-467.2f,1018.9f,-2.74f,30,15,BLOOD,ROW_PANEL,script::spell(8,1,20)},
 {-530.9f,-449.2f,1228.2f,-2.94f,12,60,ROSE,UPRIGHT,script::spell(15,3,9,22,12)},
 {671.9f,-493.6f,1009.6f,2.64f,14,64,CYAN,UPRIGHT,script::spell(1,14,7,18)},
 {1.8f,-352,180.5f,3.26f,11,58,ROSE,UPRIGHT,script::spell(6,19,10,23,2)},
 {116.0f,-300,168.5f,2.62f,9,46,CYAN,UPRIGHT,script::spell(14,2,21,7)},
 {-150,-436,297,3.3f,64,8,CYAN,ROW,script::spell(8,15,4,11,19,2,6,23)},
 {-322,-436,344,3.4f,46,8,SODIUM,ROW,script::spell(17,1,12,22,9,5)},
 {-241.6f,-262,188.0f,3.2f,10,52,SODIUM,UPRIGHT,script::spell(10,16,3,20,7)},
 {-326,-212,224,3.3f,9,44,ROSE,UPRIGHT_PANEL,script::spell(4,19,13,6)},
 {-430,-214,198,3.f,12,50,ACID,UPRIGHT,script::spell(22,8,1,15)},
 {-532.0f,-392,345.9f,2.9f,14,72,CYAN,UPRIGHT,script::spell(2,17,11,9,14,6)},
 {-588,-318,366,2.7f,20,20,ROSE,EMBLEM,script::spell(7)},
 {462,-330,532,3.6f,15,76,ROSE,UPRIGHT,script::spell(13,5,18,3,21)},
 {414,-428,556,3.9f,24,24,ACID,EMBLEM,script::spell(3)},
 {482,-342,206,3.8f,13,60,SODIUM,UPRIGHT_PANEL,script::spell(9,12,20,1)},
 {-352,-372,706,3.2f,16,80,SODIUM,UPRIGHT,script::spell(6,23,10,4,16)},
 {-308,-478,722,3.4f,30,14,ROSE,ROW_PANEL,script::spell(11,8,19)},
 {-640,-420,782,3.f,22,96,ROSE,UPRIGHT,script::spell(15,3,9,22,12)},
 {48,-404,1146,3.2f,28,120,CYAN,UPRIGHT,script::spell(1,14,7,18,5)},
 {-12,-486,1172,3.6f,56,26,ACID,ROW_PANEL,script::spell(20,2,13)},
 {178.3f,-512,68.f,-2.31f,8,40,ROSE,UPRIGHT,script::spell(3,12,8,24)},
 {124,-430,176,2.2f,15,7,BLOOD,ROW,script::spell(5,18)},
 {118.0f,-372,175.0f,2.22f,14,14,SODIUM,EMBLEM,script::spell(5)},
 {325.2f,-385.6f,313.4f,2.64f,14,8,BLOOD,ROW_PANEL,script::spell(6,21)},
 {339.5f,-372.2f,496.0f,2.84f,9,44,SODIUM,UPRIGHT,script::spell(4,17,9,13)},
 {-434.9f,-400.6f,476.2f,-2.74f,16,9,CYAN,ROW_PANEL,script::spell(23,3)},
 {-579.9f,-355.2f,619.8f,-2.64f,12,54,ROSE,UPRIGHT_PANEL,script::spell(18,2,11,7)},
 {202.4f,-425.8f,978.6f,2.94f,22,44,BLOOD,UPRIGHT_PANEL,script::spell(10,24,5)},
 {580.8f,-415.4f,713.3f,2.54f,13,60,ROSE,UPRIGHT,script::spell(9,1,15,20,6)},
 {-61.0f,-427.6f,747.0f,3.14f,9,30,SODIUM,UPRIGHT,script::spell(12,8,22)},
 {29.7f,-421.0f,637.4f,3.04f,14,8,ACID,ROW_PANEL,script::spell(2,16)},
 {-341.0f,-458.1f,628.8f,-2.84f,8,34,CYAN,UPRIGHT,script::spell(19,5,14,3)},
 {-322.7f,-372.7f,85.0f,-2.79f,8,40,SODIUM,UPRIGHT,script::spell(13,21,4,10)}};
ONCE Hoarding boardAt(int i){
 if(i<shining)return boards[i];
 constexpr int over[gantries]={0,0,0,2,2,6,15,9,10,1,3,4,8,5};
 constexpr float share[gantries]={.3f,.56f,.86f,.2f,.62f,.16f,.24f,.4f,.3f,.35f,.3f,.24f,.2f,.3f};
 constexpr int tint[gantries]={ROSE,CYAN,SODIUM,BLOOD,ROSE,CYAN,SODIUM,ACID,ROSE,CYAN,BLOOD,ROSE,SODIUM,BLOOD};
 int k=i-shining;
 Lane l=laneAt(over[k]);
 V c=mix(l.a,l.b,share[k]),run=unit(l.b-l.a);
 if(run.x*(c.x+45)+run.z*(c.z+140)>0)run=run*-1.f;
 return {c.x,floorAt(c.x,c.z)+36,c.z,atan2f(run.x,run.z),2*fminf(l.half,17)-1.5f,l.half>10?7.5f:4.6f,tint[k],k%3==1?ROW_PANEL:ROW,
  l.half>10?script::spell(1+k,9+k,3+2*(k%8),20-k,2+k):script::spell(4+k,22-k)};
}
FN V boardOut(const Hoarding& b){return v(sinf(b.yaw),0,cosf(b.yaw));}
FN V boardAlong(const Hoarding& b){return v(-cosf(b.yaw),0,sinf(b.yaw));}
enum State{SCRAPS,DEAD,FAILING};
TABLE signed char boardStates[hoardings]={
 DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,SCRAPS,DEAD,
 SCRAPS,DEAD,FAILING,SCRAPS,SCRAPS,DEAD,DEAD,SCRAPS,DEAD,DEAD,SCRAPS,DEAD,DEAD,DEAD,
 SCRAPS,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,DEAD,SCRAPS,DEAD,DEAD,
 DEAD,DEAD,SCRAPS,FAILING,DEAD,DEAD,DEAD,SCRAPS,DEAD,DEAD,DEAD,DEAD,SCRAPS,DEAD};
FN float flagging(float film,float own){return .12f+.88f*ease(-.75f,.1f,sinf(1.3f*film+41*own)+.6f*sinf(2.9f*film+17*own));}
FN float boardLevel(int i,float film){
 int state=boardStates[i];
 float own=rnd(U(i)*331u+9);
 return (.6f+.4f*own)*(state==DEAD?.02f:state==SCRAPS?.8f:flagging(film,own));
}
constexpr float flareLost=.72f,sickLost=.84f,cabinLost=.62f,shopLost=.7f;
FN V smoulder(float k){return mix(v(.72f,.035f,.02f),v(1.f,.25f,.045f),k);}
FN V sickly(){return v(.34f,.56f,.13f);}
FN float worn(float key,float lost){float left=(key-lost)/(1-lost);return left<0?.02f:.06f+1.9f*left*left;}

struct Plume{float x,y,z,high,wide,lean;int tint;float level;};
constexpr int plumes=13;
TABLE Plume steam[plumes]={
 {-28,-470,176,96,7,.22f,BLOOD,.05f},{104,-505,150,120,8,.16f,BLOOD,.04f},{-196,-520,336,150,13,.3f,BLOOD,.05f},
 {-318,-560,410,170,16,.24f,ROSE,.05f},{-20,-560,520,190,18,.2f,ROSE,.045f},{330,-600,400,180,19,.3f,SODIUM,.06f},
 {-420,-600,560,190,20,.18f,ROSE,.06f},{-86,-610,96,70,5,.24f,BLOOD,.05f},{84,-612,60,60,5,-.2f,BLOOD,.035f},
 {-560,-420,340,130,12,.2f,SODIUM,.045f},{4.3f,-639.4f,-23.5f,6.5f,.34f,-.1f,BLOOD,.1f},{-7.9f,-639.6f,-.2f,8,.42f,.12f,BLOOD,.09f},
 {5.6f,-639.2f,12.5f,11,.6f,-.14f,SODIUM,.08f}};
}
