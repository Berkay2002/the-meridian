#pragma once
#include "trade_layout.h"
D V marketTrim(V p,V n,V d,Face f,float px,V& base,float& gloss){
 float seed=f.seed,u=p.x*n.z-p.z*n.x,h=p.y;
 float grain=noise(p*31.7f),patch=noise(p*1.41f);
 float mark=noise(p*v(4.5f,.297f,3.2f));
 float film=noise(p*v(.24f,.064f,.54f));
 float lip=ease(.78f,.21f,mark);
 float keep=ease(.364f,.017f,px);
 V light=rgb(0);gloss=.127f;
 if(f.mat==BRICK){
   float row=p.y*2.37f;
   float column=u*.967f+hash2(7.14f,row);
   float edge=fmaxf(line(column+.5f,.019f),line(row+.5f,.036f))*keep;
   float streak=ease(.6f,.87f,.643f*mark+.51f*film);
   float fire=hash2(column,row);
   V clay=mix(v(.063f,.096f,.104f),v(.284f,.143f,.084f),.65f*seed+.35f*fire);
   base=clay*((.61f+.58f*patch+.46f*(grain-.5f))*(1-.59f*edge-.27f*streak));
   gloss=.097f+.16f*streak;
 }else if(f.mat==SHUTTER){
   float rim=line(h*6.4f+.5f,.225f)*keep;
   float nail=line(u*1.7f,.109f)*line(h*6.4f,.067f);
   base=mix(v(.146f,.128f,.079f),v(.052f,.13f,.139f),seed)*
          ((1-.473f*rim+.73f*nail)*(.32f+.86f*mark+.36f*patch));
   gloss=.19f+.27f*rim;
 }else if(f.mat==AWNING||f.mat==AWNING_TRIM){
   float wear=ease(.47f,.84f,.72f*patch+.436f*mark);
   float seam=fmaxf(line(p.z*.86f+seed,.032f),line(p.x*.62f,.026f));
   V cloth=seed<.18f?v(.069f,.179f,.203f):seed<.29f?v(.443f,.235f,.077f):
           seed<.62f?v(.397f,.087f,.033f):seed<.81f?v(.164f,.28f,.213f):v(.571f,.425f,.227f);
   if(f.mat==AWNING_TRIM)cloth=mix(v(.268f,.229f,.172f),v(.043f,.074f,.113f),seed);
   float wet=ease(.39f,.66f,noise(p*v(1.13f,.32f,2.77f)));
   base=mix(cloth,v(.34f,.286f,.207f),wear*.61f)
      *((.63f+.54f*patch+.27f*grain-.39f*seam)*(1-.36f*wet-.31f*lip));
   gloss=.082f+.156f*wet;
 }else if(f.mat==FROSTED){
   int row=int(seed>=.5f);
   float grade=fract(2*seed);
   float rib=line(h*13+seed,.182f);
   float edge=sat(-dot(n,d));
   base=v(.204f,.149f,.096f);gloss=.31f;
   light=lanternColour(row,grade)*((.643f+.521f*edge)*
      (.94f-.239f*keep*rib+.136f*(patch-.5f)+.064f*(grain-.5f)));
 }else if(f.mat==SIGN_TUBE){
   base=v(.177f,.164f,.139f);gloss=.265f;
   light=(seed>.55f?v(.27f,.601f,.736f):v(.92f,.481f,.161f))*(2.747f+.51f*patch+.71f*seed);
 }else if(f.mat==BOILER_GLASS){
   float across=fract(u*1.37f+.41f*d.z);
   float frames=1-.76f*line(h*1.8f,.074f)-.151f*line(across*17,.22f);
   float room=hash2(u*.57f,h*.59f);
   V amber=v(1.17f,.532f,.181f),jade=v(.182f,.58f,.627f);
   base=v(.021f,.076f,.086f)*(.62f+.74f*mark);
   float haze=ease(.72f,.284f,.63f*film+.49f*mark);
   float fixture=.149f+.86f*line(h*.64f+seed,.19f)+.126f*room;
   light=(seed>.445f?amber:jade)*(frames*fixture*(.16f+.79f*haze)*(.28f+.681f*seed));
   gloss=.278f+.287f*haze;
 }else if(f.mat==POTTERY){
   V glaze=seed<.23f?v(.057f,.174f,.182f):seed<.45f?v(.312f,.072f,.034f):
            seed<.71f?v(.524f,.406f,.268f):v(.232f,.282f,.154f);
   float band=line(h*12.7f+seed,.14f)*keep;
   base=glaze*((.61f+.56f*grain+.36f*patch)*(1-.66f*band));
   gloss=.436f+.162f*patch;
 }else if(f.mat==PRODUCE){
   base=(seed<.22f?v(.257f,.022f,.013f):seed<.42f?v(.576f,.191f,.036f):
        seed<.7f?v(.127f,.249f,.039f):v(.451f,.287f,.103f))*(.62f+.79f*grain);
   gloss=.197f;
 }else if(f.mat==WORKTOP){
   V board=mix(v(.063f,.094f,.092f),v(.149f,.052f,.023f),seed);
   float scratch=noise(p*v(17.4f,11.76f,1.52f));
   base=board*((.58f+.49f*patch+.46f*mark+.34f*(scratch-.5f))*(1-.41f*lip));
   gloss=.162f+.127f*patch;
 }else if(f.mat==HAIR){
   base=mix(v(.013f,.009f,.009f),v(.148f,.078f,.043f),seed)*(.74f+.59f*grain);
 }else base=mix(v(.021f,.019f,.015f),v(.081f,.056f,.032f),seed);
 return light;
}

