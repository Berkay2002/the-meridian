#pragma once
#include "shared.h"

namespace survey {
constexpr float cs=.977950f,sn=.208839f;
FN float bendX(float b){
 return 20100*sinf(b*.00000387f)+7590*sinf(b*.0000159f)+1870*sinf(b*.000046f);
}
FN float bendZ(float a){
 return 29100*sinf(a*.0000041f)+4770*sinf(a*.000021f)+1910*(cosf(a*.000035f)-1);
}
FN V flatten(float u,float w){
 float a=u+bendX(w),b=w+bendZ(a);
 return v(cs*a+sn*b,0,-sn*a+cs*b-54800);
}
FN V chart(V p){
 float dz=p.z+54800;
 constexpr float inv=1.f/(cs*cs+sn*sn);
 float a=(p.x*cs-sn*dz)*inv;
 float b=(p.x*sn+cs*dz)*inv;
 float w=b-bendZ(a);
 return v(a-bendX(w),p.y,w);
}
FN V curved(V p,float elev){
 float s=p.x*p.x+p.z*p.z;
 p.y=elev-s/(R+sqrtf(R*R-s));
 return p;
}
FN V project(float u,float w,float elev){
 return curved(flatten(u,w),elev);
}
FN float districtWeight(V p){
 float r2=p.x*p.x+p.z*p.z;
 if(r2>1290000.f*1290000.f||p.y<-290000.f)return 0;
 float r=sqrtf(r2);
 if(r<510000)return 1;
 float border=r*(1+.042f*sinf(.000029f*p.x)+.026f*sinf(.000033f*p.z));
 return ease(1194000,562000,border);
}
FN float homeward(float story,float footprint){return story>100?ease(620,1500,footprint):0;}
FN float apron(float x,float z){
 float edge=4580*sinf(.000158f*x+.000057f*z)+3270*cosf(.000306f*z-.000127f*x)
            +3290*cosf(.00034f*x+.00047f*z)+1920*sinf(.000794f*x-.00037f*z);
 return sqrtf(x*x+z*z)+edge;
}
FN float crossing(int route,float t){
 if(route==0)return 8000*sinf(t*.0000103f)-3130*sinf(t*.000025f);
 if(route==1)return 80800-31700*sinf(t*.0000077f+.2f)+4200*sinf(t*.0000124f);
 if(route==2)return -121000+14200*cosf(t*.000012f)+17000*sinf(t*.000029f);
 return 201000-46000*cosf(t*.0000079f+.25f)+23000*sinf(t*.0000126f);
}
FN float gauge(int route){
 return route==0?1630.f:route==1?910.f:route==2?1160.f:1750.f;
}
namespace spur {
constexpr float centreU=51000,centreW=39000;
FN float radius(){return centreW-crossing(0,centreU)-740;}
FN float length(){return .5f*PI*radius();}
FN float width(float s){
 float turn=ease(-length()+3200,-length()+21400,s);
 float throat=ease(-25800,-10600,s);
 return 585+1240*turn+548*throat;
}
FN float deck(float s){
 return 705+702*ease(-length(),-15700,s)+106*ease(-19300,-5130,s);
}
FN V flat(float s,float a){
 float r=radius(),theta=fminf(s,0)/r;
 return v(centreU-(r+a)*cosf(theta),0,centreW+(r+a)*sinf(theta)+fmaxf(s,0));
}
FN V point(float s,float a,float h){
 V q=flat(s,a);
 return project(q.x,q.z,deck(s)+h);
}
FN V coordinates(V q){
 float u=centreU-q.x,w=q.z-centreW,r=radius();
 if(w>=0)return v(w,0,u-r);
 return v(atan2f(w,u)*r,0,hypotf(w,u)-r);
}
FN float clear(V q){
 if(q.x<4000||q.x>61000||q.z<-7200||q.z>59800)return 1.e7f;
 V b=coordinates(q);
 float broad=width(b.x)+360+1430*ease(-42800,-31400,b.x)*ease(-15400,-22500,b.x);
 float edge=mix(broad,6820.f,ease(-14700,-9800,b.x));
 return fmaxf(fabsf(b.z)-edge,fmaxf(-length()-b.x,b.x-12200));
}
}


FN bool longitudinal(int k){return k==1||k==2;}
enum class StopKind {platform,basin,slipway};
struct Site {
 int route;
 float centre;
 float scale;
 int side;
 StopKind kind;
 U seed;
};
constexpr int stopCount=10;
FN Site stopSite(int i){
 switch(i){
 case 0:return {0,9200,1,1,StopKind::platform,765021};
 case 1:return {0,-44500,1.3f,-1,StopKind::basin,22811};
 case 2:return {0,118700,1.79f,-1,StopKind::platform,247037};
 case 3:return {0,-209400,2.4f,1,StopKind::platform,5537};
 case 4:return {1,57300,1.48f,1,StopKind::slipway,82172};
 case 5:return {1,-74500,.93f,-1,StopKind::platform,201037};
 case 6:return {2,-102900,1.7f,-1,StopKind::platform,59183};
 case 7:return {3,155800,2.8f,1,StopKind::basin,33717};
 case 8:return {2,175100,2.3f,-1,StopKind::slipway,953831};
 case 9:return {3,-209400,2.3f,-1,StopKind::platform,71382};
 default:return {};
 }
}
FN V siteCoordinates(Site s,V q){
 bool vertical=longitudinal(s.route);
 float t=vertical?q.z:q.x;
 float a=(vertical?q.x:q.z)-crossing(s.route,t);
 return v((t-s.centre)/s.scale,0,a*s.side/s.scale);
}
FN float signalLine(float across,float halfWidth,float px){
 float blur=fmaxf(.75f,px*.62f);
 return ease(halfWidth+blur,fmaxf(0,halfWidth-blur),fabsf(across))*fminf(1,halfWidth/blur);
}
FN V terminalLights(V q,float footprint){
 if(fabsf(q.x)>338000||fabsf(q.z)>338000)return rgb(0);
 V lights=rgb(0);
 for(int j=0;j<stopCount;j++){
   Site s=stopSite(j);
   float along=longitudinal(s.route)?q.z:q.x;
   float px=footprint/s.scale;
   if(fabsf(along-s.centre)>(14500+px)*s.scale)continue;
   V local=siteCoordinates(s,q);
   if(local.z<-4800-px||local.z>18600+px)continue;
   float u=local.x,w=local.z;
   float warm=0,cold=0;
   if(s.kind==StopKind::platform){
     float hall=signalLine(u+650,10190,px);
     warm=signalLine(w-1615,139,px)*hall;
     cold=signalLine(w-2380,117,px)*hall;
     cold+=signalLine(w,2340,px)*(signalLine(u+3910,184,px)+signalLine(u-5360,184,px));
   }else if(s.kind==StopKind::slipway){
     float hall=signalLine(u+1410,6890,px);
     for(int k=0;k<2;k++){
       float edge=fabsf(w-(3410+4480.f*k));
       warm+=hall*signalLine(edge-1810,146,px);
       cold+=signalLine(u+7670,630,px)*signalLine(edge,1960,px);
     }
   }else{
     float r=hypotf(u,w-9200);
     warm=signalLine(r-5245,117,px)+.48f*signalLine(r-6315,175,px);
     cold=signalLine(fabsf(u)-880,150,px)*signalLine(w-4050,2450,px);
     cold+=signalLine(r,1050,px);
   }
   lights=lights+v(1,.508f,.177f)*warm+v(.54f,.801f,1.f)*cold;
 }
 return lights;
}

constexpr int cuts=4;
FN bool alongZ(int k){return k==1||k==3;}
FN float spine(int k,float t){
 if(k==0)return -33400+17100*sinf(.000012f*t+.46f)+4120*sinf(.000031f*t-.7f);
 if(k==1)return -78700+.148f*t-11800*cosf(t*.000016f)-4170*sinf(t*.000037f);
 if(k==2)return 133900-38600*cosf(.00000671f*t-.3f)+10300*sinf(t*.0000196f+.93f);
 return 228000+.22f*t+61100*sinf(t*.000008f-.17f);
}
FN float reserve(int k,float t){
 float width=k==0?1840.f:k==1?1190.f:k==2?2220.f:1930.f;
 return width*(.632f+.53f*ease(.24f,.89f,.5f+.5f*sinf(t*.000059f+.81f*k)))*
        (.29f+.71f*ease(672000,535000,fabsf(t)));
}
FN float freightClear(V q,int omit=-1){
 float distance=1.e7f;
 for(int k=0;k<cuts;k++){
    if(k==omit)continue;
    float a=alongZ(k)?q.z:q.x;
    if(fabsf(a)>673000)continue;
    float b=alongZ(k)?q.x:q.z;
    distance=fminf(distance,fabsf(b-spine(k,a))-reserve(k,a));
 }
 return distance;
}
struct Precinct {
 float material;
 float volume;
 float setback;
 float seed;
};
FN Precinct precinct(float u,float w){
 float z=w+1820*sinf(u*.000048f+.77f*w*.000033f)+4210*sinf(.000011f*u);
 float j=z/13480.f;
 float i=(u+12300*hash2(j,47))/19300.f;
 float a=i-floorf(i),b=j-floorf(j);
 float seed=hash2(i,j);
 float y=hash2(i-55,j+8);
 float marginX=19300*fminf(a,1-a),marginZ=13480*fminf(b,1-b);
 float street=fminf(marginX-(87+169*hash2(i+.5f,j)),marginZ-(95+267*hash2(j+.5f,93)));
 float density=sat(.19f+.62f*y+.21f*sinf(u*.000075f+w*.000054f));
 return {hash2(i+85,j-74),density,street,seed};
}

FN float centres(V q){
 float u=q.x,w=q.z;
 float x=u+11240*sinf(w*.000067f+.75f)+7310*sinf(u*.000089f-w*.000051f);
 float z=w+7730*sinf(.000089f*u+.000026f*w);
 float a=fabsf(z-.211f*x-58400);
 float b=fabsf(z+.691f*x-49300);
 float c=fabsf(x+.092f*z+9070);
 float gate=hash2((u+.58f*w)/27800.f,w/21050.f);
 float reach=ease(220000,93000,fabsf(u))+ease(90000,57000,fabsf(w-50700))*.11f;
 float cluster=fmaxf(ease(17000,3500,a),.91f*ease(13900,1500,b));
 cluster=fmaxf(cluster*sat(reach),.82f*ease(15300,3300,c)*ease(172000,74000,fabsf(z-47000)));
 float satellite=ease(.67f,.93f,gate)*ease(380000,150000,fabsf(u)+fabsf(w));
 return sat(fmaxf(cluster,satellite*.84f));
}

struct Way {
 float start,finish,offset,narrow,wide,verge;
};
constexpr int wayCount=3;
FN Way way(int i){
 switch(i){
 case 0:return {-48300,-7150,0,174,430,960};
 case 1:return {-27600,-10700,25300,92,196,290};
 default:return {-34200,-15300,-38600,98,214,290};
 }
}
FN float wayCentre(Way w,float z){
 return w.offset*powf(sat((w.finish-z)/(w.finish-w.start)),1.37f);
}
FN float wayHalf(Way w,float z){
 return mix(w.narrow,w.wide,ease(-15800,-35000,z))*mix(.79f,1.f,ease(-6100,-9400,z));
}
FN V wayCourse(Way w,float z){
 return unit(v(wayCentre(w,z+45)-wayCentre(w,z-45),0,90));
}
FN float wayGap(V p,int omit=-1,bool lined=false){
 float gap=1.e7f;
 for(int i=0;i<wayCount;i++){
   if(i==omit)continue;
   Way w=way(i);
   float beyond=fmaxf(w.start-p.z,p.z-w.finish);
   V along=wayCourse(w,fminf(w.finish,fmaxf(w.start,p.z)));
   float aside=fabsf(p.x-wayCentre(w,p.z))*along.z-wayHalf(w,p.z)-(lined?w.verge:0.f);
   gap=fminf(gap,fmaxf(aside,beyond));
 }
 return gap;
}
FN float downtown(float x,float z){
 float coast=430*sinf(.00091f*x+.4f)+390*cosf(.00083f*z-.00037f*x);
 return hypotf(.89f*x,z-1240)-8420+coast*ease(2100,4300,fabsf(x));
}
struct Quarter {
 int i,j;
 V site;
 float edge;
};
constexpr float quarterSize=5300;
FN V quarterSite(int i,int j){
 return v((i+.17f+.66f*hash2(i+311.f,j-97.f))*quarterSize,0,(j+.17f+.66f*hash2(i-53.f,j+727.f))*quarterSize);
}
FN Quarter quarter(float x,float z){
 V p=v(x+610*sinf(.00047f*z+.8f)+270*sinf(.0011f*z-.0004f*x),0,z+570*sinf(.00043f*x-1.1f)+240*cosf(.0012f*x));
 int a=int(floorf(p.x/quarterSize)),b=int(floorf(p.z/quarterSize));
 Quarter home{a,b,rgb(0),1.e9f};
 float nearest=1.e12f;
 for(int i=a-2;i<=a+2;i++)for(int j=b-2;j<=b+2;j++){
   V d=quarterSite(i,j)-p;
   float r2=dot(d,d);
   if(r2<nearest){nearest=r2;home.i=i;home.j=j;home.site=p+d;}
 }
 for(int i=a-2;i<=a+2;i++)for(int j=b-2;j<=b+2;j++){
   if(i==home.i&&j==home.j)continue;
   V s=quarterSite(i,j);
   home.edge=fminf(home.edge,dot((s+home.site)*.5f-p,unit(s-home.site)));
 }
 return home;
}
FN bool metropolitan(int i,int j){
 V s=quarterSite(i,j);
 return s.z<6400&&mix(hypotf(s.x,s.z),apron(s.x,s.z),.37f)<42500;
}
FN float stationYard(V q){
 V stop=siteCoordinates(stopSite(0),q);
 return fmaxf(fabsf(stop.x)-12600,fmaxf(-stop.z,stop.z-12300));
}
FN bool claimed(V ground){
 if(hypotf(ground.x,ground.z)>67000||downtown(ground.x,ground.z)<0)return false;
 if(wayGap(ground,-1,true)<0)return true;
 Quarter here=quarter(ground.x,ground.z);
 return metropolitan(here.i,here.j)&&stationYard(chart(ground))>0;
}

FN float corridor(V q){
 float distance=1.e7f;
 for(int k=0;k<4;k++){
   float offset=longitudinal(k)?q.x-crossing(k,q.z):q.z-crossing(k,q.x);
   distance=fminf(distance,fabsf(offset)-gauge(k));
 }
 return fminf(distance,spur::clear(q));
}
}
