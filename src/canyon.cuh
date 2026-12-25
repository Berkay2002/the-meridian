#pragma once
#include "canyon_layout.h"
#include "trade_layout.h"
namespace trade{D V hueLight(Hue hue);}
D V canyonOffices(V d,V n,float a,float b,float pane,float bank,float glass,float px){
 float occupied=ease(.53f,.78f,.42f*pane+.31f*bank+.27f*hash2(a*.58f,b));
 float room=fract(a*3+.42f*(d.x*n.z-d.z*n.x));
 float floor=fract(b+.32f*d.y);
 float shade=.42f+.58f*ease(.08f,.18f,room)*ease(.93f,.81f,room);
 float blinds=ease(.08f,.16f,fract(b))*ease(.926f,.83f,fract(b));
 float partitions=.38f+.62f*ease(.14f,.22f,floor)*ease(.94f,.78f,floor);
 float desk=1-.53f*ease(.33f,.21f,floor)*ease(.74f,.38f,room);
 float inset=shade*blinds*partitions*desk+.51f*line(floor-.76f,.021f);
 float scatter=glass*(.22f+.78f*occupied)*mix(.44f,inset,ease(1.63f,.28f,px));
 V lamp=mix(v(1.11f,.63f,.28f),v(.24f,.52f,.58f),hash2(a*.29f,b*.62f));
 return lamp*scatter*(.09f+.89f*occupied)*ease(4.5f,.66f,px);
}

