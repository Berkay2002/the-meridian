#pragma once
#include "carrier_layout.h"

namespace foundry {
D Cam poseAt(float shutter){
 return carrierPose(P.carrier-v(0,0,51*shutter/48.f),P.time+shutter/48.f);
}
D V aboard(Cam hull,V a){return v(dot(a,hull.r),dot(a,hull.u),dot(a,hull.f));}
constexpr float satin=.19f;
struct Exposure {float soot,heat;};
D Exposure exhausted(V p){
 int side=p.x<0?-1:1;
 Exposure e{0,0};
 int i=int(roundf((p.z-wellZ(0))/98.f));
 for(int k=i-1;k<=i+1;k++){
   if(k<0||k>=wellCount)continue;
   V q=p-fanAxis(k,side);
   float r=hypotf(q.x,q.z);
   float spread=q.x/(6.4f+.16f*fmaxf(0,q.z));
   float wake=q.z<0?0:expf(-q.z*.045f-spread*spread);
   e.soot=fmaxf(e.soot,fmaxf(wake*ease(7,12,r),ease(13.4f,9.2f,r)*.6f));
   e.heat=fmaxf(e.heat,ease(9.9f,5.6f,r)*ease(5,1,fabsf(q.y)));
 }
 V drive=p-driveAxis(side);
 float barrel=ease(14.f,11.f,hypotf(drive.x,drive.y));
 e.heat=fmaxf(e.heat,barrel*ease(12,58,drive.z));
 e.soot=fmaxf(e.soot,barrel*ease(-8,49,drive.z)*.8f);
 return e;
}
D V tempered(float heat){
 V straw=v(.307f,.246f,.162f),plum=v(.163f,.123f,.126f),blue=v(.111f,.128f,.153f),ash=v(.181f,.169f,.157f);
 V c=mix(v(.27f,.251f,.229f),straw,ease(.12f,.37f,heat));
 c=mix(c,plum,ease(.37f,.54f,heat));
 c=mix(c,blue,ease(.54f,.71f,heat));
 return mix(c,ash,ease(.76f,.97f,heat));
}
D V livery(float key){
 if(key<.16f)return v(.316f,.089f,.049f);
 if(key<.31f)return v(.447f,.281f,.093f);
 if(key<.47f)return v(.067f,.187f,.187f);
 if(key<.64f)return v(.443f,.418f,.351f);
 if(key<.81f)return v(.079f,.128f,.196f);
 return v(.164f,.193f,.133f);
}
D V uniform(float dye){
 if(dye>1)return v(.36f,.21f,.14f);
 if(dye>.8f)return v(.71f,.67f,.57f);
 if(dye>.6f)return v(.83f,.81f,.71f);
 if(dye>.3f)return v(.68f,.231f,.044f);
 return dye>.1f?v(.057f,.071f,.089f):v(.031f,.031f,.031f);
}
D V finish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 Cam hull=poseAt(shutter);
 V p=aboard(hull,x-hull.o),N=aboard(hull,n),D0=aboard(hull,d);
 U m=f.mat;
 float seed=f.seed;
 float facing=sat(-dot(N,D0));
 if(m==KEEL_LAMP||m==KEEL_ARC||m==CARRIER_BULB||m==CARRIER_SIGNAL){
   base=v(.12f,.11f,.09f);gloss=.12f;
   float grime=.71f+.42f*noise(p*2.1f);
   if(m==KEEL_ARC)return glow(m)*(grime*(.42f+.68f*facing));
   if(m==CARRIER_SIGNAL)return (seed<.3f?v(3.9f,.21f,.06f):v(.19f,2.61f,1.07f))*(.34f+.66f*facing);
   if(m==CARRIER_BULB)return glow(m)*(grime*(.31f+.69f*facing));
   int side=p.x<0?-1:1;
   V lamp=p-keelLight(int(roundf((p.z-5.1f*side)/34.f)),side);
   float offset=fabsf(lamp.z)-.31f,tube=.41f+.94f*expf(-9.f*offset*offset);
   return glow(m)*(grime*(fabsf(lamp.x)<1.5f&&fabsf(lamp.z)<.9f?tube*ease(1.34f,1.02f,fabsf(lamp.x)):1.f)*(.55f+.45f*facing));
 }
 if(m==CARRIER_SUIT){
   base=uniform(seed);gloss=seed>.8f&&seed<1?.31f:.05f;
   return rgb(0);
 }
 bool belly=fabsf(N.y)>.6f,flank=fabsf(N.x)>.7f;
 float close=ease(.13f,.024f,px),middle=ease(.42f,.08f,px);
 float across=flank?p.z:p.x,down=belly?p.z:p.y;
 float broad=noise(v(p.x*.13f+7*seed,p.y*.21f,p.z*.057f));
 float mottle=noise(v(p.x*.71f,p.y*.83f+11*seed,p.z*.39f));
 float grain=mix(.5f,noise(p*v(4.3f,4.7f,2.6f)),close);
 float flow=noise(v(p.x*.61f+3.7f*seed,p.y*.47f,p.z*.037f));
 float drip=belly?.5f:mix(.5f,noise(v(across*2.3f,p.y*.24f+5*seed,(flank?p.x:p.z)*.7f)),middle);
 float streak=ease(.52f,.79f,belly?.72f*flow+.28f*mottle:.61f*drip+.27f*mottle+.12f*grain);
 Exposure e=exhausted(p);
 float soot=sat(e.soot*(.55f+.75f*flow)+.31f*ease(.58f,.83f,broad));
 float tone=sat(seed+.34f*(broad-.5f)+.27f*(mottle-.5f));
 base=mix(v(.053f,.071f,.086f),v(.403f,.379f,.332f),tone*tone*(.6f+.8f*tone));gloss=.255f;
 float rust=ease(.62f,.79f,.42f*mottle+.33f*grain+.31f*streak);
 float grimy=1;
 switch(m){
   case SOCKET:base=v(.034f,.042f,.049f)*(.7f+.6f*mottle);gloss=.12f;grimy=.4f;break;
   case VITREOUS:base=mix(v(.34f,.325f,.283f),v(.52f,.487f,.407f),tone);gloss=.31f;break;
   case COIL:base=mix(v(.257f,.137f,.071f),v(.447f,.266f,.132f),tone);gloss=.41f;rust*=.3f;break;
   case FERRIC:base=v(.303f,.093f,.047f);gloss=.17f;break;
   case RADIATOR:base=mix(v(.143f,.158f,.16f),tempered(seed),.71f*seed);gloss=.2f;break;
   case CARRIER_BOX:base=livery(seed)*(.8f+.4f*mottle);gloss=.19f;break;
   case CARRIER_STEEL:base=mix(v(.122f,.126f,.126f),v(.31f,.296f,.272f),tone);gloss=.36f;break;
   case CARRIER_RUBBER:base=v(.029f,.029f,.031f)*(.8f+.5f*mottle);gloss=.09f;rust=0;grimy=.5f;break;
   case CARRIER_CHROME:base=v(.52f,.52f,.501f);gloss=.67f;rust*=.35f;grimy=.35f;break;
   case CARRIER_PIPE:
     base=seed>.8f?v(.447f,.431f,.383f):seed>.6f?v(.169f,.247f,.231f):seed>.4f?v(.383f,.259f,.107f):
          seed>.22f?v(.214f,.231f,.241f):v(.337f,.121f,.067f);
     gloss=.27f;
     break;
   case CARRIER_HOT:base=tempered(sat(e.heat*(.77f+.41f*mottle)+.17f*(seed-.5f)))*(.7f+.6f*seed);gloss=.39f;rust*=.4f;grimy=.6f;break;
   case CARRIER_SAFETY:{
     base=v(.451f,.279f,.074f)*(.79f+.37f*mottle);gloss=.23f;
     if(seed>.78f&&seed<.85f){
       float band=fract(.55f*(across+down)),wide=ease(.5f,.12f,px);
       base=mix(base*.62f,mix(v(.035f,.037f,.039f),base,ease(.47f,.51f,band)*ease(1.f,.96f,band)),wide);
     }
     break;
   }
   case CARRIER_MARK:
     base=seed>.6f?v(.49f,.143f,.057f):v(.61f,.577f,.481f);
     base=base*(1-.62f*ease(.5f,.74f,.6f*mottle+.4f*grain));
     gloss=.12f;grimy=.7f;
     break;
   default:break;
 }
 if(m==PLATE||m==VITREOUS||m==CARRIER_BOX){
   float sheet=hash2(p.x*.31f+19*seed,p.z*.19f)-.5f;
   base=base*(1+.23f*sheet*middle);
   if(!belly){
     float row=p.y*1.21f+seed,column=across*2.9f;
     float head=ease(.31f,.17f,hypotf(fract(row)-.5f,(fract(column)-.5f)*.42f));
     base=base*(1+close*(.24f*head-.2f*ease(.4f,.47f,fabsf(fract(row+.36f)-.5f))));
   }
   float chip=ease(.66f,.74f,.63f*grain+.37f*mottle)*close;
   base=mix(base,v(.21f,.107f,.061f),.7f*chip);
 }
 float scorched=ease(.49f,.76f,.71f*noise(v(p.x*1.3f,p.y*1.6f+3*seed,p.z*.31f))+.29f*mottle);
 base=mix(base,v(.071f,.049f,.034f),.51f*scorched*grimy);
 base=mix(base,v(.164f,.071f,.033f),.62f*rust*middle);
 base=base*(1-grimy*(.29f*streak+.53f*soot));
 gloss*=1-grimy*(.41f*streak+.5f*soot);
 if(m!=CARRIER_CHROME&&m!=CARRIER_PIPE&&m!=COIL)gloss=fminf(gloss,satin);
 return rgb(0);
}

