#include "../src/world.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <stdexcept>
#include <thread>
namespace {
constexpr float vehicleReach=46.5f,towerFace=61;
void require(bool pass,const char* why){if(!pass)throw std::runtime_error(why);}
void codes(){
 for(U order=0;order<avenue::lotOrders;order++)for(U tone=0;tone<32;tone++)for(U key=0;key<1024;key+=11){
   auto s=avenue::unpack(avenue::pack({order,tone,key}));
   require(s.order==order&&s.tone==tone&&s.key==key,"Tower code changes in its float");
 }
}
void alignment(){
 float worst=0;
 for(U order=0;order<avenue::lotOrders;order++)for(int side:{-1,1})for(int lot:{-23,-1,4}){
   Mesh m;
   avenue::Mason hand{m,side,liftZ()+120.f*lot,order,Dice{941},true,false};
   auto o=avenue::Outline::block(-55,48,-52,52);
   hand.fins(o,1700,1760,hand.g.bay,0,.3f,.2f,.4f,AVENUE_METAL);
   for(size_t f=0;f+1<m.faces.size();f+=6){
     V n=m.faces[f].normal,mid=rgb(0);
     for(int k=0;k<6;k++)mid=mid+m.vertices[3*f+k]/6.f;
     if(dot(mid-v(side*116.f,mid.y,hand.place.centre.z),n)<0)n=-n;
     float bay=avenue::along(avenue::plot(mid,liftZ()),n)/hand.g.bay;
     worst=fmaxf(worst,fabsf(bay-roundf(bay))*hand.g.bay);
   }
 }
 printf("Mullions meet the shader's bays within %.2f mm\n",1000*worst);
 require(worst<.004f,"Mesh and shader disagree on the bays");
}
void uptownFrame(){
 float worst=0;
 for(int k:{-1,1})for(int j:{-3,-2})for(float yaw:{0.f,PI*.5f,PI}){
   avenue::Site where=avenue::block(k,j);
   V ax=v(cosf(where.yaw),0,-sinf(where.yaw)),az=cross(ax,Y);
   V n=v(sinf(yaw),0,cosf(yaw)),q=n*125+v(n.z,0,-n.x)*(7*avenue::grid(avenue::REGISTRY).bay)+Y*2200;
   V world=where.centre+ax*q.x+az*q.z+Y*q.y;
   require(avenue::site(world,liftZ()).yaw==where.yaw,"A point on a civic block finds another site");
   worst=fmaxf(worst,fabsf(avenue::along(avenue::plot(world,liftZ()),n)-21));
 }
 printf("Civic bays agree within %.2f mm\n",1000*worst);
 require(worst<.004f,"Mesh and shader disagree on the civic bays");
}
void sites(){
 std::set<std::pair<int,U>> seen;
 for(int lot=-45;lot<=10;lot++)for(int side:{-1,1}){
   U order=avenue::orderOf(side,lot);
   require(order<avenue::lotOrders,"Unknown tower order");
   if(lot<-24||lot>6||(lot>-10&&lot<-1))continue;
   require(order!=avenue::orderOf(side,lot+1)||lot==-11||lot==6,"Two neighbours share an order");
   require(order!=avenue::orderOf(-side,lot),"Opposite towers share an order");
 }
}
void envelope(){
 struct Result{float inner=1e9f,outer=0,along=0,rise=-1e9f,foot=1e9f,face=1e9f;size_t worst=0;const char* fault=nullptr;};
 Result all[avenue::lotOrders];
 std::vector<std::thread> pool;
 for(U order=0;order<avenue::lotOrders;order++)pool.emplace_back([&,order]{
   Result& r=all[order];
   for(int side:{-1,1})for(int lot=-45;lot<=10;lot++){
     if(avenue::orderOf(side,lot)!=order)continue;
     for(float height:{157.f,331.f,642.f,1015.f,1364.f}){
       Mesh m;
       V base=v(116.f*side,1673,liftZ()+120.f*lot);
       avenue::tower(m,base,height);
       r.worst=std::max(r.worst,m.faces.size());
       for(auto& f:m.faces)if(!(len(f.normal)>.99f))r.fault="Degenerate triangle in avenue tower";
       for(V q:m.vertices){
         if(!std::isfinite(q.x+q.y+q.z))r.fault="Bad vertex in avenue tower";
         r.inner=fminf(r.inner,q.x*side);r.outer=fmaxf(r.outer,q.x*side);
         r.along=fmaxf(r.along,fabsf(q.z-base.z));
         r.rise=fmaxf(r.rise,q.y-base.y-height);r.foot=fminf(r.foot,q.y-base.y);
         if(q.y<base.y+60)r.face=fminf(r.face,q.x*side);
       }
     }
   }
 });
 for(auto& t:pool)t.join();
 for(U order=0;order<avenue::lotOrders;order++){
   auto& r=all[order];
   printf("Order %u: inner %.2f m, foot face %.2f m, outer %.2f m, half length %.2f m, over top %.2f m, below foot %.2f m, most %zu triangles\n",
      order,r.inner,r.face,r.outer,r.along,r.rise,r.foot,r.worst);
   require(!r.fault,r.fault?r.fault:"");
   require(r.inner>vehicleReach,"Tower reaches into the traffic");
   require(r.face>towerFace-5&&r.face<towerFace+4,"Tower face left the berths");
   require(r.along<64,"Tower leaves its lot");
   require(r.rise<2.5f&&r.rise>-1.5f,"Tower misses its given height");
   require(r.foot>-3,"Tower cuts through the ledge below");
   require(r.worst<360000,"Review the geometry budget of one tower");
 }
}
void budget(){
 Mesh m;
 street(m,liftZ()-5400,liftZ()+1260);
 std::map<int,size_t> share;
 size_t total=0,walls=0;
 for(auto& f:m.faces){
   walls+=canyon::surface(f.mat);
   if(avenue::surface(f.mat)){share[f.mat-AVENUE_ROOM]++;total++;}
 }
 size_t street=m.faces.size()-walls;
 printf("Avenue %zu triangles in the street beside the canyon walls, %zu in tower materials\n",street,total);
 for(auto [mat,count]:share)printf("  material %d: %zu\n",mat,count);
 require(total>1500000&&street<8200000,"Review the geometry budget of the avenue");
}
}
int main()try{
 codes();
 alignment();
 uptownFrame();
 sites();
 std::thread whole;
 std::string fault;
 whole=std::thread([&]{try{budget();}catch(const std::exception& e){fault=e.what();}});
 try{envelope();}catch(...){whole.join();throw;}
 whole.join();
 if(!fault.empty())throw std::runtime_error(fault);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
