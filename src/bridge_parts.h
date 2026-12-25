#pragma once
#include "canyon_parts.h"

namespace crossings {
constexpr float seat=104,gate=47.5f,porch=52.4f,walk=.6f,storey=3.6f;
enum Coat{Oxide,Ivory,Teal};
enum Shape{Truss,Arch,Living};

inline void passer(Mesh& m,V p,float h,float stride,float turn){
 V ahead=v(sinf(turn),0,cosf(turn)),side=v(ahead.z,0,-ahead.x);
 m.drum(p+Y*(.36f*h),.27f*h,.135f*h,.105f*h,CLOTH,6);
 m.drum(p+Y*(.6f*h),.23f*h,.11f*h,.125f*h,CLOTH,6);
 m.drum(p+Y*(.82f*h),.18f*h,.05f*h,.063f*h,SKIN,6);
 for(int k:{-1,1}){
   V hip=p+side*(.055f*h*k)+Y*(.42f*h),hand=p+side*(.17f*h*k)+ahead*(-.55f*stride*h*k)+Y*(.47f*h);
   m.beam(hip,p+side*(.055f*h*k)+ahead*(stride*h*k),.078f*h,INK);
   m.beam(p+side*(.13f*h*k)+Y*(.8f*h),hand,.066f*h,CLOTH);
 }
}
struct Fittings{
 Mesh& m;V o;float half;Dice d;Coat coat;bool rich;
 V at(float x,float y,float z)const{return o+v(x,y,z);}
 void paint(Coat c){m.seed=(c+.07f+.86f*d())/3;}
 void paint(){paint(coat);}
 void block(float x0,float x1,float y0,float y1,float z0,float z1,U mat){
   m.box(at(.5f*(x0+x1),.5f*(y0+y1),.5f*(z0+z1)),v(fabsf(x1-x0),fabsf(y1-y0),fabsf(z1-z0)),mat);
 }
 void prism(const V (&a)[4],const V (&b)[4],U mat){
   for(int k=0;k<4;k++){int j=(k+1)%4;m.quad(a[k],a[j],b[j],b[k],mat);}
   m.quad(a[3],a[2],a[1],a[0],mat);m.quad(b[0],b[1],b[2],b[3],mat);
 }
 void sheet(V a,V b,V along,float depth,U mat){
   V n=unit(cross(b-a,along))*depth;
   if(n.y<0||(n.y<.001f&&n.z*(a.z-o.z)<0))n=-n;
   prism({a-n,b-n,b,a},{a-n+along,b-n+along,b+along,a+along},mat);
 }
 void folk(float x,float y,float z){
   float h=1.58f+.29f*d(),turn=(d()<.5f?.5f:-.5f)*PI+.8f*(d()-.5f),stride=.05f+.17f*d();
   if(street()){person(m,at(x,y,z),h,stride,turn);return;}
   m.seed=d();
   passer(m,at(x,y,z),h,stride,turn);
 }
 bool street()const{return o.y<60;}
 bool lanes()const{return o.y>1300;}
 void crowd(int count,float reach,float y,float z0,float z1){
   if(!rich)return;
   for(int k=0;k<count;k++){
     float x=reach*(2*(k+.15f+.7f*d())/count-1);
     folk(x,y,mix(z0,z1,d()));
   }
 }
 void parapet(float x0,float x1,float y,float z){
   block(x0,x1,y+(rich?.14f:-.05f),y+(rich?.83f:1.1f),z-.05f,z+.05f,SPAN_STEEL);
   if(!rich)return;
   block(x0,x1,y+1.06f,y+1.2f,z-.09f,z+.09f,BRONZE);
   int posts=std::max(1,int((x1-x0)/4.4f));
   for(int k=0;k<=posts;k++){
     float x=mix(x0+.1f,x1-.1f,k/float(posts));
     block(x-.09f,x+.09f,y-.05f,y+1.1f,z-.1f,z+.1f,SPAN_STEEL);
   }
 }
 void lampPost(float x,float y,float z,int in){
   block(x-.21f,x+.21f,y-.04f,y+.5f,z-.21f,z+.21f,BRONZE);
   block(x-.08f,x+.08f,y+.4f,y+3.8f,z-.08f,z+.08f,SPAN_STEEL);
   block(x-.09f,x+.09f,y+3.64f,y+3.82f,z-.1f*in,z+1.15f*in,SPAN_STEEL);
   block(x-.42f,x+.42f,y+3.46f,y+3.66f,z+.35f*in,z+1.12f*in,SPAN_LAMP);
 }
 void flight(float x,float y,float rise,float run,float z0,float z1){
   int steps=std::max(3,int(fabsf(rise)/.36f));
   for(int k=0;k<steps;k++){
     float a=x+run*k/steps,b=x+run*(k+1)/steps,h=y+rise*(k+1)/steps;
     block(fminf(a,b),fmaxf(a,b),h-.24f,h,z0,z1,SPAN_DECK);
   }
   for(float z:{z0,z1}){
     m.beam(at(x,y+.05f,z),at(x+run,y+rise-.05f,z),.24f,SPAN_STEEL);
     m.beam(at(x,y+1.1f,z),at(x+run,y+rise+1.1f,z),.11f,BRONZE);
     for(float e:{.02f,.5f,.98f})
       m.beam(at(x+run*e,y+rise*e,z),at(x+run*e,y+rise*e+1.1f,z),.11f,SPAN_STEEL);
   }
 }
 static float snapped(float x,float cell){return canyon::Parts::snapped(x,cell);}
 float skin(U palette,U tone,U wet=2){return canyon::pack(canyon::Skin{0,canyon::Kit::phase(o.y+walk,storey),palette,tone,U(3*d.choose(10)+1),wet});}
 void iron(){m.seed=skin(canyon::SOOT,9);}
 void lacquer(){m.seed=skin(canyon::RUSSET,29,0);}
 void timber(){m.seed=skin(d()<.5f?canyon::OCHRE:canyon::SLATE,U(12+d.choose(9)));}
 void cloth(U palette){m.seed=skin(palette,U(21+d.choose(8)),1);}
 void bulb(U hue){m.seed=canyon::pack(canyon::Lattice{0,0,0,U(d.choose(32)),1,hue,7});}

