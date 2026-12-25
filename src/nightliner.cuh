#pragma once
#include "typeface.h"
#include "plume.cuh"

namespace nightliner {
D float blink(float period,float shift){return fract((P.time+shift)/period);}
struct Rooms{float glass;V light;};
D Rooms rooms(float along,float level,float row,float height,float pitch,float open,float reach){
 float slot=along/pitch,cell=floorf(slot),sharp=ease(.8f,.3f,2*reach/pitch);
 float glass=canyon::covered(level,0,height,reach)*canyon::covered(fract(slot)-.5f,-.5f*open,.5f*open,reach/pitch);
 float room=canyon::cell(cell,row*7+3,2*reach,pitch),suite=canyon::cell(floorf(slot/4+.3f*row),row*3+5,2*reach,4*pitch);
 float lit=mix(.7f,float(room+.5f*suite>.3f),sharp)*(.5f+.7f*suite);
 return {glass,mix(v(1.21f,.5f,.15f),v(1.2f,.77f,.38f),room)*(.03f+lit)};
}
ONCE V garden(float x,float s,float reach){
 constexpr float bay=13.7f;
 float slot=floorf(x/bay),u=(fract(x/bay)-.5f)*bay,key=hash2(slot,31),size=.72f+.72f*key;
 u-=2.4f*(hash2(slot,57)-.5f);
 float soft=1.2f*reach,crown=0,folk=0;
 ROLLED
 for(int k=0;k<3;k++){
   float a=u-(k-1)*1.25f*size,b=s+2.5f-(k==1?.75f:0)*size;
   crown=fmaxf(crown,ease(soft,-soft,hypotf(a,b)-1.35f*size));
   float w=u+(k<2?5.1f:-4.6f)-1.15f*k;
   folk=fmaxf(folk,canyon::covered(w,-.42f,.42f,reach)*canyon::covered(s,-6.2f,-4.35f+.3f*hash2(slot,k),reach));
 }
 return v(crown,fmaxf(folk,canyon::covered(u,-.24f,.24f,reach)*canyon::covered(s,-6.2f,-2.5f,reach)),key);
}
D V paint(V q,V n,V view,U mat,float seed,float reach,V& base,float& gloss){
 const V ivory=v(.415f,.318f,.208f),bronze=v(.4f,.235f,.097f),night=v(.03f,.041f,.055f),umber=v(.112f,.066f,.041f);
 float mirror=powf(sat(1+dot(view,n)),3);
 float s=q.y-sheer(q.x),both=2*reach;
 float grain=canyon::speckle(q*v(.05f,.16f,.1f),6,both),sheet=canyon::cell(floorf(q.x/12.4f+.5f*floorf(q.y/3.9f)),floorf(q.y/3.9f),both,3.9f)-.5f;
 float worn=(.9f+.16f*grain)*(1+.13f*sheet);
 gloss=.34f*(1+.9f*sheet);
 if(mat==PORT_TILE){
   V light=rgb(0);
   auto put=[&](V colour,float cover){base=mix(base,colour,cover);};
   base=ivory;
   float joint=(fract(q.x/24.8f+.5f)-.5f)*24.8f,sill=(fract(q.y/3.9f+.5f)-.5f)*3.9f;
   float shut=fmaxf(.6f*canyon::covered(joint,-.2f,.2f,reach),canyon::covered(sill,-.16f,.16f,reach)),lit=canyon::covered(sill,-.75f,-.16f,reach);
   base=base*(1-.26f*shut)*(1+.2f*lit);
   bool hull=seed<.2f,house=!hull&&seed<.4f;
   if(hull){
     float hall=canyon::covered(s,-6.2f,-.5f,reach)*canyon::covered(q.x,-118,122,reach);
     float mullion=canyon::groove(q.x,4.1f,.4f,both),bay=canyon::cell(floorf(q.x/20.5f),9,both,20.5f);
     float shade=ease(-6.2f,-1.4f,s),lamp=canyon::covered(s,-1.6f,-1.1f,reach);
     put(mix(night,bronze,mullion),hall);
     V park=garden(q.x,s,reach);
     V air=mix(v(1.22f,.53f,.16f)*((.1f+.62f*shade*shade)*(.55f+.9f*bay)+1.5f*lamp),v(.05f,.026f,.012f),.86f*park.y);
     light=mix(air,mix(v(.012f,.034f,.007f),v(.045f,.062f,.01f),park.z)*(.5f+1.7f*shade),park.x)*(hall*(1-mullion)*(1-mirror));
     gloss=mix(gloss,.62f,hall);
   }
   if(hull||house){
     int row=hull?int(s<-11.2f):int(fminf(decks-1,fmaxf(0,(s-firstDeck)/storey+.25f)));
     float foot=hull?-9.6f-3.f*row:firstDeck+storey*row,from=hull?-126+26.f*row:-90+10.f*row,to=hull?126-118.f*row:118-18.f*row;
     Rooms r=rooms(q.x+1.3f*row,s-foot,float(hull?row:row+5),hull?1.55f:pane,cabinPitch,hull?.52f:.64f,reach);
     float a=r.glass*canyon::covered(q.x,from,to,reach);
     if(house)put(bronze,canyon::covered(s,foot+2.2f,foot+2.5f,reach));
     put(umber*.45f,a);
     light=light*(1-a)+r.light*(a*(1-mirror));gloss=mix(gloss,.42f,a);
   }
   if(hull){
     for(float x:{-47.f,-32.f}){
       float a=fabsf(q.x-x),b=fabsf(q.y+10.6f);
       float edge=fmaxf(a-4.2f,b-3.2f);
       float frame=canyon::covered(edge,-.1f,.75f,reach),leaf=canyon::covered(edge,-30,-.1f,reach);
       put(bronze,frame);put(night*1.6f,leaf);
       light=light*(1-fmaxf(frame,leaf))+v(1.7f,.94f,.4f)*(leaf*canyon::covered(q.y,-8.2f,-7.7f,reach));
     }
   }else if(house){
     float visor=canyon::covered(q.y,15.4f,18.4f,reach)*canyon::covered(q.x,-130,-90,reach);
     put(night,visor);gloss=mix(gloss,.7f,visor);
     light=light*(1-visor)+v(.5f,.33f,.17f)*(visor*(1-mirror)*(1-canyon::groove(q.z,2.7f,.4f,both)));
   }else if(seed>.7f&&seed<.8f){
     put(v(.5f,.145f,.045f),canyon::covered(s,-9,1.75f,reach));
     put(umber*.5f,canyon::covered(s,2.15f,2.75f,reach)*canyon::groove(q.x,1.7f,1.15f,both));
   }else if(seed<.7f){
     put(umber,canyon::covered(q.y,20,60,reach));
     put(bronze,canyon::covered(q.y,18.6f,20,reach));
   }else{
     float aft=q.x-engine(1).x;
     put(umber,canyon::covered(aft,-13,20,reach));
     put(bronze,canyon::covered(aft,-14.4f,-13,reach));
     constexpr float cell=1.12f;
     constexpr script::Word name=script::spell(12,5,16,20,1,9);
     float hand=q.z<0?1.f:-1.f;
     float ink=script::inked(script::written(name,hand*(q.x-(hand>0?78.f:120.5f))/cell,(q.y+3.4f)/cell,{.46f,.86f}),reach/cell);
     put(umber,.92f*ink*float(fabsf(q.z)>20));
   }
   if(hull||seed>.8f){
     float low=q.y-belt(q.x),keel=canyon::covered(low,-60,0,reach),gilt=canyon::covered(low,0,.9f,reach);
     bool door=hull&&fminf(fabsf(q.x+47),fabsf(q.x+32))<5&&fabsf(q.y+10.6f)<4;
     if(!door)put(umber,keel);
     put(bronze,gilt);
     light=light*(1-(door?gilt:fmaxf(keel,gilt)));
     if(hull&&!door)light=light+v(2.9f,1.45f,.5f)*(keel*canyon::groove(q.x,12.3f,1.7f,both)*canyon::covered(fabsf(q.z),7.9f,9.5f,reach));
   }
   base=base*(worn*(1-.42f*ease(118,152,q.x)*(.4f+.6f*grain)));
   return light;
 }
 if(mat==PORT_BRONZE){base=mix(bronze*.6f,bronze*1.25f,seed)*worn;gloss=.46f;return rgb(0);}
 int side=fabsf(q.z)<10?0:q.z<0?-1:1;
 V hub=engine(side);
 float out=hypotf(q.y-hub.y,q.z-hub.z)/bore(side);
 if(mat==PORT_DARK){
   base=mix(night*.4f,night*2.2f,seed)*worn;gloss=.2f;
   float deep=ease(4,-5,q.x-hub.x);
   return v(.07f,.36f,.54f)*(q.x>136&&out<1?1.5f*deep*deep*deep*(seed<.5f?1:.12f):0);
 }
 if(mat==PORT_GLASS){
   float rib=fmaxf(canyon::groove(q.x,5.2f,.5f,both),canyon::groove(q.y,3.1f,.34f,both));
   base=mix(night*.6f,bronze,rib);gloss=.68f;
   return v(1.15f,.64f,.28f)*((1-rib)*(1-mirror)*(.12f+.1f*canyon::cell(floorf(q.x/5.2f),3,both,5.2f)));
 }
 base=night;gloss=.18f;
 if(mat==PORT_MOTOR){
   float ripple=1+.05f*sinf(P.time*31+q.x)+.04f*sinf(P.time*47);
   return throat(1.25f/bore(side)*(q.y-hub.y),1.25f/bore(side)*(q.z-hub.z))*(.5f*ripple);
 }
 if(seed<.2f)return v(5.1f,.37f,.09f);
 if(seed<.4f)return v(.29f,4.3f,1.61f);
 if(seed<.7f){
   float beat=blink(1.67f,.4f);
   return v(6.3f,.41f,.13f)*(.06f+ease(0,.09f,beat)*ease(.36f,.15f,beat));
 }
 float beat=blink(1.21f,0);
 return v(9.1f,9.4f,9.9f)*(.03f+float(beat<.08f||(beat>.17f&&beat<.25f)));
}
D V wake(V o,V d,float t,float shutter){
 port::Pose k=port::pose(0,P.time+shutter/48.f,P.terminal);
 V eye=k.local(o-k.frame.o)/k.scale,ray=k.local(d);
 float end=t/k.scale;
 V middle=eye-v(160,0,0),miss=middle-ray*dot(middle,ray);
 if(dot(miss,miss)>6400)return rgb(0);
 V glow=rgb(0);
 ROLLED
 for(int j=-1;j<2;j++)glow=glow+plume(eye-engine(j)-v(5,0,0),ray,end,j?1.f:1.24f);
 return glow*.5f;
}
}
