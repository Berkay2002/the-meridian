#include "../src/view.h"
#include "../src/cloud_track.h"
#include "../src/depths.h"
#include "../src/cavern.h"
#include <cstdio>
#include <stdexcept>
#include <string>

namespace {
using namespace cavern;
void require(bool ok,const std::string& why){if(!ok)throw std::runtime_error(why);}
constexpr const char* names[HULLS]={"scooters","tug","barge","prison transport","scavenger","pod","gondola","bucket","patrol"};
constexpr float spill=1.1f,ropes=1.45f,chains=1.85f,alike=.2f,foothold=.35f,tallest=4.2f,brink=.5f,cabinDrop=7.2f/1.15f,cabinHalf=3.4f/1.15f;

struct Reach{V low=rgb(1e9f),high=rgb(-1e9f);float beside=0;};
Reach reachOf(const Mesh& m){
 Reach r;
 for(V p:m.vertices){
   r.low=v(fminf(r.low.x,p.x),fminf(r.low.y,p.y),fminf(r.low.z,p.z));
   r.high=v(fmaxf(r.high.x,p.x),fmaxf(r.high.y,p.y),fmaxf(r.high.z,p.z));
   r.beside=fmaxf(r.beside,fmaxf(fabsf(p.x),fabsf(p.z)));
 }
 return r;
}
void fits(const Reach& r,int kind){
 bool hangs=kind==GONDOLA||kind==BUCKET;
 float half=hangs?cabinHalf:hullHalf[kind],centre=hangs?-cabinDrop:0;
 require(r.beside<spill*half,std::string("A hull is wider than the space its lane keeps free: ")+names[kind]);
 require(hangs||r.high.y<spill*half,std::string("A hull is higher than the space its lane keeps free: ")+names[kind]);
 require(centre-r.low.y<(hangs?chains:ropes)*half,std::string("A hull hangs below the space its lane keeps free: ")+names[kind]);
}

void hullsKeepTheirSize(){
 for(int k=0;k<HULLS;k++){
   Craftwork fine=craftwork(k,true),plain=craftwork(k,false);
   Reach a=reachOf(fine.body),b=reachOf(plain.body);
   V low=a.low-b.low,high=a.high-b.high;low.y=0;
   float apart=fmaxf(len(low),len(high))/fine.half;
   printf("%-16s %5zu and %4zu triangles, %4.1f m to the side, %5.1f to %4.1f high, the two differ by %.2f\n",names[k],fine.body.faces.size(),plain.body.faces.size(),a.beside,a.low.y,a.high.y,apart);
   fits(a,k);fits(b,k);
   require(apart<alike,std::string("The hull changes its outline with distance: ")+names[k]);
 }
}

void walkersStandOnTheBridge(){
 const Crossing& c=highRoads[0];
 V along=c.b-c.a,flat=unit(v(along.x,0,along.z)),side=unit(cross(Y,flat));
 float span=hypotf(along.x,along.z);
 size_t count=0;float lowest=0,highest=0;
 for(float film=100;film<=122;film+=.25f){
   Mesh m;stroll(m,film);
   require(!count||m.faces.size()==count,"The number of walkers changes");
   count=m.faces.size();
   for(V p:m.vertices){
     V from=p-c.a;float t=sat(dot(v(from.x,0,from.z),flat)/span),up=p.y-deckAt(c,t).y;
     lowest=fminf(lowest,up);highest=fmaxf(highest,up);
     require(fabsf(dot(from,side))<.5f*c.wide+brink,"Someone walks beside the bridge");
   }
 }
 printf("%zu triangles of walkers, %.2f to %.2f m above the deck of the bridge\n",count,lowest,highest);
 require(lowest>-foothold&&highest<tallest,"Someone walks above or below the bridge");
}
}

int main(){
 try{hullsKeepTheirSize();walkersStandOnTheBridge();puts("The silhouettes of the cavern hold");}
 catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
}
