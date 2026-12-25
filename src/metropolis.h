#pragma once
#include "survey.h"
#ifdef __CUDACC__
#define SHARED_CALL static __noinline__ __host__ __device__
#else
#define SHARED_CALL inline
#endif

namespace metropolis {
constexpr int firstFrame=396,lastFrame=2640;
FN bool arriving(int frame){return frame>=firstFrame&&frame<lastFrame;}
FN float rising(float story){return ease(firstFrame/24.f,firstFrame/24.f+2.4f,story);}
FN float modelled(float px,float story){return ease(1250,1015,px)*rising(story);}
FN float arrival(float story,float film){return film>95?0:ease(10,16.2f,story)*ease(46,37,story);}
FN float fromOrbit(float pixel,float altitude){return ease(250,640,pixel)*ease(195000,300000,altitude);}

constexpr float regionSize=265000,wardSize=21000,innerWard=9400;
constexpr float innerReach=150000,meshReach=600000,towerReach=860000,homeReach=52000;

FN U key(int i,int j,U salt){return hash32(U(i)*2246822519u+U(j)*3266489917u+salt);}
FN V plan(V p){
 float r=hypotf(p.x,p.z);
 float s=r<1?1.f:R*atan2f(r,R+p.y)/r;
 return v(p.x*s,0,p.z*s);
}
FN V ground(V q){
 float s=hypotf(q.x,q.z),k=s<1?1.f:R*sinf(s/R)/s;
 return survey::curved(v(q.x*k,0,q.z*k),0);
}
FN V turn(V q,float yaw){
 float c=cosf(yaw),s=sinf(yaw);
 return v(c*q.x-s*q.z,0,s*q.x+c*q.z);
}

FN float kerbLine(float i,float loose,U salt){return i+loose*(rnd(U(int(i))*7919u+salt)-.5f);}
FN float uneven(float a,float loose,U salt){
 float i=floorf(a);
 if(a<kerbLine(i,loose,salt))i-=1;
 else if(a>=kerbLine(i+1,loose,salt))i+=1;
 float from=kerbLine(i,loose,salt);
 return i+(a-from)/(kerbLine(i+1,loose,salt)-from);
}

struct Cell {V site,next;float edge;U id,other;};
SHARED_CALL V siteOf(int i,int j,float size,U salt){
 U k=key(i,j,salt);
 if(size==regionSize&&!i&&!j)return v(0,0,-2900);
 return v((i-.3f+.6f*rnd(k+1))*size,0,(j-.3f+.6f*rnd(k+2))*size);
}
SHARED_CALL Cell cell(V q,float size,U salt){
 int a=int(floorf(q.x/size+.5f)),b=int(floorf(q.z/size+.5f));
 Cell c{rgb(0),rgb(0),1.e9f,0,0};
 float closest=1.e14f;
 for(int k=0;k<9;k++){
   int i=a+k%3-1,j=b+k/3-1;
   V s=siteOf(i,j,size,salt),d=s-q;
   float r2=dot(d,d);
   if(r2<closest){closest=r2;c.site=s;c.id=key(i,j,salt);}
 }
 for(int k=0;k<9;k++){
   int i=a+k%3-1,j=b+k/3-1;
   U id=key(i,j,salt);
   if(id==c.id)continue;
   V s=siteOf(i,j,size,salt);
   float e=dot((s+c.site)*.5f-q,unit(s-c.site));
   if(e<c.edge){c.edge=e;c.next=s;c.other=id;}
 }
 return c;
}

enum Nature:int {Core,High,Middle,Old,Plant,Basin,Terrace};
enum Province:int {Capital,Boroughs,Works,Harbour,Heights};
FN int province(U id){
 float d=rnd(id+3);
 return id==key(0,0,1)||d<.3f?Capital:d<.5f?Boroughs:d<.72f?Works:d<.86f?Harbour:Heights;
}
SHARED_CALL float precinctReach(U id){
 return province(id)==Capital?17000+15000*rnd(id+5):province(id)==Harbour?13000+13000*rnd(id+5):7000+6000*rnd(id+5);
}
struct Ward {
 V site,capital;
 U id,region,here,beyond;
 float edge,gorge,reach,frontier,express,span,rim;
 int nature;
 bool round;
};
SHARED_CALL int natureOf(V site,U id,V capital,U region){
 float c=len(site-capital)/regionSize,d=rnd(id+7);
 switch(province(region)){
 case Capital:return c<.15f?Core:c<.27f?(d<.68f?High:Middle):d<.15f?High:d<.55f?Middle:d<.84f?Old:Terrace;
 case Boroughs:return d<.09f?High:d<.69f?Old:d<.92f?Middle:Terrace;
 case Works:return d<.64f?Plant:d<.91f?Old:High;
 case Harbour:return d<.4f?Plant:d<.84f?Middle:High;
 default:return d<.5f?Terrace:d<.86f?Middle:High;
 }
}
SHARED_CALL V bend(V q){
 return v(q.x+1500*sinf(q.z*.00017f+.6f)+590*sinf(q.z*.00049f-q.x*.00013f),0,
          q.z+1430*sinf(q.x*.00019f-1.2f)+610*sinf(q.x*.00043f+q.z*.00017f));
}
SHARED_CALL Ward ward(V q){
 V b=bend(q);
 Cell c=cell(b,wardSize,40127u);
 float edge=c.edge,express=rnd(c.id+c.other)<.42f?c.edge:1.e7f;
 bool inner=len(c.site)<innerReach;
 if(inner){
   Cell f=cell(b,innerWard,77101u);
   edge=fminf(edge,f.edge);
   if(rnd(f.id+f.other)<.3f)express=fminf(express,f.edge);
   if(f.edge<=edge){f.edge=edge;c=f;}
   else {c.site=f.site;c.id=f.id;}
 }
 Cell r=cell(c.site,regionSize,1u),over=cell(q,regionSize,1u);
 Ward w{c.site,r.site,c.id,r.id,over.id,over.other,edge,1.e7f,precinctReach(r.id),over.edge,express,1.e7f,1600,0,false};
 w.nature=natureOf(c.site,c.id,r.site,r.id);
 U pair=hash32(over.id+over.other);
 if(rnd(pair)<.4f){
   float wide=1300+1900*rnd(pair+1);
   float sway=420*sinf(q.x*.000029f+q.z*.000017f);
   V side=unit(over.next-over.site);
   if(over.id<over.other)side=side*-1.f;
   float span=8600+5200*rnd(pair+2),along=(side.x*q.z-side.z*q.x)/span+rnd(pair+3);
   w.span=fabsf(along-floorf(along)-.5f)*span;w.rim=wide;
   w.gorge=fabsf((over.id<over.other?over.edge:-over.edge)+sway)-wide*.8f;
 }
 float range=len(q-r.site);
 if(r.id!=key(0,0,1)&&range<w.reach){
   w.round=true;w.site=r.site;w.id=r.id+17;w.edge=w.reach-range;w.gorge=w.express=1.e7f;
   w.nature=province(r.id)==Capital?Core:province(r.id)==Harbour?Basin:province(r.id)==Heights?Terrace:High;
 }
 return w;
}

struct Road {float gap,across,half,along;};
SHARED_CALL Road trunk(V q){
 Road best{1.e7f,1.e7f,1,0};
 if(len(q)<homeReach)return best;
 int a=int(floorf(q.x/regionSize+.5f)),b=int(floorf(q.z/regionSize+.5f));
 for(int k=0;k<27;k++){
   int i=a+k%3-1,j=b+(k/3)%3-1,m=k/9;
   U id=key(i,j,1u);
   if(rnd(id+31+m)<(m==2?.63f:.1f))continue;
   V from=siteOf(i,j,regionSize,1u),to=siteOf(i+(m!=1),j+(m!=0),regionSize,1u);
   V way=to-from,d=q-from;
   float l=len(way),t=dot(way,d)/(l*l);
   if(t<0||t>1)continue;
   float across=(way.x*d.z-way.z*d.x)/l-(rnd(id+41+m)-.5f)*.13f*l*sinf(PI*t);
   float half=(m==2?620.f:880.f)+720*rnd(id+51+m);
   float gap=fabsf(across)-half;
   if(gap<best.gap)best={gap,across,half,t*l};
 }
 Cell r=cell(q,regionSize,1u);
 V d=q-r.site;
 bool home=r.id==key(0,0,1);
 float range=len(d),inner=home?61000.f:precinctReach(r.id)+600;
 for(int k=0;k<(rnd(r.id+61)<.55f||home?2:1);k++){
   float radius=inner*(k?2.05f:1.f),half=k?620.f:760.f;
   float across=range-radius,gap=fabsf(across)-half;
   if(gap<best.gap)best={gap,across,half,atan2f(d.z,d.x)*radius};
 }
 return best;
}

struct Weave {float pitch,aspect,yaw,height,crown;};
SHARED_CALL Weave weave(const Ward& w){
 float a=rnd(w.id+61),b=rnd(w.id+62),c=rnd(w.id+63);
 float scale=mix(w.round?1.f:.64f,1.75f,ease(150000,780000,len(w.site)))*(.84f+.34f*a);
 Weave s{1300,.7f+.8f*b,1.45f*(c-.5f),0,0};
 switch(w.nature){
 case Core:s.pitch=950;s.height=520+420*a;s.crown=2250+650*b;break;
 case High:s.pitch=1050;s.height=300+260*a;s.crown=1350+650*b;break;
 case Middle:s.pitch=1150;s.height=170+130*a;s.crown=560+260*b;break;
 case Old:s.pitch=760;s.height=70+70*a;s.crown=210+130*b;break;
 case Plant:s.pitch=1900;s.height=120+110*a;s.crown=330+240*b;break;
 case Basin:s.pitch=3100;s.height=26;s.crown=90;break;
 default:s.pitch=1350;s.height=110+90*a;s.crown=1900+900*b;
 }
 s.pitch*=scale;
 return s;
}
struct Plot {
 int i,j;
 float u,w,spanU,spanW;
 U id;
 float centreU,centreW;
};
FN int sectors(int ring){
 int n=12;
 for(int k=2;k<=ring;k*=2)n*=2;
 return n;
}
SHARED_CALL Plot plot(const Ward& w,const Weave& s,V q){
 Plot p{};
 V d=q-w.site;
 if(w.round){
   float range=len(d),angle=atan2f(d.z,d.x)/(2*PI)+.5f;
   p.i=int(range/s.pitch);
   int n=sectors(p.i);
   p.j=int(fminf(n-1.f,angle*n));
   p.spanU=s.pitch;p.spanW=2*PI*fmaxf(range,.5f*s.pitch)/n;
   p.u=range-p.i*s.pitch;p.w=(angle*n-p.j)*p.spanW;
   p.centreU=(p.i+.5f)*s.pitch;p.centreW=(p.j+.5f)/n;
 }else{
   V l=turn(d,s.yaw);
   float a=s.pitch,b=s.pitch*s.aspect;
   p.i=int(floorf(l.x/a));p.j=int(floorf(l.z/b));
   int g=p.i>>1,h=p.j>>1;
   float joined=rnd(key(g,h,w.id+5));
   int m=joined<.1f?2:1;
   if(m==2){p.i=2*g;p.j=2*h;}
   p.spanU=m*a;p.spanW=m*b;
   p.u=l.x-p.i*a;p.w=l.z-p.j*b;
   p.centreU=p.i*a+.5f*p.spanU;p.centreW=p.j*b+.5f*p.spanW;
 }
 p.id=key(p.i,p.j,w.id+9);
 return p;
}
FN float avenueHalf(int nature){
 return nature==Plant?95.f:nature==Basin?150.f:nature==Old?34.f:nature==Terrace?60.f:58.f;
}
FN float relief(const Ward& w,const Weave& s,const Plot& p){
 float d=rnd(p.id),e=rnd(p.id+1);
 if(w.nature==Basin){
   if(!w.round)return d<.06f?s.crown+240*e:0;
   float ring=p.centreU/w.reach;
   if(ring<.17f)return ring<.09f?1450:0;
   return ring>.8f?330+260*e:p.j%4==1&&ring>.42f?170+70*e:0;
 }
 float heart=w.round?ease(1.05f,.1f,p.centreU/w.reach):0;
 float share=w.nature==Core?.3f+.4f*heart:w.nature==High?.2f:w.nature==Terrace?.085f:w.nature==Plant?.16f:.07f;
 float low=s.height*(.62f+.76f*e);
 if(d<share)return mix(1.5f*low,s.crown*(.62f+.38f*heart),.35f+.65f*rnd(p.id+2));
 return low;
}
FN float claimed(V q){
 V chart=survey::chart(ground(q));
 return fminf(survey::corridor(chart),survey::freightClear(chart));
}
}
