#pragma once
#include "architecture.h"
#include "survey.h"
#include "freight.h"
#include <numeric>

namespace survey {
struct Lot {
 float left,right,nearZ,farZ;
 float u()const{return (left+right)*.5f;}
 float w()const{return (nearZ+farZ)*.5f;}
 float spanX()const{return right-left;}
 float spanZ()const{return farZ-nearZ;}
 Lot trim(float x,float z)const{return {left+x,right-x,nearZ+z,farZ-z};}
 Lot wing(float x,float z,float a,float b)const{
   return {left+spanX()*x,left+spanX()*a,nearZ+spanZ()*z,nearZ+spanZ()*b};
 }
};
inline void building(Mesh& m,Lot b,float base,float top,U mat,float patina){
 V rim[]={project(b.left,b.nearZ,top),project(b.left,b.farZ,top),
          project(b.right,b.farZ,top),project(b.right,b.nearZ,top)};
 m.seed=patina;
 m.quad(rim[0],rim[1],rim[2],rim[3],mat);
 V drop=Y*(top-base);
 for(int j=0;j<4;j++){
   V p=rim[j],q=rim[(j+1)%4];
   m.quad(p,q,q-drop,p-drop,mat);
 }
}
inline void office(Mesh& m,Lot wall,float height,float mass,float tone,Dice d){
 bool across=wall.spanX()>wall.spanZ();
 auto pad=[&](float x,float z,float a,float b){
    return across?wall.wing(x,z,a,b):wall.wing(z,x,b,a);
 };
 float cornice=height+133+350*d();
 float rise=360+mass*1680*d();
 float light=sat(.49f*tone+.48f*d());
 building(m,pad(.06f,.16f,.92f,.77f),height-47,cornice,WAREHOUSE,.61f*tone);
 float split=.39f+.17f*d();
 bool twin=wall.spanX()+wall.spanZ()>891&&d()>.31f;
 for(int k=0;k<1+int(twin);k++){
    float a=k?split+.052f:.119f,b=k?.861f:twin?split-.058f:.716f;
    float h=cornice+rise*(k?.56f+.43f*d():1.f);
    Lot shaft=pad(a,.21f,b,.59f+.15f*d());
    building(m,shaft,cornice-21,h,DISTRICT,light*.55f+.31f*d());
    if(d()>.28f)
       building(m,shaft.wing(.17f,.21f,.76f,.86f),h-19,h+88+270*d(),EXCHANGE,.3f+.62f*d());
 }
 if(d()>.31f){
    float hi=cornice+rise*.772f;
    building(m,pad(.24f,.61f,.41f,.84f),height-28,hi,EXCHANGE,.29f+.62f*d());
    building(m,pad(.245f,.65f,.402f,.8f),hi-48,hi+53,DISTRICT,.81f);
 }
}

inline void parcel(Mesh& m,Lot b,U code,float ward,int tier=0){
 float u=b.u(),w=b.w(),width=b.spanX(),depth=b.spanZ();
 V centre=flatten(u,w);
 float radius=hypotf(centre.x,centre.z),span=fmaxf(width,depth);
 if(radius+span*1.1f<18900||radius-span*1.1f>1220000)return;
 Dice d{hash32(code+35891)};
 float lotSize=270+radius*.00579f+radius*radius*3.1e-10f;
 float valley=.5f+.19f*cosf(.000039f*u+.000021f*w)+.16f*sinf(.00016f*w+.000067f*u)
             +.15f*cosf(.000069f*w-.00005f*u);
 float busy=.32f*ward+.68f*valley;
 auto district=precinct(u,w);
 float civic=ease(860000,461000,radius);
 float head=radius<420000?centres(v(u,0,w)):0;
 float mill=ease(.28f,.74f,district.material)*civic*(1-.83f*head);
 float target=lotSize*(.87f+.62f*d())*(1.48f-.78f*busy)*(1+.12f*civic+.78f*mill)*(1-.45f*head);
 float rail=freightClear(v(u,0,w));
 if(fabsf(rail)<.78f*span)target=fminf(target,380+radius*.00174f);
 if((span>1.31f*target||width*depth>target*target)&&tier<18){
   bool cut=width>depth*(.59f+.99f*d());
   float split=.31f+.38f*d();
   float lane=fminf(.042f*span,21.f+span*(.0028f+.016f*d()));
   Lot a=b,c=b;
   if(cut){
     float x=b.left+width*split;
     a.right=x-lane;c.left=x+lane;
   }else{
     float z=b.nearZ+depth*split;
     a.farZ=z-lane;c.nearZ=z+lane;
   }
   float amount=tier%3==0?.58f:.21f;
   parcel(m,a,2*code+1171,mix(ward,d(),amount),tier+1);
   parcel(m,c,2*code+46641,mix(ward,d(),amount),tier+1);
   return;
 }
 if(claimed(centre))return;
 float inside=apron(centre.x,centre.z);
 float lead=ease(.32f,.92f,district.material)*ease(17200,31400,radius);
 float keep=ease(27500-12400*lead,41600-5180*lead,inside)*ease(1220000,805000,radius);
 if(d()>keep||width<41||depth<41||wayGap(centre,-1,true)<.38f*span)return;
 float clear=corridor(v(u,0,w));
 if(clear<-.41f*span||rail<.14f*span)return;
 float house=ease(-180,390,district.setback);
 float street=mix(1.f,.085f+.915f*house,civic);
 float spacing=.024f+.051f*d();
 Lot wall=b.trim(width*spacing,depth*spacing);
 float local=busy*(.49f+.96f*district.volume);
 float height=(221+1330*local)*(.52f+.83f*d())*(.68f+.32f*ward);
 if(d()>.92f-.074f*district.volume)height+=254+1341*d();
 height=height*street*(1-.41f*mill);
 bool verge=fminf(rail,clear)<span*.63f;
 if(verge)height*=.14f;
 float colour=sat(.23f*ward+.17f*busy+.37f*d()+.47f*district.material-.104f);
 U mat=district.seed>.62f?WAREHOUSE:DISTRICT;
 building(m,wall,-118,height,mat,colour);
 if(verge||street<.55f)return;
 if(head>.11f&&width>125&&depth>124&&rnd(code+5492)<head*.973f){
    office(m,wall,height,head,colour,d);
    return;
 }
 if(d()>.852f-.39f*ease(210000,860000,radius))return;
 if(mill>.56f&&width>790&&depth>760&&radius<360000&&d()<.71f){
    bool reversed=district.seed>.49f;
    float rise=91+232*d();
    auto shed=[&](float x,float z,float a,float b,float lo,float hi,U paint,float tone){
       Lot bay=reversed?wall.wing(z,x,b,a):wall.wing(x,z,a,b);
       building(m,bay,lo,hi,paint,tone);
    };
    float f=.34f+.29f*district.seed;
    shed(.063f,.09f,.93f,f,height-38,height+rise,DISTRICT,.82f*colour+.103f);
    shed(.091f,.147f,.79f,f-.047f,height+rise-17,height+rise+61,
         d()>.51f?WAREHOUSE:EXCHANGE,.74f*colour+.17f);
    shed(.08f,f+.057f,.91f,.92f,height-29,height+.86f*rise,WAREHOUSE,colour*.53f);
    for(int k=0;k<4;++k){
       float a=.1f+.203f*k;
       shed(a,f+.081f,a+.158f,.879f,height+.76f*rise,height+(1.01f+.42f*d())*rise,
            k==0?EXCHANGE:DISTRICT,colour*.64f+.31f*d());
    }
    return;
 }
 float style=d();
 float rise=fminf(1250.f,.44f*height+d()*324);
 if(style<.36f){
   Lot roof=wall.wing(.068f,.18f,.31f+.41f*d(),.94f);
   building(m,roof,height-37,height+rise*.46f,WAREHOUSE,.73f*colour+.23f*d());
   if(d()>.69f)building(m,wall.wing(.78f,.11f,.88f,.93f),
            height-41,height+rise*.32f,EXCHANGE,.74f*d());
 }else if(style<.64f){
   float step=.48f+.28f*d();
   Lot roof=wall.wing(.18f,.18f,step,.81f);
   building(m,roof,height-37,height+rise,DISTRICT,.67f*colour+.23f*d());
   if(busy>.37f)building(m,roof.wing(.14f,.069f,.53f,.93f),
           height+rise-39,height+rise*1.38f,EXCHANGE,.33f+.64f*d());
 }else{
   float end=.61f+.33f*d();
   building(m,wall.wing(.11f,.06f,.88f,.44f),height-33,height+rise*.31f,
            WAREHOUSE,.56f*colour+.32f*d());
   building(m,wall.wing(.11f,.53f,end,.93f),height-33,height+rise*.63f,
            DISTRICT,.53f*colour+.47f*d());
 }
}

inline V routePoint(int route,float t,float shift,float altitude){
 float centre=crossing(route,t)+shift;
 return longitudinal(route)?project(centre,t,altitude):project(t,centre,altitude);
}
inline void guideways(Mesh& m){
 for(int k=0;k<4;k++){
   float gauge0=gauge(k);
   float altitude=k==1?910:k==2?1260:480;
   for(int i=-790;i<790;i++){
     float u=i*1497.f,v0=u+1497;
     V centre=routePoint(k,u,0,altitude);
     float reach=hypotf(centre.x,centre.z);
     float taper=ease(1260000,924000,reach);
     float g=gauge0*(.17f+.83f*taper);
     V q=chart(centre);
     float crossingGap=freightClear(q);
     for(int j=0;j<4;++j)if(longitudinal(j)!=longitudinal(k)){
       float cross=longitudinal(j)?q.x-crossing(j,q.z):q.z-crossing(j,q.x);
       crossingGap=fminf(crossingGap,fabsf(cross)-gauge(j));
     }
     if(!taper)continue;
     Dice d{hash32(2477+i+k*1809)};
     auto track=[&](float x,float a,float y,float h,U mat){
       float base=altitude+y;
       V near0=routePoint(k,u,x-a,base),near1=routePoint(k,u,x+a,base);
       V far0=routePoint(k,v0,x-a,base),far1=routePoint(k,v0,x+a,base);
       m.quad(near0,near1,far1,far0,mat);
       m.quad(near0,far0,far0-Y*h,near0-Y*h,mat);
       m.quad(far1,near1,near1-Y*h,far1-Y*h,mat);
     };
     m.seed=.19f+.62f*d();
     track(0,g,0,crossingGap<2900?83.f:altitude+230,TRACKBED);
     for(int s:{-1,1}){
       track(.948f*s*g,g*.082f,103,145,EXCHANGE);
       track(.801f*s*g,g*.043f,66,79,RAILWAY);
       track(.316f*s*g,g*.048f,49,61,TRANSFORMER);
       if(i%31==1||i%31==2)track(.58f*s*g,g*.16f,184,207,WAREHOUSE);
       if((i+42*s)%27==0&&crossingGap>4.5f*g){
         float a=.64f*g;
         float b=(1.74f+d())*g;
         float x=crossing(k,u)+s*1.52f*g;
         Lot base=longitudinal(k)?Lot{x-a,x+a,u-b,u+b}:Lot{u-b,u+b,x-a,x+a};
         building(m,base,-191,altitude+385,EXCHANGE,.24f+.51f*d());
         building(m,base.wing(.17f,.22f,.82f,.83f),altitude+305,
                  altitude+670+463*d(),WAREHOUSE,.48f+.31f*d());
       }
     }
   }
 }
}
}

