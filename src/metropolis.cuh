#pragma once
#include "metropolis.h"

namespace metropolis {
static __noinline__ __device__ float cover(float gap,float half,float px){
 return fminf(sat(.5f-gap/px),fminf(1,2*half/px));
}
static __noinline__ __device__ float seam(float distance,float pitch,float half,float px){
 return mix(cover(distance-half,half,px),2*half/pitch,ease(.3f,.62f,px/pitch));
}
static __noinline__ __device__ V surface(int k){
 switch(k){
 case 0:return v(.32f,.318f,.305f);
 case 1:return v(.45f,.45f,.44f);
 case 2:return v(.2f,.206f,.208f);
 case 3:return v(.132f,.158f,.188f);
 case 4:return v(.078f,.095f,.117f);
 case 5:return v(.043f,.052f,.065f);
 case 6:return v(.2f,.158f,.13f);
 default:return v(.128f,.177f,.169f);
 }
}
static __noinline__ __device__ V provinceTone(U id){
 int k=province(id);
 V tone=k==Capital?v(.135f,.161f,.19f):k==Boroughs?v(.284f,.264f,.232f):k==Works?v(.092f,.09f,.093f):k==Harbour?v(.086f,.124f,.158f):v(.21f,.247f,.242f);
 return tone*(.86f+.28f*rnd(id+81));
}
struct Lattice {float a,b,pitchA,pitchB,footA,footB,sunA,sunB,loose,dense;U salt;};
struct Fabric {float height,tone,warmth,street,glint;};
static __noinline__ __device__ Fabric conurbation(const Lattice& g,float ahead,V mirror,V up){
 Fabric f{};
 float a=uneven(g.a+ahead*g.sunA*g.footA/g.pitchA,g.loose,g.salt+11),b=uneven(g.b+ahead*g.sunB*g.footB/g.pitchB,g.loose,g.salt+13);
 for(int k=0;k<6;k++){
   float n=float(1<<k),pitchA=g.pitchA/n,pitchB=g.pitchB/n;
   float across=fminf(pitchA/g.footA,pitchB/g.footB),seen=ease(2.6f,6.f,across);
   if(seen<=0)break;
   U id=key(int(floorf(a*n)),int(floorf(b*n)),g.salt+k*977u);
   float u=fract(a*n),w=fract(b*n),close=ease(64,15,across),tall=rnd(id+2);
   float halfA=.14f*sqrtf(pitchA*g.footA),halfB=.14f*sqrtf(pitchB*g.footB);
   float road=fmaxf(cover(fminf(u,1-u)*pitchA-halfA,halfA,g.footA),cover(fminf(w,1-w)*pitchB-halfB,halfB,g.footB));
   f.street=fmaxf(f.street,seen*road*mix(.5f,1.f,ease(5,22,across)));
   f.height+=seen*mix(.2f,1.f,close)*tall*tall*(1-road);
   f.tone+=seen*mix(.35f,1.f,close)*(rnd(id)-.5f);
   f.warmth+=seen*(rnd(id+1)-.5f);
   if(ahead==0&&across<13&&rnd(id+3)<.07f+.5f*g.dense*g.dense){
     float turned=2*PI*rnd(id+4),lean=.46f*sqrtf(rnd(id+5));
     V pane=unit(up+v(cosf(turned),0,sinf(turned))*lean);
     float shape=cover((fabsf(u-.3f-.4f*rnd(id+6))*pitchA)-.42f*g.footA,.42f*g.footA,g.footA)
                *cover((fabsf(w-.3f-.4f*rnd(id+7))*pitchB)-.42f*g.footB,.42f*g.footB,g.footB);
     f.glint+=seen*ease(13,8,across)*shape*powf(sat(dot(mirror,pane)),180)*(.35f+3.6f*powf(rnd(id+10),4));
   }
   if(k>0&&rnd(id+8)<.11f){
     f.tone+=seen*(rnd(id+9)<.6f?.5f:-.3f);
     f.height+=.5f*seen*(1-road);
     break;
   }
 }
 return f;
}
static __noinline__ __device__ Fabric overview(V q,const Ward& w,V up,V d,float px){
 float steep=fmaxf(.12f,-dot(d,up)),pixel=px*P.height/1080.f;
 V level=d-up*dot(d,up),sunward=unit(P.sun-up*dot(P.sun,up));
 auto stretched=[&](V way){float along=dot(level,way)/steep;return pixel*sqrtf(1+along*along);};
 float dense=w.nature==Core?1.f:w.nature==High?.75f:w.nature==Middle?.4f:w.nature==Terrace?.35f:w.nature==Old?.35f:.08f;
 dense=fmaxf(dense,ease(2.1f,.7f,len(q-w.capital)/w.reach));
 Lattice g{};
 if(w.round){
   V arm=q-w.site;
   float range=fmaxf(1,len(arm)),ring=w.reach/3;
   V outward=arm/range,along=v(-outward.z,0,outward.x);
   g={range/ring,(atan2f(arm.z,arm.x)/(2*PI)+.5f)*12,ring,2*PI*range/12,stretched(outward),stretched(along),
      dot(sunward,outward),dot(sunward,along),0,1,w.id};
 }else{
   constexpr float pitchA=42000,pitchB=29000;
   float yaw=.21f+(w.here==key(0,0,1)?0:.8f*(rnd(w.here+91)-.5f));
   V l=turn(q,yaw),alongA=v(cosf(yaw),0,-sinf(yaw)),alongB=v(sinf(yaw),0,cosf(yaw));
   g={l.x/pitchA,l.z/pitchB,pitchA,pitchB,stretched(alongA),stretched(alongB),dot(sunward,alongA),dot(sunward,alongB),.4f,dense,w.here};
 }
 Fabric f=conurbation(g,0,unit(P.sun-d),up);
 f.height=(f.height-conurbation(g,1.25f,up,up).height)*(.8f+1.7f*dense);
 return f;
}
static __noinline__ __device__ V masonry(int nature,float tone,float warmth){
 V dark=nature==Old?v(.072f,.079f,.092f):v(.052f,.068f,.09f);
 V pale=nature==Core||nature==High?v(.27f,.31f,.355f):nature==Old?v(.3f,.312f,.327f):nature==Plant||nature==Basin?v(.27f,.295f,.325f):v(.352f,.385f,.418f);
 return mix(dark,pale,tone)*mix(v(.86f,1.f,1.15f),v(1.02f,1.f,.97f),sat(.5f+.5f*warmth));
}
static __noinline__ __device__ V daylight(V p,V n,V up,V d,U material,float seed,float px,float sunlit){
 V q=plan(p);
 float wide=px/sqrtf(fmaxf(.16f,-dot(d,up)));
 float incidence=dot(up,P.sun);
 float day=ease(-.019f,.072f,incidence),hot=ease(.03f,.42f,incidence);
 float solid=modelled(px,P.time);
 float painted=material==CITY?1:1-solid;
 bool fabric=material==CITY||material==METROPOLIS||material==METRO;
 n=unit(mix(up,n,material==METRO?0.f:solid));
 sunlit=mix(.8f,sunlit,solid);
 float roof=ease(.33f,.92f,dot(up,n)),outside=mix(1.f,ease(46500,50000,len(q)),ease(900,520,px));
 Ward w=ward(q);
 Weave s=weave(w);
 Plot b=plot(w,s,q);
 float mood=rnd(w.id+71),pick=rnd(w.id+72),grand=rnd(w.id+73);
 int first=w.nature==Core?(pick<.5f?3:2):w.nature==High?(pick<.4f?2:3):w.nature==Middle?(pick<.5f?0:2):w.nature==Old?(pick<.7f?0:6):w.nature==Plant?(pick<.5f?4:2):w.nature==Basin?5:pick<.6f?1:7;
 int second=w.nature==Core||w.nature==High?4:w.nature==Middle||w.nature==Old?3:w.nature==Plant?(pick<.3f?6:5):w.nature==Basin?4:2;
 float block=rnd(b.id+3),super=rnd(key(b.i>>2,b.j>>2,w.id+3));
 float narrow=fminf(b.spanU,b.spanW);
 float blocks=ease(.95f,.3f,wide/narrow),supers=ease(.95f,.3f,wide/(4*narrow));
 float pair=rnd(key(b.i>>1,b.j>>1,w.id+6)),pairs=ease(.95f,.3f,wide/(2*narrow))*(1-blocks);
 float broad=noise(q*.0000079f+v(3,11,27)),middle=noise(q*.000031f+v(17,5,9)),fine=noise(q*.00013f+v(9,41,2));
 V home=mix(provinceTone(w.here),provinceTone(w.beyond),.5f*ease(30000,0,w.frontier));
 V albedo=mix(surface(first),surface(second),sat(.3f+.4f*mix(.5f,mood,mix(.55f,1.f,ease(1500,600,wide)))+.34f*(super-.5f)*supers+.4f*(block-.5f)*blocks));
 albedo=mix(home,albedo,.52f);
 float grain=.62f*(broad-.5f)+.7f*(middle-.5f)+.55f*(fine-.5f)*ease(5200,2100,wide)+.8f*(super-.5f)*supers+.95f*(block-.5f)*blocks+.9f*(pair-.5f)*pairs;
 albedo=albedo*(mix(.57f,.62f,ease(420,900,wide))*expf(grain*mix(1.f,1.35f,ease(420,900,wide))));
 albedo=mix(albedo,surface(grand<.6f?1:grand<.85f?6:7),ease(.93f,.96f,block)*blocks*.6f);
 float afar=fromOrbit(wide*P.height/1080.f,P.a.o.y),glint=0;
 if(afar>0){
   Fabric f=overview(q,w,up,d,px);
   V stone=mix(masonry(w.nature,sat(.38f+.5f*f.tone+.5f*(broad-.5f)+.42f*(middle-.5f)),f.warmth),home,.1f);
   albedo=mix(albedo,mix(stone,v(.017f,.022f,.032f),.88f*f.street),.9f*afar);
   sunlit*=mix(1.f,fminf(2.3f,fmaxf(.16f,1+1.5f*f.height)),afar);
   glint=afar*f.glint;
   outside=fmaxf(outside,afar);
 }
 float parts=4,cu=b.u/b.spanU*parts,cw=b.w/b.spanW*parts;
 float bay=narrow/parts;
 float detail=ease(.95f,.3f,wide/bay);
 U lot=key(int(cu),int(cw),b.id+21);
 float piece=rnd(lot);
 float lane=seam(fminf(fract(cu),1-fract(cu))*b.spanU/parts,b.spanU/parts,13,wide);
 lane=fmaxf(lane,seam(fminf(fract(cw),1-fract(cw))*b.spanW/parts,b.spanW/parts,13,wide));
 float half=avenueHalf(w.nature);
 float street=seam(fminf(b.u,b.spanU-b.u),b.spanU,half,wide);
 street=fmaxf(street,seam(fminf(b.w,b.spanW-b.w),b.spanW,half,wide));
 float open=roof*mix(.55f,1.f,painted);
 V asphalt=v(.03f,.036f,.046f);
 float lines=sat(.8f*street*painted+.55f*lane*open);
 albedo=albedo*(1+.56f*(piece-.5f)*detail*open);
 albedo=mix(albedo,asphalt,lines);
 V lamps=rgb(0);
 float coarse=4*narrow,across=fminf(fract(b.i*.25f+.25f*b.u/b.spanU),1-fract(b.i*.25f+.25f*b.u/b.spanU))*4*b.spanU,along=fminf(fract(b.j*.25f+.25f*b.w/b.spanW),1-fract(b.j*.25f+.25f*b.w/b.spanW))*4*b.spanW;
 float grid=fmaxf(seam(across,4*b.spanU,.2f*wide,wide),seam(along,4*b.spanW,.2f*wide,wide))*ease(420,800,wide)*ease(.42f,.24f,wide/coarse);
 albedo=mix(albedo,asphalt,.75f*grid);
 if(material==CITY||px>200){
   float crisp=ease(950,420,wide),boulevard=(w.round?380.f:150.f)*(.5f+rnd(w.id+75));
   albedo=mix(albedo,asphalt,.6f*crisp*cover(w.edge-boulevard,boulevard,wide));
   Road road=trunk(q);
   float distant=ease(380,900,wide),stout=fmaxf(road.half,.42f*wide);
   float bed=cover(road.gap,road.half,wide)*(1-distant);
   float deck=cover(fabsf(fabsf(road.across)-.45f*road.half)-.17f*road.half,.17f*road.half,wide)*(1-distant);
   float ribbon=cover(fabsf(road.across)-stout,stout,wide)*distant;
   float margin=cover(fabsf(road.across)-2.3f*stout,2.3f*stout,wide)*distant;
   albedo=mix(albedo,asphalt,fmaxf(.93f*bed,.66f*margin));
   albedo=mix(albedo,mix(v(.4f,.395f,.375f),v(.47f,.485f,.5f),distant),.62f*deck+.62f*ribbon);
   lamps=lamps+v(1,.5f,.18f)*((1-hot)*(.13f*ribbon+(w.nature==Core?.8f:w.nature==High?.5f:.12f)*ease(.42f,1.f,.4f*super*supers+.6f*pair*pairs+.2f*middle)*ease(420,900,wide)));
   lamps=lamps+v(1,.52f,.2f)*(.05f*cover(fabsf(road.across)-.06f*road.half,.06f*road.half,wide));
   float express=fmaxf(230,.3f*wide);
   albedo=mix(albedo,asphalt,.75f*crisp*cover(w.express-express,express,wide));
   float trench=fmaxf(0,.45f*wide-1500);
   float gorge=cover(w.gorge-trench,2200,wide);
   albedo=mix(albedo,v(.01f,.014f,.021f),.93f*gorge);
   float depth=-w.gorge/fmaxf(1,w.rim),ledge=fabsf(fract(depth*4.2f)-.5f)*w.rim/4.2f;
   float terraces=seam(ledge,w.rim/4.2f,45,wide)*gorge*ease(.75f,.3f,depth);
   float crossing=fmaxf(85,.34f*wide),bridge=cover(w.span-crossing,crossing,wide)*gorge;
   sunlit=sunlit*(1-.88f*gorge*(1-bridge));
   albedo=mix(albedo,v(.1f,.11f,.122f),.6f*terraces);
   albedo=mix(albedo,v(.3f,.295f,.28f),.8f*bridge);
   lamps=lamps+v(1,.5f,.19f)*(.006f*gorge*ease(.35f,.7f,noise(q*.00031f))+.2f*terraces*ease(.45f,.7f,noise(q*.0011f)));
   float chasm=survey::corridor(survey::chart(p));
   albedo=mix(albedo,asphalt,mix(.8f,.3f,afar)*cover(chasm,1300,wide));
 }
 lamps=lamps+v(1,.55f,.24f)*(.05f*lines*(1-sunlit*day)*open*ease(.35f,.75f,.5f*block*blocks+.6f*middle));
 if(w.nature==Basin){
   float ring=w.round?w.reach-w.edge:0;
   albedo=mix(albedo*.35f,v(.033f,.046f,.062f),.7f);
   if(w.round){
     V arm=q-w.site;
     float turnabout=fract(24*atan2f(arm.z,arm.x)/(2*PI));
     float pier=(fminf(turnabout,1-turnabout))*2*PI*ring/24;
     float hoop=cover(fabsf(ring-.6f*w.reach)-.012f*w.reach,.012f*w.reach,wide)+cover(fabsf(ring-.965f*w.reach)-.03f*w.reach,.03f*w.reach,wide)
                +cover(pier-.009f*w.reach,.009f*w.reach,wide)*ease(.2f,.22f,ring/w.reach)*.8f;
     albedo=mix(albedo,v(.34f,.335f,.32f),sat(hoop));
   }
   if(material==METROPOLIS)albedo=mix(mix(v(.15f,.17f,.19f),v(.4f,.385f,.355f),seed),albedo,painted);
 }
 V paved=mix(v(.026f,.033f,.044f),albedo,outside);
 lamps=lamps*(fabric?mix(1.f,outside,painted):outside);
 if(!fabric)albedo=mix(mix(v(.06f,.073f,.092f),v(.35f,.338f,.312f),ease(.15f,.95f,seed)),albedo*(.75f+.5f*seed),afar);
 if(material==METROPOLIS){
   V wall=mix(v(.055f,.078f,.105f),albedo,.35f+.4f*seed);
   albedo=mix(wall,albedo*(.7f+.6f*seed),roof);
 }
 albedo=mix(albedo,paved,painted);
 V air=mix(v(.056f,.076f,.115f),v(.257f,.318f,.385f),day);
 V amber=mix(mix(v(2.07f,.563f,.176f),v(1.51f,1.38f,1.21f),hot),v(1.53f,1.34f,1.15f),.7f*ease(.02f,.24f,incidence));
 float cavity=mix(.5f,.95f,roof)*(1-.45f*lines*roof);
 float direct=.23f*roof+sat(dot(n,P.sun))*1.56f;
 V light=air*cavity+amber*(sunlit*day*direct);
 V colour=albedo*light+lamps*(1-.5f*day*sunlit);
 V half0=unit(P.sun-d);
 float facet=rnd(b.id+5),tilt=ease(.93f,1.f,facet)*blocks+.035f*(1-blocks);
 colour=colour+amber*(sunlit*day*tilt*.4f*powf(sat(dot(half0,n)),6)*roof);
 colour=colour+amber*(1.9f*day*glint);
 return colour+v(.011f,.017f,.026f)*day+v(.057f,.148f,.27f)*(day*powf(1-sat(-dot(up,d)),4.f));
}
}
