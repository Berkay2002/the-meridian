#include "../src/world.h"
#include "../src/cavern_air.h"
#include <cstdio>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace {
using namespace cavern;
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr size_t budget=9000000;
constexpr float unlit=.62f,overlap=1,eave=lid-16,crownFoot=-212,portalSteps=124;

bool finite(V p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
V nearest(V p,V a,V b,V c){
 V ab=b-a,ac=c-a,ap=p-a;
 float d1=dot(ab,ap),d2=dot(ac,ap);
 if(d1<=0&&d2<=0)return a;
 V bp=p-b;float d3=dot(ab,bp),d4=dot(ac,bp);
 if(d3>=0&&d4<=d3)return b;
 V cp=p-c;float d5=dot(ab,cp),d6=dot(ac,cp);
 if(d6>=0&&d5<=d6)return c;
 float vc=d1*d4-d3*d2,vb=d5*d2-d1*d6,va=d3*d6-d5*d4;
 if(vc<=0&&d1>=0&&d3<=0)return a+ab*(d1/(d1-d3));
 if(vb<=0&&d2>=0&&d6<=0)return a+ac*(d2/(d2-d6));
 if(va<=0&&d4-d3>=0&&d5-d6>=0)return b+(c-b)*((d4-d3)/(d4-d3+d5-d6));
 float whole=va+vb+vc;
 return whole>1e-12f?a+ab*(vb/whole)+ac*(vc/whole):a;
}

struct Cells{
 static constexpr float pitch=24;
 const Mesh& m;
 std::unordered_map<long long,std::vector<U>> held;
 static long long key(int x,int y,int z){return ((long long)(x+4096)<<40)|((long long)(y+4096)<<20)|(z+4096);}
 static int at(float x){return int(floorf(x/pitch));}
 Cells(const Mesh& mesh,V low,V high,const std::unordered_set<long long>* wanted=nullptr):m(mesh){
   for(size_t i=0;i<m.faces.size();i++){
     V a=m.vertices[3*i],b=m.vertices[3*i+1],c=m.vertices[3*i+2];
     V lo=v(fminf(a.x,fminf(b.x,c.x)),fminf(a.y,fminf(b.y,c.y)),fminf(a.z,fminf(b.z,c.z)));
     V hi=v(fmaxf(a.x,fmaxf(b.x,c.x)),fmaxf(a.y,fmaxf(b.y,c.y)),fmaxf(a.z,fmaxf(b.z,c.z)));
     if(hi.x<low.x||hi.y<low.y||hi.z<low.z||lo.x>high.x||lo.y>high.y||lo.z>high.z)continue;
     for(int x=at(fmaxf(lo.x,low.x));x<=at(fminf(hi.x,high.x));x++)
       for(int y=at(fmaxf(lo.y,low.y));y<=at(fminf(hi.y,high.y));y++)
         for(int z=at(fmaxf(lo.z,low.z));z<=at(fminf(hi.z,high.z));z++)if(!wanted||wanted->count(key(x,y,z)))held[key(x,y,z)].push_back(U(i));
   }
 }
 float distance(V p,V& where)const{
   float best=pitch;
   for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++){
     auto cell=held.find(key(at(p.x)+x,at(p.y)+y,at(p.z)+z));
     if(cell==held.end())continue;
     for(U i:cell->second){
       V q=nearest(p,m.vertices[3*i],m.vertices[3*i+1],m.vertices[3*i+2]);
       float gap=len(q-p);
       if(gap<best){best=gap;where=q;}
     }
   }
   return best;
 }
};

