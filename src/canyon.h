#pragma once
#include "mesh.h"
#include "skyways.h"
#include "departures.h"
#include "parapets.h"
#include "canyon_parts.h"

namespace canyon {
constexpr float ground=1164;
inline Coat lamplit(Coat c){c.wet=7;return c;}
struct Quarter {
 Mesh& m;int side;Dice d;

 V away()const{return X*float(side);}
 Parts wall(float x){return Parts(Kit{m,side,Dice{hash32(++d.s)},away()*x,Z,-away()});}
 Parts gable(float z){return Parts(Kit{m,side,Dice{hash32(++d.s)},Z*z,away(),-Z});}
 float some(float a,float b){return mix(a,b,d());}
 template<int N> Coat pick(const Coat (&list)[N]){return list[d.choose(N)].shade(d.choose(9)-4);}

 void slab(float z0,float z1,float x0,float x1,float y,bool top,Coat c){
   Parts w=wall(x0);
   m.seed=w.plain(c);
   w.plate(w.at(.5f*(z0+z1),y,-.5f*(x1-x0)),Z*(.5f*(z1-z0)),away()*(.5f*(x1-x0)),top?Y:-Y,c.mat);
 }
 Grid mass(float z0,float z1,float x,float y0,float y1,const Bays& b,float open=0){
   Parts w=wall(x);
   Grid g=w.facade(z0,z1,y0,y1,b);
   float back=std::fmax(open,x+16);
   slab(z0,z1,x-.1f,back,y1,true,flags);
   slab(z0,z1,x-.1f,back,y0,false,b.wall.shade(-4));
   if(open>x+3.1f){
     Parts e=gable(z0);
     Grid h=e.facade(x,open,y0,y1,b);
     dress(e,h,b,.8f);
   }else if(open>x+.15f){
     Parts e=gable(z0);
     m.seed=e.coat(g,b.wall);
     e.box(x-b.proud,open+.1f,y0,y1,-.3f,0,b.wall.mat);
     if(open>x+1.5f&&e.fine(x,.5f*(y0+y1))<.7f){
       if(d()<.5f)e.pipes(x+.55f,y0,y1,1+d.choose(2),.17f,iron);
       else for(int j=0;j<g.k;j++){
         float y=g.floor(j)+b.sill;
         m.seed=e.rooms(g,b.use,b.hue,b.level);
         e.plate(e.at(.5f*(x+open),y+.32f*g.h,.02f),e.u*.42f,Y*(.27f*g.h),e.n,CANYON_ROOM);
       }
     }
   }
   return g;
 }

 void oriel(Parts& w,float a,float front,float e,float y0,float y1,Bays b){
   b.pier=.36f;b.proud=.06f;b.reveal=.32f;b.ledge=.17f;b.panes=1;b.shut*=.6f;
   const float q=.70710678f;
   float l=a-.5f*front,r=a+.5f*front;
   if(!w.clear(l-e,r+e,y0-3,y1+3))return;
   V t=w.u,f=w.n;
   w.with(w.at(l,0,e),t,f).facade(0,front,y0,y1,b);
   w.with(w.at(l-e,0,0),(t+f)*q,(f-t)*q).facade(0,e/q,y0,y1,b);
   w.with(w.at(r,0,e),(t-f)*q,(f+t)*q).facade(0,e/q,y0,y1,b);
   float drop=1.6f*e,rise=.9f*e;
   m.seed=w.plain(b.wall.shade(3));
   V low[]={w.at(l-e,y0,0),w.at(l,y0,e),w.at(r,y0,e),w.at(r+e,y0,0)};
   V foot[]={w.at(a-.2f*front,y0-drop,0),w.at(a-.12f*front,y0-drop,.12f*e),w.at(a+.12f*front,y0-drop,.12f*e),w.at(a+.2f*front,y0-drop,0)};
   for(int k=0;k<3;k++)m.quad(foot[k],foot[k+1],low[k+1],low[k],b.wall.mat);
   m.seed=w.plain(d()<.5f?verdigris:iron);
   U roof=d()<.5f?U(CANYON_COPPER):U(CANYON_STEEL);
   V eave=Y*(y1-y0+.02f),peak0=w.at(a-.3f*front,y1+rise,-.1f),peak1=w.at(a+.3f*front,y1+rise,-.1f);
   V over[4];for(int k=0;k<4;k++)over[k]=low[k]+eave+(k==1||k==2?f*.3f:V{0,0,0})+t*(k<2?-.25f:.25f);
   m.tri(over[0],over[1],peak0,roof);m.quad(over[1],over[2],peak1,peak0,roof);m.tri(over[2],over[3],peak1,roof);
   for(int k=0;k<3;k++)m.quad(over[k]-Y*.32f,over[k+1]-Y*.32f,over[k+1],over[k],roof);
 }

 void dress(Parts& w,const Grid& g,const Bays& b,float life){
   float scale=w.fine(g.a,g.end(),.5f*(g.y+g.top()));
   if(scale>.75f)return;
   bool homely=b.use==HOME||b.use==STAIR;
   std::vector<int> role(g.n,0);
   for(int i=0;i<g.n;i++){
     float r=d();
     role[i]=homely?(r<.3f?1:r<.42f?2:r<.52f?3:0):(r<.1f?2:r<.2f?3:0);
     if(i&&role[i]==role[i-1]&&role[i]>1)role[i]=0;
   }
   Coat metal=d()<.5f?iron:d()<.5f?verdigris:Coat{CANYON_STEEL,U(d.choose(8)),12,3};
   Guard guard=Guard(d.choose(4));
   for(int i=0;i<g.n;i++){
     float a=g.mid(i);
     if(role[i]==1){
       int first=d.choose(3),skip=1+d.choose(2);
       for(int j=first;j<g.k;j+=skip)
         w.balcony(a,g.floor(j)+.02f,std::fmin(g.w*.92f,4.4f),some(1.f,1.7f),guard,metal);
     }else if(role[i]==3){
       w.pipes(g.line(i),g.y,g.top()+2,1+d.choose(3),some(.09f,.24f),metal);
     }
     if(scale>.42f)continue;
     for(int j=0;j<g.k;j++){
       if(role[i]==1)continue;
       float r=d()/life,y=g.floor(j)+b.sill,l=g.line(i)+.5f*b.pier,e=g.line(i+1)-.5f*b.pier;
       if(r<.09f&&homely)w.planter(l,e,y+.12f,0,.34f,.24f);
       else if(r<.17f)w.cooler(some(l+.5f,e-.4f),g.floor(j)-b.head+.08f+(g.h-b.sill)*.02f,.02f);
       else if(r<.22f&&homely&&e-l<4)w.cloths(w.at(l-.2f,y+.2f,.85f),w.at(e+.2f,y+.3f,.85f));
       else if(r<.28f)w.awning(a,g.floor(j+1)-b.head,e-l+.2f,some(.7f,1.3f),U(d.choose(8)));
       else if(r<.31f)w.sconce(g.line(i),y+.5f*(g.h-b.sill),b.hue,.7f);
     }
   }
 }

 void walkway(Parts& w,float a0,float a1,float y,float inner,float outer,Guard guard,Coat c,float busy=1){
   Grid g=w.grid(a0,a1,y,y+5.4f,3,5);
   m.seed=w.street(g,TUNGSTEN,3);
   float scale=w.fine(a0,a1,y);
   w.plate(w.at(.5f*(a0+a1),y,.5f*(inner+outer)),w.u*(.5f*(a1-a0)),w.n*(.5f*(outer-inner)),Y,CANYON_PAVING);
   m.seed=w.plain(c);
   w.box(a0,a1,y-.62f,y-.02f,outer-.3f,outer,c.mat);
   w.box(a0,a1,y-.16f,y+.06f,outer-.1f,outer+.14f,c.mat);
   m.seed=w.plain(iron);
   w.plate(w.at(.5f*(a0+a1),y-.5f,.5f*(inner+outer)),w.u*(.5f*(a1-a0)),w.n*(.5f*(outer-inner)),-Y,CANYON_STEEL);
   for(float a=a0+1.2f;a<a1;a+=some(5.6f,6.6f)){
     m.seed=w.plain(c);
     w.bar(w.at(a,y-.55f,outer-.2f),w.at(a,y-.62f*(outer-inner)-1.4f,inner),.22f,.42f,c.mat);
     w.box(a-.12f,a+.12f,y-.95f,y-.5f,inner,outer-.1f,c.mat);
     if(scale<.7f&&d()<.8f)w.strip(a+1.4f,a+3.2f,y-1.02f,.5f*(inner+outer),d()<.7f?TUNGSTEN:DAYLIGHT);
   }
   w.rail(w.at(a0,y,outer-.06f),w.at(a1,y,outer-.06f),guard,c);
   w.rail(w.at(a0,y,inner),w.at(a0,y,outer-.06f),guard,c);
   if(scale>.5f)return;
   if(busy>0)w.crowd(a0+1,a1-1,y,inner+.6f,outer-.7f,7.5f/busy);
   for(float a=a0+4*d();a<a1-3;a+=some(6,17)){
     float r=d();
     if(r<.34f)w.planter(a,a+some(1.6f,3.2f),y,outer-.8f,outer-.24f);
     else if(r<.55f){
       m.seed=w.plain({CANYON_WOOD,U(d.choose(8)),15,2});
       w.box(a,a+1.8f,y+.4f,y+.47f,inner+.3f,inner+.8f,CANYON_WOOD);
       w.box(a+.2f,a+1.6f,y,y+.4f,inner+.4f,inner+.7f,CANYON_WOOD);
     }else if(r<.7f)w.crates(a,a+3,y,inner+.2f,inner+1.5f,3);
     else{
       m.seed=w.plain(iron);
       w.box(a-.06f,a+.06f,y,y+3.1f,outer-.3f,outer-.18f,CANYON_STEEL);
       w.lantern(w.at(a,y+3.1f,outer-.24f),TUNGSTEN,.42f);
     }
   }
 }

 Grid shops(Parts& w,float a0,float a1,float y,Coat c,float scale=1){
   Bays b;b.wall=c;b.use=SHOP;b.storey=3;b.bay=U(3+d.choose(3));b.hue=U(d.choose(3));b.level=6;
   b.sill=.12f;b.head=1.05f;b.pier=.7f;b.reveal=.5f;b.shut=.2f;b.panes=1;b.ledge=0;
   Grid g=w.facade(a0,a1,y,y+5.42f,b);
   if(w.fine(a0,a1,y+3)>.55f)return g;
   for(int i=0;i<g.n;i++){
     float a=g.mid(i),r=d();
     if(r<.42f)w.awning(a,y+4.2f,g.w-.5f,some(1.2f,2.f),U(d.choose(8)));
     if(r>.3f&&r<.72f)w.board(a-.36f*g.w,a+.36f*g.w,y+4.42f,y+5.2f,.2f,U(d.choose(4)));
     if(d()<.3f*scale)w.blade(g.line(i),y+2.9f,y+4.9f,.25f,1.3f,U(d.choose(4)));
     if(d()<.35f)w.crates(a-.3f*g.w,a+.3f*g.w,y,.1f,1.1f,2);
   }
   return g;
 }

