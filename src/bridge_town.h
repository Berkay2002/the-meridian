#pragma once
#include "bridge_parts.h"

namespace crossings {
enum Lot{TEAHOUSE,BATHHOUSE,KITCHEN,WORKSHOP,NURSERY,LODGINGS,GARDEN,lots};
struct Plot{
 float l,r,front,back;
 float w()const{return r-l;}
 float x(float t=.5f)const{return mix(l,r,t);}
 float z(float t=.5f)const{return mix(front,back,t);}
 Plot inset(float a)const{return {l+a,r-a,front+a,back-a};}
};
struct Opening{U use,bay,hue,level;float sill,head,pier;};
struct Town:Fittings{
 float base;
 explicit Town(const Fittings& f):Fittings(f),base(snapped(f.o.y+walk,storey)-f.o.y){}

 void facade(float l,float r,float y,int floors,float z,Opening q,U mat,float shade){
   constexpr float recess=.42f;
   float pitch=canyon::bay(q.bay),high=storey*floors;
   int n=std::max(1,int((r-l-.4f)/pitch));
   float x0=snapped(.5f*(l+r-n*pitch),pitch);
   m.seed=canyon::pack(canyon::Lattice{0,canyon::Kit::phase(o.y+y,storey),q.bay,canyon::Kit::phase(-x0,pitch),q.use,q.hue,q.level});
   m.panel(at(.5f*(l+r),y+.5f*high,z+recess),X*(.5f*(r-l)),Y*(.5f*high),CANYON_ROOM);
   m.seed=shade;
   for(int i=0;i<=n;i++){
     float a=i?x0+i*pitch-.5f*q.pier:l,b=i<n?x0+i*pitch+.5f*q.pier:r;
     if(b>a)block(a,b,y-.02f,y+high,z,z+recess+.05f,mat);
   }
   for(int j=0;j<=floors;j++)
     block(l,r,j?y+storey*j-q.head:y-.03f,j<floors?y+storey*j+q.sill:y+high,z-.05f,z+recess+.03f,mat);
   iron();
   if(pitch<3.7f)for(int i=0;i<n;i++)block(x0+(i+.5f)*pitch-.07f,x0+(i+.5f)*pitch+.07f,y,y+high,z+.2f,z+.34f,CANYON_STEEL);
 }
 void body(Plot p,float y,float top,U mat,float shade){m.seed=shade;block(p.l,p.r,y-.05f,top,p.front+.46f,p.back,mat);}
 void tiled(Plot p,float over,float y,float rise,float tile,U gable,float shade){
   float mid=p.z(),l=p.l-.5f*over,r=p.r+.5f*over;
   int n=std::max(3,int((r-l)/1.3f));
   V step=X*((r-l)/n);
   for(int s:{-1,1}){
     float wall=s<0?p.front:p.back;
     V eave=at(l,y-.1f*rise,wall+s*over),knee=at(l,y+.3f*rise,mix(wall,mid,.28f)),ridge=at(l,y+rise,mid);
     for(int k=0;k<n;k++){
       m.seed=tile+.06f*(d()-.5f);sheet(eave+step*k,knee+step*k,step,.15f,SPAN_ROOF);
       m.seed=tile+.06f*(d()-.5f);sheet(knee+step*k,ridge+step*k,step,.15f,SPAN_ROOF);
     }
     lacquer();m.beam(eave-Y*.12f,eave-Y*.12f+X*(r-l),.26f,CANYON_STEEL);
     m.seed=.45f;
     for(float x:{l,r}){
       V a=at(x,eave.y-o.y+.08f,wall+s*over),b=at(x,knee.y-o.y+.12f,mix(wall,mid,.28f)),c=at(x,ridge.y-o.y+.12f,mid);
       m.beam(a,b,.28f,BRONZE);m.beam(b,c,.28f,BRONZE);
     }
   }
   m.seed=.5f;
   m.beam(at(l-.3f,y+rise+.13f,mid),at(r+.3f,y+rise+.13f,mid),.46f,BRONZE);
   for(float x:{l,r})m.beam(at(x,y+rise,mid),at(x,y+rise+.95f,mid),.3f,BRONZE);
   m.seed=shade;
   for(float x:{p.l+.05f,p.r-.05f}){
     m.tri(at(x,y-.06f,p.front),at(x,y-.06f,p.back),at(x,y+.86f*rise,mid),gable);
     block(x-.04f,x+.04f,y-.06f,y+rise,mid-.14f,mid+.14f,gable);
   }
 }
 void shopfront(Plot p,U mat,float shade,U dye,U hue,int picture){
   facade(p.l,p.r,base,1,p.front,{canyon::SHOP,3,canyon::TUNGSTEN,7,.34f,.8f,.36f},mat,shade);
   awning(p.l+.2f,p.r-.2f,base+2.95f,p.front,-1.55f,dye);
   U size=3;
   float cell=canyon::glyphWide(size,0),tall=canyon::glyph(size);
   int letters=std::clamp(int((p.w()-1.2f-tall)/cell),2,5);
   lettered(p.x()-.5f*(letters*cell+tall),base+2.98f,p.front-.3f,size,letters,d()<.5f?canyon::LIGHTBOX:canyon::PAINTED,hue,picture);
   crates(p.l+.4f,p.x(.4f),base,p.front-1.15f,2);
   for(float t:{.52f,.8f})folk(p.x(t+.08f*d()),base,p.front-.9f);
 }
 void railing(float x0,float x1,float y,float z){
   lacquer();
   for(float h:{.5f,1.02f})block(x0,x1,y+h,y+h+.12f,z-.05f,z+.05f,CANYON_STEEL);
   int posts=std::max(1,int((x1-x0)/1.5f));
   for(int k=0;k<=posts;k++){float x=mix(x0+.06f,x1-.06f,k/float(posts));block(x-.06f,x+.06f,y-.03f,y+1.1f,z-.06f,z+.06f,CANYON_STEEL);}
 }
 void parapets(Plot p,float y,U mat,float shade){
   m.seed=shade;
   for(float z:{p.front+.1f,p.back-.1f})block(p.l,p.r,y-.05f,y+.6f,z-.14f,z+.14f,mat);
   for(float x:{p.l+.12f,p.r-.12f})block(x-.12f,x+.12f,y-.05f,y+.6f,p.front,p.back,mat);
 }

