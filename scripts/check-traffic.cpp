#include "../src/world.h"
#include "../src/shutter.h"
#include <cstdio>
#include <map>
#include <array>
#include <stdexcept>

struct Extent {
 V lo=rgb(1.e8f),hi=rgb(-1.e8f);
 void include(V p) {
   lo=v(fminf(lo.x,p.x),fminf(lo.y,p.y),fminf(lo.z,p.z));
   hi=v(fmaxf(hi.x,p.x),fmaxf(hi.y,p.y),fmaxf(hi.z,p.z));
 }
 float gap(const Extent& b)const{
   V a=lo-b.hi,c=b.lo-hi;
   return fmaxf(fmaxf(a.x,c.x),fmaxf(fmaxf(a.y,c.y),fmaxf(a.z,c.z)));
 }
};
static bool checkPaint(){
 float worst=0;
 int checks=0;
 for(int sign:{-1,1})for(bool cargo:{false,true})for(float tag:{.081f,.568f,.883f}){
    LaneCar car{0,1,6,sign,v(-11,1464,-2289),Z,tag,1.34f,.117f,cargo};
    Mesh a,b;
    car.draw(a);
    car.tilt+=.032f;car.f=unit(Z+X*.0175f-Y*.015f);car.p=car.p+v(.144f,-.076f,sign*.84f);
    car.draw(b);
    if(a.paint.size()!=1||b.paint.size()!=1||a.vertices.size()!=b.vertices.size())return false;
    auto& x=a.paint.front();auto& y=b.paint.front();
    for(size_t j=0;j<a.vertices.size();j++){
       if(a.faces[j/3].mat!=b.faces[j/3].mat||a.faces[j/3].seed!=0)return false;
       V p=a.vertices[j],q=b.vertices[j],start=vehiclePoint(p,x,y,0);
       for(float t:{.125f,.5f,.75f,1.f}){
          V at=vehiclePoint(mix(p,q,t),x,y,t);
          if(!std::isfinite(at.x+at.y+at.z))return false;
          worst=fmaxf(worst,len(at-start)*x.units);
          checks++;
       }
    }
 }
 printf("Checked %d paint samples, maximum reprojection drift %.4f mm\n",checks,1000*worst);
 return checks>0&&worst<.001f;
}
struct TrafficCheck{
 struct Contact {float gap=1.e7f,time=0;};
 std::array<Contact,5> closest;
 std::map<int,Extent> previous;
 int checks=0;
 Mesh m;
 void inspect(float t,V eye,const Extent* sweep){
   std::map<int,Extent> active;
   for(int k=-10;k<=12;k++)for(int l=0;l<4;l++){
     if(fabsf(1450+62*k-eye.y)>155)continue;
     lane(t,eye,k,l,[&](const LaneCar& q){
        if(len(q.p-eye)>125)return;
        int id=((k+12)*4+l)*146+q.id;
        m.vertices.clear();m.faces.clear();m.paint.clear();
        q.draw(m);Extent e;
        for(V p:m.vertices)e.include(p);
        active[id]=e;
        auto prev=previous.find(id);
        if(prev!=previous.end()){
           e.include(prev->second.lo);e.include(prev->second.hi);
        }
        for(int j=0;j<5;j++){
           float d=e.gap(sweep[j]);
           if(d<closest[j].gap)closest[j]={d,t};
        }
        checks++;
     });
   }
   previous.swap(active);
 }
};
static bool checkOvertaking(){
 float closest=1e9f,at=0,widest=0,worst=0;
 int run=0,best=0,first=0;
 for(int i=53*24;i<=57*24;i++){
   float t=i/24.f,open=exposureTime(t,1)-exposureTime(t,0);
   Mesh a,b;
   size_t offsets[5];
   featuredFlight(a,t,offsets);
   featuredFlight(b,t+1/48.f);
   Cam lens=view(t),next=view(t+1/48.f);
   const VehiclePaint& red=a.paint[0];
   auto screen=[](Cam c,V p){
     V d=p-c.o;float depth=fmaxf(.05f,dot(d,c.f));
     return v(960*dot(d,c.r)/dot(c.r,c.r)/depth,540*dot(d,c.u)/dot(c.u,c.u)/depth,depth);
   };
   int side=0,seen=0;
   float smear=0,left=1e9f,right=-1e9f;
   for(size_t j=0;j<offsets[1];j++){
     float gap=len(a.vertices[j]-lens.o);
     if(gap<closest){closest=gap;at=t;}
     if(dot(a.vertices[j]-red.frame.o,red.frame.r)>-.8f*red.units)continue;
     side++;
     V p=screen(lens,a.vertices[j]);
     if(p.z<.5f||fabsf(p.x)>960||fabsf(p.y)>540)continue;
     V q=screen(next,b.vertices[j]);
     seen++;smear+=hypotf(q.x-p.x,q.y-p.y)*open;
     left=fminf(left,p.x);right=fmaxf(right,p.x);
   }
   bool clear=seen>.9f*side&&right-left>90&&smear/seen<12;
   run=clear?run+1:0;
   if(clear){widest=fmaxf(widest,right-left);worst=fmaxf(worst,smear/seen);}
   if(run>best){best=run;first=i-run+1;}
 }
 printf("Red courier clears the lens by %.2f m at %.3f s, its side is whole for %d frames from %d, up to %.0f px wide with %.1f px of blur\n",
        closest,at,best,first,widest,worst);
 return closest>2.5f&&closest<4.5f&&best>=20&&widest>400;
}
int main(){
 Mesh m;
 TrafficCheck trafficCheck;
 bool safe=checkPaint();
 Extent prev[5];
 struct Track {
   std::vector<Extent> samples; Extent whole;
   float gap=1.e6f,at=0;
   int count=0;
   void append(Extent now){
     samples.push_back(now);
     whole.include(now.lo);whole.include(now.hi);
   }
 } track[5];
 float nearest[5][5]={},when[5][5]={};
 for(auto& row:nearest)for(float& d:row)d=1.e8f;
 for(int i=44*48;i<=81*48;i++){
   float t=i/48.f;
   Extent lens;lens.include(view(t).o);track[4].append(lens);
   m.vertices.clear();m.faces.clear();m.paint.clear();
   size_t offsets[5];featuredFlight(m,t,offsets);
   Extent b[5];b[4].include(view(t).o);
   for(int k=0;k<4;k++)for(size_t n=offsets[k];n<offsets[k+1];n++)b[k].include(m.vertices[n]);
   Extent sweep[5];
   for(int k=0;k<5;k++){
      sweep[k]=b[k];
      if(i>44*48){sweep[k].include(prev[k].lo);sweep[k].include(prev[k].hi);}
      prev[k]=b[k];
   }
   trafficCheck.inspect(t,view(t).o,sweep);
   if(t<50||t>78)continue;
   for(int k=0;k<4;k++)track[k].append(b[k]);
   for(int a=0;a<4;a++)for(int j=a+1;j<5;j++){
     float g=b[a].gap(b[j]);
     if(g<nearest[a][j]){nearest[a][j]=g;when[a][j]=t;}
   }
 }
 if(!checkOvertaking())safe=false;
 const char* names[]={"express courier","tug","overtaking courier","carrier","camera"};
 printf("%d sweeps against passing traffic within 125 m of camera\n",trafficCheck.checks);
 for(int j=0;j<5;j++){
   auto c=trafficCheck.closest[j];
   printf("%s / nearby traffic  %.3f m at %.3f s\n",names[j],c.gap,c.time);
   if(c.gap<=0||c.time==0)safe=false;
 }
 Mesh city;Params params{};district(city,params,true);
 for(int j=0;j<5;j++){
   Track& tr=track[j];int first=(j==4?44:50)*48;
   for(size_t n=0;n<city.vertices.size();n+=3){
     Extent b;
     for(int k=0;k<3;k++)b.include(city.vertices[n+k]);
     float coarse=b.gap(tr.whole);
     if(coarse>=tr.gap)continue;
     tr.count++;
     for(size_t i=1;i<tr.samples.size();i++){
       Extent sweep=tr.samples[i];
       sweep.include(tr.samples[i-1].lo);sweep.include(tr.samples[i-1].hi);
       float g=sweep.gap(b);
       if(g<tr.gap){tr.gap=g;tr.at=(first+i)/48.f;}
     }
   }
   printf("%s / district  swept bounds separation %.2f m at %.3f s (%d candidate triangles)\n",
          names[j],tr.gap,tr.at,tr.count);
   if(tr.gap<=0||!tr.count)safe=false;
 }
 for(int i=0;i<4;i++)for(int j=i+1;j<5;j++){
   printf("%s / %s  minimum bounds separation %.2f m at %.3f s\n",names[i],names[j],nearest[i][j],when[i][j]);
   if(nearest[i][j]<=0)safe=false;
 }
 return safe?0:1;
}
