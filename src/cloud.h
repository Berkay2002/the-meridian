#pragma once
#include "shared.h"

namespace weatherfield {
FN float slantCentre(V o,V d){
 constexpr float sheet=4450;
 float a=.5f/R;
 float b=d.y+dot(o,d)/R;
 float c=o.y-sheet+(dot(o,o)-sheet*sheet)*(.5f/R);
 float delta=b*b-4*a*c;
 if(b>=0||delta<=0)return -1;
 return 2*c/(sqrtf(delta)-b);
}
FN float orbitalView(float above){
 return ease(340000,860000,above);
}
FN float upperView(float above){
 return ease(90000,260000,above);
}
FN float eveningView(float above){
 return ease(24000,110000,above)*ease(970000,430000,above);
}
FN float featherView(float above){
 return ease(131000,270000,above)*ease(706000,520000,above);
}
FN float waterScale(float footprint){
 return .66f*mix(1.f,.52f,ease(228,1170,footprint))*mix(1.f,.66f,ease(640,1700,footprint));
}
FN float waterOpacity(float length,float density,float clear,float water){
 return 1-expf(-.0049f*length*density*clear*water);
}
constexpr float distantView=467000;
FN float aerialWeight(float height){
 float depth=logf(distantView/fmaxf(15400.f,height));
 return ease(0,logf(distantView/15400.f),depth);
}
FN float volumeWeight(float footprint){
 return ease(410,265,footprint);
}
FN float skySpread(float cosine){
 return mix(.203f,.093f,ease(.68f,.997f,cosine));
}
FN float shadowLoss(float cosine,float transmission,float direct,float surrounding){
 float forward=ease(.78f,.996f,cosine);
 float beam=.069f+.086f*transmission+.526f*forward;
 float scatter=.46f+.093f*transmission-.331f*forward;
 return direct*beam+surrounding*scatter;
}
FN float shadowSample(float cosine,float transmission,float unitSample){
 float energy=shadowLoss(cosine,transmission,1,1);
 float beam=shadowLoss(cosine,transmission,1,0);
 float target=energy*unitSample;
 return target<beam?0.f:target<.5f*(energy+beam)?-1.f:1.f;
}
FN V skyOffset(V sun,V horizontal,float cosine,float angle,float radius){
 float width=skySpread(cosine);
 float height=fminf(width*.74f,.91f*sat(sun.y));
 return (horizontal*(width*cosf(angle))+cross(horizontal,sun)*(height*sinf(angle)))*radius;
}
FN float seaLevel(V q){
 float reach=q.x*q.x+q.z*q.z;
 return -reach/(R+sqrtf(fmaxf(0,R*R-reach)));
}
FN float clearing(V q){
 return ease(2340,790,len(v(q.x-132,0,.65f*(q.z+3500))));
}
FN float gust(V q){
 return ease(4200,1650,len(v(q.x-810,0,q.z-90)));
}
FN float opening(V q){
 return (1-.88f*clearing(q))*(1-.57f*gust(q));
}
FN float columnDepth(Column c,float open=1){
 float water=sat(condensed(c.moisture,c.calm))*open;
 return ease(.05f,.64f,water)*fmaxf(0,c.limit-c.base-300);
}
FN V advect(V p,float time){
 float altitude=p.y-seaLevel(p);
 return v(p.x+(8.1f+.0013f*(altitude-4320))*time,altitude,p.z-2.7f*time);
}

FN float remoteView(float texel){
 return ease(105,240,texel);
}
FN float bankWeight(float verticalSpan){
 float span=verticalSpan/1080.f;
 if(span<=5.5f)return 0;
 if(span>=94.f)return 1;
 return ease(0,log2f(94/5.5f),log2f(span/5.5f));
}
struct Scale {float pixel,texel,bank;};
FN Scale scaleOf(float verticalSpan,float rows){
 return {verticalSpan/rows,verticalSpan/1080.f,bankWeight(verticalSpan)};
}
template<class Field>
#ifdef __CUDACC__
static __forceinline__ __device__
#else
inline
#endif
float frontWater(V q,const Field& field,float texel,float bank){
 float water=field.front(q);
 if(bank>0)water=mix(water,field.bank(q),bank*(.71f+.24f*remoteView(texel)));
 return water;
}

template<class Field>
#ifdef __CUDACC__
static __forceinline__ __device__
#else
inline
#endif
float bulkWater(V q,const Field& field,float texel,float bank){
 float outer=ease(74000,97000,fmaxf(fabsf(q.x),fabsf(q.z+10240)));
 float water=outer<1?frontWater(q,field,texel,bank):0;
 if(outer>0)water=mix(water,columnWater(airMass(q.x,seaLevel(q),q.z,texel,field),q.y),outer);
 return water;
}

template<class Field>
#ifdef __CUDACC__
static __forceinline__ __device__
#else
inline
#endif
float density(V q,float nearby,float time,const Field& field,Scale scale={}){
 const float bank=scale.bank;
 if(q.y<weatherfield::bottom||q.y>weatherfield::top)return 0;
 V f=q*.00172f;
 float coarse=field.noise(f*.26f+v(7,3,15))-.5f;
 float crumple=ease(310,95,scale.texel);
 float curl=crumple>0?crumple*(field.noise(f*.87f+v(25,11,91))-.5f):0;
 float shelf=field.noise(v(.000213f*q.x,13.619f,.000327f*q.z+.000169f*q.x))-.5f;
 float fold=field.noise(v(.000419f*q.z-.000184f*q.x,.00036f*q.y,.000293f*q.x))-.5f;
 V swirl=v(.8f*f.x+.6f*f.z,f.y,.8f*f.z-.6f*f.x);
 float upper=ease(3840,4760,q.y);
 float vigour=ease(-.29f,.31f,.83f*shelf+.62f*fold+.44f*coarse);
 float middle=ease(139,28,scale.pixel)*(1-.73f*bank);
 float ripple=middle>0?middle*(field.noise(swirl*3.47f+v(17,.022f*time,12))-.5f):0;
 float wisps=nearby>0?nearby*(field.noise(swirl*9.41f+v(3,14,.034f*time))-.5f):0;
 float fine=nearby*ease(20,6,scale.pixel);
 float detail=fine>0?fine*(field.noise(f*24.57f+v(32,22,.046f*time))-.5f):0;
 float turbulence=ripple+.61f*wisps+.39f*detail;
 float heaped=(.24f+.76f*upper)*(.21f+.79f*vigour);
 V w=swirl+v(.94f*coarse+.37f*turbulence,.54f*curl+.19f*ripple,.85f*curl-.46f*coarse+.24f*turbulence);
 float broad=ease(215,70,scale.texel)*(1-.79f*bank);
 float mass=broad>0?broad*field.lobe(w*v(.58f,.79f,.66f)):0;
 V s=q+v(coarse*436+curl*223+turbulence*79,coarse*184+curl*141+turbulence*93,
          curl*285-coarse*326+turbulence*97);
 float drag=ease(3500,3910,q.y)*ease(4780,3960,q.y);
 float hollow=(695*shelf+465*fold+237*coarse)*drag;
 s.y-=(45+545*heaped)*mass+hollow;
 s.x+=90*mass-.43f*hollow;
 float local=bulkWater(s,field,scale.texel,bank);
 if(fabsf(q.x)<5800&&fabsf(q.z)<8100){
   float vertical=ease(3700,4100,q.y)*ease(5320,4590,q.y);
   float east=ease(1600,152,len(v(1.21f*(q.x-1118),0,.71f*(q.z+2970))));
   float climb=ease(1810,165,len(v(.78f*(q.x-1324),0,q.z+340)));
   float wind=gust(q);
   float erode=sat(.49f+.95f*coarse+.87f*curl+.61f*ripple);
   float updraft=.65f*east+.72f*climb;
   local*=1-.88f*clearing(q);
   float ceiling=ease(4920,4510,q.y+174*coarse);
   local=local*(1-wind*.57f)*mix(1.f,ceiling,wind);
   local=fmaxf(local,updraft*erode*vertical*ceiling);
 }
 float billow=.46f*curl+.42f*coarse+(.67f*mass-.041f)*(.35f+.9f*heaped);
 if(local>.0001f){
   float core=ease(.06f,.52f,local);
   float torn=1.93f*turbulence+.31f*curl;
   float rounded=.431f*turbulence;
   if(middle>0){
     V turn=v(w.z-.21f*w.y,w.y+.14f*w.x,w.x+.28f*w.z);
     float medium=field.lobe(turn*2.23f+v(7.43f+1.7f*curl,.013f*time,3+1.3f*coarse));
     float fringe=nearby>0?field.lobe(f*7.36f+v(.62f*ripple,.027f*time+.51f*wisps,.41f*medium)):0;
     rounded+=(.17f+.67f*heaped)*(middle*medium+nearby*.49f*fringe)+nearby*.081f*detail;
   }
   billow+=mix(torn,rounded,core);
 }
 billow*=1-.45f*bank;
 float den=ease(.049f+.013f*bank,.718f-.078f*bank+.15f*remoteView(scale.texel),local+billow*sat(7.2f*local));
 float fetch=ease(2100,6700,hypotf(q.x,q.z-1310))*ease(97000,74000,hypotf(q.x,q.z+10240));
 if(q.y<4480&&fetch>0){
   float altitude=q.y-243*shelf-294*fold-150*coarse;
   float below=ease(3220,3430,q.y)*ease(4390,3810,altitude);
   V up=q+v(-226+342*coarse,638+191*fold,420+219*curl);
   float water=frontWater(up,field,scale.texel,bank);
   float drift=field.lobe(swirl*v(.43f,1.34f,.78f)+v(.05f*time,2.4f,11.62f));
   float knot=ease(.244f,.921f,.78f*water-.4f*shelf+.62f*curl+.41f*turbulence+.51f*drift+.57f*coarse);
   den=fmaxf(den,.37f*fetch*below*knot*(1-.92f*bank));
 }
 return den;
}
}
