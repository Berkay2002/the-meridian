#include "../src/belt.h"
#include "../src/view.h"
#include <cstdio>
#include <cstring>
namespace {
constexpr size_t budget=1500000;
float altitude(V p){return p.y-survey::curved(p,0).y;}
U checksum(const Mesh& m,size_t first){
 U h=2166136261u;
 for(size_t i=3*first;i<m.vertices.size();i++){
   U word[3];std::memcpy(word,&m.vertices[i],sizeof word);
   for(U w:word)h=(h^w)*16777619u;
 }
 return h;
}
Mesh added(const Mesh& m,size_t first){
 Mesh part;
 part.vertices.assign(m.vertices.begin()+3*first,m.vertices.end());
 part.faces.assign(m.faces.begin()+first,m.faces.end());
 return part;
}
bool checkFaces(const Mesh& part){
 for(size_t i=0;i<part.faces.size();i++){
   const Face& f=part.faces[i];
   bool finite=true;
   for(int k=0;k<3;k++){V p=part.vertices[3*i+k];finite&=bool(std::isfinite(p.x+p.y+p.z));}
   if(!finite||!(fabsf(len(f.normal)-1)<.01f)||f.mat<TOWN_STONE||f.mat>TOWN_EDGE||f.seed<0||f.seed>1){
     printf("Face %zu has material %u, seed %.3f, normal %.3f\n",i,U(f.mat),f.seed,len(f.normal));
     return false;
   }
 }
 return true;
}
bool checkBody(const Mesh& city){
 float corridor=1.e7f,freight=1.e7f,station=1.e7f,axis=1.e7f,way=1.e7f,inner=1.e7f,crossing=0,summit=0;
 for(size_t i=0;i<city.faces.size();i++){
   const Face& f=city.faces[i];
   for(int k=0;k<3;k++){
     V p=city.vertices[3*i+k];
     float h=altitude(p);
     summit=fmaxf(summit,h);
     if(p.z>-4000&&p.z<600)crossing=fmaxf(crossing,h);
     if(f.mat!=TOWN_ROOF||f.normal.y<.9f)continue;
     V q=survey::chart(p);
     corridor=fminf(corridor,survey::corridor(q));
     freight=fminf(freight,survey::freightClear(q));
     station=fminf(station,survey::stationYard(q));
     way=fminf(way,survey::wayGap(p));
     inner=fminf(inner,outskirts::ring(p));
     if(outskirts::landmarkGap(p)>0)axis=fminf(axis,fabsf(p.x));
   }
 }
 printf("Far city triangles %zu, highest %.0f m, %.0f m under the flight crossing\n",city.faces.size(),summit,crossing);
 printf("Smallest gap: main lines %.0f m, freight cuts %.0f m, station %.0f m, ways %.0f m, old town %.0f m, axis %.0f m\n",
        corridor,freight,station,way,inner,axis);
 float sky=1.e7f;
 for(int j=0;j<=1440;j++){
   V eye=view(j*.1).o;
   if(outskirts::planned(eye))sky=fminf(sky,altitude(eye)-summit);
 }
 printf("Camera above the highest roof %.0f m\n",sky);
 return city.faces.size()<budget&&crossing<2250&&corridor>0&&freight>0&&station>0&&way>0&&inner>-60&&axis>200&&sky>800;
}
bool checkPlan(const outskirts::Taken& older,const outskirts::Taken& city){
 size_t land=0,built=0,shared=0,avenue=0,blocked=0;
 for(int j=0;j<outskirts::Taken::width;j++)for(int i=0;i<outskirts::Taken::width;i++){
   V p=city.centre(i,j);
   bool house=city.at(p);
   shared+=house&&older.at(p);
   if(!outskirts::open(p,100)||older.at(p))continue;
   float edge=survey::quarter(p.x,p.z).edge;
   if(edge<outskirts::boulevardHalf-70){avenue++;blocked+=house;}
   else if(hypotf(p.x,p.z)<24000&&p.z>0){land++;built+=house;}
 }
 float cover=float(built)/land;
 printf("Boulevard samples %zu, blocked %zu. Built share of the inner blocks %.3f. Cells shared with older buildings %zu\n",avenue,blocked,cover,shared);
 return avenue>4000&&blocked==0&&cover>.4f&&cover<.8f&&shared<20;
}
bool checkHall(const Mesh& hall,const outskirts::Taken& older,const outskirts::Taken& blocks){
 namespace spur=survey::spur;
 auto sheltered=[](V b){return b.x<-10100&&fabsf(b.z)<spur::width(b.x)+90;};
 float summit=0,lines=1.e7f,widest=0,headroom=1.e7f;
 for(V p:hall.vertices){
   summit=fmaxf(summit,altitude(p));
   V q=survey::chart(p),b=spur::coordinates(q);
   if(sheltered(b)&&fabsf(b.z)<spur::width(b.x)-40)headroom=fminf(headroom,spur::deck(b.x)-398-altitude(p));
   for(int k=0;k<4;k++)
     lines=fminf(lines,fabsf(survey::longitudinal(k)?q.x-survey::crossing(k,q.z):q.z-survey::crossing(k,q.x))-survey::gauge(k));
 }
 size_t shared=0,land=0,built=0,shade=0,housed=0;
 for(int j=0;j<outskirts::Taken::width;j++)for(int i=0;i<outskirts::Taken::width;i++){
   V p=blocks.centre(i,j);
   V q=survey::chart(p),b=spur::coordinates(q);
   bool under=sheltered(b);
   shared+=blocks.at(p)&&older.at(p)&&!under;
   if(under&&b.x>-43000&&b.x<-10600&&fabsf(b.z)<spur::width(b.x)-60&&fabsf(b.z)>spur::width(b.x)-1100){shade++;housed+=blocks.at(p);}
   if(spur::clear(q)>0||spur::coordinates(q).x<-15000||older.at(p))continue;
   land++;built+=blocks.at(p);
   float bare=1.e7f;
   for(int b=-9;b<=9;b++)for(int a=-9;a<=9;a++){
     V spot=p+v(a*outskirts::Taken::cell,0,b*outskirts::Taken::cell);
     if(older.at(spot)||blocks.at(spot)||spur::clear(survey::chart(spot))>0)bare=fminf(bare,hypotf(spot.x-p.x,spot.z-p.z));
   }
   widest=fmaxf(widest,bare);
 }
 float cover=float(built)/land;
 printf("Hall quarter triangles %zu, highest %.0f m, %.0f m from the main lines, built share %.3f, widest bare circle %.0f m, shared cells %zu\n",
        hall.faces.size(),summit,lines,cover,widest,shared);
 float covered=float(housed)/shade;
 printf("Under the viaduct: built share %.3f, headroom %.0f m\n",covered,headroom);
 return covered>.3f&&headroom>100&&summit<1500&&lines>0&&cover>.45f&&cover<.8f&&widest<360&&shared<20;
}
int inspect(bool arriving){
 printf("%s belt\n",arriving?"Day":"Night");
 Mesh m;outerBelt(m,arriving);
 size_t first=m.faces.size();
 outskirts::Taken older{m};
 outskirts::city(m);
 Mesh city=added(m,first);
 U once=checksum(m,first);
 m.vertices.resize(3*first);m.faces.resize(first);
 outskirts::city(m);
 if(checksum(m,first)!=once){printf("The far city differs between two builds\n");return 2;}
 if(!checkFaces(city)||!checkBody(city))return 3;
 if(!checkPlan(older,outskirts::Taken{city}))return 4;
 survey::quarters(m);
 first=m.faces.size();
 V middle=outskirts::HallQuarter::middle();
 outskirts::Taken standing{m,middle};
 outskirts::hallside(m);
 Mesh hall=added(m,first);
 once=checksum(m,first);
 m.vertices.resize(3*first);m.faces.resize(first);
 outskirts::hallside(m);
 if(checksum(m,first)!=once){printf("The hall quarter differs between two builds\n");return 5;}
 if(!checkFaces(hall)||city.faces.size()+hall.faces.size()>budget)return 6;
 return checkHall(hall,standing,outskirts::Taken{hall,middle})?0:7;
}
}
int main(){
 for(bool arriving:{false,true})if(int fault=inspect(arriving))return fault;
 return 0;
}
