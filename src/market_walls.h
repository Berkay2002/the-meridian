#pragma once
#include "architecture.h"
#include "freight_track.h"
#include "market_layout.h"

namespace marketwall {
struct Carpentry {
 Mesh& m;
 V origin,deep,along;
 bool rich,folk;
 Dice d;
 V p(float x,float y,float z)const{return origin+deep*x+Y*y+along*z;}
 void span(float x0,float x1,float y0,float y1,float z0,float z1,U mat){
   float a=fabsf(x1-x0),b=fabsf(z1-z0);
   m.box(p((x0+x1)*.5f,(y0+y1)*.5f,(z0+z1)*.5f),
         v(fabsf(deep.x)*a+fabsf(along.x)*b,fabsf(y1-y0),fabsf(deep.z)*a+fabsf(along.z)*b),mat);
 }
 void fitted(float x0,float x1,float y0,float y1,float z0,float z1,U mat){
   m.quad(p(x0,y0,z0),p(x0,y0,z1),p(x0,y1,z1),p(x0,y1,z0),mat);
   for(float y:{y0,y1})m.quad(p(x0,y,z0),p(x0,y,z1),p(x1,y,z1),p(x1,y,z0),mat);
   for(float z:{z0,z1})m.quad(p(x0,y0,z),p(x0,y1,z),p(x1,y1,z),p(x1,y0,z),mat);
 }
 void bar(V a,V b,float w,U mat){m.beam(a,b,w,mat);}
 void pipe(V a,V b,float r,U mat,int steps=8){m.tube(a,b,r,r,mat,steps);}
 void collar(V at,V axis,float r){
   pipe(at-axis*r*.27f,at+axis*r*.27f,r*1.35f,WEATHERED,r<.2f?7:10);
   if(r>.3f)pipe(at-axis*r*.068f,at+axis*r*.068f,r*1.41f,INK,10);
 }
 void glass(float x,float y0,float y1,float z0,float z1){
   m.seed=d();
   m.panel(p(x,(y0+y1)*.5f,(z0+z1)*.5f),Y*((y1-y0)*.5f),along*((z1-z0)*.5f),MARKETWALL_GLASS);
 }
 void sideGlass(float x0,float x1,float y0,float y1,float z){
   m.seed=d();
   m.panel(p((x0+x1)*.5f,(y0+y1)*.5f,z),Y*((y1-y0)*.5f),deep*((x1-x0)*.5f),MARKETWALL_GLASS);
 }
 void figure(float x,float y,float z,float yaw){
   float height=1.58f+.23f*d();
   if(folk)person(m,p(x,y,z),height,.027f,yaw);
 }
 float outward()const{return atan2f(-deep.x,-deep.z);}

 void foliage(V root,float size,int blades,float hang=0){
   if(!rich)return;
   float hue=d();
   for(int k=0;k<blades;k++){
     float turn=2*PI*d(),rise=mix(.23f,1.21f,d())-hang;
     V way=unit(v(cosf(turn),rise,sinf(turn)));
     float reach=size*(.53f+.61f*d());
     V tip=root+way*reach-Y*(reach*.31f*(1-rise)),middle=mix(root,tip,.55f)+Y*(.07f*size);
     V half=unit(cross(way,Y))*(size*(.13f+.09f*d()));
     m.seed=sat(hue+.31f*(d()-.5f));
     m.quad(root,middle+half,tip,middle-half,MARKETWALL_LEAF);
   }
 }
 void leaf(V root,V tip,float wide){
   V way=tip-root,half=unit(cross(way,fabsf(way.y)>.9f*len(way)?deep:Y))*wide,middle=mix(root,tip,.55f)+Y*(.07f*len(way));
   m.quad(root,middle+half,tip,middle-half,MARKETWALL_LEAF);
 }
 void blossom(V at,float size,float dye){
   m.seed=dye;
   m.panel(at,along*size,(Y-deep)*(.63f*size),MARKETWALL_LINEN);
 }
 void crown(V centre,float r,int leaves,float hue){
   for(int k=0;k<leaves;k++){
     float a=2*PI*d(),lift=1.7f*d()-.7f,flat=sqrtf(fmaxf(.05f,1-lift*lift));
     V way=v(cosf(a)*flat,lift,sinf(a)*flat);
     m.seed=sat(hue+.27f*(d()-.5f));
     leaf(centre+way*(.05f*r),centre+way*r+v(cosf(a),-.3f,sinf(a))*(.34f*r),.29f*r);
   }
 }
 void trailer(V root,float drop,float hue){
   V last=root;
   float sway=6*d();
   int links=2+int(drop/.23f);
   for(int k=1;k<=links;k++){
     float t=float(k)/links;
     V next=root-Y*(drop*t)-deep*(.05f*sinf(3*t))+along*(.09f*sinf(sway+4*t));
     m.seed=sat(hue+.21f*(d()-.5f));
     leaf(last,next,.061f);
     m.seed=sat(hue+.21f*(d()-.5f));
     leaf(last,next+along*((k%2?1:-1)*(.15f+.07f*d()))-deep*.05f,.063f);
     last=next;
   }
 }
 void plant(V root,float r){
   float hue=d();
   switch(d.choose(6)){
   case 0:foliage(root,fminf(.41f,1.9f*r+.21f*d()),10);break;
   case 1:
     for(int k=0;k<11;k++){
       float tall=.57f+.61f*d();
       m.seed=sat(hue+.2f*(d()-.5f));
       V foot=root+along*(r*(1.1f*d()-.55f))+deep*(r*(1.1f*d()-.55f));
       leaf(foot,foot+v(.5f*(d()-.5f),1,.5f*(d()-.5f))*tall,.037f);
     }
     break;
   case 2:
     m.seed=.31f;
     bar(root-Y*.03f,root+Y*(1.09f*r),.037f,MARKETWALL_BOARD);
     crown(root+Y*(1.07f*r),1.2f*r+.13f,16,hue);
     break;
   case 3:
     foliage(root,1.31f*r+.1f,6);
     for(int k=-2;k<=2;k++)trailer(root+along*(.41f*r*k)-deep*(.83f*r),.41f+.77f*d(),hue);
     break;
   case 4:{
     constexpr float dyes[]={.0507f,.0836f,.115f,.0137f};
     float dye=dyes[d.choose(4)];
     foliage(root,1.6f*r+.13f,5);
     for(int k=0;k<8;k++){
       V head=root+along*(1.9f*r*(d()-.5f))+deep*(1.7f*r*(d()-.5f))+Y*(1.1f*r+.31f*d());
       m.seed=hue;
       leaf(root,head,.037f);
       blossom(head,.043f+.027f*d(),dye);
     }
     break;}
   default:{
     float tall=.61f+1.1f*r+.4f*d();
     V top=root+Y*tall+along*(.27f*(d()-.5f))-deep*.07f;
     m.seed=.31f;
     bar(root-Y*.03f,top,.039f,MARKETWALL_BOARD);
     crown(top,.17f+.61f*r+.05f*d(),16,hue);
   }}
 }
 float vessel(float x,float y,float z,float r){
   float tone=d();
   int sides=r<.2f?6:8;
   m.seed=tone;
   switch(d.choose(6)){
   case 0:
     m.drum(p(x,y,z),1.41f*r,.73f*r,r,POTTERY,sides);
     m.drum(p(x,y+1.27f*r,z),.23f*r,1.13f*r,1.13f*r,POTTERY,sides);
     return 1.45f*r;
   case 1:
     m.seed=.31f+.4f*tone;
     m.drum(p(x,y,z),1.9f*r,.83f*r,.83f*r,ALLOY,sides);
     m.seed=tone;
     m.drum(p(x,y+.37f*r,z),1.07f*r,.87f*r,.87f*r,ENAMEL,sides);
     return 1.83f*r;
   case 2:{
     m.drum(p(x,y,z),1.53f*r,.71f*r,r,tone<.5f?ALLOY:ENAMEL,sides);
     m.seed=.3f;
     V a=p(x,y+1.47f*r,z-r),b=p(x-.4f*r,y+2.13f*r,z),c=p(x,y+1.47f*r,z+r);
     bar(a,b,.027f,INK);bar(b,c,.027f,INK);
     return 1.47f*r;}
   case 3:
     span(x-.83f*r,x+.83f*r,y+.05f,y+1.03f*r,z-1.27f*r,z+1.27f*r,WORKTOP);
     m.seed=.37f+.31f*tone;
     for(float h:{.03f,.53f}){
       fitted(x-.97f*r,x+.97f*r,y+h*r,y+(h+.39f)*r,z-1.37f*r,z+1.37f*r,MARKETWALL_BOARD);
     }
     return 1.03f*r;
   case 4:
     m.seed=.31f+.12f*tone;
     m.drum(p(x,y,z),1.31f*r,1.03f*r,1.21f*r,MARKETWALL_BOARD,sides);
     m.seed=.4f;
     for(float h:{.17f,.87f})m.drum(p(x,y+h*r,z),.17f*r,1.23f*r,1.25f*r,BRONZE,sides);
     return 1.27f*r;
   default:
     m.seed=.4f+.6f*tone;
     m.drum(p(x,y,z),.79f*r,.81f*r,1.33f*r,CERAMIC,sides);
     m.seed=.7f;
     m.drum(p(x,y+.75f*r,z),.09f*r,1.41f*r,1.41f*r,ENAMEL,sides);
     return .81f*r;
   }
 }
 void pot(float x,float y,float z,float r){
   if(!rich)return;
   float top=vessel(x,y,z,r);
   plant(p(x,y+top,z),r);
 }
 void trough(float x,float y,float z,float w){
   m.seed=.31f+.3f*d();
   span(x-.31f,x,y,y+.23f,z-w*.5f,z+w*.5f,MARKETWALL_BOARD);
   int clumps=int(w/.34f);
   for(int k=0;k<clumps;k++)foliage(p(x-.16f,y+.19f,z+w*((k+.5f)/clumps-.5f)),.31f+.13f*d(),7,k%2*.6f);
 }
 void cloth(V corner,V across,float w,float h,float tone){
   V out=cross(across,Y);
   float phase=9*d();
   m.seed=tone;
   auto at=[&](int i,int j){
     float u=i/3.f,t=j/3.f;
     return corner+across*(w*(u+.05f*t*sinf(phase+3)*(.5f-u)))-Y*(h*t+.05f*w*sinf(u*PI)*(1-t))
        +out*(.13f*t*sinf(phase+u*4.7f)*h);
   };
   for(int i=0;i<3;i++)for(int j=0;j<3;j++)m.quad(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),MARKETWALL_LINEN);
 }
 void garment(V peg,V along){
   float tone=d(),what=d();
   if(what<.36f)cloth(peg-along*.43f,along,.86f+.31f*d(),.91f+.43f*d(),tone);
   else if(what<.71f){
     cloth(peg-along*.27f,along,.54f,.71f,tone);
     for(int s:{-1,1}){
       V a=peg+along*(.25f*s);
       m.seed=tone;
       m.quad(a,a+along*(.29f*s)-Y*.41f,a+along*(.14f*s)-Y*.49f,a-Y*.23f,MARKETWALL_LINEN);
     }
   }else for(int s:{-1,1})cloth(peg+along*(.12f*s-.1f),along,.19f,.87f,tone);
 }
 void washing(V a,V b,int pieces){
   if(!rich)return;
   float drop=.045f*len(b-a);
   auto at=[&](float t){return mix(a,b,t)-Y*(4*drop*t*(1-t));};
   m.seed=.5f;
   for(int k=0;k<6;k++)pipe(at(k/6.f),at((k+1)/6.f),.026f,INK,3);
   for(int k=0;k<pieces;k++){
     float t=(k+.35f+.3f*d())/pieces;
     garment(at(t),unit(at(t+.07f)-at(t-.07f)));
   }
 }
 void pole(float x,float y,float z,float reach){
   m.seed=.71f;
   V foot=p(x+.12f,y,z),tip=p(x-reach,y+.19f,z);
   pipe(foot,tip,.034f,MARKETWALL_BOARD,5);
   bar(p(x+.03f,y-.61f,z),mix(foot,tip,.43f),.047f,INK);
   if(rich)for(float t=.31f;t<.95f;t+=.27f+.07f*d())garment(mix(foot,tip,t),unit(foot-tip));
 }

 void hung(float x,float y,float z,float w,float drop,float tone){
   constexpr int columns=5;
   float phase=9*d(),inside=drop*(.31f+.23f*d()),skew=.13f*(d()-.5f);
   auto at=[&](int k,float side,float fall){
     float u=float(k)/columns-.5f;
     return p(x+side*(.071f+.029f*sinf(phase+7*u)*fall),y-fall*(1+skew*u),z+w*u*(1-.04f*fall));
   };
   m.seed=tone;
   for(int k=0;k<columns;k++){
     m.quad(at(k,-1,0),at(k+1,-1,0),at(k+1,-1,.5f*drop),at(k,-1,.5f*drop),MARKETWALL_LINEN);
     m.quad(at(k,-1,.5f*drop),at(k+1,-1,.5f*drop),at(k+1,-1,drop),at(k,-1,drop),MARKETWALL_LINEN);
     m.quad(at(k,-1,0),at(k+1,-1,0),at(k+1,1,0),at(k,1,0),MARKETWALL_LINEN);
     m.quad(at(k,1,0),at(k+1,1,0),at(k+1,1,inside),at(k,1,inside),MARKETWALL_LINEN);
   }
 }
 void bicycle(V rear,V ahead,float tone,bool parked){
   V side=unit(cross(Y,ahead));
   auto at=[&](float u,float y,float w=0){return rear+ahead*u+Y*y+side*w;};
   auto hoop=[&](float u){
     constexpr int turns=10;
     m.seed=.3f;
     for(int k=0;k<turns;k++){
       float a=2*PI*k/turns,b=2*PI*(k+1)/turns;
       bar(at(u+.33f*cosf(a),.33f*sinf(a)),at(u+.33f*cosf(b),.33f*sinf(b)),.057f,INK);
     }
     m.seed=.8f;
     for(int k=0;k<2;k++){
       float a=PI*k/2+.3f;
       pipe(at(u-.31f*cosf(a),-.31f*sinf(a)),at(u+.31f*cosf(a),.31f*sinf(a)),.011f,ALLOY,3);
     }
     m.seed=tone;
     for(int k=0;k<3;k++)bar(at(u+.38f*cosf(.6f+.8f*k),.38f*sinf(.6f+.8f*k)),at(u+.38f*cosf(1.4f+.8f*k),.38f*sinf(1.4f+.8f*k)),.061f,ENAMEL);
   };
   hoop(0);hoop(1.07f);
   m.seed=tone;
   V crank=at(.43f,-.05f),seat=at(.27f,.49f),head=at(.87f,.5f);
   for(auto [a,b]:{std::pair<V,V>{rear,crank},{rear,seat},{crank,seat},{seat,head},{crank,head},{head,at(1.07f,0)}})bar(a,b,.049f,ENAMEL);
   m.seed=.4f;
   bar(seat,at(.24f,.61f),.037f,ALLOY);
   m.box(at(.23f,.64f),v(fabsf(ahead.x)*.27f+.13f,.07f,fabsf(ahead.z)*.27f+.13f),BOOT);
   bar(head,at(.83f,.69f),.037f,ALLOY);
   bar(at(.83f,.69f,parked?-.27f:-.09f),at(parked?.83f:.71f,.69f,parked?.27f:.09f),.043f,INK);
   m.seed=.43f;
   m.box(at(-.05f,.55f),v(fabsf(ahead.x)*.37f+.27f*fabsf(ahead.z),.21f,fabsf(ahead.z)*.37f+.27f*fabsf(ahead.x)),WORKTOP);
   m.seed=.36f;
   bar(at(-.21f,.43f),at(.24f,.43f),.041f,INK);
 }
 void crates(float x,float z,int count){
   float y=deck;
   for(int k=0;k<count;k++){
     float w=.27f+.07f*d(),h=.27f+.11f*d(),shift=.09f*(d()-.5f),tone=.31f+.38f*d();
     m.seed=tone;
     span(x-.23f,x+.23f,y+.03f,y+h-.03f,z+shift-w,z+shift+w,WORKTOP);
     for(int j=0;j<3;j++)span(x-.27f,x+.27f,y+h*(.05f+.33f*j),y+h*(.05f+.33f*j+.21f),z+shift-w-.03f,z+shift+w+.03f,MARKETWALL_BOARD);
     y+=h;
   }
   if(rich&&d()<.7f){m.seed=.31f;bar(p(x,y-.03f,z),p(x,y+.13f,z),.05f,MARKETWALL_BOARD);crown(p(x,y+.11f,z),.27f,14,d());}
 }
 void footwear(float x,float z,int pairs){
   m.seed=.0836f+.31f*d();
   span(x-.43f,x+.03f,deck-.01f,deck+.017f,z-.47f,z+.47f,MARKETWALL_LINEN);
   for(int k=0;k<pairs;k++){
     float tone=d(),c=z-.31f+.31f*k,tall=d()<.4f?.27f:.09f;
     for(int s:{-1,1}){
       m.seed=tone;
       U hide=tone<.61f?BOOT:ENAMEL;
       span(x-.35f,x-.09f,deck+.01f,deck+.09f,c+.063f*s-.041f,c+.063f*s+.041f,hide);
       span(x-.18f,x-.09f,deck+.05f,deck+.05f+tall,c+.063f*s-.039f,c+.063f*s+.039f,hide);
     }
   }
 }
 void broom(float x,float z){
   m.seed=.6f;
   bar(p(x-.29f,deck+.21f,z),p(x-.01f,deck+1.57f,z+.07f),.037f,MARKETWALL_BOARD);
   m.seed=.83f;
   m.drum(p(x-.31f,deck,z),.27f,.15f,.06f,MARKETWALL_BOARD,7,.6f);
 }

