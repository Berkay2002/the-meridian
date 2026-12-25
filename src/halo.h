#pragma once
#include "crown.h"
#include "localfleet.h"

namespace crown {
enum Sector{Promenade,Viaduct,Services,Orchard,Cargo,Hotel};
enum Pad{Terminal,Restaurant,Freightyard,Workshop,Shuttles,Lounge};
inline Sector sector(int k){
 const Sector plan[landings]={Viaduct,Services,Promenade,Orchard,Viaduct,Cargo,Hotel,Services,Promenade,Orchard,Viaduct,Hotel};
 return plan[k];
}
inline Pad pad(int k){
 const Pad plan[landings]={Freightyard,Lounge,Workshop,Shuttles,Restaurant,Terminal,Lounge,Workshop,Restaurant,Terminal,Freightyard,Shuttles};
 return plan[k];
}
inline float padScale(int k){return k==9||k==10?1.f:.84f+.14f*rnd(k*61+17);}

inline void craft(Mesh& m,V at,float heading,float length,int type,int key){
 float tone=m.seed;
 U k=U(key)*977;
 do m.seed=rnd(++k);while(localfleet::model(m.seed)!=type);
 V f=polar(heading),r=cross(Y,f);
 localfleet::place(m,{at+Y*(.62f*length/6),f,r,Y},length/6);
 m.seed=tone;
 for(int s:{-1,1})m.beam(at+r*(s*.13f*length)-f*(.26f*length)+Y*.5f,at+r*(s*.13f*length)+f*(.26f*length)+Y*.5f,1.1f,CROWN_REVEAL);
}
inline void crate(Mesh& m,V at,float heading,V size,int key){
 float tone=m.seed;
 m.seed=rnd(key*331+7);
 m.box(at+Y*(size.y*.5f),size,key%3?CROWN_CREW:CROWN_BAFFLE,-heading);
 m.seed=tone;
}
inline void gathering(Mesh& m,V at,float spread,int count,int key){
 for(int k=0;k<count;k++)crew(m,at+polar(2.4f*k)*(spread*sqrtf((k+.5f)/count)),key*53+k);
}

inline void bowl(Mesh& m,V c,float s,Pad kind,float phi){
 m.drum(c,45,54*s,82*s,kind==Workshop||kind==Freightyard?CROWN_BAFFLE:CROWN_REVEAL,40);
 m.drum(c-Y*16,17,29*s,55*s,CROWN_COPPER,40);
 m.drum(c-Y*19,4,27*s,30*s,CROWN_REVEAL,40);
 m.drum(c-Y*20,3,14*s,16*s,CROWN_LENS,32);
 m.drum(c-Y*23,4,9*s,10*s,CROWN_COPPER,32);
 bool lounge=kind==Restaurant||kind==Lounge||kind==Terminal;
 for(int l=0;l<4;l++){
   if(lounge&&(l==1||l==2))continue;
   m.drum(c+Y*(8*l+6),3,(61+5*l)*s,(63+5*l)*s,CROWN_STONE,40);
 }
 if(lounge){
   float tone=m.seed;
   m.seed=(c.y+13)/seedMetres;
   skin(m,c+Y*13,c+Y*30,66*s,76.5f*s,1,CROWN_PUBLIC,40);
   m.seed=tone;
   m.drum(c+Y*10,3,64*s,67.5f*s,CROWN_COPPER,40);
   m.drum(c+Y*30,3.4f,77.5f*s,79.5f*s,CROWN_STONE,40);
 }
 for(int k=0;k<32;k++){
   V a=polar(PI*k/16);
   bool heavy=k%4==0;
   if(heavy||(!lounge&&k%2==0))
     m.beam(c+a*(55*s)+Y*1,c+a*(82*s)+Y*41,heavy?4.6f:2.8f,heavy?CROWN_COPPER:CROWN_STONE);
   if(k%2==0)m.beam(c+a*(28*s)-Y*17,c+a*(58*s)+Y*3,3.8f,CROWN_STONE);
 }
 if(kind==Workshop){
   V out=polar(phi),along=cross(out,Y);
   for(int k=-3;k<=3;k++){
     V foot=c+out*(66*s)+along*(k*11.f*s)-Y*3;
     m.beam(foot,foot+out*(22*s)+Y*46,1.9f,CROWN_COPPER);
     if(k<3)for(int j=0;j<4;j++){
       V lift=out*(22*s*(j+.3f)/4)+Y*(46*(j+.3f)/4);
       m.beam(foot+lift,foot+along*(11*s)+lift,j%2?1.3f:2.3f,j%2?CROWN_COPPER:CROWN_STONE);
     }
   }
 }
}
inline void apronDeck(Mesh& m,V c,float s,Pad kind,int index){
 m.drum(c+Y*42,4,81*s,84*s,CROWN_COPPER,40);
 m.drum(c+Y*46,14,80*s,80*s,CROWN_REVEAL,40);
 m.drum(c+Y*60,4,89*s,89*s,CROWN_COPPER,48);
 m.drum(c+Y*64,1,86*s,86*s,CROWN_STONE,48);
 bool planted=kind==Restaurant||kind==Lounge;
 m.drum(c+Y*65,1,(planted?74:79)*s,(planted?74:79)*s,CROWN_DECK,48);
 if(!planted){
   m.drum(c+Y*66,.5f,61*s,61*s,CROWN_COPPER,48);
   m.drum(c+Y*66.5f,.4f,57*s,57*s,CROWN_DECK,48);
   m.drum(c+Y*66.9f,.4f,27*s,27*s,CROWN_STONE,40);
   m.drum(c+Y*67.3f,.4f,23.5f*s,23.5f*s,CROWN_DECK,40);
 }
 for(int k=0;k<32;k++){
   V a=polar(PI*k/16),b=polar(PI*(k+1)/16);
   V mount=c+a*(80*s)+Y*45;
   m.beam(mount,mount+Y*16,k%4?2:4.2f,CROWN_STONE);
   bool dark=kind==Workshop?k%3!=0:kind==Freightyard?k%2!=0:k%5==0;
   if(!dark)lightline(m,mount+Y*10,c+b*(80*s)+Y*55,1.8f);
   if(k%2==0)m.drum(c+a*(83*s)+Y*65,2.7f,1.6f,1.4f,k%6?CROWN_LENS:BEACON,6);
   if((k+index)%8<6){
     m.beam(c+a*(88*s)+Y*64,c+a*(88*s)+Y*67.6f,1.1f,CROWN_COPPER);
     m.beam(c+a*(88*s)+Y*67.6f,c+b*(88*s)+Y*67.6f,1.2f,CROWN_COPPER);
   }
 }
}
inline void furnish(Mesh& m,V c,float phi,float s,Pad kind,int index){
 V r=polar(phi),along=cross(r,Y),deck=c+Y*67;
 auto at=[&](float out,float across){return deck+r*(out*s)+along*(across*s);};
 if(kind==Terminal){
   craft(m,at(12,8),phi+1.93f,47,1,index*11+1);
   craft(m,at(40,-38),phi+.4f,21,3,index*11+2);
   craft(m,at(-10,-46),phi+2.6f,18,0,index*11+3);
   for(int k=0;k<5;k++){
     V foot=at(-62+3*k,-30+15.f*k);
     m.beam(foot,foot+Y*15,2.4f,CROWN_STONE);
     m.beam(foot+Y*15,foot+Y*17+r*(25*s),2,CROWN_COPPER);
   }
   m.quad(at(-64,-33)+Y*15,at(-52,33)+Y*15,at(-24,33)+Y*18,at(-36,-33)+Y*18,CROWN_COPPER);
   m.quad(at(-62,-31)+Y*13.8f,at(-50,31)+Y*13.8f,at(-47,31)+Y*14,at(-59,-31)+Y*14,CROWN_LENS);
   for(int k=0;k<4;k++)gathering(m,at(-36+8*k,-24+17.f*k),6.5f,11,index*7+k);
 }else if(kind==Shuttles){
   craft(m,at(4,0),phi+.52f*index,31,index%2?2:0,index*11+1);
   if(index%2)craft(m,at(-34,41),phi-1.1f,19,3,index*11+2);
   gathering(m,at(-24,-16),7,9,index*7);
   m.beam(at(-70,20)+Y*4,at(-36,20)+Y*4,8,CROWN_REVEAL);
   lightline(m,at(-70,20)+Y*8.6f,at(-35,20)+Y*8.6f,2.2f);
 }else if(kind==Workshop){
   craft(m,at(6,-14)+Y*7,phi+1.2f,38,1,index*11+4);
   for(float u:{-15.f,15.f})m.box(at(6,-14+u)+Y*3.4f,v(5,7,5),CROWN_STONE,-phi);
   V mast=at(-34,38);
   m.beam(mast,mast+Y*46,4.2f,CROWN_COPPER);
   m.beam(mast+Y*44-along*(18*s),mast+Y*46+along*(-62*s)+r*(30*s),3.4f,CROWN_COPPER);
   m.beam(mast+Y*44,mast+Y*58,2.6f,CROWN_STONE);
   m.beam(mast+Y*58,mast+Y*46+along*(-44*s)+r*(21*s),1.2f,CROWN_STONE);
   m.box(at(-52,-26)+Y*8,v(26,17,34)*s,CROWN_BAFFLE,-phi);
   m.box(at(-52,-26)+Y*17,v(28,2,36)*s,CROWN_STONE,-phi);
   for(int k=0;k<6;k++)crate(m,at(38+6.f*(k%3),30+9.f*(k/3)),phi,v(5,4,8),index*17+k);
 }else if(kind==Freightyard){
   craft(m,at(24,24),phi-.62f,52,1,index*11+5);
   for(int k=0;k<18;k++){
     int row=k%6,tier=k/12,line=(k/6)%2;
     if(rnd(index*83+k)<.17f)continue;
     crate(m,at(-54+line*13.f,-46+row*15.5f)+Y*(tier*7.f),phi,v(11,6.6f,14)*s,index*29+k);
   }
   for(int q:{-1,1})for(int w:{0,1}){
     V leg=at(-66+34.f*w,q*58.f);
     m.beam(leg,leg+Y*33,3.1f,CROWN_COPPER);
   }
   for(int w:{0,1})m.beam(at(-66+34.f*w,-60)+Y*33,at(-66+34.f*w,60)+Y*33,4,CROWN_COPPER);
   m.beam(at(-68,14)+Y*35,at(-30,14)+Y*35,5.4f,CROWN_STONE);
   m.beam(at(-48,14)+Y*33,at(-48,14)+Y*17,1.3f,CROWN_REVEAL);
   crate(m,at(-48,14)+Y*10,phi,v(11,6.6f,14)*s,index*29+31);
 }else{
   V hall=at(-8,0);
   m.drum(hall,2,38*s,37*s,CROWN_STONE,32);
   float tone=m.seed;
   m.seed=(hall.y+2)/seedMetres;
   skin(m,hall+Y*2,hall+Y*11,33*s,33*s,1,CROWN_PUBLIC,32);
   m.seed=tone;
   m.drum(hall+Y*11,2.4f,37*s,38.5f*s,CROWN_COPPER,32);
   int gores=16;
   for(int k=0;k<gores;k++){
     auto shell=[&](int u,float q){return hall+polar(2*PI*u/gores)*(33*s*cosf(q))+Y*(13.4f+17*s*sinf(q));};
     for(int j=0;j<3;j++){
       float q=.43f*j,t=.43f*(j+1);
       float key=m.seed;
       m.seed=hall.y/seedMetres;
       m.quad(shell(k,q),shell(k,t),shell(k+1,t),shell(k+1,q),kind==Restaurant?CROWN_GARDEN:CROWN_COPPER);
       m.seed=key;
       m.beam(shell(k,q),shell(k,t),k%4?1.4f:2.4f,CROWN_STONE);
     }
   }
   m.drum(hall+Y*(13+16*s),4,10*s,8*s,CROWN_COPPER,16);
   needle(m,hall+Y*(16+16*s),17,2.6f);
   for(int k=0;k<22;k++){
     float a=2*PI*(k+.6f*rnd(index*91+k))/22;
     tree(m,deck-Y+polar(a)*((61+13*rnd(index*47+k))*s),8+6*rnd(index*13+k),index*400+k);
   }
   for(int k=0;k<5;k++)gathering(m,deck-Y+polar(1.23f*k+index)*(50*s),5.5f,8,index*7+k);
 }
}
inline void stand(Mesh& m,V c,float phi,int index){
 V r=polar(phi),along=cross(r,Y);
 float s=padScale(index);
 Pad kind=pad(index);
 m.seed=.37f+.412f*rnd(index+543);
 bowl(m,c,s,kind,phi);
 apronDeck(m,c,s,kind,index);
 furnish(m,c,phi,s,kind,index);
 for(int k:{-1,1}){
   V door=c-r*42+along*(k*48.f*s)+Y*68;
   m.beam(door,door-r*61,13,CROWN_REVEAL);
   m.beam(door+Y*7,door-r*61+Y*7,2.4f,CROWN_COPPER);
   m.box(door+r*6,v(7,11,11),CROWN_BAFFLE,-phi);
   V land=c+polar(phi+k*1.12f)*(74*s)+Y*65;
   m.drum(land,9,7,9,CROWN_COPPER,12);
   m.drum(land+Y*9,2,8,7,CROWN_LENS,12);
   needle(m,land+Y*11,k==1?34:18,3);
 }
}

struct Halo{
 Mesh& m;V p;
 V at(float a,float out,float y)const{return p+ringPoint(a,ringRadius(a)+out,y);}
 struct Cut{float a,b;};
 void bar(Cut c,float from,float lo,float to,float hi,float width,U mat){
   if(mat==CROWN_LENS)lightline(m,at(c.a,from,lo),at(c.b,to,hi),width);
   else m.beam(at(c.a,from,lo),at(c.b,to,hi),width,mat);
 }
 void run(Cut c,float out,float y,float width,U mat){bar(c,out,y,out,y,width,mat);}
 void wall(Cut c,float out,float lo,float hi,U mat){
   m.quad(at(c.a,out,lo),at(c.a,out,hi),at(c.b,out,hi),at(c.b,out,lo),mat);
 }
 void floor(Cut c,float in,float out,float y,U mat){
   m.quad(at(c.a,in,y),at(c.b,in,y),at(c.b,out,y),at(c.a,out,y),mat);
 }
 void slab(Cut c,float in,float out,float lo,float hi,U mat){
   floor(c,in,out,lo,mat);floor(c,in,out,hi,mat);wall(c,out,lo,hi,mat);wall(c,in,lo,hi,mat);
 }
 void lit(Cut c,float out,float lo,float hi,U mat){
   float tone=m.seed;
   m.seed=at(.5f*(c.a+c.b),out,lo).y/seedMetres;
   wall(c,out,lo,hi,mat);
   m.seed=tone;
 }
 void promenade(Cut c,int i){
   slab(c,-46,-9,-44,-22,CROWN_BAFFLE);
   slab(c,-11,9,-25,-21,CROWN_STONE);
   wall(c,8.6f,-21,-17.6f,CROWN_COPPER);
   lit(c,-9,-21,32,CROWN_PUBLIC);
   slab(c,-46,5,32,40,CROWN_STONE);
   run(c,1,30.6f,1.8f,CROWN_LENS);
   m.beam(at(c.a,1,-40),at(c.a,1,40),5.4f,CROWN_STONE);
   m.beam(at(c.a,4,-22),at(c.a,4,36),2.4f,CROWN_COPPER);
   float mid=.5f*(c.a+c.b);
   m.beam(at(c.a,1,14),at(mix(c.a,mid,.45f),1,25),3.2f,CROWN_STONE);
   m.beam(at(mix(c.a,mid,.45f),1,25),at(mix(c.b,mid,.45f),1,25),3.2f,CROWN_STONE);
   m.beam(at(mix(c.b,mid,.45f),1,25),at(c.b,1,14),3.2f,CROWN_STONE);
   gathering(m,at(mid,0,-21),4.4f,5,i);
   if(i%3==0)tree(m,at(mid,4,-21),8,i*5);
 }
 void viaduct(Cut c,int i){
   for(float d:{2.f,-40.f}){
     bool up=i&1;
     m.beam(at(c.a,d,up?-42.f:42.f),at(c.b,d,up?42.f:-42.f),6.2f,CROWN_STONE);
     if(up)m.beam(at(c.a,d,-44),at(c.a,d,44),4.4f,CROWN_COPPER);
     m.beam(at(c.b,d,up?33.f:-33.f),at(c.b,d,up?46.f:-46.f),13,CROWN_COPPER);
   }
   slab(c,-37,-3,-35,-30,CROWN_REVEAL);
   for(float d:{-26.f,-14.f})run(c,d,-29,2,CROWN_STONE);
   if(i%3==1)run(c,-3,-31.4f,1.8f,CROWN_LENS);
   if(i%12==3||i%12==4||i%12==5){
     slab(c,-26,-14,-26,-15,CROWN_STONE);
     lit(c,-13.6f,-23,-17,CROWN_PUBLIC);
     lit(c,-26.4f,-23,-17,CROWN_PUBLIC);
   }
 }
 void services(Cut c,int i){
   slab(c,-46,-9,-42,40,CROWN_BAFFLE);
   for(float y:{-30.f,-3.f,24.f})slab(c,-10,-1,y,y+3.4f,CROWN_STONE);
   V a=at(c.a,1,-14),b=at(c.b,1,-14);
   m.tube(a,b,4.6f,4.6f,CROWN_COPPER,9);
   m.tube(a+Y*27,b+Y*27,3.3f,3.3f,CROWN_REVEAL,8);
   m.beam(at(c.a,2,-40),at(c.a,2,40),i%3?3.1f:7,i%3?CROWN_REVEAL:CROWN_COPPER);
   if(i%4==1){
     V tank=at(.5f*(c.a+c.b),5,-39);
     m.drum(tank,31,8.4f,8.4f,CROWN_STONE,14);
     m.drum(tank+Y*31,5,8.4f,3,CROWN_COPPER,14);
     m.drum(tank+Y*12,2.4f,9.2f,9.2f,CROWN_REVEAL,14);
   }
   if(i%4==3)m.drum(at(c.a,-24,52),17,5.4f,4.1f,CROWN_BAFFLE,12);
   if(i%5==2)run(c,-.4f,29,2.4f,CROWN_LENS);
 }
 void orchard(Cut c,int i){
   lit(c,-20,-37,36,CROWN_GARDEN);
   slab(c,-46,2,-44,-37,CROWN_STONE);
   slab(c,-46,-9,-3,1,CROWN_STONE);
   wall(c,2,-37,-34,CROWN_COPPER);
   slab(c,-46,-8,36,42,CROWN_STONE);
   run(c,-11,35,2,CROWN_LENS);
   run(c,-12,-4,1.8f,CROWN_LENS);
   V last=at(c.a,3,-42);
   for(int k=1;k<=4;k++){
     float q=k/4.f;
     V next=at(c.a,3+7*sinf(PI*q)-5*q,-42+84*q);
     m.beam(last,next,i%2?2.6f:4.2f,i%2?CROWN_COPPER:CROWN_STONE);
     last=next;
   }
   for(int k=0;k<3;k++){
     U key=i*61+k;
     tree(m,at(mix(c.a,c.b,(k+.2f+.6f*rnd(key))/3),-6-9*rnd(key+5),-37),14+10*rnd(key+9),key);
     if(k<2)tree(m,at(mix(c.a,c.b,(k+.3f)/2),-13,1),9+6*rnd(key+11),key+31);
   }
 }
 void cargo(Cut c,int i){
   for(float y:{-40.f,-13.f,14.f})slab(c,-46,1,y,y+3.4f,CROWN_STONE);
   wall(c,-30,-40,40,CROWN_BAFFLE);
   for(int j=0;j<3;j++)for(int k=0;k<2;k++){
     U key=i*31+j*7+k;
     if(rnd(key)<.24f)continue;
     float a=mix(c.a,c.b,.27f+.47f*k);
     crate(m,at(a,-9,-36.6f+27*j),a,v(13,rnd(key+3)<.5f?9.f:18.f,10.4f),key);
   }
   m.beam(at(c.a,2,-42),at(c.a,2,42),i%4?3.4f:6.8f,i%4?CROWN_COPPER:CROWN_STONE);
   if(i%4==0){
     V boom=at(c.a,-8,37),end=at(c.a,17,37);
     m.beam(boom,end,4.2f,CROWN_COPPER);
     m.beam(end,end-Y*21,1.3f,CROWN_REVEAL);
     crate(m,end-Y*29,c.a,v(12,8,10),i*31+77);
   }
   if(i%2)run(c,-3,12.6f,1.8f,CROWN_LENS);
 }
 void hotel(Cut c,int i){
   float tone=m.seed;
   m.seed=rnd(i*17+3);
   wall(c,-9,-42,36,CROWN_SUITE);
   m.seed=tone;
   slab(c,-46,-9.3f,-44,-41,CROWN_STONE);
   slab(c,-46,3,36,42,CROWN_STONE);
   for(int k=0;k<6;k++){
     float y=-40+12.6f*k;
     bool left=(i+k)&1;
     Cut part={mix(c.a,c.b,left?.04f:.42f),mix(c.a,c.b,left?.6f:.97f)};
     slab(part,-9,2.4f,y,y+1.8f,CROWN_REVEAL);
     wall(part,2.4f,y,y+4.4f,(i*7+k)%5?CROWN_STONE:CROWN_COPPER);
     if((i*5+k)%7==0)tree(m,at(part.a,-3,y+1.8f),6.4f,i*9+k);
   }
   m.beam(at(c.a,-3,-43),at(c.a,-3,40),i%3?3.4f:7,i%3?CROWN_COPPER:CROWN_STONE);
 }
 void deck(Cut c,int i,Sector kind){
   slab(c,-46,2,48,52,CROWN_DECK);
   wall(c,6,46,56,CROWN_COPPER);
   wall(c,-47,46,55.4f,CROWN_COPPER);
   bool open=kind==Promenade||kind==Orchard||kind==Hotel;
   if(open){
     if(i%2)tree(m,at(c.a,-7,52),9+4*rnd(i),i+7000);
     if(i%3==0){
       m.beam(at(c.a,-34,52),at(c.a,-34,62),1.6f,CROWN_REVEAL);
       m.drum(at(c.a,-34,62),2.2f,2.3f,1.6f,CROWN_LENS,8);
     }
     if(i%4==1)gathering(m,at(c.a,-22,52),6,7,i+90);
     if(i%6==4){
       slab(c,-40,-18,52,60,CROWN_REVEAL);
       lit(c,-17.6f,52,59,CROWN_PUBLIC);
       slab(c,-42,-14,60,62.4f,CROWN_COPPER);
     }
   }else if(i%3==1){
     slab(c,-38,-12,52,58+5*rnd(i+3),CROWN_BAFFLE);
     slab(c,-33,-17,60,64,CROWN_REVEAL);
   }
   bool lamps=open?i%5!=0:i%4==0;
   if(lamps)bar(c,8,46,8,46,1.7f,CROWN_LENS);
 }
 void portal(float a,float width){
   for(float d:{4.f,-46.f})m.beam(at(a,d,-54),at(a,d,56),width,CROWN_STONE);
   for(float y:{-54.f,54.f})m.beam(at(a,-50,y),at(a,8,y),width,CROWN_STONE);
   m.beam(at(a,8,-34),at(a,8,38),width*.42f,CROWN_COPPER);
 }
 void segment(int i){
   constexpr int count=12*landings;
   Cut c={2*PI*i/count,2*PI*(i+1)/count};
   Sector kind=sector(i/12);
   m.seed=.26f+.44f*rnd(i/12+411)+.12f*rnd(i+77);
   for(int k:{-1,1}){
     run(c,0,46.f*k,k==1?13.f:19.f,CROWN_COPPER);
     run(c,-15,46.f*k,18,CROWN_REVEAL);
     run(c,-42,46.f*k,13,CROWN_COPPER);
   }
   run(c,-41,-81,9,CROWN_STONE);
   if(i%3==0){
     m.beam(at(c.a,-12,-48),at(c.a,-41,-81),5,CROWN_STONE);
     m.beam(at(c.a,-42,-48),at(c.a,-41,-81),4,CROWN_COPPER);
   }else if(i%3==1)m.beam(at(c.a,-41,-81),at(c.b,-14,-50),3.4f,CROWN_STONE);
   if(kind==Promenade)promenade(c,i);
   else if(kind==Viaduct)viaduct(c,i);
   else if(kind==Services)services(c,i);
   else if(kind==Orchard)orchard(c,i);
   else if(kind==Cargo)cargo(c,i);
   else hotel(c,i);
   deck(c,i,kind);
   if(i%12==6)portal(c.a,8.4f);
   if(i%12==1||i%12==11)portal(i%12==1?c.a:c.b,6);
 }

