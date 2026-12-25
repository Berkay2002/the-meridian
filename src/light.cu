#include "exposure.cuh"
__device__ float4 rgba(V c){return make_float4(c.x,c.y,c.z,1);}

#include "orbit.cuh"
#include "airlight.h"
#include "survey.cuh"
#include "metropolis.cuh"
#include "market.cuh"
#include "market_walls.cuh"
#include "port.cuh"
#include "crown.cuh"
#include "guildhall.cuh"
#include "outskirts.cuh"
#include "canyon.cuh"
#include "lift_track.h"
#include "coachwork.cuh"
#include "nightliner.cuh"
#include "packet.cuh"
#include "anchorage.cuh"
#include "interurban.cuh"
D V glow(U m){
 if(ferrySurface(m))return ferryLight(m);
 switch(m){
  case VAN_IRIS:return v(.21f,.54f,.628f);
  case VAN_CORE:return v(1.7f,2.1f,2.26f);
  case VAN_TAIL:return v(1.76f,.164f,.042f);
  case VAN_LIGHT:return v(2.4f,1.56f,.743f);
  case WARM:return v(6.7f,3.54f,1.34f);
  case ICE:return v(.21f,3.44f,6.51f);
  case RED:return v(8,.33f,.081f);
  case NEON:return v(4.29f,.19f,3.58f);
  case BEACON:return v(10,.25f,.04f)*(.18f+.82f*ease(.8f,1,sinf(P.time*4.8f)));
  case ENGINE:return v(2.1f,6.8f,9.7f);
  case DRIVE:return v(.31f,1.14f,1.87f);
  case TAIL:return v(2.45f,.104f,.019f);
  case KEEL_LAMP:return v(6.41f,3.41f,1.22f);
  case KEEL_ARC:return v(.33f,2.1f,3.78f);
  case CARRIER_BULB:return v(4.6f,3.31f,1.93f);
  default:return packetLamp(m);
 }
}
#include "paving.h"
#include "textiles.cuh"
#include "portrait.cuh"
#include "wayfinding.cuh"
#include "underworld.cuh"
#include "depths.cuh"
#include "avenue.cuh"
#include "skytower.cuh"
#include "stall_roofs.cuh"
#include "trade.cuh"
#include "market_paving.cuh"
#include "carrier.cuh"
D float steadiness(float px,V carried=rgb(0)){
 float open=shutterShare();
 return ease(13.f,4.f,open*len(P.b.o-P.a.o-carried)/px);
}
#include "crossings.cuh"
D float litRoom(float across,float up,float pane,V d,V n){
 float aside=across+.42f*(d.x*n.z-d.z*n.x),deep=up+.31f*d.y;
 float fitting=ease(.075f,.03f,fabsf(deep-.87f))*ease(.41f,.33f,fabsf(fract(aside*2)-.5f));
 float furniture=ease(.31f,.27f,deep+.19f*hash2(aside*5,pane*97));
 float drawn=fract(pane*37),blind=ease(1.09f-.78f*drawn,1.13f-.78f*drawn,up);
 float sash=hash2(across*4,pane*211),curtain=mix(1.f,.31f+.12f*line(across*31,.36f),ease(.55f,.6f,sash));
 float shelving=.56f+.62f*hash2(aside*9,pane*53);
 float frame=(1-.88f*line(across*4+.5f,.075f))*curtain*shelving*(.68f+.5f*sash);
 return (.52f+.47f*sat(deep)+1.9f*fitting)*(1-.74f*furniture)*mix(1.f,.46f+.21f*line(up*17,.31f),blind)*frame;
}
D V material(V x,V n,V d,Face f,float px,V& base,float& gloss,float shutter){
 if(depths::surface(f.mat))return depths::finish(x,n,d,f,px,shutter,base,gloss);
 if(underworld::onPatrol(f.mat)||underworld::inFreight(f.mat))
   return underworld::finish(x,n,d,f,px,shutter,base,gloss);
 if(outskirts::surface(f.mat))return outskirts::finish(x,n,f,px,base,gloss);
 if(canyon::surface(f.mat))return canyon::finish(x,n,d,f,px,base,gloss);
 if(foundry::surface(f.mat))return foundry::finish(x,n,d,f,px,shutter,base,gloss);
 if(avenue::surface(f.mat))return avenue::finish(x,n,d,f,px,base,gloss);
 if(skytower::surface(f.mat))return skytower::finish(x,n,d,f,px,base,gloss);
 if(f.mat==WAYFINDING)return wayfinding::display(x,n,px,shutter,base,gloss);
 if(f.mat==HANDRAIL)return polishedRail(x,n,px,base,gloss);
 if(onHead(f.mat))return portraitColour(x,n,d,f,px,shutter,base,gloss);
 if(marketwall::surface(f.mat))return marketwall::finish(x,n,d,f,px,base,gloss);
 if(stalls::surface(f.mat))return stalls::finish(x,n,d,f.mat,f.seed,px,shutter,base,gloss);
 if(trade::surface(f.mat))return trade::finish(x,n,d,f.mat,f.seed,px,shutter,base,gloss);
 if(f.mat==ROAD&&pavement::within(x))return pavement::finish(x,n,d,px,base,gloss);
 if(ferrySurface(f.mat))return ferryTrim(x,n,d,f,px,shutter,base,gloss);
 if(crossings::surface(f.mat))return crossings::finish(x,n,d,f,px,base,gloss);
 if(f.mat>=SCLERA&&f.mat<=KNIT)return textile(n,d,f,base,gloss);
 if(anchorage::surface(f.mat))return anchorage::finish(x,n,d,f,px,shutter,base,gloss);
 if(packet::surface(f.mat))return packetFinish(x,n,d,f,px,shutter,base,gloss);
 if(coachSurface(f.mat))return coachFinish(x,n,d,f,px,shutter,base,gloss);
 if(f.mat==BAY_GLASS||f.mat==TRAVERTINE)return guildFinish(x,n,d,f,px,base,gloss);
 if(f.mat==CUPOLA_COPPER||f.mat==CUPOLA_GLASS){
   float slope=sat(n.y);
   float runoff=noise(x*v(.72f,.106f,.63f));
   float broad=noise(x*.067f+v(1.7f,6,9));
   float spot=noise(x*v(1.9f,.36f,1.31f));
   float scale=ease(1.48f,.057f,px);
   float stain=mix(.47f,.68f*runoff+.32f*spot,scale);
   float field=.31f*f.seed+.41f*broad+.28f*stain;
   if(f.mat==CUPOLA_GLASS){
     V blue=mix(v(.013f,.028f,.039f),v(.094f,.173f,.17f),sat(1.85f*field-.51f));
     float incidence=sat(-dot(n,d));
     float lamp=hash2((x.x+x.z)*.083f,x.y*.19f);
     float glow=ease(.638f,.87f,lamp)*ease(.31f,.78f,incidence);
     base=blue*(.81f+.38f*stain);gloss=.62f+.21f*stain;
     return v(1.03f,.555f,.231f)*((.117f+.34f*(1-slope))*glow*(.11f+.89f*scale));
   }
   V copper=mix(v(.107f,.056f,.032f),v(.498f,.279f,.114f),sat(1.34f*field-.15f));
   V oxide=mix(v(.042f,.094f,.096f),v(.112f,.227f,.193f),broad);
   float weather=ease(.49f,.671f,.21f*f.seed+.36f*broad+.42f*stain+.083f*(1-slope));
   base=mix(copper,oxide,.89f*weather)*(.766f+.39f*stain);
   gloss=.32f+.17f*runoff-.212f*weather;
   return rgb(0);
 }
 if(f.mat==SERVICE_LENS){
   float angle=sat(-dot(d,n));
   float lobe=(.096f+.91f*angle*angle)*(.94f+.39f*d.y);
   float dirt=noise(x*v(3.2f,9.5f,1.8f));
   base=v(.109f,.096f,.074f);gloss=.23f;
   V warm=v(1.34f,.666f,.231f),cool=v(.42f,.756f,.909f);
   return mix(warm,cool,ease(.57f,.88f,f.seed))*(lobe*(.71f+.43f*dirt));
 }
 if(f.mat>=CAB_UNDER&&f.mat<=CAB_LAMP){
   base=mix(v(.046f,.059f,.064f),v(.135f,.14f,.133f),f.seed);gloss=.18f;
   if(f.mat==CAB_PLATE){base=mix(v(.216f,.266f,.28f),v(.51f,.372f,.241f),f.seed);gloss=.288f;}
   if(f.mat==CAB_DRIVE)return mix(v(.163f,1.21f,1.69f),v(.56f,1.99f,2.48f),f.seed);
   if(f.mat==CAB_LAMP)return mix(v(2.07f,.993f,.351f),v(2.26f,1.89f,1.46f),f.seed);
   return rgb(0);
 }
 if(f.mat>=CROWN_GLASS&&f.mat<=CROWN_BAFFLE)return crownTrim(x,n,d,f,px,base,gloss);
 if(f.mat>=PORT_TILE&&f.mat<=PORT_NAV)return portPaint(x,n,d,f,px,shutter,base,gloss);
 float u=x.x*n.z-x.z*n.x,w=x.y;if(fabsf(n.y)>.65f){u=x.x;w=x.z;}
 float seed=f.seed;
 U m=f.mat;V emission=glow(m);
 if(m==APRON){
   float a=fabsf(x.x)-48.8f,z=x.z-(P.terminal-1900.f);
   z-=120*roundf(z/120.f);
   float j=hash2(a*.46f,z*.301f);
   float grain=noise(x*1.52f);
   float joint=fmaxf(line(a*.46f+.5f,.024f),line(z*.301f+.5f,.018f));
   float hole=line(a*.92f,.124f)*line(z*.602f,.175f);
   float r=hypotf(a,z*.51f);
   float band=ease(.31f,.108f,fabsf(r-6.46f))*ease(.91f,.8f,fract(z*.29f));
   float line0=ease(.18f,.12f,fabsf(a))*ease(12.1f,13.f,fabsf(z));
   float mask=ease(.24f,.56f,grain+.25f*noise(x*6));
   float crack=ease(.62f,.042f,px)*(.71f*joint+.47f*hole);
   base=mix(v(.063f,.076f,.086f),v(.218f,.229f,.237f),.31f*grain+.69f*j);
   base=mix(base,v(.67f,.437f,.152f),mask*sat(band+line0));
   base=base*(1-sat(crack));
   gloss=.116f+.11f*grain;return rgb(0);
 }
 if(m==PRODUCE){
   V local;
   if(underworld::onBarrow(x,n,P.time+shutter/48.f,local))x=local;
 }
 if(m>=FROSTED&&m<=BOOT)return marketTrim(x,n,d,f,px,base,gloss);
 if(m==BASALT||m==BRONZE||m==SMOKEGLASS){
   float a=u*.109f+seed*3,b=w*.215f;
   float run=noise(x*v(.51f,.023f,.44f));
   float wet=ease(.53f,.78f,run);
   float panel=hash2(a,b*.25f);
   float seam=fmaxf(line(a+.5f,.023f),line(b*.25f+.5f,.013f))*ease(1.7f,.13f,px);
   float grain=noise(x*.088f);
   float tint=.36f*panel+.42f*seed+.22f*grain;
   base=mix(v(.075f,.098f,.109f),v(.39f,.374f,.33f),tint);
   gloss=.128f+.13f*tint;
   if(m==BRONZE){
      base=mix(v(.091f,.059f,.034f),v(.55f,.34f,.158f),tint);
      base=mix(base,v(.053f,.142f,.136f),ease(.58f,.78f,grain)*.82f);
      gloss=.35f+.29f*grain;
   }
   if(m==SMOKEGLASS){
      float pane=hash2(a*3,b);
      float bar=fmaxf(line(a*3+.5f,.037f),line(b+.5f,.053f));
      float glass=mix(.87f,1-bar,ease(2.f,.31f,px));
      float bank=hash2(a*.17f,b*.08f);
      base=mix(base*.46f,v(.02f,.052f,.066f)*(.52f+.79f*bank+.32f*pane),glass);
      gloss=.19f+.62f*glass;
      float office=ease(.81f,.907f,.52f*pane+.48f*bank);
      float dusk=1-ease(.05f,.52f,P.sun.y);
      emission=mix(v(.61f,.358f,.187f),v(.27f,.484f,.69f),panel)*office*glass*(.17f+dusk);
      if(office>0&&px<.4f)emission=emission*mix(1.f,litRoom(fract(a*3),fract(b),pane,d,n),ease(.4f,.14f,px));
      if(fabsf(x.x)<122.f&&x.y>1164&&x.y<1685){
         emission=emission+canyonOffices(d,n,a,b,pane,bank,glass,px);
      }
   }
   base=base*(.79f+.37f*grain-.42f*seam-.25f*wet);
   return emission;
 }
 if(m>=CLADDING&&m<=STRIPLIGHT){
   float y=fabsf(n.y)>.65f?x.z:x.y;
   float a=u/(1.3f+seed*1.98f),b=y/(.72f+seed*1.49f);
   a+=.39f*hash2(b,seed*71);
   float sheet=hash2(a,b);
   float rim=fmaxf(line(a+.5f,.023f),line(b+.5f,.029f));
   float lip=fmaxf(line(a+.46f,.016f),line(b+.463f,.018f));
   float wet=noise(x*v(3.47f,.143f,2.29f));
   float soot=noise(x*.45f+v(31,8,2));
   float grit=noise(x*9.51f);
   float scale=ease(1.65f,.077f,px);
   float runs=ease(.53f,.78f,wet)*(.4f+.6f*soot);
   float oxide=ease(.53f,.72f,.56f*soot+.24f*grit+.43f*runs);
   V metal=mix(v(.079f,.094f,.107f),v(.41f,.384f,.348f),seed);
   base=metal;gloss=.23f+.14f*sheet;
   if(m==WEATHERED){base=mix(v(.065f,.052f,.047f),v(.32f,.205f,.107f),seed);gloss=.29f;}
   if(m==ENAMEL){base=seed<.52f?v(.435f,.071f,.031f):v(.061f,.155f,.18f);gloss=.31f;}
   if(m==CERAMIC){base=mix(v(.27f,.274f,.256f),v(.71f,.64f,.51f),seed);gloss=.14f;}
   if(m==STRIPE){
     float band=fract(.72f*u+.57f*y);
     base=band<.46f?v(.703f,.39f,.075f):v(.028f,.036f,.039f);
     gloss=.12f;
   }
   if(m==LOUVRE||m==GRATING){
     float ribs=fract(b*9),clips=fract(a*2.7f);
     float gap=float(ribs>.24f&&clips>.09f);
     if(m==GRATING)gap*=float(fract(a*9)>.27f);
     float detail=.18f+.36f*(1.f-gap)+.97f*line(ribs+.33f,.08f);
     float broad=hash2(u*.083f,y*.157f);
     base=metal*mix(.386f+.111f*broad,detail,ease(.28f,.044f,px));
     gloss=.11f;
   }
   if(m==NUMBER){base=v(.82f,.683f,.385f);gloss=.071f;emission=base*.12f;}
   if(m==STRIPLIGHT){base=rgb(.25f);gloss=.16f;return mix(v(2.56f,1.58f,.71f),v(.56f,1.17f,1.84f),seed);}
   if(m==CABIN){
     float modules=fract(u*.51f),row=fract(y*.298f);
     float occ=hash2(u*.51f,y*.298f),bank=hash2(u*.062f,y*.091f);
     float blinds=ease(.13f,.19f,row)*ease(.86f,.77f,row);
     float window=blinds*ease(.08f,.13f,modules)*ease(.92f,.86f,modules);
     float depth=fract(modules+.23f*(d.x*n.z-d.z*n.x));
     float shade=mix(.11f,1.f,ease(.016f,.14f,depth))*mix(.19f,1.f,ease(.09f,.48f,row));
     emission=mix(v(1.36f,.828f,.38f),v(.36f,.61f,.9f),bank)*
        (window*(.14f+1.05f*shade)*ease(.29f,.65f,.38f*occ+.62f*bank));
     base=mix(metal*.44f,v(.026f,.047f,.056f),window);gloss=.57f;
   }
   V worn=mix(base,v(.113f,.069f,.033f),oxide*.72f);
   base=mix(base,worn,scale)*(1+scale*(.31f*(soot-.5f)+.15f*(grit-.5f)))*
         (1+scale*(.29f*(sheet-.5f)-.68f*rim+.27f*lip-.43f*runs));
   return emission;
 }
 if(m==DRIVE||m==TAIL){base=v(.01f,.019f,.027f);gloss=.23f;return emission;}
 if(m==LACQUER){
   base=seed>.9f?v(.38f,.202f,.071f):v(.215f,.065f,.037f);
   gloss=.89f;
   return rgb(0);
 }
 if(m!=ENGINE&&m!=BEACON)emission=emission*(1-.83f*ease(1530,2230,x.y)*ease(.21f,.54f,P.sun.y));
 base=mix(v(.122f,.156f,.18f),v(.41f,.349f,.28f),seed);gloss=.28f;
 if(m==BODY){
   base=seed<.12f?v(.59f,.14f,.041f):seed<.31f?v(.057f,.112f,.158f):
       seed<.45f?v(.64f,.56f,.44f):seed<.56f?v(.19f,.104f,.064f):
       seed<.74f?v(.075f,.168f,.157f):seed<.89f?v(.44f,.327f,.159f):v(.27f,.292f,.33f);
   gloss=.58f+.26f*seed;
   return rgb(0);
 }
 if(m==HULL||m==OXIDE){
   base=m==OXIDE?v(.51f,.094f,.028f):mix(v(.071f,.098f,.13f),v(.71f,.69f,.62f),seed);
   gloss=.19f+.32f*seed;
   return rgb(0);
 }
 if(m==WALL||m==GLASS){
   float a=u/(1.82f+seed*2.7f),b=w/(3.6f+seed*.8f),s=hash2(a,b);
   float fl=hash2(floorf(a*.125f),b),group=hash2(floorf(a*.22f),floorf(b*.1f));
   float mask=line(a,.433f)*line(b,.39f);
   float sill=ease(.01f,.09f,fract(b))*ease(.23f,.16f,fract(b));
   float bay=ease(.06f,.103f,fract(a*.16667f))*ease(.94f,.903f,fract(a*.16667f));
   float pane=ease(.07f,.13f,fract(a))*ease(.94f,.87f,fract(a))*ease(.12f,.18f,fract(b))*ease(.93f,.87f,fract(b));
   float bank=ease(.09f,.16f,fract(b*.1f));
   float glass=mix(pane*bank*(.48f+.52f*bay),.58f,ease(.9f,4,px));
   float daylight=ease(1090,1820,x.y)*ease(.23f,.55f,P.sun.y);
   V stone=mix(v(.16f,.215f,.248f),v(.68f,.53f,.36f),ease(.25f,.76f,seed));
   if(seed<.19f)stone=v(.17f,.31f,.32f);
   float block=hash2(floorf(a*.045f),floorf(b*.031f));
   base=mix(base,stone*(.82f+.26f*block),daylight);
   if(m==GLASS)base=base*.41f;
   base=mix(base*(.76f+.43f*group),v(.027f,.062f,.078f)*(.61f+.58f*s),glass);
   base=base*(1+(.28f*bay-.49f*sill)*ease(1.7f,.06f,px));
   gloss=.15f+.72f*glass;
   float lamp=ease(.67f,.73f,s*.55f+fl*.21f+group*.24f);
   V window=mix(v(1.82f,.855f,.294f),v(.44f,.83f,1.18f),ease(.39f,.66f,fl));
   float across=ease(5.1f,1.f,px);
   emission=window*mix(.039f, lamp*glass*(.39f+.85f*mask),across)*
       (1-.943f*daylight)*ease(12.f,4.7f,px);
   float departure=ease(4.7f,12.f,px)*ease(.135f,.037f,P.sun.y);
   if(departure>0){
     float zone=hash2(floorf(a*.017f)+711*seed,floorf(b*.016f));
     float floor=hash2(floorf(a*.029f),floorf(b*.09f)+174*seed);
     float bays=ease(.46f,.74f,.43f*zone+.34f*block+.23f*floor);
     V occupied=mix(v(1.17f,.58f,.242f),v(.39f,.749f,1.22f),ease(.45f,.68f,zone+.38f*(seed-.5f)));
     emission=emission+occupied*(departure*(.004f+.073f*bays*(.29f+.71f*floor))*ease(62.f,19.f,px));
   }
   if(px<.4f&&glass>.1f){
     float ix=fract(a+.15f*(d.x*n.z-d.z*n.x)),iy=fract(b+.18f*d.y);
     float human=(ix-.2f-.54f*fl)*9;
     if(s>.73f&&(human*human+(iy-.59f)*(iy-.59f)*670<.34f||(fabsf(human)<.86f&&iy<.554f&&iy>.12f)))
       emission=emission*.17f;
     if(iy>.81f)emission=emission*1.52f;
     if(iy<.3f+.08f*fl || (ix<.23f&&group>.58f))emission=emission*.27f;
     if(ix>.91f||iy>.94f)emission=emission*.34f;
   }
 }else if(m==BRASS){base=v(.49f,.253f,.095f);gloss=.62f;}
 else if(m==INK||m==FIGURE){base=v(.026f,.035f,.043f);gloss=.14f;}
 else if(m==CLOTH){
   base=mix(v(.064f,.12f,.17f),v(.38f,.089f,.029f),seed);gloss=.04f;
   if(seed>.91f)base=v(.57f,.39f,.18f);
   else if(seed>.78f)base=v(.092f,.16f,.12f);
   else if(seed>.69f)base=v(.32f,.31f,.29f);
   else if(seed>.58f)base=v(.12f,.067f,.107f);
   else if(seed<.16f)base=v(.026f,.035f,.055f);
 }else if(m==SKIN){base=mix(v(.28f,.116f,.064f),v(.63f,.371f,.236f),seed);gloss=.075f;}
 else if(m==WINDSCREEN){base=v(.019f,.072f,.092f);gloss=.89f;}
 else if(m==PAINT){
   base=seed<.5f?v(.063f,.286f,.317f):v(.89f,.245f,.037f);
   gloss=.69f;
 }
 else if(m==ROAD){
   float wet=waterLevel(x);
   float along=x.z*.27f;
   float across=x.x*.71f+hash2(32,along)*.68f;
   float paving=hash2(across,along);
   float grit=noise(x*12.3f),mottle=noise(x*2.16f),chips=noise(x*6.45f);
   float crack=fmaxf(line(across+.5f,.014f+.024f*chips),line(along+.5f,.009f+.012f*chips));
   float bevel=fmaxf(line(across+.46f,.029f),line(along+.485f,.014f));
   float scrub=powf(sat(.71f*mottle+.29f*grit),2);
   float scuffs=ease(.58f,.78f,noise(x*v(19,1,1.39f)))*scrub;
   float grout=1-.72f*crack+.161f*bevel;
   V stone=mix(v(.082f,.107f,.117f),v(.192f,.17f,.14f),.31f*paving+.69f*scrub);
   base=stone*((.71f+.3f*paving+.28f*grit+.34f*scuffs)*(1-.31f*wet)*grout);
   gloss=(.214f+.11f*scrub+.517f*wet)*grout;
   float strip=fabsf(fabsf(x.x)-7.7f);
   if(strip<.18f&&fract(x.z*.16f)<.46f&&chips+.27f*grit>.37f)base=v(.61f,.39f,.152f)*grout;
   float drain=fabsf(fabsf(x.x)-6.45f);
   if(drain<.224f){
     float vents=ease(.21f,.16f,fabsf(fract(x.z*5.2f)-.5f))*ease(.195f,.13f,drain);
     base=mix(v(.102f,.11f,.112f),v(.013f,.02f,.022f),vents)*(.49f+.71f*grit);
     if(drain>.202f)base=rgb(.021f);
     gloss=.145f;
   }
   if(strip<.074f&&fract(x.z*.16f)<.09f)emission=v(.66f,.26f,.057f);
   if(fabsf(fabsf(x.x)-39)<.16f)emission=v(.93f,.32f,.11f);
 }else if(m==TRANSIT){
   emission=canyon::banner(x,n,d,seed,px);
   base=base*.085f;
 }else if(m==MARKET){
   float a=u*(.72f+seed*.5f),b=w*(.6f+seed*.49f);
   float glyph=hash2(a,b);
   float ax=fract(a),by=fract(b);
   if(glyph<.5f)ax=1-ax;
   bool stroke=ax>.12f&&ax<.88f&&by>.12f&&by<.88f&&
    ((ax<.26f&&by>.22f)||(by<.29f&&glyph>.23f)||(by>.69f&&glyph<.76f)||
     (fabsf(ax-by)<.119f&&glyph<.4f)||(fabsf(by-.49f)<.057f&&glyph>.4f)||(ax>.71f&&glyph>.69f));
   V pigment=seed<.32f?v(2.97f,.514f,.119f):seed<.41f?v(1.37f,.238f,.524f):
             seed<.71f?v(1.89f,.969f,.372f):v(.29f,1.63f,1.84f);
   float burn=hash2(a+91,b-17);
   emission=pigment*(stroke&&glyph>.17f?.64f+.474f*burn:.004f);
   emission=emission*(.74f+.22f*line(w*9,.33f)+.18f*noise(x*7.f));
   base=base*.12f;
 }
 if(m==PAINT)return emission;
 float panel=hash2(u*.54f,w*.31f),stain=noise(x*v(.64f,.072f,.64f));
 float seam=fmaxf(line(u*.54f,.023f),line(w*.31f,.021f))*steadiness(px);
 base=base*mix(.63f+.34f*panel+.28f*stain-.44f*seam,1.f,ease(.25f,2,px));
 return emission;
}
extern "C" __device__ V __direct_callable__material(V x,V n,V d,Face f,float px,V* base,float* gloss,float shutter){
 return material(x,n,d,f,px,*base,*gloss,shutter);
}
D V trim(V x,V n,V d,Face f,float px,V& base,float& gloss,float shutter){
 V colour=base;float shine=0;
 V light=optixDirectCall<V,V,V,V,Face,float,V*,float*,float>(0,x,n,d,f,px,&colour,&shine,shutter);
 base=colour;gloss=shine;
 return light;
}
D V lit(V pos,V n,V d,Face f,float px,U seed,V& base,float shutter){
 float gloss;V light=trim(pos,n,d,f,px,base,gloss,shutter);
 if(stalls::surface(f.mat))n=stalls::relief(pos,n,d,f.mat,f.seed,px,shutter);
 float under=ease(440,22,pos.y),open=ease(100,2460,pos.y);
 bool space=pos.y>155000;
 float day=space?anchorage::sunrise(pos):ease(-.085f,.078f,P.sun.y),inc=sat(dot(n,P.sun)),shadow=0;
 Face other;float dist;
 bool small=costume(f.mat)||f.mat==HANDRAIL||underworld::onPatrol(f.mat)||underworld::inFreight(f.mat);
 V origin=pos+n*(space?2.4f:small?.0014f:.038f);
 if(inc>0&&day>0&&under<1){
   V sun=unit(P.sun+(v(rnd(seed),rnd(seed+1),rnd(seed+2))-rgb(.5f))*.012f);
   shadow=trace(origin,sun,other,dist,shutter)?0:1;
   if(shadow>0&&pos.y<weatherfield::top&&P.a.o.y<23000){
      float span=2*len(pos-P.a.o)*len(P.a.u);
      float cover=skyShadow(pos,weatherfield::bankWeight(span),span/1080.f);
      shadow*=mix(1.f,cover,ease(23000,9800,P.a.o.y));
   }
 }
 V sunbeam=mix(v(3.43f,.976f,.32f),v(2.56f,2.38f,2.12f),ease(.015f,.37f,P.sun.y))*day;
 V ambient=mix(v(.077f,.133f,.196f),v(.428f,.586f,.78f),open)*(.3f+.7f*day)*(.68f+.32f*n.y);
 float zone=noise(v(pos.z*.046f,.2f,pos.y*.013f));
 float pool=powf(.5f+.5f*cosf(.05236f*pos.z+.9f),5.f);
 ambient=ambient*(.5f+.5f*open+.16f*pool);
 V neon=mix(v(.084f,.41f,.61f),v(.86f,.078f,.192f),ease(.22f,.73f,zone));
 float trading=ease(84,26,pos.y)*ease(317,160,fabsf(pos.z+39));
 float well=pos.y<510?underworld::corridor(pos):0;
 if(well>0)neon=mix(neon,v(.117f,.228f,.257f),.823f*well);
 ambient=ambient+neon*(under*(.44f+zone*.77f)*(1-.766f*trading));
 ambient=ambient+v(.029f,.054f,.072f)*(trading*(.83f+.17f*n.y));
 if(pos.y>62&&pos.y<819&&fabsf(pos.x)<91&&pos.z>-293&&pos.z<200){
   float edge=ease(-293,-181,pos.z)*ease(200,121,pos.z)*ease(62,107,pos.y)*ease(819,749,pos.y);
   float lift=ease(83,18,fabsf(pos.z-38.5f));
   V spill=mix(v(.16f,.079f,.037f),v(.033f,.107f,.138f),ease(179,620,pos.y));
   ambient=ambient+spill*(edge*(.23f+.53f*lift)*(.44f+.56f*sat(.63f-n.y)));
   int side=pos.x>0?1:-1;
   bool hall=pos.y<310;
   float gap=fabsf(pos.y-(hall?lifts::level:lifts::viaduct));
   if(gap<88&&pos.z>-85&&pos.z<158){
     int k=int(roundf(atan2f((pos.z-2)*35,(pos.x+2)*26)*6/PI));
     V lamp=hall?lifts::luminaires(k)-v(0,.71f,0):lifts::station(side)-v(0,1.7f,0);
     V delta=lamp+v((rnd(seed+261)-.5f)*1.62f,0,(rnd(seed+262)-.5f)*1.25f)-pos;
     float r2=dot(delta,delta);
     float reach=ease(88,54,gap)*ease(93,56,sqrtf(r2));
     V dir=unit(delta);
     float nd=sat(dot(n,dir))*(.21f+.79f*sat(.24f+dir.y));
     if(nd*reach>0&&(!trace(origin,dir,other,dist,shutter)||dist>sqrtf(r2)-.76f)){
       V hue=hall?v(1.77f,.662f,.212f):v(.337f,.791f,1.167f);
       ambient=ambient+hue*(edge*nd*reach*(hall?243:411)/(11+r2));
     }
   }
 }
 if(pos.y>1190&&pos.y<1770&&fabsf(pos.x)<131){
   float valley=ease(1190,1350,pos.y)*ease(1770,1594,pos.y)*ease(131,89,fabsf(pos.x));
   int side=pos.x<0?-1:1;
   int lot=int(roundf((pos.z-46*side)/120));
   if(lot>=-23&&lot<=2){
     V lamp=serviceLight(lot,side);
     V delta=lamp-pos+v((rnd(seed+131)-.5f)*1.24f,-.2f,(rnd(seed+132)-.5f)*3.11f);
     float r2=dot(delta,delta);
     V beam=unit(delta);
     float incidence=sat(dot(n,beam))*(.21f+.79f*sat(beam.y+.31f));
     V hue=lampHue(lot,side);
     V reflected=hue*(.49f/(1+.0021f*r2));
     if(incidence>0&&r2<3481&&r2>.17f&&
        (!trace(origin,beam,other,dist,shutter)||dist>sqrtf(r2)-.76f)){
        float spec=powf(sat(dot(unit(beam-d),n)),47.f);
        reflected=reflected+hue*((314*incidence+638*gloss*spec)/(6+r2));
     }
     ambient=ambient+reflected*valley;
   }
 }
 if(space){
   V down=-unit(pos+v(0,R,0));
   ambient=v(.077f,.094f,.126f)*(.38f+.83f*sat(.5f+.5f*dot(n,down)));
   sunbeam=mix(v(3.08f,.96f,.31f),v(3.08f,2.77f,2.41f),day)*day;
   if(packet::surface(f.mat))ambient=packetBounce(pos,n,d,origin,down,shutter,gloss,light);
 }
 bool atStation=pos.y>1680&&pos.y<1687.6f&&pos.z>-2764&&pos.z<-2716&&pos.x>43&&pos.x<53.2f;
 if(atStation){
   float bay=fminf(7,fmaxf(0,roundf((pos.z+2757.5f)*.2f)));
   float centre=bay*5-2757.5f;
   V warm=v(1.389f,.806f,.378f);
   float room=ease(49,51,pos.x);
   float floor=ease(1681.82f,1682.58f,pos.y);
   bool shop=pos.x>49.6f&&bay!=4;
   ambient=ambient+warm*(.211f*(.31f+room)*floor);
   for(int k=0;k<2;k++){
     if(k&&fabsf(pos.z+2737.5f)>6.2f)continue;
     float jitter=rnd(seed+278+k)-.5f;
     V source=k?v(50.68f,1685.234f,-2737.5f+jitter*1.98f):
                  v(shop?49.96f:48.782f,shop?1685.38f:1686.44f,centre+jitter*2.39f);
     V delta=source-pos;
     float r2=dot(delta,delta);
     V toward=unit(delta);
     float reach=sat(dot(toward,n))*sat(toward.y*1.36f);
     if(reach>0&&r2>.068f&&(!trace(origin,toward,other,dist,shutter)||dist>sqrtf(r2)-.102f)){
       V bulb=k?v(.689f,1.51f,1.62f):warm;
       float spec=powf(sat(dot(n,unit(toward-d))),58);
       ambient=ambient+bulb*(reach*(k?8.23f:14.81f)/(2.9f+r2));
       light=light+bulb*(22*spec*gloss/(2+r2));
     }
   }
   if(f.mat==HANDRAIL){
     V lamp=unit(v(6.1f,2.7f,centre-pos.z+(rnd(seed+74)-.5f)*1.71f));
     float glint=powf(sat(dot(n,unit(lamp-d))),72)*gloss;
     light=light+warm*(glint*1.18f);
     V sky=unit(n+unit(v(rnd(seed+87),rnd(seed+88),rnd(seed+89))-rgb(.5f)));
     if(trace(origin,sky,other,dist,shutter,false,.001f)){
        float near=ease(.128f,.004f,dist);
        ambient=ambient*(1-.89f*near);
        light=light*(1-.74f*near);
     }
   }
   if(pos.y<1682.31f&&pos.y>1682.24f&&n.y>.95f){
     float joint=line(pos.z*.5f,.017f);
     float tread=noise(pos*v(16,.31f,2.4f));
     float paving=hash2((pos.x-45.39f)/1.411f,(pos.z+1)*.5f);
     float seam=line((pos.x-46.09f)/1.411f,.0123f);
     float shade=.86f+.23f*tread-.42f*fmaxf(joint,seam)+.173f*(paving-.54f);
     gloss=.057f+.072f*tread+.031f*paving;
     base=base*v(.626f,.561f,.511f)*shade;
     V probe=unit(v(2*rnd(seed+464)-1,.81f,2*rnd(seed+465)-1));
     if(trace(pos+v(0,.0019f,0),probe,other,dist,shutter))
       ambient=ambient*(1-.861f*ease(.384f,.013f,dist));
   }
 }
 if(ferrySurface(f.mat)){
    ambient=ambient*v(.729f,.757f,.788f)+bodyLight(pos,n,d,shutter);
    V bounce=unit(n+v(2*rnd(seed+810)-1,2*rnd(seed+811)-1,2*rnd(seed+812)-1)*.86f);
    if(dot(n,bounce)>.04f&&trace(origin,bounce,other,dist,shutter)&&dist<8){
       float contact=ease(6.7f,.047f,dist);
       ambient=ambient*(1-.806f*contact);
       if(ferrySurface(other.mat))ambient=ambient+ferryLight(other.mat)*(.247f*contact);
    }
 }
 if(pos.y<13&&fabsf(pos.x)<16&&pos.z>-163&&pos.z<43){
   float dz=12*(fract((pos.z+152-copysignf(2,pos.x))/12+.5f)-.5f);
   V toLamp=v(copysignf(8.35f,pos.x)-pos.x,3.3f-pos.y,-dz*.42f);
   float spot=12/(6+dot(toLamp,toLamp));
   ambient=ambient+v(1.04f,.51f,.21f)*(spot*(.23f+.77f*sat(dot(n,unit(toLamp)))));
 }
 if(pos.y>=-.1f&&pos.y<38&&fabsf(pos.x)<34&&pos.z>-207&&pos.z<73){
   ambient=ambient+tradeLight(pos,origin,n,d,gloss,seed,shutter)+marketwall::lampwork(pos,origin,n,d,gloss,seed,shutter);
   int k=int(floorf(pos.x*6/spanLight+rnd(seed+102)));
   k=k<-5?-5:k>5?5:k;
   int row=int(rnd(seed+103)*2);
   int station=int(roundf((pos.z+195-5*k/6.f+6*row)/21));
   if(hasLights(station)){
     V lamp=festoon(station,row,3*k);
     V q=lamp+v((rnd(seed+104)-.5f)*.479f,-1.187f+(rnd(seed+105)-.5f)*.44f,(rnd(seed+106)-.5f)*.483f)-pos;
     float r2=dot(q,q);
     V l=unit(q);
     float cosine=sat(dot(n,l));
     if(cosine>0&&r2>.17f&&(!trace(origin,l,other,dist,shutter)||dist>sqrtf(r2)-.61f)){
        float weight=cosine*(9.44f/(r2+3.1f)+.083f*ease(700,20,r2));
        ambient=ambient+lanternColour(row,lanternGrade(station,row,3*k))*weight;
     }
   }
   if(pos.y>4&&pos.y<21&&fabsf(pos.x)>8){
     bool left=pos.x<0;
     V local=pos-fanHub(left?-1:1);
     if(dot(local,local)<77){
       V beam=unit(v(left?.78f:-.78f,.51f,-.21f));
       float fill=sat(dot(beam,n));
       V task=left?v(.74f,.334f,.134f):v(.159f,.437f,.764f);
       ambient=ambient+(task*fill+v(.47f,.347f,.29f)*sat(-n.y))*
             (.62f*ease(77,23,dot(local,local)));
     }
   }
 }
 if(well>0)ambient=ambient+underworld::workLight(pos,origin,n,d,gloss,seed,shutter);
 if(pos.y>1&&pos.y<16&&pos.z>-118&&pos.z<-80&&pos.x<-2&&pos.x>-26)
   ambient=ambient+underworld::platformLight(pos,origin,n,d,gloss,seed,shutter);
 if(P.time>74&&P.time<110&&pos.y<14&&pos.x<-1&&pos.x>-23&&pos.z>-91&&pos.z<-16)
   ambient=ambient+underworld::runningLight(pos,origin,n,d,gloss,seed,shutter);
 float film=0,water=0;
 if(f.mat==ROAD){
   float depth=waterDepth(pos);
   film=pavement::within(pos)?puddle(depth):0;
   water=waterLevel(depth);
   V ripple=v(noise(pos*v(2.7f,.1f,4.4f))-.5f,0,noise(pos*5.1f)-.5f)*(1-.57f*film);
   V micro=v(rnd(seed+217)+rnd(seed+218)-1,0,rnd(seed+219)+rnd(seed+220)-1);
   n=unit(n+ripple*.032f+micro*mix(mix(.103f,.012f,water),.004f,film));
 }
 if(foundry::surface(f.mat))foundry::illuminate(pos,origin,n,d,gloss,seed,shutter,ambient,light);
 V bounceDir=unit(n+unit(v(rnd(seed+12),rnd(seed+14),rnd(seed+16))-rgb(.5f)));
 if((px<4||space)&&trace(origin,bounceDir,other,dist,shutter)){
    float ao=expf(-dist*(space?.0017f:.044f));ambient=ambient*(1-.82f*ao);
   if(other.mat==MARKET||other.mat==WAYFINDING||other.mat==TRANSIT||other.mat==WALL||other.mat==GLASS||other.mat==BAY_GLASS
      ||other.mat==CANYON_ROOM||other.mat==CANYON_SIGN
      ||other.mat==FREIGHT_LIGHT||other.mat==FREIGHT_NUMBER||other.mat==CROWN_PUBLIC||other.mat==CROWN_GARDEN||avenue::lit(other.mat)||skytower::lit(other.mat)||marketwall::lit(other.mat)||depths::lit(other.mat)
      ||(other.mat>=SPAN_GLASS&&other.mat<=SPAN_LAMP)){
      V bounceAlbedo;float bounceGloss;
      V litWindow=trim(origin+bounceDir*dist,other.normal,bounceDir,other,px+.002f*dist,bounceAlbedo,bounceGloss,shutter);
      ambient=ambient+litWindow*(.46f*ao);
    }
    ambient=ambient+(other.mat==TRADE_GLOW?trade::spill(other.seed):glow(other.mat))*(.47f*ao);
 }
 if(f.mat>=CROWN_GLASS&&f.mat<=CROWN_BAFFLE&&px<16){
    float turn=rnd(seed+812)*2*PI,up=2*rnd(seed+771)-1;
    float flat=sqrtf(sat(1-up*up));
    ambient=crownAir(ambient,n,day);
    V hemi=unit(n+v(cosf(turn)*flat,up,sinf(turn)*flat));
    if(trace(origin,hemi,other,dist,shutter)){
      float proximity=expf(-dist*.026f)*ease(16,3,px);
      ambient=ambient*(1-.82f*proximity);
      ambient=ambient+crownSpill(other.mat)*proximity;
    }
    ambient=ambient+v(.186f,.082f,.025f)*(sat(.25f-.64f*n.y)*day);
 }
 if(f.mat>=PORT_TILE&&f.mat<=PORT_NAV){
   ambient=ambient+mix(v(.202f,.097f,.051f),v(.09f,.136f,.197f),sat(.58f+.54f*n.y));
   float rim=powf(sat(1+dot(n,d)),3.7f)*sat(dot(P.sun,d));
   light=light+v(1.36f,.759f,.282f)*(rim*gloss*.71f);
 }
 if(f.mat==CAB_UNDER||f.mat==CAB_PLATE||f.mat==BODY||coachSurface(f.mat)){
   float floor=ease(720,1130,pos.y)*ease(2450,2080,pos.y);
   float valley=ease(94,57,fabsf(pos.x));
   float area=sat(.21f-.84f*n.y);
   float panel=noise(pos*v(.017f,.028f,.036f));
   V lamps=mix(v(.349f,.19f,.078f),v(.047f,.23f,.31f),ease(.24f,.77f,panel));
   ambient=ambient+lamps*(floor*valley*area);
 }
 if(pos.y>4.53f&&pos.y<11.9f&&costume(f.mat))
   underworld::concoursePortrait(pos,origin,n,d,f,seed,shutter,base,ambient,light);
 if(atStation&&costume(f.mat))fittingLight(pos,n,d,origin,f,seed,shutter,base,ambient,light);
 else if(f.mat==CLOTH||f.mat==SKIN||f.mat==TWILL||f.mat==KNIT)ambient=ambient+v(.28f,.23f,.16f)*(.28f+sat(n.y));
 if(f.mat==BODY||f.mat==LACQUER||f.mat==PAINT||f.mat==WINDSCREEN||coachSurface(f.mat)){
    float wash=ease(109,16,fabsf(pos.z+1030));
    float across=ease(105,17,fabsf(pos.z+2050))+.61f*ease(104,14,fabsf(pos.z+520));
    float upper=ease(900,1300,pos.y)*ease(1700,1520,pos.y);
    ambient=ambient+(v(.16f,.48f,.62f)*wash*(.55f-.39f*n.x)+
                     v(.91f,.41f,.19f)*across*(.55f+.39f*n.x))*upper;
 }
 V reflect=d-n*(2*dot(n,d));
 float spec=powf(sat(dot(reflect,P.sun)),44+gloss*600)*gloss;
 V c=light+base*(ambient+sunbeam*(inc*shadow))+sunbeam*(spec*shadow*3);
 if(gloss>.2f&&px<10&&!packet::surface(f.mat)){
   V env;
   if(trace(origin,reflect,other,dist,shutter)){
     V al;float gr;V at=origin+reflect*dist;
     env=trim(at,other.normal,reflect,other,px+.001f*dist,al,gr,shutter);env=env+al*(ambient+sunbeam*(.37f*sat(dot(other.normal,P.sun))*open));
     env=mix(env,ambient,.34f*ease(100,1900,dist));
   }else env=sky(pos,reflect);
   float fres=powf(1-sat(-dot(n,d)),4);
   float reflection=(.12f+.51f*fres)*gloss;
   if(f.mat==ROAD)reflection=mix(reflection*mix(.34f,.836f,water),.047f+1.31f*fres,film);
   c=c+env*reflection;
 }
 return c;
}
D V groundBelow(V x,V d,V up){
 float height=len(x+v(0,R,0))-R;
 return x-d*(height/fminf(-.07f,dot(d,up)));
}
D V roofMap(V x,V d,V up,float px){
 return planet(groundBelow(x,d,up),d,px);
}
D V openFilm(V o,V d,float dx,U seed,float shutter,V& n,V& base,bool met,Face f,float t,bool buried,V pit,float& clear){
 V c;
 if(met){
   V x=o+d*t;float px=t*dx;
   if(!buried)n=dot(f.normal,d)<0?f.normal:-f.normal;
   const V facing=f.mat==CITY?unit(x+v(0,R,0)):n;
   bool regional=f.mat>=DISTRICT&&f.mat<=TRANSFORMER;
   V known=rgb(0);
   float fresh=0,tone=f.seed,direct=1;
   if(f.mat==CITY||f.mat==METRO||regional){
     V up=unit(x+v(0,R,0));
     if(f.mat==CITY)n=up;
     float blend=survey::districtWeight(x)*(1-survey::homeward(P.time,px));
     float day=ease(-.01f,.095f,dot(up,P.sun));
     float local=ease(249000,118000,len(x))*ease(585000,73000,o.y);
     Face blocker{};float dist=0;
     if(day>0&&trace(x+n*4,P.sun,blocker,dist,shutter))direct=0;
     c=rgb(0);
     if(blend<1){
       c=regional?roofMap(x,d,up,px):planet(x,d,px);
       if(f.mat==METRO){
         float roof=fabsf(dot(n,up));
         float bank=hash2(x.x*.00127f+x.z*.00093f,(len(x+v(0,R,0))-R)*.0027f);
         V panes=v(1,.54f,.18f)*(.18f*ease(.62f,.84f,bank));
         float scatter=ease(.38f,.04f,-dot(d,up));
         float merged=ease(600,2100,px);
         V wall=c*(mix(.34f,.79f,merged)+.38f*sat(dot(n,P.sun))*day+.33f*scatter)+panes*(1-.57f*day);
         c=mix(wall,c*(.69f+.88f*f.seed),roof);
       }
       if(!direct&&blocker.mat==METRO)c=c*(1-(.32f+.3f*ease(.08f,.52f,-dot(d,up)))*day*(1-.86f*ease(600,2100,px)));
     }
     if(blend>0){
       V q=survey::chart(x);
       V district=regionalLight(x,q,n,up,d,f.mat,f.seed,px,direct);
       c=mix(c,district,blend);
     }
     fresh=f.mat==CITY||f.mat==METRO||f.mat==METROPOLIS||f.mat==DISTRICT?1:1-metropolis::modelled(px,P.time);
     known=c;
     if(regional)n=mix(up,n,blend);
     if(f.mat==CITY&&local>0){
       float cover=ease(37200,11600,len(x))*ease(41000,9900,o.y);
       float tracks=hash2(x.x*.038f,x.z*.022f);
       V ballast=v(.012f,.018f,.024f)*(.58f+.93f*tracks);
       V way=v(.36f,.118f,.021f)*line(x.z*.014f,.056f)*ease(.76f,.83f,tracks)*ease(36,9,px);
       c=mix(c,ballast+way,cover);
       fresh*=1-cover;
     }
     if(f.mat==CITY)c=c+streetGlow(x,up,px,o.y,shutter);
     base=c;
   }
   else if(f.mat==MOON){
     c=lunar(x,n,d,f.seed,px,shutter,seed);base=c;
   }else if(f.mat==PANE){
     V reflected=d-n*(2*dot(d,n));
     Face h;float dist;
     V interior=v(.17f,.12f,.09f),outside=v(.29f,.42f,.59f),albedo;
     if(trace(x-n*.023f,d,h,dist,shutter,true)){
       V normal=dot(h.normal,d)>0?-h.normal:h.normal;
       interior=lit(x-n*.023f+d*dist,normal,d,h,(t+dist)*dx,seed,albedo,shutter);
     }
     if(trace(x+n*.023f,reflected,h,dist,shutter,true)){
       V normal=dot(h.normal,reflected)>0?-h.normal:h.normal;
       outside=lit(x+n*.023f+reflected*dist,normal,reflected,h,(t+dist)*dx,seed+141,albedo,shutter);
     }
     float fresnel=.086f+.914f*powf(1-sat(-dot(d,n)),5);
     base=v(.18f,.24f,.27f);
     c=mix(interior*v(.75f,.89f,.91f),outside,fresnel);
   }else {
     float near=x.y<6900?ease(71000,13300,o.y):1;
     c=pit;
     if(!buried)base=rgb(0);
     if(!buried&&near>0){
       c=lit(x,n,d,f,px,seed,base,shutter);
       c=trade::steam(c,o,d,t,shutter);
       if(o.y>6000&&!outskirts::surface(f.mat)){
         V up=unit(x+v(0,R,0));
         float roof=ease(.33f,.92f,fabsf(dot(up,n)));
         c=c+facadeGlow(x,up,len(x+v(0,R,0))-R,roof,px,o.y)*ease(6000,14000,o.y);
       }
     }
     if(near<1){
       V up=unit(x+v(0,R,0));
       float weight=survey::districtWeight(x);
       V chart=weight<1?roofMap(x,d,up,px):rgb(0);
       if(weight>0){
         float tint=coachSurface(f.mat)?P.paint[0][int(f.seed)].livery:f.seed;
         tone=sat(.033f+.69f*tint+.32f*hash2(x.x*.00187f,x.z*.00131f));
         V q=survey::chart(x);
         Face blocker{};float dist=0;
         direct=dot(up,P.sun)<-.02f||trace(x+n*1.6f,P.sun,blocker,dist,shutter)?0:1;
         V district=regionalLight(x,q,n,up,d,DISTRICT,tone,px,direct);
         chart=mix(chart,district,weight);
       }
       c=mix(chart,c,near);
       known=chart;fresh=1-near;
       n=mix(up,n,weight);
       base=mix(chart,base,near);
     }
   }
   if(fresh>0){
     V up=unit(x+v(0,R,0));
     fresh*=metropolis::arrival(P.time,P.film)*ease(-.004f,.058f,dot(up,P.sun));
     if(fresh>0){
       float solid=metropolis::modelled(px,P.time);
       V seen=mix(groundBelow(x,d,up),x,solid);
       V change=(metropolis::daylight(seen,facing,up,d,f.mat,tone,px,direct)-known)*fresh;
       n=mix(n,up,fresh*(1-solid));
       c=c+change;base=base+change;
     }
   }
   float remote=f.mat==MOON||x.y>6900?0:survey::homeward(P.time,px)*ease(.01f,-.05f,dot(unit(x+v(0,R,0)),P.sun));
   if(remote>0){V home=homeLights(x,px)*remote;c=c+home;base=base+home;}
 }else {c=sky(o,d);n=rgb(0);base=rgb(.5f);}
 if(t<9.e8f&&f.mat==MOON&&o.y<weatherfield::distantView)c=c*airlight::darkness(o.y)+sky(o,d,0);
 if(o.y>12000)c=airlight::shade(c,o,d,t,P.sun);
 if(P.time<16)c=c+exhaust(o,d,t,shutter);
 if(o.y<weatherfield::distantView){
   float lower=ease(540,5,o.y);
   V air=mix(v(.349f,.49f,.541f),v(.86f,.278f,.103f),ease(.46f,.018f,P.sun.y))*(.045f+ease(-.15f,.088f,P.sun.y));
   float twilight=ease(.41f,.088f,P.sun.y);
   float backlight=powf(sat(dot(P.sun,d)),8);
   V skylight=mix(v(.229f,.274f,.36f),v(.91f,.416f,.17f),backlight);
   float top=ease(4980,8990,o.y);
   float sheltered=ease(5050,1440,o.y+fminf(t,160000.f)*d.y);
   float glancing=powf(sat(dot(P.sun,d)),24.f);
   V blueHour=mix(v(.097f,.128f,.196f),v(.64f,.269f,.108f),.14f*backlight+.77f*glancing);
   V farAir=mix(blueHour,v(.079f,.069f,.088f),sheltered*(.68f-.36f*glancing));
   float ridges=ease(9100,53600,t)*ease(.419f,.018f,fabsf(d.y));
   farAir=mix(farAir,v(.42f,.176f,.081f),ridges*.58f);
   air=mix(air,mix(skylight,farAir,top),twilight*ease(47500,22900,o.y));
   float reached=o.y+t*d.y;
   air=air*(1-.7f*ease(1452,650,o.y)*ease(1000,60,reached));
   air=mix(air,v(.026f,.075f,.117f)+v(.088f,.006f,.03f)*noise(o*.01f),lower);
   if(reached<90&&o.y>20&&o.y<1452){
     float across=(o.x+t*d.x)/21,along=(o.z+t*d.z+39)/210;
     air=air+v(.26f,.107f,.035f)*(ease(1300,560,o.y)*ease(20,240,o.y)*ease(90,20,reached)*expf(-across*across-along*along));
   }
   float inLane=ease(740,1270,o.y)*ease(2110,1740,o.y)*ease(220,100,fabsf(o.x));
   air=air*mix(rgb(1),v(.66f,.617f,.543f),inLane*(.28f+.72f*ease(.68f,.13f,d.y)));
   float passage=o.y<510?underworld::corridor(o):0;
   airlight::Haze profile=airlight::hazeProfile(o.y,d.y,lower,passage);
   air=mix(air,v(.029f,.054f,.069f),.62f*passage);
   air=profile.illuminate(air);
   float limb=ease(.127f,.009f,fabsf(d.y))*ease(1200,2800,o.y)*ease(8600,4800,o.y);
   air=mix(air,sky(o,d),limb*ease(10600,27700,t));
   float haze=profile.opacity(o.y,t);
   float horizon=ease(6350,16800,t)*ease(.25f,.015f,fabsf(d.y))*ease(1300,2600,o.y)*ease(8900,5200,o.y);
   if(t<9.e8f&&f.mat!=MOON)haze=mix(haze,1.f,horizon);
   bool surface=t<9.e8f&&f.mat!=MOON&&(f.mat==CITY||o.y+t*d.y<6900);
   float shaft=ease(3040,1090,o.y)*ease(.09f,.48f,d.y);
   if(t>9.e8f||f.mat==MOON)haze*=mix(ease(.14f,-.2f,d.y),1.f,shaft);
   air=air*mix(rgb(1),v(.63f,.69f,.78f),shaft);
   float front=haze*shaft;
   c=mix(c,air,(haze-front)/fmaxf(.0001f,1-front));
   c=weather(c,o,d,t,fract(shutter*.57f+rnd(seed+5)),surface,shutter,clear);
   c=mix(c,air,front);
   float shade=ease(455,252,fabsf(o.z-P.carrier.z+51*shutter/48.f))*ease(78,39,fabsf(o.y-(P.carrier.y-39)));
   c=c*mix(rgb(1),v(.31f,.39f,.48f),shade*(t<9.e8f&&f.mat>=PLATE?.51f:1.f));
 }else if(t<9.e8f&&f.mat!=MOON&&(f.mat==CITY||o.y+t*d.y<6900)){
   c=troposphere(c,o,d,t,fract(shutter*.57f+rnd(seed+5)),true,shutter,clear);
 }
 if(P.time>29.1f&&P.time<45)c=c+thrustHaze(o,d,t,shutter);
 if(P.time>104&&P.time<123)c=c+nightliner::wake(o,d,t,shutter)*clear;
 if(P.time>52&&P.time<57)c=c+parcel::wake(o,d,t,shutter)*clear;
 return c;
}
D V sampleFilm(V o,V d,float dx,U seed,float shutter,V& n,V& base,float& clear){
 clear=1;
 bool below=depths::inside(o);
 float t,leave=below&&d.y>1e-4f?-o.y/d.y:1e9f;
 Face f{};
 bool met=trace(o,d,f,t,shutter,true);
 V x=o+d*t,pit=rgb(0),glow=rgb(0);
 bool buried=met&&(below?t<leave:depths::inside(x));
 float veil=1;
 if(below||buried){
   float fall=below?0:x.y/fminf(-1e-4f,d.y);
   float reach=!below?fall:buried?t:depths::outward(leave);
   if(buried){
     n=dot(f.normal,d)<0?f.normal:-f.normal;
     pit=depths::shade(x,n,d,f,t*dx,seed,shutter,base,n);
   }else n=base=rgb(0);
   glow=depths::air(below?o:x-d*fall,d,reach,seed,shutter,veil);
   pit=pit*veil+glow;
   t-=fall;
   if(below&&(buried||leave>2000))return depths::inky(pit,o.y);
 }
 V gain=rgb(1);
 if(below){
   gain=depths::dayGain(o.y);
   o=o+d*leave+v(0,.001f,0);
   met=trace(o,d,f,t,shutter,true);
 }
 V c=openFilm(o,d,dx,seed,shutter,n,base,met,f,t,buried,pit,clear);
 if(!below)return c;
 clear=1;
 return c*gain*veil+glow;
}
D bool passingHull(float x,float y,float a){
   float t=exposureTime(depths::exposureClock(P.film,P.time),a);
   V o=mix(P.a.o,P.b.o,t),d=unit(mix(P.a.f+P.a.r*x+P.a.u*y,P.b.f+P.b.r*x+P.b.u*y,t));
   U hit=0,b=0,c=0;
   optixTrace(P.scene,o,d,.015f,258.f,t,2,OPTIX_RAY_FLAG_DISABLE_ANYHIT,0,1,0,hit,b,c);
   if(hit==0xffffffffu)return false;
   U mat=P.faces[1][hit].mat;
   return (mat>=CAB_UNDER&&mat<=CAB_LAMP)||coachSurface(mat)||(mat>=FERRY_PORCELAIN&&mat<=FERRY_HOT)
      ||mat==BODY||mat==WINDSCREEN||mat==DRIVE||mat==TAIL||mat==PAINT||mat==LACQUER;
}
D bool sound(V light,V n,V base,float clear){
 constexpr float spills=1e8f;
 float size=fabsf(clear);
 for(V q:{light,n,base})size+=fabsf(q.x)+fabsf(q.y)+fabsf(q.z);
 return __float_as_uint(fabsf(size))<__float_as_uint(spills);
}
D int shutterSamples(float x,float y){
   int base=P.samples;
   if(base<24||base>=352||(P.film>97.2f&&P.film<121.2f))return base;
   bool dive=(P.time>75.5f&&P.time<81)||(P.time>98&&P.time<106);
   if(dive){
      for(int j=0;j<13;j++)
        if(passingHull(x,y,(j+.5f)/13))return base<44?8*base:352;
   }else if(P.time>34&&P.time<76&&base<216){
      int inside=0;
      for(int j=0;j<7;j++){
        inside+=int(passingHull(x,y,(j+.5f)/7));
        if(inside&&inside<=j)return base<54?4*base:216;
      }
   }
   return base;
}