 void window(float x,float y,float z,float w,float h,float paint,int dress){
   float e=w*.5f;
   glass(x-.045f,y,y+h,z-e,z+e);
   m.seed=paint;
   for(int s:{-1,1})fitted(x-.19f,x+.03f,y,y+h,z+s*e,z+s*(e+.11f),MARKETWALL_BOARD);
   fitted(x-.23f,x+.03f,y+h,y+h+.15f,z-e-.17f,z+e+.17f,MARKETWALL_BOARD);
   fitted(x-.31f,x+.03f,y-.13f,y,z-e-.21f,z+e+.21f,MARKETWALL_BOARD);
   fitted(x-.12f,x-.03f,y,y+h,z-.034f,z+.034f,MARKETWALL_BOARD);
   fitted(x-.11f,x-.03f,y+h*.66f,y+h*.66f+.067f,z-e,z+e,MARKETWALL_BOARD);
   if(dress&1)for(int s:{-1,1}){
     float inner=e+.13f,outer=inner+.41f*w;
     m.seed=sat(paint+.17f);
     fitted(x-.11f,x-.02f,y-.04f,y+h+.03f,z+s*inner,z+s*outer,MARKETWALL_BOARD);
     for(float t:{.17f,.81f})fitted(x-.15f,x-.1f,y+h*t-.05f,y+h*t+.05f,z+s*(inner+.03f),z+s*(outer-.03f),MARKETWALL_BOARD);
   }
   if(dress&2)trough(x-.09f,y-.36f,z,w+.17f);
 }
 void entrance(float x,float y,float z,float w,float h,float paint){
   m.seed=paint;
   fitted(x-.07f,x+.03f,y,y+h,z-w*.5f,z+w*.5f,MARKETWALL_BOARD);
   for(float t:{.09f,.53f})fitted(x-.11f,x-.06f,y+h*t,y+h*(t+.36f),z-w*.34f,z+w*.34f,MARKETWALL_BOARD);
   m.seed=sat(paint+.23f);
   for(int s:{-1,1})fitted(x-.21f,x+.03f,y,y+h+.47f,z+s*w*.5f,z+s*(w*.5f+.15f),MARKETWALL_BOARD);
   fitted(x-.27f,x+.03f,y+h+.43f,y+h+.61f,z-w*.5f-.23f,z+w*.5f+.23f,MARKETWALL_BOARD);
   fitted(x-.19f,x+.03f,y+h-.04f,y+h+.05f,z-w*.5f,z+w*.5f,MARKETWALL_BOARD);
   glass(x-.06f,y+h+.05f,y+h+.43f,z-w*.5f,z+w*.5f);
   m.seed=.43f;
   fitted(x-.19f,x-.06f,y+h*.47f,y+h*.47f+.09f,z+w*.33f,z+w*.42f,BRASS);
   fitted(x-.51f,x+.03f,y,y+.13f,z-w*.5f-.17f,z+w*.5f+.17f,BASALT);
 }
 void balcony(float x,float y,float z,float w,float reach,bool panelled,float paint){
   float e=w*.5f,edge=x-reach;
   m.seed=.37f;
   fitted(edge,x+.05f,y-.17f,y,z-e,z+e,BASALT);
   span(edge-.05f,edge+.03f,y-.21f,y+.03f,z-e-.05f,z+e+.05f,WEATHERED);
   for(int s:{-1,1})bar(p(x+.03f,y-.97f,z+s*(e-.21f)),p(edge+.23f,y-.13f,z+s*(e-.21f)),.11f,WEATHERED);
   m.seed=.29f;
   bar(p(edge,y+1.03f,z-e),p(edge,y+1.03f,z+e),.077f,INK);
   for(int s:{-1,1}){
     bar(p(edge,y+1.03f,z+s*e),p(x,y+1.03f,z+s*e),.077f,INK);
     bar(p(edge,y-.05f,z+s*e),p(edge,y+1.09f,z+s*e),.083f,INK);
   }
   if(panelled){
     m.seed=paint;
     span(edge-.03f,edge+.03f,y+.11f,y+.87f,z-e+.07f,z+e-.07f,MARKETWALL_BOARD);
     for(int s:{-1,1})span(edge+.05f,x-.07f,y+.11f,y+.87f,z+s*(e-.03f),z+s*(e+.03f),MARKETWALL_BOARD);
   }else{
     int n=int(w/.31f);
     for(int k=1;k<n;k++)bar(p(edge,y,z-e+w*k/n),p(edge,y+1.f,z-e+w*k/n),.047f,INK);
     for(int s:{-1,1})for(int k=1;k<4;k++)bar(p(edge+reach*k/4,y,z+s*e),p(edge+reach*k/4,y+1.f,z+s*e),.047f,INK);
   }
   if(d()<.63f)trough(edge-.02f,y+.63f,z+(d()-.5f)*.4f*w,w*.43f);
   if(d()<.71f)pot(edge+.29f,y,z-e+.33f,.19f+.05f*d());
   if(d()<.47f)pot(edge+.31f,y,z+e-.37f,.17f+.07f*d());
 }
 void oriel(float x,float y,float z,float w,float h,float reach,float paint){
   float e=w*.5f,front=x-reach;
   m.seed=paint;
   span(front,x+.03f,y-.21f,y+.53f,z-e,z+e,MARKETWALL_BOARD);
   span(front-.07f,x+.03f,y+h,y+h+.23f,z-e-.07f,z+e+.07f,MARKETWALL_BOARD);
   for(int s:{-1,1}){
     span(front-.02f,front+.11f,y+.5f,y+h,z+s*(e-.11f),z+s*(e+.02f),MARKETWALL_BOARD);
     span(x-.07f,x+.03f,y+.5f,y+h,z+s*(e-.06f),z+s*(e+.02f),MARKETWALL_BOARD);
     sideGlass(front+.1f,x-.05f,y+.53f,y+h,z+s*(e-.05f));
   }
   for(int k=0;k<3;k++)glass(front+.03f,y+.53f,y+h,z-e+.1f+(w-.2f)*k/3,z-e+.1f+(w-.2f)*(k+1)/3);
   m.seed=paint;
   for(int k=1;k<3;k++)span(front-.04f,front+.05f,y+.53f,y+h,z-e+w*k/3-.045f,z-e+w*k/3+.045f,MARKETWALL_BOARD);
   span(front-.04f,front+.05f,y+.53f+.67f*(h-.53f),y+.6f+.67f*(h-.53f),z-e,z+e,MARKETWALL_BOARD);
   for(int s:{-1,1})bar(p(x+.02f,y-.93f,z+s*(e-.19f)),p(front+.13f,y-.17f,z+s*(e-.19f)),.13f,MARKETWALL_BOARD);
   m.seed=turnover(paint*3.1f);
   V a=p(front-.23f,y+h+.19f,z-e-.19f),b=p(front-.23f,y+h+.19f,z+e+.19f);
   V c=p(x+.02f,y+h+.81f,z+e+.03f),q=p(x+.02f,y+h+.81f,z-e-.03f);
   m.quad(a,b,c,q,MARKETWALL_TILE);
   m.tri(a,q,p(x+.02f,y+h+.19f,z-e-.03f),MARKETWALL_BOARD);
   m.tri(b,p(x+.02f,y+h+.19f,z+e+.03f),c,MARKETWALL_BOARD);
 }
 void awning(float x,float y,float z,float w,float reach,float tone){
   int strips=6;
   float drop=.39f*reach;
   for(int k=0;k<strips;k++){
     float a=z+w*(float(k)/strips-.5f),b=z+w*(float(k+1)/strips-.5f);
     m.seed=tone;
     U fabric=k%2?AWNING_TRIM:AWNING;
     V u=p(x-reach,y-drop,a),t=p(x-reach,y-drop,b);
     m.quad(p(x,y,a),p(x,y,b),t,u,fabric);
     m.quad(u,t,t-Y*.23f,u-Y*(k%2?.17f:.27f),fabric);
   }
   m.seed=.3f;
   for(int s:{-1,1}){
     bar(p(x+.03f,y-drop-.07f,z+s*w*.49f),p(x-reach,y-drop-.03f,z+s*w*.49f),.053f,INK);
     bar(p(x+.03f,y+.01f,z+s*w*.49f),p(x-reach,y-drop,z+s*w*.49f),.047f,INK);
   }
   bar(p(x-reach,y-drop-.02f,z-w*.5f),p(x-reach,y-drop-.02f,z+w*.5f),.057f,INK);
 }
 void meters(float x,float y,float z){
   for(int k=0;k<3;k++){
     float w=.43f+.15f*d(),h=.57f+.23f*d(),c=z+.71f*(k-1);
     m.seed=d();
     span(x-.23f,x+.03f,y,y+h,c-w*.5f,c+w*.5f,k==1?ENAMEL:WEATHERED);
     m.seed=.81f;
     m.tube(p(x-.21f,y+h*.62f,c),p(x-.27f,y+h*.62f,c),.13f,.13f,CERAMIC,9);
     m.seed=.3f;
     pipe(p(x-.09f,y+h-.03f,c),p(x-.09f,y+1.41f+.31f*k,c),.043f,INK,6);
     pipe(p(x-.09f,y+1.41f+.31f*k,c-.04f),p(x-.09f,y+1.41f+.31f*k,z+1.31f),.043f,INK,6);
   }
 }
 void cable(float x,float y,float z0,float z1){
   int bays=int(roundf((z1-z0)/3.7f));
   m.seed=.27f;
   for(int k=0;k<=bays;k++){
     float z=mix(z0,z1,float(k)/bays);
     bar(p(x+.03f,y+.05f,z),p(x-.17f,y+.05f,z),.053f,BRONZE);
     bar(p(x-.17f,y+.07f,z),p(x-.17f,y-.07f,z),.053f,BRONZE);
   }
   for(int k=0;k<bays;k++)for(int line=0;line<2;line++){
     float drop=.17f+.19f*line+.1f*d();
     auto at=[&](int j){
       float t=j/3.f;
       return p(x-.13f-.05f*line,y-4*drop*t*(1-t),mix(z0,z1,(k+t)/bays));
     };
     for(int j=0;j<3;j++)pipe(at(j),at(j+1),.031f,line?INK:BOOT,3);
   }
 }
 void tank(float x,float y,float z,float r,float h){
   m.seed=.47f+.3f*d();
   m.drum(p(x,y,z),h,r,.97f*r,MARKETWALL_BOARD,14);
   m.seed=.36f;
   for(float t:{.09f,.49f,.89f})m.drum(p(x,y+h*t,z),.083f,r*1.03f,r*1.03f,BRONZE,14);
   m.seed=.52f;
   m.drum(p(x,y+h,z),.61f*r,1.11f*r,.13f*r,MARKETWALL_TILE,14);
   m.drum(p(x,y+h+.57f*r,z),.21f,.12f,.07f,BRONZE,8);
   pipe(p(x-r*.61f,y+.19f,z+r*.6f),p(x-r*.61f,y-1.03f,z+r*.6f),.087f,BRASS,8);
   m.seed=.33f;
   for(int s:{-1,1})bar(p(x-r*1.02f,y-.03f,z+.17f*s),p(x-r*1.01f,y+h+.31f,z+.17f*s),.051f,INK);
   for(int k=0;k<9;k++){
     float at=y+(k+.5f)*h/9;
     bar(p(x-r*1.03f,at,z-.17f),p(x-r*1.03f,at,z+.17f),.047f,INK);
   }
 }
 void chimney(float x,float y,float z,float h){
   m.seed=.33f+.4f*d();
   span(x-.41f,x+.41f,y,y+h,z-.33f,z+.33f,BRICK);
   span(x-.49f,x+.49f,y+h,y+h+.17f,z-.41f,z+.41f,BASALT);
   for(int s:{-1,1})m.drum(p(x+.21f*s,y+h+.15f,z),.47f,.15f,.12f,POTTERY,8);
 }
 void sheer(float x0,float x1,float z0,float y0,float z1,float y1,float depth,U mat){
   V u=Y*depth;
   V a=p(x0,y0,z0),b=p(x0,y1,z1),c=p(x1,y1,z1),q=p(x1,y0,z0);
   m.quad(a,b,b-u,a-u,mat);m.quad(q,c,c-u,q-u,mat);
   m.quad(a,b,c,q,mat);m.quad(a-u,b-u,c-u,q-u,mat);
   m.quad(a,q,q-u,a-u,mat);m.quad(b,c,c-u,b-u,mat);
 }
 void newel(V foot,float tall){
   m.seed=.31f;
   bar(foot,foot+Y*tall,.107f,INK);
   m.seed=.4f;
   m.drum(foot+Y*(tall-.02f),.09f,.083f,.097f,BRASS,8);
   m.drum(foot+Y*(tall+.07f),.07f,.071f,.017f,BRASS,8);
   m.box(foot+Y*.02f,v(.23f,.05f,.23f),WEATHERED);
 }
 void handrail(V a,V b){
   int lengths=1+int(len(b-a)/2.3f);
   V way=unit(b-a);
   for(int k=0;k<lengths;k++){
     float shift=.023f*(d()-.5f);
     V u=mix(a,b,float(k)/lengths)+Y*shift,w=mix(a,b,float(k+1)/lengths)+Y*(shift+.017f*(d()-.5f));
     m.seed=.41f;
     pipe(u,w,.074f,BRASS,8);
     m.seed=.33f;
     if(k)pipe(u-way*.07f,u+way*.07f,.089f,BRONZE,8);
   }
 }
 void balustrade(float x,float z0,float y0,float z1,float y1){
   handrail(p(x,y0+1.05f,z0),p(x,y1+1.05f,z1));
   m.seed=.31f;
   for(float h:{.17f,.61f})bar(p(x,y0+h,z0),p(x,y1+h,z1),.045f,INK);
   int posts=int(fabsf(z1-z0)/1.33f)+1;
   for(int k=0;k<posts;k++){
     float t=(k+.5f)/posts,y=mix(y0,y1,t),z=mix(z0,z1,t);
     m.seed=.31f;
     bar(p(x,y-.27f,z),p(x,y+1.03f,z),.063f,INK);
     m.seed=.36f;
     span(x-.05f,x+.05f,y-.33f,y-.13f,z-.09f,z+.09f,BRONZE);
   }
 }
 void flight(float x0,float x1,float z0,float y0,float z1,float y1,int steps,bool outerRail=true){
   float run=(z1-z0)/steps,rise=(y1-y0)/steps,way=copysignf(1,run),going=fabsf(run);
   float paint=.27f+.11f*d(),wide=x1-x0;
   for(int k=0;k<steps;k++){
     float z=z0+run*(k+.5f),y=y0+rise*(k+1),lip=z-way*going*.53f;
     m.seed=.3f+.31f*d();
     bool mended=d()<.13f;
     span(x0+.06f,x1-.06f,y-.061f,y,z-going*.55f,z+going*.55f,mended?MARKETWALL_BOARD:GRATING);
     m.seed=.33f+.4f*d();
     span(x0+.06f,x1-.06f,y-.095f,y+.007f,lip-.033f,lip+.033f,WEATHERED);
     if(k%3==1)continue;
     m.seed=.63f;
     span(x0+.27f*wide+.1f*(d()-.5f),x1-.27f*wide+.1f*(d()-.5f),y-.01f,y+.014f,lip-.041f,lip+way*going*.37f,ALLOY);
   }
   for(float x:{x0,x1}){
     m.seed=paint;
     sheer(x-.031f,x+.031f,z0,y0+.39f,z1,y1+.05f,.37f,WEATHERED);
     m.seed=.42f;
     sheer(x-.071f,x+.071f,z0,y0+.43f,z1,y1+.09f,.045f,CLADDING);
     sheer(x-.071f,x+.071f,z0,y0+.05f,z1,y1-.3f,.045f,CLADDING);
     if(x==x1&&!outerRail)continue;
     balustrade(x,z0,y0+rise,z1,y1);
     for(int s:{0,1})newel(p(x,s?y1:y0,s?z1:z0),1.13f+(s?0:rise));
   }
 }
 void platform(float x0,float x1,float y,float z0,float z1,bool open0,bool open1){
   m.seed=.41f;
   span(x0,x1,y-.09f,y,z0,z1,GRATING);
   span(x0-.05f,x0+.07f,y-.31f,y+.09f,z0,z1,WEATHERED);
   for(float z:{z0,z1})span(x0,x1,y-.31f,y-.05f,z-.05f,z+.05f,WEATHERED);
   int joists=int((z1-z0)/.61f);
   m.seed=.36f;
   for(int k=1;k<joists;k++)span(x0,x1,y-.23f,y-.08f,mix(z0,z1,float(k)/joists)-.035f,mix(z0,z1,float(k)/joists)+.035f,CLADDING);
   m.seed=.6f;
   span(mix(x0,x1,.3f),mix(x0,x1,.8f),y-.02f,y+.013f,mix(z0,z1,.27f),mix(z0,z1,.71f),ALLOY);
   balustrade(x0,z0,y,z1,y);
   for(int s:{0,1})if(!(s?open1:open0)){
     float z=s?z1:z0;
     handrail(p(x0,y+1.05f,z),p(x1,y+1.05f,z));
     m.seed=.31f;
     for(float h:{.17f,.61f})bar(p(x0,y+h,z),p(x1,y+h,z),.045f,INK);
     newel(p(x0,y,z),1.13f);
   }
 }
 void eaves(float wall,float y,float reach,float half,float tone,float fall=.83f,float sweep=.47f){
   constexpr int turns=5,strips=8;
   auto at=[&](int k,float z){
     float t=float(k)/turns;
     float lift=.31f*ease(.62f,1.f,fabsf(z)/half)*t*t;
     return p(wall-reach*t,y-fall*t+sweep*t*t+lift,z);
   };
   m.seed=tone;
   for(int j=0;j<strips;j++){
     float a=half*(2.f*j/strips-1),b=half*(2.f*(j+1)/strips-1);
     for(int k=0;k<turns;k++)m.quad(at(k,a),at(k,b),at(k+1,b),at(k+1,a),MARKETWALL_TILE);
     m.quad(at(turns,a),at(turns,b),at(turns,b)-Y*.19f,at(turns,a)-Y*.19f,MARKETWALL_BOARD);
     m.quad(at(0,a)-Y*.19f,at(0,b)-Y*.19f,at(turns,b)-Y*.19f,at(turns,a)-Y*.19f,MARKETWALL_BOARD);
   }
   for(int s:{-1,1})for(int k=0;k<turns;k++)bar(at(k,half*s)-Y*.05f,at(k+1,half*s)-Y*.05f,.17f,MARKETWALL_BOARD);
 }
};

