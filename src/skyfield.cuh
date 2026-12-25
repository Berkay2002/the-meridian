#pragma once
#include "cloud.h"
#include "airlight.h"
D V skyCoordinates(V p){return weatherfield::advect(p,P.time);}
D float frontDensity(cudaTextureObject_t texture,V q){
 return tex3D<float>(texture,(q.z-weatherfield::z0)/weatherfield::dz,
        (q.y-weatherfield::bottom)/(weatherfield::top-weatherfield::bottom),
        (q.x-weatherfield::x0)/weatherfield::dx);
}
D float lobe(V q){
 constexpr float k=1.f/weatherfield::lobes;
 return tex3D<float>(P.eddies,q.x*k,q.y*k,q.z*k)-weatherfield::lobeMean;
}
struct SkyTexture {
 D float front(V q){return frontDensity(P.front,q);}
 D float bank(V q){return frontDensity(P.banks,q);}
 D float noise(V q){return ::noise(q);}
 D float noise(float x,float y,float z){return ::noise(v(x,y,z));}
 D float lobe(V q){return ::lobe(q);}
};
D float skyDensity(V q,float nearby,weatherfield::Scale scale){
 return weatherfield::density(q,nearby,P.time,SkyTexture{},scale);
}
D float transmittedLight(V p,float local,weatherfield::Scale scale,bool close){
 float depth=0,step=45,growth=close?1.83f:2.35f+.4f*weatherfield::remoteView(scale.texel);
 int count=close?7:5,exact=close?3:2;
 for(int k=0;k<count;k++){
   p=p+P.sun*step;
   V q=skyCoordinates(p);
   if(q.y>weatherfield::top||q.y<weatherfield::bottom)break;
   float density=k<exact?skyDensity(q,local,scale)
                        :weatherfield::bulkWater(q,SkyTexture{},scale.texel,scale.bank);
   depth+=density*step;
   step*=growth;
   if(depth>640)break;
 }
 return expf(-.00761f*depth);
}
D weatherfield::Column airColumn(V q,float footprint){
 weatherfield::Column region=weatherfield::airMass(q.x,weatherfield::seaLevel(q),q.z,footprint,SkyTexture{});
 if(weatherfield::settling(footprint)<=0)return region;
 float blur=2.6f*fmaxf(0,footprint-weatherfield::landingFootprint);
 weatherfield::Settled mean={0,0,0,0};
 for(int k=0;k<4;k++){
   float side=k&2?blur:-blur,x=q.x+side*(k&1?1.f:-.42f),z=q.z+side*(k&1?.42f:1.f);
   float4 s=tex2D<float4>(P.settled,(z-weatherfield::z0)/weatherfield::dz,(x-weatherfield::x0)/weatherfield::dx);
   mean.moisture+=.25f*s.x;mean.base+=.25f*s.y;mean.limit+=.25f*s.z;mean.home+=.25f*s.w;
 }
 return weatherfield::landed(region,mean,footprint);
}
D float skyShadow(V x,float bank,float footprint){
 V up=unit(x+v(0,R,0));
 float elevation=dot(P.sun,up);
 if(elevation<.048f)return 1;
 V p=skyCoordinates(x);
 if(p.y>weatherfield::top)return 1;
 float floor=fmaxf(3650,p.y);
 float step=(5460-floor)/6.f;
 if(step<=0)return 1;
 float optical=0;
 float outlying=fmaxf(1-weatherfield::volumeWeight(footprint),
                      ease(74000,97000,fmaxf(fabsf(p.x),fabsf(p.z+10240))));
 if(outlying<1)for(int i=0;i<6;i++){
   float y=floor+(i+.5f)*step;
   V q=p+P.sun*((y-p.y)/P.sun.y);
   optical+=step*weatherfield::frontWater(q,SkyTexture{},footprint,bank);
 }
 if(outlying>0){
   V q=p+(P.sun-up*elevation)*((4420-p.y)/elevation);
   float depth=weatherfield::columnDepth(airColumn(q,footprint))*weatherfield::waterScale(footprint)/weatherfield::waterScale(0);
   optical=mix(optical,depth,outlying);
 }
 float cast=mix(.71f,.43f,weatherfield::orbitalView(P.a.o.y));
 return 1-ease(.048f,.31f,elevation)*cast*(1-expf(-.0043f*optical/elevation));
}
D bool inShadow(V p,V d,float maxRange,float shutter){
 U mask=0;
 optixTrace(P.scene,p,d,.05f,maxRange,shutter,255,
    OPTIX_RAY_FLAG_TERMINATE_ON_FIRST_HIT|OPTIX_RAY_FLAG_DISABLE_ANYHIT|
    OPTIX_RAY_FLAG_DISABLE_CLOSESTHIT,0,1,0,mask);
 return mask!=0xffffffffu;
}
struct Daylight {
 V rayleigh,sun,underglow;float forward,lit,day,relief,orbital,aloft,afterglow,gloaming;
};
D Daylight daylightAlong(V o,V d,float elevation){
 float cosine=sat(dot(P.sun,d));
 float orbital=weatherfield::orbitalView(o.y);
 float dusk=ease(mix(.43f,.21f,orbital),mix(.039f,-.02f,orbital),elevation),day=ease(-.071f,.143f,elevation);
 float above=ease(11000,36000,o.y),aloft=weatherfield::upperView(o.y),remote=P.time>100?weatherfield::eveningView(o.y):0,gloaming=remote*ease(.17f,.04f,elevation);
 V evening=mix(v(.161f,.123f,.181f),v(.051f,.081f,.154f),above);
 V setting=mix(mix(v(1.53f,.522f,.227f),v(2.21f,.89f,.42f),above),v(2.13f,1.09f,.67f),aloft);
 evening=mix(evening,v(.128f,.121f,.176f),gloaming);
 setting=mix(setting,v(1.93f,1.24f,.86f),gloaming);
 return {mix(v(.167f,.245f,.346f),evening,dusk),
         mix(v(1.12f,1.055f,.963f)*(1+.3f*orbital),setting,dusk),
         v(.099f,.041f,.018f)*((1-day)*.86f*(1-.78f*above)*(1-.45f*aloft)*(1-gloaming)),
         .24f*powf(cosine,5.f)+2.23f*powf(cosine,36.f),
         ease(-.18f,.077f,elevation),day,above*dusk,orbital,aloft,
         fmaxf(aloft,remote)*ease(-.095f,.02f,elevation)*ease(.24f,.05f,elevation),gloaming};
}
D V cloudLight(const Daylight& sky,float transmission,float altitude,float density){
 transmission+=.115f*sky.afterglow;
 float height=ease(3260,5370,altitude),fill=1-.74f*sky.relief;
 float bounce=(.033f+.043f*height)*fill+.187f*sqrtf(transmission)*fill;
 float silver=transmission*(.73f+sky.forward)*(.62f+.58f*height);
 float open=mix(.31f+.712f*height,.09f+1.36f*ease(3950,5900,altitude),sky.relief);
 float topLight=open*(1-.36f*density);
 V light=sky.rayleigh*topLight+sky.sun*(bounce+silver);
 return light*(.029f+.38f*sky.lit+.56f*sky.day)+mix(v(.064f,.067f,.104f),v(.031f,.042f,.069f),sky.aloft)*(1-sky.lit);
}
D float softDepth(const weatherfield::Column& c,float torn){
 float water=weatherfield::condensed(c.moisture,c.calm)+torn;
 return ease(-.12f,1.5f,water)*fmaxf(0,c.limit-c.base-300);
}
D float eveningDepth(const weatherfield::Column& c,V q,float footprint){
 float billow=ease(1500,500,footprint),curl=ease(800,250,footprint);
 V p=v(.00029f*q.x+.00011f*q.z,7.31f,.00037f*q.z-.00009f*q.x);
 float torn=billow*(noise(p)-.5f)+.85f*curl*(noise(p*2.93f+v(3.7f,11.2f,5.1f))-.5f);
 return .6f*softDepth(c,1.35f*torn);
}
D float featherBody(V q,float water,float footprint){
 float mass=ease(-1.f,1.9f,water);
 if(mass<=0)return 0;
 float wind=.86f*q.x+.51f*q.z,across=.86f*q.z-.51f*q.x;
 V p=v(.000052f*wind,5.17f,.000098f*across);
 float sway=noise(p*.61f+v(2.3f,8.1f,4.7f))-.5f;
 p=p+v(.4f*sway,0,1.3f*sway);
 float bank=noise(p)-.5f,tuft=noise(v(2.7f*p.x+.8f*bank,9.41f,2.3f*p.z+1.1f*bank))-.5f;
 float strand=ease(900,320,footprint)*(noise(v(6.1f*p.x+1.9f*tuft,3.73f,7.4f*p.z+1.3f*bank))-.5f);
 float puff=.47f+1.05f*bank+.62f*tuft+.38f*strand;
 return mass*ease(.72f-mass,1.95f-mass,puff);
}
D V distantSheet(V c,V o,V d,float range,float footprint,float weight,const Daylight& daylight){
 V at=o+d*range,q=skyCoordinates(at);
 weatherfield::Column here=airColumn(q,footprint);
 float depth=weatherfield::columnDepth(here,mix(1.f,weatherfield::opening(q),weatherfield::settling(footprint)));
 const float torn=daylight.gloaming*ease(960,400,footprint);
 if(torn>0)depth=mix(depth,eveningDepth(here,q,footprint),torn);
 const float feather=daylight.gloaming*weatherfield::featherView(o.y)*ease(1150,700,footprint);
 if(depth<=1&&feather<=0)return c;
 V up=unit(at+v(0,R,0));
 float elevation=dot(P.sun,up);
 V level=unit(P.sun-up*elevation);
 weatherfield::Column sunward=airColumn(q+level*fmaxf(2700,2.6f*footprint),footprint);
 float slope=(here.limit-here.base)-(sunward.limit-sunward.base)*ease(0,.2f,sunward.moisture-weatherfield::saturation+.07f);
 if(torn>0)slope=mix(slope,1.5f*(softDepth(here,0)-softDepth(sunward,0)),torn);
 float high=ease(.02f,.29f,elevation),shaded=mix(mix(70.f,-950.f,high),mix(-600.f,-1900.f,high),daylight.orbital);
 float transmission=mix(.005f,.025f,high)+.4f*ease(shaded,1650,slope+500*fmaxf(0,elevation));
 V light=cloudLight(daylight,transmission,here.limit-190,.8f);
 float slant=fmaxf(.3f,-dot(up,d));
 float cover=weatherfield::waterOpacity(depth/slant,1,1,weatherfield::waterScale(footprint));
 if(feather>0){
   V aside=cross(up,level)*4300;
   auto water=[](const weatherfield::Column& s){return weatherfield::condensed(s.moisture,s.calm);};
   float sunny=water(sunward);
   float broad=.34f*water(here)+.22f*(sunny+water(airColumn(q+aside,footprint))+water(airColumn(q-aside,footprint)));
   float body=featherBody(q,broad,footprint);
   float ahead=featherBody(q+level*3600,mix(broad,sunny,.7f),footprint);
   float glow=.015f+.27f*ease(-.35f,.5f,body-ahead)+.05f*(1-body);
   V soft=cloudLight(daylight,glow,5050,.35f+.5f*body);
   light=mix(light,soft,feather);
   cover=mix(cover,1-expf(-2.1f*body/sqrtf(slant)),feather);
 }
 light=light+daylight.underglow;
 light=airlight::shade(light,o,d,range,P.sun);
 cover*=1-.38f*daylight.aloft*(1-daylight.lit);
 return mix(c,light,cover*weight);
}
D float cloudBlur(float clear,float height){
 return .0084f*ease(.6f,.25f,clear)*ease(9400,6700,height);
}
D V troposphere(V c,V o,V d,float t,float jitter,bool surface,float shutter,float& clear){
 clear=1;
 float farView=ease(7900,22700,o.y);
 float incidence=surface?sat(-dot(unit(o+d*t+v(0,R,0)),d)):0;
 float distance=weatherfield::aerialWeight(o.y);
 float orbital=weatherfield::orbitalView(o.y);
 float amount=mix(1.f,ease(.039f*(1-orbital),mix(.27f,.11f,orbital),incidence),farView);
 if(amount<=0)return c;
 float eye=skyCoordinates(o).y;
 float centre=fmaxf(0,(4450-eye)*d.y/fmaxf(1e-8f,d.y*d.y));
 float low=ease(7450,3890,eye);
 centre=fminf(centre,fminf(mix(450000.f,24500.f,low),t));
 if(farView>0&&surface){
   float projected=weatherfield::slantCentre(o,d);
   if(projected>0)centre=mix(centre,projected,farView);
   else if(farView>=1)return c;
 }
 V at=o+d*centre;
 const Daylight daylight=daylightAlong(o,d,mix(P.sun.y,dot(P.sun,unit(at+v(0,R,0))),farView));
 float projection=2*centre*len(P.a.u)/1080.f;
 float volume=surface?mix(1.f,weatherfield::volumeWeight(projection),farView):1.f;
 if(surface){
   float visibility=ease(9800,23000,o.y);
   if(visibility>0)
     c=c*mix(1.f,skyShadow(o+d*t,weatherfield::bankWeight(1080*projection),projection),amount*visibility);
 }
 if(volume<1)c=distantSheet(c,o,d,centre,projection,amount*(1-volume),daylight);
 if(volume<=0)return c;
 float h=skyCoordinates(at).y;
 float slope=d.y+(at.x*d.x+at.z*d.z)/R;
 if(fabsf(slope)<.00001f)slope=copysignf(.00001f,slope);
 float entry=centre+(weatherfield::bottom-h)/slope;
 float exit=centre+(weatherfield::top-h)/slope;
 float a=fmaxf(0,fminf(entry,exit)),b=fminf(t,fmaxf(entry,exit));
 b=fminf(b,a+42500);
 if(b<=a)return c;
 float span=(a+b)*len(P.a.u);
 float local=ease(34300,7300,a);
 const weatherfield::Scale scale=weatherfield::scaleOf(span,P.height);
 float water=weatherfield::waterScale(scale.texel)*(1-.42f*daylight.gloaming);
 amount*=volume;
 int steps=16+int(18*distance+40*local+.5f);
 float ds=(b-a)/steps,trans=1;
 float cosine=sat(dot(P.sun,d));
 float dusk=ease(.43f,.039f,P.sun.y);
 V horizon=mix(v(.645f,.816f,1.018f),v(.78f,.326f,.156f),dusk)*daylight.lit;
 float tangential=ease(.17f,.042f,fabsf(d.y))*ease(11600,6100,eye);
 float horizonMist=tangential*mix(.36f,1.f,low);
 float phase=2*PI*jitter;
 float disk=.013f*sqrtf(fract(79.13f*jitter));
 V tangent=unit(cross(P.sun,v(0,1,0)));
 V solar=unit(P.sun+(tangent*cosf(phase)+cross(tangent,P.sun)*sinf(phase))*disk);
 float reach=7300+6600*fract(17.37f*jitter);
 V offset=weatherfield::skyOffset(P.sun,tangent,cosine,2*PI*fract(11.71f*jitter),
                                  sqrtf(fract(47.59f*jitter)));
 U shadowSeed=__float_as_uint(jitter);
 bool close=rnd(shadowSeed+7411u)<local;
 V scatter=rgb(0);
 for(int i=0;i<steps;i++){
   float range=a+ds*(i+jitter);
   V p=o+d*range;
   V q=skyCoordinates(p);
   float density=skyDensity(q,local,scale);
   if(density<.0065f)continue;
   float clear=1-.92f*horizonMist*ease(11400,33800,range);
   float stop=weatherfield::waterOpacity(ds,density,clear,water);
   float transmission=transmittedLight(p,local,scale,close&&trans>.42f);
   if(transmission>.03f&&p.y<6400&&P.sun.y>0&&trans*stop>.0019f){
     float vicinity=ease(11500,6100,len(v(p.x,0,p.z-P.terminal)))*ease(0,.039f,P.sun.y);
     if(vicinity>0){
       float choice=weatherfield::shadowSample(cosine,transmission,rnd(shadowSeed+i*52237u));
       V beam=choice==0?solar:unit(P.sun+offset*choice);
       if(inShadow(p,beam,reach,shutter))
         transmission*=1-vicinity*weatherfield::shadowLoss(cosine,transmission,1,1);
     }
   }
   V light=cloudLight(daylight,transmission,q.y,density);
   float veil=ease(5600,28200,range)*(.32f*low+.68f*horizonMist);
   light=mix(light,horizon,veil);
   scatter=scatter+light*(trans*stop);trans*=1-stop;
   if(trans<.017f)break;
 }
 float coverage=1-trans;
 if(coverage<=0)return c;
 V cloud=scatter/coverage+daylight.underglow;
 if(o.y>12000)cloud=airlight::shade(cloud,o,d,.5f*(a+b),P.sun);
 clear=1-coverage*amount;
 return mix(c,cloud,1-clear);
}
