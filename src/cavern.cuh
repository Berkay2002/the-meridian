#pragma once
#include "cavern_layout.h"
#include "cavern_skin.cuh"
#include "cavern_life.cuh"
#include "cavern_well.cuh"

namespace cavern {
D V dwellingHue(float key){
 return key<.4f?v(1.f,.2f,.035f):key<.92f?v(.9f,.06f,.022f):key<.97f?v(.7f,.28f,.07f):v(.24f,.5f,.16f);
}
D float dwelt(V p){
 float ward=noise(p*v(.0071f,.0052f,.0071f)+rgb(3.3f)),yard=noise(p*v(.027f,.016f,.027f)+rgb(61));
 float homes=.24f+1.45f*ease(.36f,.62f,ward)*(.3f+.7f*ease(.3f,.6f,yard)),pillar=hypotf(p.x-greatX,p.z-greatZ);
 return mix(.7f,.62f*homes*alive(p.x,p.z),ease(greatR+6,greatR+22,pillar));
}
static __noinline__ __device__ float settled(V p,float film,float key,int style,float column,float floors,float mark,float fine){
 float lively=dwelt(p);
 float line=dice(floorf(column/13+5.7f*fract(floors*.618f))+31*mark,floors+97*mark);
 float stack=dice(column+213*mark,floorf(floors/23+7*fract(column*.618f)));
 float panel=dice(floorf(column/7)+57*mark,floorf(floors/19+mark));
 float inPanel=float(column-7*floorf(column/7)<4.5f);
 constexpr float lines[4]={.05f,.13f,.03f,.09f},stacks[4]={.15f,.02f,.05f,.04f},panels[4]={.12f,.1f,.34f,.12f};
 float share=mix(.8f*lines[style]*lively,line<lines[style]*lively?.86f:0.f,fine);
 share=fmaxf(share,stack<stacks[style]*lively?.86f:0.f);
 share=fmaxf(share,panel<panels[style]*lively?.74f*inPanel:0.f);
 return share+(line<.15f?.7f:0.f)*wokenShare(p)*current(film,key);
}
constexpr float lampless=.78f;
static __noinline__ __device__ V fittingLight(V x,V d,float seed,float px,float film){
 int kind=int(seed*FITTINGS);
 float key=fract(seed*FITTINGS),away=mix(1.f,.5f,ease(.35f,1.3f,px)),steady=ease(.12f,.4f,px);
 switch(kind){
 case WARNING:return v(5.2f,.2f,.05f)*(.09f+.91f*ease(.2f,.95f,sinf(1.2f*film+41*key)));
 case BULB:return v(4.4f,.92f,.15f)*(worn(key,lampless)*away*(key>.95f?mix(flagging(film,key*29),.7f,steady):1));
 case TUBE:return v(.2f,.55f,.1f)*(worn(key,lampless)*away);
 case SKY:return well(x,d,film);
 case FURNACE:{
   constexpr float mouths=56;
   float ox=x.x-greatX,oz=x.z-greatZ,out=sqrtf(ox*ox+oz*oz),c=ox/out,s=oz/out,place=atan2f(oz,ox)*mouths/(2*PI),index=floorf(place+.5f);
   return hearth((place-index)*(2*PI*furnaceR/mouths),x.y-furnaceY,5.4f,4.6f,d.z*c-d.x*s,d.y,fmaxf(.16f,-d.x*c-d.z*s),dice(index,71),px,film)*3.4f;
 }
 case HEADLAMP:return v(4.2f,.3f,.08f);
 case FROST:return v(3.4f,.21f,.06f)*(worn(key,lampless)*away);
 default:return v(1.6f,.12f,.04f);
 }
}
D V furnaceLight(V x,V n){
 float px=x.x-greatX,pz=x.z-greatZ,out=sqrtf(px*px+pz*pz),aside=furnaceR+3-out,below=furnaceY-x.y,gap=aside*aside+below*below;
 if(gap>90*90)return rgb(0);
 V way=v(px/out*aside,below,pz/out*aside);
 return v(1.f,.085f,.022f)*(150.f*sat(.25f+.75f*dot(n,way)/sqrtf(gap+.01f))*ease(90*90,30*30,gap)/(gap+40));
}
static __noinline__ __device__ V flooded(V x,V n){
 V q=x-v(greatX,0,greatZ),sum=furnaceLight(x,n);
 float r=0,high=0,strength=0,best=1e9f;
 int count=beltFloods,ring=0;
 if(q.x*q.x+q.z*q.z<(greatR+18)*(greatR+18)){
   ROLLED
   for(int i=0;i<belts;i++){float gap=fmaxf(beltLow(i)-x.y,x.y-beltHigh(i));if(gap<best){best=gap;ring=i;}}
   if(best>54)return sum;
   float low=beltLow(ring),top=beltHigh(ring);
   bool over=x.y>top-.2f,under=x.y<low-1;
   high=over?top+3:under?low-3.6f:top-4;r=greatR+(over?8.4f:7);strength=over?50:under?62:5;
 }else{
   int own=-1;
   best=46*46;
   ROLLED
   for(int i=0;i<beacons;i++){float a=x.x-beacon[i].x,b=x.z-beacon[i].z,gap=a*a+b*b;if(gap<best){best=gap;own=i;}}
   if(own<0)return sum;
   q=x-v(beacon[own].x,0,beacon[own].z);
   best=43;
   count=hoopFloods;
   ROLLED
   for(int k=0;k<hoops;k++){
     Hoop h=beacon[own].hoop[k];
     float up=x.y-h.y;
     if(h.r>0&&fabsf(up-13)<best){best=fabsf(up-13);r=h.r;high=h.y+1.6f;strength=up>-.3f?62:9;ring=belts+hoops*own+k;}
   }
   if(r<=0)return sum;
 }
 float turn=atan2f(q.z,q.x)*count/(2*PI),at=floorf(turn);
 ROLLED
 for(int k=0;k<2;k++){
   int index=int(at)+k,own=(index+2*count)%count;
   float a=index*2*PI/count,power=floodLevel(ring,own)*ease(1,.35f,fabsf(turn-index));
   V way=v(cosf(a)*r,high,sinf(a)*r)-q;
   float r2=dot(way,way);
   sum=sum+(floodWarm(ring,own)?v(1.f,.26f,.06f):v(1.f,.07f,.025f))*(power*sat(dot(n,way)/sqrtf(r2))/(r2+12));
 }
 return sum*(strength*expf(-.016f*fmaxf(0,x.y-bed-120)));
}
static __noinline__ __device__ V poolLight(V x,V n,float film){
 V sum=flooded(x,n);
 for(int i=0;i<POOLS;i++){
   Glow g=glow(i);
   V q=g.p-x;
   float r2=dot(q,q),r=sqrtf(r2),c=sat(.24f+.76f*dot(n,q)/r);
   float beat=i>=FAN?ease(powerReturns,powerReturns+.4f,film):.82f+.36f*noise(v(film*1.9f,7.f*i,0));
   sum=sum+g.hue*(beat*c*expf(-r*g.fade)/(r2+g.size*g.size));
 }
 V s=skylight();
 float away=sqrtf((x.x-s.x)*(x.x-s.x)+(x.z-s.z)*(x.z-s.z)),under=s.y-x.y;
 if(away<320&&under<150){
   V in=v(s.x-x.x,0,s.z-x.z)/fmaxf(1,away);
   sum=sum+skyHue()*(2.6f*ease(320,212,away)*expf(-under*.011f)*(.16f+.84f*sat(.8f*dot(n,in)+.35f*n.y)));
 }
 Craft a=craft(0,film);
 V q=x-a.p;
 float r=len(q),c=dot(q,a.aim)/r;
 if(c>.997f)sum=sum+v(1.f,.07f,.03f)*(.5f*a.level*ease(.9975f,.9988f,c)*sat(-dot(n,q)/r)*150000.f/(4000+r*r)*expf(-r*.002f));
 return sum+boardLight(x,n,film);
}
static __noinline__ __device__ V streetLight(V x,V n,float px,float film,V& paved,float& wet){
 V sum=rgb(0);
 wet=0;
 float shore=bank(x.x,x.z),high=x.y-floorAt(x.x,x.z,shore);
 if(high>95)return sum;
 Street s=streetAt(x.x,x.z,shore);
 V hue=streetHue(s.tint);
 float broken=.35f+.9f*ease(.34f,.6f,noise(v(x.x*.016f,5,x.z*.016f)));
 float spill=ease(26,-3,s.gap)*expf(-fmaxf(0,high)*mix(.052f,.021f,ease(.9f,1.2f,s.level)))*(n.y>.6f?.35f:1.f);
 sum=hue*(s.level*broken*spill*2.f);
 if(n.y>.8f&&high<1.6f&&s.gap<0){
   constexpr float row=2.9f,queue=7.5f;
   float edge=ease(0,-2.5f,s.gap),side=(s.gap+60)/row,number=floorf(side),leaving=float(int(number)&1);
   float place=(s.along+(2.6f*leaving-1.3f)*film)/queue+.37f*number,slot=floorf(place);
   float jam=ease(.32f,.55f,noise(v(slot*.13f,number,x.z*.004f))),r=.5f+.7f*px,a=(fract(side)-.5f)*row,b=(fract(place)-.5f)*queue;
   float lamp=mix(.35f*jam,7.f*float(dice(slot,number)<.66f*jam)*expf(-(a*a+b*b)/(r*r))*.3f/(r*r),ease(2.2f,1.1f,px));
   paved=mix(hue,v(1.f,.09f,.025f),leaving)*(sqrtf(s.level)*edge*lamp)+hue*(s.level*broken*.075f);
   wet=.8f*edge;
 }
 return sum;
}
D float peakOf(V c){return fmaxf(c.x,fmaxf(c.y,c.z));}
D V sheen(V x,V n,V d,float wet){
 V way=skylight()-v(0,60,0)-x,r=d-n*(2*dot(n,d));
 float reach=len(way),grazing=1-sat(-dot(n,d)),square=grazing*grazing;
 float bright=.016f+.8f*square*square*grazing,toward=sat(.1f+.9f*dot(r,way)/reach),mirrored=toward*toward;
 float ward=.1f+1.2f*ease(.4f,.66f,noise(x*v(.011f,.007f,.011f)+rgb(29)));
 V street=v(1.f,.1f,.045f)*(ward*(.16f*ease(bed+95,bed+35,x.y)+1.1f*sat(-n.y))*1.3f*expf(-fmaxf(0,x.y-bed)*.016f)*ease(-128,-250,x.y)*(n.y<-.6f?mix(1.f,.33f,ease(-300,-250,x.y)):1.f));
 return skyHue()*(.5f*wet*bright*mirrored*(1+2.2f*wet*mirrored*mirrored)/(1+reach*reach*2.4e-6f))+street*.045f*wet;
}
static __noinline__ __device__ V finish(V x,V n,V d,Face f,float px,float film,V& base,float& gloss){
 gloss=.1f;
 if(f.mat==CAVERN_LAMP){base=rgb(.2f);return fittingLight(x,d,f.seed,px,film);}
 if(f.mat==CAVERN_LIFE){base=rgb(.1f);return kindled(x,n,f.seed,px,film);}
 float scaled=f.seed*SKINS;
 int skin=int(scaled);
 float tone=scaled-skin;
 bool flat=fabsf(n.y)>.62f;
 float spokeX=x.x-greatX,spokeZ=x.z-greatZ,spoke=sqrtf(spokeX*spokeX+spokeZ*spokeZ);
 bool ringed=!flat&&spoke<greatR+9&&n.x*spokeX+n.z*spokeZ>.8f*spoke;
 float u=flat?x.x:ringed?greatR*atan2f(spokeZ,spokeX):x.x*n.z-x.z*n.x,w=flat?x.z:x.y;
 V across=flat?v(1,0,0):ringed?v(-n.z,0,n.x):v(n.z,0,-n.x);
 bool wall=f.mat==CAVERN_WALL;
 int kind=wall?(tone>.55f?STEEL:STONE):skin;
 V glowing=rgb(0);
 Cladding s=clad(x,n,across,kind,tone,u,w,px);
 base=s.base;gloss=s.gloss;
 if(n.y>.9f&&x.y<bed+7){
   float puddle=ease(.5f,.57f,.62f*noise(v(x.x*.043f,3,x.z*.043f))+.38f*noise(v(x.x*.19f,9,x.z*.19f)))*(1-.6f*s.seam);
   base=base*(1-.72f*puddle);
   gloss=mix(gloss,.8f,puddle);
 }
 if(wall&&!flat){
   constexpr float pitches[4]={3.1f,5.3f,2.3f,6.7f},halves[4]={.27f,.43f,.19f,.41f},highs[4]={.29f,.21f,.37f,.34f};
   constexpr float broad=6,storeys=4,reveal=.42f;
   float pw=pitches[skin],ph=skin==3?5.1f:3.4f,wide=halves[skin],high=highs[skin];
   float along=u/pw+31*tone,up=w/ph,column=floorf(along),floors=floorf(up);
   float fa=px/pw,fb=px/ph;
   float wing=floorf((column+floorf(102*tone))/broad),deckNo=floorf(floors/storeys);
   float bank=dice(wing+31*tone,deckNo+3),size=dice(wing+61,deckNo+29*tone),blank=float(bank<.16f);
   bool belted=false;
   if(ringed)for(int i=0;i<belts;i++)belted|=x.y>beltLow(i)&&x.y<beltHigh(i);
   bool asleep=!belted&&bank<.32f;
   if(belted){blank=0;wide=.44f;high=.36f;}
   else{wide=fminf(.46f,wide*mix(.62f,1.35f,size));high=fminf(.44f,high*mix(.72f,1.3f,fract(size*17)));}
   bool furnace=belted&&x.y<beltHigh(0);
   float middle=along-.5f,level=up-.5f,open=1-blank,wa=fa,wb=fb,mouth=7.8f,course=13;
   if(furnace){
     float arch=u/mouth;
     column=floorf(arch);floors=floorf((x.y-beltLow(0))/course);
     middle=fract(arch)-.5f;level=fract((x.y-beltLow(0))/course)-.5f;
     wide=.37f*sqrtf(sat(1-ease(.02f,.4f,level)*.75f));high=.36f;wa=px/mouth;wb=px/course;pw=mouth;ph=course;
   }
   float glass=open*opening(middle,wide,wa,level,high,wb);
   float sill=open*opening(middle,wide+.07f,wa,level+high+.05f,.05f,wb),lintel=open*opening(middle,wide+.05f,wa,level-high-.045f,.045f,wb);
   float id=dice(column+53*tone,floors+11),other=fract(id*911);
   float into=fmaxf(.16f,-dot(d,n)),slide=dot(d,across),recess=reveal*ease(.5f,.2f,px)/into;
   float inner=opening(middle+recess*slide/pw,wide,wa,level+recess*d.y/ph,high,wb),jamb=glass*(1-inner);
   float bars=1-.7f*(1-(1-cover(along*(skin==3?5:2),.05f,fa*(skin==3?5:2)))*(1-cover(up*(skin==3?4:2)+.5f,.05f,fb*(skin==3?4:2))));
   float resolved=ease(1.05f,.5f,fa);
   float boarded=float(other<.27f),shattered=float(other>.62f);
   V pane=mix(v(.013f,.017f,.018f),base*(.5f+.35f*float(fract(up*7+id)<.8f)),boarded);
   base=mix(base*(1+.9f*sill-.55f*lintel),mix(pane,rgb(.0045f),shattered),glass);
   base=mix(base,v(.034f,.038f,.038f)*(d.y>0?.5f:1.1f),jamb);
   gloss=mix(gloss,.34f*(1-boarded)*(1-shattered),glass*resolved*(1-jamb));
   float mark=ringed?floorf(97*tone):floorf(97*tone+7.3f*n.x+11.9f*n.z);
   float share=asleep?0:settled(v(x.x,floors*ph,x.z),film,fract(id*37),skin,column,floors,fract(mark*.377f),ease(1.3f,.6f,fb));
   if(belted)share=dice(column/9,floors*3+7)<.24f?.9f:.02f;
   if(furnace)share=other<.82f?1:0;
   float live=float(fract(id*4093)<share),bright=fract(id*179),power=.12f+.55f*bright*bright;
   V hue=dwellingHue(fract(.82f*dice(column/9,floors+31*mark)+.18f*fract(id*613)));
   if(belted){float own=dice(column/9,floors*3+19);power=.05f+.2f*own*own;}
   if(fract(id*263)<.05f)power*=flagging(film,id);
   if(furnace){
     float draught=noise(v(x.x*.06f,.21f*film,x.z*.06f));
     glowing=live>0?hearth(middle*mouth,level*course,2*wide*mouth,2*high*course,slide,d.y,into,id,px,film)*(4.2f*glass*(.3f+1.1f*draught)):rgb(0);
   }else{
     V view=rgb(.52f);
     float a=fract(along+recess*slide/pw)-.5f,b=fract(up+recess*d.y/ph)-.5f;
     if(live>0&&px<.8f)view=mix(view,chamber(sat(a/(2*wide)+.5f),sat(b/(2*high)+.5f),pw*2*wide,ph*2*high,slide,d.y,into,id,px),ease(.8f,.33f,px));
     V single=hue*view*(live*power*mix(1.f,bars,ease(.6f,.2f,px))*(1-.62f*jamb));
     V average=mix(hue,v(1.f,.17f,.04f),.5f)*(.2f*share);
     glowing=mix(average,single,resolved)*(4.f*glass);
   }
 }
 V light=poolLight(x,s.normal,film);
 if(x.y<bed+240){
   V paved=rgb(0);float wet;
   light=light+streetLight(x,n,px,film,paved,wet);
   glowing=glowing+paved;gloss=fmaxf(gloss,.3f*wet);
 }
 if(kind!=HOLLOW)glowing=glowing+sheen(x,s.normal,d,s.wet)*(1-.8f*float(peakOf(glowing)>.05f));
 return glowing+base*light;
}
static __noinline__ __device__ V beams(V o,V d,float reach,float film){
 V sum=rgb(0);
 constexpr float thick=.0012f;
 Craft a=craft(0,film);
 V q=o-a.p;
 float b=dot(d,a.aim),e=dot(a.aim,q),k=dot(d,q),den=fmaxf(.02f,1-b*b);
 float t=fminf(340,fmaxf(0,(e-b*k)/den)),s=b*t-k;
 if(s>=0&&s<=reach){
   V miss=q+d*s-a.aim*t;
   float r=.9f+.045f*t+.0007f*s;
   sum=v(1.f,.07f,.03f)*(.5f*a.level*expf(-1.5f*dot(miss,miss)/(r*r))*ease(340,150,t)*.62f/(r*sqrtf(den))*expf(-thick*s));
 }
 return sum+steamed(o,d,reach,film);
}
}
