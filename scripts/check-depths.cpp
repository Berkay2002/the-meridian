#include "../src/world.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr double enter=shot::leave,leave=shot::rejoin;
constexpr int workers=10;

template<class F> void parallel(int first,int last,F work){
 std::atomic<int> next{first};
 std::mutex lock;std::string failure;
 std::vector<std::thread> pool;
 for(int i=0;i<workers;i++)pool.emplace_back([&]{
   for(int k;(k=next++)<last;)try{work(k);}
   catch(const std::exception& e){std::lock_guard<std::mutex> hold(lock);failure=e.what();next=last;}
 });
 for(auto& worker:pool)worker.join();
 if(!failure.empty())throw std::runtime_error(failure);
}
struct Peak{
 double value=0,at=0;
 void raise(double x,double t){if(x>value){value=x;at=t;}}
};
using Sample=std::array<double,7>;
Sample sample(const shot::Pose& p){return {p.x,p.y,p.z,p.yaw,p.pitch,p.roll,p.vfov};}
Sample slope(double at,double side,int order){
 constexpr double h=1./240;
 auto f=[&](int k){return sample(shot::film(at+side*(k*h+1e-9)));};
 Sample a=f(0),b=f(1),c=f(2),d=f(3),e=f(4),out{};
 for(int i=0;i<7;i++){
   if(order==0)out[i]=a[i];
   if(order==1)out[i]=side*(-25*a[i]+48*b[i]-36*c[i]+16*d[i]-3*e[i])/(12*h);
   if(order==2)out[i]=(35*a[i]-104*b[i]+114*c[i]-56*d[i]+11*e[i])/(12*h*h);
 }
 return out;
}
void joins(){
 const double allowance[3][7]={{1e-5,1e-5,1e-5,1e-5,1e-5,1e-5,1e-5},{.002,.002,.002,.002,.002,.002,.002},{.35,.35,.35,.35,.35,.35,.35}};
 const char* kind[]={"position","velocity","acceleration"};
 for(double at:{enter,leave})for(int order=0;order<3;order++){
   Sample a=slope(at,-1,order),b=slope(at,1,order);
   double worst=0;
   for(int i=0;i<7;i++){
     worst=std::max(worst,fabs(a[i]-b[i]));
     require(fabs(a[i]-b[i])<=allowance[order][i],"The underworld camera does not join the present film");
   }
   printf("Join at %.0f s, %s: largest difference %.2g\n",at,kind[order],worst);
 }
}
struct Turn{V right,up,front;};
void motion(){
 constexpr double dt=1./96;
 Peak speed,accel,turning,swing,lens,roll,slow,fast;
 slow.value=-100;
 std::array<double,3> last{},velocity{},before{};
 shot::Basis previous{};
 bool ready=false;int seen=0;
 std::array<double,3> spin{},spun{};
 for(int k=int(enter/dt);k<=int(leave/dt);k++){
   double t=k*dt;
   auto p=shot::film(t),q=shot::film(t+dt),r=shot::film(t-dt);
   std::array<double,3> v0{(q.x-r.x)/(2*dt),(q.y-r.y)/(2*dt),(q.z-r.z)/(2*dt)};
   std::array<double,3> a{(q.x-2*p.x+r.x)/(dt*dt),(q.y-2*p.y+r.y)/(dt*dt),(q.z-2*p.z+r.z)/(dt*dt)};
   double pace=sqrt(v0[0]*v0[0]+v0[1]*v0[1]+v0[2]*v0[2]);
   speed.raise(pace,t);accel.raise(sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]),t);
   lens.raise(fabs(q.vfov-r.vfov)/(2*dt),t);roll.raise(fabs(p.roll),t);
   shot::Basis b=shot::basis(p),c=shot::basis(q);
   std::array<double,3> w{};
   for(auto pair:{std::pair<const double*,const double*>{b.r,c.r},{b.u,c.u},{b.f,c.f}}){
     const double* m=pair.first;double n[3];
     for(int i=0;i<3;i++)n[i]=(pair.second[i]-m[i])/dt;
     w[0]+=.5*(m[1]*n[2]-m[2]*n[1]);w[1]+=.5*(m[2]*n[0]-m[0]*n[2]);w[2]+=.5*(m[0]*n[1]-m[1]*n[0]);
   }
   for(double& x:w)x*=180/3.14159265358979;
   turning.raise(sqrt(w[0]*w[0]+w[1]*w[1]+w[2]*w[2]),t);
   if(ready)swing.raise(sqrt(pow(w[0]-spin[0],2)+pow(w[1]-spin[1],2)+pow(w[2]-spin[2],2))/dt,t);
   spin=w;ready=true;
   if(t>=107&&t<=116.5){slow.raise(-pace,t);fast.raise(pace,t);seen++;require(p.y>depths::ground+1.3&&p.y<depths::ground+2.4,"Street camera left head height");}
 }
 printf("Greatest speed %.0f m/s at %.2f, acceleration %.0f m/s2 at %.2f, turn %.1f deg/s at %.2f, turn change %.0f deg/s2 at %.2f, lens %.1f deg/s, roll %.1f deg\n",
        speed.value,speed.at,accel.value,accel.at,turning.value,turning.at,swing.value,swing.at,lens.value,roll.value);
 printf("Street speed %.2f to %.2f m/s\n",-slow.value,fast.value);
 require(accel.value<200&&turning.value<45&&swing.value<56&&lens.value<6&&roll.value<8,"Camera moves too abruptly");
 require(-slow.value>3&&fast.value<6,"Street speed outside 3 to 6 m/s");
}
float distance(V p,V a,V b,V c){
 V ab=b-a,ac=c-a,ap=p-a;
 float d1=dot(ab,ap),d2=dot(ac,ap);
 if(d1<=0&&d2<=0)return len(ap);
 V bp=p-b;float d3=dot(ab,bp),d4=dot(ac,bp);
 if(d3>=0&&d4<=d3)return len(bp);
 float vc=d1*d4-d3*d2;
 if(vc<=0&&d1>=0&&d3<=0)return len(ap-ab*(d1/(d1-d3)));
 V cp=p-c;float d5=dot(ab,cp),d6=dot(ac,cp);
 if(d6>=0&&d5<=d6)return len(cp);
 float vb=d5*d2-d1*d6;
 if(vb<=0&&d2>=0&&d6<=0)return len(ap-ac*(d2/(d2-d6)));
 float va=d3*d6-d5*d4;
 if(va<=0&&d4-d3>=0&&d5-d6>=0)return len(bp-(c-b)*((d4-d3)/((d4-d3)+(d5-d6))));
 float w=1/(va+vb+vc);
 return len(ap-ab*(vb*w)-ac*(vc*w));
}
float nearest(const Mesh& m,V p,float reach,size_t* which=nullptr){
 float best=reach;
 for(size_t i=0;i<m.faces.size();i++){
   if(m.faces[i].mat==DEEP_WATER&&m.faces[i].normal.y<.9f)continue;
   const V* q=&m.vertices[3*i];
   if((q[0].x>p.x+best&&q[1].x>p.x+best&&q[2].x>p.x+best)||(q[0].x<p.x-best&&q[1].x<p.x-best&&q[2].x<p.x-best)||
      (q[0].z>p.z+best&&q[1].z>p.z+best&&q[2].z>p.z+best)||(q[0].z<p.z-best&&q[1].z<p.z-best&&q[2].z<p.z-best)||
      (q[0].y>p.y+best&&q[1].y>p.y+best&&q[2].y>p.y+best)||(q[0].y<p.y-best&&q[1].y<p.y-best&&q[2].y<p.y-best))continue;
   float d=distance(p,q[0],q[1],q[2]);
   if(d<best){best=d;if(which)*which=i;}
 }
 return best;
}
bool drops(U mat){return mat==DEEP_WATER;}
void life(const Mesh& fixed){
 std::vector<float> gap(size_t((leave-enter)*24)+1),still(gap.size());
 std::vector<V> where(gap.size());std::vector<U> what(gap.size());
 std::atomic<size_t> count{0},corners{0};
 std::mutex lock;float quickest=0,swiftest=0,officer=100;V racer=rgb(0);double quickestAt=0;U quickestMat=0;
 parallel(int(depths::opens*24),int(depths::closes*24),[&](int f){
   double t=f/24.;
   Mesh a,b;depths::scene(a,t);depths::scene(b,t+1./48);
   size_t street=a.faces.size();
   cavern::scene(a,t);cavern::scene(b,t+1./48);
   require(a.faces.size()==b.faces.size()&&a.smoothing.size()==b.smoothing.size(),"Underworld motion changed topology in an exposure");
   size_t expected=count.exchange(street);
   require(!expected||expected==street,"Underworld motion changed topology between frames");
   float peak=0,craft=0;U mat=0;V flyer=rgb(0);
   for(size_t i=0;i<a.vertices.size();i++){
     V p=a.vertices[i];
     require(std::isfinite(p.x+p.y+p.z),"Invalid underworld motion");
     require(a.faces[i/3].mat==b.faces[i/3].mat&&a.faces[i/3].smooth==b.faces[i/3].smooth,"Underworld materials moved in an exposure");
     float move=len(b.vertices[i]-p);
     if(drops(a.faces[i/3].mat)){require(move<.6f,"A drop wrapped inside an exposure");continue;}
     if(a.faces[i/3].mat==DEEP_FIRE)continue;
     if(p.y>depths::craftFloor){if(move>craft){craft=move;flyer=p;}continue;}
     if(move>peak){peak=move;mat=a.faces[i/3].mat;}
   }
   if(t>=enter&&t<=leave){
     auto pose=depths::camera(t);
     V eye=v(float(pose.x),float(pose.y),float(pose.z));
     int k=f-int(enter*24);
     size_t hit=0;
     still[k]=eye.y<3?nearest(fixed,eye,3,&hit):3;
     if(still[k]<3){where[k]=(fixed.vertices[3*hit]+fixed.vertices[3*hit+1]+fixed.vertices[3*hit+2])/3;what[k]=fixed.faces[hit].mat;}
     Mesh solid;
     for(size_t i=0;i<a.faces.size();i++)if(!drops(a.faces[i].mat)){solid.faces.push_back(a.faces[i]);solid.vertices.insert(solid.vertices.end(),&a.vertices[3*i],&a.vertices[3*i]+3);}
     gap[k]=nearest(solid,eye,3);
     std::lock_guard<std::mutex> hold(lock);
     for(int id:{0,1})officer=fminf(officer,len(depths::walkAt(id,float(t))+Y*1.6f-eye));
   }
   std::lock_guard<std::mutex> hold(lock);
   if(craft>swiftest){swiftest=craft;racer=flyer;}
   if(peak>quickest){quickest=peak;quickestAt=t;quickestMat=mat;}
 });
 printf("%zu moving triangles, fastest point %.3f m per exposure at %.2f s (material %u), overhead %.3f m at %.1f %.1f %.1f\n",count.load(),quickest,quickestAt,quickestMat,swiftest,racer.x,racer.y,racer.z);
 struct Span{double from,to;float least;const char* name;};
 bool safe=true;
 for(Span s:{Span{97.5,102.75,2.5f,"fall"},{102.75,103,2.5f,"ceiling"},{103,105.75,2.99f,"glide"},{105.75,106.5,1.6f,"landing"},{106.5,117.5,.72f,"street"},{117.5,126,1.f,"ascent"}}){
   float least=100,moving=100;double at=s.from,when=s.from;
   for(int f=int(s.from*24);f<int(s.to*24);f++){
     int k=f-int(enter*24);
     if(still[k]<least){least=still[k];at=f/24.;}
     if(gap[k]<moving){moving=gap[k];when=f/24.;}
   }
   int k=int(at*24+.5)-int(enter*24);
   printf("%s: %.2f m to the set at %.2f s (material %u at %.1f %.1f %.1f), %.2f m to anything moving at %.2f s\n",s.name,least,at,what[k],where[k].x,where[k].y,where[k].z,moving,when);
   safe&=least>=s.least&&moving>=.85f;
 }
 require(safe,"Camera passes too close");
 require(quickest<.34f&&swiftest<1,"Underworld motion jumps");
 printf("Officers pass %.2f m from the lens\n",officer);
 require(officer>1.6f,"Officers walk into the lens");
}
void gaits(){
 struct Walk{const char* name;const depths::Gait& gait;float length;};
 for(Walk w:{Walk{"Runner",depths::flight,8.8f},{"Walker",depths::trudge,5.6f}}){
   constexpr float step=.002f,rest=.049f;
   int landings=0;float slide=0,first=0;
   for(int k:{0,1}){
     V last=depths::tread(w.gait,0,k);
     for(float span=step;span<w.length;span+=step){
       V foot=depths::tread(w.gait,span,k);
       bool up=foot.y>rest,was=last.y>rest;
       float ahead=(foot.z-last.z)*w.gait.tall;
       if(up&&was)require(ahead>-1e-5f,"A lifted foot moves backwards");
       if(!up&&!was)slide=fmaxf(slide,fabsf(ahead+step));
       if(!up&&was){
         require(foot.z>.1f,"A foot lands behind the body");
         if(!landings++||span<first)first=span;
       }
       last=foot;
     }
   }
   printf("%s: %d landings, first after %.3f m, then every %.3f m, planted foot slides %.4f m per %.3f m\n",w.name,landings,first,PI/w.gait.pace,slide,step);
   require(landings>=5&&slide<.0002f,"A planted foot slides");
 }
}
void vermin(const Mesh& fixed){
 float gap=1;
 for(float t=depths::scurries;t<depths::clangs;t+=1/96.f)gap=fminf(gap,nearest(fixed,depths::vermin(depths::scurry(t))+Y*.12f,1));
 for(float hit:{.17f,.2975f})require(depths::rattle(depths::clangs+hit)<1e-4f&&depths::rattle(depths::clangs+hit-.05f)>.005f,"The loose sheet misses its sound");
 printf("Animal runs %.2f m clear of the set\n",gap);
 require(gap>.06f,"Animal runs through the set");
}
void footing(const Mesh& fixed){
 constexpr float cell=.03f,halfX=10,fromZ=-56,toZ=20,above=.45f,allowed=.05f;
 constexpr int across=int(2*halfX/cell),along=int((toZ-fromZ)/cell);
 std::vector<float> top(size_t(across)*along,-1.f);
 for(size_t k=0;k<fixed.faces.size();k++){
   const V* q=&fixed.vertices[3*k];
   float high=fmaxf(q[0].y,fmaxf(q[1].y,q[2].y))-depths::ground;
   if(high>above||high<0||fabsf(fixed.faces[k].normal.y)<.62f)continue;
   int i0=std::max(0,int((fminf(q[0].x,fminf(q[1].x,q[2].x))+halfX)/cell)),i1=std::min(across-1,int((fmaxf(q[0].x,fmaxf(q[1].x,q[2].x))+halfX)/cell));
   int j0=std::max(0,int((fminf(q[0].z,fminf(q[1].z,q[2].z))-fromZ)/cell)),j1=std::min(along-1,int((fmaxf(q[0].z,fmaxf(q[1].z,q[2].z))-fromZ)/cell));
   for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
     float x=(i+.5f)*cell-halfX,z=(j+.5f)*cell+fromZ;
     auto edge=[&](V a,V b){return (b.x-a.x)*(z-a.z)-(b.z-a.z)*(x-a.x);};
     float a=edge(q[0],q[1]),b=edge(q[1],q[2]),c=edge(q[2],q[0]),whole=a+b+c;
     if(whole==0||!((a>=0&&b>=0&&c>=0)||(a<=0&&b<=0&&c<=0)))continue;
     float& best=top[size_t(j)*across+i];
     best=fmaxf(best,(b*q[0].y+c*q[1].y+a*q[2].y)/whole-depths::ground);
   }
 }
 std::mutex lock;float deepest=0,when=0;V where=rgb(0);size_t soles=0;
 parallel(2540/4,2820/4,[&](int k){
   float t=k*4/24.f,worst=0;V at=rgb(0);size_t seen=0;
   Mesh one;depths::Life{one,t}.people();
   for(V p:one.vertices){
     float y=p.y-depths::ground;
     int i=int((p.x+halfX)/cell),j=int((p.z-fromZ)/cell);
     V hidden=p-depths::slit();
     if(y>.1f||y<0||i<0||j<0||i>=across||j>=along||(fabsf(hidden.x)<1&&fabsf(hidden.z)<1.3f))continue;
     seen++;
     float over=top[size_t(j)*across+i]-y;
     if(over>worst){worst=over;at=p;}
   }
   std::lock_guard<std::mutex> hold(lock);
   soles+=seen;if(worst>deepest){deepest=worst;where=at;when=t;}
 });
 printf("Soles sink at most %.3f m into the ground at %.2f s (%.1f %.1f), %zu points\n",deepest,when,where.x,where.z,soles);
 require(soles>1000&&deepest<allowed,"Somebody stands inside the paving or the rubble");
}
struct Roof{
 static constexpr float cell=5,reach=depths::cavernSeen;
 static constexpr int across=int(2*reach/cell);
 std::vector<float> under=std::vector<float>(size_t(across)*across,1.f);
 float& at(float x,float z){
   auto place=[](float a){return size_t(std::min(across-1,std::max(0,int((a+reach)/cell))));};
   return under[place(z)*across+place(x)];
 }
};
void opening(const Mesh& city,Roof roof){
 int above=0,rail=0,bare=0;V foot=rgb(0),bared=rgb(0);
 for(size_t i=0;i<city.faces.size();i++){
   const V* q=&city.vertices[3*i];
   if(len(cross(q[1]-q[0],q[2]-q[0]))<1e-7f)continue;
   V lo=v(fminf(q[0].x,fminf(q[1].x,q[2].x)),fminf(q[0].y,fminf(q[1].y,q[2].y)),fminf(q[0].z,fminf(q[1].z,q[2].z)));
   V hi=v(fmaxf(q[0].x,fmaxf(q[1].x,q[2].x)),fmaxf(q[0].y,fmaxf(q[1].y,q[2].y)),fmaxf(q[0].z,fmaxf(q[1].z,q[2].z)));
   constexpr float skin=.02f;
   auto crosses=[&](float x,float z){
     if(lo.x>=x-skin||hi.x<=-x+skin||lo.z>=z-skin||hi.z<=-z+skin)return false;
     for(int k=0;k<3;k++){
       V a=q[k],b=q[(k+1)%3],c=q[(k+2)%3];
       float nx=b.z-a.z,nz=a.x-b.x,scale=sqrtf(nx*nx+nz*nz);
       if(scale<1e-5f)continue;
       nx/=scale;nz/=scale;
       float edge=nx*a.x+nz*a.z,tip=nx*c.x+nz*c.z,half=fabsf(nx)*(x-skin)+fabsf(nz)*(z-skin);
       if(fminf(edge,tip)>=half||fmaxf(edge,tip)<=-half)return false;
     }
     return true;
   };
   U mat=city.faces[i].mat;
   if(!depths::surface(mat)){
     if(lo.y<1500&&hi.y>-3.9f&&crosses(depths::mouthX,depths::mouthZ)&&mat!=CITY)above++;
     if(hi.y>.03f&&lo.y<2.6f&&crosses(depths::railX,depths::railZ)&&mat!=CITY&&mat!=RED)rail++;
     if(mat!=CITY&&lo.y<depths::vault)for(int k=0;k<3;k++){
       if(!depths::within(q[k],Roof::reach-Roof::cell))continue;
       if(q[k].y<foot.y)foot=q[k];
       float stone=0;
       for(int i=-1;i<2;i++)for(int j=-1;j<2;j++)stone=fminf(stone,roof.at(q[k].x+i*Roof::cell,q[k].z+j*Roof::cell));
       if(q[k].y<stone+.5f){bare++;bared=q[k];}
     }
     if(mat==CITY&&hi.y>-9&&crosses(depths::mouthX,depths::mouthZ))above++;
   }
 }
 printf("%d faces of the upper city in the opening, %d inside the rail, deepest foundation at %.1f %.1f %.1f, %d corners bare (last at %.1f %.1f %.1f)\n",above,rail,foot.x,foot.y,foot.z,bare,bared.x,bared.y,bared.z);
 require(!above&&!rail,"The upper city blocks the underworld");
 require(!bare,"A foundation of the upper city hangs into the cavern");
 int covered=0;
 for(int i=0;i<41;i++)for(int j=0;j<61;j++){
   float x=-20+i*1.f+.013f,z=-30+j*1.f+.017f;
   if(fabsf(x)<depths::mouthX+.5f&&fabsf(z)<depths::mouthZ+.5f)continue;
   bool found=false;
   for(size_t k=0;k<city.faces.size()&&!found;k++){
     if(city.faces[k].mat!=ROAD||city.faces[k].normal.y<.9f)continue;
     const V* q=&city.vertices[3*k];
     auto edge=[&](V a,V b){return (b.x-a.x)*(z-a.z)-(b.z-a.z)*(x-a.x);};
     float a=edge(q[0],q[1]),b=edge(q[1],q[2]),c=edge(q[2],q[0]);
     found=(a>=0&&b>=0&&c>=0)||(a<=0&&b<=0&&c<=0);
   }
   require(found,"Street paving has a hole beside the opening");
   covered++;
 }
 printf("Paving is whole at %d points round the opening\n",covered);
}
Roof ceiling(const Mesh& fixed){
 constexpr float cell=Roof::cell,reach=Roof::reach;
 constexpr int across=Roof::across;
 Roof roof;
 V summit=v(0,-1e9f,0);
 for(size_t k=0;k<fixed.faces.size();k++){
   const V* q=&fixed.vertices[3*k];
   V lo=v(fminf(q[0].x,fminf(q[1].x,q[2].x)),0,fminf(q[0].z,fminf(q[1].z,q[2].z)));
   V hi=v(fmaxf(q[0].x,fmaxf(q[1].x,q[2].x)),0,fmaxf(q[0].z,fmaxf(q[1].z,q[2].z)));
   float top=fmaxf(q[0].y,fmaxf(q[1].y,q[2].y)),foot=fminf(q[0].y,fminf(q[1].y,q[2].y));
   if(hi.x>depths::wellX+3||lo.x<-depths::wellX-3||hi.z>depths::wellZ+3||lo.z<-depths::wellZ-3)if(top>summit.y)summit=v(lo.x,top,lo.z);
   if(foot<depths::ceilingFloor)continue;
   int i0=std::max(0,int((lo.x+reach)/cell)),i1=std::min(across-1,int((hi.x+reach)/cell));
   int j0=std::max(0,int((lo.z+reach)/cell)),j1=std::min(across-1,int((hi.z+reach)/cell));
   for(int i=i0;i<=i1;i++)for(int j=j0;j<=j1;j++){
     float x=(i+.503f)*cell-reach,z=(j+.507f)*cell-reach;
     auto edge=[&](V a,V b){return (b.x-a.x)*(z-a.z)-(b.z-a.z)*(x-a.x);};
     float a=edge(q[0],q[1]),b=edge(q[1],q[2]),c=edge(q[2],q[0]);
     if((a>=0&&b>=0&&c>=0)||(a<=0&&b<=0&&c<=0)){
       float whole=a+b+c;
       float& low=roof.under[size_t(j)*across+i];
       if(whole!=0)low=fminf(low,(b*q[0].y+c*q[1].y+a*q[2].y)/whole);
     }
   }
 }
 int holes=0,seen=0;V hole=rgb(0);
 for(int j=0;j<across;j++)for(int i=0;i<across;i++){
   V p=v((i+.503f)*cell-reach,0,(j+.507f)*cell-reach);
   if(!depths::within(p,reach)||(fabsf(p.x)<depths::mouthX+1&&fabsf(p.z)<depths::mouthZ+1))continue;
   seen++;
   if(roof.under[size_t(j)*across+i]>0){holes++;hole=p;}
 }
 printf("Cavern roof: %d of %d points open (last at %.0f %.0f), highest stone at %.1f %.1f %.1f\n",holes,seen,hole.x,hole.z,summit.x,summit.y,summit.z);
 require(!holes,"The upper world can be seen through the roof of the cavern");
 require(summit.y<-3,"The cavern reaches the street above");
 return roof;
}
void shaft(const Mesh& fixed){
 constexpr int across=24,along=56;
 constexpr float under=-12;
 std::atomic<int> open{0};
 parallel(0,across*along,[&](int i){
   float x=((i%across+.5f)/across*2-1)*depths::mouthX,z=((i/across+.5f)/along*2-1)*depths::mouthZ;
   for(size_t k=0;k<fixed.faces.size();k++){
     const V* q=&fixed.vertices[3*k];
     if(fmaxf(q[0].y,fmaxf(q[1].y,q[2].y))<under)continue;
     auto edge=[&](V a,V b){return (b.x-a.x)*(z-a.z)-(b.z-a.z)*(x-a.x);};
     float a=edge(q[0],q[1]),b=edge(q[1],q[2]),c=edge(q[2],q[0]);
     if((a>0&&b>0&&c>0)||(a<0&&b<0&&c<0)){
       require(fixed.faces[k].mat!=DEEP_SHADE,"A blind plate covers the opening");
       return;
     }
   }
   open++;
 });
 printf("Opening is clear to %.0f m at %d of %d points\n",under,open.load(),across*along);
 require(open>.88f*across*along,"The opening is blocked under the street");
}
void crowd(){
 MarketCrowd people;
 float gap=100;int beside=0;
 for(auto& state:people.samples)for(auto& a:state){
   float x=fabsf(a.p.x)-depths::railX,z=fabsf(a.p.z)-depths::railZ;
   gap=fminf(gap,fmaxf(x,z));
   beside+=z<0&&x<1.6f;
 }
 printf("Crowd stays %.2f m outside the rail, %d steps beside it\n",gap,beside);
 require(gap>.33f&&beside>1000,"Crowd does not walk round the opening");
}
void seclusion(const Mesh& fixed){
 constexpr int turnFrame=int(shot::turn*shot::fps),columns=56,rows=32;
 std::atomic<int> hidden{0};
 for(int frame:{turnFrame-1,turnFrame}){
   Cam eye=filmView(shot::moment(frame));
   parallel(0,columns*rows,[&](int i){
     float x=2*(i%columns+.5f)/columns-1,y=1-2*(i/columns+.5f)/rows;
     V d=unit(eye.f+eye.r*x+eye.u*y);
     float reach=d.y>0?-eye.o.y/d.y:1e6f;
     bool shut=depths::outward(reach)!=reach;
     for(size_t k=0;k<fixed.faces.size()&&!shut;k++){
       V a=fixed.vertices[3*k],e=fixed.vertices[3*k+1]-a,f=fixed.vertices[3*k+2]-a;
       V p=cross(d,f);float det=dot(e,p);
       if(det==0)continue;
       V s=eye.o-a;float u=dot(s,p)/det;
       if(u<0||u>1)continue;
       V q=cross(s,e);float w=dot(d,q)/det;
       if(w<0||u+w>1)continue;
       float t=dot(f,q)/det;
       shut=t>0&&t<reach;
     }
     require(shut,"The upper world can be seen where story time jumps");
     hidden++;
   });
 }
 printf("Story time jumps out of sight: %d of %d rays end below the street\n",hidden.load(),2*columns*rows);
}
void lamps(const Mesh& fixed){
 for(int i:{depths::TRAIN,depths::BULKHEAD,depths::TUBE,depths::DOOR,depths::SIGN}){
   V p=depths::lampAt(i,105).p;float best=100;
   int face=i==depths::TRAIN?depths::trainBulb:i;
   for(size_t k=0;k<fixed.faces.size();k++)if(fixed.faces[k].mat==DEEP_LAMP&&int(fixed.faces[k].seed*16)==face)
     best=fminf(best,distance(p,fixed.vertices[3*k],fixed.vertices[3*k+1],fixed.vertices[3*k+2]));
   require(best<.6f,"A lamp and its light are apart");
 }
 for(double t:{112.6,114.3,116.}){
   Mesh a;depths::scene(a,t);
   for(int i:{depths::SEARCH,depths::HAND,depths::SECOND,depths::PENDANT}){
     V p=depths::lampAt(i,float(t)).p;float best=100;
     for(size_t k=0;k<a.faces.size();k++)if(a.faces[k].mat==DEEP_LAMP&&int(a.faces[k].seed*16)==i)
       best=fminf(best,distance(p,a.vertices[3*k],a.vertices[3*k+1],a.vertices[3*k+2]));
     require(best<.12f,"A carried lamp and its light are apart");
   }
 }
 auto pose=depths::camera(depths::caught);
 V eye=v(float(pose.x),float(pose.y),float(pose.z));
 auto a=depths::lampAt(depths::SEARCH,depths::caught);
 require(depths::cone(a,unit(eye-a.p))>.9f,"The searchlight misses the camera");
 auto glare=[](float t){
   auto pose=depths::camera(t);
   auto a=depths::lampAt(depths::SEARCH,t);
   return depths::glareLevel(t,dot(a.axis,unit(v(float(pose.x),float(pose.y),float(pose.z))-a.p)));
 };
 float peakAt=0,peakLevel=0;
 for(float t=112;t<118;t+=1/24.f){
   if(glare(t)>peakLevel){peakLevel=glare(t);peakAt=t;}
   require(fabsf(t-depths::caught)<1||(glare(t)<.02f&&depths::floodLevel(t)<=0),"The red glare shines outside its moment");
 }
 require(peakLevel>.95f&&fabsf(peakAt-depths::caught)<.09f&&depths::floodLevel(depths::caught)>=1,"The red glare misses its moment");
 require(len(depths::lampAt(depths::FLOOD,depths::caught).p-a.p)<1e-3f,"The flood leaves the searchlight");
 {
   constexpr float homeward=119.5f;
   Mesh a;depths::scene(a,homeward);
   V craft=depths::patrolCraft(homeward);float best=100;
   for(size_t k=0;k<a.faces.size();k++)if(a.faces[k].mat==DEEP_LAMP&&int(a.faces[k].seed*16)==depths::SEARCH)best=fminf(best,len(a.vertices[3*k]-craft));
   require(best<3.6f,"The searchlight is not home under its craft");
 }
 int filled=0,mouth=0,stray=0;
 for(float x=-1.2f;x<=1.2f;x+=.02f)for(float z=-1.2f;z<=1.2f;z+=.02f){
   bool sun=depths::throughWell(cavern::skylight()+v(x*depths::openingRadius,-.1f,z*depths::openingRadius),unit(v(depths::sunLean,1,0)))>=1,within=x*x+z*z<1.001f;
   mouth+=within;filled+=within&&sun;stray+=!within&&sun;
 }
 require(filled>.8f*mouth&&!stray,"The daylight does not fill the opening");
 printf("Lamps sit in their fittings and the searchlight finds the camera\n");
}
}
int main(int argc,char** argv)try{
 joins();motion();gaits();
 Mesh set;depths::build(set);cavern::build(set);
 lamps(set);seclusion(set);vermin(set);footing(set);shaft(set);
 Roof roof=ceiling(set);
 std::string failure;
 std::thread upstairs([&]{
   try{
     crowd();
     Mesh city;Params p{};district(city,p,true);
     opening(city,roof);
   }catch(const std::exception& e){failure=e.what();}
 });
 std::string own;
 try{life(set);}catch(const std::exception& e){own=e.what();}
 upstairs.join();
 if(!own.empty())throw std::runtime_error(own);
 if(!failure.empty())throw std::runtime_error(failure);
 printf("%zu fixed triangles below the street\n",set.faces.size());
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
