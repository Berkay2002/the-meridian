#pragma once
#include "crownrooms.cuh"

D V crownGlass(V p,V n,V d,Face f,float px,V& base,float& gloss){
 int id=int(f.seed),tier=id-5;
 if(tier<0)return pierGlass(p,n,d,f,px,base,gloss);
 V q=p-v(0,0,P.terminal)-crown::section(id,p.y);
 float az=atan2f(q.z/.87f,q.x)/(2*PI)+.5f;
 float cell=2*PI*hypotf(q.x,q.z/.87f)/288,wide=px/fmaxf(.19f,fabsf(dot(n,d)));
 float floor=(p.y-5100-46*tier)/7.f,bay=az*36,pane=bay*8;
 float zone=hash2(bay+id*57,floor*.223f),strip=hash2(bay+id*71,floor+31);
 float suite=hash2(pane*.25f+id*179,floor+17),lamp=averaged(hash2(pane+id*964,floor),.5f,.62f*cell,wide);
 bool open=tier==0||floor<1,chamber=tier==2;
 float occupied=open?.72f+.28f*suite:chamber?.31f+.21f*strip:ease(.43f,.68f,.49f*strip+.34f*suite+.17f*zone);
 float hot=occupied*(open?.77f+.31f*lamp:chamber?.62f+.24f*lamp:.47f+.82f*lamp);
 float frame=bars(ruled(floor,.116f,7,px),ruled(pane,.07f,cell,wide));
 float panel=fract(pane+.31f*(d.x*n.z-d.z*n.x)),row=fract(floor+.28f*d.y);
 float lintel=ease(.03f,.25f,row)*ease(.98f,.7f,row);
 float blind=.37f+.63f*averaged(ease(.08f,.23f,panel)*ease(.934f,.86f,panel),.74f,.62f*cell,wide);
 float bar=1-.76f*ruled(panel-.38f,.077f,cell,wide)*line(row,.429f);
 float inside=mix(.52f,lintel*blind*bar+.34f*line(row-.19f,.047f),ease(3.7f,.36f,px));
 float lights=mix(open?.79f:chamber?.29f:.247f,hot,ease(9,1.37f,px));
 V warm=v(1.47f,.763f,.306f),cool=v(.47f,.69f,.81f);
 V tint=open?mix(warm,v(1.56f,1.03f,.58f),zone):chamber?cool:mix(warm,cool,ease(.62f,.83f,zone*.55f+.45f*suite));
 base=mix(mix(v(.012f,.026f,.034f),v(.045f,.084f,.09f),.37f*strip+.63f*zone),v(.114f,.092f,.071f),frame);
 gloss=.51f-.31f*frame;
 return tint*((.027f+lights*inside)*(1-.8f*ease(.05f,.52f,P.sun.y))*(1-.89f*frame));
}
D V arcadeGlass(V p,V n,V d,Face f,float px,V& base,float& gloss){
 V q=p-v(0,0,P.terminal);
 float turns=atan2f(q.z,q.x)/(2*PI)+.5f;
 float floor=(p.y-3010)/7.6f;
 float suite=turns*144.f;
 float pane=suite*4;
 float cell=2*PI*hypotf(q.x,q.z)/576,wide=px/fmaxf(.19f,fabsf(dot(n,d)));
 float bay=hash2(suite,1.f+f.seed*18);
 float run=hash2(suite,floor*.31f);
 float j=averaged(hash2(pane+f.seed*471,floor),.5f,.62f*cell,wide);
 float row=fract(floor+.19f*d.y);
 float curtain=fract(pane+.23f*(n.x*d.z-n.z*d.x));
 float lintel=ease(.041f,.234f,row)*ease(.991f,.686f,row);
 float slat=averaged(ease(.031f,.247f,curtain)*ease(.971f,.816f,curtain),.75f,.62f*cell,wide);
 float interior=mix(.47f,lintel*(.32f+.68f*slat),ease(7.7f,.73f,px));
 float power=ease(.236f,.773f,.29f*bay+.37f*run+.34f*j);
 float glass=1-bars(ruled(pane,.081f,cell,wide),ruled(floor,.142f,7.6f,px));
 float lit=mix(.5f,power,ease(13,2.1f,px));
 float hall=(1-ease(3116,3200,p.y))*.57f+.38f;
 float distance=ease(4.7f,.06f,px);
 float iron=ease(.34f,.78f,fabsf(n.y));
 V tint=mix(v(1.47f,.67f,.236f),v(.41f,.843f,1.03f),ease(.57f,.87f,.62f*run+.38f*bay));
 base=mix(v(.063f,.054f,.046f),v(.0082f,.023f,.031f)*(.66f+.54f*bay+.31f*j*distance),glass*(1-iron));
 gloss=.096f+.277f*glass*(1-iron);
 return tint*((.15f+.89f*lit)*interior*glass*hall*(1-iron)*(.54f+.54f*ease(.62f,.12f,P.sun.y)));
}
D V terraceGlass(V p,V n,V d,Face f,float px,V& base,float& gloss){
 V q=p-v(0,0,P.terminal);
 float az=atan2f(q.z,q.x)/(2*PI)+.5f;
 float bay=az*96,storey=(p.y-3295)*(14.f/94.f);
 float column=bay*7;
 float row=fract(storey),pane=fract(column);
 float cell=2*PI*hypotf(q.x,q.z)/672,wide=px/fmaxf(.19f,fabsf(dot(n,d)));
 float room=hash2(column*.34f,storey);
 float tenant=hash2(bay,storey*.142857f+f.seed);
 float floor=hash2(storey,bay*.25f);
 float suite=averaged(hash2(column,storey),.5f,.62f*cell,wide);
 float close=ease(4.47f,.52f,px);
 float density=ease(12.37f,1.79f,px);
 float band=ease(.03f,.173f,row)*ease(.98f,.826f,row);
 float bar=averaged(ease(.021f,.108f,pane)*ease(.983f,.912f,pane),.88f,.62f*cell,wide);
 float frame=1-mix(.68f,band*bar,close);
 float dx=.283f*(n.x*d.z-n.z*d.x);
 float shade=fract(column+dx),tilt=fract(storey+d.y*.27f);
 float interior=ease(.05f,.24f,tilt)*ease(.962f,.73f,tilt)*(.42f+.58f*averaged(ease(.08f,.3f,shade)*ease(.97f,.78f,shade),.69f,.62f*cell,wide));
 float lineLight=line(tilt-.28f,.062f)*ease(.31f,.68f,suite);
 float height=p.y-3295,tall=fract(height/376)*376;
 bool belt=height>0&&height<1690,ring=q.x*q.x+q.z*q.z>420.f*420&&height>1500;
 float lobby=belt?ease(27,31,tall)*ease(56,52,tall):0,plant=belt&&!ring?ease(343,349,tall):0;
 bool home=ring||int(floorf(height/376))%2!=0;
 float plate=hash2(bay*.21f+7,storey);
 float work=.37f*ease(.37f,.66f,.55f*tenant+.45f*plate);
 float unit=hash2(bay*2,floorf(storey*.5f)),lived=ease(.47f,.57f,.71f*unit+.29f*tenant)*(.47f+.29f*suite+.31f*unit);
 float office=home?lived:work;
 office=mix(office,1.13f+.21f*room,lobby)*(1-.96f*plant);
 float mean=mix(home?.26f:.15f,1.21f,lobby)*(1-.96f*plant);
 float open=mix(mean,office,density)*mix(.57f,.17f+.78f*interior+.42f*lineLight,close);
 float affinity=(home?.24f:ease(.23f,.61f,.63f*tenant+.37f*room))*(1-lobby);
 V lamp=mix(v(1.619f,.88f,.328f),v(.368f,.731f,.952f),affinity);
 float light=.25f+.75f*ease(.51f,.11f,P.sun.y);
 V bottle=mix(v(.013f,.024f,.032f),v(.039f,.094f,.12f),.61f*tenant+.39f*suite);
 float iron=ease(.39f,.79f,fabsf(n.y));
 frame=mix(frame,1.f,iron);
 base=mix(bottle,v(.113f,.102f,.083f)*(.66f+.48f*floor),frame);
 gloss=.287f-.18f*frame;
 return lamp*((.019f+.93f*open)*light*(1-frame));
}

