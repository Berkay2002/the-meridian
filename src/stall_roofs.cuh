#pragma once
#include "stall_layout.h"

namespace stalls {
static __noinline__ __device__ float cover(float x,float half,float width){return skytower::cover(x,half,width);}
static __noinline__ __device__ float chance(U key){return rnd(key);}
D float cloudy(V p){
 constexpr float cells=1.f/weatherfield::lattice;
 return tex3D<float>(P.noise,p.x*cells,p.y*cells,p.z*cells);
}
D float reachOf(float a,float b){return sqrtf(a*a+b*b);}
D float spread(float px,V d,V n,V axis){
 float into=fmaxf(.07f,-dot(d,n)),along=dot(d,axis);
 return px*sqrtf(1+along*along/(into*into));
}
static __noinline__ __device__ float disc(float r,float radius,float width){
 float full=radius/fmaxf(radius,.7f*width);
 return ease(radius+.6f*width,radius-.6f*width-.0001f,r)*full*full;
}
struct Weave{
 Awning a;
 V down;
 float along,fall,t,bay,across,wide,high,time;
 int part;
};
static __noinline__ __device__ void weave(const V& p,const V& n,const V& d,int part,float px,float shutter,Weave& w){
 int side=p.x>0?1:-1;
 w.a=awning(lotAt(p),side);
 w.part=part;
 w.time=P.time+shutter/48.f;
 V q=p-w.a.shop.p;
 float length=w.a.shop.length;
 w.along=q.z+.5f*length;
 w.t=sat(w.along/length);
 w.bay=length/w.a.bays;
 w.across=w.along/w.bay;
 w.fall=(backEdge-side*q.x)*(slope/reach);
 w.down=unit(v(-side,-.21f,0));
 if(w.part==VALANCE){
   w.down=v(0,-1,0);
   w.fall=slope+w.a.at(w.t,1,0,w.time).y-p.y;
 }
 w.wide=w.part==FLAP?px:spread(px,d,n,v(0,0,1));
 w.high=spread(px,d,n,w.down);
}
__constant__ const float dyes[2][4][2][3]={
 {{{.201f,.041f,.029f},{.337f,.271f,.187f}},{{.037f,.097f,.071f},{.323f,.281f,.203f}},
  {{.041f,.061f,.107f},{.297f,.243f,.163f}},{{.311f,.181f,.061f},{.107f,.067f,.043f}}},
 {{{.073f,.127f,.161f},{.193f,.187f,.151f}},{{.137f,.147f,.079f},{.271f,.211f,.127f}},
  {{.147f,.053f,.043f},{.271f,.217f,.151f}},{{.317f,.267f,.191f},{.187f,.193f,.173f}}}};
D V colour(const float* c){return v(c[0],c[1],c[2]);}
D V dye(const Awning& a,int second){return colour(dyes[a.cover==STRIPED?0:1][a.dye][second]);}
D V accent(float finish){
 return finish<.27f?v(.21f,3.44f,6.51f):finish<.46f?v(6.9f,.33f,.081f):v(6.7f,3.54f,1.34f);
}
static __noinline__ __device__ V fromBelow(V p,V n,const Awning& a){
 V lamp=counterLamp(a.shop,a.side);
 float half=.5f*a.shop.length;
 V q=v(lamp.x,lamp.y,lamp.z+fminf(half-.23f,fmaxf(.23f-half,p.z-lamp.z)))-p;
 float r2=dot(q,q);
 V light=v(1.14f,.594f,.221f)*((14+7*a.shop.finish)*sat(-dot(n,unit(q)))/(.61f+r2));
#pragma unroll 1
 for(int s=-1;s<=1;s+=2){
   V e=a.shop.p+v(-2.78f*a.side,a.shop.top-1.21f,s*(half-.2f))-p;
   float e2=dot(e,e);
   light=light+accent(a.shop.finish)*(.93f*sat(-dot(n,unit(e)))/(.29f+e2));
 }
 return light+v(.077f,.049f,.027f);
}
D float rafterShade(const Weave& w){
 float shut=cover(w.across,.031f/w.bay,(w.wide+.031f)/w.bay);
 return w.part==ROOF?1-.71f*shut:1;
}
struct Patch{float inside,rim;U key;};
D Patch mended(const Weave& w,float share){
 constexpr float width=1.27f,height=1.51f;
 float x=w.along/width+.31f,y=w.fall/height+.17f;
 U key=hash32(w.a.key+U(int(floorf(x)))*7919u+U(int(floorf(y)))*104729u);
 Patch s{0,0,key};
 if(chance(key+1)>share||w.part!=ROOF)return s;
 float turn=.31f*(chance(key+2)-.5f);
 float u=(fract(x)-.5f)*width+.21f*(chance(key+3)-.5f),r=(fract(y)-.5f)*height+.37f*(chance(key+4)-.5f);
 float c=cosf(turn),e=sinf(turn),a=u*c+r*e,b=r*c-u*e;
 float edge=fminf(.07f+.21f*chance(key+5)-fabsf(a),.09f+.27f*chance(key+6)-fabsf(b)),blur=.6f*fmaxf(w.wide,w.high)+.002f;
 s.inside=ease(-blur,blur,edge);
 s.rim=ease(.017f+blur,.003f,fabsf(edge-.011f))*fminf(1,.027f/blur);
 return s;
}
D V cloth(V p,V n,V d,int part,float px,float shutter,V& base,float& gloss){
 Weave w;
 weave(p,n,d,part,px,shutter,w);
 const Awning& a=w.a;
 float pitch=a.shop.length/a.strips,s=w.along/pitch,ws=w.wide/pitch,key=chance(a.key+11)*61;
 float broad=cloudy(v(w.along*.57f,w.fall*.43f,key)),mottle=cloudy(v(w.along*2.3f,w.fall*1.7f,key+9));
 float run=cloudy(v(w.along*7.3f,w.fall*.61f,key+17));
 float threads=(cloudy(v(w.along*47.f,w.fall*2.9f,key))-.5f)*ease(.021f,.007f,w.wide)
              +(cloudy(v(w.along*2.9f,w.fall*47.f,key))-.5f)*ease(.021f,.007f,w.high);
 V one=dye(a,0),two=dye(a,1),tone=one;
 float thin=1;
 if(a.cover==STRIPED){
   float stripe=cover(.5f*s+.25f,.25f,.5f*ws);
   float pin=a.dye==1||a.dye==3?cover(s+.5f,.043f,ws):0;
   tone=mix(one,two,stripe);
   tone=mix(tone,mix(two,one,stripe),.83f*pin);
   float seam=cover(s/4+.125f,.012f/(4*pitch),ws/4);
   tone=tone*(1-.37f*seam);thin-=.41f*seam;
 }else{
   float width=w.bay*.5f,x=w.along/width;
   tone=mix(tone,two,.43f*hash2(x+key,3)*ease(.7f,.2f,w.wide));
   float seam=cover(x,.023f/width,w.wide/width);
   tone=tone*(1-.53f*seam);thin-=.47f*seam;
 }
 Patch sewn=mended(w,a.cover==TARPAULIN?.13f:.07f);
 if(sewn.inside>0){
   V scrap=mix(two,one,chance(sewn.key+7))*.71f;
   tone=mix(tone,scrap,sewn.inside);thin-=.37f*sewn.inside;
 }
 tone=tone*(1-.47f*sewn.rim);
 float sun=ease(.43f,.71f,broad)*.31f+.17f*ease(1.9f,.2f,w.fall);
 tone=mix(tone,rgb(dot(tone,v(.27f,.61f,.12f)))*1.21f+v(.047f,.041f,.031f),sat(sun));
 float grime=sat(ease(.49f,.77f,run)*(.29f+.71f*ease(1.1f,5.1f,w.fall))+.67f*ease(.53f,.71f,.7f*mottle+.3f*broad));
 tone=mix(tone,tone*.43f+v(.017f,.014f,.011f),.61f*grime);
 float low=a.slack(w.t);
 float soaked=w.part==ROOF?.61f*broad+.27f*mottle+.17f*low*ease(2.3f,4.9f,w.fall)+.21f*ease(5.1f,6.f,w.fall):.41f+.31f*mottle;
 float damp=ease(.59f,.67f,soaked);
 tone=tone*(1-.37f*damp);
 gloss=.041f+.141f*damp;
 float edge=w.part==VALANCE?slope+a.drop(w.t)-w.fall:slope-w.fall;
 if(w.part!=FLAP){
   float hem=ease(.047f+.5f*w.high,.033f-.3f*w.high,edge)*fminf(1,.05f/w.high);
   V tape=w.part==VALANCE&&a.cover==STRIPED?(a.dye==3?one:two)*.83f:tone*.71f;
   tone=mix(tone,tape,hem);thin-=.46f*hem;
 }
 if(w.part==ROOF){
   float hole=2*pitch,u=(fract(w.along/hole)-.5f)*hole,r=reachOf(u,edge-.081f),soft=fmaxf(w.wide,w.high);
   float ring=disc(r,.029f,soft);
   tone=mix(tone,v(.431f,.267f,.109f),ring);
   gloss+=.1f*ring;
   tone=tone*(1+.23f*cover(w.across,.017f/w.bay,w.wide/w.bay));
 }
 base=tone*(.83f+.31f*mottle+.41f*threads);
 float below=n.y>0||w.part!=ROOF?1.f:.31f;
 float body=a.cover==STRIPED?.253f:.171f;
 V dyed=v(sqrtf(tone.x),sqrtf(tone.y),sqrtf(tone.z))*tone*1.43f;
 return dyed*fromBelow(p,n,a)*(below*body*fmaxf(.19f,thin)*rafterShade(w)*(.81f+.37f*mottle+.53f*threads));
}
struct Ripple{float along,fall,warp,amount;};
__constant__ const Ripple ripples[5]={{0,.7f,.3f,.37f},{5.1f,1.3f,1,.137f},{9.7f,-2.1f,1.7f,.113f},{3.1f,7.9f,2.1f,.183f},{-13.3f,11.1f,2.9f,.147f}};
D V folds(V p,V n,V d,int part,float px,float shutter){
 Weave w;
 weave(p,n,d,part,px,shutter,w);
 if(part==FLAP)return n;
 float key=chance(w.a.key+23)*41;
 float near=(w.across-roundf(w.across))*w.bay,rise=slope-w.fall;
 float warp=5.3f*cloudy(v(w.along*.83f,w.fall*.71f,key)),coarse=fmaxf(w.wide,w.high);
 float sa=0,sb=0,loose=1;
 int first=0,last=1;
 if(w.part!=VALANCE){
   float r=reachOf(near,rise)+.05f,turn=atan2f(near,rise);
   float pull=.33f*ease(.09f,.31f,r)*expf(-1.07f*r)*cosf(turn*17+key+1.3f*warp)*ease(.47f,.16f,coarse*17/(6.3f*r));
   sa=pull*rise/r;sb=pull*near/r;
   loose=.4f+.6f*w.a.slack(w.t);
   first=1;last=w.a.cover==TARPAULIN?5:3;
 }
#pragma unroll 1
 for(int k=first;k<last;k++){
   Ripple c=ripples[k];
   float ka=k?c.along:2*PI*w.a.strips/w.a.shop.length,total=fabsf(ka)+fabsf(c.fall);
   float turn=ka*w.along+c.fall*w.fall+c.warp*warp+k*key;
   float push=c.amount*(k<3?loose:1.f)*cosf(turn)*ease(.47f,.16f,coarse*fmaxf(fabsf(ka),fabsf(c.fall))/(2*PI))/total;
   sa+=push*ka;sb+=push*c.fall;
 }
 float s=w.part==VALANCE||n.y>0?1.f:-1.f;
 return unit(n-v(0,0,s*sa)-w.down*(s*sb));
}
D V timber(V p,V n,V d,float seed,float px,V& base,float& gloss){
 float key=seed*97,fine=ease(.03f,.009f,fabsf(n.y)<.5f?px:spread(px,d,n,v(1,0,0)));
 float vein=cloudy(v(p.x*31,p.y*31,p.z*1.7f+key)),ring=cloudy(v(p.x*7.1f,p.y*7.1f,p.z*.83f+key));
 float broad=cloudy(p*v(.71f,.31f,.71f)+v(0,key*.01f,0));
 V aged=mix(v(.079f,.073f,.067f),v(.241f,.219f,.189f),seed);
 V bare=mix(v(.147f,.097f,.061f),v(.203f,.181f,.157f),fract(seed*7));
 base=mix(aged,bare,.61f*ease(.39f,.71f,ring))*(1+.67f*(vein-.5f)*fine);
 float moss=ease(.61f,.77f,.57f*broad+.43f*ring),damp=ease(.49f,.71f,broad);
 base=mix(base,v(.047f,.061f,.029f),.47f*moss)*(1-.37f*damp);
 gloss=.047f+.129f*damp;
 return rgb(0);
}
D V iron(V p,V d,float seed,float px,V& base,float& gloss){
 int kind=int(seed);
 float tone=fract(seed)*1.0417f-.0208f;
 Awning a=awning(lotAt(p),p.x>0?1:-1);
 V q=p-a.shop.p;
 float x=q.x*a.side,wide=spread(px,d,v(0,1,0),v(0,0,1)),high=spread(px,d,v(0,1,0),v(1,0,0));
 float key=tone*53,broad=cloudy(v(p.x*.83f,key,p.z*1.31f)),mottle=cloudy(v(p.x*3.7f,key,p.z*4.9f));
 float row=(x+3.1f)/1.7f,from=(1-fract(row+.03f))*1.7f;
 float third=q.z/(2*wave),column=(fract(third+.375f)-.5f)*2*wave;
 float bleed=ease(.071f,.017f,fabsf(column))*ease(.71f,.05f,from)*ease(.31f,.1f,wide);
 float rust=.57f*broad+.46f*mottle+(kind==RUSTED?.21f:0)+.17f*bleed+.09f*ease(-2.7f,-3.4f,x);
 float eaten=ease(.63f,.74f,rust);
 V metal=v(.263f,.281f,.287f)*(.73f+.51f*tone);
 gloss=.187f;
 if(kind==PAINTED){
   metal=tone<.4f?v(.071f,.131f,.121f):tone<.7f?v(.207f,.061f,.037f):v(.129f,.147f,.163f);
   metal=mix(metal,v(.243f,.237f,.221f),.71f*ease(.57f,.66f,mottle));
   gloss=.151f;
 }
 V light=rgb(0);
 if(kind==FIBREGLASS){
   metal=v(.337f,.319f,.217f)*(.71f+.41f*broad);
   light=v(1.09f,.87f,.51f)*fromBelow(p,v(0,1,0),a)*(.079f*(.61f+.57f*mottle)*(1-.61f*eaten));
   eaten*=.47f;
 }
 base=mix(metal*(.79f+.37f*mottle),mix(v(.157f,.071f,.031f),v(.089f,.041f,.025f),mottle),.89f*eaten);
 float valley=cover(q.z/wave+.25f,.27f,wide/wave);
 base=base*(1-.27f*ease(.53f,.71f,broad))*(1.13f-.43f*valley);
 gloss*=1-.67f*eaten;
 float lap=ease(.05f,.011f,fabsf(x+.52f))*fminf(1,.06f/high);
 base=base*(1-.43f*lap);
 return light;
}
struct Finish{float low[3],high[3],gloss,worn,rough;};
__constant__ const Finish finishes[8]={
 {{.143f,.083f,.043f},{.323f,.223f,.127f},.07f,0,.53f},
 {{.063f,.127f,.159f},{.371f,.347f,.281f},.19f,.79f,.11f},
 {{.291f,.211f,.121f},{.291f,.211f,.121f},.07f,0,.71f},
 {{.011f,.017f,.019f},{.011f,.017f,.019f},1.31f,0,0},
 {{.231f,.071f,.043f},{.061f,.113f,.149f},.07f,0,.23f},
 {{.017f,.018f,.019f},{.061f,.039f,.029f},.13f,0,.1f},
 {{.193f,.207f,.211f},{.317f,.329f,.327f},.18f,.71f,.23f},
 {{.127f,.067f,.047f},{.183f,.131f,.097f},.07f,0,.47f}};
D V wares(V p,float seed,V& base,float& gloss){
 const Finish& c=finishes[int(seed)];
 float tone=(fract(seed)-.02f)/.96f,mottle=cloudy(p*3.1f),grain=cloudy(p*v(17.f,29.f,17.f));
 if(int(seed)==FOLDED)tone=ease(.37f,.71f,tone);
 float worn=c.worn*ease(.55f,.73f,.63f*mottle+.37f*grain);
 base=mix(colour(c.low),colour(c.high),tone)*(.79f+.41f*mottle+c.rough*(grain-.5f));
 base=mix(base,v(.099f,.051f,.027f),worn);
 gloss=c.gloss;
 return rgb(0);
}
static __noinline__ __device__ V finish(V p,V n,V d,U mat,float seed,float px,float shutter,V& base,float& gloss){
 switch(mat){
 case STALL_CLOTH:return cloth(p,n,d,int(seed),px,shutter,base,gloss);
 case STALL_PLANK:return timber(p,n,d,seed,px,base,gloss);
 case STALL_IRON:return iron(p,d,seed,px,base,gloss);
 default:return wares(p,seed,base,gloss);
 }
}
static __noinline__ __device__ V relief(V p,V n,V d,U mat,float seed,float px,float shutter){
 if(mat==STALL_CLOTH)return folds(p,n,d,int(seed),px,shutter);
 if(mat==STALL_IRON&&n.y>.3f){
   V flat=unit(v(p.x>0?-roofPitch:roofPitch,1,0));
   return unit(mix(flat,n,ease(.61f,.27f,spread(px,d,flat,v(0,0,1))/wave)));
 }
 return n;
}
}