extern "C" __global__ void __raygen__film(){
 auto id=optixGetLaunchIndex(),dim=optixGetLaunchDimensions();id.y+=P.firstRow;dim.y=P.height;U i=id.y*dim.x+id.x;
 V color=rgb(0),normal=rgb(0),albedo=rgb(0);
 int taken=0,total=shutterSamples(2.f*(id.x+.5f)/dim.x-1,1-2.f*(id.y+.5f)/dim.y);
 float visible=0,counted=0;
 for(int j=0;j<total;j++){
   U seed=hash32(i+j*477123u+P.frame*2974127u);
   float sx=fract(rnd(i+72221)+.7548776662f*j);
   float sy=fract(rnd(i+198311)+.5698402910f*j);
   float x=2.f*(id.x+sx)/dim.x-1,y=1-2.f*(id.y+sy)/dim.y;
   float dive=surveyRamp(P.time);
   float rng=mix(rnd(seed+6),rnd(hash32(i+9173*j)+6),dive);
   float shutter=(j+rng)/total;
   shutter=exposureTime(depths::exposureClock(P.film,P.time),shutter);
   V o=mix(P.a.o,P.b.o,shutter),d=unit(mix(P.a.f+P.a.r*x+P.a.u*y,P.b.f+P.b.r*x+P.b.u*y,shutter));
   float blur=taken?cloudBlur(visible/taken,o.y):0;
   if(blur>0){
     float turn=2*PI*rnd(seed+31),radius=blur*rnd(seed+32);
     d=unit(d+(unit(P.a.r)*cosf(turn)+unit(P.a.u)*sinf(turn))*radius);
   }
   V n,base;float clear;
   V light=sampleFilm(o,d,2*len(P.a.u)/dim.y,seed,shutter,n,base,clear);
   if(!sound(light,n,base,clear))continue;
   float weight=blur>0?ease(.4f,.2f,clear-visible/taken):1;
   taken++;
   color=color+light*weight;
   normal=normal+n*weight;albedo=albedo+base*weight;
   visible+=clear;counted+=weight;
 }
 counted=taken?counted:1;
 P.color[i]=rgba(color/counted);P.albedo[i]=rgba(albedo/counted);V n=unit(normal);
 P.normals[i]=rgba(v(dot(n,unit(P.a.r)),dot(n,unit(P.a.u)),-dot(n,P.a.f)));
}
