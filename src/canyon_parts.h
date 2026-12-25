#pragma once
#include "canyon_kit.h"
#include "trade_layout.h"

namespace canyon {
constexpr Coat iron{CANYON_STEEL,SOOT,9,3},zinc{CANYON_STEEL,LIME,15,3},verdigris{CANYON_COPPER,JADE,15,4},
               brass{CANYON_COPPER,OCHRE,17,2},rust{CANYON_STEEL,RUSSET,13,5},flags{CANYON_CONCRETE,LIME,13,3};
enum Guard{BARS,PANEL,HEDGE,GLAZED};

struct Parts:Kit {
 explicit Parts(Kit k):Kit(k){}
 float some(float a,float b){return mix(a,b,d());}
 Parts with(V origin,V run,V out)const{return Parts(face(origin,run,out));}

 void figure(V p,float h=1.72f){
   float prior=m.seed;m.seed=d();
   auto part=[&](float y,float rise,float r,float top,U mat){m.drum(p+Y*(y*h),rise*h,r*h,top*h,mat,5,.7f,1);};
   part(.02f,.36f,.075f,.11f,INK);part(.33f,.49f,.145f,.125f,CLOTH);part(.83f,.16f,.052f,.06f,SKIN);
   m.seed=prior;
 }
 void crowd(float a0,float a1,float y,float e0,float e1,float each){
   if(fine(a0,a1,y)>.4f)return;
   for(float a=a0+each*d();a<a1;a+=each*(.4f+1.2f*d())){
     V p=at(a,y,some(e0,e1));
     figure(p,some(1.52f,1.88f));
     if(d()<.38f)figure(p+u*some(.45f,.8f)+n*some(-.4f,.4f),some(1.5f,1.85f));
   }
 }
 void bush(V c,float r,int leaves){
   m.seed=plain({CANYON_LEAF,U(d.choose(8)),U(6+d.choose(20)),2});
   float seen=sight().at(c);
   int rows=seen<.17f?2:1,around=rows==2?5:4;
   V rim[2][5];
   for(int j=0;j<rows;j++)for(int k=0;k<around;k++){
     float up=PI*((j+1.f)/(rows+1)-.5f),turn=2*PI*(k+.5f*(j%2)+.6f*d())/around,reach=r*some(.55f,1.05f);
     rim[j][k]=c+Y*(.12f*r)+v(cosf(up)*cosf(turn),.85f*sinf(up),cosf(up)*sinf(turn))*reach;
   }
   for(int k=0;k<around;k++){
     int next=(k+1)%around;
     m.tri(c-Y*(.4f*r),rim[0][k],rim[0][next],CANYON_LEAF);
     for(int j=0;j+1<rows;j++)m.quad(rim[j][k],rim[j][next],rim[j+1][next],rim[j+1][k],CANYON_LEAF);
     m.tri(rim[rows-1][k],rim[rows-1][next],c+Y*(.85f*r),CANYON_LEAF);
   }
 }
 void tree(V p,float h){
   float seen=sight().at(p),leaf=seen<.25f?.9f:seen<.45f?.55f:.36f;
   m.seed=plain({CANYON_WOOD,SOOT,9,3});
   V lean=v(d()-.5f,0,d()-.5f)*(.17f*h);
   m.beam(p,p+Y*(.52f*h)+lean,.055f*h,CANYON_WOOD);
   int limbs=4+d.choose(3);
   for(int k=0;k<limbs;k++){
     float turn=2*PI*(k+d()*.6f)/limbs;
     V tip=p+lean+v(cosf(turn),0,sinf(turn))*(h*some(.12f,.3f))+Y*(h*some(.52f,.92f));
     m.seed=.3f;
     bar(p+lean*.8f+Y*(.42f*h),tip,.024f*h,CANYON_WOOD);
     bush(tip,h*some(.21f,.31f),int(leaf*13));
   }
 }
 void planter(float a0,float a1,float y,float e0,float e1,float high=.55f){
   m.seed=plain({CANYON_CONCRETE,U(d.choose(6)),14,5});
   box(a0,a1,y,y+high,e0,e1,CANYON_CONCRETE);
   float scale=fine(a0,a1,y);
   if(scale>.6f){
     m.seed=plain({CANYON_LEAF,U(d.choose(8)),12,2});
     box(a0+.1f,a1-.1f,y+high,y+high+.6f,e0+.08f,e1-.08f,CANYON_LEAF);
     return;
   }
   float step=scale<.25f?.8f:1.5f;
   for(float a=a0+.3f;a<a1-.1f;a+=step)
     bush(at(a+.2f*d(),y+high+.1f,.5f*(e0+e1)+.1f*d()),step*some(.72f,1.25f),scale<.25f?7:4);
 }
 void lantern(V p,U hue,float s=.34f){
   m.seed=plain(iron);
   V x=u*s,z=n*s;
   slab(p+Y*(.62f*s),x*.72f,Y*(.13f*s),z*.72f,CANYON_STEEL);
   m.seed=pack(Lattice{0,0,0,U(d.choose(32)),0,hue,7});
   slab(p,x*.5f,Y*(.5f*s),z*.5f,CANYON_LAMP);
 }
 void sconce(float a,float y,U hue,float reach=.8f){
   m.seed=plain(iron);
   bar(at(a,y+.5f,-.05f),at(a,y+.62f,reach),.07f,CANYON_STEEL);
   lantern(at(a,y+.2f,reach),hue,.4f);
 }
 void strip(float a0,float a1,float y,float e,U hue){
   m.seed=plain(iron);
   box(a0-.1f,a1+.1f,y,y+.16f,e-.16f,e+.16f,CANYON_STEEL);
   m.seed=pack(Lattice{0,0,0,U(d.choose(32)),1,hue,6});
   box(a0,a1,y-.12f,y,e-.1f,e+.1f,CANYON_LAMP);
 }
 void rail(V p,V q,Guard kind,Coat c=iron,float high=1.08f){
   float run=len(q-p),scale=fminf(sight().at(p),fminf(sight().at(q),sight().at((p+q)*.5f)));
   V t=unit(q-p);
   if(kind==HEDGE)kind=BARS;
   m.seed=plain(c);
   if(kind==PANEL){
     V x=cross(t,Y);
     slab((p+q)*.5f+Y*(.46f*high),t*(.5f*run),Y*(.43f*high),x*.04f,c.mat);
     bar(p+Y*high,q+Y*high,.13f,.09f,c.mat);
     return;
   }
   if(scale>.75f){bar(p+Y*high,q+Y*high,.13f,.13f,c.mat);return;}
   bar(p+Y*high,q+Y*high,.075f,.07f,c.mat);
   bar(p+Y*(.12f*high),q+Y*(.12f*high),.05f,.06f,c.mat);
   if(kind==GLAZED)return;
   if(scale<.3f)bar(p+Y*(.56f*high),q+Y*(.56f*high),.045f,.045f,c.mat);
   float pitch=scale<.16f?.8f:scale<.26f?1.6f:4.8f;
   int posts=std::max(1,int(run/pitch));
   for(int k=0;k<=posts;k++){
     V a=mix(p,q,float(k)/posts);
     bar(a,a+Y*high,.055f,c.mat);
   }
 }
 void cloths(V p,V q){
   cable(p,q,.17f,.028f,5);
   float run=len(q-p);V t=unit(q-p),out=unit(cross(t,Y));
   for(float s=.25f+.3f*d();s<run-.4f;){
     float w=some(.35f,1.05f),h=some(.45f,1.25f),r=(s+.5f*w)/run;
     if(s+w>run-.15f)break;
     V top=mix(p,q,r)-Y*(.68f*r*(1-r)+.03f);
     m.seed=plain({CANYON_FABRIC,U(d.choose(8)),U(8+d.choose(22)),1});
     V lean=out*some(-.14f,.14f)*h;
     m.quad(top-t*(.5f*w),top+t*(.5f*w),top+t*(.47f*w)-Y*h+lean,top-t*(.49f*w)-Y*(h*some(.92f,1.f))+lean,CANYON_FABRIC);
     s+=w+some(.06f,.5f);
   }
 }
 void belongings(float l,float r,float y,float deep){
   Parts own=*this;
   own.d=Dice{hash32(d.s+U(int(y*8)*37+int(l*8)))};
   static const U dyes[]={RUSSET,OCHRE,JADE,SLATE,CREAM,RUSSET,JADE};
   float a=own.some(l+.6f,fmaxf(l+.7f,r-1.4f)),keep=own.d();
   if(keep<.34f){
     m.seed=plain({CANYON_FABRIC,dyes[own.d.choose(7)],U(22+own.d.choose(8)),1});
     float wide=own.some(.8f,1.35f),drop=own.some(.75f,1.05f);
     m.quad(at(a,y+1.13f,deep-.12f),at(a+wide,y+1.13f,deep-.12f),at(a+wide,y+1.14f,deep+.09f),at(a,y+1.14f,deep+.09f),CANYON_FABRIC);
     m.quad(at(a,y+1.14f,deep+.09f),at(a+wide,y+1.14f,deep+.09f),at(a+wide,y+1.14f-drop,deep+.11f),at(a,y+1.14f-drop,deep+.11f),CANYON_FABRIC);
   }else if(keep<.52f)own.awning(.5f*(l+r),y+2.75f,r-l,deep+.25f,U(own.d.choose(8)));
   else if(keep<.68f&&fine(l,r,y)<.27f){
     m.seed=plain({CANYON_WOOD,U(own.d.choose(8)),17,2});
     box(a-.45f,a+.45f,y+.66f,y+.76f,.3f*deep,.8f*deep,CANYON_WOOD);
     box(a-.06f,a+.06f,y,y+.7f,.5f*deep,.6f*deep,CANYON_WOOD);
     own.figure(at(a+.75f,y,.55f*deep),1.45f);
   }
   if(fine(l,r,y)<.27f&&own.d()<.36f){
     m.seed=pack(Lattice{0,0,0,U(own.d.choose(32)),1,U(own.d()<.6f?GASLIGHT:TUNGSTEN),7});
     slab(at(.5f*(l+r),y+2.3f,.6f*deep),u*.21f,Y*.27f,n*.21f,CANYON_LAMP);
     cable(at(.5f*(l+r),y+2.9f,0),at(.5f*(l+r),y+2.55f,.6f*deep),.02f,.05f,1);
   }
 }
 void balcony(float a,float y,float w,float deep,Guard kind,Coat c,bool lived=true){
   float l=a-.5f*w,r=a+.5f*w,scale=fine(a,y);
   if(!clear(l,r,y-1,y+2.2f))return;
   m.seed=plain(flags);
   box(l,r,y-.2f,y,-.1f,deep,CANYON_CONCRETE);
   m.seed=plain(c);
   box(l-.03f,r+.03f,y-.27f,y-.02f,deep,deep+.06f,c.mat);
   if(scale<.4f)for(float s:{l+.2f,r-.2f})bar(at(s,y-.95f,0),at(s,y-.24f,deep*.86f),.1f,c.mat);
   V a0=at(l,y,0),a1=at(l,y,deep),a2=at(r,y,deep),a3=at(r,y,0);
   rail(a0,a1,kind,c);rail(a1,a2,kind,c);if(scale<.4f)rail(a2,a3,kind,c);
   if(!lived||scale>.5f)return;
   belongings(l,r,y,deep);
   float use=d();
   if(use<.34f)planter(l+.1f,r-.1f,y+.62f,deep+.02f,deep+.36f,.24f);
   else if(use<.56f)cloths(at(l+.1f,y+1.95f,deep*.8f),at(r-.1f,y+1.95f,deep*.8f));
   else if(use<.68f)figure(at(some(l+.4f,r-.4f),y,deep*.55f),some(1.55f,1.82f));
   if(d()<.3f)bush(at(d()<.5f?l+.35f:r-.35f,y+.55f,deep*.6f),.6f,10);
 }
 void awning(float a,float y,float w,float deep,U palette){
   static const U dyes[]={RUSSET,SLATE,OCHRE,JADE,SOOT,RUSSET,JADE,SLATE};
   m.seed=plain({CANYON_FABRIC,dyes[palette&7],U(d.choose(9)),2});
   V l=at(a-.5f*w,y,0),r=at(a+.5f*w,y,0),drop=n*deep-Y*(.42f*deep);
   m.quad(l,r,r+drop,l+drop,CANYON_FABRIC);
   m.quad(l+drop,r+drop,r+drop-Y*.28f,l+drop-Y*.28f,CANYON_FABRIC);
   m.tri(l,l+drop,l-Y*(.42f*deep),CANYON_FABRIC);
   if(fine(a,y)>.2f)return;
   m.seed=plain(iron);
   for(V p:{l,r})bar(p-Y*(.72f*deep),p+drop,.06f,CANYON_STEEL);
 }
 void cooler(float a,float y,float e=0){
   m.seed=plain({CANYON_STEEL,U(d()<.5f?CREAM:LIME),U(9+d.choose(14)),5});
   box(a-.45f,a+.45f,y,y+.68f,e+.1f,e+.52f,CANYON_STEEL);
   m.seed=plain(iron);
   if(fine(a,y)<.3f)disc(at(a-.1f,y+.34f,e+.53f),n,.25f,CANYON_STEEL,9);
   box(a-.4f,a-.32f,y-.3f,y,e,e+.48f,CANYON_STEEL);
 }
 void pipes(float a,float y0,float y1,int count,float girth,Coat c){
   float scale=fine(a,a,.5f*(y0+y1));
   for(int k=0;k<count;k++){
     float r=girth*(k?some(.35f,.75f):1.f);
     Coat own=d()<.35f?Coat{CANYON_STEEL,U(d.choose(8)),U(8+d.choose(12)),4}:c;
     float seed=plain(own);
     m.seed=seed;
     pipe(at(a,y0,r+.18f),at(a,y1,r+.18f),r,own.mat,r>.5f?14:r>.22f?10:7);
     if(r>.4f*scale)for(float y=y0+some(1,4);y<y1;y+=some(4.5f,9.5f)){
       m.seed=plain(iron);
       ring(at(a,y,r+.18f),Y,r*1.16f+.03f,.14f+.2f*r,CANYON_STEEL,r>.5f?14:9);
       box(a-.8f*r,a+.8f*r,y-.07f,y+.07f,-.02f,.2f,CANYON_STEEL);
     }
     a+=2.3f*r+.16f+.2f*d();
   }
 }
 void mains(float a0,float a1,float y,float e,float r,Coat c){
   m.seed=plain(c);
   pipe(at(a0,y,e),at(a1,y,e),r,c.mat,r>.8f?18:12);
   for(float a=a0+some(1,4);a<a1;a+=some(5.2f,7.4f)){
     m.seed=plain(iron);
     ring(at(a,y,e),u,r*1.13f+.04f,.24f+.16f*r,CANYON_STEEL,r>.8f?18:12);
     if(int(a)%3==0){
       static const U codes[]={OCHRE,RUSSET,JADE,CREAM};
       for(int k:{0,1}){
         m.seed=plain({CANYON_STEEL,codes[(int(r*16)+k*2)&3],26,1});
         pipe(at(a+.9f+1.1f*k,y,e),at(a+1.75f+1.1f*k,y,e),r*1.03f+.02f,CANYON_STEEL,r>.8f?18:12);
       }
     }
     if(fine(a,y)<.7f){
       bar(at(a+.4f,y-r*1.1f,e),at(a+.4f,y-r*1.1f-1.1f*(e+.4f),-.1f),.2f+.09f*r,CANYON_STEEL);
       box(a+.24f,a+.56f,y-r*1.25f,y-r*.8f,-.1f,e+r*.7f,CANYON_STEEL);
     }
   }
 }
 void duct(float a,float y0,float y1,float w,Coat c){
   float deep=.62f*w;
   m.seed=plain(c);
   box(a-.5f*w,a+.5f*w,y0,y1,.12f,.12f+deep,c.mat);
   box(a-.62f*w,a+.62f*w,y1-.2f,y1+.85f*w,-.1f,.3f+deep,c.mat);
   if(fine(a,.5f*(y0+y1))<.6f)for(float y=y0+1.5f;y<y1;y+=some(2.4f,3.6f)){
     m.seed=plain(iron);
     box(a-.55f*w,a+.55f*w,y,y+.12f,.06f,.18f+deep,CANYON_STEEL);
   }
 }
 void ladder(float a,float y0,float y1,float e=.3f){
   if(fine(a,.5f*(y0+y1))>.32f)return;
   m.seed=plain(iron);
   for(int s:{-1,1})box(a+s*.24f-.03f,a+s*.24f+.03f,y0,y1,e-.03f,e+.03f,CANYON_STEEL);
   for(float y=y0+.3f;y<y1;y+=.6f)box(a-.24f,a+.24f,y,y+.05f,e-.02f,e+.03f,CANYON_STEEL);
 }
 void flight(float a0,float a1,float y0,float y1,float e0,float e1,Coat c){
   m.seed=plain(c);
   float scale=fine(a0,a1,y0);
   V drop=Y*.12f;
   for(float e:{e0,e1})bar(at(a0,y0,e)-drop,at(a1,y1,e)-drop,.1f,.34f,c.mat);
   if(scale<.2f){
     int steps=int((y1-y0)/.36f);
     for(int k=0;k<steps;k++){
       float t=(k+.5f)/steps,a=mix(a0,a1,t),y=mix(y0,y1,t),w=.55f*fabsf(a1-a0)/steps+.03f;
       box(a-w,a+w,y-.05f,y+.02f,e0,e1,c.mat);
     }
   }else m.quad(at(a0,y0,e0),at(a1,y1,e0),at(a1,y1,e1),at(a0,y0,e1),c.mat);
   for(float h:{.55f,1.05f})if(h>1||scale<.4f)bar(at(a0,y0+h,e1),at(a1,y1+h,e1),.06f,c.mat);
   if(scale<.4f)for(int k=0;k<=5;k++){
     V p=mix(at(a0,y0,e1),at(a1,y1,e1),k/5.f);
     bar(p,p+Y*1.05f,.05f,c.mat);
   }
 }
 void stairs(float a,float y,int floors,float h,float run,float e0,float e1,Coat c){
   for(int j=0;j<floors;j++){
     float lo=y+j*h,l=a-.5f*run,r=a+.5f*run;
     bool up=j%2==0;
     flight(up?l:r,up?r:l,lo,lo+h,.5f*(e0+e1)*float(j%2)+e0*float(1-j%2),j%2?e1:.5f*(e0+e1),c);
     float edge=up?r:l-1.3f;
     m.seed=plain(c);
     box(edge,edge+1.3f,lo+h-.14f,lo+h,e0-.1f,e1,c.mat);
     rail(at(edge,lo+h,e1),at(edge+1.3f,lo+h,e1),BARS,c);
     if(j%2)rail(at(edge,lo+h,e0),at(edge,lo+h,e1),BARS,c);
     bar(at(edge+.65f,lo+h-1.6f,0),at(edge+.65f,lo+h-.1f,e1*.9f),.12f,c.mat);
   }
   m.seed=plain(c);
   for(float s:{a-.5f*run-1.2f,a+.5f*run+1.2f})box(s-.09f,s+.09f,y,y+floors*h,e1-.18f,e1,c.mat);
 }
 void tank(V p,float r,float h,Coat c,bool legs=true){
   float foot=legs?.55f*h:0;
   if(legs){
     m.seed=plain(iron);
     for(int k=0;k<4;k++){
       V q=v(k%2?1.f:-1.f,0,k/2?1.f:-1.f)*(.62f*r);
       bar(p+q*1.2f,p+q+Y*foot,.2f+.03f*r,CANYON_STEEL);
       V w=v(k%2?1.f:-1.f,0,k/2?-1.f:1.f)*(.62f*r);
       if(k==0||k==3)bar(p+q*1.1f+Y*(.1f*foot),p+w+Y*(.9f*foot),.09f,CANYON_STEEL);
     }
   }
   m.seed=plain(c);
   m.drum(p+Y*foot,h,r,r,c.mat,16);
   m.drum(p+Y*(foot+h),.3f*r,r*1.06f,.12f*r,c.mat,16);
   m.seed=plain(iron);
   for(float f:{.04f,.35f,.66f,.97f})ring(p+Y*(foot+f*h),Y,r*1.03f,.12f,CANYON_STEEL,16);
 }
 static U letter(float size){
   U k=0;
   while(k<7&&glyph(k+1)<=size+.01f)k++;
   return k;
 }
 static float lettering(V corner,V out,U k,U manner,U hue,U key){
   return pack(Sign{k,phase(corner.y,glyph(k)),manner,phase(along(corner,out),glyphWide(k,manner)),hue,key});
 }
 struct Brand{U manner,hue,key;};
 Brand brand(U light){
   static const U dyes[4][2]={{trade::AMBER,trade::CREAM},{trade::VERMILION,trade::AMBER},{trade::CREAM,trade::LEAFGREEN},{trade::TEAL,trade::ROSE}};
   int look=d.choose(8),key=d.choose(32);
   return {U(look<4?TUBES:look<6?LIGHTBOX:PAINTED),look==3?U(trade::VERMILION):look==0?U(trade::TEAL):dyes[light&3][look&1],U(key)};
 }
 static float snapped(float x,float cell){return roundf(x*32/cell)*cell/32;}
 void written(float a0,float y0,float e,V along,V out,U size,int across,int down,Brand b){
   float wide=glyphWide(size,b.manner)*across,tall=glyph(size)*down;
   V corner=at(a0,y0,e);
   m.seed=lettering(corner,out,size,b.manner,b.hue,b.key);
   plate(corner+along*(.5f*wide)+Y*(.5f*tall),along*(.5f*wide),Y*(.5f*tall),out,CANYON_SIGN);
 }
 Brand pictured(Brand b)const{b.manner|=PICTURE;b.key%=U(script::pictures);return b;}
 void blade(float a,float y0,float y1,float e0,float e1,U hue){
   U k=std::max(1u,letter((e1-e0)/slim));
   float s=glyph(k),emblem=glyph(k-1),gap=.1f*s;
   int letters=std::clamp(int((y1-y0-emblem)/s),2,6);
   y0=snapped(y0,s);e1=e0+slim*s;
   float crest=snapped(y0+letters*s+.6f*gap,emblem);
   y1=crest+emblem;
   if(!clear(a-1,a+1,y0-1,y1+1))return;
   float thick=.2f+.03f*s;
   m.seed=plain(iron);
   box(a-thick,a+thick,y0-gap,y1+gap,e0-gap,e1+gap,CANYON_STEEL);
   Brand b=brand(hue);
   written(a-thick-.03f,y0,e0,n,-u,k,1,letters,b);
   if(b.manner!=PAINTED)b.manner=b.manner==TUBES?LIGHTBOX:TUBES;
   written(a-thick-.03f,crest,e0+.5f*(slim*s-emblem),n,-u,k-1,1,1,pictured(b));
   m.seed=plain(iron);
   for(float y:{mix(y0,y1,.12f),mix(y0,y1,.88f)})box(a-.08f,a+.08f,y-.08f,y+.08f,-.2f,e0,CANYON_STEEL);
   bar(at(a,y1+1.1f,-.1f),at(a,y1+.1f,e0+.6f*s),.07f,CANYON_STEEL);
 }
 void board(float a0,float a1,float y0,float y1,float e,U hue){
   U k=letter(y1-y0);
   float s=glyph(k),cell=slim*s;
   bool emblem=a1-a0>s+1.9f*cell;
   int letters=std::clamp(int((a1-a0-(emblem?s:0))/cell),1,7);
   a0=snapped(a0,cell);y0=snapped(y0,s);y1=y0+s;
   a1=a0+letters*cell+(emblem?s:0);
   if(!clear(a0,a1,y0-1,y1+1))return;
   float gap=.1f*s;
   m.seed=plain(iron);
   box(a0-gap,a1+gap,y0-gap,y1+gap,e-.3f,e,CANYON_STEEL);
   Brand b=brand(hue);
   bool forward=dot(cross(n,Y),u)>0;
   written(emblem&&forward?a0+s:a0,y0,e+.03f,u,n,k,letters,1,b);
   if(emblem)written(forward?a0:a1-s,y0,e+.03f,u,n,k,1,1,pictured(b));
 }
 void crates(float a0,float a1,float y,float e0,float e1,int count){
   if(fine(a0,a1,y)>.7f)count/=2;
   for(int k=0;k<count;k++){
     float s=some(.7f,2.1f),a=some(a0,a1-s),e=some(e0,fmaxf(e0+.1f,e1-s)),h=s*some(.55f,.95f);
     Coat c=d()<.45f?Coat{CANYON_WOOD,U(d.choose(8)),U(9+d.choose(16)),2}:Coat{CANYON_STEEL,U(d.choose(8)),U(8+d.choose(16)),3};
     m.seed=plain(c);
     box(a,a+s*some(.9f,1.4f),y,y+h,e,e+s,c.mat);
     if(d()<.4f){m.seed=plain(c.shade(4));box(a+.1f,a+.8f*s,y+h,y+h+.6f*s,e+.1f,e+.8f*s,c.mat);}
   }
 }
 void hoist(float a,float y,float e0,float reach,float drop){
   if(!clear(a-1.4f,a+1.4f,y-drop-3.4f,y+3))return;
   m.seed=plain({CANYON_STEEL,OCHRE,15,4});
   bar(at(a,y,e0-2),at(a,y,reach),.34f,.52f,CANYON_STEEL);
   bar(at(a,y+2.6f,e0),at(a,y+.2f,e0+.72f*(reach-e0)),.16f,CANYON_STEEL);
   bar(at(a,y-2.1f,e0),at(a,y-.2f,e0+.5f*(reach-e0)),.2f,CANYON_STEEL);
   m.seed=plain(iron);
   float e=mix(e0,reach,.88f);
   box(a-.45f,a+.45f,y-.72f,y-.24f,e-.4f,e+.4f,CANYON_STEEL);
   for(int s:{-1,1})bar(at(a+.13f*s,y-.7f,e),at(a+.13f*s,y-drop,e),.05f,INK);
   box(a-.22f,a+.22f,y-drop-.5f,y-drop,e-.22f,e+.22f,CANYON_STEEL);
   if(d()<.7f){
     m.seed=plain({CANYON_WOOD,U(d.choose(8)),16,2});
     box(a-1,a+1,y-drop-3.1f,y-drop-1.6f,e-.8f,e+.8f,CANYON_WOOD);
     for(int s:{-1,1})bar(at(a,y-drop-.4f,e),at(a+.9f*s,y-drop-1.6f,e),.04f,INK);
   }
 }
 void aerials(V p,float h){
   m.seed=plain(iron);
   bar(p,p+Y*h,.1f,CANYON_STEEL);
   for(int k=0;k<4;k++){
     float y=h*(.55f+.13f*k),w=.12f*h*(1.2f-.2f*k);
     bar(p+Y*y-u*w,p+Y*y+u*w,.05f,CANYON_STEEL);
   }
   if(d()<.5f){
     m.seed=pack(Lattice{0,0,0,3,2,GASLIGHT,5});
     slab(p+Y*(h+.12f),u*.13f,Y*.16f,n*.13f,CANYON_LAMP);
   }
 }
};
}
