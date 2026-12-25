#include "../src/world.h"
#include <cstdio>
#include <stdexcept>
#include <algorithm>
#include <map>
#include <tuple>

namespace {
struct Bounds{
 V lo=rgb(1.e8f),hi=rgb(-1.e8f);
 void add(V p){
   lo=v(fminf(lo.x,p.x),fminf(lo.y,p.y),fminf(lo.z,p.z));
   hi=v(fmaxf(hi.x,p.x),fmaxf(hi.y,p.y),fmaxf(hi.z,p.z));
 }
 void add(const Mesh& mesh){for(V p:mesh.vertices)add(p);}
 float separation(const Bounds& b)const{
   V a=lo-b.hi,c=b.lo-hi;
   return fmaxf(fmaxf(a.x,c.x),fmaxf(fmaxf(a.y,c.y),fmaxf(a.z,c.z)));
 }
};
void require(bool test,const char* why){if(!test)throw std::runtime_error(why);}
struct Visit{
 float distance=1.e7f,time=0;
 LaneCar car{};
};
}
int main()try{
 int lenses=0;
 for(int hand:{-1,1})for(int seed=0;seed<64;seed++){
    Mesh sample;
    passage::Front q{sample,hand,0,Dice{15},X*float(hand)};
    lifts::washLights(q,48,90,0,hash32(seed));
    std::vector<Bounds> pieces;
    std::vector<bool> supported;
    for(size_t j=0;j<sample.faces.size();j+=12){
       Bounds part;
       for(size_t k=j*3;k<j*3+36;k++)part.add(sample.vertices.at(k));
       pieces.push_back(part);
       supported.push_back(hand>0?part.hi.x>=48:part.lo.x<=-48);
       if(sample.faces[j].mat==SERVICE_LENS){
          require(j>=12&&sample.faces[j-12].mat==INK,"Missing light housing");
          require(pieces[pieces.size()-2].separation(part)<0,"Unseated lens");
          lenses++;
       }
    }
    for(size_t pass=0;pass<pieces.size();pass++)for(size_t i=0;i<pieces.size();i++)if(!supported[i]){
       for(size_t j=0;j<pieces.size();j++)
          if(supported[j]&&pieces[i].separation(pieces[j])<=0){supported[i]=true;break;}
    }
    for(bool attached:supported)require(attached,"Floating component at a wash light");
 }
 require(lenses>=256&&lenses<=384,"Wrong number of lamps");
 printf("Checked %d light housings on the facing walls\n",lenses);
 for(int i=0;i<4;i++){
   const auto& mesh=localfleet::asset(i);
   require(mesh.faces.size()>150,"Missing undertray");
   for(auto f:mesh.faces)
     require(std::isfinite(f.normal.x)&&len(f.normal)>.99f,"Collapsed vehicle panel");
   printf("Lower chassis %d has %zu triangles\n",i,mesh.faces.size());
 }
 Bounds liftsRange[2],axis;
 axis.add(v(-1,46,-1));axis.add(v(1,2700,1));
 for(int s:{-1,1}){
   Mesh m;lifts::car(m,s,99);
   V centre=lifts::cabin(s,99);
   auto& b=liftsRange[s>0];
   for(V p:m.vertices)for(float y:{124.f,702.f})b.add(p+Y*(y-centre.y));
 }
 Mesh districtMesh;Params params{};district(districtMesh,params);
 float gap=1.e6f,cabinGap=1.e6f;
 V point{};
 for(size_t j=0;j<districtMesh.vertices.size();j+=3){
    Bounds tri;
    for(int k=0;k<3;k++)tri.add(districtMesh.vertices[j+k]);
    if(tri.lo.y>2790||tri.hi.y<43||tri.lo.z>90||tri.hi.z<-44)continue;
    gap=fminf(gap,tri.separation(axis));
    for(auto car:liftsRange){
      float g=tri.separation(car);
      if(g<cabinGap){point=tri.lo;cabinGap=g;}
    }
 }
 printf("Ascent shaft margin %.3f m, rail clearance %.4f m near %.2f %.2f %.2f\n",
         gap,cabinGap,point.x,point.y,point.z);
 bool clear=gap>5&&fabsf(cabinGap)<.0001f;
 std::map<std::tuple<int,int,int>,Visit> visits;
 float vehicleGap=1.e6f;
 Bounds previousCamera;
 using Key=std::tuple<int,int,int>;
 std::map<Key,Bounds> previous;
 for(int i=98*48;i<=105*48;i++){
   float t=i/48.f;V eye=view(t).o;
   Bounds lens=previousCamera;lens.add(eye);
   std::map<Key,Bounds> active;
   previousCamera=Bounds{};previousCamera.add(eye);
   for(int k=-10;k<=12;k++)for(int l=0;l<4;l++){
     if(fabsf(1450+62*k-eye.y)>150)continue;
     lane(t,eye,k,l,[&](const LaneCar& q){
       float d=len(q.p-eye);
       if(d>112)return;
       auto& r=visits[{k,l,q.id}];
       if(d<r.distance)r={d,t,q};
       if(d>82)return;
       Bounds b;Mesh m;q.draw(m);b.add(m);
       Key key{k,l,q.id};active[key]=b;
       auto last=previous.find(key);
       if(last==previous.end()){
         require(d>58,"Vehicle appeared inside near field");
         return;
       }
       b.add(last->second.lo);b.add(last->second.hi);
       vehicleGap=fminf(vehicleGap,b.separation(lens));
     });
   }
   previous.swap(active);
 }
 printf("Conservative vehicle gap %.3f m\n",vehicleGap);
 for(auto& entry:visits){
   auto r=entry.second;
   if(r.distance<25){
     auto& q=r.car;
     printf("t %.3f distance %.2f lane %d %d id %d, x %+.1f z %+.1f %s\n",r.time,r.distance,
        q.level,q.lane,q.id,q.p.x,q.p.z,q.cargo?"commercial":"passenger");
   }
 }
 require(clear,"Obstruction in the ascent");
 require(vehicleGap>0,"Traffic crosses the lens");
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
