#pragma once
#include "shared.h"
#include "power.h"

namespace airlight {
FN float column(float h,float mu,float scale){
 float curvature=scale*fmaxf(0,1-mu*mu)/(R+h);
 float density=expf(-h/scale);
 if(mu*mu>110*curvature){
    float a=curvature/(mu*mu);
    return density*(1-a+3*a*a)/mu;
 }
 if(mu*mu>7*curvature){
    float tail=0;
    for(int k=7;k>0;--k)tail=k*curvature/(mu+tail);
    return density/(mu+tail);
 }
 float inv=1/sqrtf(2*curvature);
 float x=mu*inv;
 float t=1/(1+.3275911f*x);
 float ex=t*(.254829592f+t*(-.284496736f+t*(1.421413741f+t*(-1.453152027f+t*1.061405429f))));
 return density*1.77245385f*inv*ex;
}
FN V transmission(V tau){return v(expf(-tau.x),expf(-tau.y),expf(-tau.z));}

FN V citySource(V radial,V direction,V sun,float mu){
 float depth=5050/(.027f+mu);
 V source=rgb(0);
 for(int i=0;i<3;i++){
   float offset=i==0?.14f:i==1?.84f:1.88f;
   V normal=unit(radial-direction*(depth*offset));
   V point=(normal-v(0,1,0))*R;
   V radiance=power::upward(point,dot(normal,sun));
   source=source+radiance*(i==0?.37f:i==1?.41f:.22f);
 }
 return source;
}

FN float upperAir(float h){return ease(12500,58000,h);}
FN float darkness(float h){return ease(logf(9800.f),logf(220000.f),logf(fmaxf(1,h)));}
FN float urbanColumn(float h){
 float high=ease(logf(125000.f),logf(25000.f),logf(fmaxf(1,h)));
 float middle=ease(34000,11000,h);
 return .08f*high*sqrtf(high)+.49f*middle*middle+.43f*ease(18500,5200,h);
}
struct Haze {
 float extinction,down;
 FN float opacity(float altitude,float distance)const{
   return (1-expf(-fminf(distance,17000)*extinction))*urbanColumn(altitude);
 }
 FN V illuminate(V radiance)const{
   return radiance*mix(rgb(1),v(.38f,.43f,.48f),down);
 }
};
FN Haze hazeProfile(float altitude,float direction,float lower,float passage){
 float valley=ease(1560,3100,altitude)*ease(31000,14000,altitude);
 float down=valley*ease(-.01f,-.79f,direction);
 float extinction=.000104f-.000044f*ease(2400,6350,altitude)+.00054f*ease(2350,800,altitude)+lower*.0068f;
 return {extinction*(1-.32f*valley-.28f*down-.47f*passage),down};
}
FN V shade(V colour,V eye,V ray,float distance,V sun){
 V from=eye+v(0,R,0);
 float above=len(from)-R;
 if(above<=12500)return colour;
 float nearest=fminf(distance,fmaxf(0,-dot(from,ray)));
 V radial=from+ray*nearest;
 float radius=len(radial);
 float h=fmaxf(0,radius-R);
 if(h>115000||nearest<=0)return colour;
 V up=radial/radius;
 float mu=sat(-dot(ray,up));
 float gas=column(h,mu,8050.f),dust=column(h,mu,2410.f);
 if(distance>nearest){
    gas*=2;dust*=2;
 }
 if(above<117000){
    float angle=sat(-dot(from,ray)/(R+above));
    gas=fmaxf(0,gas-column(above,angle,8050.f));
    dust=fmaxf(0,dust-column(above,angle,2410.f));
 }
 float height=dot(up,sun);
 float lit=ease(-.136f,.19f,height);
 float scatter=dot(sun,ray);
 float grazing=lit*(.69f+.31f*scatter*scatter);
 float forward=powf(sat(.48f+.52f*scatter),13);
 V extinction=v(.023f,.047f,.094f)*gas+v(.029f,.027f,.024f)*dust;
 V through=transmission(extinction);
 float low=1-expf(-.093f*dust);
 V highBlue=mix(v(.107f,.183f,.29f),v(.311f,.348f,.388f),low);
 V ambient=highBlue*(grazing+.011f)+v(.37f,.303f,.211f)*(lit*forward);
 float sunset=ease(.17f,-.03f,height)*ease(-.19f,-.011f,height);
 V amber=v(.352f,.146f,.059f);
 ambient=mix(ambient,amber,.61f*sunset);
 float city=ease(-.015f,-.187f,height)*ease(32500,2600,h);
 if(city>0)ambient=ambient+citySource(radial,ray,sun,mu)*city;
 return mix(colour,colour*through+ambient*(rgb(1)-through),upperAir(above));
}
}
