#pragma once
#include "mesh.h"
#include "survey.h"
#include <vector>

namespace outskirts {
constexpr float oldTownCentre=-1600,reach=45700,routeCeiling=1900,axisHalf=260,boulevardHalf=190;
constexpr float lip=2.5f,cellar=95;
enum Crown{Stepped,Hipped,Wedge,crownCount};

inline float ring(V p){
 float edge=fmaxf(fabsf(p.x),fabsf(p.z-oldTownCentre));
 return edge-7250-310*sinf(.00093f*p.x+.0007f*p.z)-190*cosf(.0017f*p.z-.0006f*p.x);
}
struct Massing{
 Mesh& m;V base,side,fore;float tone;Material skin;
 Massing(Mesh& mesh,V p,float yaw,float shade,Material mat):m(mesh),base(p),side(v(cosf(yaw),0,-sinf(yaw))),fore(v(sinf(yaw),0,cosf(yaw))),tone(shade),skin(mat){}
 V at(float x,float z,float h)const{return base+side*x+fore*z+Y*h;}
 void roof(V top,V u,V n){
   float rim=fminf(.13f,fmaxf(.055f,9/fminf(len(u),len(n))));
   m.seed=.91f;m.panel(top,n,u,TOWN_EDGE);
   m.seed=.05f+.12f*tone;m.panel(top+Y*lip,n*(1-rim),u*(1-rim),TOWN_ROOF);
 }
 void walls(V o,V u,V n,V h,U mat){
   m.seed=tone;
   m.panel(o+u,h,n,mat);m.panel(o-u,n,h,mat);m.panel(o+n,u,h,mat);m.panel(o-n,h,u,mat);
 }
 void tier(float x,float z,float a,float b,float lo,float hi,U mat){
   V u=side*(.5f*a),n=fore*(.5f*b);
   walls(at(x,z,.5f*(lo+hi)),u,n,Y*(.5f*(hi-lo)),mat);
   roof(at(x,z,hi),u,n);
 }
 void tier(float x,float z,float a,float b,float lo,float hi){tier(x,z,a,b,lo,hi,skin);}
 void link(float x,float z,float a,float b,float lo,float hi){
   tier(x,z,a,b,lo,hi,TOWN_GLASS);
   m.seed=.1f;m.panel(at(x,z,lo),side*(.5f*a),fore*(.5f*b),TOWN_ROOF);
 }
 void hip(float x,float z,float a,float b,float lo,float hi,float scale){
   V u=side*(.5f*a),n=fore*(.5f*b),p=at(x,z,lo),q=at(x,z,hi);
   V low[]={p-u-n,p-u+n,p+u+n,p+u-n},high[]={q-(u+n)*scale,q+(n-u)*scale,q+(u+n)*scale,q+(u-n)*scale};
   m.seed=.2f+.2f*tone;
   for(int k=0;k<4;k++)m.quad(low[k],low[(k+1)%4],high[(k+1)%4],high[k],TOWN_ROOF);
   m.seed=.94f;m.panel(q,n*scale,u*scale,TOWN_EDGE);
 }
 void wedge(float x,float z,float a,float b,float lo,float hi,bool turned){
   V u=side*(.5f*a),n=fore*(turned?-.5f*b:.5f*b),p=at(x,z,lo),t=Y*(hi-lo);
   if(turned)u=-u;
   m.seed=tone;
   m.quad(p-u-n,p-u-n+t,p+u-n+t,p+u-n,skin);
   m.tri(p+u-n,p+u-n+t,p+u+n,skin);m.tri(p-u+n,p-u-n+t,p-u-n,skin);
   m.seed=.12f;m.quad(p-u-n+t,p-u+n,p+u+n,p+u-n+t,TOWN_ROOF);
 }
 void crown(float x,float z,float a,float b,float lo,float hi,int kind,bool turned){
   float rise=hi-lo;
   if(kind==Hipped){
     tier(x,z,.86f*a,.86f*b,lo,lo+.34f*rise,TOWN_GLASS);
     hip(x,z,.82f*a,.82f*b,lo+.34f*rise+lip,hi,.26f);
   }else if(kind==Wedge){
     tier(x,z,.9f*a,.9f*b,lo,lo+.3f*rise,TOWN_GLASS);
     wedge(x,z,.84f*a,.84f*b,lo+.3f*rise+lip,hi,turned);
   }else{
     tier(x,z,.78f*a,.78f*b,lo,lo+.42f*rise);
     tier(x,z,.55f*a,.55f*b,lo+.42f*rise,lo+.76f*rise,TOWN_GLASS);
     tier(x,z,.31f*a,.31f*b,lo+.76f*rise,hi);
   }
 }
 void shaft(float x,float z,float a,float b,float lo,float hi,int kind,bool turned){
   float rise=hi-lo;
   tier(x,z,a,b,lo,lo+.52f*rise);
   float drift=(turned?-.045f:.045f)*a;
   tier(x+drift,z,.84f*a,.86f*b,lo+.52f*rise,lo+.8f*rise,skin==TOWN_GLASS?TOWN_STONE:TOWN_GLASS);
   crown(x+drift,z,.8f*a,.82f*b,lo+.8f*rise,hi,kind,turned);
 }
};

inline void tower(Mesh& m,V p,float r,float h,Dice d){
 float ward=.5f+.25f*(sinf(p.x*.0021f+p.z*.0019f)+cosf(p.z*.0037f));
 int kind=int(3*ward+.8f*d())%crownCount;
 float tone=.3f+.42f*ward+.16f*d(),yaw=.4f*(d()-.5f);
 Massing body{m,p,yaw,tone,ward>.52f?TOWN_STONE:TOWN_GLASS};
 float a=1.62f*r,b=a*(.72f+.28f*d()),deck=h*(.11f+.07f*d());
 body.tier(0,0,1.16f*a,1.16f*b,-140,deck);
 body.shaft(0,0,a,b,deck,h,kind,d()>.5f);
}

struct Landmark{float x,z,yaw,radius;int kind;};
enum Monument{Arcology,Rotunda,Fins,Needle};
constexpr Landmark landmarks[]={
 {0,21350,0,1750,Arcology},{-16300,12600,.31f,1500,Rotunda},{18700,14900,-.42f,1350,Fins},
 {8700,11900,.18f,850,Needle},{-24600,19800,-.2f,1500,Arcology},{28150,15100,.21f,1450,Rotunda},{-8950,29800,.21f,900,Needle}};

inline float landmarkGap(V p){
 float gap=1.e7f;
 for(const Landmark& a:landmarks)gap=fminf(gap,hypotf(p.x-a.x,p.z-a.z)-a.radius);
 return gap;
}
inline void monument(Mesh& m,const Landmark& site){
 Massing body{m,survey::curved(v(site.x,0,site.z),0),site.yaw,.66f,TOWN_STONE};
 float r=site.radius;
 if(site.kind==Arcology){
   float size=1.62f*r,floor=-cellar;
   for(int k=0;k<6;k++){
     float top=170+2050*powf((k+1)/6.f,1.25f)*(r/1750);
     body.tier(0,0,size,.86f*size,floor,top,k%2?TOWN_GLASS:TOWN_STONE);
     if(k<4)for(int s:{-1,1})for(int t:{-1,1})
       body.tier(s*.43f*size,t*.37f*size,.09f*size,.09f*size,top,top+230-30*k);
     floor=top;size*=.77f;
   }
   body.crown(0,0,size,.86f*size,floor,floor+.27f*r,Stepped,false);
 }else if(site.kind==Rotunda){
   constexpr int n=16;
   for(int k=0;k<n;k++){
     float a=2*PI*k/n,c=cosf(a),s=sinf(a),width=2*r*.78f*tanf(PI/n);
     Massing bay{m,body.at(.78f*r*s,.78f*r*c,0),site.yaw+a,.5f+.2f*(k%2),k%2?TOWN_GLASS:TOWN_STONE};
     float h=k%4?430.f:980.f;
     bay.tier(0,0,1.02f*width,.24f*r,-cellar,h);
     if(k%4==0)bay.crown(0,0,.8f*width,.19f*r,h,1320,Hipped,false);
   }
   body.tier(0,0,.52f*r,.52f*r,-cellar,190);
   body.hip(0,0,.5f*r,.5f*r,190+lip,520,.3f);
 }else if(site.kind==Fins){
   body.tier(0,0,1.5f*r,1.06f*r,-cellar,150);
   for(int k=-1;k<=1;k++){
     float h=1540+330*(k+1),x=.46f*r*k;
     body.tier(x,0,.24f*r,.92f*r,150,.58f*h,k?TOWN_GLASS:TOWN_STONE);
     body.tier(x,.04f*r,.2f*r,.74f*r,.58f*h,.84f*h);
     body.crown(x,.06f*r,.2f*r,.62f*r,.84f*h,h,Wedge,k>0);
     if(k<1)body.link(x+.23f*r,.05f*r,.28f*r,.16f*r,.44f*h,.44f*h+66);
   }
 }else{
   body.tier(0,0,1.3f*r,1.3f*r,-cellar,130);
   for(int s:{-1,1})for(int t:{-1,1})body.shaft(s*.42f*r,t*.42f*r,.26f*r,.26f*r,130,780,Stepped,s>0);
   body.tier(0,0,.52f*r,.52f*r,130,1180);
   body.tier(0,0,.42f*r,.42f*r,1180,1890,TOWN_GLASS);
   body.shaft(0,0,.31f*r,.31f*r,1890,2860,Hipped,false);
 }
}

struct Taken{
 static constexpr float cell=70;
 static constexpr int half=int(reach/cell)+4,width=2*half;
 V middle;
 std::vector<bool> used=std::vector<bool>(size_t(width)*width);
 static int index(float t){return int(floorf(t/cell))+half;}
 static bool inside(int i,int j){return i>=0&&j>=0&&i<width&&j<width;}
 V centre(int i,int j)const{return middle+v((i-half+.5f)*cell,0,(j-half+.5f)*cell);}
 explicit Taken(const Mesh& m,V about=rgb(0)):middle(about){
   for(size_t f=0;f<m.faces.size();f++){
     if(m.faces[f].mat==CITY||fabsf(m.faces[f].normal.y)<.5f)continue;
     V t[3];
     for(int k=0;k<3;k++)t[k]=m.vertices[3*f+k]-middle;
     float x0=fminf(t[0].x,fminf(t[1].x,t[2].x)),x1=fmaxf(t[0].x,fmaxf(t[1].x,t[2].x));
     float z0=fminf(t[0].z,fminf(t[1].z,t[2].z)),z1=fmaxf(t[0].z,fmaxf(t[1].z,t[2].z));
     if(x1<-reach||x0>reach||z1<-reach||z0>reach)continue;
     float area=(t[1].x-t[0].x)*(t[2].z-t[0].z)-(t[1].z-t[0].z)*(t[2].x-t[0].x);
     for(int j=index(z0);j<=index(z1);j++)for(int i=index(x0);i<=index(x1);i++){
       if(!inside(i,j))continue;
       float x=(i-half+.5f)*cell-t[0].x,z=(j-half+.5f)*cell-t[0].z;
       float u=(x*(t[2].z-t[0].z)-z*(t[2].x-t[0].x))/area,w=((t[1].x-t[0].x)*z-(t[1].z-t[0].z)*x)/area;
       if(u>=0&&w>=0&&u+w<=1)used[size_t(j)*width+i]=true;
     }
   }
 }
 bool at(V p)const{
   int i=index(p.x-middle.x),j=index(p.z-middle.z);
   return inside(i,j)&&used[size_t(j)*width+i];
 }
};

inline bool open(V p,float margin){
 if(ring(p)<margin||hypotf(p.x,p.z)>reach||fabsf(p.x)<axisHalf||landmarkGap(p)<margin||survey::claimed(p))return false;
 V q=survey::chart(p);
 return survey::corridor(q)>margin+60&&survey::freightClear(q)>margin&&survey::stationYard(q)>margin;
}

struct Builder{
 Mesh& m;const Taken& taken;
 float yaw=0,tone=.5f;int crown=Stepped;
 void row(Massing& b,float w,float l,float h,Dice& lot){
   int n=w>560?3:2;
   float deck=fminf(150.f,.17f*h),a=.62f*w/n,depth=.31f*l;
   b.tier(0,0,w,l,-cellar,deck);
   for(int k=0;k<n;k++){
     float x=w*((k+.5f)/n-.5f);
     for(int s:{-1,1})b.shaft(x,s*.29f*l,a,depth,deck,k==n/2||n==2?h:.86f*h,crown,s>0);
     if(lot()>.35f)b.link(x,0,.34f*a,.29f*l,.46f*h,.46f*h+42);
     if(k)for(int s:{-1,1})b.tier(x-.5f*w/n,s*.29f*l,w/n-a+8,.7f*depth,deck,.27f*h);
   }
 }
 void twin(Massing& b,float w,float l,float h,Dice& lot){
   float deck=fminf(170.f,.15f*h);
   b.tier(0,0,w,l,-cellar,deck);
   b.tier(0,0,.92f*w,.56f*l,deck,.29f*h,TOWN_GLASS);
   for(int s:{-1,1})b.shaft(.27f*w*s,0,.29f*w,.52f*l,.29f*h,h,crown,s>0);
   b.link(0,0,.26f*w,.2f*l,.63f*h,.63f*h+58);
   for(int s:{-1,1})b.tier(.39f*w*s,.36f*l*(lot()>.5f?1:-1),.17f*w,.2f*l,deck,.42f*h);
 }
 void pyramid(Massing& b,float w,float l,float h,Dice& lot){
   float lo=-cellar,size=1;
   float shift=.06f*(lot()-.5f);
   for(int k=0;k<4;k++){
     float hi=h*(.16f+.19f*k);
     b.tier(shift*k*w,-shift*k*l,size*w,size*l,lo,hi,k%2?TOWN_GLASS:TOWN_STONE);
     lo=hi;size*=.76f;
   }
   b.crown(3*shift*w,-3*shift*l,size*w*1.2f,size*l*1.2f,lo,h,crown,false);
 }
 void comb(Massing& b,float w,float l,float h,Dice& lot){
   int n=w>560?4:3;
   float deck=.2f*h;
   b.tier(0,0,w,l,-cellar,deck);
   b.tier(0,-.36f*l,.96f*w,.2f*l,deck,.55f*h);
   for(int k=0;k<n;k++){
     float x=w*((k+.5f)/n-.5f);
     b.tier(x,.08f*l,.5f*w/n,.72f*l,deck,.82f*h,k%2?TOWN_GLASS:TOWN_STONE);
     b.tier(x,-.06f*l,.44f*w/n,.36f*l,.82f*h,lot()>.3f?h:1.12f*h);
   }
 }
 void court(Massing& b,float w,float l,float h,Dice& lot){
   float wing=.2f*fminf(w,l),low=.62f*h;
   for(int s:{-1,1}){
     b.tier(0,s*.5f*(l-wing),w-2*wing,wing,-cellar,low);
     b.tier(s*.5f*(w-wing),0,wing,l-2*wing,-cellar,low);
     for(int t:{-1,1}){
       float x=s*.5f*(w-1.25f*wing),z=t*.5f*(l-1.25f*wing);
       b.tier(x,z,1.25f*wing,1.25f*wing,-cellar,h);
       b.tier(x,z,.8f*wing,.8f*wing,h,1.24f*h,TOWN_GLASS);
     }
   }
   if(lot()>.4f)b.tier(0,0,.3f*w,.24f*l,-cellar,.34f*h,TOWN_GLASS);
 }
 void quarterBlocks(Massing& b,float w,float l,float h,Dice& lot){
   int n=w>420?4:w>250?3:2,k=l>420?3:l>200?2:1;
   float cu=w/n,cw=l/k;
   for(int s=0;s<n;s++)for(int t=0;t<k;t++){
     float top=h*(lot()<.3f?.62f:lot()<.55f?1.24f:1.f),x=w*((s+.5f)/n-.5f),z=l*((t+.5f)/k-.5f);
     b.tone=sat(tone+.24f*(lot()-.5f));
     b.skin=lot()>.6f?TOWN_GLASS:TOWN_STONE;
     b.tier(x,z,cu-26,cw-26,-cellar,top);
     if(lot()>.42f)b.tier(x+.1f*cu*(lot()-.5f),z,.56f*cu,.52f*cw,top,top*1.33f);
   }
   b.tone=tone;
 }
 void square(Massing& b,float w,float l,float h,Dice& lot){
   b.tier(0,0,.2f*w,.24f*l,-cellar,34);
   b.shaft(0,0,.1f*w,.11f*l,34,fmaxf(300,.8f*h),lot()>.5f?Hipped:Stepped,false);
   for(int s:{-1,1})for(int t:{-1,1})b.tier(.4f*w*s,.38f*l*t,.16f*w,.18f*l,-cellar,70+40*lot());
 }
 void block(V ground,float a,float b,float h,U code){
   Dice lot{hash32(code)};
   V p=survey::curved(ground,0);
   Massing mass{m,p,yaw,sat(tone+.17f*(lot()-.5f)),lot()>.5f?TOWN_STONE:TOWN_GLASS};
   float style=lot();
   if(a<300||b<220){quarterBlocks(mass,a,b,fminf(h,520),lot);return;}
   if(h>680){
     if(style<.45f)row(mass,a,b,h,lot);
     else if(style<.72f)twin(mass,a,b,h,lot);
     else if(style<.88f)pyramid(mass,a,b,1.06f*h,lot);
     else comb(mass,a,b,.7f*h,lot);
     return;
   }
   if(style<.09f)square(mass,a,b,h,lot);
   else if(style<.31f)court(mass,a,b,h,lot);
   else if(style<.5f)comb(mass,a,b,h,lot);
   else if(style<.57f)pyramid(mass,a,b,2.1f*h,lot);
   else quarterBlocks(mass,a,b,h,lot);
 }
};
struct Borough:Builder{
 int i,j;U id;V heart;Dice d;
 float pace,across,gradient,peak,fabric,spread;
 Borough(Mesh& mesh,const Taken& grid,int a,int b):Builder{mesh,grid},i(a),j(b),id(hash32(U(a+211)*9973u+U(b+173)*677u+91813u)),heart(survey::quarterSite(a,b)),d{id}{
   float range=hypotf(heart.x,heart.z);
   V q=survey::chart(heart);
   V along=survey::flatten(q.x+400,q.z)-survey::flatten(q.x-400,q.z);
   yaw=mix(1.3f*(d()-.5f),atan2f(-along.z,along.x),ease(17000,27000,range));
   pace=820+190*d();across=640+150*d();
   gradient=mix(1.f,.7f,ease(12000,34000,range));
   float inner=ease(19500,11000,range)*ease(1500,5200,heart.z),rank=fminf(1,d()+.55f*inner);
   peak=rank>.7f?2450+650*d():rank>.44f?1950:rank>.24f?1250:rank>.1f?760:390;
   fabric=rank>.7f?470:rank>.44f?400:rank>.24f?320:rank>.1f?250:190;
   spread=900+880*d()+700*inner;
   tone=.28f+.4f*d();
   crown=d.choose(crownCount);
 }
 V locate(float u,float w)const{return v(heart.x+cosf(yaw)*u+sinf(yaw)*w,0,heart.z+cosf(yaw)*w-sinf(yaw)*u);}
 bool clear(float u,float w,float a,float b)const{
   int nu=2+int(a/45),nw=2+int(b/45);
   for(int k=0;k<=nw;k++)for(int l=0;l<=nu;l++){
     V p=locate(u+a*(float(l)/nu-.5f),w+b*(float(k)/nw-.5f));
     if(taken.at(p))return false;
     bool border=k%nw==0&&(l==0||l==nu||l==nu/2),middle=l%nu==0&&k==nw/2;
     if(!border&&!middle&&!(l==nu/2&&k==nw/2))continue;
     survey::Quarter here=survey::quarter(p.x,p.z);
     if(here.i!=i||here.j!=j||here.edge<boulevardHalf||!open(p,25))return false;
   }
   return true;
 }
 float shared(float u,float w,V p)const{
   float centre=hypotf(u,w)/spread;
   float level=fabric+(peak-fabric)*expf(-centre*centre);
   float step=.17f*peak;
   level=fmaxf(fabric,step*roundf(level/step))*gradient;
   V q=survey::chart(p);
   level*=mix(.3f,1.f,ease(0,1900,survey::corridor(q)));
   return p.z>-5600&&p.z<2000?fminf(level,routeCeiling):level;
 }
 void lot(float u,float w,float a,float b,int depth,U code){
   if(clear(u,w,a,b)){block(locate(u,w),a,b,shared(u,w,locate(u,w)),code);return;}
   if(depth==2)return;
   for(int k=0;k<4;k++)lot(u+(k&1?.25f:-.25f)*(a+34),w+(k&2?.25f:-.25f)*(b+34),.5f*a-17,.5f*b-17,depth+1,code*4+U(k)+917);
 }
 void build(){
   int nu=int(5600/pace)+1,nw=int(5600/across)+1;
   for(int a=-nu;a<=nu;a++)for(int b=-nw;b<=nw;b++){
     float left=a%3==0?125:52,right=(a+1)%3==0?125:52,lower=b%3==0?110:46,upper=(b+1)%3==0?110:46;
     float u=(a+.5f)*pace+.5f*(left-right),w=(b+.5f)*across+.5f*(lower-upper);
     lot(u,w,pace-left-right,across-lower-upper,0,id+U(a+64)*613u+U(b+64));
   }
 }
};
inline bool planned(V p){return ring(p)>-170&&hypotf(p.x,p.z)<reach&&!survey::claimed(p);}
inline Mesh oldTown(const Mesh& blocks){
 constexpr size_t corners=36;
 Mesh kept;kept.seed=blocks.seed;
 for(size_t i=0;i+corners<=blocks.vertices.size();i+=corners){
   auto first=blocks.vertices.begin()+i;
   V centre=rgb(0);
   for(size_t k=0;k<corners;k++)centre=centre+first[k]*(1.f/corners);
   if(planned(centre))continue;
   kept.vertices.insert(kept.vertices.end(),first,first+corners);
   kept.faces.insert(kept.faces.end(),blocks.faces.begin()+i/3,blocks.faces.begin()+(i+corners)/3);
 }
 return kept;
}

struct HallQuarter:Builder{
 static constexpr float first=-44000,last=12200,side=6820,verge=70,lane=58,avenue=150;
 static V locate(float s,float a){
   V q=survey::spur::flat(s,a);
   return survey::flatten(q.x,q.z);
 }
 static V middle(){return locate(-9000,0);}
 static bool ground(V p){
   V q=survey::chart(p);
   if(survey::spur::clear(q)>0||survey::freightClear(q)<verge||survey::stationYard(q)<verge)return false;
   for(int k=0;k<4;k++){
     float offset=survey::longitudinal(k)?q.x-survey::crossing(k,q.z):q.z-survey::crossing(k,q.x);
     if(fabsf(offset)<survey::gauge(k)+verge)return false;
   }
   return true;
 }
 bool free(float s,float a,float l)const{
   int n=2+int((l+2*verge)/50);
   for(int i=0;i<=n;i++){
     V p=locate(s+(l+2*verge)*(float(i)/n-.5f),a);
     if(taken.at(p)||!ground(p))return false;
   }
   return true;
 }
 float height(float s,float a,Dice& lot)const{
   float beside=ease(side,4700,fabsf(a))*ease(-15500,-9500,s),hill=sinf(s*.0017f+.0009f*a)*cosf(a*.0013f-.4f);
   return mix(230,560,beside)*(.72f+.56f*lot())*mix(1.f,1.9f,ease(.55f,.8f,hill));
 }
 void terrace(Massing& b,float l,float w,float h,Dice& lot){
   float slip=.1f*(lot()-.5f)*l,back=.1f*(lot()-.5f)*w;
   b.tier(0,0,l,w,-cellar,.42f*h);
   b.tier(slip,back,.74f*l,.72f*w,.42f*h,.76f*h,b.skin==TOWN_GLASS?TOWN_STONE:TOWN_GLASS);
   b.crown(1.6f*slip,1.6f*back,.6f*l,.6f*w,.76f*h,h,crown,lot()>.5f);
 }
 void place(float s,float a,float l,float w,float h,Dice& lot){
   V along=locate(s+60,a)-locate(s-60,a);
   yaw=atan2f(-along.z,along.x);
   tone=.29f+.19f*sinf(s*.0019f+a*.0014f);
   crown=lot.choose(crownCount);
   float style=lot();
   Massing mass{m,survey::curved(locate(s,a),0),yaw,sat(tone+.17f*(lot()-.5f)),lot()>.5f?TOWN_STONE:TOWN_GLASS};
   if(w<230||l<300)terrace(mass,l,w,fminf(h,2.2f*w),lot);
   else if(h>620)style<.6f?twin(mass,l,w,h,lot):pyramid(mass,l,w,h,lot);
   else if(style<.36f)court(mass,l,w,h,lot);
   else if(style<.6f)comb(mass,l,w,h,lot);
   else terrace(mass,l,w,h,lot);
 }
 void fill(float s,float l,float from,float to,Dice& lot){
   float depth=to-from-2*verge;
   if(depth<100)return;
   int n=1+int(depth/540);
   float w=(depth-(n-1)*lane)/n;
   for(int k=0;k<n;k++){
     float a=from+verge+.5f*w+k*(w+lane);
     place(s,a,l,w,height(s,a,lot),lot);
   }
 }
 void build(float narrow,float wide,U code){
   constexpr float step=30;
   Dice lot{code};
   int column=0;
   for(float end=last-verge-step;end>first;column++){
     float l=mix(narrow,wide,lot()),s=end-.5f*l,from=-side;
     bool within=false;
     for(float a=-side;a<=side+step;a+=step){
       bool now=a<=side&&free(s,a,l);
       if(now&&!within)from=a;
       if(within&&!now)fill(s,l,from,a-step,lot);
       within=now;
     }
     end-=l+(column%4==3?avenue:lane);
   }
 }
 static float eaves(float s,bool positive){
   bool siding=positive?s>-34400&&s<-26800:s>-31900&&s<-24200;
   return siding?1540:survey::spur::width(s)-20;
 }
 void beneath(){
   constexpr float row=410;
   Dice lot{71471};
   for(float end=-10250;end>first;){
     float l=360+160*lot(),s=end-.5f*l;
     for(int sign:{-1,1})for(int k=0;k<4;k++){
       float a=sign*(eaves(s,sign>0)-(k+.5f)*(row+lane)),h=75+135*lot();
       if(a*sign>.5f*row)place(s,a,l,row,h,lot);
     }
     end-=l+lane;
   }
 }
};
inline void hallside(Mesh& m){
 for(int pass=0;pass<2;pass++){
   Taken taken{m,HallQuarter::middle()};
   if(pass)HallQuarter{m,taken}.build(150,240,27361);
   else HallQuarter{m,taken}.build(330,510,60493);
   if(pass)HallQuarter{m,taken}.beneath();
 }
}

inline void city(Mesh& m){
 Taken taken{m};
 for(const Landmark& site:landmarks)monument(m,site);
 int range=int(reach/survey::quarterSize)+2;
 for(int i=-range;i<=range;i++)for(int j=-range;j<=range;j++){
   V site=survey::quarterSite(i,j);
   if(hypotf(site.x,site.z)<reach+4500)Borough{m,taken,i,j}.build();
 }
}
}