 Grid loggia(Parts& w,float a0,float a1,float y0,float y1,float deep,U storey,U bay,U use,U hue,U level,bool floor=true){
   constexpr float ceilingGap=.02f;
   Grid g=w.grid(a0,a1,y0,y1,storey,bay);
   V half=w.u*(.5f*(a1-a0)),in=w.n*(.5f*deep);
   float mid=.5f*(a0+a1);
   m.seed=w.rooms(g,use,hue,level);
   w.plate(w.at(mid,.5f*(y0+y1),-deep),half,Y*(.5f*(y1-y0)),w.n,CANYON_INSIDE);
   m.seed=w.street(g,hue,level);
   w.plate(w.at(mid,y1-ceilingGap,-.5f*deep),half,in,-Y,CANYON_PAVING);
   if(floor)w.plate(w.at(mid,y0,-.5f*deep),half,in,Y,CANYON_PAVING);
   Parts cheek=w.with(w.at(a1,0,0),-w.n,-w.u);
   Grid c=cheek.grid(0,deep,y0,y1,storey,bay);
   m.seed=cheek.rooms(c,use,hue,level);
   cheek.plate(cheek.at(.5f*deep,.5f*(y0+y1),0),cheek.u*(.5f*deep),Y*(.5f*(y1-y0)),cheek.n,CANYON_INSIDE);
   return g;
 }

 void arches(Parts& w,float a0,float a1,float y0,float spring,float top,float pitch,float pier,float deep,Coat stone,Coat trim){
   int count=std::max(1,int(roundf((a1-a0)/pitch)));
   pitch=(a1-a0)/count;
   float r=.5f*(pitch-pier),scale=w.fine(a0,a1,spring);
   int steps=scale<.4f?16:10;
   for(int i=0;i<=count;i++){
     float a=a0+i*pitch,l=i?a-.5f*pier:a0,e=i<count?a+.5f*pier:a1;
     m.seed=w.plain(stone.shade(d.choose(5)-2));
     w.box(l,e,y0,top,-1.6f,0,stone.mat);
     m.seed=w.plain(lamplit(stone));
     w.box(l,e,y0,top,-deep,-1.6f,stone.mat);
     m.seed=w.plain(stone.shade(4));
     w.box(l-.25f,e+.25f,y0,y0+1.9f,-1.6f,.4f,stone.mat);
     w.box(l-.12f,e+.12f,y0+1.9f,y0+2.4f,-1.6f,.24f,stone.mat);
     w.box(l-.22f,e+.22f,spring-.9f,spring-.3f,-1.6f,.34f,stone.mat);
     w.box(l-.36f,e+.36f,spring-.3f,spring,-deep,.5f,stone.mat);
     m.seed=w.plain(stone.shade(2));
     float half=.27f*pier;
     w.box(a-half,a+half,y0+2.4f,top,-.1f,.62f,stone.mat);
     w.box(a-half*1.3f,a+half*1.3f,top-1.4f,top,-.1f,1.02f,stone.mat);
     if(i==count)break;
     float mid=a+.5f*pitch;
     auto arc=[&](int k,float grow,float e0){float t=PI*(1-float(k)/steps);return w.at(mid+(r+grow)*cosf(t),spring+(r+grow)*sinf(t),e0);};
     for(int k=0;k<steps;k++){
       V p=arc(k,0,0),q=arc(k+1,0,0);
       V up0=p+Y*(top-p.y),up1=q+Y*(top-q.y);
       m.seed=w.plain(stone.shade(d.choose(3)-1));
       m.quad(p,q,up1,up0,stone.mat);
       m.seed=w.plain(lamplit(stone));
       m.quad(p-w.n*deep,q-w.n*deep,q,p,stone.mat);
       m.seed=w.plain(stone.shade(k%2?5:2));
       V a2=arc(k,.75f,.28f),b2=arc(k+1,.75f,.28f),c2=arc(k,-.02f,.28f),d2=arc(k+1,-.02f,.28f);
       m.quad(c2,d2,b2,a2,stone.mat);
       m.quad(a2,b2,b2-w.n*.28f,a2-w.n*.28f,stone.mat);
       m.seed=w.plain(lamplit(stone.shade(3)));
       if(scale<.5f)for(float back:{.33f,.72f}){
         V x0=arc(k,-.4f,-deep*back),x1=arc(k+1,-.4f,-deep*back);
         m.quad(x0,x1,arc(k+1,.05f,-deep*back),arc(k,.05f,-deep*back),stone.mat);
         m.quad(x0,x1,x1-w.n*.6f,x0-w.n*.6f,stone.mat);
       }
     }
     m.seed=w.plain(trim);
     w.box(mid-.42f,mid+.42f,spring+r-.35f,spring+r+1.35f,-.1f,.56f,trim.mat);
   }
 }

 void roofscape(float z0,float z1,float x,float y,float deep,Coat c){
   Parts w=wall(x);
   m.seed=w.plain(c);
   w.box(z0,z1,y-.1f,y+1.05f,-.35f,.12f,c.mat);
   w.box(z0-.1f,z1,y+1.05f,y+1.2f,-.5f,.3f,c.mat);
   if(w.fine(z0,z1,y)>.8f)return;
   for(float z=z0+some(1.5f,4);z<z1-3;z+=some(4.5f,9)){
     float r=d(),e=-some(2.2f,.7f*deep);
     if(r<.2f)w.tank(w.at(z,y,e-1),some(1.3f,2.1f),some(2.8f,4.4f),d()<.5f?rust:zinc);
     else if(r<.42f){
       float high=some(2.6f,5.2f);
       m.seed=w.plain(c.shade(-4));
       w.box(z,z+some(3,5.5f),y,y+high,e-4,e,c.mat);
       m.seed=w.plain(zinc);
       w.box(z-.2f,z+some(4,6),y+high,y+high+.22f,e-4.2f,e+.4f,CANYON_STEEL);
     }else if(r<.6f)w.aerials(w.at(z,y,e),some(4,11));
     else if(r<.8f)w.tree(w.at(z,y,e+1),some(3.2f,6));
     else w.duct(z,y,y+some(2,4),some(1,1.8f),zinc);
   }
 }

 void lightwell(float z0,float z1,float x,float y0,float y1,Coat skin){
   Bays b;b.wall=skin.shade(-3);b.use=STAIR;b.storey=0;b.bay=0;b.hue=TUNGSTEN;b.level=5;b.pier=.9f;b.sill=1;b.head=.6f;b.reveal=.4f;b.panes=1;
   mass(z0,z1,x,y0,y1,b);
   Parts w=wall(x);
   for(float y=y0+some(10,30);y<y1-8;y+=some(9,21)){
     float e=some(3,13.5f);
     if(w.fine(z0,z1,y)>.8f)continue;
     if(d()<.42f)walkway(w,z0-.6f,z1+.6f,y,e-1.7f,e,Guard(d.choose(4)),d()<.5f?iron:verdigris,.6f);
     else if(d()<.7f)w.cloths(w.at(z0,y,e),w.at(z1,y+.4f,e));
     else w.cable(w.at(z0,y,e),w.at(z1,y+2,e+1),.9f,.1f,6);
   }
   w.pipes(z0+1.2f,y0,y1,3,.3f,rust);
   w.duct(z1-2,y0+30,y1-20,1.5f,zinc);
 }

 void tenement(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat skins[]={{CANYON_BRICK,RUSSET,13,3},{CANYON_BRICK,SOOT,14,4},{CANYON_BRICK,OCHRE,14,3},{CANYON_STONE,LIME,14,3},
                              {CANYON_STONE,CREAM,14,4},{CANYON_BRICK,JADE,13,3},{CANYON_STONE,SLATE,13,3},{CANYON_BRICK,CREAM,15,4}};
   float before=open;
   for(float z=z0;z<z1-1;){
     float w=some(13,26);
     if(z1-z-w<10)w=z1-z;
     if(z>z0+30&&z<z1-34&&d()<.42f&&!taken(side,z,z+7,1400,1500)){
       lightwell(z,z+7,x+17,y0,y1-12,skins[d.choose(8)]);
       z+=7;before=x+17;continue;
     }
     float line=x+(d()<.3f?some(4,7):some(0,3));
     Coat skin=pick(skins);
     float top=y1-34*d()*d();
     for(float y=y0;y<top-1;){
       float end=y+some(24,58);
       if(top-end<17)end=top;
       float face=std::fmax(x,line+some(-2.4f,3.6f));
       Bays b;b.wall=skin;b.use=HOME;b.storey=U(d.choose(3));b.bay=U(1+d.choose(3));
       b.hue=d()<.62f?TUNGSTEN:d()<.6f?GASLIGHT:DAYLIGHT;b.level=U(2+d.choose(3));
       b.pier=some(.75f,1.35f);b.sill=some(.72f,1.05f);b.head=some(.35f,.7f);b.reveal=some(.35f,.7f);
       b.proud=d()<.4f?some(.12f,.35f):-.02f;b.panes=1+d.choose(2);
       if(d()<.23f)skin=pick(skins);
       Grid g=mass(z,z+w,face,y,end,b,before>face?before:0);
       Parts p=wall(face);
       dress(p,g,b,1);
       if(g.n>=3&&p.fine(z,z+w,.5f*(y+end))<.6f){
         float r=d();
         int i=1+d.choose(std::max(1,g.n-2));
         if(r<.55f){
           int from=d.choose(3),to=g.k-d.choose(3);
           if(to-from>=2)oriel(p,g.mid(i),bay(b.bay)+.3f,1.62f+.7f*d(),g.floor(from),g.floor(to)-.25f,[&]{Bays o=b;o.bay=d()<.6f?U(0):b.bay;return o;}());
         }else if(r<.8f){
           m.seed=p.coat(g,skin.shade(-5));
           p.stairs(g.mid(i),y,std::min(g.k,int((end-y)/g.h)),g.h,3.4f,.25f,2.3f,iron);
         }else if(r<.92f)
           p.blade(g.line(i),y+4,y+4+some(9,19),.5f,some(1.9f,2.8f),U(d.choose(4)));
       }
       p.cornice(z,z+w,end+.05f,some(.7f,1.4f),skin.shade(5));
       if(end<top-1&&d()<.6f){
         p.rail(p.at(z,end,-.3f),p.at(z+w,end,-.3f),Guard(d.choose(3)),iron);
         if(p.fine(z,z+w,end)<.5f)p.planter(z+1,z+w-1,end,-1.1f,-.45f);
       }
       y=end;
     }
     roofscape(z,z+w,line,top,12,skin);
     before=line+1;z+=w;
   }
 }

