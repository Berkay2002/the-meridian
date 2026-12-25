#pragma once
#include "canyon.h"

namespace vents {
using namespace canyon;
struct House{
 static constexpr float front=45.3f,half=5.5f,ledge=-12.4f,sill=-10.1f,head=-4.9f,eaves=-3.7f,reach=6.5f,porch=1.45f,flue=2.1f;
 Mesh& m;V mouth;float deep;Dice d;Parts f,g;Coat body,trim,flueCoat;

 static Coat pick(Dice& d,const Coat (&list)[4]){return list[d.choose(4)];}
 House(Mesh& mesh,V outlet,float wall,U key):m(mesh),mouth(outlet),deep(wall-front+.6f),d{hash32(key)},
   f(Kit{mesh,outlet.x>0?1:-1,Dice{hash32(key+31)},X*copysignf(front,outlet.x)+Y*outlet.y+Z*outlet.z,Z,X*-copysignf(1,outlet.x)}),
   g(Kit{mesh,outlet.x>0?1:-1,Dice{hash32(key+67)},X*copysignf(front,outlet.x)+Y*outlet.y+Z*(outlet.z-half),X*copysignf(1,outlet.x),-Z}),
   body(pick(d,{{CANYON_CONCRETE,LIME,15,4},{CANYON_CONCRETE,OCHRE,13,4},{CANYON_CONCRETE,CHALK,12,5},{CANYON_CONCRETE,SLATE,17,4}})),
   trim(pick(d,{{CANYON_STEEL,JADE,19,4},{CANYON_STEEL,OCHRE,15,4},{CANYON_STEEL,RUSSET,17,4},{CANYON_STEEL,SLATE,20,3}})),
   flueCoat(pick(d,{{CANYON_COPPER,RUSSET,17,4},{CANYON_STEEL,RUSSET,19,5},{CANYON_COPPER,JADE,15,4},{CANYON_STEEL,LIME,14,5}})){}