D V practical(V from,V n,V d,V at,V hue,float width,float power,float gloss,float shutter){
 V delta=at-from;float r2=dot(delta,delta);
 if(r2<.174f||r2>1190)return rgb(0);
 V beam=unit(delta);
 float incidence=sat(dot(n,beam))*(.36f+.64f*sat(.28f+beam.y));
 if(incidence<.013f)return rgb(0);
 Face blocker;float t;
 if(trace(from,beam,blocker,t,shutter)&&t<sqrtf(r2)-width)return rgb(0);
 float specular=powf(sat(dot(unit(beam-d),n)),74.f)*gloss;
 return hue*(power*(incidence+1.36f*specular)/(3.6f+r2));
}

struct TradeLamp{V at,hue;float width,power,fade;};
static __noinline__ __device__ bool tradeLamp(const V& pos,int which,float station,TradeLamp& lamp){
 int side=pos.x>0?1:-1;
 if(which==0){
   int lot=int(roundf((pos.z+152-2*side)/12.f));
   if(pos.y>=9.3f||fabsf(pos.x)>=16.f||lot<0||lot>=16)return false;
   Stand shop=trade::shopAt(lot,side);
   lamp={counterLamp(shop,side)+v(0,-.041f,station*(shop.length-.5f)),v(1.14f,.594f,.221f),.244f,16.7f+8.4f*shop.finish,ease(9.3f,4.6f,pos.y)};
   return true;
 }
 if(which==1){
   int bay=int(roundf((pos.z+183-side*2)/14.f));
   if(bay<0||bay>=20||pos.y>=29)return false;
   lamp={arcadeLight(bay,side)+v(0,-.044f,.518f*station),arcadeHue(bay,side),.541f,54.f,ease(29,20,pos.y)};
   return true;
 }
 V h=pos-fanHub(side);
 float r=dot(h,h);
 if(pos.y<=3||pos.y>=22||fabsf(pos.x)<=6.5f||r>=132)return false;
 lamp={inspectionLight(side)+v(.437f*station,-.077f,0),side>0?v(.261f,.558f,.714f):v(1.14f,.562f,.198f),.617f,55,ease(132,53,r)};
 return true;
}
D V tradeLight(V pos,V origin,V n,V d,float gloss,U seed,float shutter){
 V illumination=rgb(0);
 float station=rnd(seed+421)-.5f;
#pragma unroll 1
 for(int which=0;which<3;which++){
   TradeLamp lamp;
   if(tradeLamp(pos,which,station,lamp))
     illumination=illumination+practical(origin,n,d,lamp.at,lamp.hue,lamp.width,lamp.power,gloss,shutter)*lamp.fade;
 }
 return illumination;
}