 void teahouse(Plot p,int floors){
   float top=base+storey*floors,shade=skin(canyon::OCHRE,20,7),deck=1.35f;
   U hue=d()<.5f?trade::VERMILION:trade::AMBER;
   body(p,base,top,CANYON_WOOD,shade);
   shopfront(p,CANYON_WOOD,shade,canyon::RUSSET,hue,script::KETTLE);
   facade(p.l,p.r,base+storey,floors-1,p.front,{canyon::HOME,1,canyon::GASLIGHT,7,.5f,.45f,.42f},CANYON_WOOD,shade);
   int posts=std::max(2,int(p.w()/2.7f));
   for(int f=1;f<floors;f++){
     float y=base+storey*f;
     timber();block(p.l-.2f,p.r+.2f,y-.16f,y+.03f,p.front-deck,p.front+.2f,CANYON_WOOD);
     railing(p.l-.15f,p.r+.15f,y,p.front-deck+.1f);
     for(int k=0;k<2;k++)folk(p.x(.2f+.3f*k+.25f*d()),y+.02f,p.front-.6f);
   }
   for(int k=0;k<=posts;k++){
     float x=mix(p.l,p.r,k/float(posts));
     lacquer();block(x-.14f,x+.14f,base+storey-.1f,top+.1f,p.front-deck,p.front-deck+.28f,CANYON_STEEL);
     block(x-.1f,x+.1f,top-.2f,top+.12f,p.front-deck,p.front+.1f,CANYON_STEEL);
   }
   Plot roof=p;roof.front-=deck;
   tiled(roof,.8f,top+.1f,fminf(2.7f,12.9f-top),d()<.5f?.97f:.86f,CANYON_WOOD,shade);
   lacquer();block(p.l,p.r,top-.28f,top-.1f,p.front-deck-.02f,p.front-deck+.2f,CANYON_STEEL);
   lanterns(p.l+.3f,p.r-.3f,top-.24f,p.front-deck+.05f,1.7f,canyon::GASLIGHT);
 }
 void bathhouse(Plot p){
   float top=base+1.36f*storey,shade=skin(canyon::CREAM,22,7),rise=.34f*(p.back-p.front);
   body(p,base,top,CANYON_BRICK,shade);
   facade(p.l,p.r,base,1,p.front,{canyon::HALLWAY,2,canyon::DAYLIGHT,6,1.35f,.7f,1.5f},CANYON_BRICK,shade);
   m.seed=shade;block(p.l,p.r,base+storey-.1f,top,p.front-.05f,p.front+.6f,CANYON_BRICK);
   m.seed=skin(canyon::JADE,24);
   block(p.l-.04f,p.r+.04f,base-.03f,base+1.05f,p.front-.13f,p.front+.1f,CANYON_BRICK);
   block(p.l-.14f,p.r+.14f,top-.3f,top+.05f,p.front-.25f,p.back+.1f,CANYON_COPPER);
   constexpr int ribs=9;
   auto arc=[&](int j,float x){float a=PI*j/ribs;return at(x,top+rise*sinf(a),mix(p.front,p.back,.5f-.5f*cosf(a)));};
   for(int j=0;j<ribs;j++){
     bool glazed=j==2;
     V a=arc(j,p.l),b=arc(j+1,p.l),in=unit(at(p.l,top-1,p.z())-(a+b)*.5f)*.18f;
     int panes=glazed?4:3;
     for(int k=0;k<panes;k++){
       V shift=X*(p.w()*k/panes),run=X*(p.w()/panes);
       m.seed=glazed?.31f:.47f+.09f*d();
       prism({a+in+shift,b+in+shift,b+shift,a+shift},{a+in+shift+run,b+in+shift+run,b+shift+run,a+shift+run},glazed?SPAN_GLASS:SPAN_ROOF);
     }
     m.seed=shade;
     for(float x:{p.l+.03f,p.r-.03f})m.tri(at(x,top-.02f,p.z()),arc(j,x),arc(j+1,x),CANYON_BRICK);
     m.seed=.45f;
     for(float x:{p.l,p.x(.34f),p.x(.67f),p.r})m.beam(arc(j,x),arc(j+1,x),.3f,BRONZE);
   }
   float door=p.x(.5f);
   bulb(canyon::TUNGSTEN);
   m.seed=.4f;block(door-1.7f,door+1.7f,base,base+2.7f,p.front-.16f,p.front+.1f,SPAN_ROOM);
   drapes(door-1.6f,door+1.6f,base+2.75f,p.front-.34f,1.5f,canyon::SLATE);
   iron();block(door-1.9f,door+1.9f,base+2.7f,base+2.86f,p.front-.42f,p.front+.1f,CANYON_STEEL);
   lettered(door-2.6f,base+3.05f,p.front-.32f,4,3,canyon::LIGHTBOX,trade::TEAL,script::LEAF);
   float x=p.r-1.5f,z=p.back-1.3f;
   m.seed=skin(canyon::RUSSET,18);
   m.tube(at(x,top-.1f,z),at(x,13.1f,z),.78f,.6f,CANYON_BRICK,10);
   for(float y:{10.6f,12.6f}){m.seed=skin(canyon::CHALK,25);m.tube(at(x,y,z),at(x,y+.42f,z),.75f,.73f,CANYON_CONCRETE,10);}
   for(float t:{.14f,.86f}){lampPost(p.x(t),base,p.front-1.2f,-1);potted(p.x(t<.5f?t+.12f:t-.12f),base,p.front-.8f,2.2f);}
   for(int k=0;k<2;k++)folk(door+(k?1.f:-.8f),base,p.front-1.1f);
 }
 void kitchen(Plot p){
   float top=base+storey,shade=skin(canyon::JADE,24,7);
   body(p,base,top,CANYON_BRICK,shade);
   shopfront(p,CANYON_BRICK,shade,canyon::RUSSET,trade::AMBER,script::BOWL);
   terrace(p,top,3);
   for(float t:{.12f,.2f})stovepipe(p.x(t),top,p.back-.9f,2.6f+4*t);
   hoarding(p.x(.6f),top,p.back-2,5,3,trade::VERMILION,script::BOWL);
 }
 void terrace(Plot p,float top,int tables){
   m.seed=.5f;block(p.l+.1f,p.r-.1f,top-.05f,top+.06f,p.front+.1f,p.back-.1f,SPAN_DECK);
   float y=top+.05f,z0=p.front+.55f,z1=p.back-.55f;
   hedge(p.l+.3f,p.r-.3f,y,p.front+.4f);
   const U dyes[]={canyon::RUSSET,canyon::OCHRE,canyon::JADE,canyon::SLATE};
   int first=d.choose(4);
   for(int k=0;k<tables;k++)parasol(p.x((k+.5f)/tables),y,p.z(.4f+.16f*(k%2)),dyes[(first+k)%4]);
   V c[4]={at(p.l+.3f,y+3,z0),at(p.r-.3f,y+3,z0),at(p.r-.3f,y+3,z1),at(p.l+.3f,y+3,z1)};
   for(int k=0;k<4;k++){
     iron();m.beam(c[k]-Y*3.05f,c[k]+Y*.1f,.12f,CANYON_STEEL);
     bulbs(c[k],c[(k+1)%4],.35f,1.15f,canyon::TUNGSTEN);
   }
 }
 void workshop(Plot p,int floors){
   float top=base+storey*floors,shade=skin(canyon::SLATE,25,floors>1?2:7);
   body(p,base,top,CANYON_CONCRETE,shade);
   facade(p.l,p.r,base,1,p.front,{canyon::WORKSHOP,4,canyon::DAYLIGHT,7,.02f,.75f,.5f},CANYON_CONCRETE,shade);
   if(floors>1)facade(p.l,p.r,base+storey,floors-1,p.front,{canyon::WORKSHOP,2,canyon::TUNGSTEN,6,.8f,.6f,.5f},CANYON_CONCRETE,shade);
   int teeth=3;
   float depth=(p.back-p.front)/teeth,rise=fminf(2,13.2f-top);
   for(int k=0;k<teeth;k++){
     float z=p.front+k*depth;
     for(int j=0;j<4;j++){
       float a=p.x(j*.25f),b=p.x((j+1)*.25f);
       m.seed=.18f+.36f*d();block(a+.1f,b-.1f,top-.04f,top+rise-.1f,z+.12f,z+.2f,SPAN_GLASS);
       m.seed=.2f+.08f*d();sheet(at(a,top+.05f,z+depth+.1f),at(a,top+rise,z-.15f),X*(b-a),.16f,SPAN_ROOF);
       iron();block(a-.08f,a+.08f,top-.05f,top+rise-.02f,z+.02f,z+.24f,CANYON_STEEL);
     }
     iron();block(p.l-.1f,p.r+.1f,top+rise-.24f,top+rise-.02f,z-.08f,z+.24f,CANYON_STEEL);
     m.seed=shade;for(float x:{p.l+.02f,p.r-.02f})m.tri(at(x,top-.05f,z),at(x,top-.05f,z+depth),at(x,top+rise-.05f,z),CANYON_CONCRETE);
   }
   m.seed=skin(canyon::OCHRE,28);
   float x=p.x(.78f),y=fminf(top-.6f,base+storey+.35f);
   m.beam(at(x,y,p.front+.5f),at(x,y,p.front-2),.4f,CANYON_STEEL);
   m.beam(at(x,y-1.5f,p.front+.02f),at(x,y-.1f,p.front-1.4f),.22f,CANYON_STEEL);
   m.beam(at(x,y,p.front-1.7f),at(x,y-1.5f,p.front-1.7f),.08f,INK);
   timber();m.box(at(x,y-2,p.front-1.7f),v(1.2f,1,1),CANYON_WOOD);
   crates(p.l+.3f,p.x(.62f),base,p.front-1.6f,4);
   for(float t:{.3f,.55f})folk(p.x(t),base,p.front-.5f);
   if(floors>1)stacked(p.l+.4f,base+storey+.1f,p.front-.3f,4,2,canyon::TUBES,trade::TEAL,script::SPANNER);
   else lettered(p.x(.12f),base+storey-.95f,p.front-.3f,4,3,canyon::TUBES,trade::TEAL,script::SPANNER);
 }
 void nursery(Plot p){
   float knee=base+.8f,eave=base+3.1f,top=eave+.33f*(p.back-p.front),mid=p.z();
   m.seed=skin(canyon::RUSSET,20,7);
   for(float z:{p.front,p.back-.24f})block(p.l,p.r,base-.04f,knee,z,z+.24f,CANYON_BRICK);
   for(float x:{p.l,p.r-.24f})block(x,x+.24f,base-.04f,knee,p.front,p.back,CANYON_BRICK);
   int frames=std::max(3,int(p.w()/2));
   V rim[5]={at(p.l,knee-.05f,p.front+.12f),at(p.l,eave,p.front+.12f),at(p.l,top,mid),at(p.l,eave,p.back-.12f),at(p.l,knee-.05f,p.back-.12f)};
   for(int k=0;k<=frames;k++){
     V shift=X*(p.w()*k/frames);
     m.seed=skin(canyon::CHALK,24);
     for(int j=0;j<4;j++)m.beam(rim[j]+shift,rim[j+1]+shift,.15f,CANYON_STEEL);
     if(k<frames)for(int j=0;j<4;j++){
       V run=X*(p.w()/frames),a=rim[j]+shift,b=rim[j+1]+shift;
       m.quad(a,a+run,b+run,b,PANE);
     }
   }
   m.seed=skin(canyon::CHALK,24);
   for(int j=1;j<4;j++)m.beam(rim[j],rim[j]+X*p.w(),.2f,CANYON_STEEL);
   for(float x:{p.l+.02f,p.r-.02f}){
     m.panel(at(x,.5f*(knee+eave),mid),Z*(.5f*(p.back-p.front)-.1f),Y*(.5f*(eave-knee)+.03f),PANE);
     m.tri(at(x,eave,p.front+.12f),at(x,eave,p.back-.12f),at(x,top,mid),PANE);
   }
   const U blossom[]={canyon::JADE,canyon::RUSSET,canyon::JADE,canyon::CHALK,canyon::JADE};
   for(int row=0;row<3;row++){
     float z=p.z(.2f+.3f*row);
     timber();block(p.l+.4f,p.r-.4f,base-.04f,base+.85f,z-.6f,z+.6f,CANYON_WOOD);
     int n=int(p.w()/1.5f);
     for(int k=0;k<n;k++)clump(at(p.l+.9f+(p.w()-1.8f)*k/(n-1),base+1.25f,z),.72f+.35f*d(),blossom[d.choose(5)]);
   }
   tree(p.x(.3f),base,mid,4.4f);tree(p.x(.74f),base,mid,4.2f);
   for(int k=0;k<3;k++){
     V hang=at(p.x((k+.5f)/3),top,mid);
     m.beam(hang,hang-Y*1.4f,.06f,INK);bulb(canyon::TUNGSTEN);m.box(hang-Y*1.55f,v(1.1f,.3f,.5f),CANYON_LAMP);
   }
   hedge(p.l+.2f,p.x(.42f),base,p.front-.6f);hedge(p.x(.6f),p.r-.2f,base,p.front-.6f);
   stacked(p.x(.5f)-.6f,base+.5f,p.front-.22f,3,2,canyon::PAINTED,trade::LEAFGREEN,script::LEAF);
 }
 void lodgings(Plot p,int floors){
   const U paints[]={canyon::OCHRE,canyon::RUSSET,canyon::CREAM};
   U paint=paints[d.choose(3)];
   float top=base+storey*floors,shade=skin(paint,U(20+d.choose(8)),d()<.5f?7:2);
   body(p,base,top,CANYON_BRICK,shade);
   shopfront(p,CANYON_BRICK,shade,d()<.5f?canyon::JADE:canyon::OCHRE,trade::CREAM,d()<.5f?script::LOAF:script::APPLE);
   facade(p.l,p.r,base+storey,floors-1,p.front,{canyon::HOME,0,canyon::TUNGSTEN,5,.95f,.65f,.8f},CANYON_BRICK,shade);
   for(int f=1;f<floors;f++){
     float y=base+storey*f,a=f%2?p.l+.3f:p.x(.45f),b=f%2?p.x(.55f):p.r-.3f;
     m.seed=shade;block(a,b,y-.05f,y+.12f,p.front-1.2f,p.front+.1f,CANYON_CONCRETE);
     railing(a,b,y+.1f,p.front-1.1f);
     if(d()<.6f)laundry(at(a+.1f,y+2.5f,p.front-.02f)-Z*1.05f,at(b-.1f,y+2.5f,p.front-.02f)-Z*1.05f);
     for(float x:{a+.06f,b-.06f}){iron();block(x-.05f,x+.05f,y,y+2.55f,p.front-1.12f,p.front-1.02f,CANYON_STEEL);}
     clump(at(a+.7f,y+.7f,p.front-.75f),.62f);folk(mix(a,b,.7f),y+.1f,p.front-.6f);
   }
   parapets(p,top,CANYON_BRICK,shade);
   m.seed=skin(canyon::SOOT,20);block(p.l+.1f,p.r-.1f,top-.05f,top+.05f,p.front+.1f,p.back-.1f,CANYON_CONCRETE);
   if(top<11.3f)barrel(p.x(.76f),top,p.back-1.7f,1.25f,2,true);
   float lineTop=fminf(top+2.2f,13.5f);
   for(int k=0;k<2;k++){
     float z=p.front+1.2f+1.7f*k;
     V a=at(p.l+.6f,lineTop,z),b=at(p.x(.6f),lineTop,z);
     for(V q:{a,b}){iron();m.beam(v(q.x,o.y+top-.05f,q.z),q+Y*.1f,.1f,CANYON_STEEL);}
     laundry(a,b);
   }
   potted(p.r-1,top+.03f,p.front+1.1f,1.2f);
 }
 void garden(Plot p){
   m.seed=skin(canyon::OCHRE,16);
   block(p.l+.4f,p.r-.4f,base-.04f,base+.55f,p.front+1.2f,p.back-.6f,CANYON_CONCRETE);
   m.seed=skin(canyon::JADE,17);
   block(p.l+.6f,p.r-.6f,base+.4f,base+.68f,p.front+1.4f,p.back-.8f,CANYON_LEAF);
   tree(p.x(.36f),base+.5f,p.z(.62f),7.2f+d());
   tree(p.x(.78f),base+.5f,p.z(.45f),4.6f+d(),d()<.5f?canyon::RUSSET:canyon::CHALK);
   for(int k=0;k<5;k++)clump(at(p.x(.12f+.19f*k),base+.85f,p.front+1.9f+.5f*d()),.55f+.25f*d(),k==1?canyon::RUSSET:canyon::JADE);
   timber();block(p.x(.2f),p.x(.62f),base+.4f,base+.52f,p.front+.35f,p.front+.85f,CANYON_WOOD);
   for(float t:{.24f,.58f})block(p.x(t)-.08f,p.x(t)+.08f,base-.03f,base+.42f,p.front+.4f,p.front+.8f,CANYON_WOOD);
   lampPost(p.x(.9f),base,p.front+.5f,-1);
   for(float t:{.3f,.5f,.74f})folk(p.x(t),base,p.front-.2f);
 }

