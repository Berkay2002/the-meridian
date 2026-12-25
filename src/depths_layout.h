#pragma once
#include "cavern_layout.h"
#include "depths_embers.h"

namespace depths {
constexpr float ground=-640,eaves=ground+20,vault=-80,vaultTop=-77;
constexpr float mouthX=3.2f,mouthZ=7.5f,wellX=7,wellZ=11,wallEnd=-40;
constexpr float tearLow=-46.5f,tearHigh=-25.5f,tearX=5.4f;
constexpr float back=-64,beyond=75,squareEnds=131,squareStarts=13.6f,squareHalf=28;
constexpr float railX=mouthX+.32f,railZ=mouthZ+.32f,elbow=.36f;
FN bool surface(U m){return (m>=DEEP_STONE&&m<=DEEP_FIRE)||cavern::surface(m);}
FN bool lit(U m){return m==DEEP_SIGN||m==DEEP_LAMP||m==DEEP_FIRE;}
constexpr float cavernReach=3200,cavernTop=-60,cavernSeen=1850,ceilingFloor=-320,craftFloor=ground+22;
constexpr float openingRadius=cavern::skyR,openingTop=cavern::skylightTop;
using cavern::greatX;using cavern::greatZ;
FN bool within(V p,float reach){return p.x*p.x+p.z*p.z<reach*reach;}
FN float outward(float leave){return leave>2000?6000:leave;}
FN bool inside(V p){return p.y<-.02f&&((fabsf(p.x)<60&&p.z>-90&&p.z<70)||(p.y<cavernTop&&within(p,cavernReach)));}

constexpr float bulkheadFails=101.95f,tubeCatches=106.92f;
constexpr float figureTurns=107.95f,stepBack=110.35f,doorShuts=110.95f;
constexpr float strike=112.35f,childDrops=112.72f,slitDark=113.12f,caught=114.32f,beamLeaves=117.4f;
constexpr float patrolEpoch=115.f;
constexpr float farWalks=108.2f,flees=112.48f,scurries=106.98f,clangs=108.12f;

enum Lamp{MOUTH,TRAIN,BULKHEAD,TUBE,FIRE,DOOR,SLIT,SIGN,FARTHER,SEARCH,HAND,SECOND,GLOW,PENDANT,GOLD,BRAZIER,FLOOD,LAMPS};
struct Light{V p,hue,axis;float inner,outer,size;};

FN V barrel(){return v(3.15f,ground+.94f,-41.3f);}
FN V tubeLamp(){return v(3.7f,ground+4.1f,-50.4f);}
FN V doorway(){return v(-5.f,ground,-30.6f);}
FN V slit(){return v(-4.7f,ground+1.32f,-22.6f);}
FN V bulkheadLamp(){return v(3.2f,-75.15f,-18.6f);}
FN V trainLamp(){return v(5.2f,-45.6f,4.6f);}
FN V signLamp(){return v(-4.1f,ground+6.3f,-19.f);}
FN float streetSky(V p){return ease(ground+42,ground+9,p.y)*ease(100,60,fabsf(p.z-6))*ease(40,26,fabsf(p.x));}
FN float flicker(float t,float rate,U key){
 float a=t*rate,b=floorf(a);
 return mix(rnd(U(int(b))*7919u+key),rnd(U(int(b)+1)*7919u+key),ease(0,1,a-b));
}
FN float fireLevel(float t){return .74f+.31f*flicker(t,7.3f,411)+.17f*flicker(t,17.f,977);}
FN float tubeLevel(float t){
 float strikeOne=ease(106.08f,106.11f,t)*ease(106.24f,106.17f,t);
 float strikeTwo=ease(106.46f,106.48f,t)*ease(106.62f,106.53f,t);
 float lit=ease(tubeCatches,tubeCatches+.08f,t)*(.83f+.17f*flicker(t,29.f,31));
 float dip=ease(107.54f,107.58f,t)*ease(107.72f,107.66f,t);
 return .52f*strikeOne+.7f*strikeTwo+lit*(1-.86f*dip);
}
FN float bulkheadLevel(float t){
 float stutter=ease(bulkheadFails-.42f,bulkheadFails-.38f,t)*ease(bulkheadFails-.24f,bulkheadFails-.3f,t);
 return (1-ease(bulkheadFails,bulkheadFails+.05f,t))*(1-.8f*stutter);
}
FN float doorOpen(float t){return 1-ease(stepBack+.12f,doorShuts,t);}
FN float slitLevel(float t){return 1-ease(slitDark-.07f,slitDark,t);}
FN V hangingCable(int i,float t,float u){
 V top=v(i%2?-3.9f:3.8f,i==4?ground+25.5f:-74.5f,-6.2f+3.1f*i);
 float w=.55f+.08f*i,swing=.05f*sinf(w*t+2*i),drift=.035f*cosf(.8f*w*t+i),length=i==4?11.6f:14.f+1.7f*i,sag=u*length*(.8f+.2f*u);
 return top+v(swing*sag,-length*u,drift*sag);
}
FN V pendantLamp(float t){return hangingCable(4,t,1)-v(0,.36f,0);}
FN float pendantLevel(float t){return .82f+.18f*flicker(t,11,613)-.5f*ease(118.21f,118.25f,t)*ease(118.41f,118.33f,t);}
constexpr float patrolLeaves=117.25f,lampTrails=.25f;
FN V departed(float t){return v(0,38*ease(patrolLeaves,121.25f,t),46*ease(patrolLeaves,121.85f,t));}
FN V searchLamp(float t){
 float drop=ease(strike-1.1f,caught-.4f,t)*(1-ease(116.3f,118.6f,t));
 return v(2.35f+.09f*sinf(1.9f*t),mix(eaves+.6f,ground+7.1f,drop),-12.4f+.07f*cosf(2.3f*t))+departed(t-lampTrails);
}
FN V patrolCraft(float t){
 return v(2.35f,ground+27+.16f*sinf(1.3f*t),-12.4f+58*ease(112.1f,108.9f,t))+departed(t);
}
FN V searchAim(float t){
 V aim=v(-4.2f,ground,-14.f);
 aim=mix(aim,v(3.9f,ground+1.2f,-19.f),ease(strike+.25f,113.35f,t));
 aim=mix(aim,v(-1.55f,ground+1.62f,-21.55f),ease(113.45f,caught,t));
 aim=mix(aim,v(-4.6f,ground+1.4f,-27.5f),ease(caught,115.15f,t));
 aim=mix(aim,v(.4f,ground,-18.5f),ease(115.3f,116.3f,t));
 return mix(aim,v(9.f,ground+3,-17.f),ease(116.4f,beamLeaves,t));
}
FN float searchLevel(float t){
 return ease(strike,strike+.06f,t)*(1-ease(beamLeaves,beamLeaves+.5f,t));
}
FN float floodLevel(float t){return ease(113.83f,caught-.06f,t)*ease(115.02f,caught+.12f,t);}
FN float glareLevel(float t,float facing){return searchLevel(t)*expf(-69*(1-facing));}
constexpr float patrolLamps=112.62f;
FN V vermin(float along){return mix(v(3.3f,ground+.068f,-44.3f),v(-2.6f,ground+.068f,-41.25f),along);}
FN float scurry(float t){
 float u=t-scurries;
 return .42f*sat(u/.42f)+.58f*sat((u-.66f)/.48f)+.3f*sat((t-clangs)/.25f);
}
FN float rattle(float t){
 float u=t-clangs,gap=.17f;
 for(int i=0;i<4&&u>=gap;i++){u-=gap;gap*=.75f;}
 return u>0&&u<gap&&gap>.06f?9.7f*u*(gap-u):0;
}
FN V walkMark(int id){return v(id?2.95f:1.8f,ground+.07f,id?-10.35f:-11.6f);}
FN float walkPace(int id){return id?1.14f:1.18f;}
FN float walkAside(float t){return 6.3f*(1-ease(108.6f,113.3f,t));}
FN V walkAt(int id,float t){return walkMark(id)+v(walkAside(t),0,-walkPace(id)*(t-patrolEpoch));}
FN float walkHeading(int id,float t){return atan2f((walkAside(t+.05f)-walkAside(t-.05f))*10,-walkPace(id));}
FN V aheadOf(int id,float t,V a){
 float h=walkHeading(id,t),c=cosf(h),s=sinf(h);
 return v(c*a.x+s*a.z,a.y,c*a.z-s*a.x);
}
FN V handLamp(int id,float t){
 return walkAt(id,t)+aheadOf(id,t,v(.31f,1.06f+.014f*sinf(11.4f*(t-patrolEpoch)),.42f));
}
FN V handAim(int id,float t){
 float dt=t-patrolEpoch;
 float swing=id?.5f*sinf(1.37f*dt+.6f)-.3f:.5f*sinf(1.61f*dt+2.4f)+.34f;
 return aheadOf(id,t,unit(v(swing,-.31f+.1f*sinf(.9f*dt+id),1)));
}
FN float handLevel(int id,float t){float on=patrolLamps+.31f*id;return ease(on,on+.06f,t);}
FN float spillLevel(float t){return ease(101.85f,102.12f,t)*ease(104.4f,103.2f,t);}
FN V spillLamp(){return v(0,-64,-7);}
FN V columnHue(float t){return v(.4f,.66f,.86f)*(.55f+.45f*ease(104,115,t));}
FN float falloff(int i,const Light& a,float r2){
 if(i==GLOW)return 1/(60+9*sqrtf(r2));
 return (i==FIRE?expf(-r2*.017f):1)/(r2+a.size*a.size+.05f);
}
FN V farPillar(){return v(cavern::pier(5).x,ground,cavern::pier(5).z);}
FN V goldLamp(){return v(greatX-92,ground+7,greatZ-66);}
FN V brazier(){return v(greatX+38,ground+5,greatZ-78);}
ONCE Light lampAt(int i,float t){
 V down=v(0,-1,0);
 switch(i){
 case MOUTH:return {v(0,-.35f,0),v(1.f,.62f,.34f)*66.f,down,-.2f,.35f,2.6f};
 case TRAIN:return {trainLamp(),v(1.f,.29f,.075f)*(13.f*(.8f+.2f*flicker(t,9,71))),down,-2,-2,.12f};
 case BULKHEAD:return {bulkheadLamp(),v(.5f,.95f,.36f)*(18.f*bulkheadLevel(t)),unit(v(-1,-.45f,.2f)),-.1f,.4f,.12f};
 case TUBE:return {tubeLamp(),v(.55f,1.f,.62f)*(10.f*tubeLevel(t)),down,-.5f,.4f,.35f};
 case FIRE:return {barrel()+v(0,.22f,0),v(1.f,.34f,.07f)*(21.f*fireLevel(t)),v(0,1,0),-2,-2,.16f};
 case DOOR:return {doorway()+v(-1.7f,2.2f,.2f),v(1.f,.56f,.2f)*(15.f*(.06f+.94f*doorOpen(t))),v(1,-.4f,0),-2,-2,.1f};
 case SLIT:return {slit()+v(-.85f,.95f,.98f),v(.42f,1.f,.23f)*(4.2f*slitLevel(t)),down,-2,-2,.1f};
 case SIGN:return {signLamp(),v(1.f,.07f,.05f)*(9.f*(.72f+.28f*flicker(t,13,5))),v(0,-.2f,-1),-.6f,.2f,.2f};
 case FARTHER:return {v(-1.5f,ground+8.5f,33),v(.42f,.7f,.26f)*11.f,v(0,-.2f,-1),-2,-2,1.2f};
 case SEARCH:return {searchLamp(t),v(1.f,.03f,.012f)*(1300.f*searchLevel(t)),unit(searchAim(t)-searchLamp(t)),cosf(.105f),cosf(.082f),.11f};
 case HAND:return {handLamp(0,t),v(1.f,.5f,.16f)*(170.f*handLevel(0,t)),handAim(0,t),cosf(.25f),cosf(.13f),.03f};
 case SECOND:return {handLamp(1,t),v(1.f,.5f,.16f)*(170.f*handLevel(1,t)),handAim(1,t),cosf(.25f),cosf(.13f),.03f};
 case PENDANT:return {pendantLamp(t),v(1.f,.075f,.012f)*(4.f*pendantLevel(t)),down,-2,-2,.09f};
 case GOLD:return {goldLamp(),v(1.f,.1f,.035f)*850.f,unit(v(greatX,ground+130,greatZ)-goldLamp()),.45f,.93f,3.f};
 case FLOOD:return {searchLamp(t),v(1.f,.026f,.01f)*(130.f*floodLevel(t)),unit(searchAim(t)-searchLamp(t)),-.35f,.75f,.11f};
 case BRAZIER:return {brazier(),v(1.f,.1f,.035f)*700.f,unit(v(greatX,ground+110,greatZ)-brazier()),.1f,.8f,3.f};
 default:return {v(0,ground+7.5f,-3.f),v(.41f,.62f,.62f)*((.55f+.45f*ease(104,115,t))*44.f),down,-2,-2,3.4f};
 }
}
FN float cone(const Light& a,V fromLamp){float c=dot(a.axis,fromLamp);return ease(a.inner,a.outer,c)+(a.size==.03f?.0006f*ease(-1.3f,.4f,c):0.f);}
constexpr float beamX=.0125f,beamZ=.016f;
FN float beam(V p){
 float deep=fmaxf(0,-p.y);
 return ease(1.15f,.8f,fabsf(p.x)/(mouthX+beamX*deep))*ease(1.12f,.84f,fabsf(p.z)/(mouthZ+beamZ*deep));
}
FN float mouthGain(float reach){return .72f/(.35f+.95f*(1-expf(-reach*reach*.000095f)));}
FN float exposureClock(float film,float story){return film>97.2f&&film<121.2f?97.2f:story;}
constexpr float lowHaze=.009f,lowFade=.11f,farHaze=.0022f,clearReach=880;
FN float openness(float y){return ease(-74,-104,y);}
FN float thinHaze(float y){return mix(.00125f,.0045f,ease(-100,-72,y));}
FN float hazeAt(float y){return thinHaze(y)+lowHaze*expf(-fmaxf(0,y-ground)*lowFade);}
FN float farDepth(float t){return farHaze*t*t*t*t/(t*t*t+clearReach*clearReach*clearReach);}
FN float lowShare(float y){return mix(1.f,.3f,ease(ground+15,ground+110,y));}
FN float hazeDepth(V o,V d,float t){
 float h0=fmaxf(0,o.y-ground),h1=fmaxf(0,o.y+d.y*t-ground);
 float a=expf(-lowFade*h0),b=expf(-lowFade*h1);
 float slab=fabsf(h1-h0)<.05f?a*t:t*(a-b)/(lowFade*(h1-h0));
 return mix(thinHaze(o.y)*t,farDepth(t),openness(o.y))+lowHaze*lowShare(o.y)*slab;
}
constexpr float gateX=8.3f,gateZ=12.3f,gateLow=vault-8.2f;
SHARED V tubeLight(V p,V n){
 if(p.y>vaultTop||p.y<gateLow-22)return rgb(0);
 float x=fminf(gateX,fmaxf(-gateX,p.x)),z=fminf(gateZ,fmaxf(-gateZ,p.z));
 if(fabsf(p.x)*gateZ>fabsf(p.z)*gateX)x=p.x>0?gateX:-gateX;else z=p.z>0?gateZ:-gateZ;
 V q=v(x,gateLow-.4f,z)-p;
 float r2=dot(q,q);
 return v(1.f,.12f,.05f)*((.3f+.7f*sat(dot(n,q)/sqrtf(r2+.01f)))*13.f/(7+r2));
}
ONCE V gateLight(V p,V n){return tubeLight(p,n)+emberLight(p,n);}
FN V paleLight(){return cavern::skyHue()*1.12f;}
FN float fromAxis(V p){V c=cavern::skylight();return hypotf(p.x-c.x,p.z-c.z);}
constexpr float wellDeep=330,sunLean=.13f,sunSpread=.026f,sunPower=28,skyPower=2.1f,dust=.0016f,soot=.3f;
FN float throughWell(V p,V l){
 V c=cavern::skylight();
 float dx=l.x/l.y,dz=l.z/l.y,x=p.x-c.x+dx*(openingTop-p.y),z=p.z-c.z+dz*(openingTop-p.y),gap=openingRadius*openingRadius-x*x-z*z;
 if(gap<=0)return 0;
 float a=fmaxf(1e-6f,dx*dx+dz*dz),h=x*dx+z*dz;
 return fminf(1,(sqrtf(h*h+a*gap)-h)/(a*wellDeep));
}
FN float wellShine(float lift){return lift>=1?4.6f:lift>0?.3f+3.2f*lift*lift:0;}
FN V aura(V p){
 V c=v(.0145f,.0285f,.0252f)*mix(.3f,1.f,ease(-110,-420,p.y))*mix(.3f,1.f,fmaxf(ease(ground+4,ground+70,p.y),ease(70,240,p.z)));
 return (c+paleLight()*(.012f*ease(46,190,p.z)*ease(ground+120,ground+10,p.y)*ease(150,60,fabsf(p.x))))*openness(p.y)+v(1.f,.12f,.04f)*(.09f*expf(-.011f*len((p-farPillar()-v(-20,60,-95))*v(1,.7f,1))));
}
FN V goldWash(V p,V n){
 V q=p-farPillar();
 return v(1.f,.14f,.045f)*(ease(170,110,hypotf(q.x,q.z))*expf(-fmaxf(0,q.y-30)*.0062f)*(.1f+.9f*sat(dot(n,v(-.29f,-.28f,-.92f)))));
}
FN float litAir(V p,V n){
 V c=cavern::skylight();
 float deep=fmaxf(0,openingTop-p.y);
 V way=v(c.x-sunLean*deep-p.x,0,c.z-p.z);
 float r=len(way);
 return .3f*expf(-dust*deep)*fminf(1,openingRadius/fmaxf(1,r))*sat(.15f+.85f*dot(n,way)/fmaxf(1,r));
}
FN V fill(V p,V n){
 V way=cavern::skylight()-p;
 float wrap=.5f+.5f*dot(n,way)/len(way),high=mix(.2f,1.f,ease(ground+6,ground+90,p.y))*openness(p.y);
 return v(.13f,.18f,.172f)*(streetSky(p)*(.45f+.55f*fmaxf(0,n.y)))+paleLight()*(high*(.0015f+.012f*wrap*wrap*wrap+litAir(p,n)))+goldWash(p,n)*42.f;
}
}
