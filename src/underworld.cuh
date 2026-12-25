#pragma once
#include "freight_track.h"
#include "typeface.h"

namespace underworld {
ONCE V signal(V p,V n,float px,float seconds,V& base,float& gloss){
 bool counter=p.z>last-1.f;
 base=v(.009f,.021f,.027f);
 gloss=.27f;
 if(counter?n.z>-.92f:n.x<.92f)return rgb(0);
 float w=counter?1.67f:1.352f;
 float x=counter?p.x-ticketLight().x:p.z-gateZ;
 float y=p.y-(counter?ticketLight().y+.62f:deck+3.193f);
 if(fabsf(y)>.233f||fabsf(x)>w)return rgb(0);
 float u=x+w-.263f;
 float shift=ease(gateStart-.18f,gateStart+.023f,seconds)*(1-ease(90.41f,91.46f,seconds));
 float shield=fmaxf(fabsf(u)-.148f,fmaxf(y-.137f,-y+.721f*fabsf(u)-.184f));
 float seal=ease(.021f,.009f,fabsf(shield));
 seal=fmaxf(seal,float(fabsf(u)<.021f&&fabsf(y)<.088f));
 constexpr script::Word gap=script::blank;
 constexpr float unitTitle=.0279f,unitLegend=.0131f;
 float from=x+w-.561f;
 float words=script::inked(script::written(counter?script::spell(16,5,12,9,2,gap,22,7)|script::spell(18,13)<<40:script::spell(3,14,8,20,gap,11,6,23),
                                           from/unitTitle,(y+.063f)/unitTitle+1,{.31f,.57f})*unitTitle,px);
 float route=(x+w-1.446f)*9.4f;
 float legend=script::inked(script::written(counter?script::spell(4,17,9,1,20):script::spell(19,2,10,15,8),from/unitLegend,(y+.193f)/unitLegend+1,{.33f,.55f})*unitLegend,px);
 if(route>=0&&route<6){
   float node=hypotf(fract(route)-.5f,(y+.157f)*9.4f);
   float path=ease(.01f,.003f,fabsf(y+.157f));
   legend=fmaxf(ease(.23f,.17f,node),.44f*path);
 }
 float k=x-w+.29f;
 float arrow=fabsf(y)<.132f&&fabsf(.08f-k-fabsf(y))<.027f;
 float bar=fabsf(y)<.02f&&k<.093f&&k>-.127f;
 float open=counter?1.f:shift;
 V active=mix(sodium(),v(.193f,.89f,.74f),open);
 V lamps=active*(seal*1.73f+fmaxf(bar,arrow)*(.53f+.94f*open))+v(.93f,.71f,.41f)*(words+.63f*legend);
 return mix(rgb(.047f),lamps,ease(.093f,.01f,px));
}
D V glazing(V p,V n,V d,float tint,float px,float t,V& base,float& gloss){
 float f=sat(-dot(n,d));
 V hue=glassLight(tint);
 base=hue*.14f;
 gloss=.284f;
 if(tint==cabinLens){
   float u=p.x-gateX+1.71f;
   float y=p.y-deck-1.467f;
   float glow=ease(.372f,.216f,fabsf(y))*ease(.837f,.557f,fabsf(u));
   float slats=line(u*24.7f,.13f)*ease(.029f,.005f,px);
   float soil=noise(p*v(7.5f,1.3f,3.8f));
   return cabinHue()*(.161f+.379f*glow)*(.66f+.48f*soil-.34f*slats);
 }
 if(tint<.1f){
   bool counter=tint>.064f;
   bool moving=tint<.044f;
   float w=counter?p.x-ticketLight().x:p.z-gateZ;
   float h=p.y-deck;
   float u=w+(counter?d.x:d.z)*1.13f/fmaxf(.164f,f);
   float y=h+d.y*.61f/fmaxf(.164f,f);
   float rear=noise(v(1.81f*u,1.71f*y,2.1f));
   float shadow=ease(.4f,.12f,fabsf(fract(u*.886f+.143f)-.5f))*ease(2.245f,1.617f,y+.39f*(rear-.5f));
   float bounce=.274f+.726f*ease(.24f,2.23f,h);
   float film=noise(p*v(5.5f,1.136f,6.17f));
   if(moving)w-=copysignf(gateTravel*gateOpen(t),w);
   float rib=ease(.037f,.006f,px)*line(w*17.4f,.091f);
   float fall=(1-.528f*shadow-.35f*rib)*(.74f+.453f*film);
   if(counter){
     float occlusion=ease(.393f,.146f,fabsf(u-.148f))*ease(.406f,.213f,fabsf(y-1.727f));
     occlusion=fmaxf(occlusion,ease(.662f,.365f,fabsf(u-.156f))*ease(1.619f,1.317f,y));
     float sill=ease(1.382f,1.204f,y);
     float desk=ease(.142f,.072f,fabsf(y-1.822f))*ease(1.128f,1.489f,fabsf(u));
     float fringe=ease(2.06f,2.36f,h);
     fall*=1-.716f*fmaxf(occlusion,fmaxf(.79f*sill,.59f*desk))-.26f*fringe;
   }
   hue=counter?v(.869f,.697f,.484f):mix(v(.328f,.641f,.766f),v(.902f,.883f,.736f),sat(.21f+rear*.714f));
   return hue*(fall*bounce*(moving?.294f:counter?.339f:.232f)*(.61f+.39f*f));
 }
 float voltage=tint>.55f&&tint<.7f?.664f:tint<.205f?2.176f:1.487f;
 if(tint==.341f)voltage=.84f;
 if(tint==runnerLamp)voltage=3.63f;
 if(tint==runnerTail)voltage=5.81f;
 if(tint==warehouseLens)voltage=.184f;
 if(tint==tillerLens){
   hue=tillerHue();
   voltage=1.351f;
 }
 if(tint==passLens){
   hue=passHue();
   voltage=1.114f;
 }
 if(tint==inspectionLens){
   hue=inspectionHue();
   voltage=1.121f;
 }
 if(tint==clearanceLamp)voltage=3.12f;
 if(tint==approachLens)voltage=6.21f;
 if(tint==warningGlass){
   float beam=.5f+.5f*cosf((t-pass)*6.81f+1.24f);
   hue=v(1.13f,.181f,.031f);
   voltage=2.21f+6.49f*beam*beam*beam;
 }
 if(tint==.369f)voltage=.72f;
 if(tint==.61f)hue=mix(sodium(),hue,ease(gateStart-.214f,gateStart+.051f,t)*(1-ease(90.35f,91.43f,t)));
 return hue*(voltage*(.696f+.304f*f));
}
D V uniform(V p,V n,V d,Face f,float px,float t,V& base,float& gloss){
 float face=sat(-dot(d,n)),rim=powf(1-face,3);
 bool member=f.seed==patrolFinish(0)||f.seed==patrolFinish(1);
 if(member){
   p=p-patrolMark(f.seed==patrolFinish(1));
   p.z+=walkSpeed*(patrolTime(t)-walkEpoch);
 }
 float worn=ease(.076f,.01f,px)*(noise(p*v(6.6f,3.8f,6.6f))-.5f);
 float variation=.96f+.271f*worn+.124f*f.seed;
 base=v(.023f,.047f,.06f)*variation;
 gloss=.09f;
 if(f.mat==PATROL_COAT){
   V wool=mix(v(.031f,.048f,.079f),v(.044f,.054f,.074f),f.seed);
   base=wool*(variation+.37f*rim);
   gloss=.052f+.093f*rim;
 }else if(f.mat==PATROL_RUBBER){
   base=v(.017f,.023f,.029f)*variation;
   gloss=.111f+.045f*rim;
 }else if(f.mat==PATROL_SHELL){
   base=v(.053f,.079f,.111f)*(variation+.37f*rim);
   gloss=.197f+.064f*worn;
 }else if(f.mat==PATROL_COBALT){
   base=v(.039f,.128f,.243f)*(variation+.214f*worn);
   gloss=.18f;
 }else if(f.mat==PATROL_ALLOY){
   base=v(.271f,.285f,.273f)*(variation+.326f*worn);
   gloss=.423f;
 }else if(f.mat==PATROL_TAPE){
   base=(member?v(.302f,.354f,.367f):v(.581f,.576f,.474f))*variation;
   gloss=.162f;
 }else if(f.mat==PATROL_VISOR){
   base=v(.009f,.021f,.032f)*(.63f+.85f*rim);
   gloss=.819f;
 }else if(f.mat==PATROL_LENS){
   gloss=.33f;
   return mix(v(.131f,.56f,.661f),sodium(),ease(gateStart-.46f,gateStart-.173f,t)*(1-ease(gateStart+.066f,gateStart+.517f,t)));
 }
 return rgb(0);
}
D bool onBarrow(V p,V& n,float t,V& local){
 if(p.y<2||p.y>10||p.x<-20||p.x>0||p.z<-87||p.z>-16)return false;
 BarrowPose ride=barrowAt(t);
 local=ride.local(p);
 if(fabsf(local.x)>.75f||local.y<-.51f||local.y>1.96f||local.z<-1.36f||local.z>1.48f)return false;
 n=ride.inverse(n);
 return true;
}
D V runningLight(V pos,V origin,V n,V d,float gloss,U seed,float shutter){
 float t=P.time+shutter/48.f;
 BarrowPose ride=barrowAt(t);
 V delta=pos-ride.base;
 float range=dot(delta,delta);
 if(range>36)return rgb(0);
 bool rear=dot(delta,ride.axis)<0;
 float side=rnd(seed+727)<.5f?-1.f:1.f;
 V point=ride.point(v(side*.429f,-.097f,rear?-1.343f:1.474f));
 V glow=glassLight(rear?runnerTail:runnerLamp);
 V lamps=practical(origin,n,d,point,glow,.077f,rear?.47f:1.65f,gloss,shutter)*ease(36,9,range);
 if(range<6.25f){
   V dial=ride.point(tillerLight()+v((rnd(seed+728)-.5f)*.139f,.023f,-.026f));
   float r=len(dial-pos);
   float fall=ease(.439f,.557f,r)*ease(1.195f,.721f,r);
   if(fall>0)lamps=lamps+practical(origin,n,d,dial,tillerHue(),.079f,2.911f,gloss,shutter)*fall;
 }
 return lamps;
}
D V finish(V p,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 float t=P.time+shutter/48.f;
 if(onPatrol(f.mat))return uniform(p,n,d,f,px,t,base,gloss);
 if(f.mat==FREIGHT_NUMBER)return signal(p,n,px,t,base,gloss);
 if(f.mat==FREIGHT_LIGHT)return glazing(p,n,d,f.seed,px,t,base,gloss);
 V local;
 bool cart=onBarrow(p,n,t,local);
 if(cart)p=local;
 V q=p-freightCar(t);
 if(fabsf(q.x)<4.28f&&fabsf(q.z)<4.21f&&fabsf(q.y)<5.71f)p=q;
 if((f.seed==.65f||f.seed==.212f)&&fabsf(p.x-gateX)<.3f&&fabsf(p.z-gateZ)<3.26f)
   p.z-=copysignf(gateTravel*gateOpen(t),p.z-gateZ);
 float up=fabsf(n.y);
 float u=fabsf(n.x)>.7f?p.z:p.x,w=up>.7f?p.z:p.y;
 float close=ease(.46f,.022f,px);
 float dust=noise(p*v(.617f,.351f,.734f));
 float leak=noise(p*v(2.21f,.242f,2.433f));
 float flecks=mix(.5f,noise(p*12.47f),close);
 float tide=ease(.535f,.852f,.433f*dust+.401f*leak+.327f*flecks);
 float paint=.651f+.167f*f.seed+.377f*dust+.294f*(flecks-.5f);
 float loss=ease(.43f,.862f,leak*.52f+flecks*.67f);
 base=mix(v(.049f,.077f,.086f),v(.143f,.196f,.184f),f.seed);
 gloss=.137f+.136f*loss;
 if(f.mat==FREIGHT_WALL){
   float row=w*.327f,strip=u*.466f+.163f*floorf(row);
   float panel=hash2(strip,row);
   float seam=fmaxf(line(row,.022f),line(strip,.018f));
   float holes=line(strip*2+.136f,.031f)*line(row+.043f,.019f);
   base=mix(v(.084f,.113f,.124f),v(.317f,.297f,.228f),.133f+.38f*f.seed+.29f*panel);
   paint*=1-(.46f*seam+.541f*holes)*ease(.31f,.021f,px);
   gloss=.068f+.092f*leak;
 }else if(f.mat==FREIGHT_JOIST){
   base=mix(v(.033f,.054f,.069f),v(.134f,.119f,.093f),f.seed);
   gloss=.112f+.085f*leak;
 }else if(f.mat==FREIGHT_FLOOR){
   float a=fract((p.x-back)*4/(lip-back)),b=fract(p.z*.5f);
   float rim=fmaxf(line(a,.018f),line(b,.018f));
   float studs=line((u-w)*9,.063f)*line((u+w)*4.5f,.296f);
   float grip=studs*ease(.043f,.006f,px);
   float track=ease(.18f,.59f,noise(p*v(6.73f,.11f,.86f)));
   base=mix(v(.074f,.089f,.092f),v(.19f,.186f,.156f),.38f*track+.42f*f.seed);
   paint*=1+.34f*grip-.42f*rim*close;
   gloss=.082f+.053f*track+.047f*grip;
 }else if(cart&&f.mat==FREIGHT_GATE){
   float chip=ease(.55f,.81f,.33f*dust+.643f*flecks+.294f*leak);
   if(p.y>.019f){
     V finish=f.seed<.43f?v(.346f,.218f,.116f):v(.173f,.288f,.303f);
     float patch=ease(.038f,.006f,px)*line((p.y+.007f)/.326f,.085f);
     base=mix(finish,v(.139f,.117f,.065f),chip*.65f)*(1-.31f*patch);
   }else{
     base=mix(v(.367f,.074f,.032f),v(.142f,.154f,.127f),chip*.809f);
   }
   gloss=.21f-.083f*chip;
 }else if(f.mat==FREIGHT_YELLOW){
   float chip=ease(.573f,.74f,.411f*dust+.538f*flecks+.302f*leak);
   base=mix(v(.53f,.287f,.061f),v(.098f,.109f,.106f),chip*.829f);
   gloss=.118f+.097f*chip;
 }
 base=mix(base,v(.123f,.054f,.026f),tide*.517f)*(paint*(1-.277f*loss));
 gloss*=1-.37f*tide;
 return rgb(0);
}
D void concoursePortrait(V pos,V origin,V n,V d,Face f,U seed,float shutter,V& base,V& ambient,V& light){
 bool skin=f.mat==COMPLEXION||f.mat==LIP||f.mat==SKIN;
 bool eye=f.mat==SCLERA||f.mat==IRIS;
 if(!skin&&!eye&&f.mat!=TRESS)return;
 float reach=ease(4.53f,6.42f,pos.y)*ease(11.9f,9.81f,pos.y)*ease(-111.f,-97.f,pos.z)*ease(-66.f,-78.f,pos.z);
 if(reach<=0)return;
 V source=passLight();
 V broad=unit(source-pos);
 V reflect=unit(v(.56f,.38f,-.79f));
 V l=unit(reflect+v(rnd(seed+622)-.5f,rnd(seed+623)-.5f,rnd(seed+624)-.5f)*.97f);
 float influence=ease(18,9,len(pos-source));
 float diffuse=sat((dot(n,l)+.35f)/1.35f);
 Face blocker;
 float dist;
 float clear=reach;
 if(trace(origin,l,blocker,dist,shutter,false,.001f))
   clear-=reach*.83f*ease(.62f,.017f,dist);
 V sky=v(.583f,.711f,.894f);
 float sheen=powf(sat(dot(n,unit(reflect-d))),33);
 float facing=sat(-dot(n,d));
 float grazing=powf(1-facing,3);
 float wrap=sat(dot(n,broad)*.68f+.32f);
 if(skin){
   float bright=dot(base,v(.27f,.58f,.15f));
   base=mix(base,rgb(bright),.193f*reach);
   V subsurface=v(.227f,.113f,.072f)*((.168f+.195f*grazing)*(.63f*reach+.37f*clear));
   ambient=ambient+sky*(.414f*diffuse*clear+.087f*wrap*influence*reach)+subsurface;
   light=light+sky*(.067f*sheen*clear);
 }else if(eye){
   float glint=powf(sat(dot(n,unit(broad-d))),62);
   light=light+sky*((.68f*sheen+.56f*glint*influence)*clear);
   ambient=ambient+sky*(.319f*clear*diffuse);
 }else{
   light=light+sky*(.113f*diffuse*clear*grazing);
 }
}
D V platformLight(V pos,V origin,V n,V d,float gloss,U seed,float shutter){
 V light=rgb(0);
 float overlap=ease(first-6,first+1,pos.z)*ease(last+6,last-1,pos.z)*ease(-2,-11,pos.x)
               *ease(-26,-19,pos.x)*ease(1,6,pos.y)*ease(16,10,pos.y);
 if(overlap<=0)return light;
 float step=(pos.z-passageLight(0).z)/(passageLight(1).z-passageLight(0).z);
 int k=int(fminf(4,fmaxf(0,floorf(step+rnd(seed+636)))));
 V lamp=passageLight(k)+v((rnd(seed+637)-.5f)*.24f,-.076f,(rnd(seed+638)-.5f)*2.21f);
 V bulb=k%3==0?sodium():lanternWhite();
 light=light+practical(origin,n,d,lamp,bulb,.16f,14.61f,gloss,shutter);
 float duty=ease(10.3f,4.17f,fabsf(pos.z-gateZ));
 if(duty>0){
   int s=rnd(seed+639)>.5f?1:-1;
   V source=archLight(s)+v(.208f,(rnd(seed+640)-.5f)*1.664f,0);
   V glow=practical(origin,n,d,source,lanternWhite(),.147f,17.872f,gloss,shutter);
   V booth=ticketLight()+v((rnd(seed+641)-.5f)*3.27f,-.539f+(rnd(seed+642)-.5f)*1.16f,-.252f);
   glow=glow+practical(origin,n,d,booth,v(.967f,.704f,.451f),.18f,9.71f,gloss,shutter);
   V key=inspectionLight()+v((rnd(seed+643)-.5f)*.317f,-.112f,(rnd(seed+644)-.5f)*1.756f);
   float pool=ease(-2.01f,.067f,pos.z-key.z)*ease(6.43f,3.129f,pos.z-key.z);
   glow=glow+practical(origin,n,d,key,inspectionHue(),.167f,16.78f,gloss,shutter)*pool;
   V door=cabinLight()+v((rnd(seed+650)-.5f)*.96f,0,(rnd(seed+645)-.5f)*2.09f);
   glow=glow+practical(origin,n,d,door,cabinHue(),.163f,21.37f,gloss,shutter);
   V fill=passLight()+v(-.063f,(rnd(seed+646)-.5f)*.137f,(rnd(seed+647)-.5f)*1.69f);
   glow=glow+practical(origin,n,d,fill,passHue(),.121f,19.28f,gloss,shutter);
   light=light+glow*duty;
 }
 return light*overlap;
}
D V workLight(V pos,V origin,V n,V d,float gloss,U seed,float shutter){
 float zone=corridor(pos);
 if(zone<=0)return rgb(0);
 float t=P.time+shutter/48.f;
 V delta=pos-freightCar(t);
 V glow=rgb(0);
 if(fabsf(delta.y)<25){
   V point=freightCar(t)+v(-4.023f,3.126f,5.977f*(rnd(seed+735)-.5f));
   glow=glow+practical(origin,n,d,point,sodium(),.29f,29.3f,gloss,shutter)*ease(25,12,fabsf(delta.y));
 }
 float gap=fabsf(pos.z-guideLight(pos.y).z);
 if(gap<26){
   float h=fmaxf(shaftLow,fminf(shaftHigh,pos.y+17*(rnd(seed+737)-.5f)));
   V spot=guideLight(h)+v(-.102f,0,0);
   glow=glow+practical(origin,n,d,spot,sodium(),.31f,24.416f,gloss,shutter)*ease(26,12,gap);
 }
 return glow*zone;
}
}
