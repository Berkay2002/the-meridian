#include "../src/world.h"
#include <cstdio>
#include <stdexcept>
#include <algorithm>
namespace {
void require(bool pass,const char* why){if(!pass)throw std::runtime_error(why);}
float width(const Mesh& hull,float scale){
 float reach=0;
 constexpr float slope=2.35f*.0137f+.6144f/34;
 for(V q:hull.vertices)
    reach=fmaxf(reach,fabsf(q.x)+.19f*fabsf(q.y)+slope*fabsf(q.z));
 return 1.5f*21+2.35f+.96f+scale*reach;
}
void finite(const Mesh& m){
 for(auto& f:m.faces)require(len(f.normal)>.99f,"Degenerate triangle in terminal");
 for(V q:m.vertices)require(std::isfinite(q.x+q.y+q.z),"Bad vertex in terminal");
}
void planted(){
 int n=0;
 float worst=0;
 for(int k=0;k<departures::PlatformWalk::count;++k){
   departures::PlatformWalk walk{k};
   walk.contacts(44,50,[&](float t,unsigned id,int s,V heel,float speed,float){
     float phase=wardrobe::cycleAt(walk.phase(t),s);
     require(44<=t&&t<=50&&id==walk.identity()&&speed>.65f,"Invalid heel cue");
     require(std::abs(phase-floorf(phase)-.5f)<.00001f,"Heel and sound disagree");
     require(std::abs(heel.y-departures::deck)<.0002f,"Heel off floor");
     for(int j=1;j<=7;++j)worst=fmaxf(worst,len(heel-walk.heel(t+j/24.f,s)));
     ++n;
   });
 }
 printf("%d gallery contacts, planted heel drift %.3f mm\n",n,worst*1000);
 require(worst<.00051f&&n>30,"Sliding heel on platform");
}
void grips(){
 using namespace departures;
 float worst=0,depth=0,outer=0;
 for(int k=44*48;k<=52*48;k++){
   for(int s:{-1,1}){
     Mesh m;
     V a=v(travellerX,deck,travellerZ);
     Traveller man{m,a,travellerH,-PI*.5f};
     man.grip(s,k/48.f);
     finite(m);
     float closest=10,lip=10;
     for(V q:m.vertices){
       float top=q.y-railTop,side=fabsf(q.x-railX)-.5f*railWidth;
       if(fabsf(q.x-railX)<railWidth*.42f)closest=fminf(closest,fabsf(top));
       if(top<-.015f&&q.x<railX)lip=fminf(lip,fabsf(q.x-railSide));
       depth=fmaxf(depth,fminf(-side,-top));
     }
     worst=fmaxf(closest,worst);
     outer=fmaxf(lip,outer);
   }
 }
 printf("Handrail contact %.2f mm top, %.2f mm lip, max compression %.2f mm\n",
   worst*1000,outer*1000,depth*1000);
 require(worst<.0019f&&outer<.0022f&&depth<.004f,"Grip floating above rail or crossing through it");
}
void portraitCheck(const Mesh& m,const Mesh& ref){
 require(m.portraits.size()==ref.portraits.size(),"Number of gallery passenger faces changed");
 for(size_t i=0;i<m.portraits.size();++i){
    const auto& a=m.portraits[i];
    const auto& b=ref.portraits[i];
    require(a.identity==b.identity&&a.stature==b.stature&&a.pigment==b.pigment,"Changed passenger");
    require(a.stature>1.5f&&a.stature<2.1f,"Bad passenger height");
    require(fabsf(dot(a.head.r,cross(a.head.u,a.head.f))-1)<.00001f,"Invalid portrait axes");
    for(float s:{0.f,.49f,1.f}){
      V q=v(.032f,-.015f,.041f);
      auto point=[&](Cam p){return p.o+(p.r*q.x+p.u*q.y+p.f*q.z)*a.stature;};
      V world=mix(point(a.head),point(b.head),s);
      V result=localPoint(world,a.head,b.head,s,a.stature);
      require(len(result-q)*a.stature<.0009f,"Portrait coordinates detached during exposure");
    }
 }
 for(const Face& f:m.faces)if(onHead(f.mat))
    require(f.seed>=0&&f.seed<float(m.portraits.size())&&f.seed==floorf(f.seed),"Invalid head coordinates");
}
void surfaceCheck(const Mesh& m,const Mesh& ref){
 portraitCheck(m,ref);
 require(m.smoothing.size()==ref.smoothing.size(),"Corner table changed size");
 for(size_t i=0;i<m.faces.size();++i){
    const auto& f=m.faces[i];
    require(f.smooth==ref.faces[i].smooth&&f.mat==ref.faces[i].mat,"Face order changed");
    require(len(f.normal)>.99f,"Zero-area face in motion");
    if(!f.smooth)continue;
    require(f.smooth<=m.smoothing.size(),"Corner index out of bounds");
    const auto& c=m.smoothing[f.smooth-1];
    require(len(c.a)>.99f&&len(c.b)>.99f&&len(c.c)>.99f,"Degenerate corner");
    require(len(blendCorner(c,.333f,.333f))>.26f,"Invalid interpolation across a crease");
 }
}

void eyeline(){
 V last=rgb(0);
 float travel=0,miss=0,central=0;
 for(int n=1121;n<=1137;++n){
   double t=n/24.;
   Mesh group;
   departures::passengers(group,float(t));
   const PortraitPose* actor=nullptr;
   for(const auto& person:group.portraits)
     if(person.identity==departures::passengerId)actor=&person;
   require(actor!=nullptr,"Missing rail passenger");
   auto& a=actor->head;
   Cam eye=view(t);
   V centre=a.o+(a.u*.0005f+a.f*.042f)*actor->stature;
   V pupil=rgb(0);int count=0;
   for(size_t j=0;j<group.faces.size();j++)if(group.faces[j].mat==IRIS){
      for(int k=0;k<3;k++){
        V delta=group.vertices[3*j+k]-centre;
        if(len(delta)<.087f){
          pupil=pupil+delta;
          ++count;
        }
      }
   }
   require(count>100,"Missing irises in the portrait");
   pupil=pupil/float(count);
   V q=centre+pupil-eye.o;
   float x=960*dot(eye.r,q)/(dot(eye.r,eye.r)*dot(eye.f,q));
   float y=540*dot(eye.u,q)/(dot(eye.u,eye.u)*dot(eye.f,q));
   V screen=v(x,y,0);
   if(n>1121)travel=fmaxf(travel,len(screen-last));
   if(n>=1125&&n<=1131){
     float error=acosf(sat(dot(unit(pupil),unit(-q))))*180/PI;
     miss=fmaxf(error,miss);
     central=fmaxf(central,len(screen-last));
   }
   last=screen;
 }
 printf("Actual gaze %.1f degrees from visitor, HD travel %.2f px/frame during contact, %.2f px/frame overall\n",miss,central,travel);
 require(miss<5.f&&central<8&&travel<16,"Lost the moving passenger's gaze");
}

void concourse(){
 Mesh balcony;
 gallery(balcony);
 finite(balcony);
 portraitCheck(balcony,balcony);
 require(balcony.portraits.size()==10,"Wrong number of guests behind the glass");
 Mesh atRest;
 departures::passengers(atRest,46.f);
 require(atRest.portraits.size()==departures::PlatformWalk::count+5,"Missing animated passenger");
 finite(atRest);
 Mesh leaves;
 departures::gate(leaves,46.f);
 size_t n=leaves.vertices.size();
 float smallest=1.e6f;
 for(int k=44*48;k<=52*48;k++){
   Mesh posed;
   float t=float(k)/48;
   departures::passengers(posed,t);
   require(posed.vertices.size()==atRest.vertices.size(),"Passenger topology changed");
   surfaceCheck(posed,atRest);
   for(size_t j=n;j<posed.vertices.size();j++){
     V p=posed.vertices[j];
     require(p.y>1682.272f,"Boot below floor");
     require(p.x>44.617f&&p.x<51.51f&&std::abs(p.z+2740)<23.f,"Traveller off platform");
     if(p.x<49)continue;
     for(int s:{-1,1}){
       V d=p-departures::doorLeaf(s,t);
       float gap=fmaxf(fabsf(d.x)-.123f,fabsf(d.z)-.696f);
       smallest=fminf(smallest,gap);
     }
   }
 }
 require(smallest>.11f,"Lift doors too close to rider");
 printf("Passenger triangle count %zu. Closest vertex to moving door %.3f m\n",
   atRest.faces.size(),smallest);
}
void shopfronts(){
 int guests=0;
 float glass=1.e6f;
 for(int bay:{0,2,3,5,6}){
   Mesh room;
   departures::shop(room,bay,0);
   finite(room);
   require(!room.portraits.empty()&&room.faces.size()>2000,"Empty room behind the glass");
   guests+=int(room.portraits.size());
   for(V p:room.vertices){
     glass=fminf(glass,p.x-49.48f);
     require(p.x<51.96f&&fabsf(p.z)<2.5f&&p.y>departures::deck-.001f&&p.y<1686.62f,"Shop fitting through a wall");
   }
 }
 printf("Shops hold %d guests, nothing closer than %.3f m to the glass\n",guests,glass);
 constexpr float windowBar=.0465f;
 require(guests==10&&glass>windowBar,"Guest or shelf through the shop window");
}
void crossTown(){
 Mesh route=flight::ferry(0);
 finite(route);
 require(!route.smoothing.empty(),"Missing coachwork normals");
 require(route.vertices.size()==route.faces.size()*3,"Invalid hull buffer");
 float radius=0;
 for(V p:route.vertices)radius=fmaxf(radius,len(p)*ferryScale);
 for(const auto& f:route.faces)require(ferrySurface(f.mat),"Ferry material not tracked");
 for(int k=1;k<=5;k++){
    Mesh ship=flight::ferry(k);
    finite(ship);
    require(!ship.faces.empty(),"Missing local fleet");
    for(const auto& f:ship.faces)require(!ferrySurface(f.mat),"Local on the wrong motion track");
 }
 Mesh joined;
 for(float t:{37.25f,37.25f+1.f/48}){
   Cam pose=ferryPose(t);
   auto turn=[&](V n){return pose.r*n.x+pose.u*n.y+pose.f*n.z;};
   size_t faces=joined.faces.size(),first=joined.smoothing.size(),start=joined.vertices.size();
   flight::express(joined,pose,ferryScale,0);
   require(joined.faces.size()==faces+route.faces.size(),"Ferry topology changed");
   require(joined.smoothing.size()==first+route.smoothing.size(),"Lost corner normals");
   for(size_t i=0;i<route.faces.size();++i){
     auto& a=route.faces[i];
     auto& b=joined.faces[i+faces];
     require(a.mat==b.mat&&a.seed==b.seed,"Unstable hull finish");
     require(b.smooth==(a.smooth?a.smooth+first:0),"Corner reference points into another ship");
     require(len(turn(a.normal)-b.normal)<.00001f,"Stale normal on a moving face");
     if(!a.smooth)continue;
     auto c=route.smoothing[a.smooth-1],e=joined.smoothing[b.smooth-1];
     require(len(turn(c.a)-e.a)+len(turn(c.b)-e.b)+len(turn(c.c)-e.c)<.00001f,"Untransformed corners");
     require(len(blendCorner(e,.33f,.33f))>.71f,"Crease inside a curved panel");
   }
   for(size_t i=0;i<route.vertices.size();i++)
     require(len(ferryPosition(pose,route.vertices[i])-joined.vertices[start+i])<.0005f,
             "Vessel separated from sound emitters");
 }
 float nearest=1.e6f,error=0,shift=0;
 for(int f=864;f<960;f++){
   Cam a=ferryPose(f/24.f),b=ferryPose((2*f+1)/48.f);
   for(float w:{0.f,.25f,.5f,.75f,1.f}){
     float t=(2*f+w)/48.f;
     Cam pose=ferryPose(t);
     nearest=fminf(nearest,len(view(t).o-pose.o)-radius);
     for(int s:{-1,1}){
       V p=ferryMotor(s);
       V drawn=mix(ferryPosition(a,p),ferryPosition(b,p),w);
       error=fmaxf(error,len(ferryPosition(pose,p)-drawn));
     }
     for(V direction:{X,Y,Z}){
       V p=direction*(radius/ferryScale);
       V drawn=mix(ferryPosition(a,p),ferryPosition(b,p),w);
       shift=fmaxf(shift,len(ferryPosition(pose,p)-drawn));
     }
   }
 }
 printf("Ferry %zu triangles, lens margin %.2f m, maximum offsets %.2f mm motors / %.2f mm shell\n",
        route.faces.size(),nearest,error*1000,shift*1000);
 require(nearest>100,"Unsafe camera approach");
 require(error<.004f&&shift<.004f,"Ferry texture or sound drift");
 float tilt=180;
 for(int f=892;f<=918;f++){
   Cam lens=view(f/24.f),ship=ferryPose(f/24.f);
   auto screen=[&](float along){
     V r=ferryPosition(ship,v(along,0,0))-lens.o;
     float z=dot(r,lens.f);
     return v(dot(r,lens.r)/dot(lens.r,lens.r)/z*16,dot(r,lens.u)/dot(lens.u,lens.u)/z*9,0);
   };
   V hull=screen(60)-screen(-60);
   tilt=fminf(tilt,atan2f(hull.y,hull.x)*180/PI);
 }
 printf("Ferry nose at least %.1f degrees above its tail on screen\n",tilt);
 require(tilt>1,"Ferry rises through the frame nose down");
}

void upperRoutes(){
 float radius[6]={};
 for(int mode=0;mode<6;mode++){
    Mesh ship;
    if(mode)ship=flight::ferry(mode);
    else for(float dye:{.23f,.69f}){
       ship.seed=dye;
       skiff(ship,rgb(0),1,1,true);
    }
    finite(ship);
    for(V p:ship.vertices)radius[mode]=fmaxf(radius[mode],len(p));
 }
 float ferryRadius=0;
 for(V p:flight::ferry(0).vertices)ferryRadius=fmaxf(ferryRadius,len(p)*ferryScale);
 float lens=1.e6f,separation=1.e6f,gap=1.e6f,lowest=1.e6f;
 float limit[3]={1.e6f,1.e6f,1.e6f},zMin[3]={},zMax[3]={-5000,-5000,-5000};
 float kTime=0;
 int kLane=0,kSlot=0;
 int visible[6]={};
 for(int step=0;step<144*48;step++){
    float t=step/48.f;
    auto hero=ferryPose(t);
    auto eye=view(t);
    flight::Crossing ships[45];
    int count=0;
    for(int lane=0;lane<3;lane++)for(int slot=-7;slot<=7;slot++){
       if(!flight::onDuty(lane,slot))continue;
       auto q=flight::crossing(lane,slot,t);
       float r=radius[q.pattern]*q.scale;
       V rel=q.p-eye.o;
       lowest=fminf(lowest,q.p.y-r);
       limit[lane]=fminf(limit[lane],q.p.y-r);
       zMin[lane]=fminf(zMin[lane],q.p.z-r);
       zMax[lane]=fmaxf(zMax[lane],q.p.z+r);
       lens=fminf(lens,len(rel)-r);
       float away=len(q.p-hero.o)-r-ferryRadius;
       if(away<gap){
          kTime=t;kLane=lane;kSlot=slot;gap=away;
       }
       if(step==895*2&&dot(rel,eye.f)>0&&fabsf(dot(rel,unit(eye.r)))<dot(rel,eye.f)*len(eye.r)&&
          fabsf(dot(rel,unit(eye.u)))<dot(rel,eye.f)*len(eye.u))
          ++visible[q.pattern];
       for(int a=0;a<count;a++){
          auto other=ships[a];
          float reach=r+radius[other.pattern]*other.scale;
          separation=fminf(separation,len(q.p-other.p)-reach);
       }
       ships[count++]=q;
    }
 }
 printf("Crossings between hulls %.2f m, camera %.2f m, express %.2f m at %.2f s lane %d slot %d, lowest point %.2f. Fleet %d %d %d %d %d %d\n",
    separation,lens,gap,kTime,kLane,kSlot,lowest,visible[0],visible[1],visible[2],visible[3],visible[4],visible[5]);
 require(separation>65&&gap>18&&lens>200,"Insufficient flight clearance on an upper route");
 for(int n:visible)require(n>0,"A feeder ship class disappeared at cloudbreak");
 float top[3]={};
 auto sample=[&](Mesh& mesh){
   for(size_t j=0;j<mesh.vertices.size();j+=3){
      V a=mesh.vertices[j],b=mesh.vertices[j+1],c=mesh.vertices[j+2];
      float h=fmaxf(a.y,fmaxf(b.y,c.y));
      if(h<2140.f)continue;
      float far=fmaxf(a.z,fmaxf(b.z,c.z)),near=fminf(a.z,fminf(b.z,c.z));
      for(int lane=0;lane<3;lane++)
         if(near<=zMax[lane]+1&&far>=zMin[lane]-1)top[lane]=fmaxf(top[lane],h);
   }
 };
 districtLots(liftZ(),[&](int k,int j,V origin,float r,float h,Dice d,int lod,Dice,float radius,float,float){
    if(radius>53||origin.z< -2820||origin.z> -570)return;
    Mesh mesh;
    if(isPostOffice(k,j))cityworks::terminalBlock(mesh,k,j,d.s);
    else tower(mesh,origin,r,h,d,lod);
    sample(mesh);
 });
 Mesh road;
 street(road,liftZ()-5400,liftZ()+1260);
 sample(road);
 for(int lane=0;lane<3;lane++){
    require(top[lane]>2000&&limit[lane]-top[lane]>55,"Insufficient roof clearance on an upper route");
    printf("Lane %d over %.1f..%.1f m, highest roof %.2f, clearance %.2f m\n",lane,zMin[lane],zMax[lane],top[lane],limit[lane]-top[lane]);
 }
}

void winterGardens(){
 int count[2]={},broad=0;
 size_t cost=0,glazed=0;
 float nearest=1.e6f,clearance=1.e6f,express=0;
 for(V p:flight::ferry(0).vertices)express=fmaxf(express,len(p)*ferryScale);
 districtLots(liftZ(),[&](int k,int j,V origin,float r,float h,Dice d,int lod,Dice,float,float,float){
    if(isPostOffice(k,j)||lod>=2)return;
    Dice select=d;
    float age;
    int style=cityworks::buildingStyle(origin,select,age);
    if(!cityworks::pairedSite(origin,h,style,lod))return;
    Mesh mesh;
    cityworks::highrise(mesh,origin,r,h,d,lod);
    finite(mesh);
    cost+=mesh.faces.size();
    ++count[style==5];
    size_t shell=0;
    for(auto& face:mesh.faces)
       if(face.mat==CUPOLA_GLASS||face.mat==BAY_GLASS)++shell;
    require(shell>80,"Missing conservatory glazing");
    glazed+=shell;
    float top=0,reach=0;
    for(V p:mesh.vertices){
        nearest=fminf(nearest,fabsf(p.x));
        top=fmaxf(top,p.y);
        reach=fmaxf(reach,hypotf(p.x-origin.x,p.z-origin.z));
    }
    for(int f=29*48;f<46*48;f++){
       V q=ferryPose(f/48.f).o-origin;
       float away=fmaxf(0,hypotf(q.x,q.z)-reach),up=fmaxf(0,q.y+origin.y-top);
       clearance=fminf(clearance,hypotf(away,up)-express);
    }
    auto eye=view(895/24.);
    V q=origin+Y*h-eye.o;
    float ahead=dot(q,eye.f);
    if(ahead>0&&fabsf(dot(q,unit(eye.r)))<ahead*len(eye.r)&&fabsf(dot(q,unit(eye.u)))<ahead*len(eye.u)
       &&1080*r/(len(eye.u)*ahead)>50)++broad;
 });
 printf("Conservatories %d suspended, %d terraced, %zu glass, %zu total faces. %d projected sites over 50 pixels. Inner limit %.2f m, ferry margin %.2f m\n",
    count[0],count[1],glazed,cost,broad,nearest,clearance);
 require(count[0]>12&&count[1]>12&&broad>=6,"Missing terraced or suspended crowns");
 require(nearest>174&&clearance>150,"Crowded flight corridor by the conservatories");
 require(cost<1000000,"Review the geometry budget for paired sites");
 for(int side:{-1,1})for(int kind:{1,5}){
    Mesh crown;
    cityworks::Conservatory(crown,v(116.f*side,1780,-1254),47,260,.09f,0,Dice{1507}).build(kind,side);
    finite(crown);
    for(V p:crown.vertices)require(p.x*side>58,"Paired roof projects across the avenue");
 }
}

void interchange(){
 for(bool tall:{true,false})for(float r:{28.f,83.f}){
    Mesh m;
    cityworks::Lantern{m,v(673,2861,-1631),r,178,.751f,18,tall}.build(.47f,Dice{3051});
    finite(m);
    require(m.faces.size()<14000,"Review triangle count of observation lantern");
 }
 float highest=0,inner=1e6f;
 size_t count=0;
 for(int k:{-1,1})for(int j:{-3,-2}){
    Mesh m;
    cityworks::terminalBlock(m,k,j,hash32(U((k+53)*281+j+53))+5);
    finite(m);
    count+=m.faces.size();
    for(V p:m.vertices){
       highest=fmaxf(p.y,highest);
       inner=fminf(inner,k*p.x);
    }
 }
 Mesh ferry=flight::ferry(0);
 float radius=0;
 for(V p:ferry.vertices)radius=fmaxf(radius,len(p)*ferryScale);
 float gap=(3338-38)-radius-highest;
 printf("Postal blocks %zu triangles, roof at %.2f m, ferry clearance >= %.2f m, inner edge %.2f m\n",count,highest,gap,inner);
 require(gap>50,"Insufficient clearance under ferry");
 require(inner>162,"Postal deck reached inner avenue");
 require(count<1200000,"Review memory use of terminal blocks");
}
void publicHalls(){
 int count=0;
 size_t triangles=0,pads=0;
 float edge=1.e6f,clearance=1.e6f,roof=0;
 float fuselage=0;
 Mesh ferry=flight::ferry(0);
 for(V p:ferry.vertices)fuselage=fmaxf(fuselage,len(p)*ferryScale);
 districtLots(liftZ(),[&](int k,int j,V origin,float r,float h,Dice d,int lod,Dice,float,float,float){
   if(isPostOffice(k,j)||lod>=2)return;
   float age;
   Dice pick=d;
   int style=cityworks::buildingStyle(origin,pick,age);
   if(!cityworks::guildSite(origin,h,style,lod))return;
   Mesh mesh;
   cityworks::highrise(mesh,origin,r,h,d,lod);
   finite(mesh);
   ++count;triangles+=mesh.faces.size();
   float reach=0,top=origin.y;
   for(V p:mesh.vertices){
      edge=fminf(edge,fabsf(p.x));
      top=fmaxf(top,p.y);
      reach=fmaxf(reach,hypotf(p.x-origin.x,p.z-origin.z));
   }
   for(const auto& f:mesh.faces){
     if(f.mat==APRON)++pads;
     require(f.mat!=CAB_LAMP&&f.mat!=CAB_DRIVE,"Engine running on a parked taxi");
   }
   if(origin.z-reach< -960&&origin.z+reach> -2700)roof=fmaxf(roof,top);
   for(int f=29*48;f<45*48;f++){
      V q=ferryPose(f/48.f).o-origin;
      float away=fmaxf(0,hypotf(q.x,q.z)-reach),up=fmaxf(0,q.y+origin.y-top);
      clearance=fminf(clearance,hypotf(away,up)-fuselage);
   }
 });
 printf("Civic halls %d, %zu triangles, %zu pad faces. Inner limit %.2f m, ferry clearance %.2f m, cross-town roof %.2f m\n",
         count,triangles,pads,edge,clearance,roof);
 require(count>6&&triangles<1800000&&pads>100,"Review civic hall count, aprons or geometry budget");
 require(edge>174&&clearance>42&&roof<3170,"Civic hall too close to traffic");
}

float laneCheck(){
 float local=0,express=0;
 for(int k=0;k<4;k++)local=fmaxf(local,width(localfleet::asset(k),1.55f));
 for(bool cargo:{false,true})for(int sign:{-1,1}){
   for(float key:{.08f,.50f,.86f})for(bool closePass:{false,true}){
      Mesh hull;hull.seed=key;
      skiff(hull,rgb(0),1,sign,cargo,false,closePass);
      finite(hull);
      express=fmaxf(express,width(hull,1.47f));
   }
 }
 float limit=1.e6f;
 for(int k=0;k<3;k++)for(int s:{-1,1}){
   Mesh m;
   departures::Berth{m,s,v(66*s,0,0),X*float(s),Dice{67395}}.build(k);
   finite(m);
   for(V q:m.vertices)limit=fminf(limit,q.x*s);
 }
 printf("Outer limit of skylanes %.3f m, local traffic %.3f m, inner berth edge %.3f m\n",
    express,local,limit);
 return limit-fmaxf(express,local);
}
}
int main()try{
 planted();
 grips();
 eyeline();
 float margin=laneCheck();
 concourse();
 shopfronts();
 interchange();
 publicHalls();
 crossTown();
 upperRoutes();
 winterGardens();
 for(int k=0;k<4;k++)for(int mode=0;mode<2;mode++){
   Mesh m;
   cityworks::roofPlant(m,v(-329,3102,-2520),51,1.07f,.07f,Dice{95784},mode,k);
   finite(m);
   for(V p:m.vertices)require(p.y<3150,"Check traffic above plant");
 }
 for(int s:{-1,1}){
   Mesh m;
   for(int k=-27;k<6;k++)
      departures::parapet(m,s,v(54.5f*s,1684,120.f*k+liftZ()),hash32(k+174));
   finite(m);
   for(V q:m.vertices)require(q.x*s>52,"Service walk too near lane");
 }
 require(margin>.33f,"Too little clearance at outer edge of traffic");
 printf("Transfer decks clear every vehicle bound by at least %.3f m\n",margin);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