namespace canyon {
D float soft(float x,float edge,float blur){return ease(edge-blur,edge+blur,x);}
D float band(float x,float lo,float hi,float blur){return soft(x,lo,blur)*(1-soft(x,hi,blur));}
D float covered(float x,float lo,float hi,float reach){return sat((fminf(hi,x+reach)-fmaxf(lo,x-reach))/(2*reach));}
D V sweep(V n,V d,float px){
 V a=v(dot(d,P.a.f)/dot(P.a.f,P.a.f),dot(d,P.a.r)/dot(P.a.r,P.a.r),dot(d,P.a.u)/dot(P.a.u,P.a.u));
 V turned=unit(P.b.f*a.x+P.b.r*a.y+P.b.u*a.z)-d;
 float distance=px*P.height/(2*len(P.a.u)),open=shutterShare(),into=dot(d,n);
 V moved=(P.b.o-P.a.o+turned*distance)*open;
 return moved-d*(dot(moved,n)/copysignf(fmaxf(.08f,fabsf(into)),into));
}
D float groove(float x,float pitch,float width,float px){
 float f=fabsf(fract(x/pitch+.5f)-.5f)*pitch;
 return mix(width/pitch,1-soft(f,.5f*width,.5f*px+.004f),ease(.62f,.2f,px/pitch));
}
D float speckle(V q,float size,float px){return mix(.5f,noise(q),ease(.9f,.35f,px/size));}
D float cell(float a,float b,float px,float size){return mix(.5f,hash2(a,b),ease(.8f,.3f,px/size));}

D V stoneHue(U k){
 return k==LIME?v(.232f,.219f,.196f):k==SLATE?v(.131f,.153f,.171f):k==OCHRE?v(.274f,.196f,.121f):k==CHALK?v(.331f,.326f,.305f):
        k==RUSSET?v(.196f,.106f,.075f):k==SOOT?v(.083f,.084f,.087f):k==JADE?v(.119f,.162f,.139f):v(.334f,.283f,.212f);
}
D V brickHue(U k){
 return k==LIME?v(.216f,.187f,.156f):k==SLATE?v(.118f,.133f,.147f):k==OCHRE?v(.262f,.161f,.086f):k==CHALK?v(.292f,.281f,.257f):
        k==RUSSET?v(.185f,.09f,.062f):k==SOOT?v(.093f,.078f,.07f):k==JADE?v(.112f,.153f,.141f):v(.306f,.25f,.177f);
}
D V paintHue(U k){
 return k==LIME?v(.187f,.193f,.191f):k==SLATE?v(.083f,.117f,.143f):k==OCHRE?v(.342f,.193f,.052f):k==CHALK?v(.331f,.337f,.33f):
        k==RUSSET?v(.217f,.067f,.036f):k==SOOT?v(.043f,.045f,.047f):k==JADE?v(.054f,.111f,.089f):v(.311f,.262f,.18f);
}
D V clothHue(U k){
 return k==LIME?v(.33f,.31f,.27f):k==SLATE?v(.121f,.194f,.29f):k==OCHRE?v(.53f,.29f,.07f):k==CHALK?v(.38f,.37f,.34f):
        k==RUSSET?v(.43f,.09f,.055f):k==SOOT?v(.09f,.09f,.11f):k==JADE?v(.08f,.27f,.22f):v(.41f,.32f,.21f);
}

D V muted(V c,float k){return mix(c,rgb(dot(c,v(.3f,.55f,.15f))),k);}

D V chamber(V x,V n,V d,Lattice g,float px,V& base,float& gloss){
 V h=compass(n);
 float W=bay(g.bay),H=storey(g.storey);
 float a=column(x,h,g),b=floors(x,g),i=floorf(a),j=floorf(b);
 float key=float(g.use*37+g.hue*11);
 bool wide=W<4.5f&&hash2(floorf(i*.5f)+key,j+91)>.52f;
 float c=wide?2*floorf(i*.5f):i,w=wide?2*W:W,p=(a-c)*W,q=(b-j)*H;
 float id=hash2(c+key,j+5),id1=hash2(c+key+71,j+33),id2=hash2(c+key+19,j+67),id3=hash2(c+key+47,j+11);
 float sharp=ease(.52f,.12f,px),known=ease(1.15f*W,.35f*W,px);
 float open=float(g.level)*.125f+.04f;
 float awake=id<open?1.f:id<open+.13f?.22f:.03f;
 V lamp=lampHue(g.hue);
 if(id1>.8f)lamp=lampHue((g.hue+1+U(id2*3))&3);
 lamp=lamp*(.72f+.56f*id3);
 V r=v(d.x*h.z-d.z*h.x,d.y,fmaxf(.05f,-(d.x*h.x+d.z*h.z)));
 bool shop=g.use==SHOP,hallway=g.use==HALLWAY,office=g.use==OFFICE,shed=g.use==WORKSHOP||g.use==STORE||g.use==PLANT;
 float D0=shop?4.6f:hallway?9.f:shed?7.5f:2.7f+2.4f*id2;
 float tx=(r.x>0?w-p:p)/fmaxf(1e-4f,fabsf(r.x)),ty=(r.y>0?H-q:q)/fmaxf(1e-4f,fabsf(r.y)),tz=D0/r.z;
 float t=fminf(tx,fminf(ty,tz));
 float hx=p+r.x*t,hy=q+r.y*t,hz=r.z*t,blur=.5f*px+.02f;
 bool back=t==tz,flat=!back&&t==ty;
 V plaster=id2<.3f?v(.62f,.52f,.4f):id2<.55f?v(.41f,.52f,.47f):id2<.8f?v(.66f,.62f,.55f):v(.57f,.31f,.21f);
 if(shed)plaster=mix(v(.36f,.35f,.32f),v(.24f,.3f,.31f),id2);
 if(office)plaster=mix(v(.6f,.61f,.59f),v(.47f,.41f,.33f),id2);
 V skin=plaster;
 float fixture=0,cover=0;V glowing=rgb(0);
 if(flat&&r.y>0){
   skin=rgb(.62f);
   if(office||shop){
     float s=band(fract(hx/1.8f),.36f,.64f,blur/1.8f)*band(fract(hz/2.4f),.12f,.88f,blur/2.4f);
     fixture=mix(.21f,s,sharp);
   }
   if(shed)skin=skin*(.5f+.5f*groove(hx,1.2f,.5f,px));
 }else if(flat){
   skin=mix(v(.23f,.13f,.07f),v(.2f,.2f,.19f),float(!(g.use==HOME)));
   if(g.use==HOME)skin=mix(skin,clothHue(U(id3*8)),band(hx/w,.22f,.78f,.03f)*band(hz/D0,.25f,.8f,.03f)*.8f);
 }else if(back){
   if(g.use==HOME){
     float door=band(hx,.72f*w-.45f,.72f*w+.45f,blur)*(1-soft(hy,2.05f,blur));
     skin=mix(skin,id3>.5f?v(.9f,.62f,.34f):v(.12f,.075f,.045f),door*sharp);
     float cx=w*(.2f+.2f*id3),frame=band(hx,cx-.42f,cx+.42f,blur)*band(hy,1.45f,2.05f,blur);
     skin=mix(skin,clothHue(U(id1*8))*.7f,frame*sharp);
     float shelf=band(hx,.03f*w,.36f*w,blur)*band(hy,.05f,1.18f,blur);
     skin=mix(skin,v(.19f,.1f,.055f)*(.7f+.6f*cell(hx/.22f,floorf(hy/.38f),px,.22f)),shelf*sharp);
   }else if(shop||g.use==STORE){
     float row=floorf(hy/.52f),item=hx/(.24f+.2f*hash2(row,c));
     V goods=clothHue(U(8*hash2(floorf(item)+c*7,row+j*3)))*(.5f+.7f*hash2(item*1.7f,row));
     float plank=1-soft(fract(hy/.52f),.1f,.05f);
     skin=mix(skin*.8f,mix(goods,v(.13f,.07f,.04f),plank),.88f*(1-soft(hy,.72f*H,.1f))*sharp+.4f*(1-sharp));
   }else if(office){
     float glassy=band(fract(hx/2.1f),.05f,.95f,blur);
     skin=skin*(.55f+.45f*glassy)*(1-.4f*band(hy,2.05f,2.2f,blur));
     if(id3>.55f)skin=mix(skin,v(.19f,.12f,.07f)*(.6f+.9f*cell(hx/.12f,floorf(hy/.36f),px,.12f)),(1-soft(hy,2,blur))*.8f*sharp);
   }else if(g.use==STAIR){
     float zig=fabsf(fract(hx/w)-.5f)*2;
     skin=mix(skin,v(.09f,.1f,.11f),band(hy/H-zig*.8f,.0f,.16f,.02f));
   }else{
     skin=skin*(.6f+.4f*groove(hx,2.4f,1.9f,px));
     skin=mix(skin,v(.08f,.085f,.09f),band(fract(hx/3.1f+id),.3f,.62f,.02f)*(1-soft(hy,1.4f+2.2f*id3,blur))*sharp);
     skin=mix(skin,v(.31f,.18f,.07f),band(hy,.62f*H,.62f*H+.24f,blur)+band(hy,.7f*H,.7f*H+.12f,blur));
   }
 }else skin=skin*.78f;
 V source=v(w*(.35f+.3f*id3),H*.8f,D0*.5f);
 V to=source-v(hx,hy,hz);
 float reach=shed||hallway?.05f:.16f;
 float fall=1.f/(1+reach*dot(to,to));
 float corner=ease(0,.45f,fminf(fminf(hx,w-hx),fminf(hy,H-hy)+(flat?1.f:0.f))+.12f);
 V inside=skin*(fall*(office||shop?1.05f:1.35f)*(.68f+.32f*corner))+rgb(2.1f*fixture);
 float zm=D0*(.34f+.24f*id3),tm=zm/r.z;
 if(tm<t){
   float mx=p+r.x*tm,my=q+r.y*tm;
   float top=office?1.12f:shed?1.05f+1.1f*id2:shop?1.02f:.76f;
   float span=office||shop?.94f*w:shed?.3f*w:.7f+.4f*id2,cx=office||shop?.5f*w:w*(.3f+.4f*id1);
   float table=band(mx,cx-.5f*span,cx+.5f*span,blur)*(1-soft(my,top,blur));
   if(!office&&!shop&&!shed)table*=fmaxf(soft(my,top-.09f,blur),soft(fabsf(mx-cx),.5f*span-.09f,blur));
   cover=table;
   V thing=office?v(.055f,.05f,.047f):shed?v(.05f,.056f,.06f):v(.083f,.046f,.025f);
   if(office){
     float desk=floorf(mx/1.5f),screen=band(fract(mx/1.5f),.3f,.68f,blur/1.5f)*band(my,1.05f,1.42f,blur)*float(hash2(desk+c*5,j)>.35f);
     glowing=glowing+v(.23f,.52f,.62f)*(screen*sharp*.9f);cover=fmaxf(cover,screen);
   }
   int crowd=shop?3:office?2:1;
   for(int k=0;k<crowd;k++){
     float f=hash2(c*3+k*17+key,j*5+k);
     if(f>(shop?.75f:.46f))continue;
     float tall=1.55f+.3f*hash2(c+k*9,j+2),lean=w*(.12f+.76f*hash2(c+k*13,j+key));
     float u=fabsf(mx-lean),shape=my<tall*.8f?.13f+.1f*ease(0,.75f*tall,my)*ease(tall*.86f,tall*.7f,my):sqrtf(fmaxf(0.f,.0121f-(my-.9f*tall)*(my-.9f*tall)));
     float body=(1-soft(u,shape,blur))*(1-soft(my,tall,blur));
     thing=mix(thing,clothHue(U(8*hash2(c+k,j+77)))*.22f,body);cover=fmaxf(cover,body);
   }
   inside=mix(inside,thing*(.5f+.6f*fall),cover*sharp);
   if(!office&&!shop){
     float cx1=source.x,shade=1-soft(fabsf(mx-cx1),.24f-.3f*(my-H*.7f),blur);
     shade*=band(my,.7f*H,.7f*H+.26f,blur);
     float cord=band(mx,cx1-.02f,cx1+.02f,blur)*soft(my,.7f*H+.2f,blur);
     glowing=glowing+rgb(2.2f*shade*sharp);inside=inside*(1-.8f*cord*sharp);
   }
 }
 V air=lamp*(inside+glowing)*awake;
 float drape=0;V cloth=clothHue(U(id2*8));
 float across=p/w;
 if(g.use==HOME){
   float shut=id1>.72f?.42f+.12f*id3:.1f+.12f*id3;
   drape=1-band(across,shut,1-shut,.01f+.4f*px/w);
   drape*=.86f+.14f*groove(p,.19f,.09f,px);
   if(id3>.86f)drape=1;
 }else if(office){
   float level=H*(1-.55f*id3*id3);
   drape=soft(q,level,blur)*(.55f+.45f*groove(q,.12f,.07f,px));cloth=v(.55f,.53f,.47f);
 }
 V lit=lamp*cloth*(.52f*awake);
 air=mix(air,lit,drape*(.35f+.65f*sharp));
 if(g.use==PLANT||g.use==STORE)air=air*.6f;
 float grime=noise(v(a*1.7f,b*1.3f,j*.37f));
 float pane=(.82f+.3f*grime)*(1-.5f*ease(.14f,0,q/H)*grime);
 V average=lamp*(plaster*.42f)*(awake*.7f);
 V typical=lampHue(g.hue)*(open*.17f);
 V seen=mix(typical,mix(average,air,ease(.95f,.24f,px)),known);
 base=v(.021f,.026f,.03f)+skin*(.05f*sharp);gloss=.27f+.24f*grime;
 float glance=powf(1-sat(-dot(n,d)),4);
 return seen*(pane*(1-.6f*glance))*(shop?1.15f:hallway?.86f:.8f)+v(.035f,.055f,.07f)*glance;
}

D V weathered(V base,V x,V n,Skin s,float a,float b,float px,float strength){
 float H=storey(s.storey),q=b/H-s.lift/32.f;
 float under=1-fract(q),seedling=s.grain*3.7f;
 float drip=speckle(v(a*2.3f,b*.16f+seedling,floorf(q)*5.1f),.5f,px);
 float wide=noise(v(a*.21f,b*.037f,seedling));
 float grit=speckle(v(a*4.7f,b*4.1f,x.z*.7f),.24f,px);
 bool lit=s.wet==7;
 float wet=lit?.1f:s.wet*.14f;
 if(lit)strength*=.42f;
 float run=ease(.43f,.78f,.62f*drip+.38f*wide)*ease(.95f,.08f,under)*(.35f+wet);
 float soot=ease(.38f,.74f,wide)*(.28f+.5f*wet);
 base=base*(1-strength*sat(run+soot*.7f));
 base=mix(base,base*v(.72f,.83f,.66f)+v(.005f,.012f,.006f),wet*ease(.52f,.71f,wide)*.8f);
 return base*(.86f+.28f*grit);
}
D float shelter(V x,V n){
 float deep=mix(1.f,.55f,ease(51,74,fabsf(x.x))*ease(1770,1600,x.y));
 float lane=x.x>0?-n.x:n.x;
 return deep*(.74f+.46f*sat(lane)+.24f*n.y+.1f*sat(-n.z));
}
D float uplight(float a,float b,Skin s){
 float H=storey(s.storey),q=(b/H-s.lift/32.f);
 q=(q-floorf(q))*H;
 float side=(fract(a/4.2f)-.5f)*4.2f;
 return 1.f/(1+.045f*q*q)*(.45f+.55f/(1+.6f*side*side*(1+.05f*q)));
}

constexpr float penTall=8.4f;
D V cream(){return v(.74f,.63f,.43f);}
D V tubes(V hue,float gap,float mark){return hue*(1.61f*mark+.17f*expf(-1.1f*fmaxf(0,gap))+.011f);}
D float legible(float gap,float blur){return mix(.29f,script::inked(gap,blur),ease(4.1f,1.7f,blur));}
D V writing(V x,V n,V d,Sign s,float px,V& base,float& gloss){
 V h=compass(n),swept=sweep(n,d,px);
 bool picture=(s.manner&PICTURE)!=0;
 float tall=glyph(s.size),wide=glyphWide(s.size,s.manner),unit=tall/penTall;
 float a=along(x,h)/wide-s.shift/32.f,b=x.y/tall-s.lift/32.f;
 float blur=(px+.27f*len(v(along(swept,h),swept.y,0)))/unit;
 float u=(.5f-fract(a))*wide/unit,w=(fract(b)-.5f)*penTall;
 U id=hash32(U(int(floorf(a))*7+int(floorf(b))*131)+s.key*977u);
 int letter=1+int((id>>16)%U(script::glyphs));
 float gap=picture?script::illustrated(int(s.key)%script::pictures,.87f*u+3.5f,.87f*w+3.3f,{.31f,.61f}):
                   script::outline(script::glyph(letter),u+.5f*script::advance(letter)-.5f,w+3.6f,{.36f,.71f});
 float mark=legible(gap,blur),live=(id>>8&15)?.83f+.02f*float(id>>12&15):.14f;
 V hue=trade::hueLight(trade::Hue(s.hue));
 U manner=s.manner&3;
 if(manner==PAINTED){
   float wear=noise(x*1.3f);
   base=mix(hue*hue*.23f+hue*.03f,cream(),mark)*(.71f+.5f*wear);gloss=.16f;
   return base*v(.47f,.36f,.23f);
 }
 base=v(.03f,.033f,.037f);gloss=.18f;
 if(manner==LIGHTBOX)return mix(cream(),hue,.45f)*((.61f-.56f*mark)*(.8f+.2f*live));
 return tubes(hue,gap,mark)*live;
}
D V banner(V x,V n,V d,float seed,float px){
 constexpr int rows=5;
 bool grand=seed>.85f;
 float high=grand?59.f:43.f,tall=high/rows,unit=tall/(penTall+.4f);
 trade::Trade t=grand?trade::FISH:seed<.3f?trade::BAKERY:trade::NOODLES;
 float across=(fract((x.z+2390)/170.f+.5f)-.5f)*170.f*(x.x>0?-1.f:1.f),down=1460+.5f*high-x.y;
 int row=int(floorf(down/tall));
 V swept=sweep(n,d,px),hue=trade::hueLight(grand?trade::TEAL:seed<.3f?trade::VERMILION:trade::AMBER);
 float blur=(px+.27f*len(swept))/unit,u=across/unit,w=(.5f-fract(down/tall))*(penTall+.4f),gap=script::apart;
 if(row==0)gap=script::illustrated(int(t),.83f*u+3.5f,.83f*w+3.3f,{.37f,.73f});
 else if(row<rows){
   int letter=script::letterAt(trade::nameOf(t),row-1);
   gap=script::outline(script::glyph(letter),.86f*u+.5f*script::advance(letter)-.5f,.9f*w+3.6f,{.43f,.87f});
 }
 float edge=fabsf(fabsf(across)-7.3f),beads=ease(.45f,.27f,edge)*(.36f+.64f*float(fract(x.y*.17f-.72f*P.time)>.42f));
 return tubes(hue,gap,legible(gap,blur))+hue*(.47f*beads);
}

D V finish(V x,V n,V d,Face f,float px,V& base,float& gloss){
 U m=f.mat;
 V h=compass(n);
 bool level=fabsf(n.y)>.6f;
 if(m==CANYON_ROOM)return chamber(x,n,d,lattice(f.seed),px,base,gloss);
 if(m==CANYON_LAMP){
   Lattice g=lattice(f.seed);
   base=rgb(.3f);gloss=.1f;
   float rib=g.use==1?1:.82f+.18f*groove(x.y,.12f,.06f,px);
   float worn=.72f+.56f*hash2(g.shift+3,g.hue+9);
   return lampHue(g.hue)*((g.use==1?3.3f:4.6f)*rib*worn);
 }
 if(m==CANYON_SIGN)return writing(x,n,d,sign(f.seed),px,base,gloss);
 if(m==CANYON_INSIDE||m==CANYON_PAVING){
   Lattice g=lattice(f.seed);
   float H=storey(g.storey),W=bay(g.bay),b=floors(x,g),glow=0,shade=1;
   V tone=v(.21f,.205f,.193f),lamp=lampHue(g.hue);
   if(m==CANYON_INSIDE){
     float a=column(x,h,g),i=floorf(a),p=fract(a),q=fract(b),A=p*W,B=q*H;
     float da=(p-.5f)*W,db=(.84f-q)*H;
     glow=1.f/(1+.13f*(da*da+db*db));
     float id=hash2(i+g.use*7,floorf(b)*3+g.hue),id1=hash2(i+41,floorf(b)+g.use);
     tone=mix(stoneHue(U(id1*5)),v(.27f,.24f,.2f),.5f);
     tone=tone*(1-.45f*groove(a*W,W,.24f,px));
     float dado=1-soft(B,1.25f,.5f*px+.02f);
     tone=mix(tone,muted(paintHue(U(8*hash2(floorf(b),g.use+3))),.4f),dado*.72f);
     tone=tone*(1-.5f*band(B,1.22f,1.32f,.5f*px+.01f));
     if(id<.42f){
       float door=band(A,.3f*W,.3f*W+1.25f,.5f*px+.01f)*(1-soft(B,2.4f,.5f*px+.01f));
       tone=mix(tone,paintHue(U(id*19)&7)*.7f,door);
       glow+=.9f*door*band(B,1.5f,2.1f,.03f)*band(A,.3f*W+.3f,.3f*W+.95f,.03f);
     }else if(id<.74f){
       float rack=band(A,.14f*W,.86f*W,.5f*px+.02f)*(1-soft(B,.62f*H,.05f));
       float row=floorf(B/.62f),item=A/(.3f+.35f*hash2(row,i));
       V goods=clothHue(U(8*hash2(floorf(item)+i*5,row+9)))*(.35f+.45f*hash2(item+3,row));
       tone=mix(tone,mix(v(.08f,.07f,.06f),goods,band(fract(B/.62f),.14f,.86f,.04f)),rack*ease(.5f,.12f,px)*.9f);
     }else{
       float run=band(fract(A/.7f),.2f,.72f,.03f)*soft(B,.5f*H,.05f);
       tone=mix(tone,v(.2f,.11f,.05f),run*.6f);
     }
     tone=weathered(tone,x,n,Skin{g.storey,g.lift,0,0,g.shift,3},a*W,x.y,px,.6f);
   }else{
     bool cross=g.use==1;
     float a=(cross?x.x:x.z)/W-g.shift/32.f,e=cross?x.z:x.x,p=fract(a);
     bool top=n.y>0;
     float dy=top?.84f*H:.3f,da=(p-.5f)*W;
     float depth=cross?0:ease(30,2,fabsf(fabsf(x.x)-52));
     glow=(top?1.f:1.5f)/(1+.13f*(da*da+dy*dy))*(.45f+.55f*depth);
     float joint=fmaxf(groove(a*W,1.2f,.03f,px),groove(e,1.2f,.03f,px));
     float slab=cell(floorf(a*W/1.2f),floorf(e/1.2f),px,1.2f),spill=noise(v(x.x*.31f,2.7f,x.z*.27f));
     tone=mix(v(.13f,.133f,.131f),v(.215f,.196f,.166f),slab)*(1-.55f*joint);
     tone=tone*(.62f+.6f*noise(v(x.x*1.7f,x.y*.1f,x.z*1.5f)));
     if(!top)tone=tone*(.55f+.45f*groove(a*W,W*.5f,W*.4f,px));
     gloss=top?.05f+.3f*ease(.5f,.68f,spill):.02f;
     tone=tone*(1-.35f*ease(.5f,.68f,spill));
   }
   base=tone;
   if(m==CANYON_INSIDE)gloss=.05f;
   return tone*lamp*(glow*(.22f+.42f*g.level)*shade);
 }
 Skin s=skin(f.seed);
 float a=level?x.x:along(x,h),b=level?x.z:x.y;
 float tone=.79f+.03f*s.tone,seed=s.grain*1.31f;
 float sharp=ease(.5f,.08f,px);
 if(m==CANYON_STONE||m==CANYON_CONCRETE){
   bool cast=m==CANYON_CONCRETE;
   float course=cast?2.7f:.9f,run=cast?3.6f:1.9f;
   float j=floorf(b/course),off=fract(j*.5f)*run*(cast?0:1)+seed;
   float joint=fmaxf(groove(b,course,cast?.045f:.035f,px),groove(a+off,run,cast?.045f:.035f,px));
   float block=cell(floorf((a+off)/run),j+seed,px,course);
   base=stoneHue(s.palette)*tone*(cast?.78f:1.f);
   base=base*(.82f+.36f*block)*(1-.52f*joint);
   if(cast){
     float ties=groove(a+off+.5f,1.8f,.07f,px)*groove(b+.6f,1.35f,.07f,px);
     base=base*(1-.6f*ties*sharp);
   }else{
     float chip=ease(.66f,.79f,speckle(v(a*2.1f,b*2.9f,seed),.4f,px));
     base=base*(1-.3f*chip);
   }
   base=weathered(base,x,n,s,a,b,px,level?.5f:.94f);
   gloss=.03f+.012f*s.wet;
 }else if(m==CANYON_BRICK){
   bool glazed=s.palette==JADE||s.palette==CREAM||s.palette==CHALK;
   float course=glazed?.3f:.15f,run=glazed?.3f:.44f,j=floorf(b/course),off=glazed?0:fract(j*.5f)*run;
   float joint=fmaxf(groove(b,course,.022f,px),groove(a+off,run,.022f,px));
   float unit0=cell(floorf((a+off)/run),j,px,course),patch=cell(floorf(a/2.7f+seed),floorf(b/1.9f),px,1.9f);
   base=muted(brickHue(s.palette),.32f)*tone*(.7f+.36f*unit0+.24f*patch);
   base=mix(base,v(.17f,.155f,.14f),joint*(glazed?.35f:.55f));
   float lost=ease(.69f,.75f,noise(v(a*.33f+seed,b*.41f,7)))*(glazed?1.f:.5f);
   base=mix(base,v(.21f,.192f,.168f)*(.7f+.5f*unit0),lost*.8f);
   base=weathered(base,x,n,s,a,b,px,glazed?.7f:.86f);
   gloss=glazed?.3f*(1-lost)*(.7f+.5f*unit0):.025f;
 }else if(m==CANYON_STEEL||m==CANYON_SHUTTER){
   bool slats=m==CANYON_SHUTTER;
   base=muted(paintHue(s.palette),.3f)*tone*(slats?.9f:1.f);
   float seam=fmaxf(groove(a+seed,2.4f,.03f,px),groove(b,3.f,.04f,px));
   float rust=noise(v(a*.9f+seed,b*.23f,3.1f)),pit=speckle(v(a*5.3f,b*3.7f,seed),.2f,px);
   float eaten=ease(.6f,.78f,.62f*rust+.38f*pit+.035f*s.wet);
   if(slats)base=base*(.58f+.42f*groove(b,.17f,.1f,px));
   else{
     float rivet=groove(b,.32f,.06f,px)*groove(a+seed+.12f,2.4f,.06f,px);
     base=base*(1-.5f*seam)+rgb(.05f*rivet*sharp);
   }
   base=mix(base,mix(v(.142f,.055f,.022f),v(.067f,.034f,.02f),pit),eaten*.88f);
   base=weathered(base,x,n,s,a,b,px,.62f);
   gloss=(.22f-.17f*eaten)*(slats?.6f:1.f);
 }else if(m==CANYON_COPPER){
   V metal=s.palette==JADE?v(.103f,.194f,.166f):s.palette==OCHRE?v(.268f,.168f,.071f):v(.183f,.104f,.057f);
   float age=noise(v(a*.6f+seed,b*.17f,1.7f)),pit=speckle(v(a*4,b*2.6f,seed),.25f,px);
   base=mix(metal,v(.087f,.171f,.149f),ease(.5f,.74f,.7f*age+.3f*pit)*.7f)*tone*(1-.45f*groove(a+seed,1.6f,.035f,px));
   base=weathered(base,x,n,s,a,b,px,.5f);
   gloss=.33f-.2f*ease(.48f,.72f,age);
 }else if(m==CANYON_WOOD){
   float plank=floorf(a/.21f),grain=speckle(v(a*11,b*.8f,plank),.1f,px);
   base=mix(v(.153f,.083f,.042f),v(.108f,.092f,.074f),s.palette*.125f)*tone*(.7f+.34f*cell(plank,seed,px,.21f)+.24f*grain);
   base=base*(1-.55f*groove(a,.21f,.02f,px));gloss=.05f;
 }else if(m==CANYON_FABRIC){
   base=clothHue(s.palette)*tone;
   if(s.grain%3==0)base=mix(base,rgb(.33f)*tone,mix(.5f,band(fract(a/.62f),.5f,1,.02f),ease(.5f,.12f,px)));
   base=base*(.72f+.4f*noise(v(a*3.1f,b*1.1f,seed)));gloss=.02f;
   base=base*shelter(x,n);
   return base*v(.16f,.17f,.18f);
 }else{
   V leaf=mix(v(.047f,.092f,.033f),v(.112f,.142f,.042f),hash2(s.grain,s.tone));
   if(s.palette==RUSSET)leaf=v(.19f,.068f,.035f);
   if(s.palette==CHALK)leaf=v(.21f,.215f,.166f);
   float sprays=speckle(x*4.3f+rgb(seed),.23f,px),gaps=ease(.36f,.6f,.6f*sprays+.4f*speckle(x*9.7f,.11f,px));
   base=leaf*((.5f+.7f*noise(x*2.3f))*(.34f+1.02f*gaps))*tone;gloss=.04f;
   base=base*shelter(x,n);
   return base*v(.2f,.26f,.18f);
 }
 if(s.wet==7){
   float open=ease(49,46.5f,fabsf(x.x));
   V glow=base*v(1.62f,.93f,.41f)*(uplight(a,b,s)*(1-.45f*open));
   base=base*shelter(x,n)*open;
   return glow;
 }
 base=base*shelter(x,n);
 return rgb(0);
}
}