D V crownTrim(V p,V n,V d,Face f,float px,V& base,float& gloss){
 if(f.mat==CROWN_GLASS)return crownGlass(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_ARCADE)return arcadeGlass(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_SUITE)return terraceGlass(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_PUBLIC)return publicRooms(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_GARDEN)return gardenRooms(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_CORE)return liftCore(p,n,d,f,px,base,gloss);
 if(f.mat==CROWN_FOLIAGE)return crownPlanting(p,f,px,base,gloss);
 if(f.mat==CROWN_DECK)return crownDeck(p,f,px,base,gloss);
 if(f.mat==CROWN_CREW)return crownCrew(f,base,gloss);
 V q=p-v(0,0,P.terminal);
 float a=fabsf(n.y)>.65f?q.x:q.x*n.z-q.z*n.x;
 float b=fabsf(n.y)>.65f?q.z:q.y;
 float u=a*.074f+fract(f.seed),w=b*.047f;
 float detail=ease(4.78f,.36f,px);
 float seam=averaged(fmaxf(line(u+.5f,.045f),line(w+.5f,.03f)),.07f,1.1f,px);
 float vein=noise(q*v(.083f,.028f,.073f));
 float patina=noise(q*v(.014f,.019f,.027f))*.71f+.29f*vein;
 float alloy=averaged(hash2(u,w),.5f,7,px),repair=averaged(float(hash2(u+91,w-37)<.07f),.07f,7,px);
 float life=.79f+.27f*alloy+.11f*vein-.27f*repair;
 float rain=fabsf(n.y)>.65f?.5f:averaged(noise(v(a*.31f,q.y*.011f,fract(f.seed)*9)),.5f,2.3f,px);
 float stains=ease(.51f,.79f,.63f*rain+.37f*patina);
 float glaze=life*(1-.37f*stains)*(1-detail*seam*.47f);
 base=mix(v(.231f,.207f,.167f),v(.601f,.562f,.454f),.61f*patina+.39f*fract(f.seed));
 gloss=.164f;
 if(f.mat==CROWN_COPPER){
   base=mix(v(.172f,.079f,.03f),v(.582f,.356f,.141f),.47f*vein+.53f*fract(f.seed));
   base=mix(base,v(.053f,.143f,.136f),.74f*ease(.54f,.79f,patina));
   gloss=.288f+.21f*vein+.23f*ease(.88f,.97f,alloy)*detail;
 }else if(f.mat==CROWN_REVEAL||f.mat==CROWN_BAFFLE){
   base=mix(v(.012f,.02f,.026f),v(.116f,.141f,.144f),.36f*alloy+.64f*patina);
   if(f.mat==CROWN_BAFFLE){
     float teeth=ruled(b*.347f-.5f,.147f,1/.347f,px);
     glaze*=mix(.78f,.58f+teeth*1.52f,detail);
   }
 }else if(f.mat==CROWN_LENS){
   float power=(.72f+.47f*fract(f.seed))*crown::dimming(f.seed);
   float dark=1-.84f*ease(.063f,.47f,P.sun.y);
   float lamp=1-.41f*line(u*1.78f,.089f)*detail;
   float ring=ease(5910,5946,p.y)*ease(187,79,len(v(q.x,0,q.z*1.72f)));
   base=base*.32f;
   return mix(v(2.46f,1.215f,.476f),v(3.2f,2.38f,1.24f),ring)*(dark*power*lamp);
 }
 base=base*glaze;
 return rgb(0);
}
D V crownAir(V ambient,V n,float day){
 float low=ease(.42f,.1f,P.sun.y)*day;
 V west=unit(v(P.sun.x,0,P.sun.z));
 float facing=dot(n,west);
 V dusk=mix(v(.89f,.86f,.93f),v(1.46f,1.09f,.77f),ease(-.72f,.86f,facing));
 return ambient*mix(rgb(1),dusk,low);
}
D V crownSpill(U mat){
 return mat==CROWN_LENS?v(.876f,.437f,.154f):mat==CROWN_PUBLIC?v(.71f,.41f,.176f):
        mat==CROWN_GARDEN?v(.23f,.26f,.142f):rgb(0);
}