 void glasshouse(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat ribs[]={{CANYON_COPPER,OCHRE,14,2},{CANYON_COPPER,JADE,14,3},{CANYON_STEEL,SLATE,13,2},{CANYON_STONE,SOOT,13,2}};
   float before=open;
   int blocks=std::max(1,int(roundf((z1-z0)/38)));
   float w=(z1-z0)/blocks;
   for(int q=0;q<blocks;q++){
     float z=z0+q*w,line=x+(q%2?some(5,7.5f):some(0,1.6f));
     Coat rib=pick(ribs);
     for(float y=y0;y<y1-2;){
       bool garden=d()<.3f&&y>1250&&!taken(side,z,z+w,y,y+10.8f);
       float end=garden?y+10.8f:y+some(26,56);
       if(y1-end<14&&!garden)end=y1;
       if(garden){
         Parts p=wall(line+.3f);
         Grid g=loggia(p,z,z+w,y,end,9,3,4,HALLWAY,TUNGSTEN,5);
         m.seed=p.plain(flags);
         p.box(z,z+w,y-.4f,y+.35f,-.6f,.5f,CANYON_CONCRETE);
         p.rail(p.at(z,y+.35f,.3f),p.at(z+w,y+.35f,.3f),GLAZED,brass);
         m.seed=p.plain(rib);
         for(int i=0;i<=g.n;i+=2)p.pipe(p.at(g.line(i),y,-1.2f),p.at(g.line(i),end,-1.2f),.42f,rib.mat,12);
         for(int i=0;i<g.n;i+=2)if(d()<.7f)p.tree(p.at(g.mid(i),y+.3f,-2.2f-2*d()),some(4.2f,7.6f));
         p.planter(z+1,z+w-1,y+.2f,-1.6f,-.7f,.5f);
         p.crowd(z+2,z+w-2,y,-6,-3,9);
         for(int i=0;i<g.n;i++)p.strip(g.mid(i)-1.2f,g.mid(i)+1.2f,end-1.5f,-4,TUNGSTEN);
         y=end;continue;
       }
       float face=line+(d()<.4f?-2.9f:0);
       Bays b;b.wall=rib;b.trim=rib.shade(4);b.use=OFFICE;b.storey=U(1+d.choose(3));b.bay=U(1+d.choose(4));
       b.hue=d()<.5f?DAYLIGHT:d()<.6f?TUNGSTEN:MERCURY;b.level=U(3+d.choose(3));
       b.pier=.26f;b.sill=.2f;b.head=.75f;b.reveal=.22f;b.proud=some(.45f,.95f);b.ledge=.16f;b.panes=1;b.shut=.03f;
       face=std::fmax(face,x);
       Grid g=mass(z,z+w,face,y,end,b,before>face?before:0);
       Parts p=wall(face);
       if(p.fine(z,z+w,.5f*(y+end))<.7f){
         int from=d.choose(std::max(1,g.n-3)),wide=2+d.choose(3),lo=1+d.choose(3),hi=std::min(g.k,lo+3+d.choose(4));
         wide=std::min(wide,g.n-from);
         if(hi-lo>1&&d()<.8f){
           Bays c=b;c.proud=.12f;c.reveal=.16f;c.wall=rib.shade(5);c.shut=0;c.level=6;
           float reach=fminf(some(2.6f,4.6f),face-44.6f),a0=g.line(from),a1=g.line(from+wide);
           Parts box=wall(face-reach);
           box.facade(a0-.3f,a1+.3f,g.floor(lo),g.floor(hi),c);
           Parts cheek=gable(a0-.3f);
           m.seed=cheek.rooms(cheek.grid(face-reach,face,g.floor(lo),g.floor(hi),b.storey,0),OFFICE,b.hue,6);
           cheek.plate(cheek.at(face-.5f*reach,.5f*(g.floor(lo)+g.floor(hi)),-.02f),cheek.u*(.5f*reach),Y*(.5f*(g.floor(hi)-g.floor(lo))),cheek.n,CANYON_ROOM);
           for(float y2:{g.floor(lo),g.floor(hi)}){
             m.seed=p.plain(rib.shade(4));
             p.box(a0-.5f,a1+.5f,y2-.3f,y2+.3f,-.1f,reach+.3f,rib.mat);
           }
         }
         if(d()<.5f)p.mains(z+1,z+w-1,end-1.6f,.7f,.32f,zinc);
       }
       p.cornice(z,z+w,end+.1f,.8f,rib.shade(3));
       y=end;
     }
     roofscape(z,z+w,line,y1,13,rib);
     before=line+1;
   }
 }

 void fan(Parts& w,float a,float y,float r,float e,Coat c){
   V hub=w.at(a,y,e),in=-w.n;
   m.seed=w.plain(c);
   w.ring(hub+in*1.3f,w.n,r*1.13f,3.1f,c.mat,40);
   m.seed=w.plain(iron);
   m.tube(hub+in*.5f,hub+w.n*.32f,r*.98f,r*1.02f,INK,36);
   for(int i=0;i<18;i++){
     float t=i*PI/9;
     V p=Y*cosf(t)+w.u*sinf(t),q=Y*sinf(t)*-1.f+w.u*cosf(t);
     m.seed=w.plain(i%5?zinc:rust);
     m.quad(hub+w.n*.4f+p*(.28f*r)+q*(.05f*r),hub+w.n*.4f+p*(.95f*r)+q*(.17f*r),hub+w.n*1.05f+p*(.93f*r)-q*(.1f*r),hub+w.n*1.05f+p*(.28f*r)-q*(.06f*r),CANYON_STEEL);
   }
   m.seed=w.plain(c.shade(4));
   m.tube(hub+w.n*.2f,hub+w.n*1.7f,.3f*r,.2f*r,c.mat,20);
   m.seed=w.plain(iron);
   for(float s:{.42f,.68f,.93f}){
     int seg=24;
     for(int k=0;k<seg;k++){
       auto p=[&](int j){float t=2*PI*j/seg;return hub+w.n*1.9f+(Y*cosf(t)+w.u*sinf(t))*(s*r);};
       w.bar(p(k),p(k+1),.09f,CANYON_STEEL);
     }
   }
   for(int k=0;k<8;k++){
     float t=(k+.5f)*PI/4;V p=Y*cosf(t)+w.u*sinf(t);
     w.bar(hub+w.n*1.95f+p*(.22f*r),hub+w.n*1.9f+p*(1.1f*r),.2f,CANYON_STEEL);
   }
 }

 void works(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat sheets[]={{CANYON_STEEL,SLATE,13,4},{CANYON_STEEL,RUSSET,11,5},{CANYON_STEEL,OCHRE,11,5},{CANYON_CONCRETE,LIME,12,4},{CANYON_BRICK,SOOT,13,4}};
   Coat frame=d()<.5f?iron:Coat{CANYON_STEEL,JADE,10,4};
   int bays=std::max(2,int(roundf((z1-z0)/15)));
   float w=(z1-z0)/bays,back=x+7;
   Parts f=wall(x);
   for(int i=0;i<=bays;i++){
     float z=z0+i*w,l=i?z-.7f:z0,r=i<bays?z+.7f:z1;
     m.seed=f.plain(frame.shade(d.choose(5)-2));
     f.box(l,r,y0,y1,-1.5f,0,frame.mat);
     f.box(l-.35f,r+.35f,y0,y1,-.3f,-.05f,frame.mat);
     f.box(l-.35f,r+.35f,y0,y1,-1.5f,-1.2f,frame.mat);
     Parts e=gable(z-.7f);
     m.seed=e.plain(frame);
     if(i&&f.fine(z,z,.5f*(y0+y1))<.9f)for(float y=y0+6;y<y1-6;y+=some(9,14))
       e.bar(e.at(x+1.4f,y,0),e.at(back+3,y+some(-4,4),0),.3f,frame.mat);
   }
   for(int i=0;i<bays;i++){
     float a=z0+i*w,b=a+w,line=back+(d()<.35f?4.5f:0)+1.5f*d();
     for(float y=y0;y<y1-2;){
       float end=y+some(19,34);
       if(y1-end<12)end=y1;
       Coat sheet=pick(sheets);
       float r=d();
       if(taken(side,a,b,y,end))r=.47f+.5f*r;
       Parts in=wall(line),out=wall(x);
       float seen=in.fine(a,b,.5f*(y+end));
       if(r<.23f&&end-y>20&&y>1230){
         m.seed=in.plain(sheet);
         in.box(a,b,y,end,-.2f,0,sheet.mat);
         fan(in,.5f*(a+b),.5f*(y+end),std::fmin(.42f*w,.41f*(end-y)),1.2f,d()<.5f?zinc:Coat{CANYON_STEEL,OCHRE,14,4});
       }else if(r<.46f&&seen<.8f){
         Grid g=loggia(in,a,b,y,std::fmin(end,y+18),8,6,5,WORKSHOP,d()<.5f?MERCURY:TUNGSTEN,6);
         for(int j=0;j<g.k;j++){
           if(j){m.seed=in.street(g,TUNGSTEN,5);in.box(a,b,g.floor(j)-.35f,g.floor(j),-8,.3f,CANYON_PAVING);}
           in.rail(in.at(a,g.floor(j),.2f),in.at(b,g.floor(j),.2f),BARS,iron);
           in.crates(a+1,b-1,g.floor(j),-6,-1.2f,6);
           in.crowd(a+2,b-2,g.floor(j),-4,-1,8);
           for(int k=0;k<g.n;k++)in.lantern(in.at(g.mid(k),g.floor(j)+.84f*g.h,-3.2f),TUNGSTEN,.7f);
         }
         if(end-y>18.5f){m.seed=in.plain(sheet);in.box(a,b,y+18,end,-.3f,.1f,sheet.mat);}
       }else{
         Bays q;q.wall=sheet;q.use=r<.75f?WORKSHOP:PLANT;q.storey=U(4+d.choose(3));q.bay=U(4+d.choose(3));
         q.hue=d()<.4f?MERCURY:TUNGSTEN;q.level=U(2+d.choose(3));q.pier=some(1.2f,2.6f);q.sill=some(1.2f,2.6f);q.head=.8f;
         q.reveal=.4f;q.proud=-.02f;q.panes=3;q.rails=2;q.shut=.3f;
         Grid g=mass(a,b,line,y,end,q);
         if(seen<.75f){
           if(d()<.6f)in.duct(some(a+2,b-2),y,end-1,some(1.2f,2.6f),zinc);
           if(d()<.6f)in.pipes(some(a+1.5f,b-4),y,end,2+d.choose(4),some(.25f,.6f),rust);
           if(d()<.4f)in.stairs(some(a+4,b-4),y,std::min(g.k,int((end-y)/g.h)),g.h,3.6f,.4f,2.6f,iron);
         }
       }
       m.seed=out.plain(frame.shade(2));
       out.box(a,b,end-1.15f,end,-1.1f,-.15f,frame.mat);
       out.box(a,b,end-.12f,end+.04f,-1.4f,.12f,frame.mat);
       if(seen<.9f){
         if(d()<.75f)walkway(out,a,b,end+.05f,-(line-x),d()<.6f?1.1f:-.2f,BARS,frame,.5f);
         float mid=.5f*(a+b);
         if(d()<.55f&&end-y>14){
           m.seed=out.plain(frame);
           out.bar(out.at(a,y,-.8f),out.at(b,end-1,-.8f),.34f,frame.mat);
           out.bar(out.at(b,y,-.9f),out.at(a,end-1,-.9f),.34f,frame.mat);
           out.box(mid-.7f,mid+.7f,.5f*(y+end)-1.1f,.5f*(y+end)+.6f,-1.1f,-.5f,frame.mat);
         }
         if(d()<.22f)out.hoist(mid,end+3.4f,-1,3.9f,some(5,14));
       }
       y=end;
     }
   }
   for(int k=0;k<4;k++){
     float y=mix(1330.f,1560.f,(k+.6f*d())/4),r=k==1?some(1.4f,2.1f):some(.35f,.9f);
     if(y<y1-4)f.mains(z0,z1,y,-.2f+r,r,k==1?Coat{CANYON_STEEL,CREAM,13,5}:d()<.5f?zinc:rust);
     if(y<y1-4&&k==1)f.mains(z0,z1,y+2*r+.5f,.5f,.3f,rust);
   }
   if(open>back)gableEnd(z0,x,open,y0,y1,pick(sheets),WORKSHOP);
   slab(z0,z1,x-.2f,x+20,y1,true,flags);
   roofscape(z0,z1,x+.4f,y1,14,{CANYON_STEEL,SLATE,12,3});
   for(int k=0;k<2;k++){
     Parts top=wall(x+some(6,9));
     float z=some(z0+6,z1-6),r=some(1.3f,2.2f);
     m.seed=top.plain(rust);
     m.drum(top.at(z,y1),some(22,38),r,r*.82f,CANYON_STEEL,20);
     for(int j=1;j<5;j++)top.ring(top.at(z,y1+j*6.f),Y,r*1.06f,.35f,CANYON_STEEL,20);
   }
 }

