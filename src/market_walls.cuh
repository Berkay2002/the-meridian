#pragma once
#include "market_layout.h"

namespace marketwall {
D V paintwork(float seed){
 float i=8*seed,shade=.79f+.37f*fract(i);
 V c=i<1?v(.463f,.297f,.119f):i<2?v(.391f,.169f,.129f):i<3?v(.211f,.287f,.199f):i<4?v(.121f,.253f,.271f):
     i<5?v(.497f,.417f,.301f):i<6?v(.163f,.209f,.297f):i<7?v(.419f,.161f,.077f):v(.331f,.301f,.263f);
 return c*shade;
}
D V joinery(float seed){
 float i=7*seed,shade=.76f+.43f*fract(i);
 V c=i<1?v(.057f,.139f,.107f):i<2?v(.209f,.053f,.037f):i<3?v(.189f,.107f,.053f):i<4?v(.059f,.097f,.157f):
     i<5?v(.267f,.149f,.067f):i<6?v(.317f,.301f,.241f):v(.119f,.197f,.193f);
 return c*shade;
}
D float handHeight(float y){
 float h=y<ceiling?y:y-deck;
 return ease(.49f,.91f,h)*ease(1.63f,1.21f,h);
}
D float splash(float y){return ease(.61f,.04f,y<ceiling?y:y-deck);}

D V homeLight(float key){
 return key<.46f?v(1.17f,.619f,.241f):key<.71f?v(1.21f,.491f,.163f):key<.86f?v(1.03f,.827f,.541f):v(.537f,.803f,.821f);
}
struct Chamber{
 float front,left,right,low,high;
 U id;
 bool curtains,screens;
};
D V interior(V q,V e,const Chamber& r,float px){
 U id=r.id;
 float front=r.front,z0=r.left,z1=r.right,y0=r.low,y1=r.high,wide=z1-z0,mid=.5f*(z0+z1);
 float depth=3.1f+1.3f*rnd(id+1);
 float base=fmaxf(front,q.x>front+1.3f?q.x:front),x1=base+depth;
 float tx=e.x>.001f?(x1-q.x)/e.x:1.e6f;
 float ty=(e.y>0?y1-q.y:y0-q.y)/(fabsf(e.y)>.0001f?e.y:.0001f);
 float tz=(e.z>0?z1-q.z:z0-q.z)/(fabsf(e.z)>.0001f?e.z:.0001f);
 float t=fmaxf(.01f,fminf(tx,fminf(ty,tz)));
 V a=q+e*t;
 V lamp=v(base+.47f*depth,y1-.67f,mid+(rnd(id+2)-.5f)*.31f*wide);
 V hue=homeLight(rnd(id+3));
 bool awake=rnd(id+4)<.83f;
 float detail=ease(.29f,.05f,px);
 V paper=mix(paintwork(rnd(id+5)),v(.43f,.351f,.249f),.41f);
 V surface=paper,normal=v(-1,0,0);
 if(t==ty){
   normal=v(0,e.y>0?-1.f:1.f,0);
   surface=e.y>0?v(.43f,.39f,.32f):v(.197f,.117f,.067f)*(.74f+.52f*hash2(a.z*4.7f,3));
 }else{
   if(t==tz)normal=v(0,0,e.z>0?-1.f:1.f);
   float along=t==tz?a.x:a.z,up=a.y-y0;
   surface=surface*(up<.94f?.57f:1.f);
   float col=hash2(along*1.31f+17*rnd(id+6),up*1.63f);
   float fx=fract(along*1.31f+17*rnd(id+6)),fy=fract(up*1.63f);
   bool frame=up>.98f&&up<2.21f&&col<.37f&&fx>.14f&&fx<.83f&&fy>.17f&&fy<.87f;
   if(frame)surface=mix(surface,joinery(fract(col*31))*1.7f,detail);
   float shelf=line(up*2.17f,.071f)*float(hash2(along*.61f,rnd(id+7)*91)<.41f);
   surface=surface*(1-.61f*shelf*detail);
 }
 V toLamp=lamp-a;
 float r2=dot(toLamp,toLamp);
 float shine=.127f+5.3f*sat(dot(normal,unit(toLamp)))/(.93f+r2);
 V c=surface*hue*shine;
 for(int layer=1;layer>=0;layer--){
   float s=e.x>.001f?(base+depth*(layer?.71f:.36f)-q.x)/e.x:1.e6f;
   if(s<=0||s>=t)continue;
   V b=q+e*s;
   float up=b.y-y0;
   if(layer){
     float slot=floorf((b.z-z0)/.83f),tall=hash2(slot,rnd(id+8)*173);
     if(up<(tall<.34f?.0f:.43f+1.51f*tall)){
       float face=hash2(slot*7+floorf(up*2.7f),rnd(id+9)*39);
       V toward=lamp-b;
       c=joinery(fract(tall*17))*hue*((.33f+1.9f/(1+dot(toward,toward)))*(.67f+.51f*face));
     }
   }else if(rnd(id+10)<.44f){
     float centre=mid+(rnd(id+11)-.5f)*.57f*wide,x=b.z-centre;
     float head=x*x+(up-1.59f)*(up-1.59f);
     float body=x*x*17.f+(up-.81f)*(up-.81f)*1.93f;
     if(head<.0143f||(body<1&&up<1.46f))
       c=mix(joinery(rnd(id+12)),v(.17f,.09f,.06f),float(head<.0143f))*hue*(.59f+.31f*sat(x*4));
   }
 }
 float reach=dot(lamp-q,e);
 V nearest=q+e*fmaxf(0,reach)-lamp;
 float miss=dot(nearest,nearest);
 if(reach>0&&reach<t+.1f)c=c+hue*(2.3f*ease(.041f,.017f,miss)+.043f/(.049f+miss));
 V average=paper*hue*.71f+hue*.06f;
 c=mix(average,c,ease(.51f,.11f,px));
 if(!awake)c=c*.057f+v(.013f,.021f,.029f);
 float span=(q.z-z0)*1.63f+q.x*1.7f;
 bool drawn=hash2(span,rnd(id+13)*71)<.21f;
 bool half=rnd(id+14)<.27f&&q.y<y0+1.63f;
 if((drawn||half)&&r.curtains){
   float fold=.77f+.23f*sinf(span*29.f)*detail;
   V fabric=mix(paintwork(rnd(id+15)),v(.61f,.51f,.37f),.47f);
   float glow=awake?.31f+.71f/(1+.31f*dot(lamp-q,lamp-q)):.047f;
   c=fabric*hue*(fold*glow);
 }
 if(r.screens){
   float pane=hash2(q.z*.8021f+4.5f,5);
   if(pane<.68f){
     float glow=.37f+1.03f/(1+.27f*dot(lamp-q,lamp-q));
     float grid=fmaxf(line(q.z*3.21f,.043f),line(q.y*2.63f,.041f))*detail;
     c=v(1.13f,.679f,.317f)*(glow*(1-.71f*grid)*(.93f+.14f*noise(q*5.1f)));
   }
 }
 return c;
}
D V room(V q,V e,int bay,int side,float px){
 Kind type=kind(bay,side);
 House h=house(bay,side,houseAt(type,q.z));
 int k=storeyAt(h,q.y);
 bool attic=q.y>h.floor[h.levels]-.05f;
 float wide=2*h.half/h.rooms;
 float cell=floorf(fminf(h.rooms-.5f,fmaxf(.5f,(q.z-h.z+h.half)/wide)));
 Chamber r;
 r.front=h.front[k];
 r.left=h.z-h.half+cell*wide+.09f;r.right=r.left+wide-.18f;
 r.low=attic?h.floor[h.levels]+.03f:h.floor[k]+.03f;
 r.high=attic?r.low+2.41f:k?h.floor[k+1]-.27f:4.31f;
 if(type==WORKSHOP&&k==1){r.low=10.41f;r.high=14.31f;}
 r.id=hash32(U(int(cell))*911u+U(k)*7207u+key(bay,side,int(h.z)+311));
 r.curtains=type!=WORKSHOP;r.screens=type==TEAROOM&&k==2;
 return interior(q,e,r,px);
}
D V overStreet(V p,V d,float px){
 int row=spanAt(p),cell=cellAt(p.x);
 bool hall=inTower(p);
 Cabin c=hall?towerHall(p.x):cabin(row,0,cell);
 int level=!hall&&cabinLevels(row,cell)>1&&p.y>c.high+.05f;
 if(level)c=cabin(row,1,cell);
 bool attic=p.y>c.high;
 Chamber r={c.front,c.left+.07f,c.right-.07f,attic?c.high+.05f:c.low+.03f,attic?c.high+2.3f:c.high-.11f,
            hash32(key(cell+20,2,71+7*row+level+3*attic)),true,row==0&&level&&pavilion(cell)};
 return interior(v(p.z-spanZ(row),p.y,p.x),v(d.z,d.y,d.x),r,px);
}

D float stroke(float distance,float half,float px){return ease(half+.6f*px,half-.6f*px+.0001f,distance);}
D float segment(float x,float y,float ax,float ay,float bx,float by){
 float ux=bx-ax,uy=by-ay,t=sat(((x-ax)*ux+(y-ay)*uy)/(ux*ux+uy*uy));
 return hypotf(x-ax-t*ux,y-ay-t*uy);
}
D float emblemInk(int design,float x,float y,float px){
 float r=hypotf(x,y);
 if(design==0){
   float bowl=fmaxf(hypotf(x,y-.03f)-.29f,y-.03f);
   float foot=fmaxf(fabsf(x)-.13f,fabsf(y+.29f)-.027f);
   float steam=1;
   for(int s=-1;s<=1;s++)steam=fminf(steam,fmaxf(fabsf(x-.13f*s-.033f*sinf(y*23+s))-.019f,fabsf(y-.23f)-.11f));
   return stroke(fminf(bowl,fminf(foot,steam)),0,px);
 }
 if(design==1){
   float a=atan2f(y,x),teeth=.27f+.047f*float(cosf(a*9)>.13f);
   return stroke(fmaxf(r-teeth,.11f-r),0,px)*(1-stroke(fabsf(r-.19f),.017f,px)*.6f);
 }
 if(design==2){
   float ink=0;
   for(int s=-1;s<=1;s+=2){
     float u=(x-s*.07f)*.77f*s+(y-.01f)*.64f,w=-(x-s*.07f)*.64f*s+(y-.01f)*.77f;
     float blade=fabsf(w)-.41f*(u+.07f)*(.37f-u)*2.6f;
     ink=fmaxf(ink,stroke(fmaxf(blade,fabsf(u-.15f)-.22f),0,px)*(1-stroke(fabsf(w),.011f,px)));
   }
   return fmaxf(ink,stroke(segment(x,y,0,-.34f,0,.03f),.019f,px));
 }
 if(design==3){
   float loaf=fmaxf(fabsf(x)-.31f,fabsf(y+.02f)-.15f-.057f*cosf(x*7.1f));
   float cut=1;
   for(int s=-1;s<=1;s++)cut=fminf(cut,segment(x,y,.17f*s-.05f,.03f,.17f*s+.05f,.15f));
   return stroke(loaf,0,px)*(1-stroke(cut,.017f,px));
 }
 float shears=fminf(segment(x,y,-.17f,.33f,.09f,-.11f),segment(x,y,.17f,.33f,-.09f,-.11f))-.021f;
 for(int s=-1;s<=1;s+=2)shears=fminf(shears,fabsf(hypotf(x-.14f*s,y+.21f)-.083f)-.021f);
 return stroke(shears,0,px);
}
D V signboard(V p,V n,int bay,int side,float px,V& base,float& gloss){
 Emblem e=emblem(bay,side);
 float x=(p.x-e.p.x)*(n.z>0?1.f:-1.f)/e.wide,y=(p.y-e.p.y)/e.wide;
 float half=.5f*e.tall/e.wide,foot=px/e.wide;
 V ground=e.design==0?v(.231f,.039f,.021f):e.design==1?v(.029f,.061f,.107f):e.design==2?v(.037f,.097f,.063f):
          e.design==3?v(.187f,.093f,.027f):v(.093f,.043f,.081f);
 V tube=e.design==0?v(1.61f,.873f,.311f):e.design==1?v(.471f,1.19f,1.37f):e.design==2?v(.613f,1.27f,.391f):
        e.design==3?v(1.57f,.807f,.253f):v(1.49f,.527f,.613f);
 float top=half>.6f?half-.5f:0;
 float ink=emblemInk(e.design,x,y-top,foot);
 if(half>.6f&&y<top-.41f){
   float u=x*3.7f+.5f,w=(y+half)*3.9f,cell=hash2(u+57,w+bay*3);
   float fx=fabsf(fract(u)-.5f),fy=fabsf(fract(w)-.5f);
   float bar=cell<.37f?fminf(fabsf(fx-.27f),fmaxf(fy-.05f,0)):cell<.68f?fminf(fabsf(fy-.29f),fx):fabsf(hypotf(fx,fy)-.27f);
   ink=fmaxf(ink,float(fabsf(x)<.41f&&fy<.36f&&fx<.37f)*stroke(bar,.073f,3.7f*foot)*ease(.19f,.06f,foot));
 }
 float edge=fminf(.5f-fabsf(x),half-fabsf(y)),rim=stroke(fabsf(edge-.053f),.013f,foot);
 base=ground*(.7f+.5f*noise(p*3.1f));gloss=.29f;
 return tube*(.93f*ink+.67f*rim+.057f);
}
D V numeral(V p,int bay,int side,float px,V& base,float& gloss){
 Plate a=plate(bay,side,p.z>arcadeLight(bay,side).z?1:0);
 float x=(p.z-a.p.z)*-side/plateTall,y=(p.y-a.p.y)/plateTall,foot=px/plateTall;
 int low=a.number%4,high=(a.number/4)%4,ring=a.number/16;
 float ink=segment(x,y,0,-.31f,0,.31f);
 for(int k=0;k<low;k++)ink=fminf(ink,segment(x,y,0,-.31f+.17f*k,.21f,-.21f+.17f*k));
 for(int k=0;k<high;k++)ink=fminf(ink,segment(x,y,0,.31f-.17f*k,-.21f,.21f-.17f*k));
 for(int k=0;k<ring;k++)ink=fminf(ink,fabsf(hypotf(x-(k?-.41f:.41f),y-.21f)-.071f));
 float mark=stroke(ink,.037f,foot);
 float border=stroke(fabsf(fminf(plateWide*.5f/plateTall-fabsf(x),.5f-fabsf(y))-.061f),.013f,foot);
 float chip=ease(.71f,.83f,noise(p*13.1f));
 base=mix(v(.031f,.091f,.153f),v(.73f,.687f,.577f),fmaxf(mark,border));
 base=mix(base,v(.087f,.043f,.021f),chip);
 gloss=.41f;
 return base*.09f;
}

static __noinline__ __device__ V finish(V p,V n,V d,Face f,float px,V& base,float& gloss){
 int side=p.x>0?1:-1,bay=bayAt(p);
 float seed=f.seed,crossways=fabsf(n.z)>fabsf(n.x)?1.f:0.f;
 float u=crossways>0?p.x:p.z,y=p.y;
 float grain=noise(p*23.3f),patch=noise(p*.87f+v(3,17,5)),mottle=noise(p*3.7f);
 float run=noise(p*v(3.1f,.27f,3.1f)),fine=ease(.41f,.04f,px);
 V q=local(bay,side,p),e=v(side*d.x,d.y,d.z);
 gloss=.07f;
 switch(f.mat){
 case MARKETWALL_PLASTER:{
   V coat=paintwork(seed);
   float worn=handHeight(y)*ease(.39f,.67f,mottle*.61f+.47f*patch);
   float peeled=ease(.703f,.751f,.67f*patch+.37f*mottle+.13f*(grain-.5f)*fine);
   float row=y*4.7f,brick=hash2(u*2.1f+.5f*fract(floorf(row)*.5f)*2,row);
   float joint=fmaxf(line(row+.5f,.061f),line(u*2.1f+.5f*fract(floorf(row)*.5f)*2+.5f,.031f))*fine;
   V beneath=mix(v(.187f,.089f,.057f),v(.291f,.157f,.103f),brick)*(1-.47f*joint);
   float streak=ease(.49f,.81f,run)*(.37f+.63f*patch);
   base=coat*(.83f+.31f*(mottle-.5f)+.17f*(grain-.5f)*fine);
   base=mix(base,base*.41f+v(.031f,.025f,.019f),.71f*streak);
   base=mix(base,v(.361f,.323f,.261f),.53f*worn);
   base=mix(base,beneath,peeled);
   base=base*(1-.57f*splash(y)*(.57f+.43f*mottle));
   return rgb(0);
 }
 case MARKETWALL_BOARD:{
   float plank=(crossways>0?p.x:p.z)*5.3f+31*seed,b=hash2(plank,3);
   float vein=noise(p*v(31.f,2.1f,31.f)),gap=line(plank+.5f,.047f)*fine;
   float bare=ease(.57f,.74f,.51f*mottle+.29f*vein+.34f*handHeight(y)+.12f*(b-.5f));
   base=joinery(seed)*(.77f+.29f*b+.27f*(vein-.5f)*fine);
   base=mix(base,v(.211f,.137f,.083f)*(.71f+.57f*vein),.83f*bare);
   base=base*(1-.51f*gap)*(1-.47f*splash(y));
   gloss=.17f*(1-bare);
   return rgb(0);
 }
 case MARKETWALL_TILE:{
   float steep=sqrtf(fmaxf(.09f,1-n.y*n.y));
   float row=y/steep*3.1f,column=u*3.7f+.5f*fract(floorf(row)*.5f)*2;
   float id=hash2(column,row),lip=ease(.27f,.02f,fract(row)),round=fabsf(fract(column)-.5f);
   V glaze=seed<.27f?v(.057f,.107f,.127f):seed<.53f?v(.273f,.097f,.049f):seed<.79f?v(.077f,.151f,.119f):v(.163f,.137f,.119f);
   float average=ease(.07f,.27f,px);
   float relief=mix((1-.61f*lip)*(1.13f-.93f*round*round*4*.41f)*(.73f+.51f*id),.83f,average);
   float moss=ease(.61f,.77f,.63f*patch+.37f*mottle);
   base=mix(glaze*relief,v(.061f,.083f,.037f)*relief,.61f*moss);
   gloss=.23f*(1-moss);
   return rgb(0);
 }
 case MARKETWALL_LINEN:{
   float i=fract(seed*7.3f);
   V dye=i<.31f?v(.677f,.641f,.569f):i<.43f?v(.571f,.177f,.097f):i<.55f?v(.133f,.279f,.391f):
         i<.67f?v(.617f,.431f,.149f):i<.79f?v(.237f,.391f,.277f):i<.89f?v(.493f,.257f,.311f):v(.151f,.161f,.207f);
   float weave=fract(seed*31.7f);
   if(weave<.31f)dye=mix(dye,v(.663f,.619f,.531f),.79f*line(u*5.7f+seed*9,.19f)*ease(.13f,.03f,px));
   else if(weave<.43f)dye=mix(dye,v(.663f,.619f,.531f),.71f*line(y*6.1f,.17f)*ease(.13f,.03f,px));
   base=dye*(.81f+.29f*mottle);gloss=.03f;
   return base*v(.081f,.059f,.041f);
 }
 case MARKETWALL_LEAF:
   base=mix(mix(v(.049f,.131f,.037f),v(.163f,.253f,.057f),fract(seed*3.1f)),v(.117f,.193f,.137f),ease(.61f,.91f,seed));
   if(fract(seed*11.3f)<.057f)base=v(.593f,.153f,.127f);
   base=base*(.73f+.49f*mottle);gloss=.12f;
   return base*v(.037f,.031f,.016f);
 case MARKETWALL_PLATE:return numeral(p,bay,side,px,base,gloss);
 case MARKETWALL_SIGN:return signboard(p,n,bay,side,px,base,gloss);
 case MARKETWALL_LAMP:{
   V hue=seed<.41f?tungsten():seed<.71f?paperLight():workWhite();
   base=v(.31f,.27f,.21f);gloss=.21f;
   return hue*(2.61f+1.3f*sat(-dot(n,d)));
 }
 default:
   base=v(.019f,.025f,.029f);gloss=.31f;
   return (spanned(p)?overStreet(p,d,px):room(q,e,bay,side,px))*(.87f+.13f*ease(.71f,.41f,run));
 }
}

static __noinline__ __device__ Fixture nearbyLamp(V pos,V n,U seed){
 bool bridge=pos.z>54&&pos.z<87&&fabsf(pos.x)<24&&pos.y<41;
 Fixture chosen{};
 if(!within(pos)&&!bridge)return chosen;
 int side=pos.x>0?1:-1,home=bayAt(pos);
 float offset=pos.z-arcadeLight(home,side).z;
 float total=0;
 auto consider=[&](const Fixture& f,int id){
   V delta=f.p-pos;
   float r2=dot(delta,delta);
   if(r2>94||r2<.02f)return;
   V beam=unit(delta);
   float weight=f.power*sat(dot(n,beam))*(.41f+.59f*sat(.37f+beam.y))/(1.7f+r2)*ease(94,49,r2);
   if(weight<=0)return;
   total+=weight;
   if(rnd(seed+631+id)*total<=weight)chosen=f;
 };
 if(bridge)for(int rank=0;rank<3;rank++)for(int k=0;k<crossingLamps(rank);k++)consider(crossingLamp(rank,k),40+k+8*rank);
 if(within(pos))for(int j=0;j<2;j++){
   int bay=j?home+(offset>0?1:-1):home;
   if(bay<0||bay>=bays)continue;
   int count=fixtures(kind(bay,side));
   for(int k=0;k<count;k++)consider(fixture(bay,side,k),k+j*17);
 }
 chosen.power=total;
 return chosen;
}
D V lampwork(V pos,V origin,V n,V d,float gloss,U seed,float shutter){
 Fixture chosen=nearbyLamp(pos,n,seed);
 if(chosen.power<.004f)return rgb(0);
 V at=chosen.p+v(rnd(seed+661)-.5f,.4f*(rnd(seed+662)-.5f),rnd(seed+663)-.5f)*.23f,delta=at-origin;
 float r=len(delta);
 Face blocker;float t;
 if(trace(origin,delta/r,blocker,t,shutter)&&t<r-.43f)return rgb(0);
 float specular=powf(sat(dot(unit(delta/r-d),n)),61.f)*gloss;
 return chosen.hue*(chosen.power*(1+1.3f*specular));
}
}