#include "terminus.h"
#include "spur.h"
#include "metropolis_blocks.h"

namespace survey {
struct Estate {
 Mesh& m;V base;float yaw,w,l,tone;Dice d;bool fine=false;
 V at(float x,float z)const{
   return base+v(cosf(yaw)*x*w+sinf(yaw)*z*l,0,cosf(yaw)*z*l-sinf(yaw)*x*w);
 }
 float shade(float spread){return sat(tone+spread*(d()-.5f));}
 void slab(float x,float z,float a,float b,float lo,float hi,U mat,float patina){
   V u=v(cosf(yaw),0,-sinf(yaw))*(.5f*a*w),n=v(sinf(yaw),0,cosf(yaw))*(.5f*b*l),h=Y*((hi-lo)*.5f);
   V o=at(x,z)+Y*((lo+hi)*.5f);
   if(hi<620&&mat<DISTRICT)mat=DISTRICT;
   m.seed=patina;
   m.panel(o+u,h,n,mat);m.panel(o-u,n,h,mat);
   m.panel(o+n,u,h,mat);m.panel(o-n,h,u,mat);
   m.panel(o+h,n,u,mat);
 }
 U stone()const{return tone>.78f?CERAMIC:tone>.26f?CLADDING:BASALT;}
 void capped(float x,float z,float a,float b,float lo,float hi,U skin){
   float t=shade(.24f);
   slab(x,z,a,b,lo,hi,skin,t);
   slab(x,z,a*1.03f,b*1.03f,hi,hi+11,stone(),t);
   if(fine)machinery(x,z,a,b,hi+11,6);
 }
 void machinery(float x,float z,float a,float b,float y,int count){
   for(int k=0;k<count;k++){
     float u=x+.74f*a*(d()-.5f),q=z+.74f*b*(d()-.5f);
     float width=a*(.11f+.23f*d()),length=b*(.09f+.31f*d());
     int type=d.choose(5);
     float rise=type==0?3.f:9+37*d();
     slab(u,q,width,length,y-2,y+rise,type==0?INK:type==1?LOUVRE:type==2?WEATHERED:type==3?BASALT:CLADDING,shade(.7f));
     if(type==1)slab(u,q,width*.43f,length*.86f,y+rise,y+rise+7,CLADDING,shade(.5f));
     if(type==2)for(int j=-1;j<=1;j++)slab(u+.31f*j*width,q,width*.13f,length*1.21f,y+rise,y+rise+11,LOUVRE,shade(.4f));
   }
 }
 void podium(float a,float b,float top){
   float t=shade(.16f);
   slab(0,0,a,b,-90,top,DISTRICT,t);
   if(top>620)slab(0,0,a*.94f,b*.94f,top,top+17,stone(),t);
   if(fine)machinery(0,0,a,b,top+(top>620?17:0),fminf(w,l)>600?26:9);
 }
 void plant(float x,float z,float a,float b,float y){
   for(int k=0;k<3;k++){
     float u=x+a*(d()-.5f)*.72f,q=z+b*(d()-.5f)*.72f;
     slab(u,q,a*(.13f+.2f*d()),b*(.13f+.24f*d()),y,y+17+41*d(),k==0?EXCHANGE:WAREHOUSE,shade(.5f));
   }
 }
 void high(float h){
   float deck=h*(.17f+.13f*d());
   podium(1,1,deck);
   plant(0,0,1,1,deck+10);
   float x=.12f*(d()-.5f),z=.12f*(d()-.5f),shape=d();
   if(shape<.3f){
     float lower=.67f+.2f*d();
     for(int s:{-1,1}){
       float rise=s>0?h:h*lower;
       capped(x+.235f*s,z,.31f,.67f,deck,rise*.83f,GLASS);
       slab(x+.235f*s,z+.04f,.23f,.41f,rise*.83f,rise,WALL,shade(.2f));
     }
     slab(x,z,.24f,.21f,h*.41f,h*.47f,BRONZE,.6f);
   }else if(shape<.7f){
     float a=.61f+.13f*d(),b=.61f+.13f*d();
     capped(x,z,a,b,deck,h*.61f,WALL);
     capped(x+.05f,z-.04f,a*.71f,b*.72f,h*.61f,h*.86f,GLASS);
     slab(x+.07f,z-.05f,a*.44f,b*.43f,h*.86f,h,WALL,shade(.2f));
   }else{
     Dice next=d;
     tower(m,base+Y*(deck+128),fminf(w,l)*(.31f+.07f*d()),h-deck-128,next,2);
     slab(0,0,.79f,.78f,deck,deck+131,DISTRICT,shade(.2f));
   }
 }
 void cluster(float h){
   float deck=h*(.13f+.09f*d());
   podium(1,1,deck);
   slab(.06f,-.04f,.74f,.79f,deck,deck+93,DISTRICT,shade(.3f));
   for(int k=0;k<5;k++){
     float a=(k+.6f*d())*1.257f,reach=.27f+.06f*d();
     Dice next{hash32(d.s+k)};
     tower(m,at(reach*cosf(a),reach*sinf(a))+Y*(deck+128),fminf(w,l)*(.1f+.055f*d()),h*(k==0?1.f:.43f+.38f*d())-deck-128,next,2);
   }
 }
 void terrace(float h){
   float turn=d()>.5f?.13f:-.13f;
   float shrink=.21f+.05f*d(),level=h*(.36f+.17f*d());
   podium(1,1,level);
   for(int k=1;k<4;k++){
     float size=1-shrink*k,top=level+(h-level)*k/3.f*(.8f+.2f*d());
     capped(turn*k*.7f,-.077f*k,size,size,level+(h-level)*(k-1)/3.f-30,top,k%2?GLASS:WALL);
   }
   plant(-turn*2.9f,.33f,.36f,.31f,level+10);
 }
 void works(float h){
   podium(1,1,h*.62f);
   int bays=4+d.choose(4);
   float reach=.62f+.2f*d();
   for(int k=0;k<bays;k++){
     float x=-.44f+.88f*(k+.5f)/bays,rise=h*(.79f+.25f*d());
     slab(x,-.47f+.5f*reach,.66f/bays,reach,h*.62f,rise,k%3==1?EXCHANGE:DISTRICT,shade(.3f));
     slab(x,-.47f+.5f*reach,.23f/bays,reach*.96f,rise,rise+19,WAREHOUSE,shade(.4f));
   }
   float r=.09f*fminf(w,l);
   m.seed=shade(.2f);
   m.drum(at(.27f,.33f+.07f*d())+Y*(h*.55f),h*.38f+46,r,r*.93f,WAREHOUSE,10);
   slab(-.21f,.39f,.42f,.14f,h*.6f,h*(1.2f+.5f*d()),DISTRICT,shade(.2f));
 }
 void campus(float h){
   podium(1,1,.17f*h);
   podium(.83f,.79f,.26f*h);
   for(int x:{-1,1})for(int z:{-1,1}){
     Estate wing{m,at(.27f*x,.25f*z)+Y*(.25f*h),yaw,.25f*w,.23f*l,tone,Dice{hash32(d.s+U(3*x+z+7))},fine};
     wing.high(h*(.42f+.22f*wing.d()));
   }
   capped(0,0,.17f,.71f,.26f*h,.37f*h,GLASS);
   Dice next=d;
   tower(m,base+Y*(.26f*h),.083f*(w+l)*.5f,.74f*h,next,1);
 }
 void block(float h){
   slab(0,0,1,1,-90,h,d()>.31f+tone?TRACKBED:DISTRICT,shade(.3f));
   if(d()>.5f)slab(.4f*(d()-.5f),.4f*(d()-.5f),.42f,.47f,h,h*(1.2f+.3f*d()),WAREHOUSE,shade(.4f));
   if(fine)machinery(0,0,1,1,h,2);
 }
 void outline(float h,int kind){
   podium(1,1,h*(kind==0?.27f:.58f));
   float x=.17f*(d()-.5f),z=.17f*(d()-.5f),a=kind==0?.62f:.74f;
   capped(x,z,a,a,h*(kind==0?.27f:.58f),h*.81f,d()>.5f?WALL:GLASS);
   slab(x,z,.47f*a,.51f*a,h*.81f,h,WALL,shade(.2f));
 }
};

constexpr float canyonStreet=-5420;
struct Approach {
 Mesh& m;int index;Way w;Dice d;
 V at(float z,float across,float h)const{
   V along=wayCourse(w,z);
   return curved(v(wayCentre(w,z)+along.z*across,0,z-along.x*across),h);
 }
 float yaw(float z)const{V along=wayCourse(w,z);return atan2f(along.x,along.z);}
 float step(float metres,float z)const{return metres*wayCourse(w,z).z;}
 void band(float z,float end,int side,float cut,float inner,float outer,float lo,float hi,U mat){
   float p=cut*wayHalf(w,z),q=cut*wayHalf(w,end);
   V a=at(z,side*(p+inner),hi),b=at(z,side*(p+outer),hi),c=at(end,side*(q+inner),hi),e=at(end,side*(q+outer),hi);
   V drop=Y*(hi-lo);
   if(side<0){std::swap(a,b);std::swap(c,e);}
   m.quad(a,c,e,b,mat);
   m.quad(a,a-drop,c-drop,c,mat);
   m.quad(e,e-drop,b-drop,b,mat);
   m.quad(b,b-drop,a-drop,a,mat);
   m.quad(c,c-drop,e-drop,e,mat);
 }
 bool open(V p,float reach)const{
   return wayGap(p,index)>reach&&corridor(chart(p))>reach&&downtown(p.x,p.z)>0;
 }
 void bed(){
   int count=0;
   float end=index==0?canyonStreet:w.finish;
   for(float z=w.start;z<end;count++){
     float reserve=corridor(chart(at(z,0,0)));
     float next=fminf(end,z+step(460,z)),gap=.03f*(next-z),lamp=index==0?.16f*wayHalf(w,z):15.f;
     if(reserve>-900)for(int s:{-1,1}){
       m.seed=.2f;
       band(z,next,s,1,-wayHalf(w,z)-4,14,-160,32,TRACKBED);
       m.seed=.5f;
       band(z+gap,next-gap,s,.27f,-13,index==0?21:9,30,51,RAILWAY);
       band(z+gap,next-gap,s,.8f,-lamp,lamp,30,76,TRANSFORMER);
     }
     if(count%7==4&&z<w.finish-900&&reserve>900){
       float c=.5f*(z+next),h=430+190*d(),a=step(47,z);
       m.seed=.5f;
       for(int s:{-1,1}){
         band(c-a,c+a,s,1,-wayHalf(w,c),30,h-61,h,EXCHANGE);
         band(c-.3f*a,c+.3f*a,s,1,-wayHalf(w,c),26,h,h+27,RAILWAY);
       }
     }
     z=next;
   }
 }
 float landing(float z)const{return index==0?ease(w.finish+300,w.finish-4100,z):1.f;}
 float crest(float z)const{
   float grand=ease(w.start-2600,w.start+15500,z);
   return (.61f+.39f*grand)*(.89f+.15f*sinf(z*.00071f+2*index)+.11f*sinf(z*.0019f));
 }
 void wall(int side,float inner,float depth,float level,float high,float pace,float tone){
   float z=w.start+300*d(),widest=depth;
   while(z<w.finish){
     float next=fminf(w.finish,z+step(pace*(.61f+.83f*d()),z)),c=.5f*(z+next),seam=step(9,z);
     depth=widest*(.86f+.14f*d())*(.63f+.37f*landing(c));
     float deck=level*crest(c)*(.87f+.25f*d())*(.57f+.43f*landing(c));
     float bright=tone*mix(1.f,1.4f,ease(-10000,-16000,c));
     U id=hash32(d.s);
     Dice lot{id};
     if(open(at(c,side*(wayHalf(w,c)+inner+.5f*depth),0),.5f*depth+60)&&next-z>pace*.4f){
       m.seed=sat(bright+.17f*(lot()-.5f));
       band(z+seam,next-seam,side,1,inner,inner+depth,-90,deck,DISTRICT);
       band(z+3*seam,next-3*seam,side,1,inner+18,inner+depth-18,deck,deck+14,c<-13500?CERAMIC:CLADDING);
       band(z+4*seam,next-4*seam,side,1,inner+28,inner+61,deck+14,deck+59,CLADDING);
       Estate roof{m,at(c,side*(wayHalf(w,c)+inner+.5f*depth),0),yaw(c),depth-50,(next-z)/wayCourse(w,c).z-70,tone,Dice{id+5}};
       roof.machinery(0,0,1,1,deck+14,c>-16000?34:c>-24000?14:6);
       if(c>-16000)for(int k=-5;k<=5;k++)roof.slab(.17f,.083f*k,.56f,.021f,deck+14,deck+25,k%2?LOUVRE:CLADDING,.23f+.4f*lot());
       int count=high>0?2:0;
       for(int k=0;k<count;k++){
         float q=mix(z,next,(k+.5f)/count),across=side*(wayHalf(w,q)+inner+depth*(.57f+.13f*(lot()-.5f)));
         float rise=mix(deck+190,high*crest(q),powf(lot(),1.3f));
         float width=depth*(.46f+.15f*lot()),length=(next-z)/count*(.61f+.17f*lot());
         Estate e{m,at(q,across,0),yaw(q),width,length,sat(tone+.2f*(lot()-.5f)),Dice{hash32(lot.s)},c>-19000};
         if(k==0&&lot()>.45f){
           Dice next=e.d;
           tower(m,e.base+Y*(deck+10),.36f*fminf(width,length),fmaxf(210,rise-deck),next,index==0&&q>-21000?1:2);
         }else{
           e.capped(0,0,1,1,deck,mix(deck,rise,.67f),lot()>.5f?WALL:GLASS);
           e.capped(.1f,-.09f,.63f,.66f,mix(deck,rise,.67f),rise,GLASS);
         }
       }
     }
     z=next;
   }
 }
 void build(){
   bed();
   for(int s:{-1,1}){
     if(index==0){
       wall(s,14,690,1010,2620,870,.67f);
       wall(s,718,230,660,1240,590,.51f);
     }else wall(s,14,250,430,s>0?870.f:0.f,640,.61f);
   }
 }
};

struct Township {
 Mesh& m;int i,j;U id;V heart;
 int kind;float tone,yaw,pace,across,peak,valley;
 Township(Mesh& mesh,int a,int b):m(mesh),i(a),j(b),id(hash32(U(a+97)*7013u+U(b+61)*389u+51343u)),heart(quarterSite(a,b)){
   Dice d{id};
   V q=chart(v(heart.x,0,heart.z));
   auto borough=precinct(q.x,q.z);
   float score=.56f*d()+.31f*borough.volume+.21f*ease(33000,9500,hypotf(heart.x,heart.z+3600))+((i+j)&1?.09f:-.09f);
   kind=score>.63f?0:score>.43f?1:score>.25f?2:3;
   float mood=d();
   tone=kind==0?.41f+.43f*mood:kind==1?.14f+.37f*borough.material+.27f*mood:kind==2?.07f+.39f*mood:.04f+.09f*mood;
   yaw=1.1f*(d()-.5f);
   pace=kind==0?310+60*d():kind==1?370+130*d():kind==2?510+190*d():330+120*d();
   across=pace*(.82f+.45f*d());
   peak=kind==0?1750+900*d():kind==1?690+560*d():kind==2?290+250*d():130+110*d();
   valley=kind==3?80:150+150*d();
 }
 V locate(float u,float w)const{
   float a=u+74*sinf(.00137f*w+i),b=w+81*sinf(.00121f*u+j);
   return v(heart.x+cosf(yaw)*a+sinf(yaw)*b,0,heart.z+cosf(yaw)*b-sinf(yaw)*a);
 }
 float room(V p,float& border)const{
   Quarter here=quarter(p.x,p.z);
   if(here.i!=i||here.j!=j)return -1;
   V q=chart(curved(p,0));
   float way=wayGap(p,-1,true);
   float solid=fminf(fminf(here.edge-38,corridor(q)+90),fminf(freightClear(q)-40,stationYard(q)));
   border=fminf(fminf(solid,way-540),precinct(q.x,q.z).setback);
   return fminf(solid,fminf(downtown(p.x,p.z)-60,way));
 }
 void lot(float u,float w,float a,float b,int depth,U code){
   V p=locate(u,w);
   Dice d{hash32(code)};
   float border=0,free=room(p,border),reach=.5f*fminf(a,b),distance=hypotf(p.x,p.z+14000);
   if(free<-.71f*fmaxf(a,b))return;
   bool low=border<valley+reach;
   bool divisible=depth==0||(depth==1&&distance<27000&&a>130);
   if(!divisible&&free<reach)return;
   if(divisible&&(free<reach||low||(depth==0&&d()<.21f))){
     for(int k=0;k<4;k++)lot(u+a*(k&1?.25f:-.25f),w+b*(k&2?.25f:-.25f),.5f*a,.5f*b,depth+1,code*4+U(k)+917);
     return;
   }
   float hill=ease(valley,2100,border);
   float shoulder=ease(300,3700,wayGap(p,-1,true));
   float h=peak*(kind==0?.37f+.63f*hill:.78f+.22f*hill)*(.67f+.53f*d())*(.43f+.57f*shoulder);
   if(border<valley)h=(border<0?24:45)+(border<0?36:95)*d();
   else if(depth>0)h*=kind==0?.57f:.71f;
   float high=p.z>-5600&&p.z<2000?1900.f:2700.f;
   h=fminf(h,high);
   float shade=tone*(.53f+.47f*shoulder)*(border<valley?.49f:1.f)+.26f*(d()-.5f);
   float gap=fminf(.17f*a,31.f+17*d());
   Estate e{m,curved(p,0),yaw,a-gap,b-gap,sat(shade),Dice{hash32(d.s)},hypotf(p.x,p.z+9000)<14000};
   bool island=kind>1&&border>=valley&&depth<2&&a<2*pace&&d()<(kind==2?.16f:.25f);
   if(island){
     h=(520+1080*d()*d())*(.5f+.5f*shoulder);
     e.tone=sat(e.tone+.17f);
   }
   if(island&&distance<=27000)e.terrace(h);
   else if(island)e.outline(h,0);
   else if(border<valley||kind==3||depth==2)e.block(h);
   else if(distance>27000||a<180)e.outline(h,kind);
   else if(a>2.5f*pace)e.campus(fminf(high,kind==0?1.21f*h:kind==1?1.4f*h:2.1f*h));
   else if(kind==2)e.works(h);
   else if(kind==0&&e.fine&&h>900&&e.d()<.37f)e.cluster(h);
   else if(kind==0&&e.d()<.29f+.65f*hill)e.high(h);
   else e.terrace(kind==0?.6f*h:h);
 }
 void build(){
   int nx=int(6900/pace),nz=int(6900/across);
   for(int a=-nx;a<=nx;a++)for(int b=-nz;b<=nz;b++){
     U code=id+U(a+nx)*613u+U(b+nz);
     bool centre=abs(a)<=1&&abs(b)<=1&&kind!=3;
     if(centre){
       if(a==0&&b==0)lot(0,0,3*pace,3*across,0,code);
       continue;
     }
     int g=a>>1,h=b>>1;
     bool large=!(g>=-1&&g<=0&&h>=-1&&h<=0)&&rnd(id+U(g+80)*271u+U(h+80))<.13f;
     if(!large)lot(a*pace,b*across,pace,across,0,code);
     else if(!(a&1)&&!(b&1))lot((a+.5f)*pace,(b+.5f)*across,2*pace,2*across,0,code);
   }
 }
};
inline void keepUnclaimed(Mesh& m,const Mesh& blocks){
 constexpr size_t corners=36;
 if(blocks.vertices.size()%corners||!blocks.smoothing.empty())throw std::runtime_error("Foundations must be plain boxes");
 for(size_t i=0;i<blocks.vertices.size();i+=corners){
   auto first=blocks.vertices.begin()+i;
   V centre=std::accumulate(first,first+corners,rgb(0))*(1.f/corners);
   if(downtown(centre.x,centre.z)>180&&claimed(centre))continue;
   m.vertices.insert(m.vertices.end(),first,first+corners);
   m.faces.insert(m.faces.end(),blocks.faces.begin()+i/3,blocks.faces.begin()+(i+corners)/3);
 }
 m.seed=blocks.seed;
}
inline void quarters(Mesh& m){
 for(int i=-11;i<=11;i++)for(int j=-11;j<=11;j++)if(metropolitan(i,j))Township{m,i,j}.build();
 for(int k=0;k<wayCount;k++)Approach{m,k,way(k),Dice{U(77131+k*911)}}.build();
}
}

inline void outerBelt(Mesh& m,bool arriving=false){
 constexpr int width=19;
 if(arriving)metropolis::blocks(m);
 else for(int i=-width;i<=width;i++)for(int j=-width;j<=width;j++){
   constexpr float size=71200;
   float x=(i-.464f)*size,z=(j-.61f)*size;
   U seed=hash32((i+width)*47+j+width+942523);
   survey::parcel(m,{x,x+size,z,z+size},seed,rnd(seed));
 }
 survey::freight(m);
 survey::guideways(m);
 survey::terminals(m);
 survey::spur::Viaduct{m}.build();
}