struct Promenade:Carpentry {
 enum Infill{BALUSTERS,PIPES,CROSS,BOARDS,CORRUGATED,MENDED};
 static constexpr float textiles[]={.0137f,.0507f,.3247f,.0836f,.0137f,.0685f,.356f,.115f};
 static constexpr float top=deck+1.33f;
 int bay,side;
 Kind type;
 bool access,stair,timber,dock;
 float from,to,paint,tone;
 Promenade(Mesh& dst,int b,int s):Carpentry{dst,place(b,s,v(0,0,0)),X*float(s),Z,b>6&&b<18,b>6,{key(b,s,173)}},
   bay(b),side(s),type(kind(b,s)),access(s<0&&b==underworld::accessBay),stair(hasFlight(b,s)),timber(pick(b,s,171)<.53f),
   dock(s<0&&b==7),from(9),to(9),paint(pick(b,s,172)),tone(.73f+.11f*pick(b,s,175)){
   if(access){from=-3.379f;to=3.379f;}
   else if(stair){
     float head=headOfFlight(b,s),end=head+climb(b,s)*landing;
     from=fminf(head,end);to=fmaxf(head,end);
   }
 }
 bool clear(float a,float b)const{return b<from-.13f||a>to+.13f;}
 void paving(){
   m.seed=rnd(1873+bay*71+side);
   span(18.97f,27.45f,ceiling,deck-.07f,-7.01f,7.01f,CLADDING);
   m.seed=.31f;
   span(19.28f,19.47f,deck-.1f,deck-.013f,-7.f,7.f,GRATING);
   float z=-7;
   while(z<7){
     float next=z+1.7f+1.9f*d(),kind=d();
     if(next>5.9f)next=7;
     m.seed=.73f+.27f*d();
     span(19.45f,27.4f,deck-.09f,deck-.003f-.013f*d(),z+.011f,next-.011f,kind<.77f?CLADDING:kind<.93f?WEATHERED:GRATING);
     z=next;
   }
   for(int k=0;k<3;k++){
     float x=20.03f+2.1f*d(),c=-5.9f+4.3f*k+3.1f*d(),w=.27f+.31f*d();
     m.seed=d();
     span(x-.31f,x+.31f,deck-.03f,deck+.011f,c-w,c+w,k%2?ALLOY:WEATHERED);
   }
 }
 void edge(){
   m.seed=.47f+.41f*paint;
   span(18.93f,19.29f,5.19f,5.99f,-7.01f,7.01f,WEATHERED);
   m.seed=.37f;
   span(18.79f,19.41f,5.11f,5.2f,-7.01f,7.01f,CLADDING);
   for(int k=0;k<10;k++){
     float z=-6.31f+1.402f*k;
     m.seed=.57f+.3f*d();
     fitted(18.82f,18.95f,5.19f,5.95f,z-.031f,z+.031f,WEATHERED);
   }
   for(float z:{-6.93f,.06f}){
     m.seed=.47f;
     span(18.87f,18.95f,5.31f,5.87f,z-.37f,z+.37f,BRONZE);
     for(int s:{-1,1})for(float y:{5.43f,5.75f})span(18.83f,18.88f,y-.035f,y+.035f,z+.23f*s-.035f,z+.23f*s+.035f,INK);
   }
   for(int k=0;k<5;k++){
     float a=-7+2.8f*k,sink=.019f*d();
     m.seed=.71f+.29f*d();
     fitted(18.72f,19.36f,deck-.14f-sink,deck-.035f-sink,a+.013f,a+2.787f,k%4==1?WEATHERED:CLADDING);
     fitted(18.69f,18.77f,deck-.23f-sink,deck-.05f-sink,a+.013f,a+2.787f,k%4==1?WEATHERED:CLADDING);
   }
   if(type==BARE)return;
   for(float z:{-4.61f,3.79f}){
     m.seed=.4f;
     pipe(p(19.05f,5.71f,z),p(18.61f,5.57f,z),.067f,BRASS,7);
     m.seed=.17f;
     fitted(18.915f,18.94f,5.2f,5.67f,z-.11f,z+.09f,FERRIC);
   }
   float box=-1.9f+3.1f*d();
   m.seed=.6f*d();
   span(18.7f,18.95f,5.35f,5.77f,box-.19f,box+.19f,ENAMEL);
   m.seed=.3f;
   pipe(p(18.86f,5.31f,box),p(18.86f,5.31f,6.99f),.041f,INK,5);
   pipe(p(18.86f,5.47f,-6.99f),p(18.86f,5.47f,box),.037f,BRASS,5);
   if(type!=PLANT)cable(18.91f,5.33f,-6.71f,6.71f);
 }
 void brackets(){
   for(int s:{-1,1}){
     float z=6.52f*s;
     m.seed=.36f;
     bar(p(20.47f,3.93f,z),p(19.01f,5.13f,z),.17f,WEATHERED);
     bar(p(20.47f,4.93f,z),p(19.87f,4.43f,z),.11f,WEATHERED);
     m.seed=.41f;
     for(float e:{-.05f,.05f})m.tri(p(20.45f,4.1f,z+e),p(20.45f,5.13f,z+e),p(19.17f,5.13f,z+e),CLADDING);
     span(20.36f,20.45f,3.71f,4.37f,z-.21f,z+.21f,BRONZE);
   }
   m.seed=.33f;
   for(float z:{-3.23f,0.f,3.23f})bar(p(20.51f,5.13f,z),p(19.03f,5.15f,z),.13f,WEATHERED);
   m.seed=.2f+.5f*paint;
   pipe(p(19.63f,4.97f,-7),p(19.63f,4.97f,7),.097f,ENAMEL,7);
   pipe(p(19.89f,4.99f,-7),p(19.89f,4.99f,7),.057f,BRASS,6);
   m.seed=.3f;
   for(float z:{-5.1f,-1.7f,1.7f,5.1f}){
     span(19.49f,19.99f,4.83f,4.89f,z-.05f,z+.05f,INK);
     for(float x:{19.51f,19.97f})bar(p(x,4.85f,z),p(x,5.45f,z),.041f,INK);
   }
 }
 void post(float z,bool gate){
   if(gate){newel(p(parapetLine,deck,z),1.41f);return;}
   if(timber){
     m.seed=tone;
     bar(p(parapetLine,deck-.11f,z),p(parapetLine,top-.03f,z),.121f,CLADDING);
   }else{
     m.seed=tone;
     for(float e:{-.057f,.057f})bar(p(parapetLine,deck-.11f,z+e),p(parapetLine,top,z+e),.047f,CLADDING);
     for(float h:{.31f,.87f})span(parapetLine-.03f,parapetLine+.03f,deck+h,deck+h+.07f,z-.07f,z+.07f,CLADDING);
   }
   m.seed=.3f+.2f*d();
   span(18.87f,19.31f,deck-.07f,deck+.05f,z-.12f,z+.12f,WEATHERED);
   bar(p(18.89f,deck-.35f,z),p(19.18f,deck+.37f,z),.061f,WEATHERED);
 }
 void infill(float a,float b,Infill what){
   float w=b-a,x=parapetLine,low=deck+.13f,high=top-.17f;
   U rod=what==CROSS?CLADDING:INK;
   m.seed=what==CROSS?tone:.31f;
   if(what!=CORRUGATED&&what!=BOARDS)for(float h:{low,high})bar(p(x,h,a),p(x,h,b),.047f,rod);
   switch(what){
   case BALUSTERS:
     for(int k=1;k<8;k++)bar(p(x,low,a+w*k/8),p(x,high,a+w*k/8),.037f,rod);
     break;
   case PIPES:
     bar(p(x,.5f*(low+high),a),p(x,.5f*(low+high),b),.047f,rod);
     break;
   case CROSS:
     bar(p(x-.01f,low,a),p(x-.01f,high,b),.047f,rod);bar(p(x+.01f,high,a),p(x+.01f,low,b),.047f,rod);
     m.seed=.4f;
     span(x-.05f,x+.05f,.5f*(low+high)-.09f,.5f*(low+high)+.09f,.5f*(a+b)-.09f,.5f*(a+b)+.09f,BRONZE);
     break;
   case BOARDS:{
     int n=5+d.choose(3);
     constexpr float paints[]={.78f,.13f,.24f,.92f,.66f};
     float coat=paints[d.choose(5)];
     for(int k=0;k<n;k++){
       float z=a+w*(k+.5f)/n,drop=.09f*d();
       m.seed=d()<.77f?coat:.64f+.2f*d();
       span(x-.047f,x-.013f,low-drop,high+.13f*d(),z-w*.45f/n,z+w*.45f/n,MARKETWALL_BOARD);
     }
     m.seed=.33f;
     for(float h:{low+.17f,high-.17f})span(x-.02f,x+.04f,h,h+.07f,a,b,MARKETWALL_BOARD);
     break;}
   case CORRUGATED:{
     int n=int(w/.11f);
     m.seed=d();
     U sheet=d()<.4f?ENAMEL:CLADDING;
     float lift=.07f*d();
     auto at=[&](int k,float y){return p(x-(k%2?.071f:.017f),y+lift*k/n,a+w*k/n);};
     for(int k=0;k<n;k++)m.quad(at(k,low-.05f),at(k+1,low-.05f),at(k+1,high),at(k,high),sheet);
     m.seed=.33f;
     for(float h:{low+.11f,high-.13f})span(x-.02f,x+.03f,h,h+.05f,a,b,INK);
     break;}
   default:
     for(int k=1;k<8;k++)if(k!=4&&k!=5)bar(p(x-(k==3?.09f:0),low,a+w*k/8),p(x,high,a+w*(k+(k==6?.7f:0))/8),.037f,rod);
     m.seed=.0137f;
     for(int k=0;k<3;k++){
       float y=low+.17f+.27f*k;
       bar(p(x-.03f,y,a),p(x-.04f,y-.09f,.5f*(a+b)),.027f,MARKETWALL_LINEN);
       bar(p(x-.04f,y-.09f,.5f*(a+b)),p(x-.03f,y+.03f,b),.027f,MARKETWALL_LINEN);
     }
   }
 }
 void shelf(float z,float w){
   constexpr float y=deck+.57f;
   m.seed=.31f+.33f*d();
   span(18.79f,19.2f,y-.047f,y,z-.5f*w,z+.5f*w,MARKETWALL_BOARD);
   m.seed=.32f;
   for(int s:{-1,1}){
     float c=z+s*(.5f*w-.11f);
     bar(p(18.83f,y-.05f,c),p(19.22f,deck+.17f,c),.039f,INK);
     bar(p(18.81f,y+.14f,c),p(19.22f,y+.14f,c),.029f,INK);
     bar(p(18.81f,y-.03f,c),p(18.81f,y+.16f,c),.029f,INK);
   }
   bar(p(18.81f,y+.14f,z-.5f*w),p(18.81f,y+.14f,z+.5f*w),.029f,INK);
   int n=int(w/.43f);
   for(int k=0;k<n;k++)pot(19.01f,y,z+w*((k+.5f)/n-.5f)+.05f*(d()-.5f),.113f+.053f*d());
 }
 void flowerBox(float z,float w){
   constexpr float y=top-.35f;
   float hue=d(),dye=textiles[d.choose(4)];
   bool glazed=d()<.61f;
   m.seed=glazed?.6f+.4f*d():d();
   span(18.83f,19.17f,y,y+.27f,z-.5f*w,z+.5f*w,glazed?CERAMIC:ENAMEL);
   m.seed=.4f;
   for(int s:{-1,1})bar(p(18.87f,y-.02f,z+.4f*w*s),p(19.23f,y+.3f,z+.4f*w*s),.037f,BRONZE);
   for(int k=0;k<5;k++)foliage(p(19.f,y+.23f,z+w*(.2f*k-.4f)),.29f+.11f*d(),6,k%2*.5f);
   for(int k=0;k<9;k++){
     V head=p(18.79f+.31f*d(),y+.37f+.27f*d(),z+w*((k+.2f+.6f*d())/9-.5f));
     m.seed=hue;
     leaf(p(19.f,y+.25f,z+w*((k+.5f)/9-.5f)),head,.031f);
     blossom(head,.093f+.043f*d(),dye);
   }
 }
 void cat(float z){
   m.seed=.2f;
   U fur=paint<.5f?INK:MARKETWALL_BOARD;
   if(fur!=INK)m.seed=.63f;
   float y=top+.05f,x=parapetLine;
   for(float c:{-.13f,-.07f,.09f,.15f})bar(p(x,y-.03f,z+c),p(x,y+.13f,z+c),.047f,fur);
   pipe(p(x,y+.17f,z-.19f),p(x,y+.19f,z+.17f),.081f,fur,8);
   m.drum(p(x-.01f,y+.17f,z+.24f),.13f,.067f,.055f,fur,8);
   for(int s:{-1,1})m.tri(p(x+.05f*s-.03f,y+.29f,z+.24f),p(x+.05f*s+.03f,y+.29f,z+.24f),p(x+.05f*s,y+.37f,z+.23f),fur);
   bar(p(x,y+.19f,z-.18f),p(x-.09f,y+.03f,z-.29f),.041f,fur);
   bar(p(x-.09f,y+.03f,z-.29f),p(x-.11f,y-.23f,z-.27f),.037f,fur);
 }
 void railing(){
   std::vector<float> marks;
   auto lay=[&](float a,float b){
     if(b-a<.2f)return;
     int n=int(fmaxf(1,roundf((b-a)/1.75f)));
     Infill common=paint<.17f?BALUSTERS:paint<.31f?CROSS:PIPES;
     for(int k=0;k<n;k++){
       float u=mix(a,b,float(k)/n),w=mix(a,b,float(k+1)/n);
       bool gate=(k==0&&a>-6.9f);
       post(u,gate);
       marks.push_back(.5f*(u+w));
       float odd=rich?d():1;
       infill(u,w,odd<.07f?BOARDS:odd<.1f?CORRUGATED:odd<.15f?MENDED:common);
     }
     if(b<6.9f)post(b,true);
     handrail(p(parapetLine,top,a),p(parapetLine,top,b));
   };
   if(from>8)lay(-7,7);else{lay(-7,from);lay(to,7);}
   if(!rich||type==PLANT||type==BARE)return;
   float pitch=.8f;
   int cats=pick(bay,side,174)<.23f?1:0;
   for(size_t k=0;k<marks.size();k++){
     float z=marks[k],what=d();
     if(dock&&z>1.5f&&z<5.5f)continue;
     if(what<.13f)shelf(z,1.13f+.37f*d());
     else if(what<.31f)hung(parapetLine,top+.071f,z+.2f*(d()-.5f),.93f+.5f*d(),.77f+.34f*d(),textiles[d.choose(8)]);
     else if(what<.34f){
       bicycle(p(18.99f,deck+.47f,z-.5f),along,d(),false);
       m.seed=.4f;
       for(float e:{-.13f,.25f})bar(p(parapetLine,top-.03f,z+e),p(18.98f,deck+.95f,z+e),.041f,BRONZE);
     }
     else if(what<.55f)flowerBox(z,1.37f);
     else if(cats){cat(z);cats=0;}
     else if(what<.62f)for(int j=0;j<2;j++)trailer(p(19.07f,deck+.05f,z+pitch*(j-.5f)),.61f+.43f*d(),d());
   }
   if(from>8&&!dock&&d()<.83f){
     bool lowSign=type==HOMES&&hasEmblem(bay,side);
     float z=-5.25f+3.5f*(lowSign?2:d.choose(3));
     m.seed=.33f;
     for(float e:{0.f,3.5f})bar(p(parapetLine,deck+.1f,z+e),p(parapetLine,deck+2.71f,z+e),.071f,WEATHERED);
     washing(p(parapetLine,deck+2.67f,z),p(parapetLine,deck+2.67f,z+3.5f),4);
   }
 }
 void streetStair(){
   if(!stair)return;
   float way=float(climb(bay,side)),head=headOfFlight(bay,side),end=head+way*landing;
   flight(flightInner,flightOuter,-head,0,head,deck,34);
   platform(flightInner,18.99f,deck,fminf(head,end),fmaxf(head,end),way>0,way<0);
   m.seed=.38f;
   for(float z:{0.f,end-way*.13f}){
     float t=z==0?.5f:1;
     for(float x:{flightInner,flightOuter}){
       bar(p(x,0,z),p(x,deck*t-.2f,z),.19f,WEATHERED);
       span(x-.21f,x+.21f,0,.07f,z-.21f,z+.21f,WEATHERED);
     }
     bar(p(flightInner,.31f*t+.1f,z),p(flightOuter,deck*t-.4f,z),.083f,CLADDING);
     bar(p(flightOuter,.31f*t+.1f,z),p(flightInner,deck*t-.4f,z),.083f,CLADDING);
   }
   for(float x:{flightInner,flightOuter})bar(p(x,deck-1.71f,end-way*.13f),p(x,deck-.27f,head-way*1.3f),.11f,WEATHERED);
   m.seed=.4f;
   span(flightInner-.13f,flightOuter+.13f,0,.11f,-head-way*.9f,-head+way*.3f,BASALT);
   if(!rich)return;
   float yard=head-way*1.9f;
   for(int k=0;k<4;k++){
     m.seed=d();
     float z=yard-way*.71f*k,h=.5f+.37f*d();
     if(k%2)m.drum(p(17.4f+.3f*d(),0,z),h+.21f,.29f,.27f,ENAMEL,10);
     else span(17.1f,17.9f,0,h,z-.3f,z+.3f,WORKTOP);
   }
   V foot=p(flightInner-.09f,1.93f,head-way*2.3f);
   pot(flightInner+.33f,deck+.01f,mix(head,end,.5f),.16f);
   bicycle(v(foot.x,.34f,foot.z),along*-way,d(),false);
 }
 void build(){
   paving();
   edge();
   brackets();
   railing();
   streetStair();
 }
};

