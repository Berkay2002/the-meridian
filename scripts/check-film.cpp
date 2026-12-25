#include "../src/view.h"
#include "../src/shutter.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>

constexpr int approvedFrames=3456,leaveFrame=2280,turnFrame=2640,rejoinFrame=3024,insertedFrames=576;

static void require(bool ok,const std::string& what){if(!ok)throw std::runtime_error(what);}
template<class T> static bool same(const T& a,const T& b){return !std::memcmp(&a,&b,sizeof(T));}

static void checkPath(){
 int count=0;
 for(int i=0;i<=168*960;i++){
   const double T=i/960.;
   if(T>95&&T<126)continue;
   require(same(shot::film(T),shot::camera(T<=95?T:T-24)),"Camera changed at "+std::to_string(T)+" s");
   count++;
 }
 std::printf("Camera unchanged at %d times up to 95 s and from 126 s\n",count);
}
static void checkFrames(){
 require(shot::frames==approvedFrames+insertedFrames,"Unexpected film length");
 int approved=0,rounded=0;
 for(int n=0;n<shot::frames;n++){
   const std::string at=" at frame "+std::to_string(n);
   const auto opens=shot::moment(n),closes=shot::moment(n,1./48);
   const int shown=n<turnFrame?n:n-insertedFrames;
   const double t=shown/24.;
   require(shot::storyFrame(n)==shown&&opens.film==n/24.&&closes.film==n/24.+1./48,"Wrong film time"+at);
   require(opens.story==t&&closes.story==t+1./48,"Story clock changes inside the shutter"+at);
   require(std::fabs(shot::story(opens.film)-t)<1.e-12,"Two story clocks"+at);
   if(n>=leaveFrame&&n<rejoinFrame)continue;
   require(same(filmView(opens),view(t))&&same(filmView(closes),view(t+1./48)),"Camera moved"+at);
   approved++;
   rounded+=shot::story(opens.film)!=t;
 }
 require(approved==approvedFrames-7*24,"Unexpected number of approved frames");
 std::printf("%d approved frames keep their pose and time, %d of them only because the clock counts whole frames\n",approved,rounded);
}
static void checkSwitch(){
 const double before=std::nextafter(110.,0.);
 require(shot::story(before)==before&&shot::story(110)==86,"Story clock switches at the wrong time");
 require(shot::story(0)==0&&shot::story(95)==95&&shot::story(126)==102&&shot::story(168)==144,"Story clock is off at a join");
 std::printf("Story time ends at %.4f s in frame %d and starts at %.4f s in frame %d\n",
   shot::moment(turnFrame-1,1./48).story,turnFrame-1,shot::moment(turnFrame).story,turnFrame);
}
static void checkJoins(){
 static constexpr double h=1./960;
 struct Motion{double value,speed,rise;};
 auto motion=[](auto path,double shot::Pose::*channel,int way){
   double f[4];
   for(int k=0;k<4;k++)f[k]=path(way*k*h).*channel;
   return Motion{f[0],way*(-11*f[0]+18*f[1]-9*f[2]+2*f[3])/(6*h),(2*f[0]-5*f[1]+4*f[2]-f[3])/(h*h)};
 };
 const std::pair<const char*,double shot::Pose::*> channels[]={{"x",&shot::Pose::x},{"y",&shot::Pose::y},{"z",&shot::Pose::z},
   {"yaw",&shot::Pose::yaw},{"pitch",&shot::Pose::pitch},{"roll",&shot::Pose::roll},{"lens",&shot::Pose::vfov}};
 for(int way:{1,-1}){
   const double join=way>0?shot::leave:shot::rejoin,old=way>0?shot::leave:shot::rejoin-shot::added;
   Motion worst{};
   for(auto [name,channel]:channels){
     const Motion outside=motion([&](double dt){return shot::camera(old+dt);},channel,-way);
     const Motion inside=motion([&](double dt){return depths::camera(join+dt);},channel,way);
     const Motion gap{std::fabs(inside.value-outside.value),std::fabs(inside.speed-outside.speed),std::fabs(inside.rise-outside.rise)};
     require(gap.value<1.e-6&&gap.speed<.001&&gap.rise<.1,
       std::string("Camera does not join in ")+name+" at "+std::to_string(int(join))+" s");
     worst={fmax(worst.value,gap.value),fmax(worst.speed,gap.speed),fmax(worst.rise,gap.rise)};
   }
   std::printf("Join at %.0f s: largest step %.1e, in speed %.1e, in acceleration %.1e (metres or degrees)\n",
     join,worst.value,worst.speed,worst.rise);
 }
}
static void checkShutter(){
 constexpr int galleryFrom=1104,galleryUntil=1165;
 auto openAt=[](double t){return exposureTime(float(t),1)-exposureTime(float(t),0);};
 float widest=0,quickest=0;
 int wide=0,quick=0;
 for(int n=0;n<approvedFrames;n++){
   const std::string at=" at story frame "+std::to_string(n);
   const float t=n/24.f,open=openAt(n/24.);
   require(std::fabs(exposureTime(t,.5f)-.5f)<1.e-5f&&std::fabs(exposureTime(t,0)+exposureTime(t,1)-1)<1.e-5f,"The shutter lost its centre"+at);
   require(open>0&&exposureTime(t,0)>=0&&exposureTime(t,1)<=1,"The shutter opens outside the two motion keys"+at);
   for(int k=0;k<64;k++)require(exposureTime(t,k/64.f)<exposureTime(t,(k+1)/64.f),"The shutter runs backwards"+at);
   const float step=std::fabs(openAt((n+1)/24.)-open);
   if(open>widest){widest=open;wide=n;}
   if(step>quickest){quickest=step;quick=n;}
   if(n>=galleryFrom&&n<=galleryUntil)require(open<.64f,"The gallery passage lost its short shutter"+at);
 }
 require(quickest<.03f,"The blur jumps at story frame "+std::to_string(quick));
 std::printf("Shutter keeps its centre, opens at most %.3f of 1/48 s at frame %d and changes at most %.3f a frame at %d\n",widest,wide,quickest,quick);
}
int main()try{
 checkPath();
 checkFrames();
 checkSwitch();
 checkJoins();
 checkShutter();
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