 void gableEnd(float z,float x,float open,float y0,float y1,Coat skin,U use){
   Parts e=gable(z);
   for(float y=y0;y<y1-1;){
     float end=y+some(27,52);
     if(y1-end<15)end=y1;
     Bays b;b.wall=skin.shade(d.choose(7)-3);b.use=use;b.storey=U(d.choose(4)+(use==WORKSHOP?3:0));b.bay=U(1+d.choose(4));
     b.hue=U(d.choose(4));b.level=U(2+d.choose(4));b.pier=some(.7f,1.5f);b.reveal=some(.4f,.8f);b.proud=d()<.5f?some(.1f,.5f):-.02f;
     Grid g=e.facade(x,open,y,end,b);
     dress(e,g,b,1);
     float a=.5f*(x+open);
     if(e.fine(x,open,.5f*(y+end))<.6f){
       if(d()<.4f)e.stairs(some(x+5,open-6),y,std::min(g.k,int((end-y)/g.h)),g.h,3.6f,.25f,2.4f,iron);
       if(d()<.45f)e.blade(x+.6f,y+5,y+some(13,24),.4f,some(2,3.2f),U(d.choose(4)));
       if(d()<.35f)e.board(a-some(3,6),a+some(3,6),y+8,y+some(11,15),.35f,U(d.choose(4)));
       if(d()<.5f)e.duct(some(x+2,open-3),y,end,some(.9f,1.8f),zinc);
     }
     e.cornice(x,open,end+.05f,some(.8f,1.5f),skin.shade(4));
     y=end;
   }
 }

 void depot(float z0,float z1,float x,float y0,float y1,float open){
   Coat cement{CANYON_CONCRETE,LIME,14,4},paint{CANYON_STEEL,OCHRE,14,4};
   float y=y0;
   while(y<y1-3){
     bool shut=d()<.3f||y<1240;
     float h=shut?some(18,30):12.6f,end=std::fmin(y1,y+h);
     if(y1-end<8)end=y1;
     float face=x+(d()<.5f?0:some(1,3));
     Parts w=wall(face);
     if(shut||end-y<11){
       Bays b;b.wall=cement;b.use=STORE;b.storey=5;b.bay=6;b.hue=DAYLIGHT;b.level=3;b.pier=1.6f;b.sill=1.5f;b.head=1;b.reveal=.7f;b.shut=.45f;b.panes=3;
       Grid g=mass(z0,z1,face+3,y,end,b,open>face?open:0);
       Parts p=wall(face+3);
       dress(p,g,b,.6f);
     }else{
       Grid g=loggia(w,z0,z1,y,end-1.1f,15,7,7,STORE,d()<.6f?DAYLIGHT:MERCURY,6);
       for(int i=0;i<=g.n;i++){
         float a=g.line(i);
         m.seed=w.plain(cement);
         w.box(a-.75f,a+.75f,y,end-1,-3.2f,-1.7f,CANYON_CONCRETE);
         for(int k=0;k<3;k++)w.box(a-1.1f-.6f*k,a+1.1f+.6f*k,end-3.1f+.7f*k,end-2.4f+.7f*k,-3.5f-.5f*k,-1.4f+.4f*k,CANYON_CONCRETE);
         m.seed=w.plain(paint);
         w.box(a-.8f,a+.8f,y+.2f,y+1.5f,-3.25f,-1.65f,CANYON_STEEL);
         if(i==g.n)break;
         float c=g.mid(i),r=d();
         m.seed=w.plain({CANYON_SHUTTER,U(d.choose(8)),U(9+d.choose(14)),3});
         if(r<.62f){
           w.box(c-3.2f,c+3.2f,y,y+6.2f,-15,-14.7f,CANYON_SHUTTER);
           m.seed=w.plain(paint);
           for(int s:{-1,1})w.box(c+3.4f*s-.2f,c+3.4f*s+.2f,y,y+6.7f,-15,-14.4f,CANYON_STEEL);
           w.box(c-3.6f,c+3.6f,y+6.3f,y+6.9f,-15,-14.3f,CANYON_STEEL);
         }
         w.strip(c-2.6f,c+2.6f,end-2.4f,-5.5f,DAYLIGHT);
         w.strip(c-2.6f,c+2.6f,end-2.4f,-10.5f,DAYLIGHT);
         if(d()<.45f&&w.fine(c,y)<.8f){
           V f=unit(-away()*(d()<.75f?1.f:.3f)+Z*(d()<.5f?-.5f:.2f));
           localfleet::place(m,{w.at(c+some(-1,1),y+1.05f,-7.4f),cross(Y,f),Y,f},some(.8f,.95f));
         }
         w.crates(c-4,c+4,y,-13,-9.5f,7);
         if(d()<.7f)w.crates(c-4,c+4,y,-4.4f,-1.2f,3);
       }
       w.crowd(z0+3,z1-3,y,-8,-1.2f,10);
       m.seed=w.plain(cement.shade(3));
       w.box(z0,z1,y-1.15f,y+.3f,-.5f,0,CANYON_CONCRETE);
       m.seed=w.plain(paint);
       w.box(z0,z1,y-.5f,y-.05f,0,.08f,CANYON_STEEL);
       w.rail(w.at(z0,y+.3f,-.25f),w.at(z1,y+.3f,-.25f),BARS,paint,.9f);
       if(open>face){
         Parts e=gable(z0);
         m.seed=e.plain(cement);
         e.box(face,open,y-1,y+4,-.4f,0,CANYON_CONCRETE);
         e.box(face,face+2.2f,y,end,-.4f,0,CANYON_CONCRETE);
         for(float a=face+9;a<open;a+=9)e.box(a,a+1.6f,y,end,-.4f,0,CANYON_CONCRETE);
         e.rail(e.at(face,y+4,-.2f),e.at(open,y+4,-.2f),PANEL,paint,.8f);
       }
       if(d()<.5f)w.hoist(some(z0+8,z1-8),end-2.6f,-2.5f,2.6f,some(8,20));
     }
     if(d()<.4f)w.board(some(z0+4,z1-30),some(z0+4,z1-30)+18,end-1,end+1.3f,.4f,U(d.choose(4)));
     y=end;
   }
   Parts w=wall(x);
   for(int k=0;k<3;k++)w.pipes(mix(z0,z1,(k+.2f+.6f*d())/3),y0,y1,2+d.choose(3),some(.2f,.5f),rust);
   slab(z0,z1,x,x+18,y1,true,flags);
   roofscape(z0,z1,x+1,y1,14,cement);
 }

 void jamb(float z,float a0,float a1,float y0,float y1,Bays b){
   Parts g=gable(z-.75f);
   float mid=.5f*(a0+a1),sill=y0+6.4f;
   Coat pale=b.wall.shade(3);
   b.level=3;b.reveal=.62f;b.proud=.12f;b.ledge=.35f;
   g.facade(a0,a1,sill,y1,b);
   m.seed=g.coat(g.grid(a0,a1,y0,sill,b.storey,b.bay),b.wall);
   g.box(a0,mid-1.7f,y0,sill,-.8f,.1f,b.wall.mat);g.box(mid+1.7f,a1,y0,sill,-.8f,.1f,b.wall.mat);
   g.box(mid-1.7f,mid+1.7f,y0+4.7f,sill,-.8f,.1f,b.wall.mat);
   Grid door=g.grid(mid-1.7f,mid+1.7f,y0,y0+4.7f,2,1);
   m.seed=g.rooms(door,d.choose(2)?STORE:SHOP,GASLIGHT,6);
   g.plate(g.at(mid,y0+2.35f,-.6f),g.u*1.7f,Y*2.35f,g.n,CANYON_ROOM);
   m.seed=g.plain(pale);
   g.box(a0-.1f,a1,sill-.5f,sill,.1f,.55f,pale.mat);
   g.box(a0-.1f,a1,y1-.4f,y1,.1f,.5f,pale.mat);
   for(float a:{mid-2.05f,mid+2.05f}){g.box(a-.3f,a+.3f,y0,y0+4.9f,.1f,.42f,pale.mat);g.sconce(a,y0+5.2f,TUNGSTEN,.7f);}
   g.board(mid-1.6f,mid+1.6f,y0+5.1f,y0+5.75f,.3f,GASLIGHT);
 }