struct Facade:Carpentry {
 int bay,side;
 Kind type;
 Facade(Mesh& dst,int b,int s):Carpentry{dst,place(b,s,v(0,0,0)),X*float(s),Z,b>6&&b<18,b>6,{key(b,s,97)}},
   bay(b),side(s),type(kind(b,s)){}
 void lamp(int k){
   Fixture f=fixture(bay,side,k);
   V q=local(bay,side,f.p);
   float glow=f.hue.z>.5f?.86f:f.hue.y<.5f?.55f:.2f;
   bool pendant=(type==TEAROOM&&k<5)||(type==WORKSHOP&&k<2);
   if(pendant){
     float top=type==WORKSHOP?15.27f:k<3?9.95f:9.51f;
     m.seed=.3f;
     bar(p(q.x,q.y+.15f,q.z),p(q.x,top,q.z),.043f,INK);
     if(type==WORKSHOP){
       m.drum(p(q.x,q.y+.05f,q.z),.41f,.67f,.13f,ENAMEL,14);
       m.seed=glow;
       m.drum(p(q.x,q.y-.09f,q.z),.15f,.51f,.57f,MARKETWALL_LAMP,14);
     }else{
       m.drum(p(q.x,q.y+.23f,q.z),.09f,.21f,.13f,INK,10);
       m.seed=glow;
       m.drum(p(q.x,q.y-.17f,q.z),.41f,.23f,.23f,MARKETWALL_LAMP,10);
       m.seed=.3f;
       m.drum(p(q.x,q.y-.23f,q.z),.07f,.13f,.2f,INK,10);
     }
     return;
   }
   m.seed=.34f;
   bar(p(q.x+(type==WORKSHOP&&k==2?1.1f:.43f),q.y+.21f,q.z),p(q.x,q.y+.21f,q.z),.059f,INK);
   m.drum(p(q.x,q.y+.09f,q.z),.15f,.25f,.09f,INK,10);
   m.seed=glow;
   m.drum(p(q.x,q.y-.13f,q.z),.23f,.11f,.16f,MARKETWALL_LAMP,10);
 }
 void sign(){
   if(!hasEmblem(bay,side))return;
   Emblem e=emblem(bay,side);
   V q=local(bay,side,e.p);
   float a=e.wide*.5f,b=e.tall*.5f;
   m.seed=.29f;
   span(q.x-a-.07f,q.x+a+.07f,q.y-b-.07f,q.y+b+.07f,q.z-.07f,q.z+.07f,INK);
   m.seed=(e.design+.5f)/8;
   for(int s:{-1,1})m.panel(e.p+Z*(.083f*s),X*a,Y*b,MARKETWALL_SIGN);
   m.seed=.4f;
   float wall=type==HOMES?23.4f:type==TEAROOM?21.6f:20.5f;
   for(int s:{-1,1})bar(p(q.x+a,q.y+s*b*.71f,q.z),p(wall+.05f,q.y+s*b*.71f,q.z),.067f,BRONZE);
   bar(p(q.x+a*.2f,q.y+b,q.z),p(wall+.05f,q.y+b+.63f*(wall-q.x),q.z),.049f,BRONZE);
 }

 void roof(const House& h,float front,float paint){
   float eave=h.floor[h.levels],back=oldWall+.1f,z0=h.z-h.half,z1=h.z+h.half;
   int shape=type==HOMES?int(3*pick(bay,side,81+int(h.z))):0;
   float tone=turnover(paint*5.3f);
   if(shape==1){
     float ridge=eave+.71f*h.half;
     m.seed=paint;
     m.tri(p(front,eave,z0),p(front,ridge,h.z),p(front,eave,z1),MARKETWALL_PLASTER);
     for(int s:{-1,1}){
       V low=p(front-.47f,eave-.21f,h.z+s*(h.half+.2f)),high=p(front-.47f,ridge+.05f,h.z);
       V rear=X*(side*(back-front+.47f));
       m.seed=tone;
       m.quad(low,high,high+rear,low+rear,MARKETWALL_TILE);
       m.quad(low-Y*.17f,high-Y*.17f,high+rear-Y*.17f,low+rear-Y*.17f,MARKETWALL_BOARD);
       m.seed=sat(paint+.27f);
       bar(low-Y*.08f,high-Y*.08f,.21f,MARKETWALL_BOARD);
       pipe(low+Y*.02f,low+rear+Y*.02f,.087f,BRONZE,7);
     }
     m.seed=.44f;
     bar(p(front-.51f,ridge+.07f,h.z),p(back,ridge+.07f,h.z),.17f,MARKETWALL_TILE);
     window(front,eave+.31f,h.z,.83f,.97f,sat(paint+.27f),0);
     chimney(24.81f,eave+.5f,z0+1.07f,1.63f);
   }else if(shape==0){
     float reach=back-front+.53f,rise=.63f*reach;
     V a=p(front-.53f,eave-.09f,z0-.09f),b=p(front-.53f,eave-.09f,z1+.09f);
     V c=p(back,eave-.09f+rise,z1+.09f),q=p(back,eave-.09f+rise,z0-.09f);
     m.seed=tone;
     m.quad(a,b,c,q,MARKETWALL_TILE);
     m.quad(a-Y*.15f,b-Y*.15f,c-Y*.15f,q-Y*.15f,MARKETWALL_BOARD);
     for(int s:{-1,1}){
       float z=h.z+s*(h.half-.02f);
       m.seed=paint;
       m.tri(p(front,eave-.05f,z),p(back,eave-.05f,z),p(back,eave+rise-.2f,z),MARKETWALL_PLASTER);
       m.seed=sat(paint+.27f);
       bar(p(front-.53f,eave-.13f,h.z+s*(h.half+.07f)),p(back,eave-.13f+rise,h.z+s*(h.half+.07f)),.19f,MARKETWALL_BOARD);
     }
     pipe(p(front-.57f,eave-.11f,z0-.05f),p(front-.57f,eave-.11f,z1+.05f),.093f,BRONZE,7);
     if(back-front>1.5f&&type==HOMES){
       float x=front+.31f;
       m.seed=paint;
       span(x,back,eave,eave+1.61f,h.z-.71f,h.z+.71f,MARKETWALL_PLASTER);
       window(x,eave+.41f,h.z,.87f,.93f,sat(paint+.27f),0);
       m.seed=tone;
       V peak=p(x-.23f,eave+2.13f,h.z),run=X*(side*(back-x+.23f));
       for(int s:{-1,1}){
         V foot=p(x-.23f,eave+1.53f,h.z+s*.93f);
         m.quad(foot,peak,peak+run,foot+run,MARKETWALL_TILE);
       }
       m.seed=paint;
       m.tri(p(x,eave+1.6f,h.z-.71f),p(x,eave+2.05f,h.z),p(x,eave+1.6f,h.z+.71f),MARKETWALL_PLASTER);
     }
     chimney(25.01f,eave+.4f*rise,z1-.93f,1.31f+.4f*rise);
   }else{
     m.seed=.42f;
     span(front-.21f,back,eave,eave+.19f,z0-.05f,z1+.05f,BASALT);
     m.seed=sat(paint+.27f);
     span(front-.11f,front+.07f,eave+.17f,eave+.79f,z0,z1,MARKETWALL_PLASTER);
     float room=back-front;
     tank(front+.53f*room,eave+.71f,h.z+1.27f,fminf(.93f,.41f*room),1.61f);
     for(int s:{-1,1})bar(p(front+.53f*room+.4f*s,eave+.1f,h.z+1.27f),p(front+.53f*room+.4f*s,eave+.73f,h.z+1.27f),.17f,INK);
     for(int k=0;k<3;k++)pot(front-.02f,eave+.78f,h.z-2.27f+.71f*k,.17f);
     washing(p(front+.41f,eave+2.13f,z0+.23f),p(front+.41f,eave+2.23f,h.z+.31f),3);
     m.seed=.31f;
     for(float z:{z0+.23f,h.z+.31f})bar(p(front+.41f,eave+.13f,z),p(front+.41f,eave+2.31f,z),.071f,WEATHERED);
   }
   float z=h.z+(pick(bay,side,86)<.5f?-1:1)*(h.half-.23f);
   m.seed=.4f;
   for(int k=h.levels-1;k>0;k--){
     float x=h.front[k]-.13f,low=h.floor[k]-(k>1?.1f:0);
     pipe(p(x,h.floor[k+1]-.1f,z),p(x,low,z),.071f,BRONZE,7);
     if(k>1)pipe(p(x,low+.05f,z),p(h.front[k-1]-.13f,low-.13f,z),.071f,BRONZE,7);
   }
 }
 void home(int j){
   House h=house(bay,side,j);
   float paint=pick(bay,side,21+j),trim=pick(bay,side,25+j);
   float z0=h.z-h.half,z1=h.z+h.half;
   for(int k=1;k<h.levels;k++){
     float x=h.front[k];
     bool timber=k==h.levels-1&&pick(bay,side,33+j)<.41f;
     m.seed=timber?trim:paint;
     span(x,oldWall+.1f,h.floor[k]-.04f,h.floor[k+1],z0,z1,timber?MARKETWALL_BOARD:MARKETWALL_PLASTER);
     m.seed=.39f;
     fitted(x-.09f,x+.03f,h.floor[k+1]-.21f,h.floor[k+1]-.03f,z0,z1,timber?MARKETWALL_BOARD:BASALT);
     if(k>1&&x<h.front[k-1]-.11f){
       m.seed=sat(trim+.21f);
       for(int s=-1;s<=1;s++){
         float z=h.z+s*(h.half-.31f);
         bar(p(h.front[k-1]+.05f,h.floor[k]-.87f,z),p(x+.21f,h.floor[k]-.05f,z),.17f,MARKETWALL_BOARD);
         span(x-.05f,h.front[k-1]+.05f,h.floor[k]-.23f,h.floor[k]-.03f,z-.09f,z+.09f,MARKETWALL_BOARD);
       }
     }
   }
   float x=h.front[1],door=doorway(bay,side,j);
   entrance(x,deck,door,1.07f,2.11f,trim);
   float away=door<h.z?1.f:-1.f;
   m.seed=.5f;
   m.panel(plate(bay,side,j).p,Y*(plateTall*.5f),Z*(plateWide*.5f),MARKETWALL_PLATE);
   span(x-.08f,x+.02f,deck+1.87f-plateTall*.5f-.03f,deck+1.87f+plateTall*.5f+.03f,
        door+away*.93f-plateWide*.5f-.03f,door+away*.93f+plateWide*.5f+.03f,BRONZE);
   float shop=door+away*2.83f;
   window(x,deck+.93f,shop,1.83f,1.51f,sat(trim+.27f),d()<.5f?2:0);
   if(d()<.67f)awning(x-.05f,deck+2.93f,shop,2.31f,1.13f,d());
   pot(x-.37f,deck,door-away*1.07f,.19f);
   if(rich){
     if(d()<.71f)footwear(x,door,2);
     if(d()<.4f)broom(x,door+away*.71f);
     if(j&&d()<.6f)bicycle(p(x-.27f,deck+.345f,-.51f),along,d(),true);
     else if(j)crates(x-.31f,-.1f,1+d.choose(2));
   }
   if(d()<.6f)pot(x-.41f,deck,shop+away*1.23f,.27f);
   if(d()<.55f){
     m.seed=trim;
     span(x-.73f,x-.29f,deck+.41f,deck+.49f,shop-.71f,shop+.71f,MARKETWALL_BOARD);
     for(int s:{-1,1})span(x-.67f,x-.33f,deck,deck+.42f,shop+s*.57f-.05f,shop+s*.57f+.05f,INK);
   }
   for(int k=2;k<h.levels;k++){
     float front=h.front[k],y=h.floor[k],room=h.floor[k+1]-y;
     if(front>h.front[k-1]+.5f){
       float edge=h.front[k-1]+.07f;
       m.seed=.3f;
       bar(p(edge,y+1.01f,z0+.05f),p(edge,y+1.01f,z1-.05f),.07f,INK);
       bar(p(edge,y+.53f,z0+.05f),p(edge,y+.53f,z1-.05f),.047f,INK);
       for(int s=0;s<7;s++)bar(p(edge,y-.03f,mix(z0+.05f,z1-.05f,s/6.f)),p(edge,y+1.03f,mix(z0+.05f,z1-.05f,s/6.f)),.055f,INK);
       for(int s=0;s<4;s++)if(d()<.7f)pot(edge+.33f,y,z0+.5f+1.61f*s+.3f*d(),.17f+.11f*d());
       washing(p(front-.17f,y+2.01f,z0+.13f),p(front-.17f,y+2.03f,z1-.13f),4);
       for(float z:{z0+.13f,z1-.13f})bar(p(front+.03f,y+2.02f,z),p(front-.21f,y+2.02f,z),.049f,INK);
     }
     Upper style=upper(bay,side,j,k);
     float turn=turned(bay,side,j,k);
     if(style==BALCONY){
       balcony(front,y+.03f,h.z+turn*1.17f,2.63f,1.09f+.17f*d(),d()<.37f,sat(trim+.27f));
       entrance(front,y,h.z+turn*.73f,.93f,1.93f,sat(trim+.13f));
       window(front,y+.87f,h.z-turn*1.53f,1.13f,1.41f,trim,d()<.5f?3:1);
       if(d()<.5f)pole(front,y+2.61f,h.z-turn*2.63f,1.93f);
     }else if(style==ORIEL){
       oriel(front,y+.41f,h.z,2.71f,room-.97f,.71f,trim);
       pole(front,y+2.53f,h.z-turn*2.23f,1.71f+.4f*d());
     }else{
       for(int s:{-1,1})window(front,y+.87f,h.z+s*1.43f,1.09f,1.43f,trim,1+(d()<.6f?2:0));
       if(d()<.6f)pole(front,y+2.57f,h.z+turn*2.61f,1.83f+.3f*d());
     }
   }
   roof(h,h.front[h.levels-1],paint);
 }