 void court(float l,float r,float y,float front,float back){
   constexpr float margin=1.4f,stripe=.34f;
   float a=l+margin,b=r-margin,c=front+margin,e=back-margin,mid=.5f*(a+b),ring=fminf(2.4f,.3f*(e-c));
   m.seed=skin(canyon::JADE,28,7);block(l,r,y-.08f,y+.06f,front,back,CANYON_CONCRETE);
   m.seed=skin(canyon::RUSSET,29,7);block(a,b,y,y+.1f,c,e,CANYON_CONCRETE);
   m.seed=skin(canyon::CHALK,31,7);
   auto line=[&](float x0,float x1,float z0,float z1){block(x0,x1,y+.04f,y+.14f,z0,z1,CANYON_CONCRETE);};
   for(float z:{c,e-stripe})line(a,b,z,z+stripe);
   for(float x:{a,mid-.5f*stripe,b-stripe})line(x,x+stripe,c,e);
   for(int k=0;k<12;k++){
     float p=2*PI*k/12,q=2*PI*(k+1)/12;
     m.beam(at(mid+ring*cosf(p),y+.08f,.5f*(c+e)+ring*sinf(p)),at(mid+ring*cosf(q),y+.08f,.5f*(c+e)+ring*sinf(q)),.26f,CANYON_CONCRETE);
   }
   for(int k:{-1,1}){
     float x=k<0?l+.5f:r-.5f,z=.5f*(c+e);
     iron();m.beam(at(x,y,z),at(x,y+3.6f,z),.2f,CANYON_STEEL);
     m.seed=skin(canyon::CHALK,30);block(x-k*.35f-.08f,x-k*.35f+.08f,y+2.8f,y+4.1f,z-1.1f,z+1.1f,CANYON_CONCRETE);
     iron();m.beam(at(x,y+3.3f,z),at(x-k*.3f,y+3.3f,z),.16f,CANYON_STEEL);
     lampPost(x,y,front+.4f,1);lampPost(x,y,back-.4f,-1);
   }
   int posts=int((r-l)/3.6f);
   for(float z:{front+.1f,back-.1f}){
     iron();
     for(int k=0;k<=posts;k++){float x=mix(l+.1f,r-.1f,k/float(posts));block(x-.07f,x+.07f,y-.05f,y+3,z-.07f,z+.07f,CANYON_STEEL);}
     for(float h:{1.f,2.9f})block(l,r,y+h,y+h+.09f,z-.05f,z+.05f,CANYON_STEEL);
   }
   for(int k=0;k<6;k++)folk(mix(a+1,b-1,(k+.2f+.6f*d())/6),y+.1f,mix(c+1,e-1,d()));
 }
 void yard(int s,float y){
   auto span=[&](float a,float b,auto&& build){build(s>0?a:-b,s>0?b:-a);};
   span(77.4f,94.2f,[&](float l,float r){court(l,r,y,-half+.7f,half-1.1f);});
   const U dyes[]={canyon::RUSSET,canyon::JADE,canyon::OCHRE,canyon::SLATE};
   int first=d.choose(4);
   for(int k=0;k<3;k++)tent(s*(65.7f+4.2f*k),y,-half+2.6f+(k&1)*.5f,3.4f,dyes[(first+k)&3]);
   for(int k=0;k<5;k++)folk(s*(64.4f+2.2f*k+d()),y,-half+6+1.4f*d());
   for(int k=0;k<2;k++){
     float z=mix(-half+3,half-3,k*.8f);
     iron();
     for(float x:{96.f,102.6f})m.beam(at(s*x,y-.05f,z),at(s*x,y+2.6f,z),.13f,CANYON_STEEL);
     laundry(at(s*96.f,y+2.5f,z),at(s*102.6f,y+2.5f,z));
   }
 }
 void gatehouse(int s,float top,float e){
   float a=gate-.2f,b=60.1f,z=-e,front=z-2.06f,shade=skin(o.y<1500?canyon::CREAM:canyon::SLATE,15);
   float l=s>0?a:-b,r=s>0?b:-a,sign=s>0?l+.5f:r-2.6f;
   for(int k:{-1,1}){
     Plot cap{l,r,k*e-1.7f,k*e+1.7f};
     tiled(cap,.68f,top+1.15f,2.1f,.97f,CANYON_BRICK,shade);
     float x=s*52.f;
     m.seed=.61f;block(x-.17f,x+.17f,top+3.2f,top+4.1f,k*e-.17f,k*e+.17f,ALLOY);
     block(x-.27f,x+.27f,top+4,top+4.5f,k*e-.27f,k*e+.27f,BEACON);
   }
   float low=snapped(o.y+top-.2f,storey)-o.y-5*storey;
   facade(l+.5f,r-.4f,low,5,front,{canyon::HOME,1,canyon::TUNGSTEN,6,.8f,.5f,.6f},CANYON_BRICK,shade);
   m.seed=.4f;block(l,r,low-.4f,low+.05f,front-.35f,z+.2f,BRONZE);
   stacked(sign,top-10.6f,front-.28f,5,3,canyon::TUBES,o.y<1500?trade::VERMILION:trade::AMBER,int(d()*script::pictures));
   float y=top-1.05f,x0=s>0?porch+.6f:-seat,x1=s>0?seat:-porch-.6f;
   for(int k=0;k<6;k++){
     m.seed=.2f+.6f*d();
     block(mix(x0,x1,k/6.f),mix(x0,x1,(k+1)/6.f),y-.1f,y+.12f,-half+.1f,half-.1f,SPAN_DECK);
   }
   Plot patio{s>0?porch+.8f:-63.f,s>0?63.f:-porch-.8f,-half+.2f,-half+8.2f};
   terrace(patio,y+.1f,3);
   Town upstairs(*this);
   upstairs.base=y+.1f;
   float inner=s*67.f;
   upstairs.nursery({inner-4.6f,inner+4.6f,half-7.4f,half-1.2f});
   for(int k=0;k<3;k++){
     float x=s*(55.4f+3.6f*k),z=mix(-half+11.5f,half-3,k*.5f);
     m.seed=skin(canyon::JADE,18);block(x-1.6f,x+1.6f,y+.05f,y+.42f,z-1.7f,z+1.7f,CANYON_LEAF);
     tree(x,y+.3f,z,4.7f+.6f*d(),k==1?canyon::RUSSET:canyon::JADE);
   }
   hedge(s>0?porch+1:-76.f,s>0?76.f:-porch-1,y+.1f,-half+9.3f);
   for(int k=0;k<4;k++)folk(s*(54.f+3.6f*k+d()),y+.1f,mix(-half+9.9f,half-2,d()));
   yard(s,y+.1f);
   int lit=int((low+5*storey+4.6f)/storey);
   facade(s>0?60.3f:-97.f,s>0?97.f:-60.3f,low+(5-lit)*storey,lit,-half-.5f,{canyon::HOME,3,canyon::GASLIGHT,6,.9f,.6f,1.1f},CANYON_BRICK,skin(canyon::SLATE,17));
 }
 void hall(float eaves,float rise,float lantern){
   float skirt=half+.62f,shoulder=eaves+rise,sill=shoulder+.5f*rise,ridge=sill+.36f*rise;
   const float tiles[]={.21f,.97f,.86f};
   float tile=tiles[int(roundf(-o.z/267))/3%3];
   for(int s:{-1,1}){
     V low=at(-49,eaves-.03f,s*skirt),high=at(-49,shoulder,s*(lantern-.1f)),up=Y*.17f;
     for(int k=0;k<44;k++){
       float w=98.f/44;
       m.seed=tile+.06f*(d()-.5f);
       sheet(low+X*(w*k),high+X*(w*k),X*w,.3f,SPAN_ROOF);
     }
     for(int k=-5;k<=5;k++){
       V shift=X*(49+k*bay);
       paint();m.beam(low+shift+Y*.08f,high+shift+Y*.14f,.3f,SPAN_STEEL);
       if(k==5||s>0)continue;
       float x=(k+.5f)*bay;
       if(k%2)dormer(x,mix(-skirt,-lantern,.16f),eaves+.1f*rise,mix(-skirt,-lantern,.74f),tile);
       else for(int j=-1;j<=1;j++){
         V a=mix(low,high,.24f)+up+X*(49+x-.62f+1.5f*j),b=mix(low,high,.78f)+up+X*(49+x-.62f+1.5f*j);
         m.seed=.18f+.3f*d();sheet(a,b,X*1.24f,.35f,SPAN_GLASS);
       }
     }
     m.seed=.27f;block(-46,46,shoulder-.3f,sill,s*(lantern-.12f),s*(lantern+.02f),SPAN_GLASS);
     m.seed=skin(canyon::CHALK,22);
     for(int k=-20;k<=20;k++)block(k*2.2f-.12f,k*2.2f+.12f,shoulder-.2f,sill+.1f,s*lantern-.12f,s*lantern+.16f,CANYON_STEEL);
     for(int k=0;k<20;k++){
       m.seed=tile+.06f*(d()-.5f);
       sheet(at(-47.4f+4.74f*k,sill,s*(lantern+.7f)),at(-47.4f+4.74f*k,ridge,0),X*4.74f,.28f,SPAN_ROOF);
     }
     m.seed=.44f;block(-49,49,eaves-.35f,eaves+.06f,s*skirt-.2f,s*skirt+.2f,BRONZE);
     for(float x:{-49.f,49.f}){
       m.seed=.3f;
       V a=at(x,eaves-.2f,0);
       m.quad(a,a+Z*(s*skirt),at(x,shoulder,s*lantern),at(x,shoulder,0),SPAN_ROOF);
       m.seed=.3f;x*=46.f/49;
       m.quad(at(x,shoulder-.4f,0),at(x,shoulder-.4f,s*lantern),at(x,sill,s*lantern),at(x,ridge,0),SPAN_GLASS);
     }
   }
   m.seed=.52f;block(-47.6f,47.6f,ridge-.24f,ridge+.12f,-.2f,.2f,BRONZE);
   for(int k=-4;k<=4;k++){
     V p=at(k*bay+4.4f*(k%2),ridge+.05f,0);
     m.seed=skin(canyon::JADE,22);
     m.drum(p,.9f,.62f,.62f,CANYON_COPPER,10);m.drum(p+Y*.88f,.62f,1.02f,.12f,CANYON_COPPER,10);
   }
   hoarding(0,eaves-.1f,-skirt+.1f,6,5,o.y<1500?trade::AMBER:trade::VERMILION,d.choose(script::pictures));
 }
 void dormer(float x,float front,float y,float back,float tile){
   float r=1.7f,top=y+1.9f;
   m.seed=skin(canyon::CREAM,18);
   block(x-r,x+r,y-.4f,top,front+.1f,back,CANYON_BRICK);
   m.seed=.2f+.3f*d();block(x-r+.35f,x+r-.35f,y+.25f,top-.2f,front+.04f,front+.2f,SPAN_GLASS);
   for(int s:{-1,1}){
     m.seed=tile+.03f*s;
     sheet(at(x+s*(r+.4f),top-.2f,front-.4f),at(x,top+1.1f,front-.4f),Z*(back-front+.4f),.16f,SPAN_ROOF);
   }
   m.seed=skin(canyon::CREAM,18);
   m.tri(at(x-r,top-.05f,front+.12f),at(x+r,top-.05f,front+.12f),at(x,top+1.05f,front+.12f),CANYON_BRICK);
   lacquer();block(x-.08f,x+.08f,y-.1f,top+1.12f,front+.02f,front+.14f,CANYON_STEEL);
 }
 void arcade(float g,float outer,float low,float head){
   const U dyes[]={canyon::RUSSET,canyon::OCHRE,canyon::JADE,canyon::SLATE},hues[]={trade::VERMILION,trade::TEAL,trade::AMBER,trade::LEAFGREEN};
   float middle=mix(walk,head,.5f);
   for(int k=-10;k<10;k++){
     float x=(k+.5f)*4.4f;
     awning(x-1.95f,x+1.95f,middle-.3f,-g+.06f,-1.25f,dyes[(k+12+k/3)%4]);
     if(k%2)for(int j=0;j<3;j++)clump(at(x-1.3f+1.3f*j,middle+.95f,-g-.12f),.42f+.2f*d(),j==1&&k%4?canyon::RUSSET:canyon::JADE);
     else crates(x-1.6f,x+1.4f,walk,-g-1,2);
   }
   for(int k=-5;k<=5;k++){
     if(!k)continue;
     float x=k*bay,top=head-.5f;
     iron();block(x-.95f,x+.95f,top-.1f,top+.06f,-outer-.5f,-outer+.55f,CANYON_STEEL);
     U pick=U(k+9)%4;
     V a=at(x-.75f,top-.06f,-outer-.42f),b=a+X*1.5f,fall=Y*-4.6f;
     cloth(dyes[pick]);
     m.quad(a,b,b+fall,a+fall,CANYON_FABRIC);
     m.tri(a+fall,b+fall,a+fall+X*.75f-Y*.8f,CANYON_FABRIC);
     float size=canyon::glyph(3);
     plate(snapped(x-.5f*size,size),level(top-2.1f,3),-outer-.42f,3,1,1,canyon::PAINTED|canyon::PICTURE,hues[pick],U(d.choose(script::pictures)));
   }
 }
 void palmhouse(float g){
   float spring=4.9f,lift=fminf(3.8f,.74f*g);
   auto rim=[&](int j,float x,float out){float a=PI*j/8;return at(x,spring+(lift+out)*sinf(a),-(g+out)*cosf(a));};
   for(int k=-10;k<=10;k++){
     float x=k*4.4f;
     m.seed=skin(canyon::CHALK,25);
     for(int j=0;j<8;j++){
       m.beam(rim(j,x,.04f),rim(j+1,x,.04f),k%2?.15f:.3f,CANYON_STEEL);
       if(k<10){V run=X*4.4f;m.quad(rim(j,x,0),rim(j,x,0)+run,rim(j+1,x,0)+run,rim(j+1,x,0),PANE);}
     }
     for(int s:{-1,1}){
       block(x-.13f,x+.13f,walk,spring,s*g-.16f,s*g+.16f,CANYON_STEEL);
       if(k<10)m.panel(at(x+2.2f,.5f*(walk+spring)+.1f,s*g),X*2.2f,Y*(.5f*(spring-walk)-.05f),PANE);
     }
   }
   m.seed=skin(canyon::CHALK,25);
   for(int j=2;j<8;j+=2)m.beam(rim(j,-45,.06f),rim(j,45,.06f),j==4?.42f:.2f,CANYON_STEEL);
   for(int s:{-1,1}){
     m.seed=skin(canyon::CHALK,25);block(-45,45,spring-.3f,spring+.14f,s*g-.24f,s*g+.24f,CANYON_STEEL);
     m.seed=skin(canyon::RUSSET,20,7);block(-45,45,walk-.05f,walk+.6f,s*g-.2f,s*g+.2f,CANYON_BRICK);
     m.seed=.3f;block(s*43.9f,s*44.1f,walk-.02f,spring,-g,g,SPAN_ROOM);
     for(int j=0;j<8;j++)m.tri(at(s*44.f,spring-.02f,0),rim(j,s*44.f,.03f),rim(j+1,s*44.f,.03f),PANE);
   }
   const U blossom[]={canyon::JADE,canyon::JADE,canyon::RUSSET,canyon::JADE,canyon::CHALK};
   for(int k=0;k<11;k++){
     float x=-40+8*k+1.5f*(d()-.5f),z=(k%2?.36f:-.36f)*g;
     m.seed=skin(canyon::CREAM,26,7);block(x-2.3f,x+2.3f,walk-.03f,walk+.5f,z-1.2f,z+1.2f,CANYON_CONCRETE);
     tree(x,walk+.45f,z,5.4f+1.2f*d(),blossom[d.choose(5)]);
     for(int j=0;j<4;j++)clump(at(x-1.8f+1.2f*j,walk+.8f,z+.7f*(d()-.5f)),.55f+.3f*d(),blossom[d.choose(5)]);
   }
   for(int k=-5;k<5;k++){
     float x=(k+.5f)*bay;
     V top=rim(4,x,0);
     m.beam(top,top-Y*2.1f,.07f,INK);bulb(canyon::TUNGSTEN);
     m.drum(top-Y*2.75f,.7f,.62f,.3f,CANYON_LAMP,10);
   }
   crowd(12,40,walk,-.8f*g,.8f*g);
 }
 void esplanade(int s,float g){
   float z=s*(g+1.9f),edge=s*(half-.95f);
   const U dyes[]={canyon::RUSSET,canyon::OCHRE,canyon::JADE,canyon::SLATE};
   for(int k=-4;k<=4;k++){
     float x=k*bay;
     if(k%2)tent(x,walk,z,fminf(3.4f,2*(half-.6f-fabsf(z))),dyes[(k+4)/2]);
     else{potted(x-1.7f,walk,z,3.6f+.7f*d());potted(x+1.8f,walk,z,2.2f,canyon::RUSSET);}
   }
   for(int k=-5;k<4;k++)bulbs(at((k+.5f)*bay,walk+3.72f,edge),at((k+1.5f)*bay,walk+3.72f,edge),.75f,1.3f,canyon::TUNGSTEN);
   crowd(s<0?20:8,43,walk,s*(g+2.9f),s*(half-1.3f));
   if(s<0)lettered(-7.8f,-1.75f,-half-1.16f,5,6,canyon::TUBES,trade::AMBER,d.choose(script::pictures));
 }

