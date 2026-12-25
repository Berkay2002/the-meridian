#pragma once
#include "cavern_life_layout.h"

namespace cavern {
D float legible(float gap,float blur){return mix(.27f,script::inked(gap,blur),ease(4.1f,1.7f,blur));}
static __noinline__ __device__ V boardFace(V x,int i,float px,float film){
 Hoarding b=boardAt(i);
 V q=x-v(b.x,b.y,b.z);
 float u=dot(q,boardAlong(b)),w=q.y,unit,gap;
 int k=0,count=0;
 for(script::Word t=b.word;t;t>>=5)count++;
 bool panel=b.look==UPRIGHT_PANEL||b.look==ROW_PANEL;
 if(b.look==EMBLEM){
   unit=b.wide/10.4f;
   gap=script::illustrated(script::letterAt(b.word,0)%script::pictures,u/unit+3.5f,w/unit+3.6f,{.3f,.58f});
   gap=fminf(gap,fabsf(hypotf(u,w)/unit-4.75f)-.2f);
 }else{
   float a,c;
   if(b.look==UPRIGHT||b.look==UPRIGHT_PANEL){
     float cell=b.high/count,down=(.5f*b.high-w)/cell;
     unit=fminf(b.wide/7.6f,cell/8.7f);
     k=int(fminf(count-1.f,fmaxf(0,down)));
     a=u/unit+.5f*script::advance(script::letterAt(b.word,k));c=(k+.5f-down)*cell/unit+3.6f;
   }else{
     float whole=script::measure(b.word);
     unit=fminf(b.wide/(whole+1.4f),b.high/9.4f);
     a=u/unit+.5f*whole;c=w/unit+3.6f;
     while(k<count-1&&a>script::advance(script::letterAt(b.word,k))){a-=script::advance(script::letterAt(b.word,k));k++;}
   }
   gap=script::outline(script::glyph(script::letterAt(b.word,k)),a-.5f,c,{.38f,.74f});
 }
 float ink=legible(gap,px/unit),own=rnd(U(i)*613u+U(k)*89u+1);
 float dead=own<.66f?.03f:1.f;
 float soot=mix(ease(.24f,.62f,noise(v(x.x*.9f,x.y*.07f,x.z*.9f)+rgb(3*i))),.55f,ease(.3f,1.1f,px));
 float dirt=(.3f+1.05f*noise(v(x.x*.23f,x.y*.11f,x.z*.23f)))*(.38f+.8f*soot);
 V hue=tintHue(b.tint)*(boardLevel(i,film)*dirt);
 if(panel)return hue*(.8f*dead)*(1-.93f*ink)+rgb(.002f);
 return hue*(5.2f*(1+.7f*ease(-.05f,-.45f,gap))*ink*dead+.018f);
}
static __noinline__ __device__ V kindled(V x,V n,float seed,float px,float film){
 int kind=traceKind(seed);
 float key=traceKey(seed),stutter=key>.8f&&key<.86f?flagging(film,key*29):1.f;
 switch(kind){
 case TAIL:return v(2.6f,.11f,.04f)*(.35f+.65f*key);
 case CABIN:return smoulder(fract(key*13))*(key<cabinLost?.006f:.35f+1.1f*fract(key*29));
 case FLARE:return smoulder(fract(key*13))*(3.f*worn(key,flareLost)*stutter);
 case SICK:return sickly()*(2.f*worn(key,sickLost)*stutter);
 case POOL:return key<.5f?smoulder(.7f)*(.62f*key):sickly()*(.4f*key-.2f);
 case BOARD:return boardFace(x,int(key*hoardings),px,film);
 case SHOP:{
   float scaled=key*TINTS,own=fract(scaled),rows=(x.y+3*own)*(.55f+.5f*own),bar=mix(.62f,float(fract(rows)<.62f)*(.45f+.55f*float(noise(v(x.x*1.9f,floorf(rows)*3.1f,x.z*1.9f))>.36f)),ease(1.1f,.4f,px));
   float level=own<shopLost?.015f:own<shopLost+.03f?flagging(film,own*83):own<.86f?.4f:1.f;
   int tint=int(scaled);
   return (tint==CYAN||tint==ACID?smoulder(fract(own*17)):tintHue(tint))*((1.2f+2.2f*fract(own*31))*level*bar);
 }
 case HULL:{
   float a=4*key;
   int paint=int(a);
   V hue=paint==0?v(.42f,.3f,.26f):paint==1?v(.26f,.36f,.36f):paint==2?v(.4f,.36f,.3f):v(.34f,.38f,.38f);
   return hue*((.005f+.14f*fract(a)*fract(a))*(.1f+.9f*sat(.4f+.6f*n.y)))+smoulder(.6f)*(.02f*sat(-.1f-n.y));
 }
 default:{
   float candle=.72f+.45f*noise(v(2.7f*film,31*key,5));
   float grime=noise(x*2.3f+rgb(31*key)),streak=noise(v(x.x*5.1f,x.y*.8f,x.z*5.1f)+rgb(17*key));
   V hue=key<.62f?smoulder(.5f+.5f*fract(key*19)):key<.69f?sickly():smoulder(.1f);
   return hue*((kind==CRACK?.46f:.2f)*candle*(.35f+.65f*fract(key*37))*(.25f+.9f*grime)*(.5f+.8f*streak));
 }
 }
}
static __noinline__ __device__ V steamed(V o,V d,float reach,float film){
 V sum=rgb(0);
 if(film<lifeOpens||film>lifeCloses)return sum;
 ROLLED
 for(int i=0;i<plumes;i++){
   Plume a=steam[i];
   V axis=unit(v(a.lean,1,.4f*a.lean)),q=o-v(a.x,a.y,a.z);
   float b=dot(d,axis),e=dot(axis,q),k=dot(d,q),den=fmaxf(.03f,1-b*b);
   float t=fminf(a.high,fmaxf(0,(e-b*k)/den)),s=b*t-k;
   if(s<0||s>reach)continue;
   float up=t/a.high,grown=1+2.6f*up,r=a.wide*grown;
   V p=o+d*s,miss=p-v(a.x,a.y,a.z)-axis*t;
   float wide=dot(miss,unit(cross(axis,d)))/r,risen=a.high/(2.6f*a.wide)*logf(grown)-(a.wide>2?3.f:1.1f)/a.wide*film;
   auto puffs=[&](float size,float seed){return noise(v(size*wide+seed,.7f*size*risen,.11f*size*film+seed));};
   float curl=.56f*puffs(1.3f,7.f*i)+.29f*puffs(2.9f,7.f*i+3)+.15f*puffs(6.3f,7.f*i+5);
   float body=expf(-1.7f*dot(miss,miss)/(r*r))*ease(0,.06f,up)*(1-up)*(1-up)*ease(.3f,.72f,curl+.1f*(1-up));
   sum=sum+mix(tintHue(a.tint),v(.3f,.16f,.12f),.5f)*(a.level*1.2f*body/sqrtf(den)*expf(-.0011f*s));
 }
 ROLLED
 for(int i=0;i<shining;i++){
   Hoarding b=boards[i];
   V q=v(b.x,b.y,b.z)-o;
   float s=dot(q,d);
   if(s<0||s>reach+3)continue;
   float size=.3f*(b.wide+b.high),off=(dot(q,q)-s*s)/(size*size);
   if(off>30)continue;
   float shine=1/(1+off);
   sum=sum+tintHue(b.tint)*(.034f*boardLevel(i,film)*shine*shine*ease(-.1f,.5f,-dot(boardOut(b),d))*expf(-.0009f*s));
 }
 return sum;
}
static __noinline__ __device__ V boardLight(V x,V n,float film){
 V sum=rgb(0);
 ROLLED
 for(int i=0;i<shining;i++){
   Hoarding b=boards[i];
   V c=v(b.x,b.y,b.z);
   float half=.4f*b.high;
   c.y=fminf(c.y+half,fmaxf(c.y-half,x.y));
   V q=c+boardOut(b)*2.5f-x;
   float r2=dot(q,q),area=b.wide*fminf(b.high,2.4f*b.wide);
   if(r2>90*area)continue;
   sum=sum+tintHue(b.tint)*(boardLevel(i,film)*.9f*area/(r2+.4f*area)*sat(.2f+.8f*dot(n,q)/sqrtf(r2))*ease(90*area,30*area,r2));
 }
 return sum;
}
}
