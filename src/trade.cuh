#pragma once
#include "trade_layout.h"

namespace trade {
D bool surface(U m){return m==TRADE_WARE||m==TRADE_GLOW;}
ONCE V tint(U hex){
 V c=v(float(hex>>16&255),float(hex>>8&255),float(hex&255))/255.f;
 return c*c;
}
struct Stuff{U tone[4];float gloss,rough,spots;};
__constant__ const Stuff stuffs[wares]={
 {{0x7a5a3c,0x5a4030,0x8f7350,0x6b5a4a},.07f,.9f,.3f},
 {{0x82301f,0x2c5f58,0x3c4f74,0x947030},.17f,.2f,.8f},
 {{0x9aa3a6,0x7d8689,0xb0b5b4,0x6a6f70},.19f,.3f,.5f},
 {{0x2a2826,0x3b342e,0x1f2224,0x4a3a30},.15f,.3f,.3f},
 {{0xb0863e,0x8f6632,0xc09850,0x7a5a34},.19f,.2f,.4f},
 {{0xd8d2c2,0x3f6f78,0xa83a2a,0xe0c890},.19f,.1f,.5f},
 {{0xd9cfba,0x4d7d80,0x8a3a28,0x3d4f63},.19f,.2f,.2f},
 {{0x9a5a3c,0x7a4630,0xb07a54,0x5f4a40},.06f,.4f,.3f},
 {{0xc2a468,0xa88850,0xd4bc84,0x8f7444},.08f,.5f,.2f},
 {{0xb8a88a,0x8a3c30,0x3f5a66,0xc8bda4},.04f,.4f,.4f},
 {{0xa82c20,0xc08a30,0x2a6a5a,0x7a2a4a},.11f,.2f,.1f},
 {{0xc8361c,0xe08a26,0xdcbe3a,0x74a036},.16f,.3f,.2f},
 {{0x55842e,0x32642a,0x86a240,0x8a4a5a},.1f,.8f,.1f},
 {{0xd8722a,0xcab88a,0x9a3a4a,0xa87a4a},.06f,.4f,.2f},
 {{0xdc543c,0xe8c050,0xe8e0b8,0xc87a50},.19f,.3f,.1f},
 {{0xb87a38,0x9a5a28,0xd0a060,0xe4d8bc},.07f,.5f,.3f},
 {{0x93a6b0,0x6a8290,0xc87c60,0xb0b0a0},.19f,.3f,.3f},
 {{0xd0dce0,0xc0d0d8,0xdce4e4,0xc8d8e0},.19f,.7f,0},
 {{0xcc4a1c,0xdc9c1c,0x8a3a1c,0x6a7a2c},.03f,.3f,0},
 {{0xb06a28,0x8a4a1c,0xc89040,0x6a2c14},.19f,.6f,0},
 {{0xe8dcc0,0xd8c8a0,0xe8c860,0xd8d8cc},.05f,.2f,.2f},
 {{0x2f6f70,0xd0c4a8,0x8a3428,0x3a5070},.19f,.2f,.2f},
 {{0xb83a2a,0x3a7a9a,0xd0a030,0x4a8a5a},.16f,.1f,.2f},
 {{0xbc6a3c,0x9a5030,0x8a7a50,0xc08050},.19f,.3f,.5f}};
D float ink(float gap,float px,float half){return script::inked(gap,px)*fminf(1,1.7f*half/px);}
D V bulbWarm(){return v(1.14f,.594f,.221f);}
D V ware(V p,V n,V d,float seed,float px,V& base,float& gloss){
 int kind=int(seed);
 float tone=sat((fract(seed)-.02f)/.96f)*3.999f;
 const Stuff& c=stuffs[kind];
 int side=p.x>0?1:-1;
 Stand s=shopAt(stalls::lotAt(p),side);
 V q=p-s.p;
 float u=-side*q.x,fine=ease(.05f,.012f,px);
 V along=kind==TIMBER?(q.y<1.25f&&q.y>.3f&&u>2.2f?v(31,2.7f,31):v(23,31,2.1f)):kind==LINEN?v(17,3,17):kind==LEAFAGE?v(29,17,29):kind==CARD?v(41,53,41):rgb(13);
 float grain=noise(p*along),mottle=noise(p*2.9f+rgb(7*tone));
 base=tint(c.tone[int(tone)])*(.83f+.31f*fract(tone)+c.rough*(grain-.5f)*fine);
 float worn=c.spots*ease(.57f,.71f,.7f*mottle+.3f*grain);
 base=mix(base,base*v(.47f,.39f,.33f)+v(.017f,.011f,.007f),.71f*worn);
 gloss=c.gloss*(1-.6f*worn);
 if(kind==TILE){
   constexpr float width=.107f;
   float x=q.z/width,y=(fabsf(n.y)>.6f?q.x:q.y)/width;
   float grout=fmaxf(line(x+.5f,.09f),line(y+.5f,.09f))*ease(.06f,.015f,px);
   float each=hash2(x,y);
   base=mix(base*(.77f+.43f*each),v(.17f,.15f,.12f),.8f*grout);
 }else if(kind==BAMBOO)base=base*(1-.37f*fine*line(q.y*31,.23f));
 else if(kind==CARD)base=base*(1-.71f*ease(.024f,.007f,px)*ease(.53f,.6f,grain));
 float lampY=s.top-.94f;
 V light=rgb(0);
 if(u<2.63f&&q.y<lampY){
   float reach=.5f*s.length-.3f;
   V to=v(-side*2.7f,lampY,fminf(reach,fmaxf(-reach,q.z)))-q;
   light=bulbWarm()*(.61f*(.27f+.73f*sat(dot(n,unit(to))))/(.7f+dot(to,to)));
   if(u<1.2f)light=light+v(.31f,.19f,.09f)*(.27f+.41f*sat(n.x*-side));
   if(u>2.2f&&q.y<1.2f){
     float lit=s.finish>.23f?1.f:.31f,streak=.8f+.2f*cosf(q.z*4.27f);
     light=light+mix(bulbWarm(),v(.93f,.71f,.47f),s.finish)*(lit*streak*1.31f*expf(-2.9f*(1.2f-q.y))*(.3f+.7f*fabsf(n.x)));
   }
 }
 return base*light;
}

TABLE float lamp[hues+4][3]={{1.13f,.187f,.071f},{1.17f,.53f,.117f},{.117f,.77f,.81f},{1.01f,.67f,.31f},{.27f,.83f,.31f},{1.09f,.231f,.39f},
  {1.03f,.117f,.033f},{1.09f,.44f,.091f},{.093f,.59f,.67f},{1.01f,.65f,.29f}};
SHARED V glowing(int k){
 return v(lamp[k][0],lamp[k][1],lamp[k][2]);
}
D V hueLight(Hue hue){return glowing(hue);}
D V paperHue(Hue hue){return glowing(hues+hue);}
D Hue partner(Hue hue){return Hue(0x210523>>(4*hue)&15);}
D bool emblem(const Board& b,float x,float y){
 return b.upright()?y>.5f*b.h-1.01f*b.w:x<-.5f*b.w+1.03f*b.h;
}
D float inside(float x,float y,float w,float h){return fminf(.5f*w-fabsf(x),.5f*h-fabsf(y));}

D V tubeBoard(const Board& b,float x,float y,float px,float broad,float seconds,V& base){
 float drawn=fmaxf(0,lettering(b,x,y,{0,0},0,0)),lettered=fmaxf(0,lettering(b,x,y,{0,0},1));
 float slat=line((b.upright()?x:y)*4.3f,.027f)*ease(.05f,.013f,px);
 base=v(.031f,.037f,.041f)*((.71f+.6f*broad)*(1-.6f*slat));
 V halo=hueLight(partner(b.hue))*(.31f*expf(-drawn*13)+.11f*expf(-drawn*4.1f))+hueLight(b.hue)*(.31f*expf(-lettered*13)+.11f*expf(-lettered*4.1f));
 return halo*((.6f+.8f*broad)*(1-.5f*slat)*flicker(b.id,seconds));
}
D V menuBoard(const Board& b,float x,float y,float px,float broad,float fine,V& base){
 constexpr float pitch=.147f,unit=.0137f;
 float dust=broad+.5f*(fine-.5f),half=.5f*b.w,top=.5f*b.h-.07f-y,mark=0;
 base=mix(v(.027f,.041f,.037f),v(.083f,.091f,.081f),dust);
 int row=int(floorf(top/pitch)),column=x<0?0:1;
 if(top>0&&row<int((b.h-.11f)/pitch)){
   bool title=row+column==0;
   float across=(column?x:x+half)-.07f,up=(pitch-(top-row*pitch))/unit-1.7f,cost=half-.07f-15*unit;
   U key=b.key+U(row*2+column)*97u;
   float gap=script::written(title?b.name:keeper(key,3+int(key%3)),across/unit,up,{.41f,.57f});
   if(!title)gap=fminf(gap,script::written(keeper(key+7,2),(across-cost)/unit,up,{.41f,.57f}));
   mark=ink(gap*unit,px,.0067f)*(.71f+.4f*dust);
   base=mix(base,title?v(.71f,.27f,.13f):key%5==0?v(.67f,.49f,.19f):v(.63f,.59f,.49f),mark);
 }
 return base*bulbWarm()*(.17f+.97f*expf(-1.7f*(.5f*b.h+.09f-y)));
}
TABLE U ground[8]={0x7c2418,0x1f4f4d,0xc9b78c,0x27324a,0x8f2a1c,0x24505c,0xd0c09a,0xb07a28};
TABLE U figure[8]={0xe6cf98,0xe0b860,0x7a2016,0xe0d4b8,0xecdcb4,0xe8d8ac,0x8a2418,0x3a1c14};
D V pigment(const Board& b,V p,V n,float x,float y,float px,float mark,float broad,float fine,float run,V& base,float& gloss){
 bool cloth=b.style==BANNER;
 int scheme=int(b.key>>5&3)+4*cloth;
 float edge=inside(x,y,b.w,b.h),wear=.6f*broad+.4f*fine;
 float border=cloth?.5f*ease(.047f+px,.047f-px,edge):.8f*ease(.011f+.6f*px,.011f-.6f*px,fabsf(edge-.071f))*fminf(1,.022f/px);
 base=mix(tint(ground[scheme]),tint(figure[scheme]),fmaxf(mark,border))*(.79f+.4f*(wear-.2f));
 if(cloth){
   gloss=.03f;
   return base*v(1.02f,.6f,.29f)*(.23f+.31f*ease(.5f*b.h,-.5f*b.h,y));
 }
 gloss=.11f;
 float plank=line(y/.27f+.5f,.03f)*ease(.05f,.013f,px),chipped=ease(.59f,.66f,wear+.1f*ease(.1f,0,edge));
 base=mix(base,v(.14f,.091f,.055f),.83f*chipped)*((1-.41f*plank)*(1-.37f*ease(.55f,.75f,run)*ease(-.1f*b.h,.5f*b.h,y)));
 V light=v(.061f,.049f,.041f);
 int lamps=necks(b);
 ROLLED
 for(int k=0;k<lamps;k++){
   V to=neck(b,k)-p;
   float r2=dot(to,to);
   light=light+v(1.09f,.68f,.33f)*(.61f*sat(dot(n,unit(to)))/(.047f+r2));
 }
 return base*light;
}
D V face(const Board& b,V p,V n,V d,float px,float seconds,V& base,float& gloss){
 V e=p-b.c;
 float x=dot(e,b.right),y=e.y,w=b.w,h=b.h;
 px=px/sqrtf(fmaxf(.09f,-dot(n,d)));
 float broad=noise(p*2.1f),fine=noise(p*11.f),run=noise(v(x*9,y*.7f,b.id*3.1f));
 gloss=.13f;
 if(b.style==TUBES)return tubeBoard(b,x,y,px,broad,seconds,base);
 if(b.style==MENU)return menuBoard(b,x,y,px,broad,fine,base);
 float mark=ink(lettering(b,x,y,{.32f,.56f}),px,.025f);
 if(b.style!=BACKLIT&&b.style!=STACK)return pigment(b,p,n,x,y,px,mark,broad,fine,run,base,gloss);
 Hue hue=b.hue;
 U key=b.key;
 bool inverse=key>>9&1;
 float power=flicker(b.id,seconds);
 if(b.style==STACK){
   h=cellTall(b);
   int k=int(fminf(cells-1.f,fmaxf(0,(.5f*b.h-y)/h)));
   y-=.5f*b.h-(k+.5f)*h;
   h-=.085f;
   key=hash32(key+U(k)*57u);
   if(k)hue=Hue(key%hues);
   inverse=k%2==0;
   power=key%7==2?.23f:.71f+.4f*fract(key*.0001f);
 }
 float edge=inside(x,y,w,h),across=x/w,along=y/h;
 if(w>h){float t=across;across=along;along=t;}
 float dead=key%3==0?1-.71f*ease(.13f,.19f,along):1;
 power*=(.79f+.21f*cosf(4*PI*across))*dead*(.41f+.59f*ease(0,.11f,edge))*(.76f+.34f*run+.14f*fine)*(1-.31f*ease(.09f,0,y+.5f*h));
 V glow=hueLight(hue);
 V c=(inverse?mix(glow*.47f,v(1.21f,.97f,.61f),mark):mix(v(.61f,.43f,.21f),glow*v(.17f,.09f,.09f),mark))*power;
 base=c*.6f+rgb(.03f);
 return c;
}
D V paper(V p,V n,V d,int id,float px,float seconds,V& base){
 Lantern a=lantern(id,seconds);
 V q=p-a.top,out=q-a.axis*dot(q,a.axis);
 float s=sat(dot(q,a.axis)/a.h),facing=fabsf(dot(n,d));
 V e=a.down(.53f*a.h)-p;
 V miss=e-d*dot(e,d);
 float r2=dot(e,e)/(a.r*a.r),core=expf(-6.1f*dot(miss,miss)/(a.r*a.r));
 float round=dot(out,cross(a.axis,a.across))*copysignf(1,dot(out,a.across));
 int hoops=int(roundf(a.h/.049f));
 float wide=px*hoops/(a.h*fmaxf(.3f,facing)),hoop=line(s*hoops+.5f,.17f)*ease(.6f,.21f,wide);
 V patch=v(float(a.key%61),0,float(id));
 float mottle=noise(q*3.1f+patch),stain=ease(.55f,.73f,noise(q*1.9f-patch));
 float scorch=ease(.21f,.0f,s)*.5f+ease(.86f,1.f,s)*.37f;
 float body=1.31f/(.61f+r2)*(.47f+.53f*facing);
 V skin=paperHue(a.hue),heart=mix(skin,v(1.21f,.79f,.37f),.37f);
 float hold=(1-.43f*hoop)*(1-scorch)*(1-.41f*stain)*(.89f+.38f*mottle);
 V c=(skin*(.21f+.53f*body)+heart*(.67f*core))*hold;
 if((id>>5)==3){
   constexpr float unit=.047f;
   float mark=ink(unit*script::illustrated(int(tradeOf(stallOf(id),sideOf(id))),round/unit+3.5f,(.5f-s)*a.h/unit+3.5f,{.37f,.37f}),px/fmaxf(.3f,facing),.017f);
   c=mix(c,c*v(.31f,.051f,.037f),.93f*mark);
 }
 base=c*.5f+skin*.1f;
 return c;
}
D V shine(V p,V n,V d,float seed,float px,float shutter,V& base,float& gloss){
 int tag=int(seed),id=tag&255;
 float seconds=P.time+shutter/48.f,facing=sat(-dot(n,d));
 gloss=.04f;
 if(tag>>8<=TUBE){
   Board b=trade::board(id);
   if(tag>>8==FACE)return face(b,p,n,d,px,seconds,base,gloss);
   V e=p-b.c,hue=hueLight(emblem(b,dot(e,b.right),e.y)?partner(b.hue):b.hue);
   base=hue*.4f+rgb(.05f);
   return (hue*(.77f+.31f*facing)+(hue*.1f+rgb(.071f))*(facing*facing*facing))*flicker(id,seconds);
 }
 switch(tag>>8){
 case SKIN:return paper(p,n,d,id,px,seconds,base);
 case BULB:
   base=rgb(.5f);
   return v(1.51f,.93f,.41f)*(.6f+.6f*facing);
 default:
   base=v(.5f,.4f,.25f);
   return v(1.37f,.77f,.29f)*(.61f+.47f*facing);
 }
}
ONCE V spill(float seed){
 int tag=int(seed),part=tag>>8;
 if(part>SKIN)return v(6.7f,3.54f,1.34f);
 V hue=hueLight(hueOf(tradeOf(stallOf(tag),sideOf(tag))));
 return part==FACE?hue*.37f:part==TUBE?hue*3.1f:v(4.9f,1.83f,.57f);
}
ONCE V steam(V c,V o,V d,float t,float shutter){
 int side=d.x>0?1:-1;
 float at=(side*9.4f-o.x)/d.x;
 if(o.y>40||o.y<0||fabsf(o.x)>9||fabsf(d.x)<.004f||at>70)return c;
 int index=stalls::lotAt(o+d*at);
 Stand s=shopAt(index,side);
 at=(s.p.x-side*1.71f-o.x)/d.x;
 V p=o+d*at;
 float z=p.z-s.p.z,rise=p.y-1.57f;
 if(tradeOf(index,side)>TEA||fabsf(z)>.5f*s.length-.5f||rise<0||p.y>s.top||t<at)return c;
 float seconds=P.time+shutter/48.f,drift=z+.13f*sinf(1.1f*seconds+rise*2.1f+index)*rise;
 float puff=noise(v(drift*3.7f+index*5,rise*1.9f-seconds*1.31f,seconds*.27f)),curl=noise(v(drift*9.1f,rise*5.3f-seconds*2.7f,seconds*.61f+index));
 float body=ease(.43f,.79f,.71f*puff+.29f*curl)*fminf(1,4.7f*rise)*ease(s.top-1.71f,.57f,rise)*(.55f+.45f*sinf(z*1.7f+index));
 float thick=body*fminf(1.9f,.31f/fabsf(d.x))*fminf(1,3.1f*(t-at));
 return mix(c,v(.47f,.32f,.19f)*(.71f+.29f*rise),1-expf(-1.31f*thick));
}
ONCE V finish(V p,V n,V d,U mat,float seed,float px,float shutter,V& base,float& gloss){
 return mat==TRADE_GLOW?shine(p,n,d,seed,px,shutter,base,gloss):ware(p,n,d,seed,px,base,gloss);
}
}