 void clump(V c,float r,U palette=canyon::JADE){
   constexpr int around=7,rows=3;
   V rim[rows][around];
   float turn=2*PI*d();
   m.seed=skin(palette,U(14+d.choose(16)));
   for(int j=0;j<rows;j++)for(int k=0;k<around;k++){
     float up=PI*((j+1.f)/(rows+1)-.5f),a=turn+2*PI*(k+.5f*(j%2)+.5f*d())/around,reach=r*(.72f+.52f*d());
     rim[j][k]=c+v(cosf(up)*cosf(a),.8f*sinf(up),cosf(up)*sinf(a))*reach;
   }
   V foot=c-Y*(.63f*r),crown=c+Y*(.79f*r);
   for(int k=0;k<around;k++){
     int next=(k+1)%around;
     m.tri(foot,rim[0][k],rim[0][next],CANYON_LEAF);
     for(int j=0;j+1<rows;j++)m.quad(rim[j][k],rim[j][next],rim[j+1][next],rim[j+1][k],CANYON_LEAF);
     m.tri(rim[rows-1][k],rim[rows-1][next],crown,CANYON_LEAF);
   }
 }
 void tree(float x,float y,float z,float h,U palette=canyon::JADE){
   V root=at(x,y,z),fork=root+v(.12f*h*(d()-.5f),.46f*h,.12f*h*(d()-.5f));
   timber();
   m.beam(root-Y*.05f,fork,.06f*h,CANYON_WOOD);
   int limbs=4+d.choose(2);
   float turn=2*PI*d();
   for(int k=0;k<=limbs;k++){
     float a=turn+2*PI*k/limbs,out=k<limbs?h*(.19f+.09f*d()):0;
     V tip=fork+v(out*cosf(a),h*(k<limbs?.1f+.16f*d():.31f),out*sinf(a));
     timber();
     m.beam(fork-Y*.04f,tip,.028f*h,CANYON_WOOD);
     clump(tip,h*(.17f+.06f*d()),palette);
   }
 }
 void potted(float x,float y,float z,float h,U palette=canyon::JADE){
   m.seed=skin(canyon::RUSSET,17);
   m.drum(at(x,y-.02f,z),.62f,.4f,.57f,CANYON_CONCRETE,8);
   if(h>1.6f)tree(x,y+.55f,z,h,palette);
   else clump(at(x,y+.55f+.4f*h,z),.62f*h,palette);
 }
 void hedge(float x0,float x1,float y,float z){
   m.seed=skin(canyon::OCHRE,15);
   block(x0,x1,y-.02f,y+.5f,z-.34f,z+.34f,CANYON_CONCRETE);
   int n=std::max(1,int((x1-x0)/.95f));
   const U blossom[]={canyon::JADE,canyon::JADE,canyon::RUSSET,canyon::JADE,canyon::CHALK};
   for(int k=0;k<n;k++)clump(at(mix(x0,x1,(k+.5f)/n),y+.7f,z),.5f+.2f*d(),blossom[d.choose(5)]);
 }
 void bulbs(V p,V q,float sag,float pitch,U hue){
   int n=std::max(2,int(len(q-p)/pitch));
   V last=p;
   for(int k=1;k<=n;k++){
     float t=float(k)/n;
     V next=mix(p,q,t)-Y*(4*sag*t*(1-t));
     m.beam(last,next,.06f,INK);last=next;
     if(k==n)break;
     bulb(hue);
     m.box(next-Y*.17f,v(.3f,.34f,.3f),CANYON_LAMP);
   }
 }
 void lanterns(float x0,float x1,float y,float z,float pitch,U hue){
   int n=std::max(2,int((x1-x0)/pitch));
   for(int k=0;k<n;k++){
     V p=at(mix(x0,x1,(k+.5f)/n),y,z);
     m.beam(p+Y*.05f,p-Y*.2f,.07f,INK);
     bulb(hue);
     m.drum(p-Y*.83f,.33f,.2f,.33f,CANYON_LAMP,8);m.drum(p-Y*.5f,.33f,.33f,.2f,CANYON_LAMP,8);
   }
 }
 void awning(float x0,float x1,float y,float z,float out,U dye){
   int n=std::max(2,int((x1-x0)/.8f));
   float w=(x1-x0)/n;
   V fall=v(0,-.38f*fabsf(out),out),trim=Y*-.36f;
   for(int k=0;k<n;k++){
     V a=at(x0+k*w,y,z),b=a+X*w;
     cloth(k%2?U(canyon::CREAM):dye);
     m.quad(a,b,b+fall,a+fall,CANYON_FABRIC);m.quad(a+fall,b+fall,b+fall+trim,a+fall+trim,CANYON_FABRIC);
   }
 }
 void drapes(float x0,float x1,float y,float z,float drop,U dye){
   iron();block(x0-.2f,x1+.2f,y-.05f,y+.07f,z-.06f,z+.06f,CANYON_STEEL);
   int n=std::max(2,int((x1-x0)/.8f));
   float w=(x1-x0)/n;
   for(int k=0;k<n;k++){
     V a=at(x0+k*w+.05f,y,z),b=a+X*(w-.1f),fall=v(0,-drop*(.92f+.08f*d()),.2f*(d()-.5f));
     cloth(k%2?U(canyon::CHALK):dye);
     m.quad(a,b,b+fall,a+fall,CANYON_FABRIC);
   }
 }
 void laundry(V p,V q){
   m.beam(p,q,.05f,INK);
   float run=len(q-p);V t=unit(q-p);
   const U dyes[]={canyon::CHALK,canyon::RUSSET,canyon::SLATE,canyon::CREAM,canyon::OCHRE,canyon::JADE,canyon::CHALK};
   for(float s=.3f;s<run-1.1f;){
     float w=.6f+.55f*d(),h=.7f+.8f*d();
     V a=p+t*s;
     cloth(dyes[d.choose(7)]);
     m.quad(a,a+t*w,a+t*(.96f*w)-Y*h,a+t*(.03f*w)-Y*(h*.95f),CANYON_FABRIC);
     s+=w+.1f+.35f*d();
   }
 }
 void parasol(float x,float y,float z,U dye){
   timber();
   V tip=at(x,y+2.8f,z);
   m.beam(at(x,y-.05f,z),tip+Y*.1f,.12f,CANYON_WOOD);
   auto rim=[&](int k){float a=2*PI*k/8;return tip+v(1.62f*cosf(a),-.68f,1.62f*sinf(a));};
   for(int k=0;k<8;k++){
     cloth(k%2?U(canyon::CREAM):dye);
     m.tri(tip,rim(k),rim(k+1),CANYON_FABRIC);
   }
   timber();
   m.drum(at(x,y+.68f,z),.09f,.62f,.62f,CANYON_WOOD,8);
   folk(x-.98f,y,z-.3f);folk(x+.95f,y,z+.2f);
 }
 void tent(float x,float y,float z,float w,U dye){
   float r=.5f*w;
   for(int i:{-1,1})for(int k:{-1,1}){iron();m.beam(at(x+i*r,y-.05f,z+k*r),at(x+i*r,y+2.35f,z+k*r),.1f,CANYON_STEEL);}
   V tip=at(x,y+3.3f,z),c[4]={at(x-r,y+2.33f,z-r),at(x+r,y+2.33f,z-r),at(x+r,y+2.33f,z+r),at(x-r,y+2.33f,z+r)};
   for(int k=0;k<4;k++){
     V a=c[k],b=c[(k+1)%4],trim=Y*-.33f;
     for(int j=0;j<4;j++){
       V p=mix(a,b,.25f*j),q=mix(a,b,.25f*(j+1));
       cloth((j+k)%2?U(canyon::CREAM):dye);
       m.tri(p,q,tip,CANYON_FABRIC);m.quad(p,q,q+trim,p+trim,CANYON_FABRIC);
     }
   }
   timber();
   block(x-.8f*r,x+.8f*r,y-.02f,y+.92f,z-.72f*r,z-.3f*r,CANYON_WOOD);
   for(int k=0;k<4;k++){
     m.seed=.44f+.5f*d();
     float a=x+(-.6f+.4f*k)*r;
     m.drum(at(a,y+.9f,z-.5f*r),.3f,.17f*r,.1f*r,PRODUCE,7);
   }
   bulb(canyon::GASLIGHT);
   m.beam(tip-Y*.02f,tip-Y*1.1f,.05f,INK);
   m.box(tip-Y*1.2f,v(.3f,.34f,.3f),CANYON_LAMP);
   folk(x+.3f*r,y,z+.2f*r);
 }
 void barrel(float x,float y,float z,float r,float h,bool legs){
   float foot=legs?.9f:-.02f;
   if(legs)for(int i:{-1,1})for(int k:{-1,1}){iron();m.beam(at(x+.6f*r*i,y-.05f,z+.6f*r*k),at(x+.6f*r*i,y+foot+.05f,z+.6f*r*k),.17f,CANYON_STEEL);}
   m.seed=skin(canyon::OCHRE,18);
   m.drum(at(x,y+foot,z),h,r,.94f*r,CANYON_WOOD,12);
   iron();
   for(float e:{.12f,.5f,.86f})m.drum(at(x,y+foot+e*h,z),.12f,r*(1.03f-.06f*e),r*(1.03f-.06f*e),CANYON_STEEL,12);
   m.seed=skin(canyon::JADE,16);
   m.drum(at(x,y+foot+h-.02f,z),.5f*r,1.12f*r,.08f*r,CANYON_COPPER,12);
 }
 void stovepipe(float x,float y,float z,float h,float r=.21f){
   m.seed=skin(canyon::LIME,15,4);
   m.tube(at(x,y-.05f,z),at(x,y+h,z),r,r,CANYON_STEEL,8);
   m.drum(at(x,y+h-.03f,z),.28f,1.8f*r,.4f*r,CANYON_STEEL,8);
 }
 void crates(float x0,float x1,float y,float z,int count){
   for(int k=0;k<count;k++){
     float s=.6f+.5f*d(),x=mix(x0,x1-s,(k+.5f*d())/count);
     const U paints[]={canyon::OCHRE,canyon::JADE,canyon::RUSSET,canyon::SLATE};
     m.seed=skin(paints[d.choose(4)],U(17+d.choose(8)));
     block(x,x+s,y-.02f,y+.8f*s,z,z+s,CANYON_WOOD);
     if(d()<.5f){timber();block(x+.1f,x+.8f*s,y+.78f*s,y+1.4f*s,z+.05f,z+.7f*s,CANYON_WOOD);}
   }
 }

