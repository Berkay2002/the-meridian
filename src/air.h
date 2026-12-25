#pragma once
#include <cmath>
#ifdef __CUDACC__
#define WEATHER_FN static __forceinline__ __device__
#else
#define WEATHER_FN inline
#endif
namespace weatherfield {
constexpr int nx=864,ny=48,nz=896;
constexpr float pitch=240,dy=60;
constexpr float bottom=3200,top=bottom+dy*ny;
constexpr float dx=nx*pitch,dz=nz*pitch;
constexpr float x0=-dx*.5f,z0=-dz*.5f-10240;
constexpr int count=nx*ny*nz;
constexpr int bankStride=4,bankX=nx/bankStride,bankZ=nz/bankStride,bankCount=bankX*ny*bankZ;
static_assert(bankStride==4&&nx%bankStride==0&&nz%bankStride==0,"Integral weather cells");
constexpr int lattice=128,lobes=16;
constexpr float lobeMean=.27f;
constexpr float saturation=.519f,condensation=4.93f;
struct Column {float moisture,base,limit,calm;};
struct Settled {float moisture,base,limit,home;};
constexpr float landingFootprint=440,orbitalFootprint=1300;
constexpr int settledStride=2,settledX=nx/settledStride,settledZ=nz/settledStride;
WEATHER_FN float ramp(float from,float to,float x){
 float t=(x-from)/(to-from);
 t=t<0?0:t>1?1:t;
 return t*t*(3-2*t);
}
WEATHER_FN float settle(float height){
 return height<5050?height:5050+800*(1-expf((5050-height)/800));
}
WEATHER_FN float rounded(float x){
 float cell=floorf(x-.5f)+.5f,t=x-cell;
 return cell+t*t*(3-2*t);
}
constexpr float globe=6000000;
struct Bearing {float x,y,z;};
WEATHER_FN Bearing whirl(Bearing p,float x,float y,float z,float reach,float turn){
 float along=p.x*x+p.y*y+p.z*z;
 float hold=1-2*(1-along)/(reach*reach);
 if(hold<=0)return p;
 float angle=turn*hold*hold*(.35f+.65f*hold),s=sinf(angle),c=cosf(angle),lean=(1-c)*along;
 return {c*p.x+s*(y*p.z-z*p.y)+lean*x,c*p.y+s*(z*p.x-x*p.z)+lean*y,c*p.z+s*(x*p.y-y*p.x)+lean*z};
}
struct Climate {float moisture,texture;};
template<class Field>
WEATHER_FN Climate jetStream(float x,float y,float z,float footprint,const Field& field){
 auto noise=[&](float a,float b,float c){return field.noise(rounded(a),rounded(b),rounded(c))-.5f;};
 Bearing p={x/globe,1+y/globe,z/globe};
 float ruffle=noise(17.f*p.x+5.1f,17.f*p.y+12.7f,17.f*p.z+20.3f),shear=noise(41.f*p.x+8.8f,41.f*p.y+3.2f,41.f*p.z+29.6f);
 p={p.x+.012f*ruffle+.0085f*shear,p.y,p.z-.010f*ruffle+.009f*shear};
 p=whirl(p,-.1131f,.9866f,.1178f,.116f,3.3f);
 p=whirl(p,-.2217f,.9720f,-.0783f,.118f,2.3f);
 p=whirl(p,.1450f,.9707f,-.1917f,.114f,3.7f);
 p=whirl(p,.1483f,.9652f,.2150f,.092f,2.6f);
 float across=5.16f*p.z-3.06f*p.x,along=5.16f*p.x+3.06f*p.z,up=6*p.y;
 float meander=noise(.83f*across+11.2f,.83f*up+4.1f,.71f*along+27.4f);
 float sway=noise(2.3f*across+41.7f,2.3f*up+13.3f,1.9f*along+8.6f);
 float a=across+.62f*meander+.21f*sway,b=along+.31f*sway;
 float belts=noise(2.4f*a+3.7f,.9f*up+31.1f,.72f*b+17.9f);
 float bands=noise(6.7f*a+21.4f,2.f*up+9.3f,1.9f*b+1.1f*meander+5.2f);
 float streaks=noise(18.3f*a+2.1f*sway+7.7f,5.f*up+22.6f,4.3f*b+33.8f);
 float threads=noise(49.f*a+3.9f*sway+13.4f,11.f*up+2.9f,11.7f*b+44.3f)*ramp(4100,1500,footprint);
 return {.44f*belts+.50f*bands+(.24f+.35f*belts)*streaks+(.1f+.2f*bands)*threads,ramp(-.1f,.2f,bands-belts)};
}
template<class Field>
WEATHER_FN Column airMass(float x,float y,float z,float footprint,const Field& field){
 auto noise=[&](float a,float b,float c){return field.noise(rounded(a),rounded(b),rounded(c));};
 float system=noise(.0000056f*x+31.5f,.0000056f*y+5.4f,.0000067f*z+22.8f)-.5f;
 float fold=noise(.0000193f*x+.0000061f*z+7.f,.0000193f*y+19.f,.0000237f*z-.0000052f*x+3.f)-.5f;
 float lift=noise(.0000461f*x+23.f,.0000461f*y+7.f,.0000513f*z+17.f)-.5f;
 float calm=ramp(-.08f,.1f,fold-.6f*lift),seething=ramp(-.05f,.16f,lift);
 float u=.0000371f*x+.0000238f*z+.62f*fold+.33f*lift;
 float w=.0000527f*z-.0000412f*x+.71f*fold-.44f*lift;
 float level=.0000391f*y+11.38f;
 float abroad=ramp(210000,640000,sqrtf(x*x+z*z)+240000*(fold+system));
 float scattered=ramp(1500+1100*abroad,520+720*abroad,footprint),rows=ramp(1150,480,footprint);
 calm+=(1-calm)*(1-(1-.55f*abroad)*(.1f+.9f*scattered));
 float mass=(.17f+.25f*scattered)*(noise(u,level,w)-.5f);
 if(scattered>0)mass+=scattered*(.33f-.13f*calm)*(noise(2.17f*u-1.13f*w,2*level,1.54f*w+1.93f*u)-.5f);
 float along=.84f*u+.55f*w,across=.84f*w-.55f*u;
 if(rows>0)mass+=rows*(.17f-.03f*calm)*(noise(3.7f*along,4*level,6.7f*across+.9f*along)-.5f);
 float grain=ramp(430,135,footprint)*(1-.77f*calm);
 if(grain>0)mass+=(.07f+.08f*seething)*grain*(noise(13.7f*along+6.1f*across,8*level,14.9f*across-7.4f*along)-.5f);
 float spread=1-scattered*scattered;
 float moisture=.477f+1.51f*mass+.42f*system+.17f*lift+.055f*spread;
 if(abroad>0){
   Climate climate=jetStream(x,y,z,footprint,field);
   mass*=1-abroad*(.76f-.36f*climate.texture);
   moisture+=abroad*(.486f+.022f*spread+1.51f*mass+climate.moisture+.08f*lift-moisture);
 }
 float limit=4390+(2350-1350*calm)*(moisture-saturation)+(1050-730*calm)*mass;
 return {moisture,3890+260*lift+170*fold,settle(limit),calm};
}
WEATHER_FN float settling(float footprint){
 float t=(orbitalFootprint-footprint)/(orbitalFootprint-landingFootprint);
 return t<0?0:t>1?1:t;
}
WEATHER_FN Column landed(Column region,Settled s,float footprint){
 float home=s.home*settling(footprint);
 auto over=[&](float a,float b){return a+(b-a)*home;};
 return {over(region.moisture,s.moisture),over(region.base,s.base),over(region.limit,s.limit),region.calm*(1-home)};
}
WEATHER_FN float condensed(float moisture,float calm){
 return (condensation-2.9f*calm)*(moisture-saturation+.07f*calm);
}
WEATHER_FN float columnWater(Column c,float height){
 float below=(height-c.base)/342,above=(c.limit-height)/524;
 float edge=(below<above?below:above)+.086f;
 float water=condensed(c.moisture,c.calm);
 water=water<0?0:water>1?1:water;
 return water*ramp(0,1,edge);
}
#ifndef __CUDACC__
struct Lattice {float noise(float x,float y,float z)const;};
void lowpass(const unsigned char* input,unsigned char* output);
void eddies(unsigned char* destination);
void load(unsigned char* destination,bool announce=true);
void landingWeather(Settled* destination);
#endif
}