 void spoke(int k){
   float a=2*PI*k/landings,r=ringRadius(a);
   V out=polar(a),along=cross(out,Y);
   V inner=p+ringPoint(a,211,-9),outer=at(a,-24,-18);
   V heel=p+ringPoint(a,164,-170),toe=at(a,-12,-39);
   m.seed=.29f+.4f*rnd(k+631);
   m.beam(heel,toe,24,CROWN_STONE);
   for(int s:{-1,1}){
     m.beam(heel+Y*(10.f*s)+along*9,toe+Y*(10.f*s)+along*9,5,CROWN_COPPER);
     m.beam(heel+Y*(10.f*s)-along*9,toe+Y*(10.f*s)-along*9,5,CROWN_COPPER);
   }
   constexpr int panels=9;
   int style=k%3;
   auto deckAt=[&](float t,float across,float y){return mix(inner,outer,t)+along*across+Y*y;};
   auto strutAt=[&](float t){return mix(heel,toe,t);};
   for(int j=0;j<panels;j++){
     float t=float(j)/panels,q=float(j+1)/panels;
     auto strip=[&](float across,float y,float width,U mat){m.beam(deckAt(t,across,y),deckAt(q,across,y),width,mat);};
     strip(-8,-6,17,CROWN_REVEAL);strip(8,-6,17,CROWN_REVEAL);
     for(int s:{-1,1}){
       strip(17.f*s,-3,5.6f,CROWN_COPPER);
       m.beam(deckAt(q,12.f*s,-12),strutAt(q)+along*(9.f*s),5.2f,CROWN_STONE);
       V low=j%2?strutAt(q):strutAt(t),high=j%2?deckAt(t,12.f*s,-12):deckAt(q,12.f*s,-12);
       m.beam(high,low+along*(9.f*s),4,CROWN_COPPER);
     }
     if(style==0){
       float tone=m.seed;
       for(int s:{-1,1}){
         m.seed=deckAt(t,0,2).y/seedMetres;
         m.quad(deckAt(t,13.f*s,2),deckAt(t,13.f*s,19),deckAt(q,13.f*s,19),deckAt(q,13.f*s,2),CROWN_PUBLIC);
         m.seed=tone;
         m.beam(deckAt(t,14.f*s,0),deckAt(t,14.f*s,21),3.6f,CROWN_STONE);
         strip(12.f*s,21,3.4f,CROWN_COPPER);
       }
       m.quad(deckAt(t,-14,20),deckAt(q,-14,20),deckAt(q,0,26),deckAt(t,0,26),CROWN_COPPER);
       m.quad(deckAt(t,14,20),deckAt(q,14,20),deckAt(q,0,26),deckAt(t,0,26),CROWN_STONE);
     }else if(style==1){
       for(int s:{-1,1}){
         bool up=(j+(s>0))&1;
         m.beam(deckAt(t,15.f*s,up?1.f:22.f),deckAt(q,15.f*s,up?22.f:1.f),3.8f,CROWN_STONE);
         strip(15.f*s,23,5,CROWN_COPPER);
         strip(4.5f*s,3,1.8f,CROWN_STONE);
       }
       if(j>=3&&j<6){
         m.beam(deckAt(t+.012f,0,9),deckAt(q-.004f,0,9),9.4f,CROWN_STONE);
         m.beam(deckAt(t+.02f,0,10.4f),deckAt(q-.012f,0,10.4f),9.9f,CROWN_ARCADE);
       }
     }else{
       for(int s:{-1,1}){
         m.tube(deckAt(t,7.f*s,6),deckAt(q,7.f*s,6),4.1f,4.1f,s>0?CROWN_COPPER:CROWN_REVEAL,9);
         strip(16.5f*s,5.4f,1.5f,CROWN_COPPER);
       }
       if(j%2)m.beam(deckAt(t,-13,1),deckAt(t,13,1),4.6f,CROWN_STONE);
     }
     if((j+k)%2)for(int s:{-1,1})lightline(m,deckAt(t+.02f,18.6f*s,-6.6f),deckAt(q-.02f,18.6f*s,-6.6f),1.7f);
   }
   for(float t:{.16f,.985f}){
     V c=deckAt(t,0,0);
     for(int s:{-1,1})m.beam(c+along*(22.f*s)-Y*24,c+along*(22.f*s)+Y*33,9,CROWN_STONE);
     m.beam(c-along*27+Y*33,c+along*27+Y*33,10,CROWN_COPPER);
     lightline(m,c-along*18+Y*27,c+along*18+Y*27,2);
   }
   V knuckle=toe-Y*4;
   m.tube(knuckle-along*19,knuckle+along*19,11,11,CROWN_REVEAL,16);
   m.tube(knuckle-along*22,knuckle+along*22,5,5,CROWN_COPPER,12);
   stand(m,at(a,21,-49),a,k);
 }