void shell(const Mesh& m){
 require(m.faces.size()<budget,"The cavern has too many triangles");
 size_t reached=0;
 for(size_t i=0;i<m.faces.size();i++){
   const Face& f=m.faces[i];
   require(surface(f.mat)||f.mat==DEEP_WATER,"The cavern uses a material of the world above");
   require(f.seed>=0&&f.seed<1,"A seed cannot hold its skin and tone");
   for(int k=0;k<3;k++){
     V p=m.vertices[3*i+k];
     require(finite(p),"A corner of the cavern is not a number");
     if(p.y>patchY+.1f){printf("%.1f %.1f %.1f\n",p.x,p.y,p.z);throw std::runtime_error("The cavern reaches into the city above");}
     if(fabsf(p.x)<patchX-overlap&&p.z>patchLow+overlap&&p.z<patchHigh-overlap&&p.y>lid){if(!reached++)printf("%.1f %.1f %.1f\n",p.x,p.y,p.z);}
   }
 }
 require(!reached,"The ceiling covers the patch round the shaft");
 printf("%zu fixed triangles, none above y %.0f and none in the patch round the shaft\n",m.faces.size(),patchY);
}
void clearance(const Mesh& m){
 float street=1e9f,ruins=1e9f;V worst[2]={rgb(0),rgb(0)};
 for(size_t i=0;i<m.faces.size();i++){
   V a=m.vertices[3*i],b=m.vertices[3*i+1],c=m.vertices[3*i+2],p=(a+b+c)/3;
   for(V q:{a,b,c,p}){
     if(q.y>(q.z<79?eave:crownFoot)||fabsf(q.x)>44||q.z<-99||q.z>portalSteps)continue;
     bool square=q.z<79;
     float room=bed+(square?.9f:7.5f)-q.y;
     if(room<(square?street:ruins)){(square?street:ruins)=room;worst[square]=q;}
   }
 }
 if(street<0||ruins<0)for(V q:worst)printf("%.1f %.1f %.1f\n",q.x,q.y,q.z);
 require(street>=0,"Something stands in the street or hangs over it");
 require(ruins>=0,"The ruins behind the square are too high");
 Cells cells(m,v(-150,-640,-250),v(90,-80,20));
 float least=1e9f,when=0;V spot=rgb(0);
 for(double t=101.5;t<107;t+=1./48){
   auto pose=depths::camera(t);
   V where=rgb(0);
   float gap=cells.distance(v(float(pose.x),float(pose.y),float(pose.z)),where);
   if(gap<least&&float(pose.y)>bed+30){least=gap;when=float(t);spot=where;}
 }
 require(least>4,"The glide passes too close to the cavern");
 printf("Glide: %s%.1f m to the cavern at %.2f s, at %.0f %.0f %.0f\n",least<Cells::pitch?"":"at least ",least,when,spot.x,spot.y,spot.z);
}
void horizon(const Mesh& m){
 constexpr int turns=720,heights=60;
 constexpr float rounding=1e-5f;
 V eye=v(0,.5f*(bed+lid),200);
 std::vector<V> rays;
 for(int i=0;i<turns;i++)for(int k=0;k<heights;k++){
   float a=2*PI*(i+.37f)/turns,y=mix(bed+30,lid-10,(k+.5f)/heights)-eye.y;
   rays.push_back(v(cosf(a)*2480,y,sinf(a)*2480));
 }
 std::vector<char> met(rays.size());
 for(size_t f=0;f<m.faces.size();f++){
   V a=m.vertices[3*f]-eye,b=m.vertices[3*f+1]-eye,c=m.vertices[3*f+2]-eye;
   if(hypotf(a.x,a.z)<2200||hypotf(b.x,b.z)<2200||hypotf(c.x,c.z)<2200)continue;
   V n=cross(b-a,c-a);
   if(fabsf(n.y)>.99f*len(n))continue;
   float from=atan2f(a.z,a.x),lo=from,hi=from;
   for(V p:{b,c}){float t=atan2f(p.z,p.x);while(t<from-PI)t+=2*PI;while(t>from+PI)t-=2*PI;lo=fminf(lo,t);hi=fmaxf(hi,t);}
   for(int i=int(floorf(lo/(2*PI)*turns))-1;i<=int(hi/(2*PI)*turns)+1;i++)for(int k=0;k<heights;k++){
     size_t at=size_t((i+2*turns)%turns)*heights+k;
     V d=rays[at];
     float s=dot(n,a)/dot(n,d);
     if(s<=0)continue;
     V p=d*s;
     float u=dot(cross(b-a,p-a),n),w=dot(cross(c-b,p-b),n),q=dot(cross(a-c,p-c),n);
     if(fminf(u,fminf(w,q))>=-rounding*dot(n,n))met[at]=1;
   }
 }
 size_t open=0;
 for(char seen:met)open+=!seen;
 printf("%zu of %zu views to the horizon end in rock\n",met.size()-open,met.size());
 require(!open,"The cavern has no wall at its shore");
}
void outlook(const Mesh& m){
 constexpr float brow=-128,roofs=bed+200,crownReach=130;
 size_t blocking=0;V worst=rgb(0);
 for(V p:m.vertices)if(p.y<brow&&p.y>roofs&&viewGap(p.x,p.z)<0&&hypotf(p.x-greatX,p.z-greatZ)>crownReach){blocking++;worst=p;}
 if(blocking)printf("%zu %.1f %.1f %.1f\n",blocking,worst.x,worst.y,worst.z);
 require(!blocking,"Something hangs in the great view");
 printf("Nothing but the great pillar stands in the first 330 m of the great view\n");
}
void traffic(const Mesh& m){
 Mesh before,after;
 cavern::scene(before,opens-.01);cavern::scene(after,closes+.01);
 require(before.faces.empty()&&after.faces.empty(),"The cavern moves outside its own seconds");
 Mesh first;cavern::scene(first,opens);
 for(double t=opens;t<closes;t+=.5){
   Mesh now;cavern::scene(now,t);
   require(now.faces.size()==first.faces.size(),"The moving parts change their number");
   for(size_t i=0;i<now.faces.size();i++)require(now.faces[i].mat==first.faces[i].mat&&surface(now.faces[i].mat),"A moving part changes its material");
   for(V p:now.vertices)require(finite(p)&&p.y<lid,"A moving part leaves the cavern");
 }
 Cells cells(m,v(-800,-640,0),v(800,-120,1200));
 bool safe=true;
 for(int i=0;i<crafts;i++){
   float least=1e9f,when=0;V spot=rgb(0);
   for(double t=opens;t<closes;t+=1./8){
     V where=rgb(0);float gap=cells.distance(craft(i,float(t)).p,where);
     if(gap<least){least=gap;when=float(t);spot=where;}
   }
   printf("Patrol %d keeps %.1f m at %.2f s, from %.0f %.0f %.0f\n",i,least,when,spot.x,spot.y,spot.z);
   safe&=least>9;
 }
 require(safe,"A patrol flies into the city");
 printf("%zu moving triangles\n",first.faces.size());
}
struct Flight{std::string name;float half;int train;std::vector<V> at,ahead;};
constexpr float beat=.25f;
std::vector<Flight> flown(){
 const Traffic& all=cavern::traffic();
 std::vector<Flight> out;
 int count[routeCount+1]={};
 int train=0;
 auto follow=[&](const std::string& name,float half,auto pose){
   Flight f{name,half,train,{},{}};
   for(float t=float(opens);t<closes;t+=beat){
     Pose now=pose(t),later=pose(t+1.f/48);
     require(len(later.o-now.o)<1,"A craft moves more than a metre in one exposure");
     f.at.push_back(now.o);f.ahead.push_back(now.ahead);
   }
   out.push_back(f);
 };
 for(const Hauler& a:all.fleet){
   train++;
   std::string name=std::string(a.route<0?"round the great pillar":routes[a.route].name)+" "+std::to_string(count[a.route+1]++);
   follow(name,all.half(a),[&](float t){return all.pose(a,t);});
   for(int k=0;k<a.tow;k++)follow(name+", pod "+std::to_string(k+1),all.hulls[POD].half*a.scale,[&](float t){return all.pose(a,t,14+towed*k);});
 }
 train++;follow("the ferry under the shaft",all.half(Hauler{0,BARGE,0,0,0,0,0,1,0,false}),[&](float t){return ferryAt(fminf(t,ferryGone));});
 for(int i=0;i<crafts;i++)train++,follow("patrol "+std::to_string(i),7,[&](float t){Craft a=craft(i,t);return posed(a.p,a.ahead,0);});
 int cabins=0;
 all.cabins(float(opens),[&](int,const Pose&,V){cabins++;});
 for(int id=0;id<cabins;id++)train++,follow("gondola "+std::to_string(id),3.4f,[&](float t){
   Pose own{};
   all.cabins(t,[&](int i,const Pose& at,V){if(i==id)own=at;});
   own.o=own.o-Y*7.2f;
   return own;
 });
 return out;
}
void flights(const Mesh& m){
 constexpr float air=14,boom=100;
 std::vector<Flight> all=flown();
 std::unordered_set<long long> around;
 for(const Flight& f:all)for(V p:f.at)for(int x=-1;x<=1;x++)for(int y=-1;y<=1;y++)for(int z=-1;z<=1;z++)around.insert(Cells::key(Cells::at(p.x)+x,Cells::at(p.y)+y,Cells::at(p.z)+z));
 Cells cells(m,v(-1700,-700,-600),v(1700,lid+5,2100),&around);
 int wrong=0;float tightest=1e9f,closest=1e9f;
 auto blame=[&](const Flight& f,const char* what,float gap,int step,V spot){
   if(wrong++<40)printf("%s: %s, %.1f m of %.1f at %.2f s, craft %.0f %.0f %.0f, there %.0f %.0f %.0f\n",f.name.c_str(),what,gap,f.half,opens+beat*step,f.at[step].x,f.at[step].y,f.at[step].z,spot.x,spot.y,spot.z);
 };
 for(const Flight& f:all){
   float least=1e9f,eye=1e9f;int when=0,seen=0;V spot=rgb(0),view=rgb(0);
   for(size_t i=0;i<f.at.size();i++){
     V where=rgb(0),p=f.at[i];
     float gap=cells.distance(p,where);
     if(gap<least){least=gap;when=int(i);spot=where;}
     auto pose=depths::camera(opens+beat*i);
     V lens=v(float(pose.x),float(pose.y),float(pose.z));
     if(len(p-lens)<eye){eye=len(p-lens);seen=int(i);view=lens;}
     V b=borer();
     if(p.y<b.y+90&&p.y>b.y-70&&hypotf(p.x-b.x,p.z-b.z)<boom+f.half)blame(f,"meets the machine",hypotf(p.x-b.x,p.z-b.z),int(i),b);
   }
   tightest=fminf(tightest,least-f.half);closest=fminf(closest,eye-f.half);
   if(least<f.half)blame(f,"touches the city",least,when,spot);
   if(eye<f.half+air)blame(f,"comes too close to the camera",eye,seen,view);
 }
 for(size_t i=0;i<all.front().at.size();i+=2)for(size_t a=0;a<all.size();a++)for(size_t b=a+1;b<all.size();b++){
   const Flight &f=all[a],&g=all[b];
   if(f.train==g.train||len(f.at[i]-g.at[i])>f.half+g.half)continue;
   float gap=1e9f;
   for(int s=-1;s<=1;s++)for(int t=-1;t<=1;t++)gap=fminf(gap,len(f.at[i]+f.ahead[i]*(.58f*s*f.half)-g.at[i]-g.ahead[i]*(.58f*t*g.half)));
   if(gap<.4f*(f.half+g.half))blame(f,("meets "+g.name).c_str(),gap,int(i),g.at[i]);
 }
 require(!wrong,"A craft leaves its free air");
 printf("%zu craft, pods and gondolas: the tightest keeps %.1f m more than its own half size, and none comes within %.0f m of the camera\n",all.size(),tightest,closest);
}
void boardsHang(const Mesh& m){
 constexpr int bridged[]={14,15};
 constexpr float reach=3.5f;
 for(int i=0;i<signs;i++){Sign s=signAt(i);require(len(s.p-v(boards[i].x,boards[i].y,boards[i].z))<1.5f,"A sign has left its tower");}
 Cells cells(m,v(-900,-645,-100),v(900,lid,1400));
 bool safe=true;
 for(int i=0;i<hoardings;i++){
   Hoarding b=boardAt(i);
   for(script::Word t=b.word;t;t>>=5)require(int(t&31)<=script::glyphs,"A sign uses a letter that does not exist");
   if(i>=shining||i==bridged[0]||i==bridged[1])continue;
   V back=boardOut(b)*-1.f,side=boardAlong(b),where=rgb(0);
   float least=1e9f;
   for(float x:{-.3f,0.f,.3f})for(float y:{-.36f,0.f,.36f})for(float depth:{2.f,6.f,10.f,14.f})least=fminf(least,cells.distance(v(b.x,b.y,b.z)+back*depth+side*(x*b.wide)+Y*(y*b.high),where));
   if(least>reach){printf("Sign %d hangs in the air, %.0f m from a wall\n",i,least);safe=false;}
 }
 require(safe,"A sign hangs on nothing");
 printf("%d signs hang on towers or stand over the road\n",hoardings);
}
void airIsClear(const Mesh& m){
 using namespace depths;
 constexpr float spill=8,rooted=3,berth=9,spray=60,lit=30,edge=3;
 V rim=skylight();
 Cells cells(m,v(-560,-645,60),v(360,lid,1000));
 bool safe=true;
 for(int i=0;i<streamers;i++){
   Streamer a=streamer[i];
   bool water=i<cascades;
   auto axis=[&](float h){return v(a.x+a.lean*h,a.foot+h,a.z);};
   if(water){
     float out=hypotf(a.x-rim.x,a.z-rim.z);
     require(out<openingRadius&&out>openingRadius-spill&&fabsf(a.foot+a.high-openingTop)<2,"A fall does not come over the rim of the opening");
     for(float deep=lit;deep<a.high;deep+=10)require(hypotf(a.x-rim.x+sunLean*deep,a.z-rim.z)<openingRadius-edge,"A fall leaves the daylight and stands as a dark pole before it");
   }else{
     V where=rgb(0);
     float gap=cells.distance(axis(0),where);
     if(gap>rooted+a.wide){printf("Smoke %d starts %.0f m from anything solid\n",i,gap);safe=false;}
   }
   float least=1e9f,when=0;V spot=rgb(0);
   for(float h=water?spray:.18f*a.high;h<(water?a.high-60:a.high);h+=5){
     V where=rgb(0);
     float up=water?1-h/a.high:h/a.high,room=cells.distance(axis(h),where)-fminf(.5f*girth(a,up),berth);
     if(room<least){least=room;when=h;spot=where;}
   }
   printf("%s %d keeps %.1f m more than half its width at %.0f m, from %.0f %.0f %.0f\n",water?"Fall":"Smoke",i,least,when,spot.x,spot.y,spot.z);
   safe&=least>0;
 }
 require(safe,"Water or smoke passes through the city");
}
void rings(const Mesh& m){
 constexpr size_t pillarBudget=400000;
 for(int k=0;k<belts;k++){
   int row=0;
   while(row<storeyed&&fabsf(bed+tiers[row].y-beltLow(k))>.5f)row++;
   require(row<storeyed&&fabsf(bed+tiers[row+1].y-beltHigh(k))<.5f&&programme[row][0]=='.',"A promenade of the great pillar has left its ring of light");
   size_t lamps=0;
   for(size_t i=0;i<m.faces.size();i++){
     V p=m.vertices[3*i];
     float out=hypotf(p.x-greatX,p.z-greatZ);
     lamps+=m.faces[i].mat==CAVERN_LAMP&&p.y>beltLow(k)-6&&p.y<beltHigh(k)+6&&out>greatR+5&&out<greatR+11;
   }
   require(lamps>0,"A ring of light on the great pillar has no lamps");
 }
 size_t faces=pillar(0,greatR,lid-bed-3,1).faces.size();
 require(faces<pillarBudget,"The great pillar has too many triangles");
 printf("Great pillar: %d lit promenades and %zu triangles\n",belts,faces);
}
void district(const Mesh& m){
 size_t windows=0;
 for(size_t i=0;i<m.faces.size();i++)if(m.faces[i].mat==CAVERN_WALL&&wokenShare(m.vertices[3*i])>.5f)windows++;
 require(windows>200,"The district that wakes has no walls");
 auto alight=[](float film){float sum=0;for(int k=0;k<200;k++)sum+=current(film,(k+.5f)/200)/200;return sum;};
 float peak=0,when=0,later=alight(powerFails+2);
 for(float t=powerReturns;t<powerFails+1;t+=1.f/24)if(alight(t)>peak){peak=alight(t);when=t;}
 require(alight(powerReturns-.02f)==0,"The district is lit before the power returns");
 require(peak>.6f,"The power does not return to the district");
 require(later>.3f&&later<unlit*peak,"The district does not lose about half of its light");
 printf("District: %zu wall faces, %.0f%% of the homes lit at %.2f s and %.0f%% two seconds after the failure\n",windows,100*peak,when,100*later);
}
void landmarks(){
 constexpr float kerb=1.5f,overhead=6;
 constexpr const char* names[LANDMARKS]={"gasworks","dome","factory","stadium","cooling towers"};
 bool free=true;
 for(int i=0;i<LANDMARKS;i++){
   Mesh own;
   Works(own,1,1).raise(i);
   auto blame=[&](const char* what,V p){printf("The %s %s at %.0f %.0f %.0f\n",names[i],what,p.x,p.y,p.z);free=false;};
   auto stands=[&](V p){
     if(p.y>floorAt(p.x,p.z)+overhead||p.y<floorAt(p.x,p.z)+.8f)return true;
     if(streetAt(p.x,p.z).gap<-kerb){blame("blocks a street",p);return false;}
     if(bank(p.x,p.z)<quayFrom){blame("stands in the river",p);return false;}
     if(pierGap(p.x,p.z)<0){blame("stands in a pillar",p);return false;}
     if(keepGap(p.x,p.z)<0){blame("stands in a tower",p);return false;}
     for(int k=0;k<LANDMARKS;k++)if(Site s=siteAt(k);k!=i&&hypotf(p.x-s.x,p.z-s.z)<fminf(s.hx,s.hz)){blame("stands in another landmark",p);return false;}
     return true;
   };
   for(V p:own.vertices)if(!stands(p))break;
 }
 require(free,"A landmark of the floor is in the way");
 printf("%d landmarks of the floor keep the streets, the river, the pillars and the towers free\n",int(LANDMARKS));
}
void greyInDaylight(const Mesh& m){
 constexpr float bright=.62f,lost=.005f,town=60,poolX=-241,poolZ=520,poolR=216;
 float all=0,white=0;
 for(size_t i=0;i<m.faces.size();i++){
   if(m.faces[i].mat!=CAVERN_MASS)continue;
   V a=m.vertices[3*i],b=m.vertices[3*i+1],c=m.vertices[3*i+2],p=(a+b+c)/3,out=cross(b-a,c-a);
   if(hypotf(p.x-poolX,p.z-poolZ)>poolR||p.y>bed+town||fabsf(out.y)<.5f*len(out))continue;
   float area=.5f*len(out),scaled=m.faces[i].seed*SKINS;
   int skin=int(scaled);
   all+=area;
   if((skin==STONE||skin==STEEL)&&scaled-skin>bright)white+=area;
 }
 require(all>40000,"The daylight falls on no roofs");
 printf("Daylight: %.0f m2 of roofs and ground, %.2f%% of it pale\n",all,100*white/all);
 require(white<lost*all,"Pale crumbs lie in the daylight");
}
}
void ferryLeaves(){
 auto pose=depths::camera(ferryGone);
 V eye=v(float(pose.x),float(pose.y),float(pose.z)),end=ferryAt(ferryGone).o+Z*(hullHalf[BARGE]+2),through=mix(eye,end,(depths::vault-eye.y)/(end.y-eye.y));
 require(eye.y>depths::vault&&through.z<-depths::gateZ,"The ferry under the shaft goes while it can be seen");
}
int main()try{
 Mesh m;cavern::raise(m);
 size_t bare=m.faces.size();
 boardsHang(m);rings(m);
 settle(m);
 printf("%zu triangles belong to its people\n",m.faces.size()-bare);
 ferryLeaves();shell(m);horizon(m);clearance(m);outlook(m);traffic(m);flights(m);district(m);landmarks();greyInDaylight(m);airIsClear(m);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
