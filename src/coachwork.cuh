#pragma once
#include "letters.h"
#include "typeface.h"
#include "plume.cuh"
D bool coachSurface(U m){return m>=VAN_SHELL&&m<=VAN_COWL;}
namespace haulier {
struct Livery{V main,trim;float wear;int coat;};
struct Plate{int count;float centre,start,top,w,h;};
D bool civilian(U kind){return kind!=coachwork::Express;}
D V enamel(int k){
 static constexpr float coat[8][3]={{.43f,.397f,.322f},{.318f,.077f,.041f},{.042f,.128f,.151f},{.427f,.243f,.064f},
    {.143f,.203f,.142f},{.107f,.149f,.197f},{.24f,.253f,.25f},{.057f,.066f,.073f}};
 return v(coat[k][0],coat[k][1],coat[k][2]);
}
D Livery livery(float seed,U kind){
 if(kind==coachwork::Tender)return {enamel(0),enamel(2),.61f,0};
 int k=int(8*hash2(seed*4096,kind*7+4438)),j=int(3*hash2(seed*4096,91));
 int pair[]={1,2,7, 0,6,7, 3,0,6, 7,5,0, 0,3,7, 3,0,1, 1,2,7, 3,0,1};
 return {enamel(k),enamel(pair[k*3+j]),ease(.18f,.93f,hash2(seed*4096,57)),k};
}
ONCE V reach(V x,V n,V d,const VehiclePaint& a,const VehiclePaint& b,V q,float px){
 float open=shutterShare(),into=dot(d,n);
 V p=q*a.units;
 V own=(b.frame.o-a.frame.o+(b.frame.r-a.frame.r)*p.x+(b.frame.u-a.frame.u)*p.y+(b.frame.f-a.frame.f)*p.z)*open;
 V trail=canyon::sweep(n,d,px)-own+d*(dot(own,n)/copysignf(fmaxf(.08f,fabsf(into)),into));
 V local=v(fabsf(dot(trail,a.frame.r)),fabsf(dot(trail,a.frame.u)),fabsf(dot(trail,a.frame.f)));
 return (local*.14f+rgb(.6f*px))/a.units;
}
D float mark(int code,float a,float b,float ra,float rb){
 if(a<-1||a>6||b<-1||b>7||ra>2.4f||rb>2.4f)return a>0&&a<5&&b>0&&b<6?.43f*ease(5.f,2.4f,fmaxf(ra,rb)):0;
 U bits=wayfinding::letter(code&15);
 float ink=0;
 for(int j=0;j<6;j++)for(int i=0;i<5;i++)if((bits>>((5-j)*5+4-i))&1)
   ink+=canyon::covered(a,i,i+1,ra)*canyon::covered(b,j,j+1,rb);
 return ink;
}
D float word(float seed,int count,float a,float b,float ra,float rb){
 int k=int(floorf(a/6));
 return k<0||k>=count?0:mark(int(16*hash2(seed*4096+k*17,count*5+2)),a-6*k,b,ra,rb);
}
D V cabin(V q,V d,V n,float seed,V r,bool overhead){
 float lamp=.61f+.39f*hash2(seed*4096,floorf((q.z+5.87f)/2.18f));
 V warm=mix(v(1.07f,.63f,.29f),v(.77f,.79f,.63f),float(hash2(seed*4096,29)>.62f));
 if(overhead){
   float t=.93f/fmaxf(.12f,-d.y),x=q.x+d.x*t,z=q.z+d.z*t;
   float aisle=canyon::covered(fabsf(x),0,.31f,r.x+.03f),row=canyon::groove(z,.82f,.27f,2*r.z);
   return warm*(lamp*(.11f+.19f*aisle+.1f*row*(1-aisle)));
 }
 float t=.61f/fmaxf(.14f,fabsf(d.x)),z=q.z+d.z*t,y=q.y+d.y*t;
 float seat=floorf(z/.82f),off=(fract(z/.82f)-.5f)*.82f;
 float sharp=ease(.36f,.1f,r.z),taken=float(hash2(seat+seed*911,q.x>0)>.43f);
 float head=ease(.15f,.1f,hypotf(off*1.13f,y-1.37f)),torso=ease(.25f,.19f,fabsf(off))*ease(1.27f,1.18f,y);
 float back=ease(.09f,.05f,fabsf(off-.31f))*ease(1.41f,1.35f,y);
 float shade=mix(.41f,sat(back+taken*(head+torso)),sharp);
 float tube=canyon::covered(y,1.49f,1.61f,r.y+.02f);
 return warm*(lamp*((.13f+.17f*ease(.8f,1.5f,y)+.43f*tube)*(1-.83f*shade)));
}
D V finish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 int slot=int(f.seed);
 const VehiclePaint &a=P.paint[0][slot],&b=P.paint[1][slot];
 float seed=a.livery;
 U m=f.mat,kind=a.type;
 V q=vehiclePoint(x,a,b,shutter);
 V N=v(dot(n,a.frame.r),dot(n,a.frame.u),dot(n,a.frame.f)),D0=v(dot(d,a.frame.r),dot(d,a.frame.u),dot(d,a.frame.f));
 V r=reach(x,n,d,a,b,q,px);
 bool flank=fabsf(N.x)>fmaxf(fabsf(N.y),fabsf(N.z)),roof=!flank&&N.y>fabsf(N.z),belly=!flank&&-N.y>fabsf(N.z);
 float hand=copysignf(1.f,dot(cross(a.frame.u,a.frame.f),a.frame.r));
 Livery c=livery(seed,kind);
 bool car=kind==coachwork::Passenger;
 float broad=noise(q*(car?v(1.4f,1.9f,.93f):v(.61f,.83f,.37f))+rgb(91*seed)),dry=canyon::speckle(q*v(4.1f,3.7f,2.9f)+rgb(37*seed),.3f,2*fmaxf(r.x,r.z));
 float grain=canyon::speckle(q*v(17,19,15),.06f,2*fmaxf(r.y,fmaxf(r.x,r.z)));
 float run=belly||roof?.5f:canyon::speckle(v(q.z*6.1f+q.x*3.3f,q.y*.71f,31*seed),.16f,2*fmaxf(r.z,flank?0:r.x));
 float low=roof?0:car?ease(.21f,-.27f,q.y):ease(1.21f,-.49f,q.y),soot=car?ease(-1.21f,-2.43f,q.z):ease(-3.7f,-6.8f,q.z)*(kind==coachwork::Tender?.31f:1.f);
 if(m==VAN_GLASS){
   base=v(.018f,.029f,.033f)*(.8f+.5f*dry);gloss=.71f-.23f*c.wear*broad;
   if(kind!=coachwork::Coach||N.z>.31f)return v(.031f,.052f,.057f)*(ease(car?.61f:1.61f,car?.27f:1.12f,q.y)*(.4f+.8f*broad));
   return cabin(q,D0,N,seed,r,roof);
 }
 float wear=c.wear;
 bool cargo=kind==coachwork::Flatbed&&q.z<3.04f&&q.y>.64f;
 float seam=0;
 if(m==VAN_SHELL||m==VAN_LACQUER){
   base=m==VAN_SHELL?c.main:c.trim;gloss=.37f-.18f*wear;
   float art=0,key=seed;
   bool ink=false;
   Plate tag{};
   if(car){
     float pick=hash2(seed*4096,63);
     seam=flank?canyon::groove(q.z+1.12f,1.39f,.011f,2*r.z):roof&&fabsf(q.x)<.93f?canyon::groove(q.z+1.524f,2.944f,.009f,2*r.z):0;
     if(m==VAN_SHELL&&pick>.47f&&!flank)art=canyon::covered(fabsf(fabsf(q.x)-.21f),0,.071f,r.x);
     if(m==VAN_LACQUER&&flank)tag={3,-.31f,.41f,.071f,.0241f,.0241f};
     if(m==VAN_SHELL&&roof&&q.z>1.43f&&pick<.31f)tag={2,0,.27f,1.97f,.047f,.071f};
   }else if(cargo){
     int bay=int(floorf((q.z+6.49f)/3.17f));
     key=seed+bay;
     float dye=hash2(seed*4096+bay*13,77);
     if(m==VAN_SHELL){
       base=enamel((c.coat+3*bay+3)&7);gloss=.17f;wear=fmaxf(wear,.45f);ink=true;
       if(flank){
         tag={4,-6.49f+3.17f*(bay+.5f),1.17f,1.93f,.079f,.079f};
         art=canyon::covered(q.y,.89f,1.03f,r.y)*.7f;
       }else if(roof)art=canyon::covered(fabsf(fabsf(q.x)-.93f),0,.23f,r.x)*.84f;
     }else{
       base=mix(enamel(dye<.4f?4:dye<.7f?3:5),v(.17f,.163f,.147f),.46f)*(.52f+.86f*noise(v(q.x*1.7f+9*dye,q.y*2.3f,q.z*1.9f)));
       gloss=.04f;wear=.3f;ink=true;
       art=canyon::covered(fabsf(fabsf(q.x)-.61f),0,.11f,r.x)*.7f;
     }
   }else if(kind==coachwork::Tanker&&q.z<3&&q.y>.35f){
     if(m==VAN_SHELL&&fabsf(q.z+1.66f)<1.5f){
       base=mix(c.main,c.trim,.9f);
       if(fabsf(q.x)>.8f)tag={3,-1.66f,1.13f,2.27f,.131f,.131f};
     }
     gloss+=.08f;
     seam=canyon::groove(q.z+6.21f,1.013f,.021f,2*r.z);
   }else if(kind==coachwork::Hauler&&q.z<2.95f&&q.y>.45f){
     if(flank&&m==VAN_SHELL){
       float slant=q.z+.83f*(q.y-1.3f),rs=r.z+.83f*r.y;
       art=canyon::covered(slant,-5.2f,-4.13f,rs)+canyon::covered(slant,-3.86f,-3.61f,rs);
       art=fmaxf(art,canyon::covered(q.y,.4f,.83f,r.y));
       tag={3,1.35f,1.23f,1.89f,.144f,.144f};
     }
     if(roof&&m==VAN_SHELL)art=canyon::covered(fabsf(q.x),1.22f,1.83f,r.x)*canyon::covered(q.z,-3.36f,-.29f,r.z);
   }else if(kind==coachwork::Coach){
     seam=flank?canyon::groove(q.z+5.87f,1.09f,.019f,2*r.z):fmaxf(canyon::groove(q.z+5.87f,2.18f,.023f,2*r.z),canyon::groove(fabsf(q.x)-1.41f,4,.021f,2*r.x));
     if(flank&&m==VAN_SHELL)art=canyon::covered(q.y,.57f,.74f,r.y);
     if(flank&&m==VAN_LACQUER&&fabsf(q.z-.7f)<4.1f)tag={7,.7f,1.14f,1.788f,.0271f,.0271f};
     if(roof&&q.z>4)tag={3,0,1.07f,5.21f,.121f,.151f};
   }else if(kind==coachwork::Tender){
     ink=m==VAN_LACQUER;
     if(ink&&flank&&q.z>4.8f)art=canyon::covered(q.y,-.04f,.13f,r.y);
     if(ink&&roof&&q.z>3.3f&&q.z<4.7f)tag={2,0,.77f,4.43f,.129f,.151f};
     if(!ink&&flank&&q.y>.8f){
       art=canyon::covered(q.y,1.01f,1.2f,r.y);
       tag={4,q.z<-1.7f?-3.f:-.4f,.81f,1.78f,.069f,.069f};
     }
   }else if(q.z>3.1f){
     seam=flank?canyon::groove(q.z-4.02f,2.78f,.018f,2*r.z):canyon::groove(q.z-3.31f,1.51f,.021f,2*r.z);
     if(roof&&q.z<4.8f&&q.y>1.95f)tag={2,0,.77f,4.41f,.129f,.151f};
     if(flank&&q.y<1.1f)tag={4,4.72f,.46f,.87f,.0386f,.0386f};
   }
   V paper=enamel(dot(base,rgb(1))>.71f?7:0);
   float chip=1-.45f*wear*ease(.46f,.7f,.5f*dry+.5f*grain);
   base=mix(base,ink?paper:c.trim,sat(art)*chip);
   if(tag.count){
     bool level=roof&&(kind!=coachwork::Tanker||q.z>3);
     float along=level?hand*q.x:hand*copysignf(1.f,q.x)*(q.z-tag.centre);
     base=mix(base,paper,chip*word(key,tag.count,(along+tag.start)/tag.w,(tag.top-(level?q.z:q.y))/tag.h,(level?r.x:r.z)/tag.w,(level?r.z:r.y)/tag.h));
   }
   float sheet=hash2(floorf(q.z/1.09f)+seed*71,floorf(q.x*.9f)+floorf(q.y*1.1f)*7)-.5f;
   base=base*(1+.13f*sheet*ease(.8f,.25f,r.z));
   if(!roof&&!belly&&!car){
     float bolts=canyon::groove(q.y,.21f,.055f,2*r.y)*canyon::groove(q.z+.09f,1.09f,.055f,2*r.z);
     base=base*(1-.34f*bolts);
   }
   float bare=wear*ease(.61f,.74f,.47f*dry+.36f*grain+.17f*broad+.13f*low+.06f*seam);
   base=mix(base,mix(v(.19f,.184f,.171f),v(.128f,.061f,.032f),dry),.76f*bare);
   gloss*=1-.6f*bare;
 }else if(m==VAN_FRAME){base=v(.027f,.032f,.036f)*(.7f+.7f*dry);gloss=.13f;}
 else if(m==VAN_STEEL){
   base=mix(v(.173f,.186f,.19f),v(.312f,.301f,.277f),seed)*(.82f+.35f*dry);gloss=.33f-.14f*wear;
   base=mix(base,v(.158f,.074f,.034f),.68f*wear*ease(.57f,.76f,.6f*dry+.4f*broad));
 }else if(m==VAN_BRASS){base=v(.391f,.224f,.082f)*(.7f+.55f*dry);gloss=.31f-.12f*wear;}
 else {base=mix(v(.061f,.073f,.081f),v(.137f,.133f,.122f),hash2(seed*4096,5))*(.76f+.45f*dry);gloss=.21f;}
 if(cargo&&m==VAN_BRASS)base=base*.8f;
 float film=sat((.23f+.61f*wear)*(low*(.35f+.9f*broad)+.42f*ease(.52f,.8f,.63f*run+.37f*broad)*(1-.5f*low)));
 if(roof)film=(.1f+.31f*wear)*ease(.34f,.74f,broad*.6f+dry*.4f);
 V dirt=roof?v(.147f,.139f,.124f):v(.071f,.058f,.046f);
 base=mix(base,dirt,.72f*film);
 base=base*((1-.5f*seam)*(1-(.21f+.37f*wear)*soot*(.55f+.8f*broad)));
 gloss*=1-.55f*film;
 return rgb(0);
}
}
namespace parcel {
D float stroke(float a,float b,float ra,float rb,float lo,float hi,float lean,float foot,float top){
 return canyon::covered(a-lean*b,lo,hi,ra+fabsf(lean)*rb)*canyon::covered(b,foot,top,rb);
}
D float number(float a,float b,float ra,float rb){
 a-=.16f*b;ra+=.16f*rb;
 float four=fmaxf(stroke(a,b,ra,rb,-.16f,.03f,.514f,.24f,1),fmaxf(stroke(a,b,ra,rb,0,.7f,0,.21f,.38f),stroke(a,b,ra,rb,.37f,.56f,0,0,1)));
 a-=.82f;
 return fmaxf(four,fmaxf(stroke(a,b,ra,rb,0,.68f,0,.82f,1),stroke(a,b,ra,rb,.08f,.28f,.4f,0,.98f)));
}
D float slab(float a,float b,float w,float h,float round){
 float p=fabsf(a)-w+round,q=fabsf(b)-h+round,x=fmaxf(p,0),y=fmaxf(q,0);
 return fminf(fmaxf(p,q),0)+sqrtf(x*x+y*y)-round;
}
D float rim(float gap,float half,float px){return canyon::covered(gap,-half,half,px);}
D V cockpit(V q,V d,float px){
 float t=.2f/fmaxf(.4f,fabsf(d.x)),z=q.z+d.z*t,y=q.y+d.y*t,soft=px+.006f;
 float a=z-1.05f,b=y-.37f;
 float helmet=ease(soft,-soft,hypotf(a,.93f*b)-.088f),chest=ease(soft,-soft,hypotf(a+.03f,.8f*(y-.13f))-.15f);
 float seat=ease(soft,-soft,slab(z-.88f+.3f*(y-.3f),y-.24f,.035f,.2f,.03f));
 float visor=ease(soft,-soft,slab(a-.055f,b-.004f,.04f,.026f,.02f)),panel=canyon::covered(y,.19f,.235f,soft)*canyon::covered(z,1.24f,2,soft);
 V room=v(1.02f,.6f,.27f)*(.42f+.5f*ease(.22f,.52f,y));
 room=mix(mix(room,v(.13f,.06f,.03f),seat),v(.05f,.045f,.05f),chest);
 room=mix(room,v(.62f,.17f,.05f)*(.55f+.45f*ease(-.07f,.07f,b)),helmet);
 return mix(room,v(.24f,1.05f,1.2f),fmaxf(visor*.8f,panel));
}
D V finish(V q,V N,V D0,V r,U m,V& base,float& gloss){
 constexpr float belt=.24f;
 constexpr script::Word registry=script::spell(15,3,20,1,16);
 const V red=v(.43f,.041f,.019f),cream=v(.67f,.6f,.475f),dark=v(.019f,.025f,.031f),steel=v(.27f,.265f,.25f);
 float side=fabsf(q.x),along=q.x<0?-q.z:q.z,seam=0,bolt=0,bare=1;
 float drop=q.y-coachwork::parcelAxle,arm=side-coachwork::parcelBoom,bore=hypotf(arm,drop);
 V glow=rgb(0);
 if(m==VAN_CORE){base=dark;gloss=.1f;return throat(drop/.2f,arm/.2f);}
 bool rear=N.z<-.7f&&m==VAN_LACQUER,boom=bore<.4f,fin=side>1&&!boom;
 float cell=rear?.24f:.5f,ink=0;
 if(rear||(m==VAN_SHELL&&side<1))
   ink=number((rear?q.x+.52f:along+(q.x<0?.13f:1.05f))/cell,(q.y-(rear?.17f:.09f))/cell,(rear?r.x:r.z)/cell,r.y/cell);
 float dust=noise(q*v(2.1f,2.9f,.7f)+rgb(17)),low=ease(.12f,-.5f,q.y),reach=fmaxf(r.y,.6f*r.z);
 float run=canyon::speckle(v(q.z*19+q.x*17,q.y*1.4f,4.7f),1,38*fmaxf(r.z,r.x)),fleck=canyon::speckle(q*v(37,37,17),1,37*reach);
 float scrape=canyon::speckle(v(q.x*31,q.y*47,q.z*2.3f),1,60*r.y),edge=1,soot=ease(boom?-.55f:-1.35f,-2.62f,q.z);
 if(m==VAN_SHELL){
   base=mix(red,v(.47f,.105f,.058f),.6f*ease(.25f,.95f,N.y)*ease(.3f,.7f,dust));gloss=.5f;
   if(boom){
     float line=canyon::covered(q.y,-.245f,-.175f,r.y)*canyon::covered(q.z,-2.3f,.3f,r.z)*float(arm>0),joint=fabsf(fract((q.z+.36f)/1.02f+.5f)-.5f)*1.02f;
     base=mix(base,cream,fmaxf(line,canyon::covered(q.z,.28f,.47f,r.z)));
     base=mix(base,dark*2.2f,canyon::covered(q.z,-4,-2.32f,r.z));
     seam=canyon::covered(joint,-1,.012f,r.z);edge=fminf(joint,fabsf(q.z-.47f));
     bolt=canyon::covered(joint,.04f,.068f,r.z)*canyon::groove(q.y,.07f,.026f,2*r.y);
     if(arm>0){
       glow=v(2.3f,.86f,.2f)*(canyon::covered(q.y,-.06f,-.02f,r.y)*(canyon::covered(q.z,.02f,.17f,r.z)+canyon::covered(q.z,-2.16f,-2.01f,r.z)));
       float lid=slab(q.z+.92f,q.y+.09f,.23f,.075f,.03f);
       seam=fmaxf(seam,rim(lid,.008f,reach));edge=fminf(edge,fabsf(lid));
     }
   }else if(fin){base=mix(base,cream,canyon::covered(q.y,.33f,1,r.y));edge=fabsf(q.y-.33f);}
   else{
     float slant=q.z-.55f*(q.y-belt),rs=r.z+.55f*r.y,wall=ease(.66f,.7f,side);
     float border=fmaxf(fmaxf(-2.33f-slant,slant-.42f),fmaxf(-.12f-q.y,q.y-.63f)),hold=canyon::covered(border,-9,0,fmaxf(r.y,.6f*rs))*wall;
     float dash=canyon::covered(q.y+.075f*(q.z-.42f),.015f,.085f,r.y+.075f*r.z)*canyon::covered(q.z,.4f,2.5f,r.z);
     float back=canyon::covered(fabsf(side-.29f),0,.055f,r.x)*canyon::covered(q.z,-2.4f,.62f,r.z)*float(q.y>.6f);
     float vent=canyon::covered(side,0,.2f,r.x)*canyon::covered(q.z,-1.9f,-.7f,r.z)*float(q.y>.6f);
     base=mix(base,cream*(.93f+.12f*dust),fmaxf(hold,fmaxf(dash,back)));
     base=mix(base,dark,canyon::covered(q.y,-2,-.23f,r.y));
     base=mix(base,dark*(1+2.6f*canyon::groove(q.z,.15f,.06f,2*r.z)),vent);
     base=mix(base,dark,canyon::covered(q.z,-4,-2.43f,r.z));
     constexpr float letter=.024f;
     ink=fmaxf(ink,script::inked(script::written(registry,(along-(q.x<0?.76f:-2.1f))/letter,(q.y-.21f)/letter,{.42f,.78f}),reach/letter));
     base=mix(base,dark*1.4f,hold*ink);
     float hatch=slab(q.z+1.88f,q.y-.26f,.22f,.25f,.06f),bay=fminf(fabsf(q.z+.66f),fabsf(q.z+2.2f));
     seam=hold*fmaxf(canyon::covered(bay,-1,.01f,r.z),rim(hatch,.011f,reach));
     bolt=hold*fmaxf(canyon::covered(bay,.036f,.058f,r.z)*canyon::groove(q.y,.085f,.026f,2*r.y),
                     canyon::covered(fabsf(border+.045f),-1,.012f,r.y)*canyon::groove(q.z,.13f,.05f,2*r.z));
     float slot=canyon::covered(slab(q.z+2.f,q.y-.27f,.05f,.12f,.03f),-9,0,reach);
     base=mix(base,base*.35f,slot*hold);
     edge=fminf(fabsf(border),fabsf(hatch));
     seam=fmaxf(seam,fmaxf(canyon::covered(fabsf(q.z-1.52f),-1,.009f,r.z)*float(q.y>-.1f),canyon::covered(fabsf(slant-.49f),-1,.009f,rs)*wall));
     float rake=q.z-1.17f+1.12f*(q.y-belt),rr=r.z+1.12f*r.y;
     float screen=canyon::covered(rake,.035f,4,rr)*canyon::covered(q.z,.8f,1.43f,r.z);
     float window=canyon::covered(slant,.56f,4,rs)*canyon::covered(rake,-4,-.035f,rr)*canyon::covered(q.y,belt,.57f,r.y);
     float glass=sat(screen*float(q.y>belt)+window);
     base=mix(base,dark*.7f,glass);gloss=mix(gloss,.8f,glass);bare=1-glass;
     glow=cockpit(q,D0,reach)*(.5f*window);
     glow=glow+v(2.6f,2.1f,1.35f)*(canyon::covered(q.z,2.3f,2.62f,r.z)*canyon::covered(q.y+.32f*(q.z-2.46f),-.13f,-.095f,r.y)*float(side>.15f));
   }
 }else if(m==VAN_LACQUER){
   base=mix(cream*(.9f+.14f*dust),dark*1.4f,ink);gloss=.36f;
   if(rear){
     float leaf=slab(side-.29f,q.y-.18f,.265f,.33f,.02f),stripe=canyon::groove(q.x+q.y,.12f,.06f,2*r.x)*canyon::covered(q.y,-.13f,-.075f,r.y);
     base=mix(base,mix(cream,red,stripe),canyon::covered(q.y,-.13f,-.075f,r.y));
     seam=rim(leaf+.012f,.012f,r.x);edge=fabsf(leaf);
     soot=.55f*ease(.1f,.56f,side)*ease(.42f,-.16f,q.y);
   }
 }else if(m==VAN_GLASS){base=dark;gloss=.8f;}
 else if(m==VAN_STEEL||m==VAN_FRAME||m==VAN_COWL){
   base=m==VAN_STEEL?steel:m==VAN_COWL?dark*2.6f:dark;gloss=m==VAN_STEEL?.4f:.2f;
   if(bore<.3f&&q.z<-2.1f){
     float deep=ease(-2.84f,-2.18f,q.z);
     if(m==VAN_STEEL){base=mix(v(.31f,.17f,.075f),v(.09f,.105f,.19f),ease(-2.68f,-2.84f,q.z));gloss=.5f;soot=.25f;}
     else if(bore<.245f)glow=v(.07f,.42f,.66f)*(1.5f*deep*deep*deep*(m==VAN_COWL?.1f:1.f));
   }
 }else if(m==VAN_BRASS){base=v(.42f,.25f,.1f);gloss=.36f;}
 float worn=sat(.5f*low*dust+(boom?.34f:.62f)*ease(.46f,.8f,run)*ease(.62f,.2f,q.y)*(.35f+.65f*dust)+.85f*soot*(.35f+.65f*(boom?scrape:run)));
 float chip=ease(.64f,.74f,.62f*fleck+.24f*scrape+.24f*ease(.045f,0,edge))*ease(.055f,.02f,reach)*bare;
 base=mix(base,steel*1.5f,.55f*bolt);
 base=mix(base,mix(v(.26f,.2f,.155f),steel,ease(.4f,.6f,dust)),.75f*chip*float(m==VAN_SHELL||m==VAN_LACQUER));
 base=mix(base,v(.045f,.038f,.033f),worn*bare)*(.86f+.26f*dust)*(1-.72f*seam);
 gloss*=1-.6f*worn;
 return glow;
}
D V wake(V o,V d,float t,float shutter){
 constexpr float units=1.97f,scale=16;
 const Cam &a=P.courier[0],&b=P.courier[1];
 V across=mix(a.r,b.r,shutter),up=mix(a.u,b.u,shutter),aft=-mix(a.f,b.f,shutter),e=o-mix(a.o,b.o,shutter);
 V eye=v(dot(e,aft),dot(e,up),dot(e,across)),ray=v(dot(d,aft),dot(d,up),dot(d,across));
 V middle=eye-v(6.5f,0,0),miss=middle-ray*dot(middle,ray);
 if(dot(miss,miss)>16)return rgb(0);
 V glow=rgb(0);
 ROLLED
 for(int s=-1;s<2;s+=2)glow=glow+plume((eye-v(2.9f,coachwork::parcelAxle,s*coachwork::parcelBoom)*units)*scale,ray,t*scale,.8f);
 return glow*.22f;
}
}
D V coachFinish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 using namespace coachwork;
 int slot=int(f.seed);
 const VehiclePaint& a=P.paint[0][slot];
 float seed=a.livery;
 U m=f.mat,kind=a.type;
 bool fast=kind==Express||kind==Parcel;
 float incidence=fabsf(dot(d,n));
 float depth=.31f+.69f*incidence*incidence;
 if(m==VAN_TAIL||m==VAN_IRIS||(m==VAN_CORE&&kind!=Parcel)||m==VAN_LIGHT){
   base=v(.061f,.037f,.031f);gloss=.149f;
   float hot=.82f+seed*.21f;
   if(m==VAN_TAIL)return mix(v(1.46f,.134f,.032f),v(2.46f,.164f,.048f),seed)*depth;
   if(m==VAN_LIGHT)return mix(v(2.41f,1.52f,.749f),v(3.38f,2.77f,1.79f),seed)*depth;
   V ion=kind==Tender?v(1.f,.62f,.34f):kind==Parcel?v(.39f,.83f,1.09f):kind==Express?v(.351f,.863f,1.243f):
        mix(v(.432f,.828f,1.f),v(.659f,.784f,.723f),seed);
   return ion*(depth*hot*(m==VAN_CORE?(fast?4.75f:3.64f):(fast?.83f:.72f)));
 }
 V q=vehiclePoint(x,a,P.paint[1][slot],shutter);
 if(kind==Parcel){
   V N=v(dot(n,a.frame.r),dot(n,a.frame.u),dot(n,a.frame.f)),D0=v(dot(d,a.frame.r),dot(d,a.frame.u),dot(d,a.frame.f));
   return parcel::finish(q,N,D0,haulier::reach(x,n,d,a,P.paint[1][slot],q,px),m,base,gloss);
 }
 if(haulier::civilian(kind))return haulier::finish(x,n,d,f,px,shutter,base,gloss);
 base=seed<.12f?v(.409f,.109f,.049f):seed<.31f?v(.069f,.124f,.148f):
      seed<.45f?v(.497f,.453f,.398f):seed<.56f?v(.274f,.139f,.083f):
      seed<.74f?v(.081f,.163f,.159f):seed<.89f?v(.409f,.293f,.155f):v(.206f,.229f,.237f);
 if(kind==Express)base=v(.458f,.447f,.391f);
 gloss=.346f+seed*.132f;
 if(m==VAN_LACQUER){
    base=v(.237f,.071f,.04f);
    gloss=.474f;
 }
 if(m==VAN_FRAME){base=v(.031f,.042f,.048f);gloss=.14f;}
 if(m==VAN_STEEL){base=mix(v(.187f,.241f,.261f),v(.389f,.36f,.306f),seed);gloss=.322f;}
 if(m==VAN_COWL){base=mix(v(.067f,.096f,.104f),v(.218f,.197f,.158f),seed);gloss=.235f;}
 if(m==VAN_BRASS){base=v(.448f,.265f,.118f);gloss=.367f;}
 if(m==VAN_GLASS){base=v(.022f,.051f,.059f);gloss=.762f;}
 float size=px/a.units;
 if(size>.36f)return rgb(0);
 V normal=v(fabsf(dot(n,a.frame.r)),fabsf(dot(n,a.frame.u)),fabsf(dot(n,a.frame.f)));
 float u=normal.x>fmaxf(normal.y,normal.z)?q.z:q.x;
 float h=normal.y>fmaxf(normal.z,normal.x)?q.z:q.y;
 float row=2.418f*h+.5f;
 float col=1.55f*u+.23f*floorf(row)+.5f;
 float paint=hash2(col+floorf(71*seed),row),dry=noise(q*3.4f+rgb(137*seed));
 float dust=noise(q*v(19.f,13.f,1.58f)+rgb(56*seed));
 float chips=noise(q*64.2f);
 float p=ease(.254f,.041f,size),small=ease(.053f,.009f,size);
 float streak=ease(.37f,.74f,.38f*dry+.62f*dust);
 float soot=ease(-1.13f,-2.36f,q.z);
 float seal=fmaxf(line(col+.5f,.033f),line(row+.5f,.046f));
 float lip=fmaxf(line(col+.55f,.019f),line(row+.571f,.027f));
 if(m==VAN_GLASS){
    base=base*(1+.38f*p*(dry-.5f));
    gloss-=.22f*p*streak;
    return rgb(0);
 }
 if(m==VAN_SHELL||m==VAN_LACQUER||m==VAN_COWL){
    float station=q.z-1.11f;
    float stripe=ease(.144f,.062f,fabsf(station))+.75f*ease(.056f,.032f,fabsf(station+.263f));
    float patch=ease(.02f,.49f,dry+chips*.36f-.185f);
    V colour=seed>.399f?v(.524f,.457f,.307f):v(.647f,.589f,.45f);
    base=mix(base,colour,sat(stripe)*patch*p*.75f);
    if(kind==Express){
        float side=ease(.799f,.91f,fabsf(q.x));
        float inlet=ease(.028f,.141f,q.y)*side*ease(-1.28f,-1.11f,q.z)*ease(-.306f,-.46f,q.z);
        float rib=line((q.z-.32f)*9.2f,.299f);
        base=base*(1-p*inlet*(.339f+.398f*rib));
        float tag=side*ease(.171f,.064f,fabsf(q.z+.027f))*patch*p;
        base=mix(base,v(.045f,.111f,.132f),tag*.91f);
        base=base*(1-p*ease(-1.734f,-2.269f,q.z)*(.25f+.183f*streak));
    }
    float flake=ease(.62f,.91f,.64f*chips+.36f*dust)*ease(.029f,.23f,lip+seal+streak*.32f);
    base=mix(base,v(.33f,.34f,.32f),small*flake);
    base=base*(1+p*(.244f*(paint-.5f)-.74f*seal+.236f*lip));
 }
 base=base*(1+p*(.312f*(dry-.48f)-.276f*streak-.22f*soot)+small*.216f*(chips-.5f));
 gloss*=1-p*(.23f*streak+.169f*soot);
 return rgb(0);
}
