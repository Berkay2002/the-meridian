#pragma once
#include "avenue_layout.h"

namespace avenue {
struct Palette{V stone,metal,frame,glass,lamp,wash;float polish,sheen,mullion,sill;};
D Palette palette(U order){
 V amber=v(1.62f,.89f,.37f),linen=v(1.34f,1.02f,.67f),paper=v(1.09f,1.03f,.89f),sky=v(.62f,.88f,1.06f);
 switch(order){
 case TENEMENT:return {v(.597f,.373f,.223f),v(.057f,.092f,.078f),v(.171f,.124f,.087f),v(.024f,.041f,.045f),amber,linen,.07f,.24f,.3f,.27f};
 case BANK:return {v(.187f,.177f,.179f),v(.421f,.263f,.114f),v(.083f,.056f,.031f),v(.029f,.034f,.036f),linen,amber,.34f,.42f,.34f,0};
 case TWIN:return {v(.337f,.371f,.386f),v(.327f,.369f,.391f),v(.131f,.167f,.186f),v(.026f,.081f,.108f),paper,sky,.17f,.43f,.13f,0};
 case RIGGERS:return {v(.291f,.243f,.201f),v(.387f,.231f,.131f),v(.071f,.053f,.041f),v(.027f,.048f,.054f),amber,paper,.06f,.27f,.3f,.21f};
 case CLINIC:return {v(.581f,.569f,.523f),v(.352f,.383f,.381f),v(.133f,.149f,.151f),v(.028f,.069f,.078f),paper,linen,.29f,.38f,.21f,0};
 case SIGNAL:return {v(.108f,.211f,.203f),v(.268f,.184f,.093f),v(.049f,.071f,.069f),v(.019f,.068f,.078f),linen,sky,.21f,.41f,.17f,0};
 case WORKS:return {v(.187f,.176f,.163f),v(.169f,.151f,.126f),v(.079f,.071f,.062f),v(.034f,.046f,.049f),paper,amber,.05f,.23f,.24f,.24f};
 case REGISTRY:return {v(.158f,.173f,.181f),v(.427f,.236f,.093f),v(.067f,.081f,.089f),v(.02f,.069f,.094f),linen,sky,.19f,.42f,.2f,0};
 default:return {v(.523f,.447f,.327f),v(.059f,.137f,.129f),v(.071f,.107f,.098f),v(.023f,.057f,.061f),linen,amber,.12f,.36f,.25f,.2f};
 }
}
D float stripes(float x,float half,float width){
 width=fmaxf(width,.0004f);
 auto area=[&](float s){float k=floorf(s+.5f);return k*2*half+fmaxf(-half,fminf(half,s-k));};
 return sat((area(x+.5f*width)-area(x-.5f*width))/width);
}
D float disc(float x,float y,float r,float soft){return ease(r+soft,r-soft,sqrtf(x*x+y*y));}
D float daylight(){return ease(.082f,.573f,P.sun.y);}
struct Wall{float u,y,wu,wy,slide,into;int facing;};
D Wall wall(V p,V n,V d,float px){
 Site place=site(p,P.terminal-1900);
 V q=turn(p-place.centre,place.yaw),face=turn(n,place.yaw),t=unit(v(n.z,0,-n.x));
 float into=fmaxf(.05f,-dot(d,n)),slide=dot(d,t);
 return {along(q,face),p.y,px*sqrtf(1+slide*slide/(into*into)),px*sqrtf(1+d.y*d.y/(into*into)),
         slide,into,int(roundf(face.x*6))*17+int(roundf(face.z*6))*5};
}
struct Interior{V colour;float light;};
D Interior interior(float a,float b,float width,float storey,float room,float sx,float sy,float key,float soft,bool homely){
 float low=.24f,high=storey-.52f;
 float side=sx>0?(width-a)/sx:a/fmaxf(1e-4f,-sx);
 float cap=sy>0?(high-b)/sy:(b-low)/fmaxf(1e-4f,-sy);
 float c=fmaxf(0,fminf(room,fminf(side,cap)));
 float x=a+sx*c,y=b+sy*c;
 float h0=hash2(key*911.f,3),h1=hash2(key*577.f,11),h2=hash2(key*1297.f,23);
 V paint=h0<.34f?v(.57f,.52f,.44f):h0<.55f?v(.39f,.47f,.45f):h0<.76f?v(.53f,.36f,.25f):h0<.9f?v(.35f,.38f,.47f):v(.44f,.21f,.16f);
 Interior o{paint,.62f+.38f*y/storey};
 if(c>=room-.001f){
   float panel=x/2.3f+3*h1,shelf=hash2(floorf(panel),key*313.f);
   if(shelf<.3f){
     float row=stripes(y/.46f,.09f,soft/.46f),book=hash2(x/.13f,floorf(y/.46f)+key*71);
     o.colour=mix(v(.17f,.1f,.055f),mix(v(.42f,.17f,.09f),v(.12f,.23f,.27f),book),.72f*(1-row));
   }else if(shelf<.46f&&y<2.35f){
     o.colour=paint*(fabsf(fract(panel)-.5f)<.21f?.21f:1.f);
   }else if(shelf<.72f){
     float dx=fabsf(fract(panel)-.5f)*2.3f,dy=fabsf(y-1.72f);
     if(dx<.62f&&dy<.44f)o.colour=dx>.56f||dy>.38f?v(.19f,.12f,.06f):mix(v(.5f,.31f,.12f),v(.11f,.29f,.34f),hash2(x*2.1f,y*2.7f+key*37));
   }
   o.light*=.81f;
 }else if(side<=cap)o.light*=.74f+.21f*ease(room,0,c);
 else if(sy>0){
   float lampRow=stripes(c/2.4f+.5f*h1,.17f,soft/2.4f)*(1-stripes(x/width,.09f,soft/width));
   o.colour=v(.61f,.59f,.55f);o.light=.47f+(homely?.52f:.97f)*lampRow;
 }else{
   float board=hash2(x/.7f,floorf(c/.7f)+key*17);
   o.colour=mix(v(.27f,.16f,.085f),v(.19f,.2f,.21f),h2)*(.84f+.31f*board);
   o.light*=1.06f;
 }
 for(int k=1;k>=0;k--){
   float z=k?room*(.4f+.27f*h2):.62f+.85f*h1;
   if(z>c)continue;
   float px=a+sx*z,py=b+sy*z-low;
   float unitWidth=k?1.86f:1.27f,cell=floorf(px/unitWidth),pick=hash2(cell+41*k,key*433.f);
   float dx=(fract(px/unitWidth)-.5f)*unitWidth;
   float seat=pick<.56f?(k?.84f+.51f*pick:.46f+.87f*pick):0;
   float object=py<seat&&fabsf(dx)<.42f*unitWidth?1.f:0;
   if(pick>.79f&&pick<.89f){
     float bush=disc(dx,(py-1.28f)*.76f,.41f+.14f*hash2(px*9,py*11),.05f);
     float pot=py<.52f&&fabsf(dx)<.19f?1.f:0;
     if(bush>.5f||pot>.5f||(fabsf(dx)<.035f&&py<1.2f)){
       o.colour=pot>.5f?v(.36f,.17f,.09f):v(.071f,.141f,.049f);o.light=.63f;
     }
   }
   if(object>.5f){
     o.colour=py>seat-.07f?v(.41f,.27f,.15f):mix(v(.13f,.075f,.045f),v(.083f,.131f,.141f),hash2(cell,key*53.f+k));
     o.light=py>seat-.07f?.86f:.44f;
   }
   float who=hash2(cell*3+7*k,key*677.f);
   if(who<(k?.19f:.13f)){
     float s=.93f+.13f*hash2(cell,key*97.f),lean=dx-.11f*(who-.08f);
     float head=disc(lean,(py-1.59f*s)*.83f,.107f,.018f+.3f*soft);
     float waist=.155f+.08f*ease(.8f,1.31f,py)-.05f*ease(.71f,0,py);
     float body=py>.03f&&py<1.42f*s&&fabsf(lean)<waist?1.f:0;
     if(body>.5f||head>.5f){
       o.colour=head>.5f?v(.31f,.19f,.12f):mix(v(.071f,.079f,.103f),v(.36f,.139f,.083f),hash2(cell*5,key*131.f));
       o.light=.57f;
     }
   }
 }
 o.light*=1-.24f*c/room;
 return o;
}
D V room(V p,V n,V d,Finish s,float px,V& base,float& gloss){
 Palette c=palette(s.order);
 Grid g=grid(s.order);
 if(fabsf(n.y)>.7f){base=c.stone*.44f;gloss=.05f;return rgb(0);}
 Wall w=wall(p,n,d,px);
 float bay=w.u/g.bay,level=w.y/g.storey,span=g.bay*g.suite;
 float suite=floorf(bay/g.suite),floor=floorf(level),width=fmaxf(w.wu,w.wy);
 float a=w.u-suite*span,b=w.y-floor*g.storey;
 bool homely=s.order==TENEMENT||s.order==HOTEL||s.order==CLINIC;
 float who=s.key*7.f+w.facing;
 float each=hash2(suite+who,floor+3.f*s.tone),wing=floorf(suite/(homely?3:5)),
       tenancy=floorf(floor/(homely?float(g.group):1+floorf(3*hash2(floorf(floor/6),who)))),
       company=hash2(wing+who+57,tenancy*3+wing);
 float character=hash2(suite*5+who,floor*7+1);
 float day=daylight(),open=day*ease(1960,2430,p.y);
 float busy=(homely?.29f:.27f)*mix(1.09f,.96f,day)*(1-.37f*open);
 float share=homely?busy*(.52f+.96f*company):company<busy*1.09f?.87f:.053f;
 float resolved=homely?ease(.37f*span,.06f*span,width):ease(.61f*span,.17f*span,width),grouped=ease(2.1f*span,.53f*span,width);
 float lit=mix(mix(busy,share,grouped),each<share?(homely?.61f+.67f*character:.86f+.21f*character):.024f,resolved);
 V tint=mix(c.lamp,c.wash,mix(.28f,company>.74f?1.f:character<.14f?1.f:0.f,resolved));
 float mullion=stripes(bay,.5f*c.mullion/g.bay,w.wu/g.bay);
 float transom=stripes(level-.79f,.055f/g.storey,w.wy/g.storey);
 float slab=stripes(level+.06f,.27f/g.storey,w.wy/g.storey);
 float sash=s.order==WORKS?fmaxf(stripes(bay*3,.026f,3*w.wu/g.bay),stripes(level*5,.032f,5*w.wy/g.storey)):0;
 float apron=c.sill>0?stripes(level-.5f*c.sill,.5f*c.sill,w.wy/g.storey):0;
 float frame=1-(1-mullion)*(1-transom)*(1-slab)*(1-sash);
 float opening=(1-frame)*(1-apron);
 float detail=ease(.92f,.2f,px)*ease(1.7f,.5f,width);
 V seen=v(.37f,.32f,.26f);
 float luminance=.52f+.17f*b/g.storey;
 if(detail>0){
   float key=fract(each*37.f+character*11.f);
   Interior o=interior(a,b,span,g.storey,g.room,w.slide/w.into,d.y/w.into,key,width,homely);
   seen=mix(seen,o.colour,detail);luminance=mix(luminance,o.light,detail);
 }
 float leaf=hash2(floorf(bay)+who*3,floor+91);
 float drop=leaf<.34f?0:leaf<.68f?.26f+.61f*hash2(floorf(bay),floor+who):leaf<.82f?0:1;
 float hem=g.storey*(.93f-.72f*drop),inBay=fract(bay);
 float blind=drop>0&&b>hem?1.f:0;
 if(homely&&leaf>.82f)blind=fabsf(inBay-.5f)>.5f-.29f*hash2(floorf(bay)+5,floor+who)?1.f:0;
 blind*=ease(.8f*g.bay,.2f*g.bay,width);
 float slat=homely?.86f+.2f*sinf(w.u*19)*ease(.13f,.03f,width):1-.38f*stripes(w.y/.21f,.17f,w.wy/.21f);
 V cloth=mix(v(.44f,.4f,.33f),v(.31f,.19f,.13f),homely?hash2(suite,who+floor):.12f);
 V glazed=mix(c.glass+seen*(.075f*luminance),cloth*(.37f*slat),.67f*blind);
 float dirt=noise(p*v(.31f,.047f,.31f)),shade=.84f+.31f*hash2(floorf(bay)*3,floor)*ease(3.1f,.6f,width);
 V solid=mix(c.frame,c.stone*.61f,apron*(1-mullion))*(.77f+.41f*dirt)*shade;
 float rust=ease(.58f,.81f,noise(p*v(.52f,.09f,.52f)))*(1-stripes(level,.33f,w.wy/g.storey));
 solid=mix(solid,v(.094f,.057f,.036f),.31f*rust);
 base=mix(solid,glazed,opening);
 gloss=mix(.1f+.6f*c.polish,.71f+.21f*c.sheen-.19f*dirt-.3f*blind,opening);
 V light=tint*seen*(1.9f*luminance*lit);
 light=mix(light,tint*cloth*(.93f*lit*slat),blind);
 return light*(opening*mix(mix(.61f,.34f,day),.11f,open));
}
D V ground(V p,V n,Finish s,float px,V& base,float& gloss){
 Palette c=palette(s.order);
 V q=plot(p,P.terminal-1900);
 float grime=noise(p*v(.057f,.1f,.057f)),grit=noise(p*v(.83f,.4f,.83f));
 float size=n.y>0?1.6f:4;
 float joint=fmaxf(stripes(q.x/size,.012f,px/size),stripes(q.z/size,.012f,px/size));
 float slab=mix(.5f,hash2(q.x/size+300,q.z/size+700),ease(.9f*size,.22f*size,px));
 V tone=n.y>0?mix(c.stone,v(.157f,.149f,.137f),.61f):c.stone*.83f;
 float puddle=ease(.57f,.71f,.7f*grime+.3f*grit);
 base=tone*((.71f+.27f*slab+.24f*grit)*(1-.51f*joint))*mix(1.f,.53f,n.y>0?puddle:0);
 gloss=n.y>0?.05f+.35f*puddle:.05f;
 return rgb(0);
}
D V stone(V p,V n,V d,Finish s,float px,V& base,float& gloss){
 if(fabsf(n.y)>.62f)return ground(p,n,s,px,base,gloss);
 Palette c=palette(s.order);
 Grid g=grid(s.order);
 Wall w=wall(p,n,d,px);
 int courses=s.order==TENEMENT?6:s.order==CLINIC?2:s.order==HOTEL?5:4;
 float length=s.order==TENEMENT?g.bay/3:g.bay*.5f,rise=g.storey/courses;
 float row=floorf(w.y/rise),bond=s.order==TENEMENT||s.order==HOTEL||s.order==BANK?.5f*(int(row)&1):0;
 float col=w.u/length+bond;
 float joint=fmaxf(stripes(col,.0095f/length,w.wu/length),stripes(w.y/rise,.0105f/rise,w.wy/rise));
 float block=mix(.5f,hash2(floorf(col)+400,row),ease(length,.21f*length,fmaxf(w.wu,w.wy)));
 float cloud=noise(p*v(.021f,.013f,.021f)),grain=noise(p*v(1.9f,2.3f,1.9f)),streak=noise(v(p.x*.71f,p.y*.037f,p.z*.71f));
 float ledge=g.group*g.storey,under=ledge*ceilf(w.y/ledge)-w.y;
 float run=ease(.43f,.74f,.71f*streak+.29f*cloud)*(.31f+.69f*ease(fminf(ledge,17),0,under));
 float corner=ease(.61f,.88f,cloud*.55f+streak*.45f);
 V tint=c.stone*(.86f+.011f*s.tone);
 tint=mix(tint,tint*v(.83f,.94f,1.08f),.5f*hash2(s.tone,5));
 base=tint*(.87f+.21f*block+.16f*(grain-.5f)*ease(1.1f,.2f,px));
 base=mix(base,v(.071f,.063f,.054f),.59f*run);
 base=mix(base,v(.121f,.151f,.119f),.23f*corner)*(1-.56f*joint);
 gloss=c.polish*(1-.7f*run)*(.8f+.4f*block);
 return rgb(0);
}
D V metal(V p,V n,V d,Finish s,float px,V& base,float& gloss){
 Palette c=palette(s.order);
 Grid g=grid(s.order);
 Wall w=wall(p,fabsf(n.y)>.7f?v(1,0,0):n,d,px);
 float seam=stripes(w.y/(.5f*g.storey),.009f/g.storey,w.wy/(.5f*g.storey))*(1-ease(.6f,.8f,fabsf(n.y)));
 float cloud=noise(p*v(.047f,.031f,.047f)),run=noise(v(p.x*1.3f,p.y*.071f,p.z*1.3f)),grit=noise(p*3.7f);
 float worn=ease(.54f,.79f,.38f*cloud+.41f*run+.21f*grit)*(s.order==RIGGERS||s.order==WORKS?1.f:s.order==REGISTRY?.79f:.53f);
 float bolt=0;
 if(px<.09f){
   float x=(fract(w.u/.45f)-.5f)*.45f,y=(fract(w.y/(.5f*g.storey)+.5f)-.5f)*.5f*g.storey;
   bolt=disc(x,fabsf(y)-.12f,.031f,.008f)*ease(.09f,.02f,px);
 }
 V oxide=s.order==BANK||s.order==SIGNAL||s.order==HOTEL||s.order==REGISTRY?v(.091f,.171f,.147f):v(.173f,.077f,.034f);
 base=mix(c.metal*(.87f+.013f*s.tone),oxide,.81f*worn)*(.81f+.34f*grit)*(1-.5f*seam+.38f*bolt);
 gloss=c.sheen*(1-.64f*worn);
 return rgb(0);
}
D V leaf(V p,V n,Finish s,float px,V& base,float& gloss){
 float pick=s.key/1024.f,patch=mix(.5f,noise(p*2.9f),ease(1.3f,.2f,px));
 V green=mix(v(.036f,.081f,.023f),v(.131f,.184f,.047f),pick);
 if((s.tone&7)==3)green=mix(green,v(.277f,.127f,.031f),.67f*pick);
 if((s.tone&7)==5)green=mix(green,v(.239f,.093f,.131f),.51f*pick);
 base=green*(.61f+.83f*patch);gloss=.11f;
 return green*(.09f*daylight());
}
D V lamp(Finish s){
 Palette c=palette(s.order);
 return mix(c.lamp,c.wash,.22f)*(1.41f*mix(1.f,.87f,daylight()));
}
D float glyph(float x,float y,float key,float soft){
 float ink=0;
 auto bar=[&](float a,float b,float half,float tall){
   ink=fmaxf(ink,ease(half+soft,half-soft,fabsf(x-a))*ease(tall+soft,tall-soft,fabsf(y-b)));
 };
 U bits=U(key*4096);
 if(bits&1)bar(-.52f,0,.09f,.68f);
 if(bits&2)bar(.52f,0,.09f,.68f);
 if(bits&4)bar(0,.61f,.61f,.085f);
 if(bits&8)bar(0,-.61f,.61f,.085f);
 if(bits&16)bar(0,0,.61f,.08f);
 if(!(bits&96))bar(0,0,.09f,.68f);
 if(bits&128)ink=fmaxf(ink,ease(.11f+soft,.11f-soft,fabsf(sqrtf(x*x+y*y)-.36f)));
 if((bits&768)==256)ink=fmaxf(ink,disc(x+.27f,y-.29f,.14f,soft));
 return ink;
}
D V sign(V p,V n,V d,Finish s,float px,V& base,float& gloss){
 Wall w=wall(p,n,d,px);
 float size=4.2f,x=w.u/size,y=w.y/size;
 float centre=fract(x)-.5f,row=fract(y)-.5f,soft=.02f+w.wy/size;
 float mark=mix(.27f,glyph(centre*2.4f,row*2.4f,hash2(floorf(y)+s.key,s.tone),soft),ease(1.6f,.4f,px));
 V colour=s.tone&1?v(2.71f,.97f,.31f):v(.51f,1.83f,1.62f);
 base=v(.027f,.031f,.034f);gloss=.37f;
 return colour*((.047f+.91f*mark)*mix(1.f,.71f,daylight()));
}
D V fill(V p,V n){
 float day=daylight(),deep=ease(2460,1640,p.y);
 V sky=v(.094f,.131f,.158f)*(day*deep*(.72f+.28f*n.y));
 V city=v(.197f,.139f,.104f)*((1-day)*(.63f-.37f*n.y)*ease(3100,1500,p.y));
 return sky+city;
}
D V dress(V p,V n,V d,Face f,float px,V& base,float& gloss){
 Finish s=unpack(f.seed);
 switch(f.mat){
 case AVENUE_ROOM:return room(p,n,d,s,px,base,gloss);
 case AVENUE_STONE:return stone(p,n,d,s,px,base,gloss);
 case AVENUE_METAL:return metal(p,n,d,s,px,base,gloss);
 case AVENUE_LEAF:return leaf(p,n,s,px,base,gloss);
 case AVENUE_LAMP:base=rgb(.5f);gloss=.1f;return lamp(s);
 case AVENUE_SIGN:return sign(p,n,d,s,px,base,gloss);
 default:
   base=v(.036f,.051f,.053f)*(.7f+.6f*noise(p*v(.6f,.2f,.6f)));gloss=.83f;
   return rgb(0);
 }
}
D V finish(V p,V n,V d,Face f,float px,V& base,float& gloss){
 V light=dress(p,n,d,f,px,base,gloss);
 return light+base*fill(p,n);
}
}
