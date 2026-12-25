#include "mesh.h"
#include "renderer.h"
#include "frame_file.h"
#include <OpenEXR/ImfThreading.h>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <future>
#include "world.h"
#include "circuits.h"
#include "paving.h"
#include "cloud_track.h"
#include "commuters.h"
#include <windows.h>
namespace fs=std::filesystem;
using namespace std::chrono;
void save(fs::path path,int w,int h,vector<float4> data,bool reuse){
 using namespace OPENEXR_IMF_NAMESPACE;
 vector<Rgba> buf(w*h);
 for(int i=0;i<w*h;i++){
   auto c=data[i];if(!isfinite(c.x+c.y+c.z))throw runtime_error("invalid pixel");
   buf[i]=Rgba(c.x,c.y,c.z);
 }
 frame_file::save(path,w,h,buf.data(),reuse);
}
void acoustics(){
 cout<<fixed<<setprecision(7);
 float terminal=liftZ()+1900;
 for(int i=29*120;i<=121*120;i++){
    double t=i/120.;
    Cam listener=view(t),a=ferryPose(float(t));
    cout<<t;
    auto put=[](V q){cout<<","<<q.x<<","<<q.y<<","<<q.z;};
    put(listener.o);put(unit(listener.r));put(listener.f);
    for(int s:{-1,1})put(ferryPosition(a,ferryMotor(s)));
    for(int k=0;k<4;k++)put(laneCentre(float(t),k));
    Cam frame=carrierPose(laneCentre(float(t),3),float(t));
    put(frame.r);put(frame.u);put(frame.f);
    for(int s:{-1,1})put(fanHub(s)+fanAxis(s)*1.55f);
    for(int s:{-1,1})put(counterBell(stand(s<0?6:10,s),s));
    for(int s:{-1,1})put(pumpControl(float(t),s));
    put(condenserBank());
    port::Pose liner=port::pose(0,float(t),terminal);
    for(int s:{-1,1})put(liner.point(nightliner::engine(s)));
    put(port::pose(1,float(t),terminal).point(v(125,7,0)));
    for(int s:{-1,1})put(lifts::cabin(s,float(t)));
    put(lifts::walk(PI*.5f,-5,-2));
    for(int s:{-1,1})put(lifts::station(s));
    constexpr int flyby[][3]={{-10,1,52},{-10,2,25},{-7,2,25},{0,1,144},{3,1,8},{8,2,22}};
    for(auto car:flyby){
       bool found=false;
       lane(float(t),listener.o,car[0],car[1],[&](const LaneCar& q){
         if(q.id==car[2]){put(q.p);found=true;}
       });
       if(!found)throw runtime_error("Missing lift flyby");
    }
    put(departures::doorLeaf(1,float(t)));
    put(v(coachwork::brake(-1,float(t)),coachwork::brake(1,float(t)),0));
    put(underworld::freightCar(float(t)));
    put(underworld::doorLeaf(1,float(t)));
    float patrolClock=underworld::patrolTime(float(t));
    auto officer=underworld::patrol(1);
    auto pose=underworld::Stance(officer,1,patrolClock);
    put(officer.world(pose.wrist(1,1),patrolClock));
    auto cart=underworld::barrowAt(float(t));
    put(cart.motor());
    put(traders::scales(float(t)));
    put(v(cart.right.y,cart.axis.y,cart.up.y));
    cout<<"\n";
 }
}
void exportUnderworld(){
 using namespace underworld;
 cout<<fixed<<setprecision(7);
 auto event=[](int kind,int id,int side,float t,V p){
   cout<<kind<<","<<id<<","<<side<<","<<t<<","<<p.x<<","<<p.y<<","<<p.z<<"\n";
 };
 contacts([&](float time,int id,int side,V heel){event(0,id,side,time,heel);});
 for(int j=0;j<rings;j++)for(int s:{-1,1})
   event(1,j,s,0,v(s<0?shaftLeft:shaftRight,collarHeight(j),shaftEnd));
 event(2,0,0,0,throat());
 event(3,0,0,gateStart,v(gateX,deck+3.231f,gateZ));
}
void exportKeel(){
 cout<<fixed<<setprecision(7);
 auto point=[](V q){cout<<q.x<<","<<q.y<<","<<q.z;};
 for(int s:{-1,1})for(const auto& w:foundry::wellLayout(s)){
   point(w.point);
   cout<<","<<w.radius<<","<<w.hot<<"\n";
 }
 for(int i=0;i<foundry::lockCount;i++){
   point(foundry::lockCentre(i));
   cout<<",0,0\n";
 }
}
void exportPassage(){
 cout<<fixed<<setprecision(7);
 for(int k=0;k<=20*120;k++){
    double t=k/120.;
    Cam eye=view(t),a=outbound(linerFrame(),float(t));
    V local=packet::local(a,(eye.o-a.o)/linerScale);
    V right=packet::local(a,unit(eye.r)),forward=packet::local(a,eye.f);
    cout<<t;
    auto put=[&](V p){
       V d=p-local,u=unit(d);
       cout<<","<<len(d)*linerScale<<","<<dot(u,right)<<","<<dot(u,forward);
    };
    for(int j=0;j<packet::drives;j++)put(packet::drive(j).lip);
    for(int j:{7,3,0})put(v(packet::pier(j),-46.41f,0));
    put(packet::terminal()-Y*14.1f);
    put(v(-277,-13,-11));
    put(packet::local(a,(cargoFrame(float(t)).o-a.o)/linerScale));
    cout<<"\n";
 }
}

