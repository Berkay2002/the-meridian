#include "../src/view.h"
#include "../src/depths.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <stdexcept>
#include <thread>

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr int workers=10;
template<class F> void parallel(int count,F work){
 std::atomic<int> next{0};std::vector<std::thread> pool;
 for(int i=0;i<workers;i++)pool.emplace_back([&]{for(int k;(k=next++)<count;)work(k);});
 for(auto& worker:pool)worker.join();
}
struct Hit{float at;int face;};
Hit cast(const Mesh& m,V o,V d,float reach,bool glass=true){
 Hit hit{reach,-1};
 for(size_t i=0;i<m.faces.size();i++){
   if(!glass&&m.faces[i].mat==DEEP_GLASS)continue;
   V a=m.vertices[3*i],u=m.vertices[3*i+1]-a,w=m.vertices[3*i+2]-a,p=cross(d,w);
   float det=dot(u,p);
   if(fabsf(det)<1e-9f)continue;
   V q=o-a;
   float s=dot(q,p)/det;
   if(s<0||s>1)continue;
   V r=cross(q,u);
   float t=dot(d,r)/det,away=dot(w,r)/det;
   if(t<0||s+t>1||away<1e-3f||away>=hit.at)continue;
   hit={away,int(i)};
 }
 return hit;
}
float distance(const Mesh& m,V p,V& where){
 float least=1e9f;
 for(size_t i=0;i<m.faces.size();i++){
   const V* q=&m.vertices[3*i];
   V mid=(q[0]+q[1]+q[2])/3;
   float size=fmaxf(len(q[0]-mid),fmaxf(len(q[1]-mid),len(q[2]-mid)));
   if(len(p-mid)-size>=least)continue;
   V n=cross(q[1]-q[0],q[2]-q[0]);
   float area=dot(n,n);
   if(area>1e-14f){
     V on=p-n*(dot(p-q[0],n)/area);
     bool inside=true;
     for(int k=0;k<3;k++)inside&=dot(cross(q[(k+1)%3]-q[k],on-q[k]),n)>=0;
     if(inside&&len(p-on)<least){least=len(p-on);where=on;}
   }
   for(int k=0;k<3;k++){
     V e=q[(k+1)%3]-q[k],on=q[k]+e*sat(dot(p-q[k],e)/fmaxf(1e-12f,dot(e,e)));
     if(len(p-on)<least){least=len(p-on);where=on;}
   }
 }
 return least;
}
V eyeAt(double t){auto p=depths::camera(t);return v(float(p.x),float(p.y),float(p.z));}
void clearance(const Mesh& m){
 struct Leg{const char* name;double from,to;float room;};
 for(Leg leg:{Leg{"fall",97.5,102.5,2.5f},{"climb",121.6,122.55,1}}){
   int n=int((leg.to-leg.from)*96)+1;
   std::vector<float> gap(n);std::vector<V> spot(n);
   parallel(n,[&](int i){gap[i]=distance(m,eyeAt(leg.from+i/96.),spot[i]);});
   int at=int(std::min_element(gap.begin(),gap.end())-gap.begin());
   printf("%s: %.2f m to the shaft at %.2f s, at %.1f %.1f %.1f\n",leg.name,gap[at],leg.from+at/96.,spot[at].x,spot[at].y,spot[at].z);
   require(gap[at]>=leg.room,"The camera passes too close to the shaft");
 }
}
void embers(const Mesh& m){
 constexpr int across=7;
 for(int e=0;e<depths::EMBERS;e++){
   const depths::Ember& a=depths::hearth[e];
   float best=1e9f;
   for(size_t i=0;i<m.faces.size();i++)if(m.faces[i].mat==DEEP_LAMP)best=fminf(best,len((m.vertices[3*i]+m.vertices[3*i+1]+m.vertices[3*i+2])/3-a.p));
   require(best<.6f,"An ember light has no lamp");
   require(a.hue.y<.26f*a.hue.x&&a.hue.z<.06f*a.hue.x,"An ember light is neither ember nor red");
   std::atomic<int> through{0};
   parallel(across*across,[&](int k){
     float u=(k%across+.5f)/across,w=(k/across+.5f)/across,g=mix(a.a0,a.a1,u),h=mix(a.b0,a.b1,w);
     V aim=a.axis==0?v(a.plane,h,g):a.axis==1?v(g,a.plane,h):v(g,h,a.plane),d=unit(aim-a.p);
     through+=cast(m,a.p+d*.5f,d,len(aim-a.p)-.5f,false).face<0;
   });
   printf("Ember %d: lamp %.2f m away, %d of %d rays reach the opening\n",e,best,int(through),across*across);
   require(through*4>across*across,"An ember light shines through a wall");
 }
}
void closed(const Mesh& m){
 constexpr int eyes=26,rays=900;
 std::atomic<int> leaks{0};
 parallel(eyes*rays,[&](int k){
   V o=eyeAt(98.35+k/rays*.125);
   float a=2.399963f*(k%rays),y=mix(-.97f,.5f,(k%rays+.5f)/rays),r=sqrtf(1-y*y);
   V d=v(r*cosf(a),y,r*sinf(a));
   Hit hit=cast(m,o,d,400);
   V p=o+d*hit.at;
   float wall=1e9f;
   if(d.x!=0)wall=fminf(wall,((d.x>0?1:-1)*depths::wellX-o.x)/d.x);
   if(d.z!=0){
     float ahead=((d.z>0?depths::wellZ:-depths::wellZ)-o.z)/d.z;
     if(ahead>0&&(d.z>0||o.y+d.y*ahead>depths::wallEnd+1.1f))wall=fminf(wall,ahead);
   }
   V cross=o+d*wall;
   if(cross.y<depths::vaultTop||cross.y>-3.5f||cross.z<-depths::wellZ-.1f)return;
   if(hit.face>=0&&fabsf(p.x)<21&&p.z<19&&p.z>-53)return;
   if(leaks++<40)printf("Leak at %.1f %.1f %.1f, seen from %.1f %.1f %.1f\n",cross.x,cross.y,cross.z,o.x,o.y,o.z);
 });
 printf("%d of %d views leave the shaft through its walls\n",int(leaks),eyes*rays);
 require(!leaks,"The shaft has a hole in its wall");
}
int shown(const Mesh& m,int frame){
 Mesh hung;depths::hanging(hung,frame/24.);
 Cam eye=filmView(shot::moment(frame));
 std::atomic<int> seen{0};
 parallel(int(hung.faces.size()),[&](int i){
   V to=(hung.vertices[3*i]+hung.vertices[3*i+1]+hung.vertices[3*i+2])/3-eye.o;
   float ahead=dot(to,eye.f);
   if(ahead<=0||fabsf(dot(to,eye.r))>ahead*dot(eye.r,eye.r)*1.02f||fabsf(dot(to,eye.u))>ahead*dot(eye.u,eye.u)*1.02f)return;
   seen+=cast(m,eye.o,unit(to),len(to)-.3f,false).face<0;
 });
 printf("Frame %d sees %d of %zu hanging faces\n",frame,int(seen),hung.faces.size());
 return seen;
}
void shutters(){
 constexpr int first=2270,last=2460;
 std::atomic<int> torn{0},jumps{0},most{0};
 parallel(last-first+1,[&](int i){
   Mesh open,shut;
   double t=(first+i)/24.;
   depths::scene(open,t);depths::scene(shut,t+1/48.);
   int faces=int(open.faces.size());
   for(int was=most;was<faces&&!most.compare_exchange_weak(was,faces););
   if(open.faces.size()!=shut.faces.size()){torn++;printf("Frame %d opens with %zu moving faces and closes with %zu\n",first+i,open.faces.size(),shut.faces.size());}
   Mesh from,to;
   depths::hanging(from,t);depths::hanging(to,t+1/48.);
   for(size_t k=0;k<from.vertices.size();k++)if(len(from.vertices[k]-to.vertices[k])>.2f){jumps++;printf("Frame %d: a hanging thing jumps in the exposure\n",first+i);break;}
 });
 printf("%d of %d frames change their moving faces in the exposure, at most %d faces\n",int(torn),last-first+1,int(most));
 require(!torn&&!jumps,"Something moving comes or goes in the middle of an exposure");
}
void hangings(const Mesh& m){
 constexpr int last=int(depths::hangingGoes*24);
 for(int frame:{2270,2279})require(!shown(m,frame),"Something hangs in the view from the market");
 require(shown(m,last)<200,"The hanging things go while they can be seen");
 require(shown(m,2396)>1000,"Nothing hangs under the shaft");
}
}
int main()try{
 Mesh m;depths::Well{m}.build();
 printf("%zu triangles\n",m.faces.size());
 clearance(m);embers(m);closed(m);hangings(m);shutters();
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
