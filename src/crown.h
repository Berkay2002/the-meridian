#pragma once
#include "mesh.h"
#include "habitat.h"

namespace crown {
inline void skin(Mesh& m,V a,V b,float r,float s,float depth,U mat,int count){
 V pa=a+X*r,pb=b+X*s;
 for(int k=1;k<=count;k++){
   V dir=k==count?X:polar(2*PI*k/count,depth);
   V qa=a+dir*r,qb=b+dir*s;
   m.quad(pa,pb,qb,qa,mat);
   pa=qa;pb=qb;
 }
}
inline void needle(Mesh& m,V a,float h,float r){
 m.drum(a,h*.18f,r,r*.79f,CROWN_REVEAL,12);
 m.drum(a+Y*(.16f*h),h*.05f,r*1.08f,r*.9f,CROWN_COPPER,12);
 m.drum(a+Y*(.21f*h),h*.45f,r*.75f,r*.31f,CROWN_STONE,12);
 m.drum(a+Y*(.66f*h),h*.34f,r*.39f,.39f,CROWN_COPPER,12);
 m.drum(a+Y*(.658f*h),1.2f,r*.48f,r*.48f,CROWN_LENS,12);
 m.drum(a+Y*h,1.88f,1.1f,1.f,BEACON,8);
}
inline void lookout(Mesh& m,V base,V out,float span){
 V o=base+out*span;
 V crosswise=cross(out,Y);
 for(int sign:{-1,1}){
   V d=crosswise*(13.f*sign);
   m.beam(base+d-Y*49,o+d-Y*2+out*16,6.7f,CROWN_COPPER);
   m.beam(base+d-Y*36,o+d-Y*7,4.2f,CROWN_REVEAL);
 }
 m.drum(o-Y*11,9,23,42,CROWN_REVEAL,36);
 m.drum(o-Y*2,3,44,46,CROWN_COPPER,36);
 m.drum(o+Y,3,46,46,CROWN_STONE,36);
 m.drum(o+Y*4,1.6f,45,45,CROWN_LENS,36);
 m.drum(o+Y*5.6f,17,34,32,CROWN_REVEAL,36);
 m.drum(o+Y*22,4,43,39,CROWN_COPPER,36);
 m.drum(o+Y*26,7,33,19,CROWN_STONE,36);
 for(int i=0;i<24;i++){
   V r=polar(i*PI/12);
   m.beam(o+r*40+Y*5,o+r*34+Y*24,i%4?1.71f:3.37f,CROWN_STONE);
   if(i%5)m.beam(o+r*34+Y*18,o+polar((i+.69f)*PI/12)*34+Y*18,2,CROWN_LENS);
 }
 needle(m,o+Y*33,51,5);
}
inline void finial(Mesh& m,V o,int id){
 m.seed=.48f;
 m.drum(o-Y*2,15,37,44,CROWN_REVEAL,40);
 m.drum(o+Y*13,3,44,44,CROWN_COPPER,40);
 m.drum(o+Y*16,18,33,32,CROWN_BAFFLE,40);
 m.drum(o+Y*34,3,36,38,CROWN_LENS,40);
 m.drum(o+Y*37,35,38,19,CROWN_COPPER,40);
 needle(m,o+Y*70,id%2?109.f:149.f,16);
 for(int k=0;k<10;k++){
   V r=polar(2*PI*k/10);
   V a=o+r*40,b=o+r*24+Y*64;
   m.beam(a,b,6.5f,CROWN_STONE);
   m.beam(a+r*4,b+r*3,2,CROWN_COPPER);
   if(k%2==0){
     V c=a+Y*12+r*5;
     m.beam(a,c,6,CROWN_REVEAL);
     needle(m,c,61+46*rnd(id*331+k),3.7f);
   }
 }
}
inline void pylonShaft(Mesh& m,V a,V b,float w,float e,float phi,Use kind,bool lit){
 V f=polar(phi,.91f),s=polar(phi+PI*.5f,.91f);
 float g=mix(.74f,1.f,sat(w/133));
 V r=a+f*(w+3),t=b+f*(e+3);
 m.beam(r-f*4,t-f*4,21*g,CROWN_REVEAL);
 m.beam(r+f*7,t+f*7,14*g,CROWN_COPPER);
 for(int sign:{-1,1}){
   V u=s*(10.f*g*sign)+f*3;
   m.beam(r+u,t+u,6.2f*g,CROWN_STONE);
 }
 m.beam(r+f*7-Y*3.2f,r+f*7+Y*3.2f,17.4f*g,CROWN_STONE);
 if(lit)m.beam(mix(r,t,.12f)+f*14*g,mix(r,t,.93f)+f*14*g,2.9f*g,CROWN_LENS);
 if(kind==Plant){
   V plate=mix(r,t,.5f)+f*6;
   m.beam(plate-Y*(17*g),plate+Y*(17*g),17.4f*g,CROWN_STONE);
   for(int k:{-1,1}){
     V pin=plate+Y*(k*9.f*g)+f*(7*g);
     m.tube(pin,pin+f*(4*g),4.1f*g,3.5f*g,CROWN_REVEAL,10);
   }
 }
}
inline void cradle(Mesh& m,Bay top,Bay low,int key){
 float drop=.2f+.55f*rnd(key);
 V centre=low.at(.5f,drop,10);
 V along=unit(low.at(.9f,drop,10)-low.at(.1f,drop,10))*(9*low.g+2);
 for(int s:{-1,1}){
   V hang=centre+along*(.8f*s);
   m.beam(top.at(.5f+.22f*s,0,10.4f),hang,1.2f,CROWN_REVEAL);
   m.beam(hang+Y*4.6f,hang-Y*1.6f,2.1f,CROWN_COPPER);
 }
 m.beam(centre-along,centre+along,4.3f,CROWN_BAFFLE);
 lightline(m,centre-along*.5f+Y*2.8f,centre+along*.5f+Y*2.8f,1.6f);
}
inline void pier(Mesh& m,V p,int id){
 auto centre=[=](float h){return p+axis(id,h);};
 const int hand=side(id);
 const float seat=id%2?4.f:0.f;
 auto place=[&](int j,int k){
   float y=level(id,j),z=level(id,j+1),w=radius(id,y),e=radius(id,z);
   float g=powf(w/133,.7f);
   return Bay{m,centre(y),centre(z),w-7*g*setback(id,float(j)),e-7*g*setback(id,j+.999f),
              2*PI*k/flutes,2*PI/flutes,g,.24f+.52f*rnd(712+id*173+zone(id,j)),id};
 };
 for(int j=-rootCourses;j<courses;j++){
   Use kind=use(id,j);
   int n=zone(id,j);
   float w=radius(id,level(id,j)),e=radius(id,level(id,j+1));
   Bay sample=place(j,0);
   m.seed=sample.tone;
   skin(m,sample.a,sample.b,w-36*sample.g,e-36*sample.g,.91f,CROWN_REVEAL,flutes);
   for(int k=0;k<flutes;k++){
     Bay bay=place(j,k);
     m.seed=bay.tone;
     if(liftBay(id,k))bay.hoist(j,kind);
     else if(garden(id,j,k))bay.winter(j,!garden(id,j-1,k),!garden(id,j+1,k),!garden(id,j,k-1),!garden(id,j,k+1));
     else if(kind==Lobby)bay.lobby(k);
     else if(kind==Plant)bay.plant(k);
     else if(kind==Home)bay.home(k,j);
     else bay.office((n+id+(handedBay(id,k)>13&&handedBay(id,k)<19?0:1))%3);
     if(kind==Lobby&&!liftBay(id,k)&&rnd(id*211+j*37+k)<.23f)cradle(m,bay,place(j-2-int(3*rnd(j+k)),k),id*97+j*13+k);
     m.seed=.31f+.4f*rnd(id*59+n);
     int flute=handedFlute(id,k);
     if(pylon(id,k))pylonShaft(m,centre(level(id,j)),centre(level(id,j+1)),w-seat,e-seat,bay.turn,kind,
                               kind!=Plant&&(flute==0||(flute==14&&(n+id)%2==0)));
   }
   if((j==17&&id!=3)||j==24+(id%2)*2){
     m.seed=.43f;
     lookout(m,centre(level(id,j))+X*(hand*(w-14)),X*float(hand),38);
   }
 }
 finial(m,centre(peak(id)),id);
}

inline void gallery(Mesh& m,V p,int id){
 int sign=face(id);
 auto point=[&](float u){
   return mix(p+axis(id,5638),p+v(0,5946,sign*112.f),u)+Y*(159*sinf(PI*u));
 };
 m.seed=.69f;
 for(int k=0;k<32;k++){
   float t=k/32.f,h=(k+1)/32.f;
   V a=point(t),b=point(h),lip=Z*(sign*9.f);
   m.beam(a,b,17,CROWN_STONE);
   m.beam(a+lip,b+lip,4.2f,CROWN_COPPER);
   m.beam(a-Y*28,b-Y*28,8,CROWN_REVEAL);
   m.beam(a-Y*31+lip*.48f,b-Y*31+lip*.48f,3.8f,CROWN_COPPER);
   if(k%2==0){
     V c=point((k+2)/32.f);
     if(k%4)m.beam(a-Y*28,c,4,CROWN_COPPER);
     else m.beam(a,c-Y*28,4,CROWN_COPPER);
   }
   if(k>4&&k<28&&k%6!=2)lightline(m,a-Y*33,b-Y*33,2.1f);
 }
}
inline void skylight(Mesh& m,V o){
 m.seed=.58f;
 const int sectors=72;
 auto edge=[&](float t,float r,float y){return o+polar(2*PI*t/sectors,.582f)*r+Y*y;};
 auto bevel=[&](float inner,float y0,float outer,float y1,U mat){
   for(int i=0;i<sectors;i++){
     m.quad(edge(i,inner,y0),edge(i+1,inner,y0),
            edge(i+1,outer,y1),edge(i,outer,y1),mat);
   }
 };
 bevel(279,6,279,17,CROWN_STONE);
 bevel(272,1,279,6,CROWN_COPPER);
 bevel(259,-2,272,1,CROWN_REVEAL);
 bevel(253,-2,259,-2,CROWN_LENS);
 bevel(239,4,253,-2,CROWN_COPPER);
 bevel(229,7,239,4,CROWN_STONE);
 bevel(208,13,229,7,CROWN_REVEAL);
 bevel(198,11,208,13,CROWN_COPPER);
 bevel(180,12,198,11,CROWN_STONE);
 bevel(83,31,180,12,CROWN_REVEAL);
 bevel(76,25,83,31,CROWN_COPPER);
 bevel(71,24,76,25,CROWN_LENS);
 bevel(60,22,71,24,CROWN_REVEAL);
 bevel(42,19,60,22,CROWN_COPPER);
 m.drum(o+Y*15,18,42,45,CROWN_REVEAL,48,.582f);
 m.drum(o+Y*11,5,32,39,CROWN_LENS,48,.582f);
 m.drum(o+Y*6,7,20,24,CROWN_COPPER,40,.582f);
 for(int i=0;i<sectors;i++){
   bool main=i%3==0;
   m.seed=rnd(315+i);
   V a=edge(i,242,1),b=edge(i,182,8),c=edge(i,76,21);
   m.beam(a,b,main?7.3f:3.3f,main?CROWN_COPPER:CROWN_STONE);
   m.beam(b,c,main?6.3f:2.5f,main?CROWN_COPPER:CROWN_STONE);
   if(main){
     m.beam(a,edge(i+1,178,11),3.7f,CROWN_STONE);
     m.beam(a,edge(i-1,178,11),3.7f,CROWN_STONE);
     lightline(m,edge(i,242,-1),edge(i,207,4),2.2f);
     m.beam(edge(i,139,14),edge(i+3,139,14),2.7f,CROWN_COPPER);
   }
   if(i%3==1){
     lightline(m,edge(i+.13f,221,6),edge(i+.86f,221,6),2.4f);
     lightline(m,edge(i+.08f,137,16),edge(i+.91f,137,16),2);
   }
 }
 skin(m,o+Y*17,o+Y*35,279,250,.582f,CROWN_REVEAL,sectors);
 m.drum(o+Y*35,3,250,245,CROWN_REVEAL,sectors,.582f);
 for(int j=0;j<4;j++){
   V a=o+Y*(38+15.f*j);
   float w=251-28*j;
   m.drum(a,11,w,w-8,j==1?CROWN_BAFFLE:CROWN_STONE,sectors,.582f);
   m.drum(a+Y*11,4,w,w-4,CROWN_COPPER,sectors,.582f);
   if(j==1)m.drum(a-Y*1.5f,2,w+1,w+1,CROWN_LENS,sectors,.582f);
 }
 V a=o+Y*98;
 m.drum(a,12,123,128,CROWN_BAFFLE,64,.79f);
 m.drum(a+Y*12,3,128,128,CROWN_LENS,64,.79f);
 m.drum(a+Y*15,42,123,88,CROWN_REVEAL,64,.79f);
 m.drum(a+Y*57,17,88,52,CROWN_COPPER,64,.79f);
 m.drum(a+Y*74,7,52,43,CROWN_STONE,48,.79f);
 for(int i=0;i<32;i++){
   V f=polar(2*PI*i/32,.79f);
   m.beam(a+f*128+Y*12,a+f*90+Y*58,i%4?4:9,CROWN_COPPER);
   m.beam(a+f*89+Y*56,a+f*52+Y*74,4,CROWN_STONE);
   if(i%4==0)needle(m,a+f*87+Y*56,38+14*rnd(i+567),3);
 }
 needle(m,a+Y*79,176,26);
}

inline void concourse(Mesh& m,V p){
 constexpr float ground=5019,squash=.87f;
 constexpr int columns=28;
 m.seed=.57f;
 m.drum(p+Y*(ground-9),6,246,251,CROWN_STONE,72);
 m.drum(p+Y*(ground-3),3,251,249,CROWN_COPPER,72);
 m.drum(p+Y*ground,.6f,245,245,CROWN_DECK,72);
 auto spot=[&](float turn,float r,float y){return p+polar(2*PI*turn,squash)*r+Y*y;};
 m.seed=ground/seedMetres;
 skin(m,p+Y*ground,p+Y*5097,186,186,squash,CROWN_PUBLIC,56);
 m.seed=.66f;
 for(int k=0;k<2;k++){
   float y=ground+26+26*k;
   m.drum(p+Y*y,2.6f,203-5*k,204-5*k,CROWN_STONE,56,squash);
   skin(m,p+Y*(y+2.6f),p+Y*(y+5.8f),204-5*k,204-5*k,squash,CROWN_COPPER,56);
   m.seed=dimmed(.66f,1.4f);
   skin(m,p+Y*(y-lampLine),p+Y*y,199-5*k,199-5*k,squash,CROWN_LENS,56);
   m.seed=.66f;
 }
 for(int k=0;k<columns;k++){
   float t=float(k)/columns,pitch=1.f/columns;
   m.seed=.52f+.23f*rnd(k+83);
   m.drum(spot(t,217,ground),7,8.4f,7.4f,CROWN_COPPER,12);
   m.drum(spot(t,217,ground+7),46,5.6f,4.5f,CROWN_STONE,12);
   m.drum(spot(t,217,ground+53),3.2f,6.4f,7,CROWN_COPPER,12);
   V head=spot(t,217,ground+55);
   for(int s:{-1,0,1}){
     m.beam(head,spot(t+.38f*pitch*s,234,5101),4.4f,CROWN_STONE);
     m.beam(head,spot(t+.33f*pitch*s,197,5099),3.8f,CROWN_COPPER);
   }
   lightline(m,spot(t,208,5097.4f),spot(t+pitch,208,5097.4f),2.4f);
   m.beam(spot(t+.5f*pitch,187.4f,ground),spot(t+.5f*pitch,187.4f,5097),2.7f,CROWN_COPPER);
   for(int j=0;j<2;j++){
     U key=k*13+j;
     float u=t+pitch*(.25f+.5f*j);
     V at=p+polar(2*PI*u)*(233+8*rnd(key))+Y*ground;
     if(rnd(key+3)<.62f)tree(m,at,9+6*rnd(key+5),key+3000);
     for(int q=0;q<5;q++)crew(m,p+polar(2*PI*(u+.01f*rnd(key+q)))*(207+31*rnd(key*7+q))+Y*(ground+.6f),key*11+q);
   }
   V rail=p+polar(2*PI*t)*247+Y*(ground+3.4f),next=p+polar(2*PI*(t+pitch))*247+Y*(ground+3.4f);
   m.beam(rail,next,1.9f,CROWN_COPPER);
   m.beam(rail-Y*3.4f,rail,1.7f,CROWN_STONE);
 }
}
inline void terraces(Mesh& m,V p){
 m.seed=.53f;
 concourse(m,p);
 for(int j=0;j<4;j++){
   V a=p+axis(5+j,5100+j*46.f);
   float w=227-j*24;
   m.seed=5.1f+j;
   skin(m,a,a+Y*36,w-13,w-16,.87f,CROWN_GLASS,72);
   m.seed=.76f-j*.119f;
   m.drum(a-Y,2,w-12,w-12,CROWN_REVEAL,72,.87f);
   m.drum(a+Y*35,6,w-2,w+10,CROWN_COPPER,72,.87f);
   m.drum(a+Y*41,5,w+10,w+10,CROWN_STONE,72,.87f);
   m.drum(a+Y*46,1.3f,w+12,w+12,CROWN_REVEAL,72,.87f);
   auto f=[](float t){return polar(PI*t/18,.87f);};
   for(int k=0;k<36;k++){
     V u=f(k),b=a+u*(w-4),c=a+u*(w+6)+Y*39;
     m.beam(b,c,k%3?4.1f:8.1f,k%3?CROWN_COPPER:CROWN_STONE);
     if(k%3==0)m.beam(b+u*4+Y*4,c+u*4,2.1f,CROWN_COPPER);
     if((k+j)%4)lightline(m,a+f(k+.12f)*(w+11)+Y*44,a+f(k+.9f)*(w+11)+Y*44,1.6f);
     V d=a+u*(w+8)+Y*47;
     m.beam(d,d+Y*3,1.71f,CROWN_COPPER);
     m.beam(d+Y*3,a+f(k+1)*(w+8)+Y*50,1.11f,CROWN_COPPER);
     U key=j*401+k;
     float roof=47.3f,inner=j<3?w-37:w-60;
     if(rnd(key)<.55f)tree(m,a+f(k+.5f)*mix(inner+6,w+2,rnd(key+1))+Y*roof,8+6*rnd(key+2),key+5000);
     if(rnd(key+4)<.3f)for(int q=0;q<4;q++)crew(m,a+f(k+.2f+.15f*q)*mix(inner+5,w+4,rnd(key*3+q))+Y*roof,key*5+q);
     if(k%6==(j*2+1)%6){
       V l=a+f(k)*(w-13),r=a+f(k+1)*(w-13),reach=f(k+.5f)*17;
       float tone=m.seed;
       m.seed=(a.y+4)/seedMetres;
       m.quad(l+reach+Y*4,l+reach+Y*35,r+reach+Y*35,r+reach+Y*4,CROWN_GARDEN);
       m.quad(l+Y*4,l+Y*35,l+reach+Y*35,l+reach+Y*4,CROWN_GARDEN);
       m.quad(r+Y*4,r+Y*35,r+reach+Y*35,r+reach+Y*4,CROWN_GARDEN);
       m.seed=tone;
       m.beam(l+reach+Y*2.5f,r+reach+Y*2.5f,4.4f,CROWN_STONE);
       m.beam(l+reach+Y*35,r+reach+Y*35,3.6f,CROWN_COPPER);
       for(V q:{l,r})m.beam(q+reach+Y*2,q+reach+Y*35,2.6f,CROWN_COPPER);
     }
   }
 }
 V deck=p+axis(8,5285);
 m.drum(deck,7,111,105,CROWN_BAFFLE,64,.79f);
 m.drum(deck+Y*7,4,109,105,CROWN_COPPER,64,.79f);
 m.drum(deck+Y*11,17,68,61,CROWN_REVEAL,52,.83f);
 m.drum(deck+Y*28,3,62,60,CROWN_LENS,52,.83f);
 m.drum(deck+Y*31,12,59,38,CROWN_STONE,52,.83f);
 m.drum(deck+Y*43,9,38,25,CROWN_COPPER,48,.83f);
 needle(m,deck+Y*52,46,5.3f);
 for(int j=0;j<9;j++){
   V dir=polar(2*PI*j/9,.76f);
   V b=deck+dir*91+Y*10;
   float h=13+17*rnd(j*91+67);
   m.seed=.32f+.51f*rnd(737+j);
   m.drum(b,6,16,19,CROWN_REVEAL,20);
   m.drum(b+Y*6,2,20,20,CROWN_COPPER,20);
   m.drum(b+Y*8,h,14,13,CROWN_BAFFLE,20);
   m.drum(b+Y*(8+h),1.83f,15,16,CROWN_LENS,20);
   m.drum(b+Y*(9.83f+h),7,17,11,CROWN_STONE,20);
   m.drum(b+Y*(16.83f+h),5,11,6,CROWN_COPPER,20);
   for(int l=0;l<6;l++){
     V u=polar(PI*l/3);
     m.beam(b+u*17+Y*7,b+u*14+Y*(11+h),2,CROWN_COPPER);
   }
   if(j%3!=0)needle(m,b+Y*(21+h),24+33*rnd(27+j),2.6f);
   m.beam(b+Y*7,b-dir*40+Y*22,6,CROWN_STONE);
 }
}
inline void build(Mesh& m,V p){
 for(int id=1;id<=4;id++){
   pier(m,p,id);
   gallery(m,p,id);
 }
 skylight(m,p+Y*5913);
 terraces(m,p);
}
}