 float centre()const{return front-fabsf(mouth.x);}
 V axis(float y)const{return f.at(0,y,centre());}
 float washed(Coat c){return pack(Skin{6,Kit::phase(mouth.y+ledge,storey(6)),c.palette,c.tone,U(d.choose(32)),7});}
 void lamp(U hue,U level=7){m.seed=pack(Lattice{0,0,0,U(d.choose(32)),1,hue,level});}
 void rivets(Parts& p,float a0,float a1,float y0,float y1,float e,float pitch){
   int across=int((a1-a0)/pitch),up=int((y1-y0)/pitch);
   for(int k=0;k<=across;k++)for(float y:{y0,y1}){float a=mix(a0,a1,k/float(across));p.box(a-.06f,a+.06f,y-.06f,y+.06f,e-.06f,e+.06f,CANYON_STEEL);}
   for(int k=1;k<up;k++)for(float a:{a0,a1}){float y=mix(y0,y1,k/float(up));p.box(a-.06f,a+.06f,y-.06f,y+.06f,e-.06f,e+.06f,CANYON_STEEL);}
 }
 void streaks(Parts& p,float a0,float a1,float y,float drop,float e){
   for(float a=a0+.2f*d();a<a1-.3f;a+=.35f+.8f*d()){
     float w=.16f+.3f*d(),run=drop*(.4f+.6f*d());
     m.seed=p.plain({CANYON_CONCRETE,U(d()<.3f?RUSSET:SOOT),U(4+d.choose(7)),6});
     V l=p.at(a,y,e),r=p.at(a+w,y,e),foot=p.at(a+w*(.3f+.4f*d()),y-run,e);
     if(dot(cross(r-l,foot-l),p.n)>0)m.tri(l,r,foot,CANYON_CONCRETE);else m.tri(r,l,foot,CANYON_CONCRETE);
   }
 }
 void louvres(Parts& p,float a0,float a1,float y0,float y1){
   m.seed=pack(Lattice{1,Kit::phase(mouth.y+y0,storey(1)),3,U(d.choose(32)),PLANT,U(d()<.6f?GASLIGHT:MERCURY),4});
   p.plate(p.at(.5f*(a0+a1),.5f*(y0+y1),-.98f),p.u*(.5f*(a1-a0)),Y*(.5f*(y1-y0)),p.n,CANYON_ROOM);
   m.seed=p.plain(trim);
   for(float a:{a0,a1})p.box(a-.16f,a+.16f,y0-.16f,y1+.16f,-.3f,.2f,trim.mat);
   for(float y:{y0,y1})p.box(a0,a1,y-.16f,y+.16f,-.3f,.24f,trim.mat);
   float waist=mix(y0,y1,.42f);
   p.box(a0,a1,waist-.13f,waist+.13f,-.3f,.16f,trim.mat);
   m.seed=p.plain(trim.shade(4));
   rivets(p,a0,a1,y0,y1,.24f,.62f);
   int slats=std::max(4,int((y1-y0)/.47f));
   float rise=(y1-y0)/slats;
   for(int k=0;k<slats;k++){
     float y=y0+(k+.5f)*rise,tilt=d()<.07f?.05f:.24f;
     if(fabsf(y-waist)<.2f)continue;
     m.seed=p.plain(Coat{CANYON_STEEL,LIME,U(11+d.choose(8)),5});
     p.slab(p.at(.5f*(a0+a1),y,-.06f),p.u*(.5f*(a1-a0)-.14f),Y*(.5f*tilt)-p.n*.17f,unit(cross(p.u,Y*(.5f*tilt)-p.n*.17f))*.025f,CANYON_STEEL);
   }
   m.seed=p.plain(iron);
   if(a1-a0>1.7f)p.box(.5f*(a0+a1)-.05f,.5f*(a0+a1)+.05f,y0,y1,.1f,.2f,CANYON_STEEL);
 }
 void masonry(){
   m.seed=f.plain(body.shade(-5));
   f.box(1-half,half,ledge,eaves,-deep,-1,body.mat);
   m.seed=washed(body);
   f.box(-half,half,ledge,sill-.2f,-1.1f,0,body.mat);
   g.box(0,deep,ledge,sill-.2f,-1.1f,.03f,body.mat);
   for(float a:{-half+.38f,-2.72f,2.72f,half-.38f})f.box(a-.38f,a+.38f,sill-.3f,head+.3f,-1.1f,.12f,body.mat);
   g.box(.7f,deep-.6f,sill-.3f,-9.1f,-1.1f,.03f,body.mat);
   for(float a:{.38f,deep-.3f})g.box(a-.38f,a+.38f,sill-.3f,head+.3f,-1.1f,.12f,body.mat);
   m.seed=f.plain(body);
   f.box(-half,half,head+.1f,eaves,-1.1f,.06f,body.mat);
   g.box(0,deep,head+.1f,eaves,-1.1f,.09f,body.mat);
   f.box(-2.4f,2.4f,sill-.3f,head+.3f,-1.1f,-.5f,body.mat);
   f.cornice(-half,half,sill,.5f,body.shade(5));
   g.cornice(0,deep,sill,.5f,body.shade(5));
   f.cornice(-half,half,eaves+.1f,.95f,body.shade(4));
   g.cornice(0,deep,eaves+.1f,.95f,body.shade(4));
   m.seed=f.plain(iron);
   for(float a:{-half+.38f,-2.72f,2.72f,half-.38f})for(float y:{sill+.5f,head-.4f}){
     f.box(a-.5f,a+.5f,y-.13f,y+.13f,.1f,.2f,CANYON_STEEL);
     for(int s:{-1,1})f.box(a+.36f*s-.07f,a+.36f*s+.07f,y-.07f,y+.07f,.2f,.28f,CANYON_STEEL);
   }
 }
 void openings(){
   for(int s:{-1,1})louvres(f,s<0?-half+.92f:3.26f,s<0?-3.26f:half-.92f,sill+.2f,head);
   louvres(g,.92f,deep-.72f,-9.1f,head);
   for(int s:{-1,1})streaks(f,s<0?-half+.7f:3.1f,s<0?-3.1f:half-.7f,sill-.48f,1.6f,.03f);
   streaks(f,-2,2,sill-.48f,1.9f,.03f);
   streaks(g,.8f,deep-.7f,-9.27f,.7f,.05f);
 }
 void doorway(){
   float a=.95f,w=1.05f,high=2.15f;
   m.seed=g.plain(iron);
   g.box(a-.14f,a+w+.14f,ledge,ledge+high+.14f,0,.12f,CANYON_STEEL);
   m.seed=g.plain(trim.shade(3));
   g.box(a,a+w,ledge+.05f,ledge+high,.1f,.17f,CANYON_STEEL);
   lamp(TUNGSTEN,5);
   g.box(a+.3f,a+w-.3f,ledge+1.35f,ledge+1.8f,.16f,.19f,CANYON_LAMP);
   m.seed=g.plain(brass);
   g.box(a+.1f,a+.18f,ledge+.95f,ledge+1.2f,.17f,.27f,CANYON_COPPER);
   g.sconce(a+.5f*w,ledge+high+.35f,TUNGSTEN,.55f);
   m.seed=g.plain(iron);
   g.box(a+.5f*w-.04f,a+.5f*w+.04f,ledge+high+.6f,ledge+high+1,.5f,.58f,CANYON_STEEL);
 }
 void roof(){
   float over=.75f,back=-deep,low=eaves+.12f,rise=.28f*deep;
   V a=f.at(-half-over,low,over),b=f.at(half+over,low,over),c=f.at(half+over,low+rise,back),e=f.at(-half-over,low+rise,back),drop=Y*.26f;
   Coat sheet=verdigris.shade(int(d.choose(7))-3);
   m.seed=f.plain(sheet);
   auto lay=[&](V p,V q,V r,V s,V out){if(dot(cross(q-p,r-p),out)>0)m.quad(p,q,r,s,sheet.mat);else m.quad(s,r,q,p,sheet.mat);};
   lay(a,b,c,e,Y);lay(a,b,b-drop,a-drop,f.n);lay(a,e,e-drop,a-drop,g.n);lay(a-drop,b-drop,c-drop,e-drop,-Y);
   m.tri(a-drop,e-drop,f.at(-half-over,low-.26f,back),sheet.mat);
   m.seed=f.plain(sheet.shade(4));
   for(float x=-half-over+.1f;x<half+over;x+=1.02f)
     if(fabsf(x)>flue+.35f)f.bar(f.at(x,low+.04f,over),f.at(x,low+rise+.04f,back),.11f,.16f,sheet.mat);
     else f.bar(f.at(x,low+.04f,over),f.at(x,low+.04f+rise*.02f,over-.1f),.11f,.16f,sheet.mat);
   m.seed=f.plain(zinc);
   f.pipe(f.at(-half-over,low-.12f,over+.12f),f.at(half+over,low-.12f,over+.12f),.15f,CANYON_STEEL,8);
   for(int s:{-1,1}){
     V foot=f.at(4.35f*s,low+.4f,-1.9f);
     m.seed=f.plain(zinc.shade(4*s));
     m.drum(foot,1.35f,.5f,.46f,CANYON_STEEL,12);
     m.seed=f.plain(rust);
     m.drum(foot+Y*1.2f,.16f,.62f,.62f,CANYON_STEEL,12);
     m.drum(foot+Y*1.55f,.42f,.92f,.16f,CANYON_STEEL,12);
     for(int k=0;k<4;k++){float t=(k+.5f)*PI/2;V r=v(cosf(t),0,sinf(t))*.42f;f.bar(foot+r+Y*1.3f,foot+r+Y*1.6f,.09f,CANYON_STEEL);}
   }
 }
 void stack(){
   Coat sooty{CANYON_STEEL,SOOT,7,6};
   auto shell=[&](float y0,float y1,float r0,float r1,Coat c){m.seed=f.plain(c);f.pipe(axis(y0),axis(y1),r0,c.mat,20,r1);};
   auto flange=[&](float y,float r,float w,Coat c){
     m.seed=f.plain(c);
     f.ring(axis(y),Y,r+.24f,w,c.mat,20);
     m.seed=f.plain(iron);
     for(int k=0;k<20;k++){
       float t=(k+.5f)*PI/10;V out=v(cosf(t),0,sinf(t));
       if(!f.hidden(out,axis(y)))f.slab(axis(y)+out*(r+.13f)+Y*(.5f*w+.05f),X*.08f,Y*.06f,Z*.08f,CANYON_STEEL);
     }
   };
   shell(-10.7f,-9.3f,.95f,flue,flueCoat.shade(-3));
   shell(-9.3f,-6.6f,flue,flue,flueCoat);
   shell(-6.6f,-3.9f,flue,flue+.08f,flueCoat.shade(3));
   shell(-3.9f,-1.9f,flue+.08f,flue+.16f,flueCoat.shade(-4));
   shell(-1.9f,-.42f,flue+.16f,flue+.3f,sooty);
   for(float y:{-9.3f,-6.6f,-3.05f})flange(y,flue+.05f,.17f,trim);
   m.seed=f.plain(brass);
   m.drum(mouth-Y*1.02f,.5f,flue+.42f,flue+.62f,CANYON_COPPER,20);
   m.seed=f.plain(sooty);
   m.drum(mouth-Y*.52f,.5f,flue+.62f,flue+.44f,CANYON_STEEL,20);
   m.seed=.2f;
   m.drum(mouth-Y*.1f,.09f,flue+.2f,flue+.2f,INK,20);
   m.seed=f.plain(rust);
   for(int k=-2;k<=2;k++){
     float a=.85f*k,w=sqrtf(fmaxf(0,(flue+.3f)*(flue+.3f)-a*a));
     m.box(mouth+Z*a+Y*.07f,v(2*w,.24f,.1f),CANYON_STEEL);
   }
   m.seed=f.plain(iron);
   f.box(-.8f,.8f,-11.3f,-10.5f,-1,centre()+1.15f,CANYON_STEEL);
   for(float y:{-8.4f,-5.4f})for(int s:{-1,1})
     f.bar(f.at(2.75f*s,y,.05f),f.at(1.5f*s,y,centre()+1.55f),.2f,.3f,CANYON_STEEL);
   float skin=centre()+flue;
   m.seed=f.plain(iron);
   f.box(-.62f,.62f,-8.75f,-7.35f,skin-.35f,skin+.1f,CANYON_STEEL);
   m.seed=f.plain(trim.shade(5));
   f.box(-.48f,.48f,-8.6f,-7.5f,skin+.08f,skin+.17f,CANYON_STEEL);
   m.seed=f.plain(brass);
   for(float y:{-8.35f,-7.75f})f.box(.3f,.62f,y-.06f,y+.06f,skin+.15f,skin+.25f,CANYON_COPPER);
 }
 void gallery(){
   m.seed=f.plain(flags.shade(-3));
   f.box(-reach,half+1,ledge-.12f,ledge,-deep,porch,CANYON_STEEL);
   m.seed=f.plain(trim);
   f.box(-reach,half+1,ledge-.42f,ledge+.09f,porch,porch+.1f,trim.mat);
   g.box(-porch,deep,ledge-.42f,ledge+.09f,reach-half,reach-half+.1f,trim.mat);
   m.seed=f.plain(iron);
   for(float a:{-half+.38f,-2.72f,2.72f,half-.38f}){
     f.box(a-.12f,a+.12f,ledge-.4f,ledge-.1f,-deep,porch,CANYON_STEEL);
     f.bar(f.at(a,ledge-.3f,porch-.25f),f.at(a,ledge-2.2f,-deep+.3f),.26f,.34f,CANYON_STEEL);
     f.box(a-.3f,a+.3f,ledge-2.7f,ledge-1.6f,-deep,-deep+.75f,CANYON_STEEL);
   }
   Coat guard{CANYON_STEEL,OCHRE,21,3};
   f.rail(f.at(-reach,ledge,porch-.03f),f.at(half+1,ledge,porch-.03f),BARS,guard);
   g.rail(g.at(-porch,ledge,reach-half-.05f),g.at(deep-.7f,ledge,reach-half-.05f),BARS,guard);
   f.ladder(half-.38f,ledge,eaves+1,.42f);
   for(int s:{-1,1}){
     float z=mouth.z+3.98f*s,snap=4.2f*(floorf(z/4.2f)+.5f)-mouth.z;
     m.seed=f.plain(iron);
     f.box(snap-.24f,snap+.24f,ledge,ledge+.16f,.5f,.95f,CANYON_STEEL);
     lamp(GASLIGHT);
     f.box(snap-.17f,snap+.17f,ledge+.15f,ledge+.23f,.56f,.89f,CANYON_LAMP);
   }
 }
 void underslung(float drop,float e,float r,Coat c){
   float y=ledge+drop,from=-reach+.1f,to=half+.9f;
   m.seed=f.plain(c);
   f.pipe(f.at(from,y,e),f.at(to,y,e),r,c.mat,16);
   m.seed=f.plain(iron);
   for(float a:{from+.07f,to-.07f})f.ring(f.at(a,y,e),Z,r*1.45f,.16f,CANYON_STEEL,16);
   for(int k=0;k<5;k++){
     float a=mix(from,to,(k+.5f)/5);
     f.ring(f.at(a,y,e),Z,r*1.24f+.03f,.2f,CANYON_STEEL,16);
     f.box(a-.07f,a+.07f,y,ledge-.1f,e-.07f,e+.07f,CANYON_STEEL);
   }
   m.seed=f.plain({CANYON_STEEL,OCHRE,24,2});
   f.ring(f.at(mix(from,to,.4f),y,e),Z,r*1.04f+.02f,.7f,CANYON_STEEL,16);
 }
 void plumbing(){
   underslung(-.95f,-.25f,.34f,Coat{CANYON_STEEL,U(d()<.5f?RUSSET:LIME),18,5});
   underslung(-.72f,.62f,.17f,zinc);
   const float site[]={-half-.28f,half-1.35f};
   for(int k=0;k<2;k++){
     float a=site[k],r=k?.17f:.24f,e=k?.38f:.3f,top=-2.15f-.5f*k;
     Coat own=k?zinc:Coat{CANYON_STEEL,OCHRE,17,5};
     V foot=f.at(a,ledge+.1f,e),knee=f.at(a,top,e),in=axis(top);
     V along=unit(in-knee),stop=in-along*(flue+.05f);
     m.seed=f.plain(own);
     f.pipe(foot,knee,r,own.mat,10);f.pipe(knee,stop,r,own.mat,10);
     m.seed=f.plain(own.shade(-3));
     f.ring(knee,Y,1.35f*r,2.5f*r,own.mat,10);
     m.seed=f.plain(iron);
     f.ring(stop,along,1.9f*r,.14f,CANYON_STEEL,10);
     for(float y:{ledge+.35f,-10.2f,-7.6f,-5.f}){
       f.ring(f.at(a,y,e),Y,1.5f*r,.14f,CANYON_STEEL,10);
       f.box(a-.07f,a+.07f,y-.32f,y-.2f,-.1f,e+r,CANYON_STEEL);
     }
     m.seed=f.plain({CANYON_STEEL,RUSSET,31,1});
     V wheel=f.at(a,-10.9f,e+r+.28f);
     f.ring(wheel,f.n,.36f,.07f,CANYON_STEEL,12);
     m.seed=f.plain(brass);
     f.bar(f.at(a,-10.9f,e),wheel+f.n*.06f,.1f,CANYON_COPPER);
   }
   m.seed=g.plain(zinc);
   g.box(deep-2.05f,deep-1.15f,ledge+.7f,ledge+2.2f,-.05f,.42f,CANYON_STEEL);
   m.seed=g.plain(iron);
   for(float a:{deep-1.85f,deep-1.4f})g.box(a-.05f,a+.05f,ledge+2.15f,-9.3f,.02f,.12f,CANYON_STEEL);
 }
 void signals(){
   m.seed=f.plain(iron);
   for(int s:{-1,1}){
     V arm=mouth+f.n*1.75f+Z*(1.95f*s)-Y*.62f;
     f.bar(arm,arm+f.n*.78f+Z*(.78f*s),.12f,CANYON_STEEL);
     f.lantern(arm+f.n*.55f+Z*(.55f*s)+Y*.2f,GASLIGHT,.36f);
     m.seed=f.plain(iron);
     m.box(arm+f.n*.55f+Z*(.55f*s)+Y*.29f,v(.05f,.4f,.05f),CANYON_STEEL);
   }
   V foot=f.at(half-.1f,eaves+.3f,-.35f);
   f.bar(foot,foot+Y*4.1f,.13f,CANYON_STEEL);
   for(float y:{1.6f,2.9f})f.bar(foot+Y*y-Z*.45f,foot+Y*y+Z*.45f,.08f,CANYON_STEEL);
   m.box(foot+Y*4.12f,v(.42f,.08f,.42f),INK);
   m.box(foot+Y*4.62f,v(.42f,.08f,.42f),INK);
   m.seed=.61f;
   m.box(foot+Y*4.37f,v(.24f,.42f,.24f),BEACON);
   for(int s:{-1,1})f.strip(s<0?-half+1.1f:3.4f,s<0?-3.4f:half-1.1f,head+.42f,.42f,GASLIGHT);
 }
 void build(){
   masonry();openings();doorway();roof();stack();gallery();plumbing();signals();
 }
};
inline float wallBehind(V outlet){
 for(const Site& a:sites)if((a.side>0)==(outlet.x>0)&&outlet.z>a.z0&&outlet.z<a.z1)return a.x;
 throw std::runtime_error("A steam outlet has no wall behind it");
}
inline void house(Mesh& m,int k){
 V p=steamOutlet(k);
 House(m,p,wallBehind(p),U(4243+97*k)).build();
}
inline void houses(Mesh& m){
 for(int k=0;k<7;k++)house(m,k);
}
}