 void arch(float x,float y,float extent,float rise,float top,U stone){
   auto vertex=[&](float a,float r,float dx){
     return p(x+dx,y+(rise+r)*sinf(a),(extent+r)*cosf(a));
   };
   constexpr int stones=19;
   for(int i=0;i<stones;i++){
     float a=(i+.018f)*PI/stones,b=(i+.982f)*PI/stones;
     float e=i==9?.984f:.674f;
     U mat=i==9?BRONZE:stone;
     m.seed=.19f+.48f*d();
     V a0=vertex(a,0,0),b0=vertex(b,0,0),a1=vertex(a,e,0),b1=vertex(b,e,0);
     m.quad(a0,b0,b1,a1,mat);
     m.quad(a0,b0,b0+X*(side*4.5f),a0+X*(side*4.5f),BRICK);
     m.quad(a1,b1,b1+X*(side*1.25f),a1+X*(side*1.25f),BASALT);
     m.quad(a0,a1,a1+X*float(side),a0+X*float(side),BASALT);
     m.quad(b0,b1,b1+X*float(side),b0+X*float(side),BASALT);
     bar(vertex(a,.101f,-.062f),vertex(b,.101f,-.062f),.117f,BRONZE);
     float from=i*PI/stones,to=(i+1)*PI/stones;
     V u=vertex(from,.6f,.11f),w=vertex(to,.6f,.11f);
     m.seed=.47f;
     m.quad(u,w,v(w.x,top,w.z),v(u.x,top,u.z),BRICK);
   }
 }
 void workshop(){
   House h=house(bay,side,0);
   float top=h.floor[2],end=5.98f;
   m.seed=.41f;
   for(int s:{-1,1}){
     span(20.43f,24.77f,ceiling-.1f,top,s*6.01f,s*6.97f,BASALT);
     span(20.11f,20.61f,.3f,11.02f,s*6.13f,s*6.83f,BRONZE);
     span(19.97f,22.37f,10.81f,11.27f,s*5.94f,s*6.99f,CLADDING);
     m.seed=.57f;
     span(24.77f,29.3f,deck,top,s*end,s*(end+.93f),BRICK);
   }
   arch(20.27f,11.3f,5.975f,3.38f,top,bay%2?BASALT:BRICK);
   m.seed=.62f;
   span(29.21f,29.7f,deck,top,-end,end,BRICK);
   m.seed=.35f;
   span(24.7f,29.3f,top-.21f,top,-end,end,WEATHERED);
   span(20.38f,29.3f,top,top+.27f,-6.97f,6.97f,BASALT);
   span(20.2f,20.5f,top-.31f,top+.35f,-6.97f,6.97f,CLADDING);
   span(27.4f,29.3f,ceiling,deck,-end,end,CLADDING);
   m.seed=.71f;
   span(27.33f,29.17f,10.21f,10.37f,-end,end,GRATING);
   for(int k=0;k<5;k++)bar(p(29.2f,9.31f,-5.f+2.5f*k),p(27.43f,10.23f,-5.f+2.5f*k),.13f,INK);
   for(float y:{10.86f,11.31f})bar(p(27.41f,y,-end),p(27.41f,y,end),.057f,BRASS);
   for(int k=0;k<8;k++)bar(p(27.41f,10.3f,-5.6f+1.6f*k),p(27.41f,11.33f,-5.6f+1.6f*k),.059f,INK);
   for(int k=0;k<4;k++){
     float z=-4.41f+2.93f*k;
     window(29.21f,11.27f,z,1.93f,2.41f,.31f,0);
   }
   m.seed=.27f;
   span(27.91f,29.11f,deck+.83f,deck+.97f,1.13f,5.71f,MARKETWALL_BOARD);
   for(float z:{1.31f,3.41f,5.53f})span(28.01f,29.03f,deck,deck+.85f,z-.09f,z+.09f,WEATHERED);
   span(28.31f,29.03f,deck+.13f,deck+.7f,1.6f,3.1f,ENAMEL);
   m.seed=.66f;
   span(29.09f,29.2f,deck+1.17f,deck+2.61f,1.23f,5.61f,MARKETWALL_BOARD);
   if(rich)for(int k=0;k<13;k++){
     float y=deck+1.41f+.41f*(k%3),z=1.61f+.31f*k;
     m.seed=d();
     if(k%4==1)m.tube(p(29.03f,y,z),p(29.1f,y,z),.17f,.17f,BRASS,9);
     else span(29.01f,29.1f,y-.2f,y+.17f,z-.053f,z+.053f,k%2?ALLOY:BRONZE);
   }
   for(int k=0;k<4;k++){
     m.seed=d();
     span(28.33f+.1f*d(),28.81f,deck+.97f,deck+1.19f+.21f*d(),1.51f+1.03f*k,2.07f+1.03f*k,k%2?ENAMEL:WEATHERED);
   }
   V hub=p(26.61f,deck+1.63f,-3.03f);
   V axle=unit(v(-side*.79f,.0f,-.61f));
   m.seed=.38f;
   m.tube(hub-axle*.61f,hub+axle*.57f,.47f,.53f,BRONZE,14);
   m.tube(hub+axle*.57f,hub+axle*.77f,.31f,.24f,BRASS,14);
   V u=unit(cross(Y,axle)),w=cross(axle,u);
   for(int k=0;k<18;k++){
     float a=2*PI*k/18,b=2*PI*(k+1)/18;
     V r0=u*cosf(a)+w*sinf(a),r1=u*cosf(b)+w*sinf(b);
     bar(hub+r0*1.31f,hub+r1*1.31f,.19f,WEATHERED);
     if(k%2==0){
       V twist=cross(axle,r0);
       m.seed=.61f;
       m.quad(hub+r0*.46f-twist*.11f-axle*.19f,hub+r0*.46f+twist*.11f+axle*.19f,
              hub+r0*1.23f+twist*.21f+axle*.09f,hub+r0*1.23f-twist*.21f-axle*.09f,ALLOY);
     }
   }
   m.seed=.33f;
   for(int s:{-1,1}){
     bar(hub-Y*.41f+u*(.3f*s),p(26.61f,deck,-3.03f)+u*(1.03f*s),.15f,PAINT);
     bar(p(26.61f,deck+.07f,-3.03f)+u*(1.03f*s)-axle*.6f,p(26.61f,deck+.07f,-3.03f)+u*(1.03f*s)+axle*.6f,.13f,INK);
   }
   m.seed=.73f;
   bar(p(24.93f,14.13f,-.93f),p(29.2f,14.13f,-.93f),.31f,PAINT);
   bar(p(20.1f,14.53f,-.93f),p(24.97f,14.13f,-.93f),.23f,PAINT);
   m.seed=.4f;
   span(25.53f,26.07f,13.63f,14.01f,-1.21f,-.65f,INK);
   for(int s:{-1,1})bar(p(25.8f+.09f*s,13.7f,-.93f),p(25.8f+.09f*s,10.53f,-.93f),.047f,INK);
   span(25.57f,26.03f,10.13f,10.55f,-1.13f,-.73f,BRASS);
   m.tube(p(25.8f,9.71f,-1.31f),p(25.8f,9.71f,-.55f),.43f,.43f,WEATHERED,12);
   bar(p(25.8f,10.17f,-.93f),p(25.8f,9.93f,-.93f),.09f,INK);
   m.seed=.52f;
   for(int k=0;k<4;k++){
     float z=-5.31f+.35f*k;
     float tall=1.37f+.2f*d();
     m.drum(p(28.61f,deck,z),tall,.16f,.15f,k%2?ENAMEL:ALLOY,9);
     m.drum(p(28.61f,deck+tall,z),.15f,.13f,.05f,BRASS,8);
   }
   figure(27.31f,deck,2.83f,side*PI*.5f+.3f);
   figure(25.63f,deck,-2.31f,side*.9f+PI);
   figure(27.91f,10.37f,-1.7f,outward());
   if(bay%2){
     m.seed=d();
     for(int k=0;k<5;k++)span(24.31f+.1f*d(),24.97f,deck+.31f*k,deck+.31f*(k+1)-.03f,4.63f,5.57f,k%2?WORKTOP:WEATHERED);
   }
   float x=h.front[2],roofLine=h.floor[3];
   m.seed=.36f;
   span(x,oldWall+.1f,top+.2f,roofLine,-5.91f,5.91f,CLADDING);
   for(int k=0;k<6;k++)window(x,top+.83f,-4.79f+1.917f*k,1.51f,2.07f,.13f,0);
   m.seed=.44f;
   for(int k=0;k<3;k++){
     float a=-5.91f+3.94f*k,b=a+3.94f;
     V lo0=p(x-.21f,roofLine,a),lo1=p(oldWall+.1f,roofLine,a),hi0=p(x-.21f,roofLine+1.73f,b),hi1=p(oldWall+.1f,roofLine+1.73f,b);
     m.quad(lo0,hi0,hi1,lo1,MARKETWALL_TILE);
     m.tri(p(x,roofLine,a),p(x,roofLine,b),p(x,roofLine+1.61f,b),CLADDING);
     sideGlass(x-.1f,oldWall,roofLine+.13f,roofLine+1.61f,b-.02f);
     m.seed=.44f;
     bar(p(x-.21f,roofLine+1.75f,b),p(oldWall,roofLine+1.75f,b),.15f,BRONZE);
     bar(lo0,hi0,.13f,BRONZE);
   }
   m.seed=.58f;
   bar(p(25.6f,16.71f,3.07f),p(18.93f,16.71f,3.07f),.37f,PAINT);
   bar(p(22.8f,18.51f,3.07f),p(19.61f,16.87f,3.07f),.17f,INK);
   span(19.33f,19.97f,16.17f,16.55f,2.71f,3.43f,INK);
   bar(p(19.65f,16.2f,3.07f),p(19.65f,13.41f,3.07f),.071f,INK);
   span(19.43f,19.87f,13.03f,13.43f,2.89f,3.25f,BRASS);
   for(float z:{-5.1f,5.23f})pot(x-.61f,top+.27f,z,.27f);
 }
 void tearoom(){
   House h=house(bay,side,0);
   float end=h.half,roofed=9.93f;
   m.seed=.31f;
   for(int s:{-1,1}){
     span(23.31f,29.3f,deck,h.floor[2],s*(end-.13f),s*(end+.95f),MARKETWALL_BOARD);
     span(22.97f,23.43f,deck,h.floor[2],s*(end-.23f),s*(end+.13f),MARKETWALL_BOARD);
     span(23.23f,23.49f,deck,roofed,s*1.93f-.11f,s*1.93f+.11f,MARKETWALL_BOARD);
   }
   m.seed=.14f;
   span(28.93f,29.5f,deck,h.floor[2],-end,end,MARKETWALL_PLASTER);
   m.seed=.48f;
   span(22.67f,29.f,deck-.02f,deck+.13f,-end,end,MARKETWALL_BOARD);
   span(23.17f,29.3f,roofed,h.floor[2]+.05f,-end-.1f,end+.1f,MARKETWALL_BOARD);
   for(int k=0;k<5;k++)span(23.3f,29.f,roofed-.23f,roofed+.03f,-4.8f+2.4f*k-.1f,-4.8f+2.4f*k+.1f,MARKETWALL_BOARD);
   m.seed=.77f;
   span(24.61f,25.33f,deck+.13f,deck+1.09f,-5.63f,-2.31f,MARKETWALL_BOARD);
   span(24.47f,25.43f,deck+1.07f,deck+1.17f,-5.71f,-2.23f,WORKTOP);
   for(int row=0;row<3;row++){
     float y=deck+1.21f+.63f*row;
     m.seed=.36f;
     span(28.47f,28.97f,y-.07f,y,-5.53f,2.61f,MARKETWALL_BOARD);
     int n=rich?9:0;
     for(int k=0;k<n;k++){
       m.seed=d();
       float r=.12f+.06f*d(),t=.23f+.17f*d();
       m.drum(p(28.69f,y,-5.21f+.89f*k+.21f*d()),t,r,r*.71f,POTTERY,6);
     }
   }
   m.seed=.36f;
   for(int k=0;k<4;k++)span(28.43f,28.55f,deck+.1f,deck+2.61f,-5.53f+2.7f*k-.05f,-5.53f+2.7f*k+.05f,MARKETWALL_BOARD);
   if(rich)for(int k=0;k<4;k++){
     m.seed=d();
     float z=-5.31f+.79f*k;
     m.drum(p(24.93f,deck+1.17f,z),.31f,.19f,.13f,k%2?BRASS:POTTERY,9);
     m.drum(p(24.93f,deck+1.47f,z),.09f,.14f,.03f,BRONZE,9);
   }
   for(int k=0;k<3;k++){
     float x=k==2?26.91f:24.71f,z=k==2?3.27f:.39f+3.47f*k;
     m.seed=.64f;
     m.drum(p(x,deck+.13f,z),.67f,.09f,.07f,INK,8);
     m.drum(p(x,deck+.79f,z),.071f,.57f,.59f,MARKETWALL_BOARD,11);
     for(int s=0;s<3;s++){
       float a=2.1f*s+.5f+k;
       m.seed=.2f+.3f*s;
       m.drum(p(x+.93f*cosf(a),deck+.13f,z+.93f*sinf(a)),.47f,.17f,.23f,MARKETWALL_BOARD,7);
     }
     m.seed=d();
     if(rich)m.drum(p(x+.1f,deck+.86f,z-.07f),.21f,.13f,.08f,POTTERY,8);
     figure(x+.83f,deck+.13f,z+.13f,outward()+.6f*(d()-.5f));
   }
   figure(25.83f,deck+.13f,-3.73f,outward());
   figure(23.93f,deck+.13f,-3.11f,outward()+PI);
   eaves(23.4f,10.29f,2.61f,end+.33f,.62f);
   m.seed=.31f;
   for(int k=-2;k<=2;k++)bar(p(23.45f,9.03f,k*2.79f),p(21.53f,9.79f,k*2.79f),.13f,MARKETWALL_BOARD);
   bar(p(21.83f,9.53f,-5.7f),p(21.83f,9.53f,5.7f),.13f,MARKETWALL_BOARD);
   float x=h.front[2],y=h.floor[2]+.31f,head=h.floor[3]-.47f;
   m.seed=.18f;
   span(x,oldWall+.1f,y-.41f,y+.71f,-5.71f,5.71f,MARKETWALL_BOARD);
   span(x-.05f,oldWall+.1f,head,h.floor[3],-5.76f,5.76f,MARKETWALL_BOARD);
   span(23.f,oldWall+.1f,y,head+.1f,-5.67f,5.67f,MARKETWALL_BOARD);
   for(int s:{-1,1})sideGlass(x+.09f,23.f,y+.71f,head,s*5.63f);
   for(int k=0;k<9;k++){
     float a=-5.61f+11.22f*k/9,b=-5.61f+11.22f*(k+1)/9;
     glass(x+.05f,y+.71f,head,a,b);
     m.seed=.18f;
     span(x-.05f,x+.09f,y+.71f,head,a-.05f,a+.05f,MARKETWALL_BOARD);
   }
   span(x-.05f,x+.09f,y+.71f,head,5.53f,5.67f,MARKETWALL_BOARD);
   for(float t:{.29f,.71f})span(x-.03f,x+.07f,mix(y+.71f,head,t)-.03f,mix(y+.71f,head,t)+.03f,-5.61f,5.61f,MARKETWALL_BOARD);
   for(int s:{-1,1})for(int k=0;k<3;k++){
     float z=s*(1.31f+1.9f*k);
     bar(p(23.35f,9.99f,z),p(x+.13f,y-.33f,z),.15f,MARKETWALL_BOARD);
   }
   eaves(23.7f,h.floor[3]+.61f,2.73f,5.98f,.62f);
   float top=h.front[3];
   m.seed=.86f;
   span(top,oldWall+.1f,h.floor[3]-.1f,h.floor[4],-4.31f,4.31f,MARKETWALL_PLASTER);
   for(int k=-1;k<=1;k++)window(top,h.floor[3]+1.03f,k*2.67f,1.27f,1.37f,.18f,k?1:3);
   eaves(25.6f,h.floor[4]+1.13f,2.71f,4.79f,.62f);
   m.seed=.62f;
   for(int s:{-1,1})m.tri(p(top,h.floor[4]-.05f,s*4.3f),p(25.6f,h.floor[4]-.05f,s*4.3f),p(25.4f,h.floor[4]+.83f,s*4.3f),MARKETWALL_PLASTER);
   for(int s:{-1,1}){
     m.seed=.3f;
     float z=5.13f*s;
     pot(24.41f,h.floor[3]+.02f,z,.31f);
   }
   for(int s:{-1,1})pot(22.79f,deck+.13f,s*5.41f,.31f);
   washing(p(top+.13f,h.floor[3]+2.71f,4.3f),p(oldWall+.03f,h.floor[3]+2.51f,5.89f),2);
 }

