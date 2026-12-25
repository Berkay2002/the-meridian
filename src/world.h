#pragma once
#include "fleet.h"
#include "express.h"
#include "anchorage.h"
#include "satellite.h"
#include "port.h"
#include "infrastructure.h"
#include "shaft.h"
#include "barrow.h"
#include "lift.h"
#include "belt.h"
#include "terraces.h"
#include "civic.h"
#include "crowd.h"
#include "view.h"
#include "depths.h"
#include "cavern.h"
inline V sun(double t){
 float angle=.86f-.733f*ease(44,114,float(t))-.132f*ease(114,126,float(t))
                 -.011f*ease(123,136,float(t))-.84f*ease(136,143,float(t));
 float az=mix(-.83f,-.093f,ease(50,114,float(t)))-1.52f*ease(119,132,float(t));
 az+=.15f*ease(106,118,float(t))*(1-ease(119,130,float(t)));
 angle-=.29f*ease(23,36,float(t))*(1-ease(41,58,float(t)));
 V midday=v(sinf(az)*cosf(angle),sinf(angle),cosf(az)*cosf(angle));
 return unit(mix(unit(v(-.84f,.12f,.53f)),midday,ease(13,40,float(t))));
}
inline float liftZ(){return view(98).o.z;}
void municipalities(Mesh& m){
 for(int i=-137;i<=137;i++)for(int j=-195;j<=118;j++){
   Dice d{hash32(141691+(i+137)*314+j+195)};
   float ward=.53f+.18f*sinf(.19f*i+.14f*j)+.24f*cosf(.33f*j-.11f*i);
   float density=ease(.31f,.81f,ward);
   if(d()>.033f+.38f*density)continue;
   V up=unit(v((i+d())*.009f,1,(j+d())*.009f));
   V p=up*R-Y*R;
   if(len(p)<1070000)continue;
   float bearing=.71f*sinf(.08f*i-.21f*j)+.33f*cosf(.054f*i+.192f*j);
   V along=unit(cross(up,v(sinf(bearing),0,cosf(bearing))));
   V across=cross(along,up);
   float w=(2300+4830*d())*up.y,h=870+3590*ward*d();
   auto block=[&](float x,float z,float width,float depth,float height){
     V t=p+along*x+across*z;
     V a=along*(.5f*width),b=across*(.5f*depth),y=up*(.5f*(height+570));
     V q=t+y-up*570;
     m.seed=d();
     m.panel(q+y,a,b,METRO);
     for(int s:{-1,1}){
       m.panel(q+a*s,b,y,METRO);
       m.panel(q+b*s,a,y,METRO);
     }
   };
   float style=.54f*d()+.46f*(.5f+.5f*cosf(.35f*i+.11f*j));
   if(style>.71f){
     block(0,0,w*1.12f,w*1.16f,h*.73f);
     block(0,0,w*.51f,w*.62f,h*1.24f);
     for(int k=0;k<11;k++){
       float a=k*2*PI/11;
       if(d()<.26f)continue;
       block(w*cosf(a)*2.1f,w*sinf(a)*2.1f,w*(.43f+.59f*d()),w*.71f,h*(.31f+.46f*d()));
     }
     continue;
   }
   if(style<.34f){
     block(0,0,w*2.15f,w*2.34f,h*.38f);
     float sign=d()>.5f?1.f:-1.f;
     for(int k=0;k<5;k++){
       float offset=(k-2)*.61f*w;
       block(offset,k*w*.21f*sign,w*.53f,w*(1.39f+.41f*d()),h*(.58f+.16f*k));
       block(offset,-w*(1.56f+.26f*d())*sign,w*.4f,w*.6f,h*(.22f+.43f*d()));
     }
     continue;
   }
   float extent=2.77f+3.18f*d();
   float focus=d()-.5f;
   block(0,0,w*extent*2,w*.23f,h*.14f);
   for(int side:{-1,1}){
     float z=w*side;
     float x=-extent*(.33f+.47f*d());
     int n=5+d.choose(5);
     float step=extent*1.38f/n;
     for(int k=0;k<n;k++,x+=step){
       if(d()<.14f)continue;
       float metres=w*step*(.37f+.49f*d());
       float reach=.36f+1.273f*d();
       float rise=h*(.11f+.72f*expf(-.37f*(x-focus)*(x-focus)))*(.52f+.67f*d());
       block(x*w,z*(.17f+reach*.5f),metres,reach*w,rise);
       if(rise>1550&&d()>.35f)
         block(x*w,z*(.19f+reach*.41f),metres*.56f,reach*w*.44f,rise*1.32f);
       else if(d()>.7f)
         block(x*w,z*(.52f+reach),metres*.69f,w*.54f,rise*.46f);
     }
   }
 }
}
template<class Visitor> inline void districtLots(float z0,Visitor visit){
 constexpr int widest=27;
 for(int k=-widest;k<=widest;k++)for(int j=-widest;j<=widest;j++){
   Dice d{hash32(U((k+53)*281+j+53))};
   float radius=fmaxf(fabsf(float(k)),fabsf(float(j)));
   int lod=radius<=8?0:radius<20?1:2;
   float scatter=ease(4,17,radius)*ease(1,5,fabsf(float(k)));
   float width=72+94*scatter;
   float x=k*323.f+(d()-.5f)*width,z=j*323.f+(d()-.5f)*width+z0-1600;
   if(k==0||hypotf(x,z-z0-1900)<750)continue;
   x+=scatter*(193*sinf(z*.00073f)+113*sinf(.0014f*z+.00034f*x));
   z+=scatter*(162*sinf(x*.00098f)+84*cosf(.00122f*x-.00065f*z));
   if(survey::claimed(v(x,0,z))||(lod==2&&outskirts::ring(v(x,0,z))>-190))continue;
   float h=380+(360+2440*d())*(.66f+.34f*cosf(.0016f*x+.0007f*z))+d()*240;
   Dice building=d;
   float r=65+71*d();
   float ward=.5f+.24f*cosf(.0011f*x-.00043f*z)+.26f*sinf(.0021f*z+.0011f*x);
   h*=mix(1.f,.42f+.61f*ward,scatter);
   V base=v(x,-(x*x+z*z)/(2*R),z);
   visit(k,j,base,r,h,building,lod,d,radius,ward,scatter);
 }
}
inline bool isPostOffice(int k,int j){
 return abs(k)==1&&(j==-2||j==-3);
}
void district(Mesh& m,Params& params,bool arriving=false){
 m.globe(v(0,-R-2,0),R,CITY,512);
 municipalities(m);
 outerBelt(m,arriving);
 outskirts::city(m);
 Mesh podiums;podiums.seed=m.seed;cityworks::foundations(podiums);
 survey::keepUnclaimed(m,outskirts::oldTown(podiums));
 for(int id=0;id<2;id++){
    params.moon[id]=satelliteCentre(id);
    satellite::Moon(params.moon[id],id).build(m,id?476:176);
 }
 float z0=liftZ();
 districtLots(z0,[&](int k,int j,V base,float r,float h,Dice building,int lod,Dice d,float radius,float ward,float scatter){
   float x=base.x,z=base.z;
   if(isPostOffice(k,j)){
     cityworks::terminalBlock(m,k,j,building.s);
   }else tower(m,base,r,h,building,lod);
   if(scatter>.18f){
     float rise=96+scatter*(82+288*rnd(d.s+11));
     m.seed=ward;
     m.box(base+Y*(rise*.5f-43),v(249+77*ward,rise+86,267+53*rnd(d.s+67)),GLASS);
   }
 });
 survey::quarters(m);
 outskirts::hallside(m);
 skytower::bridges(m,[&](auto visit){districtLots(z0,visit);});
 meridian(m,Z*(z0+1900));street(m,z0-5400,z0+1260);
 relief(m);
 depths::build(m);
 cavern::build(m);
 float saved=m.seed;
 underworld::Shaft works{{m}};
 works.build();
 works.structure();
 m.seed=saved;
 gallery(m);
 lifts::district(m);
 params.liner=linerFrame();
 params.terminal=liftZ()+1900;
}
struct Glide{float way,rate;};
inline Glide glide(float x,float width){
 float u=x/width;
 return {width*(fmaxf(u,0)+log1pf(expf(-fabsf(u)))),1/(1+expf(-u))};
}
struct Drift{V at,velocity;float lean;};
inline Drift courierDrift(float t){
 constexpr float cruise=85.1f,brake=26.6f,shift=11.2f,sweep=.24f;
 static const V lens=view(55.9f).o;
 float dt=t-55.9f,aside=glide(t-55.815f,sweep).rate,drift=shift/sweep*aside*(1-aside);
 Glide lag=glide(t-55.76f,.216f);
 return {lens+v(12.9f-shift*aside,-.9f+.12f*sinf(1.9f*dt)+1.3f*ease(55.1f,53.6f,t),7.23f+cruise*dt-brake*lag.way),
         v(-drift,.228f*cosf(1.9f*dt),cruise-brake*lag.rate),.026f*drift};
}
inline Cam courierFrame(float t){
 Drift q=courierDrift(t);
 return rolledFrame(q.at,q.velocity,Y,q.lean);
}
inline V laneCentre(float t,int j){
 if(j==0)return courierDrift(t).at;
 if(j==1){
    float dt=t-73;
    return view(73).o+v(-7.93f-1.2f*sinf(dt*1.73f),1.04f+.67f*sinf(1.3f*dt),47*dt);
 }
 if(j==3)return view(65).o+Y*39-Z*((t-65)*51);
 float dt=t-59,up=ease(60,64,t);
 float slip=t-57.41f,hump=expf(-slip*slip*2.41f);
 float swing=t-57.98f,recover=expf(-swing*swing*1.67f);
 return view(59).o+v(-6-19*up+1.47f*sinf(1.47f*dt)+.84f*recover,
                     -2.8f-22*up+.63f*sinf(dt*2.7f)-.28f*hump+.94f*recover,
                     22+dt*100+21*up+2.4f*recover);
}
inline void featuredFlight(Mesh& m,float t,size_t* offsets=nullptr){
 for(int j=0;j<2;j++){
    float dt=t-73,units=j?1.54f:coachwork::Courier::units;
    V centre=laneCentre(t,j);
    m.seed=j?.27f:.86f;
    size_t first=m.vertices.size();
    if(offsets)offsets[j]=first;
    Cam body=j?rolledFrame(centre,v(-2.076f*cosf(1.73f*dt),.871f*cosf(dt*1.3f),47),Y,-.116f*sinf(dt*1.73f+.4f))
              :courierFrame(t);
    if(j)skiff(m,centre,units,1,true,true);
    else coachwork::Courier{{{m,centre,X*units,Y*units,Z*units,units},true}}.build();
    attitude(m,first,body);
    coachwork::bind(m,first,body,units,1,j?coachwork::Tender:coachwork::Parcel);
 }
 m.seed=.94f;
 float dt=t-59;
 V alongside=laneCentre(t,2);
 float slip=t-57.41f,hump=expf(-slip*slip*2.41f);
 float swing=t-57.98f,recover=expf(-swing*swing*1.67f);
 size_t courier=m.vertices.size();
 if(offsets)offsets[2]=courier;
 coachwork::express(m,alongside,1.53f,t);
 float k=sat((t-60)*.25f),du=1.5f*k*(1-k);
 V tangent=v(2.16f*cosf(dt*1.47f)-19*du,1.7f*cosf(dt*2.7f)-22*du,100+21*du);
 tangent=tangent+v(-2.81f*swing*recover,1.35f*slip*hump-3.14f*swing*recover,-8.02f*swing*recover);
 Cam express=rolledFrame(alongside,tangent,Y,.23f*sinf(1.47f*dt)+du*.61f+.63f*hump-.51f*recover);
 attitude(m,courier,express);
 coachwork::bind(m,courier,express,1.53f,1,coachwork::Express);
 size_t begin=m.vertices.size();
 if(offsets)offsets[3]=begin;
 V hull=laneCentre(t,3);
 freighter(m,carrierPose(hull,t),t);
 if(offsets)offsets[4]=m.vertices.size();
}
inline void orbitalPass(Mesh& m,float t,size_t* offsets=nullptr,V* centres=nullptr){
 static const Mesh liner=orbital::packet(),lighter=orbital::lighter();
 if(offsets)offsets[0]=m.vertices.size();
 Cam ship=outbound(linerFrame(),t);
 orbital::place(m,liner,ship.o,ship.r,ship.u,0,linerScale);
 static const Mesh dock=orbital::anchorage();
 Cam berth=berthFrame(t);
 if(offsets)offsets[1]=m.vertices.size();
 orbital::place(m,dock,berth.o,berth.r,berth.u,berthRoll,berthScale);
 Cam cargo=cargoFrame(t);
 if(offsets)offsets[2]=m.vertices.size();
 orbital::place(m,lighter,cargo.o,cargo.r,cargo.u,-.13f,29);
 if(offsets)offsets[3]=m.vertices.size();
 if(centres){centres[0]=ship.o;centres[1]=berth.o;centres[2]=cargo.o;}
}
struct LaneCar;
inline bool closeVehicle(const LaneCar& q);
struct LaneCar{
 int level,lane,id,sign;
 V p,f;float seed,size,tilt;
 bool cargo;
 void draw(Mesh& m) const{
   m.seed=seed;
   if(abs(level)<2){
     size_t start=m.vertices.size();
     skiff(m,p,size,sign,cargo,false,closeVehicle(*this));
     Cam body=rolledFrame(p,f,Y,tilt);
     attitude(m,start,body);
     coachwork::bind(m,start,body,size,sign,cargo?coachwork::haulage(seed):coachwork::Passenger);
   }else localfleet::place(m,rolledFrame(p,f*float(sign),Y,tilt),size);
 }
};
template<class Emit> inline void lane(float t,V eye,int k,int l,Emit&& emit){
 float mergeZ=view(73).o.z+47*(t-73),z0=liftZ();
   int sign=l<2?1:-1;float x=(l-1.5f)*21;
   float h=1450+k*62.f+(l%2?5:-5);
   Dice d{hash32(U(k*4+l))};float speed=sign*(34+21*d());
   int count=k==0?146:55;
   float gap=6545.f/count;
   for(int i=0;i<count;i++){
     float seed=d();float z=z0+fmodf(13000+speed*t+gap*(i+.48f*d()),6545.f)-5060;
     float phase=2*PI*seed,theta=z*.0137f+phase;
     V p=v(x+2.35f*sinf(theta)+.96f*cosf(.64f*t+phase),
           h+1.36f*cosf(z*.021f+phase)+.63f*sinf(.85f*t+phase),z);
     if(k==0&&l==1)p.y+=9*ease(192,45,fabsf(z-mergeZ));
     if(k==1)p.y+=19*ease(685,422,fabsf(z-(laneCentre(t,3).z)));
     p.y+=(p.y>1450?1:-1)*4*ease(44,0,len(p-eye));
     V f=unit(v(2.35f*.0137f*cosf(theta)-.6144f*sinf(.64f*t+phase)/speed,
                -1.36f*.021f*sinf(z*.021f+phase)+.5355f*cosf(.85f*t+phase)/speed,1));
     bool cabin=abs(k)<2;
     float size=cabin?1.03f+.44f*d():1.04f+.51f*rnd(i+497*k+214*l);
     bool cargo=cabin?d()>.77f:(localfleet::model(seed)==1);
     float bank=cabin?(cargo?.069f:.18f):(cargo?.056f:.143f)*sign;
     emit(LaneCar{k,l,i,sign,p,f,seed,size,bank*sinf(theta),cargo});
   }
}
inline bool closeVehicle(const LaneCar& q){
 struct Manifest{
   bool apron[3][4][146]={};
   Manifest(){
     for(int frame=44*12;frame<=105*12;frame++){
       float t=frame/12.f;
       V eye=view(t).o;
       if(fabsf(eye.y-1450)>175)continue;
       for(int k=-1;k<=1;k++)for(int l=0;l<4;l++){
          lane(t,eye,k,l,[&](const LaneCar& a){
             if(len(eye-a.p)<(a.cargo?66.f:40.f))apron[k+1][l][a.id]=true;
          });
       }
     }
   }
 };
 static const Manifest manifest;
 return abs(q.level)<2&&manifest.apron[q.level+1][q.lane][q.id];
}
void traffic(Mesh& m,double time){
 float t=float(time); V eye=view(t).o;
 m.seed=.69f;
 flight::express(m,ferryPose(t),ferryScale,0);
 for(int j=0;j<3;j++)for(int k=-7;k<=7;k++){
   if(!flight::onDuty(j,k))continue;
   flight::Crossing q=flight::crossing(j,k,t);
   m.seed=q.key;
   if(q.pattern==0){
      size_t start=m.vertices.size();
      skiff(m,q.p,q.scale,1,true);
      Cam body=rolledFrame(q.p,q.velocity,Y,q.bank);
      attitude(m,start,body);
      coachwork::bind(m,start,body,q.scale,1,coachwork::haulage(q.key));
   }else flight::express(m,q.p,q.scale,q.velocity,q.bank,q.pattern);
 }
 for(int k=-10;k<=12;k++)for(int l=0;l<4;l++)
   lane(t,eye,k,l,[&](const LaneCar& q){q.draw(m);});
 featuredFlight(m,t);
 departures::passengers(m,t);
 if(time>=74&&time<110){
   static const MarketCrowd crowd;
   crowd.emit(m,t);
   regulators(m,t,false);
   bazaar(m,false,t);
   traders::basket(m,t);
   traders::attendants(m,t);
   float saved=m.seed;
   underworld::Shaft works{{m}};
   works.cage(t);
   works.doors(t);
   works.people(t);
   underworld::deliver(m,t);
   m.seed=saved;
 }
 for(int side:{-1,1})lifts::car(m,side,t);
 port::traffic(m,t,liftZ()+1900);
 orbitalPass(m,t);
 survey::spur::trains(m,t);
}
inline void animate(Mesh& m,shot::Moment at){
 traffic(m,at.story);
 depths::scene(m,at.film);
 cavern::scene(m,at.film);
}