D void lampshine(V delta,V hue,float power,Cam hull,V origin,V n,V d,float gloss,float shutter,V& ambient,V& light){
 float r2=dot(delta,delta);
 V beam=unit(hull.r*delta.x+hull.u*delta.y+hull.f*delta.z);
 float incidence=sat(dot(n,beam)),shine=powf(sat(dot(unit(beam-d),n)),37.f);
 if(incidence<=0||r2<.24f)return;
 Face other;float dist;
 if(trace(origin,beam,other,dist,shutter)&&dist<sqrtf(r2)-.72f)return;
 ambient=ambient+hue*(power*incidence/(5+r2));
 light=light+hue*(1.71f*power*shine*gloss/(4+r2));
}
D void illuminate(V pos,V origin,V n,V d,float gloss,U seed,float shutter,V& ambient,V& light){
 Cam hull=poseAt(shutter);
 V p=aboard(hull,pos-hull.o),N=aboard(hull,n);
 float aft=ease(302,373,p.z);
 ambient=ambient*.71f+v(.126f,.176f,.225f)*(.41f+.57f*fabsf(N.x)+.31f*sat(-N.y)+.24f*sat(-N.z));
 ambient=ambient+v(.028f,.23f,.38f)*(aft*ease(420,381,p.z)*(.53f+.47f*sat(N.z)));
 V warm=v(1.52f,.783f,.316f);
 int side=p.x<0?-1:1;
 if(p.y<1&&fabsf(p.z)<323){
   int bay=int(roundf((p.z-5.1f*side)/34.f));
   if(bay>=-lampReach&&bay<=lampReach){
     V delta=keelLight(bay,side)-p+v((rnd(seed+220)-.5f)*2.22f,-.41f,(rnd(seed+221)-.5f)*.96f);
     ambient=ambient+warm*(.17f/(1+.013f*dot(delta,delta)));
     lampshine(delta,warm,81,hull,origin,n,d,gloss,shutter,ambient,light);
   }
 }
 if(p.y<5&&p.z<-318){
   V work=bowLamp(p.z>-348,side)-p+v((rnd(seed+331)-.5f)*2.9f,-.3f,(rnd(seed+332)-.5f)*.8f);
   lampshine(work,v(.97f,1.09f,1.13f),39,hull,origin,n,d,gloss,shutter,ambient,light);
   return;
 }
 if(fabsf(p.x)<9&&fabsf(p.z-gantryZ)<6.5f&&p.y<-6){
   V deck=gantryLamp(side)-p+v((rnd(seed+331)-.5f)*1.1f,0,(rnd(seed+332)-.5f)*.4f);
   lampshine(deck,v(1.41f,1.09f,.731f),23,hull,origin,n,d,gloss,shutter,ambient,light);
   return;
 }
 int well=int(roundf((p.z-wellZ(0))/98.f));
 if(well<0||well>=wellCount||p.y>2)return;
 V service=workLamp(well,side)-p+v((rnd(seed+331)-.5f)*1.5f,0,(rnd(seed+332)-.5f)*.4f);
 if(dot(service,service)<520)
   lampshine(service,well%2?v(.93f,1.13f,1.19f):v(1.41f,.98f,.561f),43,hull,origin,n,d,gloss,shutter,ambient,light);
 if(wellLit(well)){
   V hub=fanAxis(well,side)+v(0,1.1f,0)-p;
   float r2=dot(hub,hub);
   ambient=ambient+v(.13f,.42f,.67f)*(.71f*ease(330,30,r2)/(1+.034f*r2));
 }
}
}