 void stairway(){
   House h=house(bay,side,0);
   float x=h.front[1],roofLine=h.floor[4],paint=pick(bay,side,21);
   m.seed=.29f+.3f*paint;
   span(x,oldWall+.1f,deck-.05f,roofLine,-h.half,h.half,BRICK);
   m.seed=paint;
   span(x-.07f,x+.03f,deck,deck+1.31f,-h.half,h.half,MARKETWALL_PLASTER);
   m.seed=.4f;
   span(x-.23f,oldWall+.1f,roofLine,roofLine+.29f,-h.half-.11f,h.half+.11f,BASALT);
   for(float y:{h.floor[2]-.11f,h.floor[3]-.11f})span(x-.11f,x+.03f,y-.17f,y+.05f,-h.half,h.half,BASALT);
   entrance(x,deck,-4.13f,1.13f,2.17f,.09f);
   m.seed=.63f;
   for(int k=0;k<2;k++){
     float z=-1.79f+2.53f*k;
     span(x-.13f,x+.03f,deck+.13f,deck+2.41f,z-1.07f,z+1.07f,SHUTTER);
     span(x-.33f,x+.03f,deck+2.39f,deck+2.77f,z-1.17f,z+1.17f,WEATHERED);
     for(int s:{-1,1})span(x-.19f,x+.03f,deck,deck+2.4f,z+s*1.07f,z+s*1.17f,INK);
   }
   float lane=23.29f;
   flight(lane+.05f,x-.07f,5.21f,deck,.21f,h.floor[2],20,false);
   platform(22.33f,x,h.floor[2],-1.89f,.21f,false,true);
   flight(22.33f,lane-.05f,.21f,h.floor[2],4.31f,h.floor[3],20);
   platform(22.33f,x,h.floor[3],4.31f,5.91f,true,false);
   m.seed=.36f;
   for(float z:{-1.81f,.13f})bar(p(x+.05f,h.floor[2]-1.47f,z),p(22.51f,h.floor[2]-.13f,z),.13f,WEATHERED);
   for(float z:{4.41f,5.81f})bar(p(x+.05f,h.floor[3]-1.47f,z),p(22.51f,h.floor[3]-.13f,z),.13f,WEATHERED);
   entrance(x,h.floor[2],-.91f,.97f,2.03f,.41f);
   entrance(x,h.floor[3],5.03f,.97f,2.03f,.53f);
   window(x,h.floor[2]+.91f,-3.77f,1.31f,1.41f,.41f,1);
   window(x,h.floor[3]+.83f,-1.03f,1.13f,1.39f,.41f,2);
   window(x,h.floor[3]+.83f,1.93f,1.13f,1.39f,.41f,1);
   window(x,h.floor[2]+1.03f,3.17f,.93f,1.27f,.41f,0);
   pole(x,h.floor[3]+2.71f,.47f,2.13f);
   m.seed=.33f;
   pipe(p(x-.31f,deck,-5.61f),p(x-.31f,roofLine+.9f,-5.61f),.21f,ENAMEL,12);
   pipe(p(x-.23f,deck,-5.13f),p(x-.23f,roofLine,-5.13f),.11f,BRASS,9);
   for(int k=0;k<5;k++){
     collar(p(x-.31f,deck+.7f+2.4f*k,-5.61f),Y,.21f);
     span(x-.15f,x+.03f,deck+1.6f+2.4f*k,deck+1.75f+2.4f*k,-5.87f,-4.97f,INK);
   }
   m.seed=.36f;
   span(22.03f,oldWall,roofLine+.29f,roofLine+.45f,-4.67f,-1.13f,GRATING);
   for(float z:{-4.53f,-2.9f,-1.27f}){
     bar(p(oldWall,roofLine+.21f,z),p(22.03f,roofLine+.21f,z),.17f,WEATHERED);
     bar(p(x+.05f,roofLine-1.79f,z),p(22.33f,roofLine+.17f,z),.15f,WEATHERED);
   }
   tank(23.61f,roofLine+.43f,-2.9f,1.41f,2.53f);
   m.seed=.5f;
   span(24.21f,25.41f,roofLine+.27f,roofLine+1.37f,1.03f,2.83f,WEATHERED);
   for(int k=0;k<6;k++)span(24.12f,24.24f,roofLine+.37f+.16f*k,roofLine+.44f+.16f*k,1.11f,2.75f,INK);
   m.drum(p(24.81f,roofLine+1.35f,1.93f),.17f,.53f,.53f,INK,14);
   pipe(p(25.03f,roofLine+.3f,4.31f),p(25.03f,roofLine+2.21f,4.31f),.23f,WEATHERED,10);
   m.drum(p(25.03f,roofLine+2.27f,4.31f),.31f,.47f,.07f,BRONZE,10);
   pipe(p(25.03f,roofLine+2.1f,4.31f),p(25.03f,roofLine+2.35f,4.31f),.09f,INK,6);
   washing(p(24.31f,roofLine+2.05f,3.07f),p(24.31f,roofLine+2.05f,5.93f),3);
   for(float z:{3.07f,5.93f})bar(p(24.31f,roofLine+.2f,z),p(24.31f,roofLine+2.13f,z),.067f,WEATHERED);
 }
 void plant(){
   House h=house(bay,side,0);
   float x=h.front[1],roofLine=h.floor[2];
   m.seed=.31f;
   span(x,oldWall+.1f,0,roofLine,-h.half,h.half,BRICK);
   m.seed=.42f;
   for(float y:{9.71f,13.37f,roofLine-.2f})span(x-.17f,x+.03f,y,y+.31f,-h.half,h.half,BASALT);
   float paint=pick(bay,side,21);
   for(int k=0;k<4;k++){
     float z=-4.63f+3.09f*k;
     m.seed=.2f+.5f*d();
     span(x-.21f,x+.03f,10.31f,13.07f,z-1.03f,z+1.03f,LOUVRE);
     for(int s:{-1,1})span(x-.29f,x+.03f,10.23f,13.15f,z+s*1.03f,z+s*1.17f,WEATHERED);
     if(k)window(x,14.31f,z,1.31f,1.67f,paint,k==1?1:0);
   }
   m.seed=paint;
   span(x-.07f,x+.03f,keeperFloor,roofLine-.2f,-h.half,-2.71f,MARKETWALL_PLASTER);
   span(x-.07f,x+.03f,deck,deck+1.31f,-h.half,h.half,MARKETWALL_PLASTER);
   balcony(x,keeperFloor,-4.19f,2.91f,1.21f,false,paint);
   entrance(x-.05f,keeperFloor,-3.53f,.93f,1.97f,sat(paint+.31f));
   window(x-.05f,keeperFloor+.79f,-4.91f,1.07f,1.31f,sat(paint+.31f),0);
   washing(p(x-1.13f,keeperFloor+2.11f,-5.57f),p(x-1.13f,keeperFloor+2.13f,-2.81f),4);
   m.seed=.31f;
   for(float z:{-5.57f,-2.81f})bar(p(x+.03f,keeperFloor+2.12f,z),p(x-1.17f,keeperFloor+2.12f,z),.049f,INK);
   entrance(x,deck,3.77f,1.23f,2.21f,.11f);
   meters(x,deck+1.41f,1.03f);
   window(x-.05f,deck+.97f,-3.91f,1.93f,1.47f,sat(paint+.31f),2);
   awning(x-.05f,deck+3.07f,-3.91f,2.43f,1.17f,turnover(paint*7.3f));
   m.seed=sat(paint+.31f);
   span(x-.79f,x-.33f,deck+.41f,deck+.49f,-4.73f,-3.13f,MARKETWALL_BOARD);
   for(float z:{-4.59f,-3.27f})span(x-.73f,x-.39f,deck,deck+.42f,z-.05f,z+.05f,INK);
   pot(x-.43f,deck,-2.77f,.27f);
   pipe(p(x-.41f,deck,-5.53f),p(x-.41f,roofLine,-5.53f),.27f,WEATHERED,12);
   for(int k=0;k<4;k++)collar(p(x-.41f,deck+1.1f+3.1f*k,-5.53f),Y,.27f);
 }