 void yoke(int id){
   float y=5010;
   for(int k=0;k<4;k++){
     V c=section(id,y);
     y=5010+111*sinf(atan2f(c.z,c.x)+.16f);
   }
   V centre=section(id,y);
   float bearing=atan2f(centre.z,centre.x);
   m.seed=.38f+.09f*id;
   auto collar=[&](float height,float grow,float metres,U mat){
     m.drum(p+section(id,height),metres,radius(id,height)+grow,radius(id,height)+grow,mat,40,.93f);
   };
   collar(y-196,9,13,CROWN_STONE);
   collar(y-183,11,3.4f,CROWN_COPPER);
   collar(y+118,9,11,CROWN_STONE);
   collar(y+129,11,3.4f,CROWN_COPPER);
   for(int s=-2;s<=2;s++){
     float a=bearing+.092f*s;
     V out=polar(a),along=cross(out,Y);
     auto grip=[&](float height,float grow){
       V c=section(id,height),flat=v(c.x,0,c.z);
       float reach=radius(id,height)+grow,lean=dot(flat,out);
       float miss=dot(flat,flat)-lean*lean;
       return p+out*(lean+sqrtf(fmaxf(1,reach*reach-miss)))+Y*height;
     };
     float bed=110*sinf(a+.16f)+5010-57;
     V foot=grip(y-188,2),seat=p+out*(ringRadius(a)-23)+Y*bed;
     V elbow=mix(foot,seat,.52f)-Y*15;
     m.beam(foot,elbow,s%2?17.f:25.f,CROWN_STONE);
     m.beam(elbow,seat,s%2?15.f:22.f,CROWN_STONE);
     for(int q:{-1,1}){
       V lip=along*(q*(s%2?8.f:12.f))+out*5;
       m.beam(foot+lip,elbow+lip,5,CROWN_COPPER);
       m.beam(elbow+lip,seat+lip,5,CROWN_COPPER);
     }
     m.tube(elbow-along*17,elbow+along*17,8.4f,8.4f,CROWN_REVEAL,14);
     m.tube(seat-along*15,seat+along*15,9.6f,9.6f,CROWN_COPPER,14);
     if(s%2==0){
       V anchor=grip(y+123,4),eye=at(a,-20,54);
       for(int q:{-1,1})m.beam(anchor+along*(5.f*q),eye+along*(11.f*q),3.4f,CROWN_COPPER);
       m.box(eye,v(13,15,31),CROWN_STONE,-a);
       m.tube(anchor-along*10,anchor+along*10,6,6,CROWN_REVEAL,12);
     }
   }
 }
 void build(){
   for(int i=0;i<12*landings;i++)segment(i);
   for(int k=0;k<landings;k++)spoke(k);
   for(int id=1;id<=4;id++)yoke(id);
 }
};
}