 void hall(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat stones[]={{CANYON_STONE,LIME,17,3},{CANYON_STONE,OCHRE,14,3},{CANYON_STONE,SLATE,16,3}};
   Coat stone=pick(stones),trim=d()<.5f?verdigris:brass;
   Parts w=wall(x);
   float floor=1441+9*d();
   for(int k=0;k<40&&!w.clear(z0,z1,floor-1,floor+1.4f);k++)floor=1438+16*d();
   float pitch=(z1-z0)/std::max(2.f,roundf((z1-z0)/19)),pier=4.4f;
   Bays base;base.wall=stone.shade(-3);base.use=HALLWAY;base.storey=5;base.bay=3;base.hue=TUNGSTEN;base.level=3;
   base.pier=1.9f;base.sill=1.7f;base.head=1.1f;base.reveal=1.1f;base.proud=.3f;base.shut=.08f;base.panes=1;base.rails=2;
   float face=x+2.2f;
   for(float y=y0;y<floor-3;){
     float end=y+some(38,70);
     if(floor-end<30)end=floor-2;
     Bays b=base;b.storey=U(3+d.choose(3));b.bay=U(2+d.choose(3));b.wall=stone.shade(d.choose(7)-5);
     bool giant=end-y>34&&y>1230;
     float set=giant?5.f:0;
     Grid g=mass(z0,z1,face+set,y,end,b,open>face+set?open:0);
     Parts p=wall(face),r=wall(face+set);
     dress(r,g,b,.45f);
     if(giant){
       arches(p,z0,z1,y,end-3.2f-.5f*(pitch-4.2f),end-.4f,pitch,4.2f,set,stone.shade(d.choose(5)-2),trim);
       if(open>face){Parts e=gable(z0);m.seed=e.plain(stone);e.box(face,face+set+.1f,y,end,-.3f,0,stone.mat);}
       m.seed=p.plain(stone.shade(4));
       p.box(z0,z1,y-.3f,y+1.1f,-set,.3f,stone.mat);
     }
     p.cornice(z0,z1,end,1.9f,stone.shade(3));
     if(!giant)for(float a=z0;a<z1+1;a+=pitch){
       m.seed=p.plain(stone.shade(1));
       p.box(a-1.5f,a+1.5f,y,end-6,0,2.2f,stone.mat);
       p.box(a-1.2f,a+1.2f,end-6,end-2,0,1.4f,stone.mat);
       p.bar(p.at(a,end-6.6f,2.1f),p.at(a,end-3.2f,1.1f),2.9f,.5f,stone.mat);
     }
     y=end;
   }
   float spring=floor+some(23,29),deep=11,rise=spring+.5f*(pitch-pier),crown=rise+3.6f;
   arches(w,z0,z1,floor,spring,crown,pitch,pier,deep,stone,trim);
   Grid g=loggia(w,z0,z1,floor,crown-1,deep+3,7,5,HALLWAY,TUNGSTEN,6);
   Parts back=wall(x+deep+2.6f);
   Bays tall;tall.wall=lamplit(stone.shade(3));tall.trim=trim;tall.use=HALLWAY;tall.storey=7;tall.bay=4;tall.hue=TUNGSTEN;tall.level=6;
   tall.pier=1.5f;tall.sill=1;tall.head=1.4f;tall.reveal=.7f;tall.panes=2;tall.rails=3;tall.shut=0;
   back.facade(z0,z1,floor+5.4f,crown-1.2f,tall);
   Bays inner=tall;inner.storey=6;inner.bay=3;inner.use=d.choose(2)?STORE:HALLWAY;inner.rails=1;
   for(float a=z0+pitch;a<z1+1;a+=pitch)jamb(a-.5f*pier,x+1.6f,x+deep,floor,spring-1.1f,inner);
   U dye=U(d.choose(8));
   for(float a=z0+.5f*pitch;a<z1;a+=pitch)for(int s:{-1,1})if(d()<.7f){
     float c=a+s*.29f*pitch,top=spring+some(1,3),low=top-some(7,12),e=-some(2.2f,4.4f);
     m.seed=w.plain(trim);w.bar(w.at(c,top,e-1.3f),w.at(c,top,e+1.3f),.12f,trim.mat);
     w.bar(w.at(c,top,e),w.at(c,top+3,e),.05f,trim.mat);
     m.seed=w.plain({CANYON_FABRIC,dye,U(d.choose(6)),1});
     V foot=w.at(c+some(-.3f,.3f),low,e);
     m.quad(w.at(c,top,e+1.1f),w.at(c,top,e-1.1f),foot-w.n*1.f,foot+w.n*1.f,CANYON_FABRIC);
     m.tri(foot+w.n*1.f,foot-w.n*1.f,foot-Y*1.6f,CANYON_FABRIC);
   }
   shops(back,z0,z1,floor,stone.shade(2),.6f);
   Parts gallery=wall(x+deep-1.1f);
   walkway(gallery,z0,z1,floor+13.5f,-3.7f,0,BARS,trim,.8f);
   for(float a=z0+.5f*pitch;a<z1;a+=pitch){
     float low=floor+some(15.5f,18.5f);
     V c=w.at(a,low,-.52f*deep);
     w.cable(c+Y*(rise-low),c+Y*1.4f,0,.05f,1);
     m.seed=w.plain(trim);
     w.ring(c+Y*1.25f,Y,1.75f,.16f,trim.mat,16);w.ring(c+Y*.4f,Y,.5f,1.3f,trim.mat,10);
     for(int k=0;k<8;k++){
       float t=k*PI/4;V q=c+(w.u*cosf(t)+w.n*sinf(t))*1.7f;
       m.seed=pack(Lattice{0,0,0,U(d.choose(32)),2,TUNGSTEN,7});
       w.slab(q+Y*.92f,w.u*.14f,Y*.24f,w.n*.14f,CANYON_LAMP);
       w.bar(c+Y*1.3f,q+Y*1.2f,.05f,trim.mat);
     }
   }
   m.seed=w.plain(stone.shade(4));
   w.box(z0,z1,floor-1.5f,floor-.02f,-2,2.4f,stone.mat);
   walkway(w,z0,z1,floor,-.4f,x-45.4f,PANEL,trim,1.3f);
   w.cornice(z0,z1,crown+1.8f,2.4f,stone.shade(4));
   for(float a=z0;a<z1+1;a+=pitch){
     m.seed=w.plain(stone.shade(5));
     w.box(a-1.1f,a+1.1f,crown+1.8f,crown+6.2f,-1.8f,.5f,stone.mat);
     m.drum(w.at(a,crown+6.2f,-.6f),3.4f,1.05f,.12f,trim.mat,8);
   }
   float attic=crown+1.8f,upper=x+4;
   if(y1-attic>44){
     Parts p=wall(x+2.4f),r=wall(x+6.4f);
     float end=attic+27;
     Bays b=base;b.use=HALLWAY;b.storey=6;b.bay=3;b.wall=lamplit(stone.shade(2));b.pier=1.4f;b.level=5;b.shut=0;
     r.facade(z0,z1,attic,end,b);
     arches(p,z0,z1,attic,end-3.4f-.25f*(pitch-4),end-.6f,.5f*pitch,2,3.9f,stone.shade(2),trim);
     if(open>x+2.4f){Parts e=gable(z0);m.seed=e.plain(stone);e.box(x+2.4f,open,attic,end,-.3f,0,stone.mat);}
     p.cornice(z0,z1,end,1.7f,stone.shade(4));
     slab(z0,z1,x+2,x+20,end,true,flags);
     Parts t=wall(x+.2f);
     t.rail(t.at(z0,attic,-.4f),t.at(z1,attic,-.4f),PANEL,stone.shade(4),1.2f);
     t.crowd(z0+2,z1-2,attic,-1.9f,-.8f,9);
     attic=end;upper=x+5.5f;
     for(float a=z0+pitch;a<z1-1;a+=pitch){
       m.seed=p.plain(stone.shade(1));
       p.box(a-1.3f,a+1.3f,attic,y1-7,-4,.2f,stone.mat);
       p.box(a-1,a+1,y1-7,y1-2.5f,-4,-1.2f,stone.mat);
       p.bar(p.at(a,y1-7.4f,.1f),p.at(a,y1-3.6f,-1.4f),2.5f,.5f,stone.mat);
     }
   }
   if(y1-attic>9){
     Bays b=base;b.use=OFFICE;b.storey=4;b.bay=2;b.wall=stone.shade(2);b.pier=1.1f;b.level=4;
     Grid q=mass(z0,z1,upper,attic,y1,b,open>upper?open:0);
     Parts p=wall(upper);
     dress(p,q,b,.6f);
     p.cornice(z0,z1,y1,1.6f,stone.shade(3));
     Parts t=wall(x+.2f);
     t.rail(t.at(z0,attic,-.4f),t.at(z1,attic,-.4f),PANEL,stone.shade(4),1.2f);
     for(float a=z0+.5f*pitch;a<z1;a+=pitch)t.tree(t.at(a,attic,-2),some(3,5));
   }
   roofscape(z0,z1,upper,y1,14,stone);
   (void)g;
 }

 void guild(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat skins[]={{CANYON_BRICK,RUSSET,14,3},{CANYON_BRICK,OCHRE,13,3},{CANYON_BRICK,CREAM,13,4},{CANYON_STONE,SOOT,16,3}};
   Coat skin=pick(skins),timber{CANYON_WOOD,U(d.choose(4)),14,2};
   int units=std::max(2,int(roundf((z1-z0)/16)));
   float w=(z1-z0)/units,before=open;
   for(int i=0;i<units;i++){
     float a=z0+i*w,b=a+w,line=x+(i%3==1?2.6f:i%3==2?.9f:0);
     Coat own=d()<.6f?skin.shade(d.choose(7)-3):pick(skins);
     for(float y=y0;y<y1-2;){
       bool openRoom=y>1280&&d()<.62f&&!taken(side,a,b,y,y+9);
       float end=y+(openRoom?9.f:some(17,36));
       if(y1-end<8)end=y1;
       Parts p=wall(line);
       if(openRoom){
         Grid g=loggia(p,a+.9f,b-.9f,y+.02f,end-.8f,7.5f,6,5,WORKSHOP,d()<.65f?TUNGSTEN:DAYLIGHT,7);
         m.seed=p.plain(own);
         p.box(a,a+1,y,end,-1,0,own.mat);p.box(b-1,b,y,end,-1,0,own.mat);
         p.box(a,b,end-1.3f,end,-.8f,.05f,own.mat);
         m.seed=p.plain(timber);
         float c=.5f*(a+b);
         p.box(a+1,b-1,end-1.8f,end-1.3f,-.6f,.12f,CANYON_WOOD);
         p.box(c-.18f,c+.18f,y,end-1.5f,-.5f,-.1f,CANYON_WOOD);
         m.seed=p.plain({CANYON_SHUTTER,U(d.choose(8)),14,3});
         float drop=some(.5f,3);
         p.box(a+1,b-1,end-1.8f-drop,end-1.6f,-.75f,-.62f,CANYON_SHUTTER);
         for(int k=0;k<g.n;k++)if(d()<.85f){
           V lamp=p.at(g.mid(k),y+4.9f,-2.6f);
           p.cable(lamp+Y*(end-y-5.6f),lamp,0,.04f,1);
           p.lantern(lamp,TUNGSTEN,.8f);
         }
         for(float z=a+1.6f;z<b-3;z+=some(2.6f,4.2f)){
           m.seed=p.plain(timber.shade(d.choose(9)-4));
           float l=some(1.6f,2.6f),e=-some(1.6f,5);
           p.box(z,z+l,y+.82f,y+.95f,e-.8f,e,CANYON_WOOD);
           p.box(z+.1f,z+.25f,y,y+.82f,e-.7f,e-.1f,CANYON_WOOD);p.box(z+l-.25f,z+l-.1f,y,y+.82f,e-.7f,e-.1f,CANYON_WOOD);
           p.crates(z,z+l,y+.95f,e-.8f,e-.1f,1);
           if(d()<.55f)p.figure(p.at(z+.5f*l,y+.02f,e+.5f));
         }
         p.crates(a+1.2f,b-1.2f,y,-7.2f,-5.6f,5);
         m.seed=p.plain(flags);
         p.box(a,b,y-.25f,y+.05f,-.4f,1.25f,CANYON_CONCRETE);
         p.rail(p.at(a,y+.05f,1.15f),p.at(b,y+.05f,1.15f),BARS,iron);
         p.rail(p.at(a,y+.05f,0),p.at(a,y+.05f,1.15f),BARS,iron);
         if(d()<.6f)p.board(c-some(2,4),c+some(2,4),end-1.15f,end-.15f,.3f,U(d.choose(4)));
         if(d()<.4f)p.blade(a+.3f,y+1.5f,y+6.5f,.35f,1.7f,U(d.choose(4)));
         if(d()<.3f)p.hoist(c+3,end+1.4f,.1f,3.1f,some(3,6));
         if(before>line+.2f){Parts e=gable(a);m.seed=e.plain(own);e.box(line,before,y,end,-.3f,0,own.mat);}
       }else{
         Bays q;q.wall=own;q.use=d()<.5f?HOME:WORKSHOP;q.storey=U(1+d.choose(4));q.bay=U(2+d.choose(3));q.hue=d()<.7f?TUNGSTEN:GASLIGHT;
         q.level=U(3+d.choose(3));q.pier=some(.8f,1.5f);q.sill=.9f;q.head=.6f;q.reveal=.6f;q.panes=2;q.rails=2;q.proud=d()<.5f?.2f:-.02f;
         Grid g=mass(a,b,line,y,end,q,before>line?before:0);
         dress(p,g,q,.9f);
         if(d()<.35f&&g.n>1&&g.k>2)oriel(p,g.mid(d.choose(g.n)),3.3f,1.62f,g.floor(1),g.floor(g.k)-.3f,q);
       }
       p.cornice(a,b,end+.1f,.9f,own.shade(4));
       y=end;
     }
     roofscape(a,b,line,y1,12,own);
     before=line+1;
   }
 }

