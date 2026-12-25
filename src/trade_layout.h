#pragma once
#include "stall_layout.h"
#include "typeface.h"

namespace trade {
enum Trade{NOODLES,STEAMER,TEA,FRUIT,GREENS,BAKERY,SPICE,FISH,REPAIRS,POTS,trades};
constexpr unsigned long long leftTrades=0x9286407132851043ull,rightTrades=0x0847325304365439ull;
SHARED Trade tradeOf(int index,int side){return Trade(((side<0?leftTrades:rightTrades)>>(4*index))&15);}
ONCE float roll(U key){return rnd(key);}
using stalls::shopAt;
ONCE U keyOf(int index,int side,int salt){return hash32(U(index*151+(side+1)*3571+salt*7793+91));}
SHARED bool hasTower(int index,int side){
 U key=hash32(U(3148*index+side));
 return stalls::coverOf(index,side)<stalls::PLANKS&&(key%4==1||key%4==3);
}
TABLE script::Word names[trades]={script::spell(3,9,23,14),script::spell(8,2,18,5,10),script::spell(6,13,21),script::spell(12,7,20,1,16),
 script::spell(15,22,9,3),script::spell(17,5,4,11),script::spell(19,10,6,14,23),
 script::spell(4,16,23,8),script::spell(1,12,18,13,5),script::spell(20,3,11,7)};
SHARED script::Word nameOf(Trade t){return names[t];}
ONCE script::Word keeper(U key,int letters){
 script::Word name=0;
 ROLLED
 for(int k=0;k<letters;k++)name|=script::Word(1+hash32(key+U(k)*31u)%U(script::glyphs))<<(5*k);
 return name;
}

enum Ware{TIMBER,PAINTWORK,TIN,IRONWORK,BRASSWARE,ENAMELWARE,GLAZE,CLAYWARE,BAMBOO,LINEN,SILK,RIND,LEAFAGE,ROOTS,FLESH,CRUST,
 SCALES,CRUSHED,POWDER,BROTH,CARD,TILE,PLASTIC,COPPER,wares};
enum Part{FACE,TUBE,SKIN,BULB,FUSE};
enum Style{BARE,TUBES,PAINTED,BACKLIT,STACK,MENU,BANNER};
enum Hue{VERMILION,AMBER,TEAL,CREAM,LEAFGREEN,ROSE,hues};
constexpr int slots=4,boards=32*slots,perStall=5,lanterns=32*perStall;
constexpr float bladeGap=.36f;
SHARED float code(Part part,int id){return float(int(part)*256+id)+.5f;}
SHARED int stallOf(int id){return (id>>1)&15;}
SHARED int sideOf(int id){return id&1?1:-1;}
SHARED int named(int index,int side,int slot){return slot*32+2*index+(side>0);}
SHARED V place(const Stand& s,int side,float u,float y,float z){return s.p+v(-side*u,y,z);}

struct Board{
 V c,right,out;
 float w,h;
 Style style;
 Hue hue;
 Trade trade;
 U key;
 int id;
 script::Word name;
 FN float half(int axis)const{return .5f*(axis?h:w);}
 FN V at(float x,float y,float proud=0)const{return c+right*x+v(0,y,0)+out*proud;}
 FN bool upright()const{return h>w;}
};
SHARED float fract01(float a){return a-floorf(a);}
SHARED Style roofStyle(int index,int side){
 if(side<0)return index==10?TUBES:index==13||index==4?BACKLIT:PAINTED;
 return index==7||index==13?TUBES:index==1?BACKLIT:PAINTED;
}
SHARED Hue hueOf(Trade t){return Hue(0x3120145410ull>>(4*t)&15);}
ONCE Board board(int id){
 int index=stallOf(id),side=sideOf(id),slot=id>>5;
 Stand s=shopAt(index,side);
 Trade t=tradeOf(index,side);
 U key=keyOf(index,side,slot+3);
 float a=roll(key+1),b=roll(key+2);
 Board d{};
 d.trade=t;d.key=key;d.id=id;d.hue=hueOf(t);d.name=nameOf(t);
 float turn=0,u=0,y=0,z=0;
 if(slot==0){
   if(index%3!=1)return d;
   d.style=roofStyle(index,side);
   d.w=fminf(4.7f,(.51f+.09f*a)*s.length);d.h=1.07f+.23f*b;
   u=2.83f;y=s.top+.57f+.5f*d.h+.17f*a;z=.21f*(b-.5f)*s.length;
   turn=.23f+.17f*b;
 }else if(slot==1){
   d.style=a<.37f?BACKLIT:MENU;
   d.w=(d.style==MENU?.29f+.13f*b:.21f+.11f*b)*s.length;d.h=.73f+.21f*b;
   u=-1.87f;y=2.27f+.06f*a;z=(a-.5f)*.41f*s.length;
   if(d.style==MENU)d.hue=CREAM;
 }else if(slot==2){
   d.style=a<.41f?STACK:a<.67f?BACKLIT:a<.83f?BANNER:TUBES;
   if(index%3==1&&d.style!=STACK)d.style=BANNER;
   d.w=.49f+.29f*b;
   d.h=1.43f+.71f*fract01(7*a+3*b);
   if(d.style!=STACK)d.name=keeper(key+5,3+int(key%2));
   if(index==6&&side<0)d.h=fminf(d.h,1.57f);
   u=2.97f+.17f*a;y=fmaxf(2.71f,s.top-.67f+.31f*b)+.5f*d.h;z=-.5f*s.length-bladeGap;
   turn=.5f*PI-.29f-.21f*b;
   d.hue=Hue((int(d.hue)+1+int(3*fract01(11*b)))%hues);
 }else{
   if(index%3==1||hasTower(index,side)||index==6)return d;
   d.style=a<.5f?BACKLIT:PAINTED;
   d.w=d.h=.83f+.13f*b;
   u=2.61f;y=s.top+.71f+.23f*a;z=.5f*s.length-.41f;
   turn=.61f+.23f*b;
 }
 d.c=place(s,side,u,y,z);
 d.out=v(-side*cosf(turn),0,-sinf(turn));
 d.right=cross(d.out,v(0,1,0));
 return d;
}

struct Run{float x,y,unit;int picture;script::Word word;};
constexpr int cells=4;
SHARED float cellTall(const Board& b){return b.h/cells;}
ONCE int runs(const Board& b){
 if(b.style==BARE||b.style==MENU)return 0;
 if(b.upright())return b.style==STACK?cells:5;
 return b.w>1.4f*b.h?2:1;
}
ONCE Run run(const Board& b,int k){
 if(b.style==STACK){
   float tall=cellTall(b),y=.5f*b.h-(k+1)*tall;
   if(k==0){
     float unit=fminf(b.w,tall)*.097f;
     return {-3.5f*unit,y+.5f*tall-3.5f*unit,unit,int(b.trade),0};
   }
   script::Word name=k==1?b.name:keeper(b.key+U(k)*177u,3);
   float unit=fminf(.83f*b.w/script::measure(name),.071f*tall*1.27f);
   return {-.5f*unit*script::measure(name),y+.5f*tall-4*unit,unit,-1,name};
 }
 if(b.upright()){
   float pic=.093f*b.w,head=.86f*b.w;
   if(k==0)return {-3.5f*pic,.5f*b.h-.09f*b.w-7.3f*pic,pic,int(b.trade),0};
   int letters=0;
   script::Word name=b.name;
   ROLLED
   for(script::Word w=name;w;w>>=5)letters++;
   if(k>letters||k>4)return {0,0,1,-1,0};
   script::Word one=script::Word(script::letterAt(name,k-1));
   int shown=letters<4?letters:4;
   float tall=(b.h-head-.17f*b.w)/shown,unit=fminf(.103f*tall,.11f*b.w);
   return {-.5f*unit*script::measure(one),.5f*b.h-head-k*tall+.11f*tall,unit,-1,one};
 }
 float pic=b.h*.103f;
 if(runs(b)==1)return {-3.5f*pic,-3.5f*pic,pic,int(b.trade),0};
 float from=-.5f*b.w+.13f*b.h;
 if(k==0)return {from,-3.5f*pic,pic,int(b.trade),0};
 script::Word name=b.name;
 float room=b.w-1.17f*b.h-.09f*b.h,unit=fminf(room/script::measure(name),.091f*b.h);
 return {from+.93f*b.h+.5f*(room-unit*script::measure(name)),-4*unit,unit,-1,name};
}
ONCE float lettering(const Board& b,float x,float y,script::Nib nib,int first=0,int last=9){
 float gap=script::apart;
 int count=runs(b);
 ROLLED
 for(int k=first;k<count&&k<=last;k++){
   Run r=run(b,k);
   float a=(x-r.x)/r.unit,c=(y-r.y)/r.unit;
   if(r.picture>=0)gap=fminf(gap,r.unit*script::illustrated(r.picture,a,c,{.27f,.27f}));
   else if(r.word)gap=fminf(gap,r.unit*script::written(r.word,a,c,nib));
 }
 return gap;
}
ONCE float flicker(int id,float seconds){
 int index=stallOf(id),side=sideOf(id);
 if(!((side>0&&index==7)||(side<0&&index==8)))return 1;
 float beat=sinf(31.7f*seconds+index)+sinf(47.3f*seconds)+sinf(11.9f*seconds+2*index);
 return .19f+.81f*ease(-1.1f,-.7f,beat);
}

SHARED int necks(const Board& b){return b.style==PAINTED?(b.w>2?3:1):0;}
ONCE V neck(const Board& b,int k){
 int n=necks(b);
 return b.at((k-.5f*(n-1))*b.w/n,.5f*b.h+.21f,.41f);
}

enum Form{GLOBE,BARREL,SHADE};
struct Lantern{
 V top,axis,across;
 float r,h,tassel;
 Form form;
 Hue hue;
 U key;
 bool hung;
 FN V down(float d)const{return top+axis*d;}
};
SHARED float profile(Form form,float q){
 float s=2*q-1;
 if(form==GLOBE)return .43f+.57f*sqrtf(fmaxf(0,1-s*s));
 if(form==BARREL)return .71f+.29f*(1-s*s*s*s);
 return .57f+.43f*q;
}
TABLE float shape[5][3]={{.25f,.41f,.15f},{.29f,.43f,.15f},{.41f,.53f,0},{.35f,.57f,0},{.33f,.53f,.41f}};
ONCE Lantern lantern(int id,float seconds){
 int index=stallOf(id),side=sideOf(id),k=id>>5,j=k-2;
 bool tower=j>=0;
 Stand s=shopAt(index,side);
 U key=keyOf(index,side,17+k);
 Lantern a{};
 a.key=key;a.hung=!tower||hasTower(index,side);
 a.form=tower?j==1?BARREL:GLOBE:Form((key>>3)%3);
 a.hue=tower?j==1?CREAM:j&&s.finish>.5f?AMBER:VERMILION:s.finish<.27f?TEAL:s.finish<.46f?VERMILION:k&&s.finish>.7f?CREAM:AMBER;
 const float* size=shape[tower?k:int(a.form==GLOBE)];
 a.r=size[0];a.h=size[1];a.tassel=size[2];
 float phase=2*PI*roll(keyOf(index,side,19)+(tower?2:k)),gust=.5f+.41f*sinf(.72f*seconds-.11f*s.p.z+side);
 V chain=unit(v((.015f+.031f*gust)*sinf(1.77f*seconds+phase),-1,(.012f+.025f*gust)*sinf(1.49f*seconds+1.7f*phase)));
 V hook=place(s,side,tower?4.01f:2.78f,s.top+(tower?1.6f:-.63f),tower?.42f*s.length:(k?1:-1)*(.5f*s.length-.2f));
 a.axis=tower?unit(chain+v(1,0,.71f)*(.013f*k*sinf(2.9f*seconds-.7f*j+phase))):chain;
 a.top=hook+chain*(tower?.13f+.81f*j:.11f);
 a.across=unit(cross(a.axis,v(0,0,1)));
 return a;
}
}