 void lowerFloor(int j){
   float z=j?3.03f:-3.03f,half=3.f,x=shopLine;
   float door=streetDoor(bay,side,j),style=pick(bay,side,91+j);
   float paint=pick(bay,side,93+j);
   m.seed=paint;
   span(x,oldWall+.1f,0,ceiling+.1f,z-half,z+half,style<.6f?MARKETWALL_PLASTER:BRICK);
   m.seed=.35f;
   fitted(x-.11f,x+.03f,0,.43f,z-half,z+half,BASALT);
   float shop=door+(fabsf(door)<2?1.f:-1.f)*(j?1:-1)*2.37f;
   entrance(x,.05f,door,1.07f,2.21f,sat(paint+.13f));
   if(style<.59f){
     constexpr float w=2.61f;
     m.seed=sat(paint+.3f);
     fitted(x-.27f,x+.03f,0,.83f,shop-w*.5f-.1f,shop+w*.5f+.1f,MARKETWALL_BOARD);
     for(int k=0;k<3;k++)glass(x-.13f,.83f,2.83f,shop+w*(k/3.f-.5f),shop+w*((k+1)/3.f-.5f));
     m.seed=sat(paint+.3f);
     for(int k=0;k<=3;k++)fitted(x-.25f,x+.03f,.8f,2.87f,shop+w*(k/3.f-.5f)-.05f,shop+w*(k/3.f-.5f)+.05f,MARKETWALL_BOARD);
     fitted(x-.31f,x+.03f,2.83f,2.97f,shop-w*.5f-.13f,shop+w*.5f+.13f,MARKETWALL_BOARD);
     awning(x-.05f,4.13f,shop,w+.41f,1.57f,d());
   }else if(style<.73f){
     constexpr float w=2.71f;
     m.seed=.2f+.6f*d();
     fitted(x-.13f,x+.03f,.05f,2.91f,shop-w*.5f,shop+w*.5f,SHUTTER);
     fitted(x-.37f,x+.03f,2.87f,3.33f,shop-w*.5f-.11f,shop+w*.5f+.11f,WEATHERED);
     for(int s:{-1,1})fitted(x-.21f,x+.03f,0,2.9f,shop+s*w*.5f,shop+s*(w*.5f+.12f),INK);
     m.seed=.5f;
     fitted(x-.17f,x+.03f,3.47f,4.21f,shop-w*.5f,shop+w*.5f,MARKETWALL_BOARD);
   }else{
     window(x,1.09f,shop,1.61f,1.53f,sat(paint+.3f),3);
     meters(x,3.17f,shop);
   }
   if(rich&&d()<.7f)for(int k=0;k<4;k++){
     m.seed=d();
     float c=shop+(d()-.5f)*1.9f,r=.27f+.1f*d();
     if(k%2)m.drum(p(x-.83f-.19f*d(),0,c),.71f,r,r*.93f,WORKTOP,10);
     else span(x-1.31f,x-.71f,0,.43f+.3f*d(),c-.37f,c+.37f,WORKTOP);
   }
   if(d()<.37f)figure(x-1.53f,0,door+.61f*(d()-.5f),outward()+.9f*(d()-.5f));
 }
 void underDeck(){
   lowerFloor(0);lowerFloor(1);
   m.seed=.38f;
   for(int s:{-1,1}){
     span(20.43f,21.31f,0,ceiling+.05f,s*6.11f,s*6.93f,BASALT);
     span(20.29f,21.45f,0,.61f,s*6.f,s*6.99f,BASALT);
     span(20.29f,21.45f,4.57f,4.83f,s*6.f,s*6.99f,BRONZE);
     span(21.27f,oldWall,4.79f,ceiling+.05f,s*6.31f,s*6.79f,WEATHERED);
     bar(p(21.3f,3.61f,s*6.55f),p(22.57f,4.83f,s*6.55f),.19f,WEATHERED);
   }
   for(float z:{-3.23f,0.f,3.23f})span(19.3f,shopLine+.1f,ceiling-.31f,ceiling+.05f,z-.13f,z+.13f,WEATHERED);
   m.seed=.27f;
   pipe(p(20.31f,ceiling-.19f,-7),p(20.31f,ceiling-.19f,7),.14f,ENAMEL,8);
   pipe(p(20.67f,ceiling-.15f,-7),p(20.67f,ceiling-.15f,7),.09f,BRASS,8);
 }
 void streetLight(){
   m.seed=rnd(bay+17*side+413);
   float hue=m.seed;
   V light=arcadeLight(bay,side);
   float back=type==TEAROOM?21.6f:type==WORKSHOP?20.5f:oldWall+.1f;
   m.seed=.36f;
   float arm=type==WORKSHOP?15.07f:13.95f;
   bar(p(19.31f,arm,0),p(back,arm,0),.19f,INK);
   if(back>22)bar(p(19.71f,14.01f,0),p(back,17.23f,0),.11f,INK);
   m.seed=hue;
   pipe(light,light+Y*(arm-light.y),.087f,BRASS);
   m.drum(light+Y*.06f,.49f,.65f,.14f,INK,16);
   m.drum(light-Y*.18f,.31f,.37f,.54f,SIGN_TUBE,14);
   m.drum(light-Y*.23f,.071f,.39f,.42f,BRONZE,14);
 }
 void oldArcade(){
   m.seed=rnd(1873+bay*71+side);
   bool hollow=type==TEAROOM||type==WORKSHOP;
   if(hollow){
     span(oldWall,29.3f,0,ceiling+.3f,-7.005f,7.005f,BRICK);
     span(oldWall,29.3f,house(bay,side,0).floor[2]+.02f,41,-7.005f,7.005f,BRICK);
   }else span(oldWall,29.3f,0,41,-7.005f,7.005f,BRICK);
   span(16.29f,26.15f,27.855f,28.385f,-7,7,GRATING);
   for(int s:{-1,1}){
     m.seed=.41f;
     span(21.37f,25.6f,18.03f,18.67f,s*5.93f,s*6.97f,BASALT);
     span(21.545f,25.535f,18.65f,37.65f,s*6.f,s*6.9f,BRICK);
     bar(p(25.5f,15.63f,s*6.49f),p(21.71f,18.13f,s*6.49f),.41f,CLADDING);
     bar(p(22.68f,21.88f,6.49f*s),p(16.74f,28.12f,6.49f*s),.61f,CLADDING);
     bar(p(23.02f,23.12f,6.49f*s),p(16.06f,28.11f,6.49f*s),.357f,INK);
     span(16.975f,19.645f,27.065f,27.295f,s*6.18f,s*6.78f,CLADDING);
     for(int k=0;k<3;k++){
       float x=17.3f+.63f*k;
       if(s<0)pipe(p(x,27.56f,-7.02f),p(x,27.56f,7.02f),.269f,k?INK:ENAMEL);
       collar(p(x,27.56f,5.61f*s),Z,.269f);
     }
   }
   for(int k=0;k<2;k++){
     float y=24.31f+1.07f*k,r=k?.253f:.39f;
     m.seed=k?.3f:.6f;
     pipe(p(21.03f,y,-7.02f),p(21.03f,y,7.02f),r,k?WEATHERED:BRONZE,12);
     for(int s:{-1,1})collar(p(21.03f,y,4.89f*s),Z,r);
     for(int s:{-1,1})span(20.87f,25.6f,y-r-.19f,y-r+.01f,s*6.f-.13f,s*6.f+.13f,INK);
   }
   for(int k=0;k<4;k++){
     float z=-4.65f+3.1f*k;
     bool blind=pick(bay,side,101+k)<.37f;
     m.seed=.27f+.2f*k;
     span(25.23f,25.6f,22.61f,22.89f,z-1.11f,z+1.11f,BASALT);
     span(25.31f,25.6f,26.31f,26.71f,z-1.17f,z+1.17f,BASALT);
     m.seed=pick(bay,side,105+k);
     span(25.37f,25.6f,22.89f,26.31f,z-.93f,z+.93f,blind?SHUTTER:BOILER_GLASS);
     if(!blind)for(float t:{.33f,.67f})span(25.29f,25.4f,mix(22.89f,26.31f,t)-.07f,mix(22.89f,26.31f,t)+.07f,z-.93f,z+.93f,BRONZE);
   }
   if((bay+side)%3==0&&!hasFlight(bay,side))for(int k=0;k<2;k++){
     float x=18.47f-.05f*k,z=6.74f-.53f*k,r=.19f-.05f*k;
     m.seed=.44f;
     pipe(p(x,.24f,z),p(x,34,z),r,k?BRONZE:WEATHERED,12);
     pipe(p(x,34,z),p(25.7f,34,z),r,CLADDING);
     for(int i=0;i<6;i++)collar(p(x,4.9f*i+1.96f,z),Y,r);
     m.drum(p(x,0,z),.46f,1.31f*r,1.23f*r,INK);
   }
 }
 void build(){
   oldArcade();
   streetLight();
   if(type==BARE){
     m.seed=.31f;
     span(shopLine,oldWall+.1f,0,ceiling+.1f,-7,7,BRICK);
     return;
   }
   underDeck();
   switch(type){
   case HOMES:
     m.seed=pick(bay,side,25);
     span(23.27f,oldWall+.1f,deck,deck+3.27f,-.13f,.13f,MARKETWALL_BOARD);
     home(0);home(1);
     break;
   case WORKSHOP:workshop();break;
   case TEAROOM:tearoom();break;
   case STAIRWAY:stairway();break;
   default:plant();
   }
   for(int k=0;k<fixtures(type);k++)lamp(k);
   sign();
   for(int k=0;k<(type==PLANT?1:2);k++)
     figure(20.18f+.36f*d(),deck,(k?3.1f:-3.7f)+1.32f*d(),outward()+d()*.52f);
 }
};
struct Crossing:Carpentry {
 int row;
 float y;
 Crossing(Mesh& dst,int r):Carpentry{dst,v(0,0,spanZ(r)),Z,X,true,true,{key(r,0,211)}},row(r),y(spanDeck(r)){}
 float tone(int cell,int salt)const{return pick(cell+20,2,salt+17*row);}