 void baths(float z0,float z1,float x,float y0,float y1,float open){
   Coat tile{CANYON_BRICK,U(d()<.5f?JADE:CREAM),17,1},trim=brass;
   const float q=.70710678f;
   int drums=std::max(2,int(roundf((z1-z0)/23)));
   float w=(z1-z0)/drums,e=5.8f,front=w-2*e-3.4f,face=x+e;
   float before=open;
   for(int i=0;i<drums;i++){
     float a=z0+i*w,l=a+1.7f+e,r=l+front;
     for(float y=y0;y<y1-2;){
       float end=y+some(31,52);
       if(y1-end<17)end=y1;
       Bays b;b.wall=tile.shade(d.choose(7)-3);b.trim=trim;b.use=HOME;b.storey=U(1+d.choose(2));b.bay=U(1+d.choose(2));
       b.hue=d()<.6f?GASLIGHT:TUNGSTEN;b.level=U(3+d.choose(3));b.pier=.62f;b.sill=.85f;b.head=.5f;b.reveal=.34f;b.proud=.1f;b.ledge=.28f;b.shut=.04f;
       Parts p=wall(face);
       Bays plain=b;plain.level=2;
       mass(a,a+w,face,y,end,plain,before>face?before:0);
       V t=p.u,f=p.n;
       Grid g=p.with(p.at(l,0,e),t,f).facade(0,front,y,end-1.2f,b);
       Parts lf=p.with(p.at(l-e,0,0),(t+f)*q,(f-t)*q),rt=p.with(p.at(r,0,e),(t-f)*q,(f+t)*q),mid=p.with(p.at(l,0,e),t,f);
       Grid gl=lf.facade(0,e/q,y,end-1.2f,b);
       rt.facade(0,e/q,y,end-1.2f,b);
       dress(mid,g,b,.7f);dress(lf,gl,b,.7f);
       for(float h:{end-1.2f,end-.35f}){
         float grow=h<end-1?.45f:.9f;
         m.seed=p.plain(trim);
         V s[]={p.at(l-e-grow,h,0),p.at(l-.4f*grow,h,e+grow),p.at(r+.4f*grow,h,e+grow),p.at(r+e+grow,h,0)};
         for(int k=0;k<3;k++){m.quad(s[k],s[k+1],s[k+1]+Y*.55f,s[k]+Y*.55f,trim.mat);m.quad(s[k]+Y*.55f,s[k+1]+Y*.55f,s[k+1]+Y*.8f-f*(grow+.4f),s[k]+Y*.8f-f*(grow+.4f),trim.mat);}
         m.quad(s[0]+Y*.7f,s[1]+Y*.7f,s[2]+Y*.7f,s[3]+Y*.7f,trim.mat);
       }
       m.seed=p.plain({CANYON_CONCRETE,LIME,13,4});
       m.quad(p.at(l-e,end-.2f,0),p.at(l,end-.2f,e),p.at(r,end-.2f,e),p.at(r+e,end-.2f,0),CANYON_CONCRETE);
       m.quad(p.at(l-e,y,0),p.at(l,y,e),p.at(r,y,e),p.at(r+e,y,0),CANYON_CONCRETE);
       if(d()<.5f)mid.awning(.5f*front,end-1.4f,front*.8f,2.2f,U(d.choose(8)));
       if(i%2==0&&y>1250)p.blade(a+.7f,y+5,end-6,.3f,3.3f,d()<.5f?GASLIGHT:MERCURY);
       if(p.fine(a,a+w,y)<.7f)p.pipes(a+.35f,y,end,2,.16f,brass);
       y=end;
     }
     Parts p=wall(face+1);
     m.seed=p.plain(verdigris);
     m.drum(p.at(.5f*(l+r),y1-.2f,0),2.2f,5.6f,5.6f,tile.mat,20);
     for(int k=0;k<5;k++){
       float t0=k*PI/10,t1=(k+1)*PI/10;
       m.drum(p.at(.5f*(l+r),y1+2+5.4f*sinf(t0),0),5.4f*(sinf(t1)-sinf(t0)),5.8f*cosf(t0),5.8f*cosf(t1)+.02f,CANYON_COPPER,20);
     }
     p.aerials(p.at(.5f*(l+r),y1+7.3f),4);
     before=face+1;
   }
   roofscape(z0,z1,x+e+.5f,y1,12,tile);
 }

 void gardens(float z0,float z1,float x,float y0,float y1,float open){
   Coat plaster{CANYON_STONE,U(d()<.5f?CREAM:CHALK),14,4},trim{CANYON_WOOD,OCHRE,14,2};
   float line=x+some(0,1.5f),before=open;
   int run=0;
   for(float y=y0;y<y1-3;run++){
     int floors=y<1300?4:2+d.choose(2);
     float h=storey(1),end=std::fmin(y1,y+floors*h+.02f);
     if(y1-end<7)end=y1;
     float deep=some(3.1f,4.9f),face=line+deep;
     Parts w=wall(face);
     Bays b;b.wall=plaster.shade(d.choose(5)-2);b.trim=trim;b.use=run%3==1?SHOP:HOME;b.storey=1;b.bay=U(1+d.choose(3));
     b.hue=d()<.7f?TUNGSTEN:GASLIGHT;b.level=U(4+d.choose(2));b.pier=.8f;b.sill=.5f;b.head=.5f;b.reveal=.5f;b.proud=.1f;b.shut=.1f;
     Grid g=mass(z0,z1,face,y,end,b,before>face?before:0);
     dress(w,g,b,.8f);
     m.seed=w.plain(plaster.shade(3));
     w.box(z0,z1,y-1.2f,y+.02f,0,deep,plaster.mat);
     Grid path=w.grid(z0,z1,y,end,1,b.bay);
     m.seed=w.street(path,TUNGSTEN,5);
     w.plate(w.at(.5f*(z0+z1),y+.03f,.5f*deep),w.u*(.5f*(z1-z0)),w.n*(.5f*deep),Y,CANYON_PAVING);
     w.planter(z0+.2f,z1-.2f,y,deep-.95f,deep-.05f,.62f);
     float scale=w.fine(z0,z1,y);
     if(scale<.8f){
       for(float a=z0+some(1,4);a<z1-1;a+=some(5,11)){
         float r=d();
         if(r<.5f)w.tree(w.at(a,y+.4f,deep-.6f),some(3.4f,6.2f));
         else if(r<.75f&&a+5<z1){
           m.seed=w.plain(trim);
           for(float s:{0.f,2.4f,4.8f})w.box(a+s-.07f,a+s+.07f,y,y+2.9f,deep-1.2f,deep-1.05f,CANYON_WOOD);
           for(float t=0;t<5;t+=.8f)w.box(a+t-.05f,a+t+.05f,y+2.9f,y+3.02f,0,deep-.7f,CANYON_WOOD);
           w.box(a-.3f,a+5.1f,y+2.78f,y+2.92f,deep-1.25f,deep-1,CANYON_WOOD);
           for(int k=0;k<3;k++)w.bush(w.at(a+1.7f*k+.6f,y+3.1f,deep*.6f),1.1f,10);
         }else w.sconce(a,y+2.6f,TUNGSTEN,.7f);
       }
       if(scale<.5f)for(float a=z0+.8f;a<z1;a+=some(2.4f,5))if(d()<.7f){
         float s=some(.8f,1.5f);
         w.bush(w.at(a,y-.3f*s,deep+.12f),s,7);
         if(d()<.5f)w.bush(w.at(a+.2f,y-1.1f*s,deep+.1f),s*.7f,5);
       }
       w.crowd(z0+1,z1-1,y,.6f,deep-1.2f,8);
       if(d()<.6f&&end<y1-1)w.flight(some(z0+3,z1-9),some(z0+3,z1-9)>0?z1-4:z1-4,y,end,.2f,1.5f,iron);
     }
     line=std::fmin(line+some(-.2f,1.f),63.f-deep);
     y=end;
   }
   roofscape(z0,z1,line+4,y1,12,plaster);
 }

