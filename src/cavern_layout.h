#pragma once
#include "shared.h"
#include "compact.h"

namespace cavern {
constexpr float bed=-640,lid=-93,shore=2600;
constexpr float patchX=27,patchLow=-78,patchHigh=57,patchY=-80,liningY=-80.6f,foundations=-90.5f;
FN bool surface(U m){return m>=CAVERN_WALL&&m<=CAVERN_LIFE;}
FN bool lit(U m){return m==CAVERN_LAMP||m==CAVERN_LIFE;}

enum Skin{STEEL,STONE,ROCK,HOLLOW,SKINS};
enum Fitting{WARNING,BULB,TUBE,SKY,FURNACE,HEADLAMP,PILOT,FROST,FITTINGS};
FN float fitting(int kind){return (kind+.5f)/FITTINGS;}

struct Pier{float x,z,r;int kind;};
constexpr int piers=13;
constexpr float greatX=62,greatZ=218,greatR=55,roadPitch=118,roadStart=-.81f;
FN Pier pier(int i){
 switch(i){
 case 0:return {greatX,greatZ,greatR,0};
 case 1:return {-215,-215,42,1};
 case 2:return {-350,760,46,3};
 case 3:return {-560,400,58,2};
 case 4:return {470,600,64,1};
 case 5:return {50,1230,80,2};
 case 6:return {-640,860,72,1};
 case 7:return {520,250,52,1};
 case 8:return {1000,960,74,2};
 case 9:return {-840,130,62,1};
 case 10:return {330,-330,58,1};
 case 11:return {-360,-420,64,2};
 default:return {960,420,68,1};
 }
}

constexpr float furnaceR=67,furnaceY=bed+11;
constexpr int belts=4,beltFloods=20,beacons=7,hoops=3,hoopFloods=9;
FN float beltLow(int i){return bed+(i==0?140.f:i==1?222.f:i==2?302.f:400.f);}
FN float beltHigh(int i){return bed+(i==0?166.f:i==1?242.f:i==2?328.f:430.f);}
struct Hoop{float y,r;};
struct Beacon{float x,z;Hoop hoop[hoops];};
TABLE Beacon beacon[beacons]={
 {-322,122,{{-322,40},{-408,40},{-540,42}}},{-268,268,{{-396,27},{-490,28},{-560,29}}},{306,336,{{-352,33},{-410,34},{-540,35}}},
 {-242,214,{{-156,35},{-226,30},{-298,24}}},{-176,222,{{-140,30},{0,0},{0,0}}},{-326,252,{{-172,36},{-246,34},{0,0}}},{236,268,{{-136,32},{-180,25},{0,0}}}};
FN float floodLevel(int ring,int index){float key=rnd(U(ring)*7919u+U(index)*104729u+17);return key<.24f?0:.3f+key;}
FN bool floodWarm(int ring,int index){return rnd(U(ring)*7919u+U(index)*104729u+18)<.24f;}

constexpr float skylightR=224,skylightLip=-142,skylightTop=lid,skyR=206;
FN V skylight(){return v(-170,skylightTop,520);}
FN V skyHue(){return v(.62f,.78f,.8f);}

struct Stack{float along,back,high,r,taper,lost;int bands;bool ladder;};
constexpr float factoryX=-50,factoryZ=206,factoryCos=-.9388254f,factorySin=.3443935f,flueDepth=4;
constexpr Stack wideStack{-27.5f,-13.2f,90,3.3f,.62f,0,3,false},
 tornStack{-17.6f,-10.8f,66,3,.74f,15,5,false},lowStack{-11.2f,-17.6f,43,1.6f,.9f,0,3,false},
 bandedStack{-4.2f,-14.2f,79,2.5f,.7f,0,9,true};
FN constexpr float mouthX(const Stack& s){return factoryX+s.along*factoryCos+s.back*factorySin;}
FN constexpr float mouthZ(const Stack& s){return factoryZ-s.along*factorySin+s.back*factoryCos;}
FN constexpr float mouthY(const Stack& s){return bed+s.high-flueDepth;}
FN constexpr float mouthR(const Stack& s){return s.r*s.taper;}

constexpr float ventZ=10,ventR=160;
FN float ventGap(float x,float z){return sqrtf(x*x+(z-ventZ)*(z-ventZ))-ventR;}
enum Pool{CRADLE,FAN,TROLLEY,WINCH,POOLS};
FN V cradle(){return v(-8,-146,198);}
FN V trolley(){return v(-92,-148,236);}
FN V winch(){return v(-222,-146,170);}
struct Glow{V p,hue;float size,fade;};
FN Glow glow(int i){
 if(i==FAN)return {v(0,-146,ventZ),v(1.f,.12f,.03f)*3600.f,60,.009f};
 if(i==TROLLEY||i==WINCH)return {i==TROLLEY?trolley():winch(),v(1.f,.1f,.025f)*900.f,26,.0085f};
 return {cradle()+v(0,7,0),v(1.f,.1f,.025f)*800.f,14,.0085f};
}
constexpr float powerReturns=104.35f,powerFails=105.02f;
FN float wokenShare(V p){
 float x=p.x-greatX,z=p.z-greatZ,out=sqrtf(x*x+z*z);
 return ease(greatR+30,greatR+18,out)*ease(bed+176,bed+192,p.y)*ease(bed+398,bed+372,p.y);
}
FN float current(float film,float key){
 float on=powerReturns+.42f*key*key,off=key<.56f?powerFails+.9f*fabsf(key-.21f):1e6f;
 float stutter=film<on+.34f?.2f+.8f*float(rnd(U(int(film*24))*733u+U(int(key*61)))>.42f):1;
 return ease(on,on+.05f,film)*(1-ease(off,off+.07f,film))*stutter;
}

constexpr int crafts=5;
struct Craft{V p,ahead,aim;float level;};
FN V craftAt(int i,float film){
 float t=film-104;
 switch(i){
 case 0:return v(-236+13.f*t,-392-1.7f*t,418+5.f*t);
 case 1:return v(262-15.f*t,-348+.8f*t,414-3.f*t);
 case 2:return v(-498+17.f*t,-455,580+1.f*t);
 case 3:return v(250+1.2f*t,-498+1.1f*t,372+8.f*t);
 default:return v(30-9.f*t,-311,620-3.f*t);
 }
}
FN Craft craft(int i,float film){
 V p=craftAt(i,film),ahead=unit(craftAt(i,film+.5f)-craftAt(i,film-.5f));
 float a=.31f*film+2.1f*i;
 V aim=unit(ahead*(.45f+.3f*sinf(a))+v(.35f*cosf(.7f*a),-1.f,.35f*sinf(1.3f*a)));
 return {p,ahead,aim,1.f};
}

FN V borer(){return v(-112,-262,262);}
FN float borerTurn(float film){return .62f+.021f*(film-104);}
FN float borerTilt(float film){return .16f+.006f*sinf(.43f*film);}

struct Bend{float x,z,half;};
constexpr int bends=9;
FN Bend bend(int i){
 switch(i){
 case 0:return {-560,2100,70};
 case 1:return {-440,1290,58};
 case 2:return {-215,840,56};
 case 3:return {-176,520,104};
 case 4:return {-134,312,46};
 case 5:return {-196,96,37};
 case 6:return {-318,-190,40};
 case 7:return {-290,-600,47};
 default:return {-560,-1700,60};
 }
}
FN float bank(float x,float z){
 float best=1e9f;
 ROLLED
 for(int i=0;i+1<bends;i++){
   Bend a=bend(i),b=bend(i+1);
   float ex=b.x-a.x,ez=b.z-a.z,t=sat(((x-a.x)*ex+(z-a.z)*ez)/(ex*ex+ez*ez));
   float dx=x-a.x-ex*t,dz=z-a.z-ez*t;
   best=fminf(best,sqrtf(dx*dx+dz*dz)-mix(a.half,b.half,t*t*(3-2*t)));
 }
 return best;
}
constexpr float tide=bed-9;

FN float swell(float x,float z){
 return sinf(.0061f*x+1.3f)*cosf(.0053f*z-.4f)+.55f*sinf(.0127f*x-.0098f*z)+.4f*cosf(.0171f*z+.0063f*x+2);
}
FN float floorAt(float x,float z,float edge){
 float out=sqrtf(x*x+z*z),free=ease(150,420,fmaxf(fabsf(x),fmaxf(-z-70,z-160)));
 float rise=free*13*swell(x,z)+128*ease(900,2300,out);
 return edge<4?bed-15.5f:bed-.5f+rise*sat((edge-4)/56);
}
FN float floorAt(float x,float z){return floorAt(x,z,bank(x,z));}

FN float routeGap(float x,float z){
 float street=fmaxf(fabsf(x)-45,fmaxf(-100-z,z-152));
 float t=sat((-36-z)/142),swing=sqrtf((x+78*t)*(x+78*t)+(z+36+142*t)*(z+36+142*t))-38;
 return fminf(street,swing);
}
constexpr float basin=132,ringPitch=78,laneHalf=6.5f,avenueHalf=14,boulevardHalf=32,avenueTurn=.3f,quayFrom=6,quayHalf=9.5f;
constexpr int finest=96;
FN int sectors(float r){return r<basin+ringPitch?finest/8:r<basin+4*ringPitch?finest/4:r<basin+10*ringPitch?finest/2:finest;}
FN V radial(float turn,float r){V c=skylight();return v(c.x+sinf(turn)*r,bed,c.z+cosf(turn)*r);}
FN float spokeTurn(int index){return avenueTurn+2*PI*index/finest;}
enum Tint{SODIUM,BLOOD,ROSE,CYAN,ACID,TINTS};
FN V tintHue(int k){
 switch(k){
 case SODIUM:return v(1.f,.155f,.028f);
 case BLOOD:return v(.95f,.038f,.02f);
 case ROSE:return v(.85f,.05f,.24f);
 case CYAN:return v(.05f,.4f,.42f);
 default:return v(.28f,.6f,.1f);
 }
}
FN V streetHue(int k){return k==SODIUM?v(1.f,.3f,.1f):tintHue(k);}
struct Lane{V a,b;float half,level;int tint;};
constexpr int lanes=18;
FN Lane laneAt(int i){
 auto along=[](int spoke,float from,float to,float half,int tint,float level){return Lane{radial(spokeTurn(spoke),from),radial(spokeTurn(spoke),to),half,level,tint};};
 auto across=[](int ring,int from,int to,int tint,float level){float r=basin+ring*ringPitch;return Lane{radial(spokeTurn(from),r),radial(spokeTurn(to),r),laneHalf,level,tint};};
 switch(i){
 case 0:return along(0,158,640,boulevardHalf,SODIUM,1.5f);
 case 1:return along(-4,300,920,laneHalf,BLOOD,1.3f);
 case 2:return along(-16,300,820,avenueHalf,SODIUM,1.3f);
 case 3:return along(-12,380,1010,laneHalf,ROSE,.8f);
 case 4:return along(4,300,980,laneHalf,SODIUM,1.2f);
 case 5:return along(8,366,1100,laneHalf,BLOOD,.9f);
 case 6:return along(16,300,900,avenueHalf,SODIUM,1.2f);
 case 7:return along(-20,300,700,laneHalf,BLOOD,1.1f);
 case 8:return along(12,444,1240,laneHalf,ROSE,.7f);
 case 9:return along(-32,250,640,avenueHalf,SODIUM,.7f);
 case 10:return along(32,440,860,avenueHalf,SODIUM,.65f);
 case 11:return along(-24,360,700,laneHalf,ACID,.4f);
 case 12:return across(6,-20,-16,SODIUM,.7f);
 case 13:return across(10,0,2,BLOOD,1.1f);
 case 14:return across(8,8,12,SODIUM,.7f);
 case 15:return along(0,860,1480,boulevardHalf,SODIUM,1.5f);
 case 16:return across(6,-3,5,SODIUM,1.4f);
 default:return across(13,-14,-12,ROSE,.7f);
 }
}
FN float laneGap(const Lane& l,float x,float z){
 float ex=l.b.x-l.a.x,ez=l.b.z-l.a.z,t=sat(((x-l.a.x)*ex+(z-l.a.z)*ez)/(ex*ex+ez*ez));
 float dx=x-l.a.x-ex*t,dz=z-l.a.z-ez*t;
 return sqrtf(dx*dx+dz*dz)-l.half;
}
FN float boulevardGap(float x,float z){return fminf(laneGap(laneAt(0),x,z),laneGap(laneAt(15),x,z));}
struct Dark{float x,z,halfX,halfZ;};
constexpr int darks=3;
TABLE Dark dark[darks]={{-275,275,125,175},{285,425,135,175},{-625,800,175,200}};
FN float alive(float x,float z){
 float gap=1e3f;
 ROLLED
 for(int i=0;i<darks;i++)gap=fminf(gap,fmaxf(fabsf(x-dark[i].x)-dark[i].halfX,fabsf(z-dark[i].z)-dark[i].halfZ));
 return ease(-20,20,gap);
}
struct Street{float gap,along,level;int tint;};
FN bool eastBank(float x,float z){Bend a=bend(3),b=bend(z<bend(4).z?5:4);if(z<bend(4).z)a=bend(4);return x>mix(b.x,a.x,sat((z-b.z)/(a.z-b.z)));}
FN float quayLevel(float x,float z){return .5f+(eastBank(x,z)?1.1f:.5f)*ease(-10,90,z)*ease(900,540,z);}
ONCE Street streetAt(float x,float z,float edge){
 V c=skylight();
 float dx=x-c.x,dz=z-c.z,r=sqrtf(dx*dx+dz*dz),turn=atan2f(dx,dz)-avenueTurn;
 Street s{1e3f,r,0,SODIUM};
 int ring=int(floorf((r-basin)/ringPitch+.5f));
 if(ring>=0){
   int step=finest/sectors(r);
   int spoke=step*int(floorf(turn/(2*PI)*(finest/step)+.5f));
   float aside=r*sinf(turn-2*PI*spoke/finest);
   U wrapped=U(spoke+4*finest)%finest;
   s.gap=fabsf(aside)-(wrapped%16==0?avenueHalf:laneHalf);
   float round=fabsf(r-basin-ring*ringPitch)-laneHalf;
   U key=wrapped*977u+U(r/(2*ringPitch))*7919u;
   if(round<s.gap){s.gap=round;s.along=turn*(basin+ring*ringPitch);key=U(ring)*6151u+(U(int(turn*16/PI)+64))*389u;}
   s.level=.06f+.3f*fmaxf(0,rnd(key)-.45f)+.36f*ease(340,190,hypotf(x+90,z-130))*float(rnd(key+9)>.3f);
   float pick=rnd(key+5);
   s.tint=pick<.42f?SODIUM:pick<.93f?BLOOD:pick<.98f?ROSE:ACID;
 }
 float quay=fabsf(edge-quayFrom-quayHalf)-quayHalf;
 if(quay<s.gap){s.gap=quay;s.along=.5f*(x+z)+.7f*z;s.level=quayLevel(x,z);s.tint=SODIUM;}
 for(int i=0;i<lanes;i++){
   Lane l=laneAt(i);
   float gap=laneGap(l,x,z);
   if(gap<s.gap+2&&gap<40){s.gap=fminf(gap,s.gap);s.level=l.level;s.tint=l.tint;}
 }
 if(edge<2)s.gap=1e3f;
 s.level*=ease(6,60,routeGap(x,z))*alive(x,z);
 return s;
}
ONCE Street streetAt(float x,float z){return streetAt(x,z,bank(x,z));}

struct Keep{float x,z,wide,high,yaw;int kind;};
constexpr int keeps=17;
FN Keep keepAt(int i){
 switch(i){
 case 0:return {-322,122,31,405,.35f,0};
 case 1:return {-268,268,20,262,.2f,1};
 case 2:return {306,336,25,318,-.5f,2};
 case 3:return {338,528,27,372,-.3f,0};
 case 4:return {-424,502,24,272,.4f,2};
 case 5:return {-58,772,21,236,0,1};
 case 6:return {-338,652,19,214,.3f,1};
 case 7:return {24,664,23,292,-.1f,0};
 case 8:return {-568,652,30,356,.5f,2};
 case 9:return {-712,1058,38,384,.4f,0};
 case 10:return {-524,1262,30,318,.2f,2};
 case 11:return {-118,1362,34,352,0,1};
 case 12:return {196,1010,28,306,-.2f,2};
 case 13:return {-930,880,36,340,.6f,1};
 case 14:return {652,1046,37,366,-.5f,0};
 case 15:return {566,742,28,312,-.6f,1};
 default:return {198,86,22,172,-.9f,2};
 }
}
FN float keepGap(float x,float z){
 float best=1e9f;
 for(int i=0;i<keeps;i++){Keep k=keepAt(i);best=fminf(best,hypotf(x-k.x,z-k.z)-1.42f*k.wide);}
 return best;
}
struct Sign{V p,out;float wide,high;int tint;};
constexpr int signs=12;
FN Sign signAt(int i){
 constexpr int host[signs]={0,1,2,3,4,5,6,7,8,9,10,14};
 constexpr float share[signs]={.42f,.7f,.52f,.36f,.6f,.72f,.5f,.4f,.55f,.45f,.6f,.4f};
 constexpr float width[signs]={9,17,8,21,8,13,16,8,24,30,12,14},height[signs]={46,9,33,12,40,8,10,52,13,15,60,64};
 constexpr int tint[signs]={BLOOD,SODIUM,ACID,BLOOD,ROSE,BLOOD,SODIUM,BLOOD,SODIUM,BLOOD,ROSE,CYAN};
 Keep k=keepAt(host[i]);
 float turn=k.yaw+PI;
 V out=v(sinf(turn),0,cosf(turn));
 return {v(k.x,bed+share[i]*k.high,k.z)+out*(k.wide+4.5f),out,width[i],height[i],tint[i]};
}
}