 void deckWork(){
   m.seed=.43f;
   span(-crossingHalf,crossingHalf,y-.41f,y,-bridgeEnd,bridgeEnd,BASALT);
   for(int s:{-1,1}){
     m.seed=.37f;
     span(s*3.93f,s*4.21f,y-.89f,y+.09f,-bridgeEnd,bridgeEnd,WEATHERED);
     span(s*3.77f,s*4.31f,y-.97f,y-.86f,-bridgeEnd,bridgeEnd,WEATHERED);
   }
   m.seed=.29f;
   for(int k=-7;k<=7;k++)span(-4.27f,-4.17f,y-.87f,y+.03f,cabinWide*k-.09f,cabinWide*k+.09f,INK);
   m.seed=.41f;
   pipe(p(1.31f,y-.71f,-bridgeEnd),p(1.31f,y-.71f,bridgeEnd),.23f,WEATHERED,10);
   pipe(p(-2.67f,y-.63f,-bridgeEnd),p(-2.67f,y-.63f,bridgeEnd),.13f,BRONZE,8);
 }
 void rail(float x){
   m.seed=.31f;
   for(float h:{.41f,.75f})bar(p(x,y+h,-23.9f),p(x,y+h,23.9f),.047f,INK);
   bar(p(x,y+1.09f,-23.9f),p(x,y+1.09f,23.9f),.089f,BRASS);
   for(int k=-21;k<=21;k++)bar(p(x,y-.05f,k*1.13f),p(x,y+1.11f,k*1.13f),k%3?.053f:.107f,INK);
 }
 void slit(float x,float h,float z,float w,float t){
   m.seed=d();
   fitted(x-.05f,x+.03f,h,h+t,z-w*.5f,z+w*.5f,BOILER_GLASS);
   m.seed=.47f;
   for(int s:{-1,1})fitted(x-.17f,x+.03f,h-.05f,h+t,z+s*w*.5f,z+s*(w*.5f+.17f),BASALT);
   fitted(x-.27f,x+.03f,h-.21f,h-.03f,z-w*.5f-.27f,z+w*.5f+.27f,BASALT);
   fitted(x-.21f,x+.03f,h+t-.02f,h+t+.27f,z-w*.5f-.21f,z+w*.5f+.21f,BASALT);
   fitted(x-.09f,x+.03f,h,h+t,z-.031f,z+.031f,INK);
   fitted(x-.09f,x+.03f,h+.6f*t,h+.6f*t+.05f,z-w*.5f,z+w*.5f,INK);
 }
 void tower(int s){
   float z=s*towerLine,face=-4.05f,top=row?y+1.47f:y+7.31f;
   m.seed=.23f+.17f*row;
   span(face,4.05f,0,top,z-towerHalf,z+towerHalf,BRICK);
   m.seed=.46f;
   span(face-.23f,4.05f,0,1.13f,z-towerHalf-.17f,z+towerHalf+.17f,BASALT);
   for(float h=row?21.1f:4.71f;h<top;h+=row?4.07f:4.39f)span(face-.13f,4.05f,h,h+.29f,z-towerHalf-.11f,z+towerHalf+.11f,BASALT);
   m.seed=.33f;
   for(int e:{-1,1})span(face-.09f,face+.3f,1.1f,top,z+e*1.71f,z+e*(towerHalf+.05f),BRICK);
   for(float h=row?22.03f:6.03f;h<top-2;h+=row?4.07f:4.39f){
     slit(face,h,z-.43f*s,.61f,1.71f);
     m.seed=d();
     for(float x:{-1.93f,1.27f})span(x-.31f,x+.31f,h,h+1.71f,z-s*(towerHalf-.1f),z-s*(towerHalf+.05f),BOILER_GLASS);
     m.seed=.47f;
     for(float x:{-1.93f,1.27f})span(x-.49f,x+.49f,h-.2f,h-.02f,z-s*(towerHalf-.1f),z-s*(towerHalf+.21f),BASALT);
   }
   m.seed=.52f;
   span(face-.31f,4.27f,top-.05f,top+.31f,z-towerHalf-.31f,z+towerHalf+.31f,BASALT);
   if(row)return;
   entrance(face,.0f,z+s*.31f,1.13f,2.23f,.09f);
   V peak=p(0,top+3.67f,z);
   float over=towerHalf+.47f;
   V a=p(face-.47f,top+.27f,z-over),b=p(face-.47f,top+.27f,z+over),c=p(4.4f,top+.27f,z+over),q=p(4.4f,top+.27f,z-over);
   m.seed=.61f;
   m.tri(a,b,peak,MARKETWALL_TILE);m.tri(b,c,peak,MARKETWALL_TILE);
   m.tri(c,q,peak,MARKETWALL_TILE);m.tri(q,a,peak,MARKETWALL_TILE);
   m.quad(a,b,c,q,MARKETWALL_BOARD);
   m.seed=.4f;
   for(V e:{a,b,c,q})bar(e,peak,.15f,BRONZE);
   bar(peak-Y*.2f,peak+Y*1.31f,.083f,BRONZE);
   m.drum(peak+Y*.37f,.31f,.19f,.07f,BRONZE,8);
 }
 void archTruss(){
   constexpr int panels=12;
   float reach=towerLine-towerHalf,step=2*reach/panels,under=y-.9f;
   auto at=[&](int k){return -reach+step*k;};
   for(float x:{-3.67f,3.67f}){
     m.seed=.36f;
     for(int k=0;k<panels;k++){
       float a=at(k),b=at(k+1),outer=k<panels/2?a:b,inner=k<panels/2?b:a;
       bar(p(x,underArch(a),a),p(x,underArch(b),b),.37f,WEATHERED);
       bar(p(x,underArch(outer),outer),p(x,under,inner),.17f,CLADDING);
     }
     for(int k=0;k<=panels;k++){
       float z=at(k);
       bar(p(x,underArch(z),z),p(x,under,z),.21f,CLADDING);
       span(x-.23f,x+.23f,underArch(z)-.27f,underArch(z)+.29f,z-.33f,z+.33f,BRONZE);
     }
   }
   for(int k=1;k<panels;k++)bar(p(-3.67f,underArch(at(k)),at(k)),p(3.67f,underArch(at(k)),at(k)),.23f,WEATHERED);
   m.seed=.48f;
   for(int s:{-1,1})span(-4.17f,4.05f,underArch(reach)-.61f,underArch(reach)+.41f,s*(reach-.57f),s*(reach+.1f),BASALT);
 }
 void lowerRooms(int cell){
   Cabin c=cabin(row,0,cell);
   float paint=tone(cell,1),trim=tone(cell,5),z=cabinWide*cell,x=c.front;
   m.seed=paint;
   span(x,3.87f,y-.05f,c.high+.3f,c.left,c.right,cell%2?MARKETWALL_PLASTER:MARKETWALL_BOARD);
   m.seed=.39f;
   span(x-.09f,x+.05f,y,y+.37f,c.left,c.right,BASALT);
   if(cell%2){
     entrance(x,y,z-.93f,.97f,2.03f,trim);
     window(x,y+.87f,z+.67f,1.31f,1.41f,trim,2);
   }else{
     m.seed=trim;
     fitted(x-.29f,x+.03f,y,y+.71f,z-1.47f,z+1.47f,MARKETWALL_BOARD);
     for(int k=0;k<3;k++)glass(x-.07f,y+.71f,y+2.57f,z-1.41f+.94f*k,z-.47f+.94f*k);
     m.seed=trim;
     for(int k=0;k<4;k++)fitted(x-.17f,x+.03f,y+.7f,y+2.6f,z-1.41f+.94f*k-.05f,z-1.41f+.94f*k+.05f,MARKETWALL_BOARD);
     fitted(x-.21f,x+.03f,y+2.55f,y+2.71f,z-1.49f,z+1.49f,MARKETWALL_BOARD);
     for(int k=0;k<4;k++){
       m.seed=d();
       if(k%2)m.drum(p(x-.61f,y,z-1.03f+.67f*k),.47f,.21f,.23f,WORKTOP,8);
     }
   }
   if(tone(cell,9)<.6f)pot(x-.37f,y,c.left+.11f,.21f);
 }
 void upperRooms(int cell){
   Cabin c=cabin(row,1,cell);
   float paint=tone(cell,21),trim=tone(cell/2,25),z=cabinWide*cell,x=c.front;
   bool middle=pavilion(cell);
   m.seed=middle?.19f:paint;
   span(x,3.87f,c.low-.27f,c.high+.12f,c.left,c.right,middle||cell%2?MARKETWALL_BOARD:MARKETWALL_PLASTER);
   m.seed=trim;
   fitted(x-.1f,x+.05f,c.low-.33f,c.low-.11f,c.left,c.right,MARKETWALL_BOARD);
   for(int k=0;k<4;k++)span(x-.27f,x+.31f,c.low-.47f,c.low-.27f,c.left+.41f+.82f*k-.071f,c.left+.41f+.82f*k+.071f,MARKETWALL_BOARD);
   if(middle){
     float sill=c.low+.57f,head=c.high-.43f;
     for(int k=0;k<4;k++)glass(x-.07f,sill,head,c.left+.05f+.8f*k,c.left+.85f+.8f*k);
     m.seed=.19f;
     for(int k=0;k<5;k++)fitted(x-.17f,x+.03f,sill,head,c.left+.05f+.8f*k-.05f,c.left+.05f+.8f*k+.05f,MARKETWALL_BOARD);
     for(float h:{sill-.05f,mix(sill,head,.61f),head-.05f})fitted(x-.15f,x+.03f,h,h+.1f,c.left,c.right,MARKETWALL_BOARD);
   }else{
     for(int s:{-1,1})window(x,c.low+.71f,z+.79f*s,.89f,1.31f,trim,s>0&&tone(cell,29)<.5f?2:0);
     if(tone(cell,31)<.4f)pole(x,c.high-.17f,c.left+.31f,1.61f);
   }
 }
 void longRoof(int s){
   float a=s*4.85f,b=s*(towerLine-towerHalf+.05f),eave=y+5.77f,ridge=y+8.13f,peak=.31f;
   V run=X*(b-a);
   auto slope=[&](float x0,float h0,float x1,float h1){
     V u=p(x0,h0,a),w=p(x1,h1,a);
     m.quad(u,w,w+run,u+run,MARKETWALL_TILE);
     m.quad(u-Y*.17f,w-Y*.17f,w+run-Y*.17f,u+run-Y*.17f,MARKETWALL_BOARD);
   };
   m.seed=.71f;
   slope(-3.93f,eave,peak,ridge);
   slope(4.33f,eave,peak,ridge);
   bar(p(peak,ridge+.05f,a),p(peak,ridge+.05f,b),.19f,MARKETWALL_TILE);
   pipe(p(-3.99f,eave+.01f,a),p(-3.99f,eave+.01f,b),.093f,BRONZE,7);
   m.seed=tone(s,41);
   m.tri(p(-3.21f,eave,b),p(4.f,eave,b),p(peak,ridge-.1f,b),MARKETWALL_PLASTER);
   for(float side:{6.6f,13.2f}){
     float z=s*side,x=-2.77f,foot=eave+.47f;
     m.seed=.63f;
     span(x,peak,foot-.1f,foot+1.21f,z-.67f,z+.67f,MARKETWALL_BOARD);
     window(x,foot+.21f,z,.81f,.83f,.31f,0);
     V top=p(x-.27f,foot+1.77f,z);
     m.seed=.71f;
     for(int e:{-1,1}){
       V low=p(x-.27f,foot+1.17f,z+.91f*e);
       m.quad(low,top,top+Z*2.5f,low+Z*2.5f,MARKETWALL_TILE);
     }
     m.seed=.63f;
     m.tri(p(x,foot+1.2f,z-.67f),p(x,foot+1.67f,z),p(x,foot+1.2f,z+.67f),MARKETWALL_BOARD);
   }
   m.seed=.37f;
   for(float side:{8.31f,11.47f}){
     float z=s*side;
     span(peak-.37f,peak+.37f,ridge-.7f,ridge+1.03f,z-.33f,z+.33f,BRICK);
     span(peak-.45f,peak+.45f,ridge+1.f,ridge+1.17f,z-.41f,z+.41f,BASALT);
     m.drum(p(peak,ridge+1.15f,z),.51f,.16f,.13f,POTTERY,8);
   }
 }
 void pavilionRoof(){
   constexpr float wall=.27f,reach=4.97f,fall=5.03f,sweep=1.67f,half=5.63f;
   float top=y+9.61f;
   eaves(wall,top,reach,half,.21f,fall,sweep);
   m.seed=.21f;
   m.quad(p(wall,top,-half),p(wall,top,half),p(4.7f,y+6.47f,half),p(4.7f,y+6.47f,-half),MARKETWALL_TILE);
   auto height=[&](float t){return top-fall*t+sweep*t*t-.13f;};
   for(int s:{-1,1}){
     float z=s*4.93f,base=y+6.31f;
     m.seed=.83f;
     for(int k=0;k<4;k++){
       float a=.196f*k,b=.196f*(k+1);
       m.quad(p(wall-reach*a,base,z),p(wall-reach*b,base,z),p(wall-reach*b,height(b),z),p(wall-reach*a,height(a),z),MARKETWALL_PLASTER);
     }
     m.tri(p(wall,base,z),p(wall,top-.13f,z),p(4.1f,base,z),MARKETWALL_PLASTER);
     m.seed=.33f;
     bar(p(wall,top+.09f,s*half),p(wall,top+.61f,s*(half+.41f)),.21f,BRONZE);
   }
   m.seed=.33f;
   bar(p(wall,top+.07f,-half),p(wall,top+.07f,half),.27f,BRONZE);
   m.seed=.17f;
   span(-.77f,1.31f,top-.7f,top+.61f,-1.07f,1.07f,MARKETWALL_BOARD);
   m.seed=.2f;
   span(-.67f,1.21f,top+.6f,top+1.51f,-.97f,.97f,MARKETWALL_LAMP);
   m.seed=.17f;
   for(int k=0;k<=4;k++)span(-.75f,-.64f,top+.59f,top+1.55f,-.97f+.485f*k-.045f,-.97f+.485f*k+.045f,MARKETWALL_BOARD);
   for(int s:{-1,1})for(float x:{-.7f,.27f,1.17f})span(x-.05f,x+.05f,top+.59f,top+1.55f,s*.95f,s*1.05f,MARKETWALL_BOARD);
   m.seed=.21f;
   V tip=p(wall,top+2.93f,0);
   V a=p(-1.13f,top+1.47f,-1.41f),b=p(-1.13f,top+1.47f,1.41f),c=p(1.67f,top+1.47f,1.41f),q=p(1.67f,top+1.47f,-1.41f);
   m.tri(a,b,tip,MARKETWALL_TILE);m.tri(b,c,tip,MARKETWALL_TILE);m.tri(c,q,tip,MARKETWALL_TILE);m.tri(q,a,tip,MARKETWALL_TILE);
   m.quad(a,b,c,q,MARKETWALL_BOARD);
   m.seed=.4f;
   bar(tip-Y*.1f,tip+Y*1.17f,.077f,BRONZE);
   m.drum(tip+Y*.23f,.27f,.17f,.05f,BRONZE,8);
 }
 void columns(){
   for(int k=-4;k<=5;k++){
     float z=cabinWide*(k-.5f);
     m.seed=.36f;
     bar(p(-3.71f,y-.03f,z),p(-3.71f,y+3.01f,z),.19f,MARKETWALL_BOARD);
     span(-3.87f,-3.55f,y,y+.29f,z-.16f,z+.16f,BASALT);
     for(int s:{-1,1})if(fabsf(z+.83f*s)<14.8f)bar(p(-3.71f,y+2.11f,z),p(-3.71f,y+2.87f,z+.83f*s),.11f,MARKETWALL_BOARD);
     bar(p(-3.71f,y+2.27f,z),p(-2.13f,y+2.87f,z),.11f,MARKETWALL_BOARD);
   }
   m.seed=.36f;
   span(-3.83f,-3.59f,y+2.81f,y+3.03f,-14.9f,14.9f,MARKETWALL_BOARD);
   span(-3.8f,-2.1f,y+2.89f,y+3.f,-14.9f,14.9f,MARKETWALL_BOARD);
 }
 void bow(){
   constexpr int panels=14;
   constexpr float reach=18.9f,step=2*reach/panels;
   auto at=[&](int k){return -reach+step*k;};
   for(float x:{-3.91f,3.91f}){
     m.seed=.39f;
     for(int k=0;k<panels;k++){
       float a=at(k),b=at(k+1),outer=k<panels/2?a:b,inner=k<panels/2?b:a;
       bar(p(x,bowstring(a),a),p(x,bowstring(b),b),.43f,WEATHERED);
       if(k>0&&k<panels-1){
         bar(p(x,bowstring(a)-.71f,a),p(x,bowstring(b)-.71f,b),.13f,CLADDING);
         bar(p(x,y+.05f,inner),p(x,bowstring(outer),outer),.13f,CLADDING);
         bar(p(x,y+.05f,outer),p(x,bowstring(inner),inner),.071f,INK);
       }
     }
     for(int k=1;k<panels;k++){
       float z=at(k),h=bowstring(z);
       bar(p(x,y-.3f,z),p(x,h,z),.19f,CLADDING);
       span(x-.27f,x+.27f,h-.31f,h+.27f,z-.29f,z+.29f,BRONZE);
     }
   }
   m.seed=.39f;
   for(int k=3;k<=panels-3;k++){
     float z=at(k),h=bowstring(z);
     bar(p(-3.91f,h,z),p(3.91f,h,z),.27f,WEATHERED);
     if(k==panels-3)continue;
     float z1=at(k+1),h1=bowstring(z1);
     bar(p(-3.91f,h,z),p(3.91f,h1,z1),.083f,INK);
     bar(p(3.91f,h,z),p(-3.91f,h1,z1),.083f,INK);
   }
   float side=towerLine-towerHalf;
   for(int s:{-1,1})for(float x:{-3.31f,3.31f}){
     m.seed=.41f;
     bar(p(x,y-5.21f,s*(side+.1f)),p(x,y-.8f,s*8.91f),.49f,WEATHERED);
     bar(p(x,y-3.03f,s*(side+.1f)),p(x,y-3.03f,s*11.9f),.19f,CLADDING);
     bar(p(x,y-3.03f,s*11.9f),p(x,y-.8f,s*(side-.2f)),.17f,CLADDING);
     bar(p(x,y-3.03f,s*11.9f),p(x,y-.8f,s*11.9f),.17f,CLADDING);
     span(x-.41f,x+.41f,y-5.73f,y-4.83f,s*(side-.41f),s*(side+.1f),BASALT);
   }
 }
 void cottage(int cell){
   int levels=cabinLevels(row,cell);
   float z=cabinWide*cell;
   if(!levels){
     washing(p(-2.31f,y+2.13f,z-1.61f),p(-2.31f,y+2.27f,z+1.61f),4);
     m.seed=.31f;
     for(int s:{-1,1})bar(p(-2.31f,y-.03f,z+1.61f*s),p(-2.31f,y+2.33f,z+1.61f*s),.071f,INK);
     m.seed=.44f;
     for(int e:{-1,1})for(int s:{-1,1})bar(p(.71f+.83f*e,y-.03f,z+.83f*s),p(.71f+.71f*e,y+1.61f,z+.71f*s),.17f,WEATHERED);
     span(-.49f,1.91f,y+1.53f,y+1.69f,z-1.21f,z+1.21f,GRATING);
     tank(.71f,y+1.67f,z,1.13f,1.93f);
     for(int k=0;k<3;k++)pot(-1.97f+.41f*(k%2),y,z-1.13f+1.07f*k,.27f);
     return;
   }
   float paint=tone(cell,51),trim=tone(cell,55);
   for(int level=0;level<levels;level++){
     Cabin c=cabin(row,level,cell);
     m.seed=level?trim:paint;
     span(c.front,2.83f,c.low-(level?.21f:.03f),c.high+.13f,c.left+.03f,c.right-.03f,(cell+level)%2?MARKETWALL_BOARD:MARKETWALL_PLASTER);
     if(level){
       for(int s:{-1,1})window(c.front,c.low+.61f,z+.77f*s,.87f,1.21f,trim,s>0?2:0);
     }else{
       float turn=tone(cell,57)<.5f?-1.f:1.f;
       entrance(c.front,y,z+.87f*turn,.91f,1.97f,trim);
       window(c.front,y+.83f,z-.63f*turn,1.17f,1.27f,trim,2);
       if(tone(cell,59)<.6f)pot(c.front-.33f,y,z-1.33f*turn,.23f);
     }
   }
   Cabin c=cabin(row,levels-1,cell);
   float eave=c.high+.1f,left=c.left-.11f,right=c.right+.11f,style=tone(cell,61);
   float colour=tone(cell,63);
   m.seed=colour;
   if(style<.41f){
     float peak=eave+1.29f;
     V run=Z*(2.99f-c.front+.41f);
     for(int s:{-1,1}){
       V low=p(c.front-.41f,eave-.09f,s<0?left:right),high=p(c.front-.41f,peak,z);
       m.quad(low,high,high+run,low+run,MARKETWALL_TILE);
       m.quad(low-Y*.13f,high-Y*.13f,high+run-Y*.13f,low+run-Y*.13f,MARKETWALL_BOARD);
     }
     m.seed=paint;
     m.tri(p(c.front,eave-.05f,c.left+.03f),p(c.front,peak-.15f,z),p(c.front,eave-.05f,c.right-.03f),MARKETWALL_PLASTER);
   }else{
     float rise=style<.75f?1.47f:.51f;
     V a=p(c.front-.43f,eave-.03f,left),b=p(c.front-.43f,eave-.03f,right),e=p(3.f,eave+rise,right),q=p(3.f,eave+rise,left);
     m.quad(a,b,e,q,MARKETWALL_TILE);
     m.quad(a-Y*.13f,b-Y*.13f,e-Y*.13f,q-Y*.13f,MARKETWALL_BOARD);
     m.seed=paint;
     for(float side:{c.left+.03f,c.right-.03f})
       m.tri(p(c.front,eave-.05f,side),p(2.83f,eave-.05f,side),p(2.83f,eave+rise-.13f,side),MARKETWALL_PLASTER);
   }
   m.seed=.36f;
   float flue=z+(style<.6f?.97f:-.97f);
   pipe(p(.93f,eave-.05f,flue),p(.93f,eave+2.17f,flue),.13f,WEATHERED,8);
   m.drum(p(.93f,eave+2.23f,flue),.21f,.31f,.04f,INK,8);
   pipe(p(.93f,eave+2.1f,flue),p(.93f,eave+2.3f,flue),.05f,INK,5);
 }
 void lights(){
   for(int rank=row?1:0;rank<3;rank+=row?3:2)for(int k=0;k<crossingLamps(rank);k++){
     Fixture f=crossingLamp(rank,k);
     float glow=f.hue.z>.5f?.86f:f.hue.y<.5f?.55f:.2f,x=f.p.z-spanZ(row);
     m.seed=.31f;
     float hook=rank==0?y+2.91f:rank==2?underArch(f.p.x)+.1f:f.p.y+.21f;
     if(rank==1)bar(p(x,f.p.y+.21f,f.p.x),p(-1.6f,f.p.y+.21f,f.p.x),.063f,INK);
     else bar(p(x,f.p.y+.13f,f.p.x),p(x,hook,f.p.x),.047f,INK);
     if(rank==0){
       m.drum(f.p+Y*.23f,.09f,.23f,.13f,INK,9);
       m.seed=glow;
       m.drum(f.p-Y*.23f,.47f,.25f,.25f,MARKETWALL_LAMP,9);
     }else{
       float wide=rank==2?.61f:.27f;
       m.drum(f.p+Y*.05f,.29f,wide,.11f,INK,12);
       m.seed=glow;
       m.drum(f.p-Y*.11f,.17f,.77f*wide,.87f*wide,MARKETWALL_LAMP,12);
     }
   }
 }
 void build(){
   deckWork();
   for(int s:{-1,1})tower(s);
   rail(row?-3.55f:-4.03f);
   if(row){
     bow();
     for(int cell=-4;cell<=4;cell++)cottage(cell);
   }else{
     archTruss();
     columns();
     for(int cell=-4;cell<=4;cell++){lowerRooms(cell);upperRooms(cell);}
     for(int s:{-1,1})longRoof(s);
     pavilionRoof();
   }
   lights();
   float walk=row?-2.99f:-3.41f;
   for(int k=0;k<(row?4:7);k++){
     float z=(row?7.1f:4.13f)*(k-(row?1.5f:3))+1.9f*(d()-.5f);
     figure(walk+.23f*d(),y,z,outward()+(d()<.4f?1.4f:.9f*(d()-.5f)));
   }
 }
};
inline void bridges(Mesh& m){for(int row=0;row<2;row++)Crossing(m,row).build();}
inline void build(Mesh& m){
 for(int s:{-1,1})for(int i=0;i<bays;i++){Facade(m,i,s).build();Promenade(m,i,s).build();}
 bridges(m);
}
}