 void plate(float x,float y,float z,U size,int across,int down,U manner,U hue,U key){
   using namespace canyon;
   float wide=across*glyphWide(size,manner),high=down*glyph(size);
   m.seed=Parts::lettering(at(x,y,z),-Z,size,manner,hue,key);
   m.panel(at(x+.5f*wide,y+.5f*high,z-.02f),X*(.5f*wide),Y*(.5f*high),CANYON_SIGN);
 }
 float level(float y,U size)const{float tall=canyon::glyph(size);return snapped(o.y+y,tall)-o.y;}
 void lettered(float x,float y,float z,U size,int letters,U manner,U hue,int picture){
   float cell=canyon::glyphWide(size,0),tall=canyon::glyph(size),wide=letters*cell+tall;
   x=snapped(x,cell);y=level(y,size);
   iron();
   block(x-.13f,x+wide+.13f,y-.13f,y+tall+.13f,z,z+.24f,CANYON_STEEL);
   plate(x+tall,y,z,size,letters,1,manner,hue,U(d.choose(32)));
   plate(x,y,z,size,1,1,manner|canyon::PICTURE,hue,U(picture));
 }
 void stacked(float x,float y,float z,U size,int letters,U manner,U hue,int picture){
   float cell=canyon::glyphWide(size,0),tall=canyon::glyph(size),emblem=canyon::glyph(size-1);
   x=snapped(x,cell);y=level(y,size);
   float crest=level(y+letters*tall+.05f,size-1);
   iron();
   block(x-.13f,x+cell+.13f,y-.13f,crest+emblem+.13f,z,z+.24f,CANYON_STEEL);
   plate(x,y,z,size,1,letters,manner,hue,U(d.choose(32)));
   plate(x+.5f*(cell-emblem),crest,z,size-1,1,1,manner|canyon::PICTURE,hue,U(picture));
 }
 void hoarding(float x,float y,float z,U size,int letters,U hue,int picture){
   float wide=letters*canyon::glyphWide(size,0)+canyon::glyph(size),x0=x-.5f*wide,tall=canyon::glyph(size);
   for(int k=0;k<4;k++){
     float a=mix(x0+.4f,x0+wide-.4f,k/3.f);
     iron();
     m.beam(at(a,y-.05f,z+.3f),at(a,y+.7f+tall,z+.3f),.18f,CANYON_STEEL);
     m.beam(at(a,y+.6f+.7f*tall,z+.3f),at(a,y-.05f,z+1.7f),.14f,CANYON_STEEL);
   }
   lettered(x0,y+.7f,z,size,letters,canyon::TUBES,hue,picture);
 }
};
}
