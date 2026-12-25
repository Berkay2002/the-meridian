#pragma once
#include "cavern_layout.h"
#include "skytower.cuh"

namespace cavern {
ONCE float cover(float x,float half,float width){return skytower::cover(x,half,width);}
ONCE float opening(float x,float wide,float wa,float y,float high,float wb){return skytower::cover(x,wide,wa)*skytower::cover(y,high,wb);}
ONCE float dice(float x,float y){return hash2(x,y);}
struct Cladding{V base,normal;float gloss,wet,seam;};
ONCE float trickle(float across,float up,float wide,float drop,float salt,float px){
 float a=across/wide,run=up/drop,key=dice(a+salt,run),fallen=1-fract(run),aside=2*fract(a)-1;
 float drawn=float(key>.58f)*ease(.16f+.84f*fract(key*37),.05f,fallen)*(1-aside*aside);
 return mix(.12f,drawn,ease(.95f*wide,.3f*wide,px));
}
static __noinline__ __device__ Cladding clad(V x,V n,V across,int kind,float tone,float u,float w,float px){
 constexpr float strap=.21f,rivets=.34f;
 Cladding s{rgb(.0065f),n,.1f,0,0};
 if(kind==HOLLOW)return s;
 bool flat=fabsf(n.y)>.62f,roof=n.y>.62f,steel=kind==STEEL;
 float broad=noise(x*.013f+rgb(7)),patch=noise(x*.067f+rgb(23)),run=noise(flat?x*.047f:v(u*.19f,w*.0135f,19*tone));
 float drip=mix(.5f,noise(flat?x*.71f:v(u*.89f,w*.051f,7)),ease(1.5f,.3f,px)),grit=mix(.5f,noise(x*1.93f),ease(.55f,.1f,px));
 if(kind==ROCK){
   float bedding=noise(v(x.x*.021f,x.y*.34f+2*patch,x.z*.021f));
   s.base=v(.94f,1.04f,1.03f)*((.02f+.055f*(.4f*tone+.8f*ease(.3f,.7f,bedding)+.3f*grit))*(.55f+.9f*drip));
   s.wet=.5f*ease(.45f,.7f,run);
   return s;
 }
 float pa=steel?4.7f:7.9f,pb=steel?3.1f:3.4f;
 if(roof){pa*=1.3f;pb*=.75f;}
 float ka=1/pa,kb=1/pb,b=w*kb,a=u*ka+5*tone+.5f*float(int(floorf(b))&1),fa=fract(a),fb=fract(b);
 float plate=mix(.5f,dice(a,b),ease(4.2f,1.4f,px)),own=mix(.5f,dice(a/3,b/4+31),ease(16,6,px));
 float ax=fabsf(fa-floorf(fa+.5f))*pa,by=(fb-floorf(fb+.5f))*pb,sharp=1/px;
 auto band=[&](float off,float half){return sat((half-fabsf(off))*sharp+.5f)*fminf(1,3*half*sharp);};
 float upright=band(ax,strap),cut=fmaxf(band(ax,.05f),band(by,.055f)),shelf=band(by+.19f,.13f),shade=band(by-.24f,.2f);
 float soot=ease(.41f,.66f,.55f*broad+.45f*run);
 float pale=flat?0:trickle(u+1.3f*drip,w,.83f,4*pb,3*tone,px),weep=flat?ease(.52f,.66f,run):trickle(u+4*drip,w,2.7f,9*pb,41+tone,px);
 float grey=(steel?.017f:.029f)+(steel?.073f:.122f)*(.45f*tone+.25f*own+.3f*mix(patch,plate,steel?1.f:.4f));
 grey*=own>.87f?1.8f:own<.2f?.45f:1.f;
 float lit=1+.8f*shelf-.42f*shade+.3f*upright*float(steel);
 if(steel&&px<.12f){
   ax-=.12f;by+=.19f;
   float ay=(fract(w/rivets)-.5f)*rivets,bx=(fract(u/rivets)-.5f)*rivets;
   float r=fminf(ax*ax+ay*ay,bx*bx+by*by);
   lit+=ease(.12f,.035f,px)*(1.1f*ease(.0032f,.001f,r)-.4f*ease(.01f,.0032f,r));
 }
 if(!steel)lit*=1-.55f*ease(.655f,.68f,.6f*patch+.4f*noise(x*.41f+rgb(31)));
 float eaten=ease(.5f,.63f,.6f*drip+.4f*patch)*(steel?1.f:.35f)*fmaxf(ease(.5f,.95f,fb),.8f*upright)*ease(1.1f,.35f,px);
 grey*=lit*(1-.62f*cut)*(.68f+.64f*grit)*(1-.62f*soot)*(1-.45f*weep);
 grey=mix(grey,steel?.1f:.17f,.55f*pale*ease(.44f,.6f,patch)*(1-.5f*soot));
 if(roof&&x.y<-300)grey*=.55f;
 s.base=mix(v(.95f,1.035f,1.035f)*grey,v(.05f,.0205f,.0135f)*(.5f+grit),.7f*eaten);
 float bulge=ease(2.4f,.7f,px)*(steel?.09f:.03f);
 s.normal=unit(n+across*(bulge*(plate+fa-1))+(flat?v(0,0,1):v(0,1,0))*(bulge*(fract(17*plate)+fb-1)));
 s.wet=sat(.16f+1.1f*weep+.5f*ease(.5f,.7f,run)-.5f*eaten)*(1-.7f*cut)*(.35f+1.1f*plate)*(steel?1.f:.6f);
 s.seam=cut;
 s.gloss=(steel?.27f:.14f)*(1-.7f*eaten);
 V sky=skylight()-x;
 float reach=len(sky),square=dot(n,sky)/reach,turned=dot(s.normal,sky)/reach;
 s.base=s.base*fminf(1.9f,fmaxf(.4f,1+(turned-square)/(.12f+fabsf(square))));
 return s;
}
static __noinline__ __device__ V chamber(float a,float b,float wide,float high,float dx,float dy,float into,float key,float px){
 constexpr float deep=3.7f;
 float room=high+.9f,half=.5f*wide+.5f+1.4f*fract(key*61);
 V o=v((a-.5f)*wide,.45f+b*high,0),d=v(dx,dy,into);
 float side=(half-copysignf(o.x,d.x*o.x))/fmaxf(1e-4f,fabsf(d.x)),level=(d.y>0?room-o.y:o.y)/fmaxf(1e-4f,fabsf(d.y)),back=deep/into;
 float t=fminf(back,fminf(side,level));
 V h=o+d*t,lamp=v(half*(1.1f*fract(key*17)-.55f),room-.42f-.5f*fract(key*23),.9f+1.7f*fract(key*29)),q=h-lamp;
 float light=.62f/(.22f+dot(q,q))*(.6f+.5f*dice(h.x*1.7f+key*51,(t==back?h.y:h.z)*1.3f));
 if(t==level)light*=d.y<0?.34f:.7f;
 if(t==back&&fabsf(h.x-half*(2*fract(key*83)-1))<.45f&&h.y<2.05f)light*=.12f;
 float plane=(1.9f+.9f*fract(key*43))/into;
 V e=o+d*plane;
 bool stacked=plane<t&&e.y<1.75f*dice(e.x*1.35f,key*117+3)-.1f;
 if(stacked)light*=.16f;
 V nearer=o+d*(1.25f/into);
 float body=(nearer.x-half*(fract(key*71)-.5f))*3.3f,head=nearer.y-1.56f;
 if(fract(key*97)<.24f&&1.25f/into<t&&(nearer.y<1.42f?body*body<.7f:body*body*.09f+head*head<.0135f))light*=.05f;
 V miss=o+d*(sat(dot(lamp-o,d)/dot(d,d)/t)*t)-lamp;
 float bulb=stacked?0.f:expf(-dot(miss,miss)*210),fold=.12f+.3f*fabsf(fract(a*wide*2.7f)-.5f);
 return rgb(mix(.6f*light+1.6f*bulb,fold,.9f*float(a>1.4f-.75f*fract(key*13))));
}
static __noinline__ __device__ V hearth(float a,float b,float wide,float high,float dx,float dy,float into,float key,float px,float film){
 constexpr float deep=5.5f;
 float y=b+.5f*high,floorT=dy<-1e-4f?-y/dy:1e9f,sideT=(.6f*wide-copysignf(a,dx*a))/fmaxf(1e-4f,fabsf(dx)),backT=deep/into;
 float t=fmaxf(0,fminf(backT,fminf(sideT,floorT))),hx=a+dx*t,hy=fmaxf(0,y+dy*t),hz=into*t;
 bool coals=t==floorT;
 float tongue=noise(coals?v(hx*1.7f+31*key,.12f*film,hz*1.7f):v(hx*.8f+17*key,hy*.42f-1.3f*film,hz*.6f));
 float heat=coals?.1f+1.5f*ease(.4f,.62f,tongue):.9f*expf(-hy*.42f/(.35f+1.3f*tongue))+.035f;
 if(!coals)heat*=mix(.8f,.55f+.55f*float(fract(hy*2.2f)>.14f),ease(.2f,.07f,px));
 heat*=1-.72f*mix(.24f,float(fabsf(fract(a/.92f)-.5f)<.12f),ease(.5f,.2f,px));
 if(key<.42f&&y<high*(.42f+.3f*fract(key*7)))heat*=.18f;
 return mix(v(.8f,.03f,.006f),v(1.f,.21f,.03f),ease(.25f,1.15f,heat))*heat;
}
}
