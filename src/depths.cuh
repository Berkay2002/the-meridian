#pragma once
#include "cavern.cuh"
#include "depths_cloth.h"

namespace depths {
D float sunken(float y){return ease(-14,-44,y);}
D V chilled(V base,float y){
 V cold=v(.8f,1.f,.95f)*dot(base,v(.3f,.5f,.2f));
 return mix(base,mix(base,cold,.8f)*.46f,sunken(y));
}
struct Skin{V base,glow,normal;float gloss,wet;};
D float clock(float shutter){return P.film+shutter/48.f;}
D float peak(V c){return fmaxf(c.x,fmaxf(c.y,c.z));}
static __noinline__ __device__ Light lantern(int i,float t){return lampAt(i,t);}
static __noinline__ __device__ V scatter(U seed){
 float a=2*PI*rnd(seed),y=2*rnd(seed+1)-1,r=sqrtf(sat(1-y*y));
 return v(cosf(a)*r,y,sinf(a)*r);
}
static __noinline__ __device__ V lampFace(float seed,float t){
 int i=int(seed*16);
 constexpr float scale[]={0,.62f,.17f,.72f,0,.5f,.16f,.62f,.05f,.0006f,.005f,.005f,0,.05f,.002f,.004f};
 if(i<0||i>=FLOOD)return rgb(0);
 V hue=lantern(i,t).hue*scale[i];
 return hue;
}
static __noinline__ __device__ float soft(V p){
 V c=v(floorf(p.x-.5f),floorf(p.y-.5f),floorf(p.z-.5f)),f=p-c-rgb(.5f);
 return noise(c+rgb(.5f)+f*f*(rgb(3)-f*2));
}
D V turned(V p){return v(.36f*p.x+.48f*p.y-.8f*p.z,-.8f*p.x+.6f*p.y,.48f*p.x+.64f*p.y+.6f*p.z);}
static __noinline__ __device__ float mottled(V p){
 V a=turned(p),b=v(.6f*p.x+.8f*p.z,.64f*p.x+.6f*p.y-.48f*p.z,-.48f*p.x+.8f*p.y+.36f*p.z);
 return sat(.5f+.74f*(soft(a*1.09f)+soft(b*.93f+rgb(19.4f))-1));
}
static __noinline__ __device__ V burn(V o,V d,float reach,U seed,float t){
 constexpr float wide=.52f,tall=1.25f;
 constexpr int steps=16;
 V b=barrel()-v(0,.16f,0),q=o-b;
 float a=d.x*d.x+d.z*d.z,h=q.x*d.x+q.z*d.z,c=q.x*q.x+q.z*q.z-wide*wide,root=h*h-a*c;
 if(a<1e-7f||root<=0)return rgb(0);
 root=sqrtf(root);
 float s0=fmaxf(0,(-h-root)/a),s1=fminf(reach,(-h+root)/a);
 if(fabsf(d.y)>1e-5f){
   float y0=-q.y/d.y,y1=(tall-q.y)/d.y;
   s0=fmaxf(s0,fminf(y0,y1));s1=fminf(s1,fmaxf(y0,y1));
 }
 if(s1<=s0)return rgb(0);
 V sum=rgb(0);
 float step=(s1-s0)/steps;
 for(int i=0;i<steps;i++){
   V p=q+d*(s0+(i+rnd(seed+i))*step);
   float up=p.y/tall,loose=up*(.4f+.6f*up);
   float x=p.x+loose*(.9f*noise(v(p.x*2.1f+5,p.y*2.3f-2.9f*t,p.z*2.1f))-.45f+.13f*sinf(1.7f*t));
   float z=p.z+loose*(.9f*noise(v(p.x*2.1f+17,p.y*2.3f-2.9f*t,p.z*2.1f+3))-.45f+.1f*sinf(1.3f*t+1));
   float r=sqrtf(x*x+z*z)/.29f;
   float tongue=.62f*noise(v(x*7.3f+2,p.y*2.7f-4.3f*t,z*7.3f))+.38f*noise(v(x*15.f,p.y*5.6f-7.1f*t,z*15.f+9));
   float core=.62f+1.05f*(tongue-.5f)*(.5f+1.6f*up)-1.02f*up*(.55f+.55f*r)-.5f*r*r*r;
   float body=ease(.0f,.34f,core)*ease(0,.06f,up);
   sum=sum+mix(v(1.f,.2f,.018f),v(1.f,.56f,.16f),ease(.12f,.5f,core))*(body*(.35f+1.1f*sat(core)));
 }
 return sum*(step*16.f*fireLevel(t));
}
struct Plane{V a,b;float u,w,wu,ww;};
struct Cut{float high,joint,pick,gone,deep;};
D Plane laid(V x,V n,V d,float px){
 V a=fabsf(n.y)>.62f?unit(v(1-n.x*n.x,-n.x*n.y,-n.x*n.z)):unit(v(n.z,0,-n.x)),b=cross(n,a);
 float into=fmaxf(.1f,-dot(d,n)),p=dot(d,a)/into,q=dot(d,b)/into;
 return {a,b,dot(x,a),dot(x,b),px*sqrtf(1+p*p),px*sqrtf(1+q*q)};
}
D float kept(float cell,float px){return ease(cell,.3f*cell,px);}
static __noinline__ __device__ float seam(float x,float half,float width){return cavern::cover(x,half,width);}
static __noinline__ __device__ float crack(V x,float px){
 float open=fabsf(noise(x*1.15f+rgb(3))-.5f+.05f*(noise(x*7.3f)-.5f));
 return ease(.004f+2*px,.001f,open)*ease(.47f,.6f,noise(x*.83f+rgb(50)))*ease(.02f,.004f,px);
}
static __noinline__ __device__ Cut courses(float u,float w,float wu,float ww,float along,float tall,float mortar,float bond){
 float b=w/tall,a=u/along+bond*fract(floorf(b)*.5f);
 Cut c{};
 c.joint=fmaxf(seam(a,mortar/along,wu/along),seam(b,mortar/tall,ww/tall));
 c.pick=mix(.5f,hash2(a,b),kept(tall,fmaxf(wu,ww)));
 return c;
}
static __noinline__ __device__ Cut carve(U m,V x,float u,float w,float wu,float ww,float seed,bool flat){
 float px=fmaxf(wu,ww),edge=.007f+.6f*px,grain=kept(.022f,px)*(noise(turned(x)*47)-.5f);
 Cut c{};c.pick=.5f;
 if(m==DEEP_BRICK||m==DEEP_PLASTER)c=courses(u,w,wu,ww,.236f,.081f,.005f,1);
 else if(m==DEEP_TILE||m==DEEP_PLATE||(m==DEEP_STONE&&!flat)){
   bool tile=m==DEEP_TILE,plate=m==DEEP_PLATE;
   c=courses(u,w,wu,ww,tile?.152f:plate?1.41f:1.22f,tile?.152f:plate?1.06f:.61f,tile?.002f:plate?.0025f:.0034f,0);
 }
 if(m==DEEP_BRICK){
   float rot=noise(x*v(1.3f,1.7f,1.3f)+rgb(40));
   c.gone=float(c.pick<.012f+.4f*ease(.62f,.84f,rot))*(1-c.joint);
   c.high=(1-c.gone)*(.005f*(fract(c.pick*37)-.5f)-mix(.005f,.015f,ease(.4f,.7f,rot))*c.joint)-.05f*c.gone+.0034f*grain;
 }else if(m==DEEP_TILE){
   c.gone=float(c.pick<.05f+.9f*ease(.5f,.66f,noise(x*1.1f+rgb(40))))*(1-c.joint);
   c.high=(1-c.gone)*(.0016f*(fract(c.pick*37)-.5f)*fract(u/.152f)-.0015f*c.joint)-.009f*c.gone+.004f*c.gone*grain;
 }else if(m==DEEP_PLASTER){
   float peel=.5f*noise(x*1.6f)+.3f*noise(x*4.3f+rgb(9))+.2f*mix(.5f,noise(x*13.f),kept(.07f,px))+.07f*ease(ground+2.2f,ground+.2f,x.y);
   c.gone=ease(.57f-edge,.57f+edge,peel);c.deep=ease(.65f-edge,.65f+edge,peel);
   c.joint=mix(crack(x,px),c.joint,c.deep);
   c.high=-.004f*c.gone-.015f*c.deep-mix(.004f,.006f,c.deep)*c.joint+(.0014f+.003f*c.gone)*grain;
 }else if(m==DEEP_STONE){
   if(!flat){
     float board=w/.135f,p=(fract(u/.61f)-.5f)*.61f,q=(fract(w/.61f)-.5f)*.61f;
     c.pick=mix(.5f,hash2(u/1.22f,board),kept(.135f,px));
     c.deep=ease(.017f+px,.011f,sqrtf(p*p+q*q))*kept(.06f,px);
     c.joint=fmaxf(c.joint,.55f*seam(board,.022f,ww/.135f));
     c.high=.0045f*c.pick-.004f*c.joint-.02f*c.deep;
   }
   c.gone=ease(.67f-edge,.67f+edge,.62f*noise(x*1.3f+rgb(23))+.38f*noise(x*7.1f)+.16f*grain);
   c.high+=-.013f*c.gone+(.002f+.009f*c.gone)*grain;
 }else if(m==DEEP_RUBBLE){
   c.pick=mix(.5f,noise(turned(x)*71),kept(.014f,px));
   c.high=.024f*noise(x*5.3f)+.009f*noise(x*17.f)+.005f*grain;
 }else if(m==DEEP_PAVING){
   c.gone=noise(x*v(2.3f,.4f,1.9f)+rgb(7));
   c.pick=ease(.6f,.76f,noise(turned(x)*61))*kept(.017f,px);
   c.joint=crack(x+rgb(70),px);
   c.high=.007f*c.gone-.003f*c.pick-.006f*c.joint+.0022f*grain;
 }else if(m==DEEP_TIMBER){
   bool stands=seed>=1;
   float along=stands?w:u,across=stands?u:w,wide=stands?wu:ww,bend=noise(v(along*.8f,across*5,9*seed));
   c.pick=mix(.5f,noise(v(along*1.3f,across*64+3*bend,31*seed)),kept(.016f,wide));
   c.joint=ease(.68f,.8f,noise(v(along*.9f,across*39+3*bend,57*seed)))*kept(.024f,wide);
   float p=(fract(along/.62f)-.5f)*.62f,q=(fract(across/.107f)-.5f)*.107f;
   c.deep=ease(.007f+px,.004f,sqrtf(p*p+q*q))*kept(.03f,px);
   c.high=.0016f*c.pick-.005f*c.joint+.0016f*c.deep;
 }else if(m==DEEP_PLATE){
   float p=fabsf(fract(u/1.41f+.5f)-.5f)*1.41f-.048f,q=fabsf(fract(w/1.06f+.5f)-.5f)*1.06f-.048f;
   float i=(fract(w/.094f)-.5f)*.094f,j=(fract(u/.094f)-.5f)*.094f,rr=fminf(p*p+i*i,q*q+j*j);
   c.deep=ease(.0155f+.5f*px,.0135f-.5f*px,sqrtf(rr))*kept(.05f,px);
   c.high=.008f*sqrtf(sat(1-rr*4200))*c.deep-.004f*c.joint+.01f*noise(x*2.3f)+.0008f*grain;
 }else if(m==DEEP_RAG)c.high=.008f*noise(v(x.x,.3f*x.y,x.z)*13)+.002f*grain;
 else if(m==DEEP_SUIT)c.high=.006f*noise(x*v(11,6,11));
 else c.high=(m==DEEP_FLESH?.0009f:m==DEEP_SHEET?.0014f:m==DEEP_ARMOUR?.0006f:.002f)*grain;
 return c;
}
static __noinline__ __device__ float streaks(float u,float w,float px){
 constexpr float pitch=.58f;
 float cell=floorf(u/pitch),id=hash2(cell,3),own=fract(id*311),reach=1.6f+3.4f*own,fall=1-fract(w/reach+7*own);
 float aside=(fract(u/pitch)-.5f-.5f*(own-.5f))*pitch+.05f*(noise(v(cell*3.1f,w*1.9f,3))-.5f),half=mix(.13f,.03f,fall)*(.6f+own);
 float drip=float(id>.6f)*ease(half+px,0,fabsf(aside))*ease(0,.03f,fall)*ease(1,.3f,fall);
 float veil=.62f*mix(.5f,noise(v(u*4.3f,w*.21f,3)),kept(.23f,px))+.38f*mix(.5f,noise(v(u*15.f,w*.47f,8)),kept(.066f,px));
 return fmaxf(ease(.5f,.78f,veil),mix(.08f,drip,kept(.2f,px)));
}
D float stroke(float a,float b,float glyph){
 if(glyph<.5f)a=1-a;
 bool ink=a>.14f&&a<.86f&&b>.1f&&b<.9f&&((a<.28f&&b>.24f)||(b<.27f&&glyph>.21f)||(b>.72f&&glyph<.71f)||
   (fabsf(a-.9f*b)<.1f&&glyph<.36f)||(fabsf(b-.52f)<.065f&&glyph>.44f));
 return ink&&glyph>.12f?1.f:0.f;
}
constexpr float waterline=ground+.07f;
static __noinline__ __device__ Skin pool(V x,V n,float t,float px){
 Skin s;s.glow=rgb(0);s.gloss=1;
 V ring=rgb(0);
 ROLLED
 for(int k=0;k<2;k++){
   float rate=.27f+.07f*k,a=x.x*.52f+k*.5f,b=x.z*.52f+k*.37f,phase=t*rate+hash2(a,b+97*k),age=fract(phase);
   U key=U(int(floorf(a))*331+int(floorf(b))*17+k*97+int(floorf(phase))*1013);
   V q=v(fract(a)-.3f-.4f*rnd(key),0,fract(b)-.3f-.4f*rnd(key+1))*1.92f;
   float r=len(q),front=r-.95f*age;
   ring=ring+q/(r+.03f)*(sinf(front*52)*expf(-front*front*120)*(1-age)*(1-age)*ease(.72f,.45f,r)*float(rnd(key+2)<.7f));
 }
 V drift=v(noise(v(x.x*1.6f,.11f*t,x.z*1.6f))-.5f,0,noise(v(x.x*1.6f+37,.11f*t,x.z*1.6f))-.5f);
 s.normal=n.y>.9f?unit(n+ring*(.075f*ease(.06f,.02f,px))+drift*.022f):n;
 V q=v(x.x+.5f*drift.x,.013f*t,x.z+.5f*drift.z);
 float raft=ease(.52f,.74f,noise(q*v(.61f,1,.29f)+rgb(5))),swirl=ease(.42f,.7f,.6f*noise(q*v(2.3f,1,.9f)+rgb(12))+.4f*noise(q*v(7.1f,1,2.9f)+rgb(31)));
 float speck=mix(.16f,ease(.66f,.74f,noise(q*v(39,1,39))),kept(.026f,px));
 float dirt=sat(swirl*(.25f*raft+speck*(.75f*raft+.3f)));
 s.base=mix(v(.0058f,.0075f,.0062f),v(.034f,.039f,.036f),dirt);
 s.wet=1-.7f*dirt;
 return s;
}
static __noinline__ __device__ Skin surfaceAt(V x,V n,V d,Face f,float px,float shutter){
 Skin s;s.glow=rgb(0);s.wet=0;s.gloss=.12f;s.normal=n;
 float t=clock(shutter),seed=f.seed;
 U m=f.mat;
 if(cavern::surface(m)){s.glow=cavern::finish(x,n,d,f,px,t,s.base,s.gloss);s.wet=ease(.5f,.8f,s.gloss);return s;}
 if(m==DEEP_LAMP){s.base=rgb(.3f);s.glow=lampFace(seed,t);return s;}
 if(m==DEEP_FIRE){s.base=rgb(.02f);s.glow=v(5.2f,1.35f,.2f)*ease(2.9f,.4f,x.y-barrel().y);return s;}
 if(m==DEEP_SHADE){s.base=rgb(.016f);return s;}
 if(m==DEEP_WATER)return pool(x,n,t,px/fmaxf(.05f,-dot(n,d)));
 if(m==DEEP_VISOR){s.base=rgb(.004f);s.gloss=1;return s;}
 bool flat=fabsf(n.y)>.62f,clothed=m==DEEP_RAG||m==DEEP_FLESH||m==DEEP_SUIT||m==DEEP_ARMOUR;
 Plane g=laid(x,n,d,px);
 float spread=fmaxf(g.wu,g.ww);
 Cut c=carve(m,x,g.u,g.w,g.wu,g.ww,seed,flat);
 float broad=mottled(x*v(.31f,.23f,.31f)),mid=mottled(x*1.73f),fine=mix(.5f,soft(turned(x)*9.7f),kept(.1f,px)),grit=mix(.5f,soft(turned(x)*37),kept(.027f,px));
 float run=flat||clothed?0:streaks(g.u,g.w,g.wu);
 float over=x.y-waterline,rise=over-.9f*(mid-.5f);
 float damp=ease(1.5f,.2f,rise),slime=ease(.5f,.16f,rise),lap=ease(.026f,.002f,over-.03f*(fine-.5f));
 float stain=sat(.6f*run*ease(.3f,.6f,broad)+.6f*ease(.46f,.74f,.7f*broad+.3f*mid));
 if(m==DEEP_BRICK){
   V clay=mix(v(.088f,.052f,.044f),v(.205f,.118f,.09f),.5f*fract(c.pick*13)+.3f*fine+.2f*seed);
   clay=mix(clay,v(.026f,.025f,.026f),float(c.pick>.9f)*.85f);
   s.base=mix(clay*(.74f+.52f*grit),v(.13f,.125f,.112f)*(.55f+.6f*fine),c.joint);
   float salt=ease(.56f,.74f,mid)*ease(.62f,.4f,broad);
   s.base=mix(s.base,v(.25f,.25f,.24f),.4f*salt*fine)*(1-.86f*c.gone);
   s.gloss=.1f;
 }else if(m==DEEP_PLASTER){
   float pick=fract(seed*5.3f);
   V paint=pick<.24f?v(.182f,.163f,.112f):pick<.46f?v(.094f,.143f,.121f):pick<.66f?v(.106f,.128f,.142f):pick<.84f?v(.166f,.108f,.092f):v(.198f,.194f,.172f);
   V coat=v(.155f,.153f,.142f)*(.62f+.7f*grit),wall=mix(mix(v(.088f,.052f,.044f),v(.19f,.11f,.085f),fract(c.pick*13)),v(.12f,.117f,.105f),c.joint)*(.75f+.5f*grit);
   s.base=mix(paint*(.8f+.25f*fine+.12f*grit)*(1-.35f*ease(.5f,.7f,mid)),mix(coat,wall,c.deep),c.gone);
   s.base=s.base*(1-.75f*c.joint*(1-c.deep));
   s.gloss=mix(.17f,.08f,c.gone);
 }else if(m==DEEP_STONE){
   s.base=mix(v(.118f,.121f,.118f),v(.212f,.208f,.19f),.35f*seed+.35f*c.pick+.3f*fine)*(.78f+.44f*grit);
   s.base=mix(s.base,v(.112f,.111f,.106f)*(.35f+1.3f*grit),c.gone)*(1-.55f*c.joint)*(1-.85f*c.deep);
   s.gloss=.13f;
 }else if(m==DEEP_RUBBLE){
   s.base=mix(v(.072f,.074f,.073f),v(.178f,.174f,.16f),.4f*seed+.3f*fine+.3f*grit);
   s.base=mix(s.base,v(.24f,.235f,.22f),.55f*ease(.6f,.78f,c.pick))*(1-.5f*ease(.36f,.2f,c.pick));
   s.gloss=.08f;
 }else if(m==DEEP_IRON||m==DEEP_PLATE||m==DEEP_SHEET||m==DEEP_ARMOUR){
   float rust=.34f*mid+.24f*fine+.2f*grit+.2f*run+.14f*damp+.05f*(seed-.5f);
   V metal=v(.056f,.06f,.063f),flake=mix(v(.056f,.033f,.026f),v(.17f,.088f,.052f),.55f*fine+.45f*grit);
   float cover=ease(.44f,.56f,rust);
   s.gloss=.3f;
   if(m==DEEP_PLATE){
     float pick=fract(seed*7.1f);
     metal=(pick<.3f?v(.052f,.083f,.081f):pick<.52f?v(.104f,.092f,.07f):v(.074f,.08f,.084f))*(1-.72f*c.joint+.35f*c.deep);
     cover=sat(cover+.55f*fmaxf(c.joint,c.deep*fine));
   }else if(m==DEEP_SHEET){
     V q=turned(x)*29;
     float pick=fract(seed*3.7f),leaf=mix(.5f,hash2(q.x+57*floorf(q.y),q.z),kept(.035f,px));
     metal=(pick<.55f?v(.132f,.143f,.146f):pick<.8f?v(.066f,.105f,.112f):v(.145f,.084f,.058f))*(.84f+.32f*leaf);
     cover=ease(.47f,.58f,rust);
   }else if(m==DEEP_ARMOUR){
     metal=mix(v(.047f,.052f,.057f),v(.15f,.158f,.162f),.3f*ease(.66f,.76f,grit));cover=ease(.62f,.8f,rust)*.5f;s.gloss=.5f;
   }
   s.base=mix(metal*(.78f+.4f*fine),flake,cover);
   s.gloss*=1-.72f*cover;
 }else if(m==DEEP_TIMBER){
   s.base=mix(v(.05f,.047f,.043f),v(.142f,.13f,.112f),.42f*fract(seed)+.4f*c.pick+.18f*fine);
   s.base=mix(s.base,v(.075f,.036f,.024f),.8f*c.deep)*(1-.75f*c.joint);
   s.gloss=.1f;
 }else if(m==DEEP_TILE){
   bool dark=fract(.5f*(floorf(g.u/.152f)+floorf(g.w/.152f)))>.25f;
   V glaze=mix(v(.082f,.085f,.074f),dark?v(.049f,.064f,.062f):v(.108f,.11f,.099f),kept(.15f,px))*(.78f+.44f*fract(c.pick*13));
   s.base=mix(glaze*(1-.6f*ease(.42f,.66f,.6f*mid+.4f*fine)),v(.092f,.09f,.082f)*(.5f+.9f*grit),c.gone)*(1-.65f*c.joint);
   s.gloss=mix(.42f,.08f,fmaxf(c.gone,ease(.42f,.66f,.6f*mid+.4f*fine)));
 }else if(m==DEEP_CABLE){s.base=rgb(.021f)*(.7f+.6f*fine);s.gloss=.3f;}
 else if(m==DEEP_GLASS){s.base=v(.028f,.034f,.031f)*(.5f+broad);s.gloss=.72f*(1-.5f*mid);}
 else if(m==DEEP_PAVING){
   s.base=mix(v(.088f,.092f,.09f),v(.215f,.211f,.194f),.45f*fract(seed)+.35f*mid+.2f*fine)*(.66f+.68f*grit);
   s.base=s.base*(1-.6f*c.pick)*(1-.8f*c.joint);
   float silt=ease(.52f,.36f,c.gone+.12f*(fine-.5f)),film=ease(.44f,.34f,c.gone)*ease(.4f,.56f,broad+.2f*(mid-.5f));
   s.base=mix(s.base,v(.036f,.04f,.035f),.6f*silt);
   s.gloss=.13f;s.wet=film;
 }else if(m==DEEP_LIVERY){
   V enamel=seed<.5f?(x.y>-45.1f?v(.33f,.285f,.18f):v(.03f,.094f,.09f)):v(.055f,.029f,.022f);
   float chip=ease(.57f,.6f,.55f*mid+.35f*fine+.15f*run);
   s.base=mix(enamel*(.62f+.5f*fine),v(.105f,.042f,.018f)*(.6f+.8f*grit),chip);
   s.gloss=.46f*(1-chip);
 }else if(m==DEEP_SIGN){
   float u=fabsf(n.x)>fabsf(n.z)?x.z:x.x,a=u*(seed>.5f?1.24f:3.1f)+3,b=(seed>.5f?(x.y+34.31f)*1.1f+.5f:x.y*2.9f);
   float cell=hash2(a,floorf(b)+13*seed);
   float ink=(b>=0&&b<1)||seed<=.5f?stroke(fract(a),fract(b),cell):0;
   float lost=ease(.52f,.57f,.55f*mid+.4f*fine+.2f*run);
   V board=seed>.5f?v(.03f,.07f,.066f):v(.25f,.235f,.19f),letter=seed>.5f?v(.39f,.29f,.12f):v(.19f,.028f,.018f);
   s.base=mix(mix(board,letter,ink)*(.65f+.5f*fine),v(.09f,.04f,.02f),lost);s.gloss=.3f*(1-lost);
 }else if(m==DEEP_RAG){
   float rim=1-fabsf(dot(n,d)),fuzz=rim*rim*rim;
   float crease=mix(.5f,mottled(v(x.x,.34f*x.y,x.z)*17.f),kept(.06f,px)),thread=mix(.5f,noise(x*v(340,150,340)),ease(.006f,.0015f,px));
   if(seed<hairSeed){
     V dye=seed<.22f?v(.049f,.045f,.039f):seed<.42f?v(.098f,.073f,.045f):seed<.58f?v(.044f,.058f,.056f):seed<.72f?v(.094f,.038f,.026f):seed<.86f?v(.073f,.074f,.066f):v(.137f,.121f,.089f);
     float worn=ease(.5f,.8f,.6f*crease+.4f*fine),soot=ease(.44f,.74f,.5f*broad+.3f*mid+.2f*crease);
     s.base=mix(dye,rgb(.27f*(dye.x+dye.y+dye.z))+dye*.55f,.45f*worn)*(1-.38f*soot);
     s.base=s.base*(.76f+.28f*fine+.4f*thread)*(1+1.15f*fuzz);
   }else if(seed<linenSeed){
     s.base=mix(v(.028f,.021f,.016f),v(.31f,.29f,.25f),seed-hairSeed)*(.5f+.7f*crease)*(1+.6f*fuzz);
   }else if(seed<leatherSeed){
     s.base=mix(v(.13f,.1f,.066f),v(.27f,.235f,.175f),seed-linenSeed)*(.45f+.45f*fine+.4f*thread)*(1-.5f*ease(.48f,.66f,crease))*(1+.6f*fuzz);
   }else{
     s.base=mix(v(.022f,.017f,.013f),v(.085f,.052f,.03f),seed-leatherSeed)*(.5f+.6f*fine+.35f*crease);
   }
   s.gloss=seed<leatherSeed?.05f:.3f;
 }else if(m==DEEP_FLESH){
   if(seed<eyeWhite-.03f){
     float dirt=ease(.44f,.7f,.45f*mottled(x*23.f)+.35f*fine+.2f*grit);
     s.base=mix(v(.135f,.061f,.036f),v(.42f,.255f,.175f),seed)*(.7f+.36f*fine+.2f*(grit-.5f));
     s.base=mix(s.base,s.base*v(.34f,.29f,.26f),.8f*dirt);s.gloss=.27f;
   }else if(seed<1){s.base=v(.25f,.215f,.165f)*(.7f+.4f*fine);s.gloss=.96f;s.wet=1;
   }else if(seed<2){s.base=v(.03f,.024f,.017f);s.gloss=.96f;s.wet=1;
   }else{s.base=v(.04f,.026f,.018f);s.gloss=.4f;}
 }else if(m==DEEP_SUIT){
   s.base=mix(v(.0125f,.0135f,.015f),v(.03f,.031f,.031f),.5f*fine+.5f*seed);s.gloss=.5f+.15f*ease(.45f,.65f,mid);
 }else{s.base=rgb(.1f)*(.6f+.6f*fine);}
 if(m==DEEP_RAG||m==DEEP_FLESH)s.base=s.base*fireShade(x);
 if(!clothed){
   float seep=flat?(n.y>0?ease(.56f,.7f,.6f*mid+.4f*broad):.45f):ease(.2f,.7f,run*(.55f+.9f*ease(.35f,.6f,broad)+.2f*sunken(x.y)));
   float high=flat?0:ease(ground+4,ground+10,x.y),sheet=noise(v(x.x*.27f,x.y*.031f,x.z*.27f))+.06f*(mid-.5f);
   s.base=s.base*(1+high*(.3f+.16f*ease(.5f,.54f,sheet)-.62f*ease(.54f,.58f,sheet)));
   s.wet=sat(fmaxf(s.wet,fmaxf(seep*(m==DEEP_PAVING?.4f:.85f),fmaxf(.75f*slime,lap))));
   s.base=m==DEEP_PAVING?s.base*(1-.35f*stain):s.base*(1-.5f*stain)*(1-.3f*damp);
   s.base=mix(s.base,v(.016f,.021f,.018f)*(.6f+.8f*fine),.8f*fmaxf(slime*(m==DEEP_PAVING?0.f:1.f),.7f*lap));
   s.gloss=mix(s.gloss,.64f,s.wet);
   s.base=chilled(s.base*(1-.45f*s.wet),x.y);
 }
 if(spread<.035f){
   float e=fmaxf(.0025f,.75f*spread);
   float a=(carve(m,x+g.a*e,g.u+e,g.w,g.wu,g.ww,seed,flat).high-c.high)/e,b=(carve(m,x+g.b*e,g.u,g.w+e,g.wu,g.ww,seed,flat).high-c.high)/e;
   s.normal=unit(n-(g.a*a+g.b*b)*(.75f/fmaxf(.75f,sqrtf(a*a+b*b))*(1-.85f*s.wet)*ease(.035f,.015f,spread)));
 }
 if(dot(s.normal,d)>-.01f)s.normal=unit(s.normal-d*(dot(s.normal,d)+.02f));
 return s;
}
static __noinline__ __device__ V finish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 Skin s=surfaceAt(x,n,d,f,px,shutter);
 base=s.base;gloss=s.gloss;
 return s.glow;
}
D V dayGain(float y){return mix(rgb(1),v(2.5f,3.1f,3.4f),ease(-24,-88,y));}
static __noinline__ __device__ float clearance(int i){return i==FIRE?.62f:i==SEARCH||i==FLOOD?.36f:i==FARTHER?.5f:i==MOUTH?.6f:i==TUBE?.42f:i==TRAIN?.36f:i==PENDANT?.24f:i>=GOLD?5.f:.2f;}
constexpr float wetGleam=6,torchGlint=.1f,beamCeiling=1.2f;
D V skylight(U seed){
 float a=2*PI*rnd(seed),r=openingRadius*.97f*sqrtf(rnd(seed+1));
 return cavern::skylight()+v(r*cosf(a),-3,r*sinf(a));
}
D V sunward(U seed){
 float a=2*PI*rnd(seed),r=sunSpread*sqrtf(rnd(seed+1));
 return unit(v(sunLean+r*cosf(a),1,r*sinf(a)));
}
D V aperture(U seed){return v((rnd(seed)-.5f)*2*mouthX*.96f,-.2f,(rnd(seed+1)-.5f)*2*mouthZ*.96f);}
D V dulled(V glint){float root=sqrtf(1+peak(glint)/torchGlint);return glint/(root*sqrtf(root));}
D V direct(V x,const Skin& s,V n,V d,float t,U seed,float shutter,bool shine,float floorLevel){
 V origin=x+n*.012f,sum=rgb(0);
 Face other;float dist;
 float e=mix(9.f,420.f,s.gloss*s.gloss);
 float fresnel=.045f+.955f*powf(1-sat(-dot(s.normal,d)),5);
 auto add=[&](V power,V l){
   float ndl=sat(dot(s.normal,l));
   V c=s.base*power*ndl;
   if(shine){
     V h=unit(l-d);
     float ks=mix(.02f,.16f,s.gloss)+fresnel*s.gloss*.5f;
     c=c+power*(ks*powf(sat(dot(s.normal,h)),e)*(e+8)*.02f*ease(-.05f,.15f,dot(n,l)));
   }
   return c;
 };
 struct Shine{V gift,l;float strength,reach;}first{},spare{};
 float whole=0;
 for(int i=0;i<LAMPS;i++){
   Light a=lantern(i,t);
   if(peak(a.hue)<=.001f)continue;
   V q=a.p+scatter(seed+31*i)*a.size-x;
   float r2=dot(q,q);
   V l=unit(q);
   if(dot(n,l)<=0)continue;
   float c=cone(a,-l);
   if(c<=0)continue;
   V power=a.hue*(c*falloff(i,a,r2));
   if(peak(power)<floorLevel)continue;
   Shine next{i==GLOW?mix(s.base*power*sat(dot(s.normal,l)),add(power,l),ease(-.9f,-.35f,d.y)):add(power,l),l,0,sqrtf(r2)-clearance(i)};
   if(shine&&(i==HAND||i==SECOND))next.gift=dulled(next.gift);
   next.strength=peak(next.gift);
   if(shine&&next.strength>first.strength){Shine held=first;first=next;next=held;}
   whole+=next.strength;
   if(next.strength>0&&rnd(seed+37*i+11)*whole<=next.strength)spare=next;
 }
 for(int k=0;k<2;k++){
   const Shine& a=k?spare:first;
   if(a.strength>0&&!(trace(origin,a.l,other,dist,shutter)&&dist<a.reach))sum=sum+a.gift*(k?whole/a.strength:1.f);
 }
 float spill=x.y>vault-6?spillLevel(t)*ease(-8,-12,x.z):0;
 if(spill>0){
   V q=spillLamp()+scatter(seed+733)*1.6f-x;
   float r2=dot(q,q);
   V l=unit(q);
   if(dot(n,l)>0&&!(trace(origin,l,other,dist,shutter)&&dist<sqrtf(r2)-.1f)){
     V power=columnHue(t)*(spill*190.f/(20+r2));
     V matte=s.base*power*sat(dot(s.normal,l));
     sum=sum+matte+(s.gloss<.95f?(add(power,l)-matte)*wetGleam:rgb(0));
   }
 }
 V q=aperture(seed+701)-x;
 float reach=len(q);
 V l=q/reach;
 float lit=x.y<vault?beam(x):1;
 if(q.y>0&&lit>0&&dot(n,l)>0){
   float drop=l.y*l.y;
   V power=columnHue(t)*(lit*drop*drop*mouthGain(reach));
   if(peak(power)>floorLevel&&!(trace(origin,l,other,dist,shutter)&&dist<reach-.1f))sum=sum+mix(s.base*power*sat(dot(s.normal,l)),add(power,l),ease(-.96f,-.45f,d.y));
 }
 if(x.y<openingTop-3){
   V q=skylight(seed+761)-x;
   float r2=dot(q,q),reach=sqrtf(r2);
   V l=q/reach;
   if(q.y>0&&dot(n,l)>0){
     V power=paleLight()*(skyPower*wellShine(throughWell(x,l))*openingRadius*openingRadius*l.y/r2*expf(-dust*reach));
     if(peak(power)>floorLevel&&!(trace(origin,l,other,dist,shutter)&&dist<reach-2))sum=sum+add(power,l);
   }
   l=sunward(seed+769);
   reach=(openingTop-3-x.y)/l.y;
   if(dot(n,l)>0&&throughWell(x,l)>=1&&!(trace(origin,l,other,dist,shutter)&&dist<reach))sum=sum+add(paleLight()*(sunPower/PI*expf(-dust*reach)),l);
 }
 return sum;
}
static __noinline__ __device__ V murk(V p,float t){
 float a=noise(v(p.x*.045f,p.y*.04f,p.z*.032f)),b=noise(v(p.x*.021f+9,p.y*.02f,p.z*.027f+.01f*t));
 V c=mix(v(.0062f,.0094f,.0052f),v(.0108f,.0067f,.0036f),ease(.42f,.62f,a));
 c=mix(c,v(.0074f,.0052f,.0103f),.75f*ease(.56f,.7f,b));
 return mix(c,v(.0052f,.0071f,.0066f)*(.55f+.9f*a),sunken(p.y));
}
D V ember(float x,float z){
 float ward=noise(v(x*.0043f+9,1,z*.0043f)),kind=noise(v(x*.0067f,3,z*.0067f)),ill=noise(v(x*.0051f+31,7,z*.0051f));
 V hue=mix(v(1.f,.075f,.035f),v(1.f,.24f,.05f),ease(.54f,.68f,kind));
 return mix(hue,v(.24f,.5f,.1f),ease(.68f,.76f,ill))*(.06f+1.9f*ease(.44f,.66f,ward));
}
D float restless(V p){return openness(p.y)*mix(.12f,1.f,fmaxf(ease(ground+24,ground+90,p.y),fmaxf(ease(70,240,p.z),ease(40,120,fabsf(p.x)))));}
D V furnaceHaze(V p){
 constexpr float band=ground+153,bandR=cavern::greatR+5;
 float out=hypotf(p.x-greatX,p.z-greatZ);
 return v(1.f,.085f,.025f)*(.3f*expf(-.03f*hypotf(out-cavern::furnaceR,p.y-cavern::furnaceY))+.13f*expf(-.045f*hypotf(out-bandR,p.y-band)));
}
static __noinline__ __device__ V lowGlow(V p){
 float high=fmaxf(0,p.y-ground);
 return ember(p.x,p.z)*(mix(.15f,1.f,cavern::alive(p.x,p.z))*restless(p)*(.05f*expf(-.017f*high)+.012f*expf(-.009f*high)))+furnaceHaze(p);
}
static __noinline__ __device__ V underGlow(V p,V n){
 float high=fmaxf(0,p.y-ground);
 return ember(p.x,p.z)*(restless(p)*2.f*expf(-.015f*high)*(.02f+.13f*expf(-.03f*high)+1.2f*sat(-.05f-n.y)));
}
static __noinline__ __device__ V ambient(V x,V n,float t){
 float up=ease(vault,-6.f,x.y);
 V c=murk(x,t)*(1.15f+.45f*n.y)+fill(x,n)+underGlow(x,n)+gateLight(x,n);
 c=c+v(.055f,.042f,.03f)*(up*up*(.7f+.3f*n.y));
 for(int i=0;i<LAMPS;i++){
   if(i==SEARCH||i==HAND||i==SECOND)continue;
   Light a=lantern(i,t);
   V q=a.p-x;
   float r2=dot(q,q);
   c=c+a.hue*(i==GLOW?.05f*falloff(i,a,r2):.011f/(3+r2));
 }
 V aim=searchAim(t)-x;
 return c+v(1.f,.06f,.03f)*(.3f*searchLevel(t)/(9+dot(aim,aim)));
}
D float sooted(V x,V n){
 bool pillar=x.z>-17.5f&&fabsf(x.x)<9.3f,upper=x.y>eaves+.05f;
 bool six=x.z>-1.8f?x.z<7.2f:x.x<0?x.z<-55||(x.z>-46&&x.z<-38)||(x.z>-33.1f&&x.z<-27.6f):(x.z>-55&&x.z<-45)||(x.z>-37.4f&&x.z<-29);
 float tall=pillar?2.55f:upper?3.6f:six?3.4f:4.08f,level=(x.y-(pillar?ground-.3f:upper?eaves+.05f:ground-.35f))/tall;
 float up=fract(level)*tall,sill=.23f*tall,under=up<sill?sill-up:tall-up;
 float run=noise(v((x.x*n.z-x.z*n.x)*2.7f,x.y*.12f,5.3f*floorf(level)+(up<sill?2.2f:0)));
 return ease(0,.12f,under)*ease(2.8f,0,under)*ease(.45f,.64f,run-.15f*under);
}
constexpr float murkiness=24,deepest=.22f;
D V sunk(V d,V n){
 float c=-dot(n,d);
 return unit(d*.75f+n*(.75f*c-sqrtf(1-.5625f*(1-c*c))));
}
D V shade(V x,V n,V d,Face f,float px,U seed,float shutter,V& base,V& guide){
 float t=clock(shutter);
 Skin s=surfaceAt(x,n,d,f,px,shutter);
 if(f.mat>=DEEP_STONE&&f.mat<=DEEP_TILE&&fabsf(n.y)<.5f&&x.y>ground+3)s.base=s.base*(1-.72f*sooted(x,n));
 base=s.base;guide=s.normal;
 if(f.mat==DEEP_LAMP||f.mat==DEEP_FIRE||cavern::lit(f.mat))return s.glow;
 V c=s.glow+direct(x,s,n,d,t,seed,shutter,true,.0015f);
 V origin=x+n*.012f;
 Face other;float dist;
 V around=ambient(x,s.normal,t);
 bool pool=f.mat==DEEP_WATER;
 V side=pool?sunk(d,n):unit(n+scatter(seed+811)*.98f),bounce=rgb(0),bed=rgb(0);
 if(trace(pool?x-n*.002f:origin,side,other,dist,shutter,true,pool?.002f:.015f)&&!(pool&&dist>deepest)){
   float shut=pool?0:expf(-dist*.55f);
   around=around*(1-.9f*shut);
   if(other.mat==DEEP_LAMP||other.mat==DEEP_FIRE||cavern::lit(other.mat)){
     V glow=other.mat!=DEEP_LAMP?rgb(0):lampFace(other.seed,t)*.35f;
     bounce=glow*ease(2.5f,.2f,dist);
   }else{
     V at=origin+side*dist,m=dot(other.normal,side)>0?-other.normal:other.normal;
     Skin q=surfaceAt(at,m,side,other,pool?px:px+.05f+.05f*dist,shutter);
     if(pool)at=x+m*.004f;
     bounce=direct(at,q,m,side,t,seed+977,shutter,false,.01f)+q.base*ambient(at,m,t);
   }
   if(pool){bed=bounce*(s.wet*expf(-dist*murkiness));bounce=rgb(0);}
 }
 c=c+bed;
 c=c+s.base*(around+bounce);
 if(f.mat>=DEEP_STONE&&f.mat<=DEEP_GLASS&&openness(x.y)>0)c=c+cavern::sheen(x,unit(n*3+s.normal),d,(.4f+.6f*s.wet)*mix(.3f,1.3f,ease(ground+8,ground+34,x.y)));
 if(s.gloss>.3f){
   V N=s.normal;
   if(s.gloss<.95f)N=unit(N+scatter(seed+1201)*(.16f*(1-s.gloss)));
   V r=d-N*(2*dot(N,d));
   if(dot(r,n)<.004f)r=unit(r+n*(.01f-dot(r,n)));
   float cosine=sat(-dot(N,d));
   float mirror=(.03f+.97f*powf(1-cosine,5))*ease(.3f,.75f,s.gloss);
   V tint=rgb(1);
   if(f.mat==DEEP_WATER){
     float film=.68f*soft(v(x.x*.42f,.03f*t,x.z*.31f))+.32f*soft(v(x.x*1.2f+3,.04f*t,x.z*.94f)),slant=sat(-dot(n,d));
     float oil=ease(.48f,.6f,noise(v(x.x*.34f,2,x.z*.27f)));
     float order=5.2f*film+1.4f*(1-slant),shown=.6f*ease(.16f,.045f,px/fmaxf(.03f,slant));
     V bands=v(.5f+.5f*cosf(2*PI*order),.5f+.5f*cosf(2*PI*(order*1.17f+.1f)),.5f+.5f*cosf(2*PI*(order*1.39f+.24f)));
     tint=mix(rgb(1),rgb(1.075f)+(bands-rgb(.5f))*shown,oil);
     mirror=mix(mirror,mirror+.1f,oil);
     mirror=fminf(1,mirror+.022f)*s.wet;
   }else if(f.mat==DEEP_VISOR)mirror=.09f+.91f*mirror;
   else mirror*=.35f+.65f*s.wet;
   if(mirror>.012f){
     V seen=murk(x,t)*2+aura(x+r*400)+lowGlow(x+r*400);
     bool met=trace(origin,r,other,dist,shutter,true);
     if(met){
       V at=origin+r*dist,m=dot(other.normal,r)>0?-other.normal:other.normal;
       Skin q=surfaceAt(at,m,r,other,px+.004f*dist,shutter);
       V view=q.glow;
       if(!cavern::lit(other.mat)&&(peak(view)<=0||other.mat==CAVERN_WALL))view=view+direct(at,q,m,r,t,seed+1409,shutter,false,.004f)+q.base*ambient(at,m,t);
       float fog=expf(-hazeDepth(origin,r,dist));
       seen=mix(murk(at,t)*2+aura(mix(origin,at,.6f)),view,fog);
     }else if(r.y>.3f)seen=columnHue(t)*.9f;
     seen=seen+burn(origin,r,met?dist:60,seed+1511,t);
     c=c+seen*tint*mirror;
   }
 }
 return c;
}
}
#include "cavern_air.cuh"
namespace depths {
D bool within(const Light& a,V o,V d,float t,float& s0,float& s1){
 V q=o-a.p;
 float k=a.inner*a.inner,m=dot(d,a.axis),h=dot(q,a.axis);
 float A=m*m-k,B=2*(m*h-k*dot(q,d)),C=h*h-k*dot(q,q);
 float D2=B*B-4*A*C;
 if(fabsf(A)<1e-6f)return false;
 float lo=0,hi=t;
 if(D2<0){
   if(A<0||h<=0)return false;
 }else{
   float root=sqrtf(D2),a0=(-B-root)/(2*A),a1=(-B+root)/(2*A);
   if(a0>a1){float c=a0;a0=a1;a1=c;}
   bool f0=h+m*a0>0,f1=h+m*a1>0;
   if(A<0){if(!f0||!f1)return false;lo=a0;hi=a1;}
   else if(f0&&f1){if(h>0&&m>0)lo=a1;else return false;}
   else if(f1)lo=a1;
   else if(f0)hi=a0;
   else return false;
 }
 s0=fmaxf(0,lo);s1=fminf(t,hi);
 return s1>s0;
}
D V glimmer(V o,V d,float reach,U seed,float shutter){
 float t=clock(shutter);
 V sum=rgb(0);
 Face other;float dist;
 for(int i=0;i<LAMPS;i++){
   Light a=lantern(i,t);
   if(i==GLOW||peak(a.hue)<=.001f)continue;
   bool beam=i==SEARCH||i==HAND||i==SECOND;
   float lo=0,hi=reach;
   if(beam&&!within(a,o,d,reach,lo,hi))continue;
   float middle=dot(a.p-o,d);
   V rest=o+d*middle-a.p;
   float h=sqrtf(dot(rest,rest)+.02f);
   float a0=atanf((lo-middle)/h),a1=atanf((hi-middle)/h);
   float whole=(a1-a0)/h;
   if(!beam&&peak(a.hue)*whole*.0016f<.0002f)continue;
   float s=middle+h*tanf(mix(a0,a1,rnd(seed+53*i+5)));
   s=fminf(hi,fmaxf(lo,s));
   V p=o+d*s,q=a.p-p;
   float r=len(q);
   V l=q/fmaxf(.001f,r);
   float c=cone(a,-l);
   if(c<=0)continue;
   float gain=(i==MOUTH?.12f:1.f)*mix(1.f,ease(-6,24,s),openness(p.y))*whole*c*hazeAt(p.y)*phase(-dot(d,l),.45f)*expf(-hazeDepth(o,d,s));
   float odds=fminf(1,peak(a.hue)*gain/.004f);
   if(rnd(seed+53*i+9)>=odds)continue;
   if(trace(p,l,other,dist,shutter)&&dist<r-clearance(i))continue;
   V gift=a.hue*(gain/odds*(.55f+.9f*noise(v(p.x*.34f,p.y*.3f-.05f*t,p.z*.31f+.04f*t))));
   if(i==SEARCH||i==FLOOD){float over=peak(gift)/beamCeiling;gift=gift/sqrtf(1+over*over);}
   sum=sum+gift;
 }
 float x0=0,x1=reach;
 ROLLED
 for(int k=0;k<4;k++){
   float s=k%2?1.f:-1.f,p=k<2?o.x:o.z,v0=k<2?d.x:d.z,open=k<2?beamX:beamZ;
   float out=s*p+open*o.y-1.15f*(k<2?mouthX:mouthZ),grow=s*v0+open*d.y;
   if(fabsf(grow)<1e-6f){if(out>0)x1=-1;continue;}
   if(grow>0)x1=fminf(x1,-out/grow);else x0=fmaxf(x0,-out/grow);
 }
 float amid=beam(o);
 float thin=mix(1.f,.26f,amid)*mix(.24f,1.f,ease(-.92f,-.3f,d.y));
 ROLLED
 for(int k=0;x1>x0&&k<2;k++){
   float s=mix(x0,x1,(k+rnd(seed+641+k))*.5f);
   V p=o+d*s,q=aperture(seed+653+2*k)-p;
   float r=len(q);
   if(q.y<=.3f||trace(p,q/r,other,dist,shutter)&&dist<r-.1f)continue;
   float density=(.45f*hazeAt(p.y)+.0052f*ease(8,60,-p.y)*mix(1.f,.14f,ease(-79,-96,p.y)*ease(ground+30,ground+140,p.y)))*beam(p)*(.45f+1.1f*noise(v(p.x*.21f,p.y*.13f-.03f*t,p.z*.19f)));
   float gather=ease(.9f,.995f,q.y/r);
   float open=openness(p.y);
   sum=sum+mix(columnHue(t),v(.46f,.68f,.65f),open)*(mix(1.f,.12f,open)*thin*.5f*(x1-x0)*density*(mix(.95f,.09f,ease(.35f,.93f,d.y))+.3f*powf(sat(d.y),3))*gather*mouthGain(r)*expf(-hazeDepth(o,d,s)));
 }
 return sum;
}
D float even(U lane,float shutter,float step){
 auto id=optixGetLaunchIndex();
 U pixel=(id.y+P.firstRow)*7919u+id.x;
 return fract(rnd(hash32(pixel+P.frame*2974127u)+lane)+step*floorf(shutter*P.samples));
}
D float smoke(V p,float t){return .45f+1.25f*ease(.34f,.68f,noise(v(p.x*.021f,p.y*.013f-.05f*t,p.z*.009f)));}
D V daylight(V o,V d,float reach,U seed,float shutter){
 constexpr float forward=.55f;
 constexpr int shafts=4,spreads=3;
 V c=cavern::skylight();
 float place=even(1,shutter,.6180339887f),turn=2*PI*even(2,shutter,.7548776662f),out=.97f*openingRadius*sqrtf(even(3,shutter,.5698402910f)),t=clock(shutter),sum=0,dist;
 Face other;
 float wide=openingRadius+sunSpread*(openingTop-fmaxf(ground,fminf(o.y,o.y+d.y*reach))),x=o.x+sunLean*(openingTop-o.y)-c.x,z=o.z-c.z,dx=d.x-sunLean*d.y;
 float a=dx*dx+d.z*d.z,h=x*dx+z*d.z,root=h*h-a*(x*x+z*z-wide*wide);
 if(a>1e-6f&&root>0){
   root=sqrtf(root);
   float s0=fmaxf(0,(-h-root)/a),s1=fminf(reach,(-h+root)/a);
   ROLLED
   for(int k=0;s1>s0&&k<shafts;k++){
     float s=mix(s0,s1,(k+place)/shafts);
     V p=o+d*s,l=sunward(seed+7+2*k);
     float r=(openingTop-3-p.y)/l.y;
     if(r<=0||throughWell(p,l)<1||(trace(p,l,other,dist,shutter)&&dist<r))continue;
     sum+=sunPower*phase(dot(d,l),forward)*(s1-s0)/shafts*smoke(p,t)*expf(-dust*r-hazeDepth(o,d,s));
   }
 }
 float middle=dot(c-o,d);
 V aside=o+d*middle-c;
 float close=sqrtf(dot(aside,aside)+.25f*openingRadius*openingRadius),a0=atanf(-middle/close),a1=atanf((reach-middle)/close);
 ROLLED
 for(int k=0;k<spreads;k++){
   float s=fminf(reach,fmaxf(0,middle+close*tanf(mix(a0,a1,(k+place)/spreads)))),way=turn+2*PI*k/spreads;
   V p=o+d*s,q=c+v(out*cosf(way),-3,out*sinf(way))-p;
   float r=len(q);
   V l=q/r;
   if(l.y<.02f||(trace(p,l,other,dist,shutter)&&dist<r-2))continue;
   float along=(a1-a0)*(close*close+(s-middle)*(s-middle))/(close*spreads),span=dot(c-p,c-p)+.6f*openingRadius*openingRadius;
   float seen=PI*openingRadius*openingRadius*(openingTop-p.y)/(span*sqrtf(span));
   sum+=along*skyPower*wellShine(throughWell(p,l))*seen*phase(dot(d,l),forward)*smoke(p,t)*expf(-dust*r-hazeDepth(o,d,s));
 }
 return paleLight()*(soot*dust*sum);
}
static __noinline__ __device__ V roadGlow(V p){
 float edge=cavern::bank(p.x,p.z),high=fmaxf(0,p.y-cavern::floorAt(p.x,p.z,edge));
 cavern::Street s=cavern::streetAt(p.x,p.z,edge);
 float aside=fmaxf(0,s.gap)/(3+.35f*high);
 float glow=expf(-aside*aside-.055f*high);
 V hue=cavern::streetHue(s.tint);
 return mix(v(.62f,.035f,.016f)*peak(hue),hue,glow)*(.26f*s.level/(1+.9f*s.level)*glow);
}
D V canyonGlow(V o,V d,float reach,float place,float t,float& through){
 constexpr float lid=ground+80,thick=.024f,choke=.011f;
 constexpr int steps=6;
 float s0=0,s1=fminf(reach,2000);
 through=1;
 if(o.y>lid){if(d.y>-1e-4f)return rgb(0);s0=(lid-o.y)/d.y;}
 else if(d.y>1e-4f)s1=fminf(s1,(lid-o.y)/d.y);
 if(s1<=s0)return rgb(0);
 V sum=rgb(0);
 float aloft=ease(ground+40,ground+260,o.y),step=(s1-s0)/steps;
 ROLLED
 for(int k=0;k<steps;k++){
   float s=s0+(k+place)*step;
   V p=o+d*s,glow=roadGlow(p);
   float smoke=billow(p,t),lying=smoke*fminf(1,8*peak(glow))*expf(-fmaxf(0,p.y-ground-14)*.045f);
   sum=sum+glow*((.45f+1.7f*smoke)*through*expf(-farDepth(s)));
   through*=expf(-choke*aloft*lying*fminf(step,60));
 }
 sum=mix(sum,v(1.f,.1f,.04f)*dot(sum,v(.5f,.4f,.1f)),.85f*fmaxf(ease(.24f,.09f,fabsf(d.y)),ease(ground+230,ground+70,o.y)));
 return sum*(thick*step*mix(.14f,1.f,aloft));
}
static __noinline__ __device__ V dusk(V p,V tint){return aura(p)*tint+lowGlow(p);}
static __noinline__ __device__ V districts(V o,V d,float reach,float place,float t,float& through){
 constexpr int steps=8;
 constexpr float horizon=2400,thinner=.6f;
 float end=fminf(reach,horizon),last=0;
 V sum=rgb(0);
 through=1;
 ROLLED
 for(int k=0;k<steps;k++){
   float s=end*(k+place)/steps,edge=farDepth(end*(k+1)/steps);
   V p=o+d*s;
   float left=through*expf(-(edge-last)*bank(p,t)*mix(1.f,thinner,ease(650,1500,s)));
   float beside=fmaxf(0,fromShaft(p)-openingRadius)/270;
   sum=sum+dusk(p,v(1.12f,.93f,1.04f)*(.3f+1.5f/(1+beside*beside)))*(through-left);
   through=left;last=edge;
 }
 through*=expf(-thinner*(farDepth(reach)-last));
 return sum;
}
D V wellGlow(V o,V d,float t){
 float inside=beam(o)*ease(-90,-160,o.y);
 if(inside<=0||d.y<=0)return rgb(0);
 float rise=vault-o.y;
 V p=o+d*(rise/d.y);
 float gap=hypotf(fmaxf(fabsf(p.x)-mouthX,0),fmaxf(fabsf(p.z)-mouthZ,0))/rise,way=atan2f(p.z,p.x);
 float rays=.5f+.5f*sinf(way*3+.6f*t)*sinf(way*5-.35f*t+1.3f);
 return columnHue(t)*(inside*(.00002f/(.0008f+gap*gap)+.0012f*rays/(.04f+gap)*ease(1.1f,.1f,gap)));
}
D V dazzle(V o,V d,float t){
 Light a=lantern(SEARCH,t);
 V way=unit(a.p-o);
 float aside=2*(1-dot(d,way));
 return v(1.f,.014f,.006f)*(glareLevel(t,-dot(a.axis,way))*(.0036f/(aside+.0035f)+.006f));
}
D V inky(V c,float eye){
 constexpr float toe=.0035f,wideEye=1.35f;
 float l=dot(c,v(.25f,.65f,.1f));
 return c*mix(1.f,wideEye*l/(l+toe),openness(eye));
}
static __noinline__ __device__ V stained(V p,float t){
 return murk(p,t)*(1.35f*(hazeAt(p.y)-.00125f)/hazeAt(p.y))+dusk(p,rgb(1))*(.55f+.9f*noise(p*v(.0037f,.0061f,.0037f)));
}
D V drifts(V o,V d,float reach,float heavy,float t,float& through){
 constexpr float level[]={-310,-440},grain[]={.041f,.026f};
 const V lit=v(.034f,.0023f,.0021f);
 V sum=rgb(0);
 through=1;
 ROLLED
 for(int k=0;heavy>0&&k<2;k++){
   float s=(level[k]-o.y)/d.y;
   if(s>=reach)break;
   V p=o+d*s;
   float torn=.68f*noise(v(p.x*grain[k]+.2f*t,.09f*t+7*k,p.z*grain[k]-.12f*t))+.32f*noise(v(p.x*3.1f*grain[k],.21f*t+3*k,p.z*3.1f*grain[k]));
   float lost=heavy*.7f*ease(.47f,.66f,torn);
   sum=sum+lit*(through*lost);
   through*=1-lost;
 }
 return sum;
}
D V air(V o,V d,float reach,U seed,float shutter,float& veil){
 float t=clock(shutter),brim=mix(o.y,-104.f,ease(-68,-54,o.y)),above=d.y<-.05f?fmaxf(0,(brim-o.y)/d.y):reach,dim=1;
 V eye=o,first=rgb(0);
 float length=reach;
 if(above<reach){
   dim=expf(-thinHaze(o.y)*above);
   first=stained(o+d*(above*rnd(seed+2417)),t)*(1-dim);
   o=o+d*above;reach-=above;
   float parted;
   first=first+drifts(o,d,reach,ease(-58,-30,eye.y),t,parted)*dim;
   dim*=parted;
 }
 float open=openness(o.y),kept=1,smoked,shaded;
 float whole=hazeDepth(o,d,reach),slab=whole-open*farDepth(reach),clear=expf(-slab);
 V tone=rgb(0);
 ROLLED
 for(int k=0;k<2;k++){
   float share=fminf(1.f,-logf(1-(k+rnd(seed+2411+k))/2*(1-clear))/fmaxf(1e-6f,slab));
   tone=tone+stained(o+d*(reach*share),t)*.5f;
 }
 V remote=open>0?districts(o,d,reach,even(4,shutter,.6180339887f),t,kept)*open:rgb(0);
 V streets=canyonGlow(o,d,reach,even(5,shutter,.6180339887f),t,smoked);
 V risen=vapour(o,d,reach,whole/reach,t,shaded);
 veil=dim*clear*mix(1.f,kept,open)*smoked*shaded;
 V behind=(tone*(1-clear)+remote+streets+daylight(o,d,reach,seed+2503,shutter))*shaded+risen;
 behind=behind+cavern::beams(o,d,reach,t)+burn(o,d,reach,seed+2309,t)*expf(-hazeDepth(o,d,fminf(reach,len(barrel()-o))));
 return first+behind*dim+wellGlow(eye,d,t)+glimmer(eye,d,length,seed+2203,shutter)+dazzle(eye,d,t);
}
}
