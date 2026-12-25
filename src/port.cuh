#pragma once
#include "port_motion.h"

namespace nightliner {
D V paint(V q,V n,V view,U mat,float seed,float reach,V& base,float& gloss);
}

D V portPaint(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 int id=int(f.seed);float seed=fract(f.seed);
 port::Pose k=port::pose(id,P.time+shutter/48.f,P.terminal);
 V q=k.local(x-k.frame.o)/k.scale;
 V normal=k.local(n),view=k.local(d);
 if(id==0)return nightliner::paint(q,normal,view,f.mat,seed,.5f*px/k.scale,base,gloss);
 float keep=ease(4.5f,.69f,px/k.scale);
 float a=fabsf(normal.x)>.74f?q.z:q.x;
 float b=fabsf(normal.y)>.62f?q.z:q.y;
 float u=.077f*a+.25f*hash2(b*.15f,seed*33);
 float w=b*.15f;
 float plate=hash2(u,w);
 float bevel=fmaxf(line(u+.5f,.045f),line(w+.5f,.079f));
 float seam=fmaxf(line(u+.496f,.017f),line(w+.485f,.04f));
 float grain=noise(q*v(.142f,.81f,.591f));
 float edge=ease(.237f,.941f,grain);
 float charred=ease(28,108,q.x)*ease(.31f,.8f,noise(q*v(.033f,.311f,.217f)));
 float service=hash2(u*4,w+77);
 float chip=keep*line(u*4,.14f)*line(w+.38f,.152f)*ease(.24f,.72f,service);
 float finish=(.691f+.359f*plate+.172f*seed-.39f*charred)
                *(1+keep*(.182f*bevel-.631f*seam+.086f*(grain-.5f))-.41f*chip);
 V light=rgb(0);
 V ivory=v(.658f,.569f,.421f),graphite=v(.079f,.054f,.041f);
 V paint=rnd(id+171)<.5f?v(.4f,.235f,.097f):v(.357f,.113f,.054f);
 base=mix(graphite,ivory,seed*seed);gloss=.23f;
 if(f.mat==PORT_TILE){
   base=mix(graphite,ivory,sat(.92f*seed+.17f*plate));
   float shadow=ease(0,-11,q.y);
   base=base*mix(rgb(1),v(.39f,.48f,.533f),shadow);
   gloss=.27f+.093f*edge;
 }else if(f.mat==PORT_DARK){
   base=mix(v(.01f,.018f,.023f),v(.092f,.117f,.124f),seed);gloss=.138f;
 }else if(f.mat==PORT_WINE){
   base=mix(paint,ivory,ease(.68f,.837f,grain)*keep*.39f);gloss=.369f;
 }else if(f.mat==PORT_BRONZE){
   base=mix(v(.173f,.078f,.044f),v(.46f,.283f,.134f),seed);gloss=.388f;
 }else if(f.mat==PORT_GLASS){
   base=v(.009f,.028f,.037f);
   float mirror=powf(sat(1+dot(view,normal)),2);
   light=v(.019f,.039f,.059f)*(.38f+mirror*.718f);gloss=.637f;
 }else if(f.mat==PORT_WINDOW){
   base=graphite;gloss=.29f;
   float interior=.11f+.82f*seed;
   if(seed<.19f)interior*=.41f;
   light=mix(v(1.74f,.551f,.156f),v(3.43f,1.881f,.631f),seed)*
          (interior*(1-.28f*line(a/4.27f,.164f)*keep));
 }else if(f.mat==PORT_MOTOR){
   base=graphite;gloss=.18f;
   float aft=ease(-.16f,-.79f,view.x);
   float variation=1+.032f*sinf(id*2.7f+P.time*4.3f)+.18f*(grain-.5f);
   light=v(.249f,1.351f,1.694f)*((.41f+1.52f*aft)*variation);
 }else{
   float on=ease(.023f,.001f,fabsf(fract(P.time*.876f+.61f*rnd(id))-.53f));
   base=graphite;
   light=(q.z<0?v(1.63f,.126f,.019f):v(.159f,1.32f,.712f))*(.71f+.93f*on);
   gloss=.18f;
 }
 base=base*finish;
 return light;
}