 void pylon(float z,float w,float x,float top){
   for(int k=0;k<12&&taken(side,z,z+w,ground,top);k++)z+=k%2?3.f*k:-3.f*k;
   static const Coat skins[]={{CANYON_CONCRETE,LIME,17,4},{CANYON_STONE,SLATE,16,3},{CANYON_STEEL,JADE,15,4},{CANYON_BRICK,RUSSET,15,3},{CANYON_STEEL,OCHRE,12,4}};
   Coat skin=pick(skins),trim=d()<.5f?iron:brass;
   Parts f=wall(x),e=gable(z);
   float pier=.23f*w,l=z+pier,r=z+w-pier;
   m.seed=f.plain(skin);
   f.box(z,l,ground,top,-16,0,skin.mat);f.box(r,z+w,ground,top,-16,0,skin.mat);
   m.seed=f.coat(f.grid(z,z+w,ground+14.85f,top,7,3),lamplit(skin.shade(4)));
   f.box(z+.3f*pier,l-.3f*pier,ground,top+5,-1,.45f,skin.mat);f.box(r+.3f*pier,z+w-.3f*pier,ground,top+5,-1,.45f,skin.mat);
   Grid g=f.grid(l,r,ground,top,5,3);
   m.seed=f.rooms(g,PLANT,DAYLIGHT,3);
   f.plate(f.at(.5f*(l+r),.5f*(ground+top),-3.4f),f.u*(.5f*(r-l)),Y*(.5f*(top-ground)),f.n,CANYON_INSIDE);
   m.seed=f.plain(zinc);
   for(float a:{.12f,.44f,.56f,.88f})f.box(mix(l,r,a)-.07f,mix(l,r,a)+.07f,ground,top,-3.4f,-3.05f,CANYON_STEEL);
   for(float a:{.27f,.3f,.7f,.73f})f.box(mix(l,r,a)-.03f,mix(l,r,a)+.03f,ground,top,-2.3f,-2.24f,INK);
   for(float y=ground+30*d();y<top-8;y+=some(34,66)){
     bool left=d()<.5f;
     float a=mix(l,r,left?.14f:.58f),b=mix(l,r,left?.42f:.86f);
     m.seed=f.plain(trim);
     f.box(a-.15f,b+.15f,y-.4f,y+3.3f,-3,-.75f,trim.mat);
     m.seed=pack(Lattice{0,0,1,0,2,TUNGSTEN,7});
     f.plate(f.at(.5f*(a+b),y+1.55f,-.72f),f.u*(.42f*(b-a)),Y*1.12f,f.n,CANYON_LAMP);
     m.seed=f.plain(trim);
     for(float t:{.32f,.68f})f.box(mix(a,b,t)-.05f,mix(a,b,t)+.05f,y,y+2.9f,-.75f,-.66f,trim.mat);
   }
   for(float y=ground+14;y<top;y+=storey(7)){
     m.seed=f.plain(skin.shade(3));
     f.box(z-.25f,z+w,y-.7f,y+.6f,-3.6f,.3f,skin.mat);
     f.box(z-.5f,z+w,y+.6f,y+.85f,-3.6f,.62f,skin.mat);
     Parts q=gable(z-.25f);
     q.box(x+.2f,x+12,y-.7f,y+.6f,-.2f,.1f,skin.mat);
     if(f.fine(z,y)<.6f&&d()<.4f)f.strip(l+.3f,r-.3f,y-.75f,-.7f,TUNGSTEN);
   }
   Bays b;b.wall=skin.shade(-2);b.use=STAIR;b.storey=1;b.bay=1;b.hue=TUNGSTEN;b.level=5;b.pier=1.3f;b.sill=1;b.head=.8f;b.reveal=.5f;b.shut=.05f;b.proud=-.02f;b.panes=1;
   Grid h=e.facade(x,x+13,ground,top,b);
   dress(e,h,b,.5f);
   for(float y=1250+30*d();y<top-30;y+=some(60,110))e.blade(x+.4f,y,y+some(12,24),.3f,some(2,3.1f),U(d.choose(4)));
   f.cornice(z,z+w,top,1.4f,skin.shade(4));
   e.cornice(x,x+13,top,1.8f,skin.shade(4));
   slab(z,z+w,x,x+16,top,true,flags);
   m.seed=f.plain(skin.shade(-3));
   f.box(z+1,z+w-1,top,top+6.5f,-9,-2,skin.mat);
   m.seed=f.plain(verdigris);
   m.drum(f.at(z+.5f*w,top+6.5f,-5.5f),4,.36f*w,.05f*w,CANYON_COPPER,8);
   f.aerials(f.at(z+.5f*w,top+10,-5.5f),some(9,16));
 }

 void ward(float z0,float z1,float x,float y0,float y1,float open){
   static const Coat skins[]={{CANYON_CONCRETE,LIME,13,4},{CANYON_STONE,SLATE,14,3},{CANYON_BRICK,SOOT,14,4},{CANYON_STEEL,SLATE,12,4}};
   float before=open;
   int blocks=std::max(1,int(roundf((z1-z0)/44)));
   float w=(z1-z0)/blocks;
   for(int i=0;i<blocks;i++){
     float a=z0+i*w,line=x+some(0,5);
     Coat skin=pick(skins);
     if(i&&i<blocks-1&&d()<.4f){line+=13;before=line;}
     for(float y=y0;y<y1-2;){
       float end=y+some(46,96);
       if(y1-end<30)end=y1;
       float face=line+some(-1,3);
       Bays b;b.wall=skin.shade(d.choose(9)-4);b.use=d()<.5f?HOME:OFFICE;b.storey=U(1+d.choose(4));b.bay=U(2+d.choose(4));
       b.hue=U(d.choose(3));b.level=U(2+d.choose(3));b.pier=some(1,2.2f);b.sill=1.1f;b.head=.7f;b.proud=some(.1f,.8f);
       Grid g=mass(a,a+w,face,y,end,b,before>face?before:0);
       Parts p=wall(face);
       dress(p,g,b,.7f);
       p.cornice(a,a+w,end+.1f,1.6f,skin.shade(4));
       y=end;
     }
     roofscape(a,a+w,line,y1,12,skin);
     before=line+1;
   }
 }

 void court(float z0,float z1,float x,float y0,float y1,float plaza){
   tenement(z0,z1,x,y0,y1-20,0);
   Parts w=wall(46.5f);
   float deep=x-46.5f;
   Grid g=w.grid(z0,z1,plaza,plaza+5.4f,3,5);
   m.seed=w.street(g,TUNGSTEN,4);
   w.plate(w.at(.5f*(z0+z1),plaza,-.5f*deep),w.u*(.5f*(z1-z0)),w.n*(.5f*deep),Y,CANYON_PAVING);
   m.seed=w.plain({CANYON_STONE,LIME,14,4});
   w.box(z0,z1,plaza-3.2f,plaza,-1,0,CANYON_STONE);
   w.cornice(z0,z1,plaza+.1f,1.3f,{CANYON_STONE,LIME,19,3});
   w.rail(w.at(z0,plaza,-.3f),w.at(z1,plaza,-.3f),PANEL,verdigris);
   for(float a=z0+3;a<z1-2;a+=some(6,9))for(float e=-5;e>-deep+5;e-=some(8,12)){
     float r=d();
     if(r<.45f)w.tree(w.at(a,plaza,e),some(5,9));
     else if(r<.62f)w.planter(a,a+4,plaza,e,e+1.2f);
     else if(r<.8f){
       m.seed=w.plain(iron);
       w.box(a-.07f,a+.07f,plaza,plaza+4.4f,e-.07f,e+.07f,CANYON_STEEL);
       w.lantern(w.at(a,plaza+4.4f,e),TUNGSTEN,.6f);
     }else w.crowd(a-3,a+3,plaza,e-2,e+2,3);
   }
   for(float y=plaza+some(20,30);y<y1-30;y+=some(17,34)){
     float at=some(4,deep-8),wide=some(2.4f,4);
     Parts p=wall(46.5f+at);
     if(d()<.55f){
       walkway(p,z0-1,z1+1,y,-wide,0,Guard(d.choose(4)),d()<.5f?iron:verdigris,.7f);
     }else{
       Bays b;b.wall={CANYON_COPPER,U(d()<.5f?JADE:OCHRE),14,3};b.use=OFFICE;b.storey=0;b.bay=1;b.level=6;b.pier=.3f;b.sill=.9f;b.head=.4f;b.reveal=.2f;b.shut=0;
       mass(z0-1,z1+1,46.5f+at,y,y+3.7f,b);
     }
   }
   for(int k=0;k<9;k++){
     float y=some(1390,1560),e=-some(2,deep-4);
     w.cable(w.at(z0,y,e),w.at(z1,y+some(-5,5),e+some(-3,3)),some(1,3),.09f,8);
     if(k<5)w.cloths(w.at(z0+1,y-6,e),w.at(std::fmin(z1,z0+some(9,16)),y-5.5f,e-1));
   }
 }

 void lampPier(float z,float top,float x){
   Coat stone{CANYON_STONE,LIME,16,3};
   Parts f=wall(x),e=gable(z-3.1f);
   m.seed=f.plain(stone);
   f.box(z-3.1f,z+3.1f,ground,top,-13,0,stone.mat);
   for(float y=ground+20;y<top;y+=21){
     f.cornice(z-3.1f,z+3.1f,y,.9f,stone.shade(4));e.cornice(x,x+13,y,.9f,stone.shade(4));
   }
   f.cornice(z-3.1f,z+3.1f,top+.1f,1.5f,stone.shade(5));e.cornice(x,x+13,top+.1f,1.5f,stone.shade(5));
   Bays b;b.wall=stone.shade(-1);b.use=STAIR;b.storey=1;b.bay=2;b.level=5;b.pier=1.7f;b.sill=1.1f;b.head=.9f;b.reveal=.5f;b.panes=1;
   e.facade(x+.6f,x+12.4f,ground,top-1.4f,b);
   slab(z-3.1f,z+3.1f,x,x+13,top,true,flags);
   m.seed=f.plain(verdigris);
   m.drum(f.at(z,top,-6.5f),6.5f,3.1f,.1f,CANYON_COPPER,8);
   for(float a:{z-2.6f,z+2.2f})f.tree(f.at(a,top,-2),3.4f);
 }

 void undercroft(float z,float joint){
   Parts w=wall(66);
   Coat cement{CANYON_CONCRETE,SLATE,12,4};
   Bays b;b.wall=cement;b.use=PLANT;b.storey=6;b.bay=7;b.hue=MERCURY;b.level=2;b.pier=4.2f;b.sill=2.6f;b.head=1.6f;b.reveal=.8f;b.proud=.5f;b.shut=.3f;b.panes=3;
   float y0=1520,y1=joint-3;
   w.facade(z-60,z+60,y0,y1,b);
   for(int k=0;k<4;k++){
     float a=z-45+k*30;
     m.seed=w.plain(cement.shade(3));
     w.box(a-2,a+2,y0,y1-24,2,8,cement.mat);
     w.box(a-2.5f,a+2.5f,y1-25,y1-23,1.5f,8.6f,cement.mat);
     for(int s:{-1,1}){
       w.bar(w.at(a,y1-24,5),w.at(a+11*s,y1-3,7),2.3f,3.4f,cement.mat);
       m.seed=w.plain(iron);
       w.bar(w.at(a+.2f*s,y1-14,5.4f),w.at(a+8.4f*s,y1-9,6.4f),.5f,CANYON_STEEL);
       m.seed=w.plain(cement.shade(3));
     }
   }
   m.seed=w.plain(cement);
   w.box(z-59,z+59,y1-4,y1+.4f,-.5f,11.6f,cement.mat);
   m.seed=w.plain(iron);
   w.box(z-59,z+59,y1-3.2f,y1-2.8f,11.6f,11.85f,CANYON_STEEL);
   w.box(z-59,z+59,y1-1,y1-.6f,11.6f,11.85f,CANYON_STEEL);
   for(float a=z-57;a<z+58;a+=4.8f)w.box(a-.14f,a+.14f,y1-3.6f,y1,11.5f,11.8f,CANYON_STEEL);
   if(w.fine(z-60,z+60,y1-10)<.8f){
     walkway(w,z-59,z+59,y1-15,8.4f,10.2f,BARS,iron,.3f);
     w.mains(z-59,z+59,y1-6.2f,9.4f,.8f,rust);w.mains(z-59,z+59,y1-6.8f,7.4f,.45f,zinc);
     for(int k=0;k<6;k++)w.strip(z-50+k*19.f,z-44+k*19.f,y1-4.6f,10.6f,k%3?DAYLIGHT:TUNGSTEN);
   }
 }