 void raise(Lot lot,Plot p,bool rear){
   switch(lot){
   case TEAHOUSE:return teahouse(p,rear?3:2);
   case BATHHOUSE:return bathhouse(p);
   case KITCHEN:return kitchen(p);
   case WORKSHOP:return workshop(p,rear?2:1);
   case NURSERY:return nursery(p);
   case LODGINGS:return lodgings(p,rear?3:2);
   default:return garden(p);
   }
 }
 void row(float front,float back,bool rear,int first){
   static const Lot street[]={KITCHEN,GARDEN,TEAHOUSE,WORKSHOP,NURSERY,LODGINGS,BATHHOUSE,GARDEN},
                    behind[]={LODGINGS,TEAHOUSE,WORKSHOP,LODGINGS,KITCHEN,TEAHOUSE,LODGINGS,WORKSHOP};
   static const float wide[lots]={12.4f,12.8f,10.8f,12.2f,10.4f,9.4f,7.4f};
   constexpr float reach=45;
   std::vector<Lot> plan;
   float sum=0;
   for(int k=first;sum<2*reach-4;k++){plan.push_back((rear?behind:street)[k%8]);sum+=wide[plan.back()];}
   float x=-reach,scale=2*reach/sum;
   for(Lot lot:plan){
     float w=scale*wide[lot];
     raise(lot,{x+.1f,x+w-.1f,front,back},rear);
     x+=w;
   }
 }
 void build(int first){
   float promenade=.2f*half,lane=fmaxf(4.4f,.32f*half),deep=fminf(9,.5f*(2*half-1.2f-promenade-lane));
   float front=-half+.4f+promenade,rear=half-.8f-deep;
   row(front,front+deep,false,first);
   row(rear,rear+deep,true,first+1);
   const U dyes[]={canyon::RUSSET,canyon::OCHRE,canyon::JADE,canyon::SLATE};
   float mid=.5f*(front+deep+rear),room=rear-front-deep;
   for(int k=-5;k<5;k++){
     float x=(k+.5f)*bay;
     if(k%2)tent(x,walk,mid,fminf(3.2f,room-1.6f),dyes[(k+5)%4]);
     else potted(x,walk-.02f,mid,2.6f);
   }
   crowd(22,43,walk,front+deep+.5f,rear-.5f);
   crowd(16,43,walk,-half+.8f,front-1.7f);
   for(int k=-4;k<=4;k++)lampPost(k*bay+1.7f,walk,-half+.75f,1);
 }
};
}
