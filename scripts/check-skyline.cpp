#include "../src/world.h"
#include <algorithm>
#include <cstdio>
#include <mutex>
#include <map>
#include <set>
#include <stdexcept>
#include <thread>
namespace {
using namespace skytower;
constexpr float neighbourhood=400,avenueWall=174;
struct Lot{int k,j,lod,kind;V base;float r,h;Dice dice;Pick plot;};
void require(bool pass,const char* why){if(!pass)throw std::runtime_error(why);}
std::vector<Lot> cityLots(){
 std::vector<Lot> lots;
 districtLots(liftZ(),[&](int k,int j,V base,float r,float h,Dice building,int lod,Dice,float,float,float){
   if(lod>1||isPostOffice(k,j))return;
   Address where=address(building);
   require(where.known&&where.k==k&&where.j==j,"A lot's dice no longer lead back to its address");
   Dice d=building;
   float age;
   int style=cityworks::buildingStyle(base,d,age);
   Pick plot=assigned(where);
   lots.push_back({k,j,lod,cityworks::family(base,h,style,lod,plot),base,r,h,building,plot});
 });
 return lots;
}
void codes(){
 for(U skin=0;skin<skins;skin++)for(U palette=0;palette<palettes;palette++)for(U key=0;key<4096;key+=7){
   Finish f=unpack(pack({skin,palette,key}));
   require(f.skin==skin&&f.palette==palette&&f.key==key,"Skyline finish changes in its float");
 }
}
void variety(const std::vector<Lot>& lots){
 std::map<int,int> count;
 float closest=1e9f;
 for(size_t a=0;a<lots.size();a++){
   count[lots[a].kind]++;
   for(size_t b=a+1;b<lots.size();b++){
     if(lots[a].kind!=lots[b].kind)continue;
     closest=fminf(closest,hypotf(lots[a].base.x-lots[b].base.x,lots[a].base.z-lots[b].base.z));
   }
 }
 printf("%zu lots, %zu families, nearest pair of one family %.0f m\n",lots.size(),count.size(),closest);
 for(int type=0;type<types;type++)require(count[type]>40,"A tower type almost disappeared");
 require(closest>neighbourhood,"Two neighbours share a family");
}
struct Fit{float mast=-1e9f,under=1e9f,inner=1e9f,spread=0;size_t faces[2]={};const char* fault=nullptr;};
Fit fit(const std::vector<Lot>& lots,int type){
 Fit r;
 for(const Lot& lot:lots){
   if(lot.kind!=type)continue;
   Mesh m;
   m.seed=.37f;
   cityworks::highrise(m,lot.base,lot.r,lot.h,lot.dice,lot.lod);
   if(m.seed!=.37f)r.fault="A tower leaves its seed behind";
   r.faces[lot.lod]=std::max(r.faces[lot.lod],m.faces.size());
   for(const Face& f:m.faces)if(!(len(f.normal)>.99f))r.fault="Degenerate triangle in a skyline tower";
   float top=-1e9f;
   for(V q:m.vertices){
     if(!std::isfinite(q.x+q.y+q.z))r.fault="Bad vertex in a skyline tower";
     top=fmaxf(top,q.y-lot.base.y);
     r.spread=fmaxf(r.spread,hypotf(q.x-lot.base.x,q.z-lot.base.z)/lot.r);
     r.inner=fminf(r.inner,fabsf(q.x)*(q.x*lot.base.x>0?1:-1));
   }
   r.mast=fmaxf(r.mast,(top-lot.h)/lot.r);
   r.under=fminf(r.under,top/lot.h);
 }
 return r;
}
void envelope(const std::vector<Lot>& lots){
 static const char* names[]={"lattice","gardens","bundle","sail","belfry","waterworks","mooring","observatory","portal","organ","solar","mast","crystal"};
 Fit all[types];
 std::vector<std::thread> pool;
 for(int type=0;type<types;type++)pool.emplace_back([&,type]{all[type]=fit(lots,type);});
 for(auto& t:pool)t.join();
 for(int type=0;type<types;type++){
   const Fit& r=all[type];
   printf("%-12s mast up to %.2f r, lowest top %.3f of its height, inner %.1f m, spread %.2f r, most %zu and %zu triangles\n",
      names[type],r.mast,r.under,r.inner,r.spread,r.faces[0],r.faces[1]);
 }
 for(const Fit& r:all){
   require(!r.fault,r.fault?r.fault:"");
   require(r.mast<1.3f&&r.under>.99f,"A skyline tower misses its given height");
   require(r.inner>avenueWall,"A skyline tower reaches into the avenue");
   require(r.spread<1.75f,"A skyline tower leaves its lot");
   require(r.faces[0]<26000&&r.faces[1]<9000,"Review the geometry budget of a skyline tower");
 }
}
bool blocked(const Mesh& m,V o,V to){
 V d=to-o;
 for(size_t f=0;f<m.faces.size();f++){
   V a=m.vertices[3*f],e=m.vertices[3*f+1]-a,g=m.vertices[3*f+2]-a,q=cross(d,g);
   float det=dot(e,q);
   if(fabsf(det)<1e-6f)continue;
   V s=o-a,w=cross(s,e);
   float u=dot(s,q)/det,t=dot(d,w)/det,l=dot(g,w)/det;
   if(u>=0&&t>=0&&u+t<=1&&l>0&&l<1)return true;
 }
 return false;
}
void spans(const std::vector<Lot>& lots){
 auto find=[&](int k,int j)->const Lot&{
   for(const Lot& lot:lots)if(lot.k==k&&lot.j==j)return lot;
   throw std::runtime_error("A sky bridge lost one of its towers");
 };
 for(const Link& link:links){
   const Lot* ends[2]={&find(link.k0,link.j0),&find(link.k1,link.j1)};
   V middle=(ends[0]->base+ends[1]->base)*.5f;
   float open=0;
   for(const Lot* lot:ends){
     Mesh m;
     cityworks::highrise(m,lot->base,lot->r,lot->h,lot->dice,lot->lod);
     V from=v(middle.x,link.y+9,middle.z),to=v(lot->base.x,link.y+9,lot->base.z);
     require(blocked(m,from,to),"A sky bridge ends in the air");
     float reach=0,step=.01f;
     while(reach<1&&!blocked(m,from,mix(from,to,reach+step)))reach+=step;
     open+=reach*len(to-from);
   }
   printf("Bridge (%d,%d) to (%d,%d) at %.0f m crosses %.0f m\n",link.k0,link.j0,link.k1,link.j1,link.y,open);
   require(open>20&&open<330,"Review the length of a sky bridge");
 }
}
void budget(const std::vector<Lot>& lots){
 size_t total=0;
 std::mutex gate;
 std::vector<std::thread> pool;
 for(size_t part=0;part<8;part++)pool.emplace_back([&,part]{
   size_t own=0;
   for(size_t i=part;i<lots.size();i+=8){
     Mesh m;
     cityworks::highrise(m,lots[i].base,lots[i].r,lots[i].h,lots[i].dice,lots[i].lod);
     own+=m.faces.size();
   }
   std::lock_guard<std::mutex> hold(gate);
   total+=own;
 });
 for(auto& t:pool)t.join();
 printf("Skyline %zu triangles\n",total);
 require(total>3000000&&total<6500000,"Review the geometry budget of the skyline");
}
}
int main()try{
 codes();
 const std::vector<Lot> lots=cityLots();
 variety(lots);
 envelope(lots);
 spans(lots);
 budget(lots);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