int main(int argc,char** argv)try{
 if(argc==2&&string(argv[1])=="--weather-track"){weatherfield::track(cout,view);return 0;}
 if(argc==2&&string(argv[1])=="--underworld"){exportUnderworld();return 0;}
 if(argc==2&&string(argv[1])=="--keel"){exportKeel();return 0;}
 if(argc==2&&string(argv[1])=="--passage"){exportPassage();return 0;}
 if(argc==2&&string(argv[1])=="--commuters"){commuters::exportTracks(cout);return 0;}
 if(argc==2&&string(argv[1])=="--acoustics"){acoustics();return 0;}
 if(argc==2&&string(argv[1])=="--circuits"){
   const auto nodes=circuits::meters();
   cout<<fixed<<setprecision(8);
   for(int frame=119*24;frame<=144*24;frame++){
     double t=frame/24.;
     cout<<t;
     for(auto band:circuits::sample(nodes,t))cout<<","<<band.depot<<","<<band.homes;
     cout<<"\n";
   }
   return 0;
 }
 if(argc==2&&string(argv[1])=="--platform-steps"){
   cout<<fixed<<setprecision(8);
   for(int i=0;i<departures::PlatformWalk::count;i++){
     departures::PlatformWalk{i}.contacts(44,50,[](float t,unsigned id,int side,V heel,float speed,float height){
       cout<<t<<","<<id<<","<<side<<","<<heel.x<<","<<heel.y<<","<<heel.z<<","<<speed<<","<<height<<"\n";
     });
   }
   return 0;
 }
 if(argc==2&&string(argv[1])=="--footfalls"){
   cout<<fixed<<setprecision(8);
   MarketCrowd floor;
   floor.contacts([](double t,int i,int side,V heel,float speed,float height){
     if(t<82||t>=99)return;
     cout<<t<<","<<i<<","<<side<<","<<heel.x<<","<<heel.z<<","<<speed<<","<<height
         <<","<<waterLevel(heel)<<"\n";
   });
   return 0;
 }
 if(argc==2&&string(argv[1])=="--impacts"){
   cout<<fixed<<setprecision(7);
   for(int i=0;i<15;i++)cout<<condenserStrike(i)<<"\n";
   return 0;
 }
 if(argc<7){cerr<<"meridian output_dir width first last_inclusive stride samples [--scratch] [--frames n ...]\n";return 2;}
 fs::path dir=argv[1];fs::create_directories(dir);
 int w=stoi(argv[2]),h=w*9/16,first=stoi(argv[3]),last=stoi(argv[4]),step=stoi(argv[5]),spp=stoi(argv[6]);
 if(w%16||w<16||w>4096||step<=0||spp<1||first<0||last>=shot::frames||first>last)throw runtime_error("invalid range");
 vector<int> frames;
 bool reuse=argc>7&&string(argv[7])=="--scratch";
 int next=reuse?8:7;
 if(argc>next){
   if(string(argv[next])!="--frames"||argc<=next+1)throw runtime_error("missing frame list");
   for(int a=next+1;a<argc;++a){
     int k=stoi(argv[a]);
     if(k<first||k>last||(!frames.empty()&&frames.back()>=k))throw runtime_error("invalid frame list");
     frames.push_back(k);
   }
 }else for(int f=first;f<=last;f+=step)frames.push_back(f);
 OPENEXR_IMF_NAMESPACE::setGlobalThreadCount(6);
 Renderer r(w,h);
 int belt=-1;
 future<void> pending;
 auto start=steady_clock::now();int count=0;
 for(int f:frames){
   char name[64];snprintf(name,sizeof(name),"%05d.exr",f);auto path=dir/name;
   if(fs::exists(path)){
     if(!fs::is_regular_file(fs::symlink_status(path)))throw runtime_error("unexpected frame path");
     bool wrongSize=false;
     try{
       using namespace OPENEXR_IMF_NAMESPACE;
       RgbaInputFile im(path.string().c_str());auto win=im.dataWindow();
       wrongSize=win.min.x!=0||win.min.y!=0||win.max.x!=w-1||win.max.y!=h-1;
       if(!wrongSize&&im.isComplete()){
         vector<Rgba> readback(w*h);
         im.setFrameBuffer(readback.data(),1,w);
         im.readPixels(0,h-1);
         continue;
       }
     }catch(const bad_alloc&){throw;}
     catch(const exception& e){cerr<<path<<" read error "<<e.what()<<endl;}
     if(wrongSize)throw runtime_error("wrong-sized frame "+path.string());
     auto damaged=path;damaged+=".damaged-"+to_string(system_clock::now().time_since_epoch().count());
     fs::rename(path,damaged);
     cerr<<"Rebuilding frame. Preserved original at "<<damaged<<endl;
   }
   auto a=steady_clock::now();
   if(belt!=int(metropolis::arriving(f))){
     belt=metropolis::arriving(f);
     Mesh city;district(city,r.p,belt);cout<<city.faces.size()<<" static triangles"<<endl;
     r.geometry(r.fixed,city,0);
   }
   const auto opens=shot::moment(f),closes=shot::moment(f,1./48);
   const double t=opens.story;
   Mesh moving,end;animate(moving,opens);animate(end,closes);
   r.p.frame=shot::storyFrame(f);r.p.time=float(t);r.p.film=float(opens.film);r.p.samples=spp;
   r.p.a=filmView(opens);r.p.b=filmView(closes);r.p.sun=sun(t);r.p.carrier=laneCentre(float(t),3);
   r.p.station[0]=stationFrame(float(opens.story));r.p.station[1]=stationFrame(float(closes.story));
   r.p.courier[0]=courierFrame(float(opens.story));r.p.courier[1]=courierFrame(float(closes.story));
   vector<float4> pixels;r.render(moving,end,pixels);
   if(pending.valid())pending.get();
   pending=async(launch::async,save,path,w,h,std::move(pixels),reuse);
   size_t avail,total;check(cudaMemGetInfo(&avail,&total));
   cout<<fixed<<setprecision(4)<<"frame "<<f<<" gpu+queue "<<duration<double>(steady_clock::now()-a).count()<<"s usedMiB "<<((total-avail)>>20)<<endl;
   count++;
 }
 if(pending.valid())pending.get();
 double seconds=duration<double>(steady_clock::now()-start).count();
 cout<<"saved "<<count<<" in "<<seconds<<"s mean "<<seconds/max(1,count)<<"s/frame"<<endl;
 return 0;
}catch(const exception& e){cerr<<e.what()<<endl;return 1;}
