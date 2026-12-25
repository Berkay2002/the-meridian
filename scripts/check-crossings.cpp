#include "lettering.h"
#include <cstdio>
#include <stdexcept>
#include <string>
#include <algorithm>
#include <vector>

namespace {
constexpr float touching=.03f,longestSpan=10.f,eyeClearance=10.f,watched=60.f,lotGap=3.2f,carClearance=1.5f,cellSize=2.2f;
struct Site{std::string name;float y,z,width;int style;float low,high,reach;};
void require(bool test,const std::string& why){if(!test)throw std::runtime_error(why);}
struct Tri{V p[3],lo,hi;U mat;};
std::vector<Tri> triangles(const Mesh& m){
 std::vector<Tri> out(m.faces.size());
 for(size_t j=0;j<out.size();j++){
   Tri& t=out[j];t.mat=m.faces[j].mat;
   for(int k=0;k<3;k++)t.p[k]=m.vertices[3*j+k];
   t.lo=v(fminf(t.p[0].x,fminf(t.p[1].x,t.p[2].x)),fminf(t.p[0].y,fminf(t.p[1].y,t.p[2].y)),fminf(t.p[0].z,fminf(t.p[1].z,t.p[2].z)));
   t.hi=v(fmaxf(t.p[0].x,fmaxf(t.p[1].x,t.p[2].x)),fmaxf(t.p[0].y,fmaxf(t.p[1].y,t.p[2].y)),fmaxf(t.p[0].z,fmaxf(t.p[1].z,t.p[2].z)));
 }
 return out;
}
bool pierces(V a,V b,const Tri& t,float* at=nullptr){
 V d=b-a,e=t.p[1]-t.p[0],f=t.p[2]-t.p[0],h=cross(d,f);
 float det=dot(e,h);
 if(fabsf(det)<1e-9f)return false;
 V s=a-t.p[0];float u=dot(s,h)/det;
 V q=cross(s,e);float w=dot(d,q)/det,k=dot(f,q)/det;
 if(u<0||w<0||u+w>1||k<0||k>1)return false;
 if(at)*at=k;
 return true;
}
float pointGap(V p,const Tri& t){
 V a=t.p[0],b=t.p[1],c=t.p[2],n=cross(b-a,c-a);
 float area=dot(n,n);
 if(area>1e-12f){
   float u=dot(cross(c-b,p-b),n)/area,w=dot(cross(a-c,p-c),n)/area;
   if(u>=0&&w>=0&&u+w<=1)return fabsf(dot(p-a,n))/sqrtf(area);
 }
 float best=1e9f;
 for(int k=0;k<3;k++){
   V s=t.p[k],e=t.p[(k+1)%3]-s;
   best=fminf(best,len(p-s-e*sat(dot(p-s,e)/fmaxf(1e-12f,dot(e,e)))));
 }
 return best;
}
float edgeGap(V a,V b,V c,V d){
 V u=b-a,w=d-c,r=a-c;
 float A=dot(u,u),B=dot(u,w),C=dot(w,w),D=dot(u,r),E=dot(w,r),den=A*C-B*B;
 float s=den>1e-9f?sat((B*E-C*D)/den):0,t=sat((B*s+E)/fmaxf(1e-12f,C));
 s=sat((B*t-D)/fmaxf(1e-12f,A));
 return len(r+u*s-w*t);
}
bool touch(const Tri& a,const Tri& b){
 for(int k=0;k<3;k++)
   if(pierces(a.p[k],a.p[(k+1)%3],b)||pierces(b.p[k],b.p[(k+1)%3],a))return true;
 for(int k=0;k<3;k++)if(pointGap(a.p[k],b)<touching||pointGap(b.p[k],a)<touching)return true;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)
   if(edgeGap(a.p[i],a.p[(i+1)%3],b.p[j],b.p[(j+1)%3])<touching)return true;
 return false;
}
struct Frame{
 std::vector<Tri> t;
 std::vector<std::vector<int>> next;
 explicit Frame(std::vector<Tri> source):t(std::move(source)),next(t.size()){
   float lo=1e9f,hi=-1e9f;
   for(auto& a:t){lo=fminf(lo,a.lo.x);hi=fmaxf(hi,a.hi.x);}
   std::vector<std::vector<int>> cells(int((hi-lo)/cellSize)+2);
   auto cell=[&](float x){return int(fmaxf(0,x-lo)/cellSize);};
   for(size_t i=0;i<t.size();i++)
     for(int k=cell(t[i].lo.x-touching);k<=cell(t[i].hi.x+touching);k++)cells[k].push_back(int(i));
   for(size_t k=0;k<cells.size();k++)for(size_t i=0;i<cells[k].size();i++){
     const Tri& a=t[cells[k][i]];
     for(size_t j=i+1;j<cells[k].size();j++){
       const Tri& b=t[cells[k][j]];
       if(a.lo.y>b.hi.y+touching||b.lo.y>a.hi.y+touching||a.lo.z>b.hi.z+touching||b.lo.z>a.hi.z+touching
          ||a.lo.x>b.hi.x+touching||b.lo.x>a.hi.x+touching)continue;
       if(cell(fmaxf(a.lo.x,b.lo.x)-touching)!=int(k))continue;
       if(touch(a,b)){next[cells[k][i]].push_back(cells[k][j]);next[cells[k][j]].push_back(cells[k][i]);}
     }
   }
 }
 template<class Seat> std::vector<char> held(Seat seated,int first=-1,int last=-1)const{
   std::vector<char> reached(t.size());std::vector<int> open;
   for(size_t i=0;i<t.size();i++)if((int(i)<first||int(i)>=last)&&seated(t[i])){reached[i]=1;open.push_back(int(i));}
   while(!open.empty()){
     int i=open.back();open.pop_back();
     for(int j:next[i])if(!reached[j]&&(j<first||j>=last)){reached[j]=1;open.push_back(j);}
   }
   return reached;
 }
};
std::vector<Site> sites(){
 std::vector<Site> s;
 auto name=[](const char* a,int i){return std::string(a)+" "+std::to_string(i);};
 for(int i=0;i<9;i++){
   float z=-2450+267.f*i;
   s.push_back({name("Lane",i),1353,z,14+18*rnd(i),i,-19,14,19.5f});
   if(i%3)s.push_back({name("Upper",i),1598,z+117,23,i+1,-19,14,15});
 }
 for(int i=0;i<8;i++){
   float y=1255-131.f*i;
   s.push_back({name("Descent",i),betweenLanes(y),-361+32.f*i-78,20,i+2,-19,14,13.5f});
   s.push_back({name("Beyond",i),betweenLanes(y-41),124+35.f*i,12,0,-19,14,9.5f});
 }
 for(int i:{0,6,12}){
   float y=35+11*rnd(i+445);
   s.push_back({name("Market",i),y,-195+21.f*i,7,0,i?i==6?31-y:-6:25-y,i==6?48-y:52-y,i==6?11.f:13.f});
 }
 return s;
}
float wallAt(const std::vector<Tri>& walls,V from,float reach){
 V to=from+X*reach;float best=1e9f;
 for(auto& t:walls){
   if(t.lo.y>from.y||t.hi.y<from.y||t.lo.z>from.z||t.hi.z<from.z)continue;
   float k;if(pierces(from,to,t,&k))best=fminf(best,fabsf(from.x+k*reach));
 }
 return best;
}
float eyeGap(const std::vector<Tri>& t){
 V lo=rgb(1e9f),hi=rgb(-1e9f);
 for(auto& a:t){lo=v(fminf(lo.x,a.lo.x),fminf(lo.y,a.lo.y),fminf(lo.z,a.lo.z));hi=v(fmaxf(hi.x,a.hi.x),fmaxf(hi.y,a.hi.y),fmaxf(hi.z,a.hi.z));}
 float best=watched;
 for(int k=40*96;k<=106*96;k++){
   V e=view(k/96.).o;
   V away=v(fmaxf(0,fmaxf(lo.x-e.x,e.x-hi.x)),fmaxf(0,fmaxf(lo.y-e.y,e.y-hi.y)),fmaxf(0,fmaxf(lo.z-e.z,e.z-hi.z)));
   if(len(away)>best)continue;
   for(auto& a:t)best=fminf(best,pointGap(e,a));
 }
 return best;
}
float carsBeside(const std::vector<Tri>& house){
 V lo=rgb(1e9f),hi=rgb(-1e9f);
 for(auto& a:house){lo=v(fminf(lo.x,a.lo.x),fminf(lo.y,a.lo.y),fminf(lo.z,a.lo.z));hi=v(fmaxf(hi.x,a.hi.x),fmaxf(hi.y,a.hi.y),fmaxf(hi.z,a.hi.z));}
 float best=watched;
 for(int beat=45*8;beat<=86*8;beat++){
   float t=beat*.125f;V eye=view(t).o;
   for(int k=-10;k<=12;k++)if(fabsf(1450+62*k-.5f*(lo.y+hi.y))<40)for(int l=0;l<4;l++)lane(t,eye,k,l,[&](const LaneCar& q){
     if(q.p.z<lo.z-20||q.p.z>hi.z+20)return;
     Mesh car;q.draw(car);
     for(V p:car.vertices)best=fminf(best,len(v(fmaxf(0,fmaxf(lo.x-p.x,p.x-hi.x)),fmaxf(0,fmaxf(lo.y-p.y,p.y-hi.y)),fmaxf(0,fmaxf(lo.z-p.z,p.z-hi.z)))));
   });
 }
 return best;
}
void ventHouses(const Mesh& built){
 size_t total=0;
 for(int k=0;k<7;k++){
   Mesh m;vents::house(m,k);
   V p=steamOutlet(k);float wall=vents::wallBehind(p);
   std::string name="Vent house "+std::to_string(k);
   auto same=[](V a,V b){return a.x==b.x&&a.y==b.y&&a.z==b.z;};
   require(std::search(built.vertices.begin(),built.vertices.end(),m.vertices.begin(),m.vertices.end(),same)!=built.vertices.end(),name+" is not where relief() builds it");
   for(V q:m.vertices)require(std::isfinite(q.x+q.y+q.z)&&fabsf(q.z-p.z)<6.7f&&q.y-p.y>-15.2f&&q.y-p.y<2&&q.x*copysignf(1,p.x)>42.9f,
     name+" leaves its place on the wall at "+std::to_string(q.x)+" "+std::to_string(q.y-p.y)+" "+std::to_string(q.z-p.z));
   auto t=triangles(m);
   float gap=eyeGap(t),cars=carsBeside(t);
   require(gap>eyeClearance,name+" comes within "+std::to_string(gap)+" m of the camera");
   require(cars>carClearance,name+" leaves the flying cars only "+std::to_string(cars)+" m");
   Frame f(std::move(t));
   auto held=f.held([&](const Tri& a){return fmaxf(fabsf(a.lo.x),fabsf(a.hi.x))>wall+.3f;});
   for(size_t j=0;j<held.size();j++)
     if(!held[j])throw std::runtime_error(name+" has "+std::to_string(std::count(held.begin(),held.end(),0))+" loose triangles, material "+std::to_string(f.t[j].mat)+" at "
       +std::to_string(f.t[j].lo.x)+" "+std::to_string(f.t[j].lo.y-p.y)+" "+std::to_string(f.t[j].lo.z-p.z));
   printf("%s %6zu triangles, camera %.1f m, cars %.1f m\n",name.c_str(),m.faces.size(),gap,cars);
   total+=m.faces.size();
 }
 printf("7 vent houses hang on their walls, %zu triangles\n",total);
}
bool inWall(const Tri& t){return fmaxf(fabsf(t.lo.x),fabsf(t.hi.x))>70;}
float carGap(const Mesh& m,const Site& site){
 constexpr int bins=60;constexpr float step=2;
 std::vector<float> under(bins,1e9f),over(bins,-1e9f);
 for(const Tri& t:triangles(m))
   for(int k=std::max(0,int((t.lo.x+60)/step));k<=std::min(bins-1,int((t.hi.x+60)/step));k++){
     float a=sat((k*step-60-t.lo.x)/fmaxf(.001f,t.hi.x-t.lo.x)),b=sat(((k+1)*step-60-t.lo.x)/fmaxf(.001f,t.hi.x-t.lo.x));
     bool sloped=t.hi.x-t.lo.x>step&&t.hi.y-t.lo.y>.5f;
     float lo=t.lo.y,hi=t.hi.y;
     if(sloped){
       lo=1e9f;hi=-1e9f;
       for(int i=0;i<3;i++){
         V p=t.p[i],e=t.p[(i+1)%3]-p;
         for(float x:{mix(t.lo.x,t.hi.x,a),mix(t.lo.x,t.hi.x,b)}){
           float u=fabsf(e.x)<1e-5f?-1:(x-p.x)/e.x;
           if(u>=0&&u<=1){lo=fminf(lo,p.y+e.y*u);hi=fmaxf(hi,p.y+e.y*u);}
         }
         if(p.x>=mix(t.lo.x,t.hi.x,a)&&p.x<=mix(t.lo.x,t.hi.x,b)){lo=fminf(lo,p.y);hi=fmaxf(hi,p.y);}
       }
     }
     under[k]=fminf(under[k],lo);over[k]=fmaxf(over[k],hi);
   }
 float best=1e9f;
 for(int beat=49*4;beat<=86*4;beat++){
   float t=beat*.25f;V eye=view(t).o;
   for(int k=-10;k<=12;k++)if(fabsf(1450+62*k-site.y)<62)for(int l=0;l<4;l++)lane(t,eye,k,l,[&](const LaneCar& q){
     if(fabsf(q.p.z-site.z)>site.reach+6)return;
     Mesh car;q.draw(car);
     V lo=rgb(1e9f),hi=rgb(-1e9f);
     for(V p:car.vertices){lo=v(fminf(lo.x,p.x),fminf(lo.y,p.y),0);hi=v(fmaxf(hi.x,p.x),fmaxf(hi.y,p.y),0);}
     for(int j=std::max(0,int((lo.x+60)/step));j<=std::min(bins-1,int((hi.x+60)/step));j++)
       best=fminf(best,fmaxf(under[j]-hi.y,lo.y-over[j]));
   });
 }
 return best;
}
int walkways(const Frame& f,const std::string& name){
 int count=0;
 for(size_t j=0;j+12<=f.t.size();j++){
   float lo=1e9f,hi=-1e9f;bool deck=true;
   for(int k=0;k<12&&deck;k++){
     deck=f.t[j+k].mat==SPAN_DECK;
     lo=fminf(lo,f.t[j+k].lo.x);hi=fmaxf(hi,f.t[j+k].hi.x);
   }
   if(!deck)continue;
   if(hi-lo>20&&hi<60){
     auto held=f.held(inWall,int(j),int(j)+12);
     std::vector<V> props;
     for(int k=0;k<12;k++)for(int i:f.next[j+k])
       if(held[i]&&(i<int(j)||i>=int(j)+12)&&f.t[i].hi.x-f.t[i].lo.x<3)props.push_back((f.t[i].lo+f.t[i].hi)*.5f);
     std::sort(props.begin(),props.end(),[](V a,V b){return a.x<b.x;});
     float previous=lo,worst=0;
     for(V p:props){worst=fmaxf(worst,p.x-previous);previous=p.x;}
     worst=fmaxf(worst,hi-previous);
     require(!props.empty()&&worst<longestSpan,name+" walkway spans "+std::to_string(worst)+" m unsupported");
     count++;
   }
   j+=11;
 }
 return count;
}
}
int main()try{
 Mesh fixed,built;
 float z0=liftZ();
 street(fixed,z0-5400,z0+1260);
 for(int s:{-1,1})for(int lot=-2;lot<=1;lot++)lifts::facades(fixed,s,lot);
 relief(built);
 const auto all=triangles(fixed);
 size_t total=0,cursor=0;
 int decks=0;
 bool sound=true;
 for(const Site& site:sites())try{
   Mesh m;crossing(m,site.y,site.z,site.width,site.style);
   for(V p:m.vertices)require(std::isfinite(p.x+p.y+p.z),site.name+" has a broken vertex");
   auto same=[](V a,V b){return a.x==b.x&&a.y==b.y&&a.z==b.z;};
   require(std::search(built.vertices.begin(),built.vertices.end(),m.vertices.begin(),m.vertices.end(),same)!=built.vertices.end(),
           site.name+" is not where relief() builds it");
   total+=m.faces.size();cursor++;
   for(V p:m.vertices)if(site.y>60||fabsf(p.x)<crossings::gate-1.5f)
     require(p.y-site.y>=site.low&&p.y-site.y<=site.high&&fabsf(p.z-site.z)<=site.reach,
             site.name+" leaves the box that camera/validate.cpp keeps clear, at "+std::to_string(p.x)+" "
             +std::to_string(p.y-site.y)+" "+std::to_string(p.z-site.z));
   std::vector<Tri> walls;
   for(auto& t:all)if(t.lo.y<site.y+14&&t.hi.y>site.y-19&&t.lo.z<site.z+20&&t.hi.z>site.z-20)walls.push_back(t);
   float deepest=0;
   for(int s:{-1,1})for(float y:{0.f,-10.f})for(int k:{-1,0,1}){
     float hit=1e9f;
     for(float gap:{-lotGap,.017f,lotGap})
       hit=fminf(hit,wallAt(walls,v(s*46.f,site.y+y+.013f,site.z+k*(y<0?.5f*site.width+.9f:.4f*site.width)+gap),s*200.f));
     deepest=fmaxf(deepest,hit);
   }
   require(deepest<crossings::seat-1,site.name+" ends "+std::to_string(deepest-crossings::seat)+" m short of the wall");
   float gap=eyeGap(triangles(m));
   require(gap>eyeClearance,site.name+" comes within "+std::to_string(gap)+" m of the camera");
   Frame f(triangles(m));
   auto held=f.held(inWall);
   size_t loose=std::count(held.begin(),held.end(),0);
   for(size_t j=0;j<held.size();j++)
     if(!held[j])throw std::runtime_error(site.name+" has "+std::to_string(loose)+" loose triangles, material "+std::to_string(f.t[j].mat)+" at "
        +std::to_string(f.t[j].lo.x)+" "+std::to_string(f.t[j].lo.y-site.y)+" "+std::to_string(f.t[j].lo.z-site.z));
   int spans=walkways(f,site.name);
   decks+=spans;
   float cars=site.y>60?carGap(m,site):1e9f;
   require(cars>carClearance,site.name+" leaves the flying cars only "+std::to_string(cars)+" m");
   printf("%-10s %6zu triangles, wall at %.1f of %.0f m, camera %.1f m, cars %.1f m, %d walkways\n",site.name.c_str(),
          m.faces.size(),deepest,crossings::seat,gap,fminf(cars,99),spans);
 }catch(const std::exception& e){printf("%s\n",e.what());sound=false;}
 Mesh ring;lifts::civicWalk(ring);
 auto t=triangles(ring);
 float gap=eyeGap(t);
 require(gap>eyeClearance,"The ring gate comes too close to the camera");
 Frame f(std::move(t));
 auto held=f.held([](const Tri& t){return fmaxf(fabsf(t.lo.x),fabsf(t.hi.x))>54;});
 for(size_t j=0;j<held.size();j++)
   if(!held[j])throw std::runtime_error("The ring gate has "+std::to_string(std::count(held.begin(),held.end(),0))+" loose triangles, material "+std::to_string(f.t[j].mat)+" at "
      +std::to_string(f.t[j].lo.x)+" "+std::to_string(f.t[j].lo.y-lifts::level)+" "+std::to_string(f.t[j].lo.z));
 printf("Ring gate  %6zu triangles, camera %.1f m\n",ring.faces.size(),gap);
 ventHouses(built);
 wholeSigns(built);
 require(sound,"Bridges");
 printf("%zu bridges, %d walkways, %zu triangles\nPASS\n",cursor,decks,total+ring.faces.size());
}catch(const std::exception& e){printf("FAIL %s\n",e.what());return 1;}
