#include "../src/world.h"
#include <cstdio>
#include <stdexcept>
#include <map>
#include <set>

namespace {
void require(bool test,const char* why){if(!test)throw std::runtime_error(why);}
constexpr float oldOutline=26.9f;
struct Tally{
 size_t faces=0;
 std::map<U,size_t> finish;
 float reach=0,low=1e9f,high=-1e9f;
 explicit Tally(const Mesh& m):faces(m.faces.size()){
   for(const Face& f:m.faces){
     require(std::isfinite(f.normal.x)&&len(f.normal)>.99f,"Collapsed panel");
     ++finish[f.mat];
   }
   for(V p:m.vertices){
     require(std::isfinite(p.x+p.y+p.z),"Invalid vertex");
     reach=fmaxf(reach,hypotf(p.x,p.z));low=fminf(low,p.y);high=fmaxf(high,p.y);
   }
 }
 size_t of(U mat)const{auto at=finish.find(mat);return at==finish.end()?0:at->second;}
};
bool craftFinish(U mat){return mat==BODY||mat==WINDSCREEN||mat==TAIL||(mat>=CAB_UNDER&&mat<=CAB_LAMP);}
bool crownFinish(U mat){return mat==BEACON||(mat>=CROWN_GLASS&&mat<=CROWN_BAFFLE);}

void programme(){
 using namespace crown;
 for(int id=1;id<=4;id++){
   int previous=-rootCourses-2;
   for(int n=0;n<transfers&&transfer(id,n)<courses;n++){
     int cut=transfer(id,n);
     require(cut>previous+2,"Transfer floors leave no room for a district");
     require(use(id,cut)==Plant&&use(id,cut+1)==Lobby,"A transfer floor carries no sky lobby");
     require(use(id,cut-1)!=use(id,cut+2),"The building does not change use at a transfer floor");
     previous=cut;
   }
   int gardens=0,lifts=0,pylons=0;
   for(int k=0;k<flutes;k++){
     lifts+=liftBay(id,k);pylons+=pylon(id,k);
     if(liftBay(id,k))require(pylon(id,k)&&pylon(id,k+1),"Lift core without flanking columns");
   }
   require(lifts==2&&pylons==6,"Wrong number of lift cores or columns");
   for(int j=-rootCourses;j<courses;j++)for(int k=0;k<flutes;k++)if(garden(id,j,k)){
     ++gardens;
     require(use(id,j)==Office||use(id,j)==Home,"A garden cuts a transfer floor or a lobby");
     require(!liftBay(id,k),"A garden cuts a lift core");
     require(!garden(id,j,k+1)||!pylon(id,k+1),"A garden cuts a main column");
   }
   require(gardens>=20,"Missing sky gardens");
   for(int j=-rootCourses;j<courses;j++){
     float in=setback(id,float(j)),out=setback(id,j+.999f);
     require(in>=0&&out>=in&&out<=1,"Setback grows outward");
   }
   for(int j=-rootCourses;j<=courses;j++){
     float y=level(id,j);
     require(len(section(id,y)-axis(id,y))<.003f,"Window axis left the frame");
   }
 }
}
}
int main()try{
 programme();
 Mesh piers;
 for(int id=1;id<=4;id++){
   Mesh one;crown::pier(one,rgb(0),id);
   Tally t(one);
   std::vector<float> edge[2];
   for(auto& e:edge)e.assign(crown::courses-1,-1e6f);
   for(V p:one.vertices){
     if(p.y<crown::level(id,-crown::rootCourses)||p.y>crown::peak(id)-20)continue;
     V axis=crown::section(id,p.y),q=p-axis;
     bool pod=fabsf(p.y-crown::level(id,17))<130||fabsf(p.y-crown::level(id,24+(id%2)*2))<130;
     require(pod||hypotf(q.x,q.z/.91f)<crown::radius(id,p.y)+oldOutline,"A pier outgrew its outline");
     int j=int((p.y-crown::base)/(crown::peak(id)-crown::base)*crown::courses);
     if(j>=0&&j<crown::courses-1)for(int s:{0,1})
       edge[s][j]=fmaxf(edge[s][j],(s?q.x:-q.x)-crown::radius(id,p.y));
   }
   for(auto& e:edge)for(float reach:e)require(reach>12,"A pier lost the edge of its outline");
   for(U mat:{CROWN_GLASS,CROWN_PUBLIC,CROWN_GARDEN,CROWN_CORE,CROWN_BAFFLE,CROWN_FOLIAGE,CROWN_LENS})
     require(t.of(mat)>0,"A pier lost one of its uses");
   printf("Pier %d: %zu triangles, %zu lobby, %zu garden, %zu lift core\n",id,t.faces,
          t.of(CROWN_PUBLIC),t.of(CROWN_GARDEN),t.of(CROWN_CORE));
 }
 std::set<int> pads,sectors;
 for(int k=0;k<crown::landings;k++){
   pads.insert(crown::pad(k));sectors.insert(crown::sector(k));
   require(crown::pad(k)!=crown::pad((k+1)%crown::landings),"Neighbouring landings repeat");
   require(crown::sector(k)!=crown::sector((k+1)%crown::landings),"Neighbouring ring sectors repeat");
   require(crown::padScale(k)>.8f&&crown::padScale(k)<=1,"A landing outgrew its outline");
 }
 require(pads.size()==6&&sectors.size()==6,"Missing a kind of landing or ring sector");
 Mesh halo;crown::Halo{halo,rgb(0)}.build();
 Tally ring(halo);
 size_t vessel=0;
 for(auto& f:ring.finish){
   require(crownFinish(f.first)||craftFinish(f.first),"Unexpected ring finish");
   if(craftFinish(f.first))vessel+=f.second;
 }
 require(vessel>1500,"The landings have no craft");
 require(ring.of(CROWN_CREW)>1200,"The landings have no people");
 require(ring.reach<713.01f,"The ring grew past its old outline");
 for(int id=1;id<=4;id++){
   Mesh joint;crown::Halo{joint,rgb(0)}.yoke(id);
   float inner=1e6f,outer=-1e6f;
   for(V p:joint.vertices){
     V c=crown::section(id,p.y);
     inner=fminf(inner,hypotf(p.x-c.x,p.z-c.z)-crown::radius(id,p.y));
     outer=fmaxf(outer,hypotf(p.x,p.z)-crown::ringRadius(atan2f(p.z,p.x)));
   }
   require(inner<0&&outer>-20,"A bracket does not join its pier to the ring");
   printf("Joint %d reaches %.1f m into the pier and %.1f m past the ring's centre line\n",id,-inner,outer);
 }
 Mesh whole;meridian(whole,rgb(0));
 Tally all(whole);
 require(all.high<6381,"A spire outgrew its outline");
 require(all.faces<1700000,"The landmark exceeds its triangle budget");
 size_t dimmedLamps=0;
 for(const Face& f:whole.faces)if(f.mat==CROWN_LENS){
   const float share=crown::dimming(f.seed);
   require(f.seed>=0&&share>.3f&&share<=1,"A lamp is brighter than its full power or almost out");
   dimmedLamps+=f.seed>=1;
 }
 require(dimmedLamps>4000,"The thin lamp lines are no longer widened and dimmed");
 for(float width=1.3f;width<crown::lampLine-.1f;width+=.1f)for(float tone:{0.f,.48f,.999f})
   require(fabsf(crown::dimming(crown::dimmed(tone,width))*crown::lampLine-width)<.1f,"A widened lamp line gives another amount of light");
 printf("Ring %zu triangles with %zu in parked craft. Whole landmark %zu triangles, reach %.1f m, top %.1f m\n",
        ring.faces,vessel,all.faces,all.reach,all.high);
 printf("%zu lamp triangles widened to %.1f m and dimmed to match\n",dimmedLamps,crown::lampLine);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