 void nameplate(V c,V out,int lot){
   const U dyes[]={trade::VERMILION,trade::TEAL,trade::LEAFGREEN,trade::AMBER};
   U id=hash32(U(271+lot*17+side*21));
   constexpr U emblem=7,letters=5;
   float high=glyph(emblem),low=glyph(letters),half=.5f*slim*low*2;
   auto tile=[&](float y,float reach,float tall,U size,U manner,U key){
     V corner=c+Z*-reach+Y*y;
     m.seed=Parts::lettering(corner,out,size,manner,dyes[id%4],key);
     m.panel(c+Y*(y+.5f*tall),Z*reach,Y*(.5f*tall),CANYON_SIGN);
   };
   tile(3.6f-high,.5f*high,high,emblem,PAINTED|PICTURE,(id>>5)%U(script::pictures));
   tile(-3.6f,half,low,letters,PAINTED,id>>9&31);
 }

 void fixture(int lot){
   V a=serviceLight(lot,side),s=away();
   m.seed=rnd(lot*74+side);
   m.box(a+s*9.23f+Y*2.7f,v(18.47f,1.52f,3.8f),BASALT);
   m.beam(a+s*.73f+Y*3.1f,a+s*14+Y*12,.77f,BRONZE);
   m.beam(a+s*12+Y*1.72f,a+s*18-Y*11,.61f,CLADDING);
   m.box(a+Y*1.61f,v(3.43f,2.4f,3.91f),INK);
   m.box(a+Y*1.94f,v(3.64f,.35f,4.24f),BRONZE);
   for(int k:{-1,1}){
      V p=a+Z*(k*1.02f);
      m.drum(p+Y*.21f,.54f,.91f,.64f,WEATHERED,12);
      m.drum(p+Y*.14f,.22f,.77f,.81f,m.seed>.32f?WARM:STRIPLIGHT,12);
   }
   V sign=a+Y*9+s*1.13f;
   m.box(sign,v(1.64f,8.29f,5.75f),WEATHERED);
   m.box(sign-s*.79f,v(.22f,7.56f,5.19f),BRONZE);
   m.box(sign-Y*4.68f,v(1.18f,2.09f,1.14f),INK);
   nameplate(sign-s*.93f,-s,lot);
 }
};

inline bool onRoute(float z){return z>=-3121&&z<481;}
enum Style{WARD,GLASSHOUSE,COURT,WORKS,GARDENS,BATHS,HALL,TENEMENT,DEPOT,GUILD};
struct Site{int side;float z0,z1,x;Style style;float top,bottom;};
inline const Site sites[]={
 {1,-3120,-2800,57,WARD,1590,ground},{1,-2800,-2668,56,GLASSHOUSE,1640,ground},{1,-2668,-2600,86,COURT,1640,1290},
 {1,-2600,-2420,50,WORKS,1610,ground},{1,-2420,-2300,49,GARDENS,1586,ground},{1,-2300,-2190,48.4f,BATHS,1602,ground},
 {1,-2190,-1984,51,HALL,1570,ground},{1,-1984,-1900,86,COURT,1640,1350},{1,-1900,-1700,49,TENEMENT,1616,ground},
 {1,-1700,-1500,50,WORKS,1600,ground},{1,-1500,-1330,52,GLASSHOUSE,1628,ground},{1,-1330,-1288,88,COURT,1640,1310},
 {1,-1288,-1090,48.7f,DEPOT,1580,ground},{1,-1090,-880,49.5f,GUILD,1610,ground},{1,-880,-660,51,HALL,1590,ground},
 {1,-660,-566,85,COURT,1640,1350},{1,-566,-390,48.4f,BATHS,1606,ground},{1,-390,-205,51,TENEMENT,1610,ground},
 {1,-205,40,52,WORKS,1580,ground},{1,40,250,56,GLASSHOUSE,1620,ground},{1,250,481,52,TENEMENT,1600,ground},
 {-1,-3120,-2830,57,WARD,1600,ground},{-1,-2830,-2640,52,HALL,1610,ground},{-1,-2640,-2460,48.7f,DEPOT,1580,ground},
 {-1,-2460,-2330,52,GLASSHOUSE,1632,ground},{-1,-2330,-2190,50,WORKS,1600,ground},{-1,-2190,-2098,86,COURT,1640,1350},
 {-1,-2098,-1925,48.8f,TENEMENT,1612,ground},{-1,-1925,-1745,49,GARDENS,1590,ground},{-1,-1745,-1560,51,HALL,1586,ground},
 {-1,-1560,-1500,86,COURT,1640,1330},{-1,-1500,-1290,49,GUILD,1620,ground},{-1,-1290,-1120,48.4f,BATHS,1596,ground},
 {-1,-1120,-1045,85,COURT,1640,1350},{-1,-1045,-840,50,WORKS,1606,ground},{-1,-840,-690,48.7f,DEPOT,1570,ground},
 {-1,-690,-500,48.8f,TENEMENT,1618,ground},{-1,-500,-415,86,COURT,1640,1340},{-1,-415,-225,49.5f,GARDENS,1584,ground},
 {-1,-225,-20,51,TENEMENT,1610,ground},{-1,-20,220,56,GLASSHOUSE,1624,ground},{-1,220,481,50,DEPOT,1580,ground}};
struct Tower{int side;float z,width,x,top;};
inline const Tower towers[]={
 {1,-2424,10,45.4f,1622},{1,-2196,11,45.2f,1604},{1,-1706,12,45.6f,1630},{1,-1342,11,45.2f,1636},{1,-1096,10,45.3f,1612},
 {1,-884,9,45.5f,1606},{1,-396,10,45.6f,1622},{1,-212,11,46,1616},{1,36,11,47,1618},
 {-1,-2646,11,45.4f,1616},{-1,-2336,10,45.6f,1628},{-1,-1931,11,45.3f,1618},{-1,-1750,10,45.4f,1602},{-1,-1296,12,45.2f,1626},
 {-1,-846,10,45.5f,1612},{-1,-696,11,45.4f,1630},{-1,-230,11,46,1614},{-1,-26,10,47,1622}};

inline void raise(Mesh& m,const Site& a,float open){
 Quarter q{m,a.side,Dice{hash32(U(int(a.z0)+9000)*2u+U(a.side>0))}};
 switch(a.style){
  case WARD:return q.ward(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case GLASSHOUSE:return q.glasshouse(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case COURT:return q.court(a.z0,a.z1,a.x,ground,a.top,a.bottom);
  case WORKS:return q.works(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case GARDENS:return q.gardens(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case BATHS:return q.baths(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case HALL:return q.hall(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case TENEMENT:return q.tenement(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case DEPOT:return q.depot(a.z0,a.z1,a.x,a.bottom,a.top,open);
  case GUILD:return q.guild(a.z0,a.z1,a.x,a.bottom,a.top,open);
 }
}
inline const Site* siteAt(int side,float z){
 for(const Site& a:sites)if(a.side==side&&z>=a.z0&&z<a.z1)return &a;
 return nullptr;
}
inline void piers(Mesh& m){
 auto stand=[&](V p,float rise){
   int side=p.x>0?1:-1;
   for(float dz:{-5.f,5.f}){
     const Site* a=siteAt(side,p.z+dz);
     if(a&&a->style==COURT){
       Quarter{m,side,Dice{hash32(U(int(p.z)+9000)*2u+U(side>0)+977u)}}.lampPier(p.z,p.y+rise,56);
       return;
     }
   }
 };
 for(int side:{-1,1})for(int lot=-23;lot<=2;lot++)stand(serviceLight(lot,side),17);
 for(int k=0;k<7;k++)stand(steamOutlet(k),6);
}
inline void walls(Mesh& m){
 piers(m);
 float previous=0;int side=0;
 for(const Site& a:sites){
   if(a.side!=side)previous=a.x;
   raise(m,a,previous>a.x+.2f?previous:0);
   previous=a.x;side=a.side;
 }
 for(const Tower& a:towers)
   Quarter{m,a.side,Dice{hash32(U(int(a.z)+9000)*2u+U(a.side>0)+533u)}}.pylon(a.z,a.width,a.x,a.top);
}
}

void street(Mesh& m,float start,float end){
 m.box(v(0,-2,(start+end)/2),v(185,4,end-start),ROAD);
 canyon::walls(m);
 for(int side:{-1,1}){
   V s=X*float(side);Dice d{U(92819+side*424)};
   for(float z=start;z<end;z+=120){
     float h=1650+1350*d();V base=s*116+Z*z;m.seed=d();
     U skin=d()<.5f?WALL:GLASS;
     Dice roof{hash32(d.s+677)};
     d.s+=8;
     float joint=1650+roof()*44;
     float height=std::fmax(joint+155.f,h);
     bool route=canyon::onRoute(z);
     if(route){
       m.box(base+Y*582,v(122,1164,117),skin);
       float tone=m.seed;
       canyon::Quarter q{m,side,Dice{hash32(U(int(z)+9000)*2u+U(side>0)+71u)}};
       m.seed=q.wall(0).plain({CANYON_CONCRETE,canyon::SLATE,11,4});
       m.box(s*135+Y*(.5f*(1164+joint))+Z*z,v(88,joint-1164,120),CANYON_CONCRETE);
       q.undercroft(z,joint);
       int lot=int(roundf(z/120.f));
       if(lot>=-23&&lot<=2)q.fixture(lot);
       m.seed=tone;
     }else m.box(base+Y*(joint*.5f),v(122,joint,117),skin);
     m.box(base+Y*joint,v(126,6,118),LOUVRE);
     m.box(base+Y*(joint+3),v(123,1.9f,117),CLADDING);
     cityworks::highrise(m,base+Y*(joint+2),55.f,height-joint,roof,0,true);
     for(int i=0;i<5;i++){
       V a=base+Z*(i*24.f-48)-s*61;
       float top=route?1164.f:joint;
       m.box(a+Y*(top*.5f),v(4,top,3+d()*4),i==1?WEATHERED:CLADDING);
       if(i==1&&fabsf(z)<350)m.box(a-s*2.1f+Y*(top*.62f),v(.25f,top*.18f,.61f),STRIPLIGHT);
       if(z>end-2900)arcade(m,z+i*24-48,side,d);
     }
     for(float y=56;y<h;y+=83+43*d()){
       if(y>joint-10||(route&&y>1150)){d.s+=2;continue;}
       m.box(base+Y*y-s*58,v(14,4,118),INK);
       m.box(base+Y*(y+1)-s*65,v(.4f,.37f,80),d()>.82f?WARM:STRIPLIGHT);
       if(d()>.6f)m.box(base+Y*(y+7)-s*60,v(9,5,103),ALLOY);
     }
     if(z<end-600&&!route)promenade(m,side,z,1439,d);
     if(d()>.56f)d();
     U address=hash32(U(roundf((z-start)/120))+U(side+1)*9313U+13007U);
     if(z>-3400&&z<670)
       departures::parapet(m,side,base-s*61.5f+Y*(joint+3.95f),address);
     bool quay=side>0&&fabsf(z+2581.f)<70;
     if((rnd(address)>.62f&&fabsf(z+2761.f)>112)||quay){
       float y=1530+std::fmin(530.f,height-1610)*rnd(address+1);
       if(quay)y=z<-2581?1931.f:1837.f;
       if(!route||y>joint+24)departures::berth(m,side,base+Y*y-s*50,hash32(address+771));
     }
   }
 }
}
