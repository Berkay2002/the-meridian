#pragma once
#include "cavern_floor.h"
#include "cavern_roof.h"

namespace cavern {
struct Course{float depth,wide;};
struct Hanging : Mason{
 using Mason::Mason;
 struct Side{Frame f;float upper,lower,high;V a,b,c,e;};
 static Plan sized(Plan p,float wide){p.hx*=wide;p.hz*=wide;return p;}
 static Side between(const Plan& p,float y0,const Plan& q,float y1,int k){
   Side s;
   s.a=corner(p,k)+Y*y0;s.b=corner(p,k+1)+Y*y0;s.c=corner(q,k+1)+Y*y1;s.e=corner(q,k)+Y*y1;
   V up=(s.a+s.b)*.5f,down=(s.c+s.e)*.5f,x=unit(s.b-s.a),y=up-down;
   s.high=len(y);s.upper=len(s.b-s.a);s.lower=len(s.c-s.e);
   y=y/fmaxf(s.high,.01f);
   V z=cross(x,y);
   if(dot(z,(up+down)*.5f-p.c-Y*(.5f*(y0+y1)))<0){x=-x;z=-z;}
   s.f={down,x,y,z};
   return s;
 }
 void slit(const Side& s,float x,float from,float tall,float wide){
   const Frame& f=s.f;
   slabOn(f,v(x,from+.5f*tall,.06f),v(wide,tall,.5f),HOLLOW,0,.3f);
   for(int e:{-1,1})slabOn(f,v(x+e*(.5f*wide+.4f),from+.5f*tall,.4f),v(.8f,tall+1.4f,1.5f),STEEL,.2f,.7f);
   int bars=1+int(tall/7);
   for(int i=0;i<bars;i++)if(!chance(.15f))slabOn(f,v(x,from+tall*(i+.5f)/bars,.3f),v(wide,.7f,.9f),STEEL,.2f,.7f);
 }
 void plating(const Side& s,int style,float tone,float pitch,bool blind){
   if(blind)cut(style==HOLLOW?STEEL:style,tone-.05f,tone+.05f);else m.seed=keyed(style,tone);
   m.quad(s.a,s.b,s.c,s.e,blind?CAVERN_MASS:CAVERN_WALL);
   if(care<=0||s.high<3)return;
   const Frame& f=s.f;
   auto wideAt=[&](float y){return mix(s.lower,s.upper,sat(y/s.high));};
   for(float y=.5f*fmodf(s.high,pitch);y<s.high-1;y+=pitch/(.35f+.65f*care)){
     float w=wideAt(y);
     if(!chance(.08f))slabOn(f,v(0,y,.2f),v(w+.4f,some(.7f,1.3f),1.2f),STEEL,tone-.1f,tone+.2f);
   }
   float middle=wideAt(.5f*s.high);
   int bays=std::max(1,int(middle/7.5f*(.4f+.6f*care)));
   for(int k=1;k<bays;k++){
     float t=float(k)/bays-.5f,low=chance(.12f)?some(.2f,.6f)*s.high:0;
     strut(f.at(t*wideAt(low),low,.1f),f.at(t*s.upper,s.high,.1f),1.3f,.1f,.6f);
   }
   if(s.high>16&&middle>6&&chance(.45f*care)){float t=chance(.5f)?0:some(-.25f,.25f),tall=s.high*some(.4f,.7f);slit(s,t*middle,s.high*some(.12f,.25f),tall,fminf(3.4f,.22f*middle));}
   fittings(f,.8f*fminf(s.upper,s.lower),s.high);
 }
 void hull(const Plan& base,std::initializer_list<Course> profile,float length,float pitch,float blind=.3f){
   int style=d.choose(3);
   float tone=some(.15f,.85f);
   const Course* last=nullptr;
   for(const Course& c:profile){
     if(last){
       Plan p=sized(base,last->wide),q=sized(base,c.wide);
       float y0=-length*last->depth,y1=-length*c.depth;
       for(int k=0;k<base.sides;k++){
         plating(between(p,y0,q,y1,k),style,sat(tone+.13f*sinf(2.4f*k)),pitch,chance(blind));
         if(care>0&&y0-y1>3&&(base.sides<=8||k%2==0))strut(corner(p,k)+Y*y0,corner(q,k)+Y*y1,mix(1.1f,2.3f,sat(base.hx*c.wide/18)),.1f,.7f);
       }
     }
     last=&c;
   }
   deck(sized(base,last->wide),0,-length*last->depth+.1f,.4f,STEEL);
 }
 void ledge(const Plan& p,float y,float out,float lights=.3f){
   deck(p,out,y,1.2f,STONE,.3f,.8f);
   if(care<=0)return;
   deck(p,.45f*out,y-1.1f,1.4f,STEEL,.2f,.6f);
   for(int k=0;k<p.sides;k++){
     V a=corner(p,k,out-.3f)+Y*y,b=corner(p,k+1,out-.3f)+Y*y;
     strut(corner(p,k)+Y*(y-1.3f*out-2),corner(p,k,.8f*out)+Y*(y-1),.9f);
     strut(a,a+Y*1.6f,.32f);
     if(!chance(.22f))strut(a+Y*1.5f,b+Y*1.5f,.28f);
     else if(chance(.6f*care))trail(mix(a,b,.6f),some(6,34),.12f);
   }
   if(chance(lights))deckLamps(p,out-.4f,y-1.7f,some(4,7),.7f,chance(.7f)?FROST:BULB);
 }
 void needle(V top,float length,float r){
   int n=care>0?8:5;
   column(top,top-Y*(.34f*length),r,.62f*r,STEEL,n,.1f,.5f);
   column(top-Y*(.34f*length),top-Y*length,.5f*r,.1f*r,STEEL,care>0?6:4,.1f,.5f);
   if(care<=0)return;
   for(float t:{.1f,.34f,.52f})column(top-Y*(t*length),top-Y*(t*length+.7f*r),r*(1.5f-t),r*(1.5f-t),STEEL,n);
   for(int k=0;k<2;k++){float y=length*some(.56f,.86f),w=r*some(1,2.4f);strut(top-Y*y-X*w,top-Y*y+X*w,.28f);}
   if(length>24)glowAt(top-Y*(length+.4f),.9f,WARNING);
 }
 void thorn(V c,float r,float from,float length,int sides=4,float yaw=PI/4){
   Plan p{c,yaw,r,r,sides};
   int style=d.choose(3);float tone=some(.2f,.8f);
   constexpr Course profile[]={{0,1},{.45f,.86f},{.78f,.5f},{1,.04f}};
   for(int i=0;i<3;i++)for(int k=0;k<sides;k++)
     plating(between(sized(p,profile[i].wide),from-length*profile[i].depth,sized(p,profile[i+1].wide),from-length*profile[i+1].depth,k),style,tone,11,true);
   if(care>0)deck(sized(p,.9f),.8f,from-.42f*length,1,STEEL);
 }
 void skirt(const Plan& p,float high,float flare){
   constexpr Course bell[]={{0,1},{.22f,.62f},{.55f,.22f},{1,0}};
   int style=chance(.5f)?STEEL:STONE;float tone=some(.2f,.7f);
   auto at=[&](const Course& c){Plan q=p;q.hx+=flare*c.wide;q.hz+=flare*c.wide;return q;};
   for(int i=0;i<3;i++)for(int k=0;k<p.sides;k++)plating(between(at(bell[i]),-high*bell[i].depth,at(bell[i+1]),-high*bell[i+1].depth,k),style,tone,9,true);
   if(care<=0)return;
   for(int k=0;k<p.sides;k++){
     V top=corner(p,k,flare),foot=corner(p,k);
     cut(STEEL,.2f,.7f);
     V out=unit(top-foot),side=cross(Y,out)*.7f;
     V a=top+out*2.f,b=foot+out*1.2f-Y*(1.25f*high),c=foot+out*(.3f*flare+2)-Y*(.4f*high);
     for(int s:{-1,1}){V o=side*float(s);m.tri(a+o,foot+o,c+o,CAVERN_MASS);m.tri(foot+o,b+o,c+o,CAVERN_MASS);}
     m.quad(a-side,a+side,c+side,c-side,CAVERN_MASS);m.quad(c-side,c+side,b+side,b-side,CAVERN_MASS);
   }
 }
 void risers(const Plan& p,float wide0,float y0,float wide1,float y1,int lines){
   for(int i=0;i<lines&&care>0;i++){
     int k=d.choose(p.sides);
     float r=some(.6f,1.3f),t=some(.2f,.8f);
     V a=mix(corner(sized(p,wide0),k,r+.4f),corner(sized(p,wide0),k+1,r+.4f),t)+Y*y0,b=mix(corner(sized(p,wide1),k,r+.4f),corner(sized(p,wide1),k+1,r+.4f),t)+Y*y1;
     conduit(a,b,r,14,7);
   }
 }
 void rounded(V c,float r,float y,float wedge,int n){
   constexpr Course cap[]={{0,1},{.38f,.9f},{.72f,.66f},{1,.3f}};
   for(int i=0;i<3;i++)column(c+Y*(y-wedge*cap[i].depth),c+Y*(y-wedge*cap[i+1].depth),r*cap[i].wide,r*cap[i+1].wide,i==1?STONE:STEEL,n,.3f,.6f);
 }
 void spired(float length){
   Plan p{rgb(0),0,some(18,21),some(15,19),4};
   skirt(p,.1f*length,11);
   hull(p,{{.08f,1},{.31f,.93f}},length,17);
   hull(p,{{.3f,.74f},{.52f,.66f}},length,13.6f);
   hull(p,{{.51f,.5f},{.69f,.42f}},length,10.2f);
   hull(p,{{.68f,.3f},{.8f,.22f},{.86f,.1f}},length,10.2f);
   ledge(sized(p,.93f),-.31f*length,2.4f);ledge(sized(p,.66f),-.52f*length,1.8f);ledge(sized(p,.42f),-.69f*length,1.4f,.6f);
   for(int k=0;k<4;k++){
     thorn(corner(sized(p,.9f),k,-1.5f),3.1f,-.2f*length,length*some(.2f,.26f));
     thorn(corner(sized(p,.63f),k,-1),2.2f,-.43f*length,length*some(.16f,.21f));
     if(k%2)thorn(corner(sized(p,.4f),k,-.6f),1.4f,-.62f*length,.13f*length);
   }
   for(int k=0;k<2;k++){
     float side=k?1.f:-1.f,y=length*some(.12f,.2f);
     Plan wing{v(side*(p.hx+1),0,p.hz*some(-.3f,.3f)),0,4.6f,some(5,7.5f),4};
     hull(wing,{{y/length,.5f},{y/length+.03f,1},{y/length+some(.12f,.2f),.94f},{y/length+.26f,.2f}},length,11);
   }
   risers(p,1,-.08f*length,.93f,-.3f*length,3);risers(p,.74f,-.31f*length,.66f,-.5f*length,2);
   needle(-Y*(.85f*length),.17f*length,1.7f);
 }
 void organ(float length){
   Plan core{rgb(0),.3f,11,11,8};
   skirt({rgb(0),.3f,18,18,8},.08f*length,9);
   hull(core,{{.05f,1.6f},{.2f,1.1f},{.62f,.9f},{.74f,.5f}},length,14);
   needle(-Y*(.73f*length),.24f*length,2);
   constexpr float reach[5]={.94f,.58f,.8f,.46f,.7f};
   int n=care>0?14:9,turn=d.choose(5);
   for(int i=0;i<5;i++){
     float a=2*PI*(i+some(-.1f,.1f))/5,r=some(6,8.4f)*(1.1f-.2f*reach[(i+turn)%5]),end=length*reach[(i+turn)%5]*some(.94f,1.02f);
     V c=v(cosf(a),0,sinf(a))*(8.5f+.7f*r);
     float shoulder=end*some(.52f,.66f),neck=end-1.5f*r;
     int skin=chance(.6f)?STEEL:STONE;float tone=some(.2f,.6f);
     column(c,c-Y*shoulder,1.06f*r,r,skin,n,tone,tone+.1f);
     column(c-Y*shoulder,c-Y*(shoulder+.45f*r),r,.82f*r,STEEL,n,.3f,.7f);
     column(c-Y*(shoulder+.45f*r),c-Y*neck,.82f*r,.78f*r,skin,n,tone,tone+.1f);
     rounded(c,.78f*r,-neck,1.5f*r,n);
     needle(c-Y*(end-.6f),length*some(.07f,.15f),.9f);
     if(care<=0)continue;
     for(float y=some(8,14);y<neck;y+=some(11,19)){float w=(y<shoulder?1.05f:.84f)*r;column(c-Y*y,c-Y*(y+.9f),1.05f*w,1.05f*w,STEEL,n,.2f,.6f);}
     Plan tube{c,a,r,r,6};
     for(int k=0;k<6;k++){float width;Frame f=side(tube,k,-shoulder,width);if(chance(.6f*care))fittings(f.moved(0,0,-.06f*r),.6f*width,.9f*shoulder);}
     for(int k=0;k<3;k++){float t=a+some(-1.3f,1.3f),w=.8f;V o=v(cosf(t),0,sinf(t))*(1.04f*r+w);conduit(c+o,c+o-Y*(shoulder*some(.5f,1)),w,13,6);}
   }
   for(float t:{.16f,.34f}){Plan band{rgb(0),.3f,17.6f-9*t,17.6f-9*t,10};ledge(band,-t*length,2.2f,.5f);}
 }
 void keel(float length){
   skirt({rgb(0),0,32,8.5f,4},.07f*length,8);
   constexpr float reach[7]={.4f,.6f,.84f,1,.76f,.55f,.34f};
   constexpr int fins=7;
   float w=64.f/fins;
   bool turned=chance(.5f);
   for(int i=0;i<fins;i++){
     float end=length*reach[turned?fins-1-i:i]*some(.95f,1.03f),knee=.58f*end;
     Plan p{v(-32+w*(i+.5f),0,some(-1,1)),0,.5f*w-.25f,some(7.4f,9.4f),4};
     float a=knee/length,b=.86f*end/length,c=end/length;
     hull(p,{{0,1},{a,.92f}},length,15);
     hull(sized(p,.8f),{{a,1},{b,.82f},{c,.12f}},length,11.5f);
     ledge(sized(p,.92f),-knee,1,.25f);
     if(i%2)needle(p.c-Y*(end-.5f),length*some(.06f,.13f),.9f);
     for(int s:{-1,1})if(care>0)thorn(p.c+v(.5f*w,0,s*8.6f),1.3f,-.04f*length,some(.5f,.8f)*knee);
   }
   for(int k=0;k<3;k++){float y=length*(.09f+.1f*k);slabOn(level(rgb(0)),v(0,-y,0),v(66-9.f*k,1.3f,20.5f),k%2?STEEL:STONE);}
   if(care>0)for(int s:{-1,1})for(int k=0;k<3;k++){float x=some(-24,24);conduit(v(x,-length*some(.24f,.4f),s*10.6f),v(x,-2,s*10.6f),some(.7f,1.2f),13,7);}
 }
 void chalice(float length){
   Plan p{rgb(0),0,15,15,care>0?12:8};
   hull(p,{{0,1.95f},{.035f,1.86f},{.1f,1.5f},{.18f,1.1f},{.27f,.8f},{.36f,.62f}},length,8.5f,.45f);
   hull(p,{{.35f,.84f},{.37f,1.02f},{.44f,1.02f},{.47f,.8f}},length,7,.2f);
   hull(p,{{.46f,.56f},{.6f,.47f},{.73f,.42f}},length,12);
   hull(p,{{.72f,.5f},{.735f,.62f},{.765f,.62f},{.79f,.4f}},length,5);
   hull(p,{{.78f,.3f},{.86f,.22f},{.91f,.08f}},length,8);
   ledge(sized(p,1.5f),-.1f*length,1.8f,.2f);ledge(sized(p,1.02f),-.405f*length,3.4f,.8f);ledge(sized(p,.62f),-.75f*length,1.6f,.6f);
   if(care>0)for(int k=0;k<p.sides;k+=2){
     V a=corner(p,k,1.1f)-Y*(.17f*length),b=corner(sized(p,1.02f),k,.6f)-Y*(.37f*length);
     strut(a,b,1.7f);
     thorn(corner(sized(p,1.02f),k,1),1.4f,-.4f*length,length*some(.09f,.15f));
     V u=corner(sized(p,1.8f),k,.8f)-Y*(.03f*length),w=corner(sized(p,1.12f),k,1.4f)-Y*(.18f*length);
     strut(u,w,2.2f);
   }
   risers(p,.56f,-.47f*length,.42f,-.72f*length,3);
   needle(-Y*(.9f*length),.13f*length,1.3f);
 }
 void twins(float length){
   skirt({rgb(0),0,26,12,4},.09f*length,10);
   for(int s:{-1,1}){
     float end=length*(s<0?1.f:.6f);
     Plan p{v(s*15.5f,0,s*some(0,2.5f)),0,10,12.5f,8};
     if(s<0){
       hull(p,{{0,1.04f},{.34f,.96f}},end,14);hull(p,{{.335f,.86f},{.64f,.76f}},end,12);hull(p,{{.635f,.5f},{.8f,.42f},{.87f,.12f}},end,10);
       ledge(sized(p,.96f),-.34f*end,1.8f);ledge(sized(p,.76f),-.64f*end,1.5f,.6f);
       for(int k=0;k<8;k+=2)thorn(corner(sized(p,.9f),k,-.4f),1.7f,-.24f*end,end*some(.15f,.23f));
       needle(p.c-Y*(.86f*end),.15f*end,1.4f);
     }else{
       hull(p,{{0,1.04f},{.5f,.95f}},end,14);hull(p,{{.495f,.85f},{1,.76f}},end,12);
       ledge(sized(p,.95f),-.5f*end,2);
       torn(sized(p,.76f),-end,21);
     }
     risers(p,1,-.02f*length,.96f,-.3f*end,2);
   }
   for(int k=0;k<4;k++){
     float y=length*(.11f+.115f*k)+some(-4,4);
     if(k==2){truss(v(-8,-y,0),v(3,-y-6,1),5,5,3,.5f);continue;}
     Frame f=level(v(0,-y,some(-3,3)));
     m.seed=keyed(d.choose(SKINS),d());block(f,rgb(0),v(17,some(4,6),some(4,6)),CAVERN_WALL);
     slabOn(f,v(0,-3.6f,0),v(17,1,7.2f),STEEL);
     if(care>0)for(int s:{-1,1})strut(f.at(s*7.5f,-9,0),f.at(s*2.f,-3.6f,0),.9f);
   }
 }
 void lattice(float length){
   Plan p{rgb(0),0,14,14,8};
   skirt(p,.07f*length,9);
   hull(p,{{.05f,1},{.22f,.94f},{.27f,.7f}},length,12);
   ledge(sized(p,.94f),-.22f*length,2.6f,.6f);
   float from=.24f*length,left=.68f*length;
   int tiers=std::max(3,int(left/19));
   auto at=[&](int k,float y){float w=11.5f-8.2f*y/left;return v((k%4==0||k%4==3?-w:w),-from-y,(k%4<2?-w:w));};
   for(int i=0;i<tiers;i++){
     float a=left*i/tiers,b=left*(i+1)/tiers;
     for(int k=0;k<4;k++){
       strut(at(k,a),at(k,b),1.9f);strut(at(k,b),at(k+1,b),1.2f);
       if(!chance(.1f))strut(at(i%2?k:k+1,a),at(i%2?k+1:k,b),.9f);
       if(!chance(.4f))strut(at(i%2?k+1:k,a),at(i%2?k:k+1,b),.6f);
     }
     float r=(9.6f-6.6f*a/left)*some(.8f,1),h=.5f*(b-a);
     V c=-Y*(from+.5f*(a+b));
     if(i%3==0){column(c+Y*(.62f*h),c-Y*(.5f*h),r,r,STONE,14);rounded(c,r,-.5f*h,.5f*r,14);column(c+Y*(.62f*h),c+Y*(.62f*h+.3f*r),r,.6f*r,STEEL,14);}
     else if(i%3==1&&care>0){Plan q{c,0,.95f*r,.95f*r,4};stage(q,-.55f*h,.5f*h,some(0,1));deck(q,1.2f,.5f*h+.6f,.9f,STEEL);deck(q,1.2f,-.55f*h,.9f,STONE);}
     if(chance(.4f*care))trail(at(d.choose(4),b),some(8,40),.12f);
   }
   conduit(v(1.6f,-from-left,-1),-Y*(.2f*length),1.5f,14,8);
   needle(-Y*(from+left-1),.09f*length,1.3f);
 }
 void nest(float length){
   column(rgb(0),-Y*(.94f*length),3.6f,2,STEEL,10,0,.4f);
   skirt({rgb(0),0,7,7,8},.09f*length,8);
   constexpr int rings=6;
   constexpr float spread[rings]={7.5f,11.5f,13.5f,11,8,5.4f};
   for(int i=0;i<rings;i++){
     float y=length*(.15f+.125f*i),out=spread[i]*some(.9f,1.08f);
     int huts=std::max(3,int(out/(care>0?2.f:3.4f)));
     Plan floor{rgb(0),some(0,1),out+2.4f,out+2.4f,10};
     deck(floor,0,-y-3.3f,.9f,i%2?STEEL:STONE,.2f,.7f);
     for(int k=0;k<huts;k++){
       if(chance(.16f))continue;
       float a=2*PI*(k+some(-.16f,.16f))/huts,tall=some(4,7.6f);
       Frame f=level(v(cosf(a)*(out-1.6f),-y-3.3f+.5f*tall,sinf(a)*(out-1.6f)),PI/2-a+some(-.1f,.1f));
       V size=v(some(3.6f,6),tall,some(3.6f,5.6f));
       m.seed=keyed(d.choose(3),d());block(f,rgb(0),size,CAVERN_WALL);
       if(care<=0)continue;
       Frame lid=f.moved(0,.5f*tall+.2f,.3f).tilted(X,some(.05f,.22f));
       slabOn(lid,rgb(0),v(size.x+.9f,.3f,size.z+1.3f),STEEL);
       if(chance(.25f)){V low=size*v(.8f,.6f,.8f);m.seed=keyed(d.choose(3),d());block(f,v(0,-.5f*(tall+low.y)-.9f,0),low,CAVERN_WALL);}
       if(chance(.18f))glowAt(f.at(.3f*size.x,-.1f*tall,.5f*size.z+.2f),.6f,BULB);
     }
     if(care<=0)continue;
     for(int k=0;k<10;k++){
       V a=corner(floor,k)-Y*(y+3.3f),b=corner(floor,k+1)-Y*(y+3.3f);
       if(k%2==0)strut(a-Y*.8f,-Y*(y+11),.7f);
       strut(a,a+Y*1.4f,.26f);if(!chance(.3f))strut(a+Y*1.4f,b+Y*1.4f,.24f);
       if(chance(.12f*care))trail(a,some(5,28),.1f);
     }
     if(i+1<rings){float a=some(0,2*PI);V o=v(cosf(a),0,sinf(a))*3.4f;strut(o-Y*(y+3.5f),o-Y*(y+.125f*length-3.3f),.3f);strut(o*1.5f-Y*(y+3.5f),o*1.5f-Y*(y+.125f*length-3.3f),.3f);}
   }
   rounded(rgb(0),4.6f,-.9f*length,6,10);
   needle(-Y*(.92f*length),.15f*length,1.4f);
 }
 void snapped(float length){
   Plan p{rgb(0),0,some(17,20),some(15,18),8};
   skirt(p,.1f*length,11);
   hull(p,{{.08f,1},{.44f,.9f}},length,16);
   hull(p,{{.435f,.76f},{.8f,.7f}},length,13,.2f);
   ledge(sized(p,.9f),-.44f*length,2.6f);
   for(int k=0;k<8;k+=2)thorn(corner(sized(p,.9f),k,-1),2.4f,-.34f*length,length*some(.12f,.2f));
   risers(p,1,-.08f*length,.9f,-.43f*length,3);
   Plan q=sized(p,.7f);
   deck(q,-1.4f,-.79f*length,.6f,HOLLOW,0,.2f);
   torn(q,-.8f*length,34);
   for(int k=0;k<3;k++){
     V top=p.c+v(some(-8,8),-.82f*length,some(-8,8)),low=top-Y*some(24,46);
     rope(top,low,0,.22f,2);
     m.seed=keyed(STONE,d());
     block(level(low,some(0,3)).tilted(X,some(-.7f,.7f)).tilted(Z,some(-.6f,.6f)),rgb(0),v(some(6,13),some(2,4),some(5,11)),CAVERN_MASS);
   }
 }
 void thorns(float length){
   skirt({rgb(0),0,17,17,8},.06f*length,8);
   constexpr int count=7;
   constexpr float reach[count]={1,.72f,.44f,.62f,.38f,.8f,.5f};
   for(int i=0;i<count;i++){
     float a=2*PI*i/6,out=i?some(10,13):0,r=i?some(4.6f,6.4f):9,end=length*reach[i]*some(.94f,1.02f);
     Plan p{v(cosf(a)*out,0,sinf(a)*out),a,r,r,i?6:8};
     hull(p,{{0,1.2f},{.1f,1},{.32f,.84f}},end,13);
     hull(p,{{.315f,.74f},{.55f,.54f},{.74f,.32f},{.88f,.15f},{1,.02f}},end,10);
     ledge(sized(p,.84f),-.32f*end,1.1f,.3f);
     if(care>0&&i)strut(p.c-Y*(.2f*end),-Y*(.2f*end+4),1.6f);
   }
 }
 void telescope(float length){
   Plan p{rgb(0),0,16,16,care>0?14:9};
   skirt(p,.08f*length,8);
   hull(p,{{.06f,1},{.3f,.97f},{.33f,.76f}},length,15,.5f);
   hull(p,{{.32f,.72f},{.57f,.69f},{.595f,.52f}},length,13,.5f);
   hull(p,{{.59f,.48f},{.77f,.45f},{.79f,.3f}},length,11,.5f);
   hull(p,{{.785f,.24f},{.88f,.2f},{.91f,.07f}},length,9,.6f);
   for(Course c:{Course{.15f,1},Course{.3f,.97f},Course{.57f,.69f},Course{.77f,.45f}})ledge(sized(p,c.wide),-c.depth*length,c.depth<.2f?1.4f:2.3f,.4f);
   if(care>0)for(int k=0;k<p.sides;k++){
     V a=corner(sized(p,.72f),k,1.4f),b=corner(sized(p,.48f),k,1);
     if(!chance(.2f))conduit(a-Y*(.34f*length),a*.97f-Y*(.56f*length),.8f,16,6);
     if(k%2&&!chance(.2f))conduit(b-Y*(.6f*length),b*.95f-Y*(.76f*length),.6f,16,6);
   }
   needle(-Y*(.9f*length),.13f*length,1.4f);
 }
};
constexpr int hangingKinds=10;
inline Mesh hanging(int kind,float length,float detail){
 Mesh m;
 Hanging h(m,81331u+101u*kind+U(length),detail);
 if(detail>.7f)h.bold=1.7f;
 switch(kind){
 case 0:h.spired(length);break;
 case 1:h.organ(length);break;
 case 2:h.keel(length);break;
 case 3:h.chalice(length);break;
 case 4:h.twins(length);break;
 case 5:h.lattice(length);break;
 case 6:h.nest(length);break;
 case 7:h.snapped(length);break;
 case 8:h.thorns(length);break;
 default:h.telescope(length);
 }
 return m;
}

struct Roost{float x,z,reach,length;int count;};
constexpr Roost roosts[]={
 {-430,520,110,230,6},{170,640,95,210,8},
 {-60,820,120,240,10},{700,720,90,230,4},{-660,520,120,260,6},{-330,1130,150,280,10},{330,1080,150,270,6},
 {860,330,110,250,5},{-760,120,120,230,7},{-250,-190,95,230,8},{215,-210,90,240,8},{0,-430,120,250,9},
 {-560,-300,130,230,7},{520,-250,130,240,7},{980,900,170,280,5},{-950,950,170,280,8},{60,1520,240,300,13},
 {-760,1450,220,300,9},{820,1400,220,300,9},{-1150,500,190,290,7},{1150,560,190,290,5}};
struct Fang{float x,z,yaw;int kind,size;float tall;};
constexpr Fang fangs[]={
 {-242,214,.1f,0,2,.74f},{-176,222,.5f,3,0,1.08f},{-326,252,.4f,4,1,1.1f},{-438,226,.7f,1,1,.78f},{-26,264,.2f,6,1,.66f},
 {104,-138,.6f,1,2,.9f},{-20,-262,.4f,2,2,.8f},{58,-212,.3f,9,1,1.1f},{-520,230,.2f,0,2,1.05f},{420,300,.8f,1,2,1.05f}};
constexpr Fang combs[]={
 {292,172,.3f,3,0,1.f},{352,238,.9f,9,0,1.04f},{236,268,.2f,0,0,1.02f},{402,176,.5f,1,0,.94f},{322,336,.4f,4,0,1.05f},{470,262,.7f,0,1,.62f},
 {-392,306,.5f,9,0,1.05f},{-474,318,.2f,1,0,1.f},{-300,330,.8f,0,0,1.04f},{-560,330,.3f,3,0,1.05f}};

struct Collars : Mason{
 Collars(Mesh& mesh):Mason{mesh,24107,1}{}
 void collar(V c,float r,int ring){
   constexpr int n=2*hoopFloods;
   auto at=[&](int i,float out,float y){float a=2*PI*i/n;return c+v(cosf(a)*out,y,sinf(a)*out);};
   int lost=0;
   for(int i=0;i<n;i++){
     if(i%2==0){
       strut(at(i,r-.5f,-.8f),at(i,.46f*r,-.5f*r),1.3f,.1f,.7f);strut(at(i,r-1,-.6f),at(i,.4f*r,-.6f),1.1f,.1f,.7f);
       if(floodLevel(ring,i/2))glowAt(at(i,r+.4f,1.3f),1,floodWarm(ring,i/2)?BULB:FROST);
     }
     if(lost){lost--;continue;}
     if(chance(.1f)){lost=d.choose(2);trail(at(i,r-2,-1),some(8,30),.16f);continue;}
     cut(chance(.6f)?STEEL:STONE,.2f,.8f);
     V p=at(i,r-4.6f,0),q=at(i+1,r-4.6f,0),u=at(i,r,0),w=at(i+1,r,0),drop=Y*1.7f;
     m.quad(p,q,w,u,CAVERN_MASS);m.quad(p-drop,u-drop,w-drop,q-drop,CAVERN_MASS);m.quad(u,w,w-drop,u-drop,CAVERN_MASS);m.quad(p,p-drop,q-drop,q,CAVERN_MASS);
     m.quad(p,u,u-drop,p-drop,CAVERN_MASS);m.quad(q,q-drop,w-drop,w,CAVERN_MASS);
     strut(at(i,r-.3f,1.5f),at(i+1,r-.3f,1.5f),.3f);strut(at(i,r-.3f,0),at(i,r-.3f,1.5f),.3f);
     if(chance(.2f))slabOn(level(at(i,r-2.4f,1.4f),-2*PI*i/n),rgb(0),v(some(2,4),some(2,3.6f),some(2,5)),chance(.5f)?STEEL:STONE);
   }
 }
 void innerRing(V c,float r){
   constexpr int n=2*hoopFloods;
   auto at=[&](int i){float a=2*PI*i/n;return c+v(cosf(a)*.42f*r,-.55f*r,sinf(a)*.42f*r);};
   for(int i=0;i<n;i++)if(!chance(.08f))strut(at(i),at(i+1),1.2f,.1f,.7f);
 }
 void build(){
   for(int i=0;i<beacons;i++){
     const Beacon& b=beacon[i];
     for(int k=0;k<hoops;k++)if(b.hoop[k].r>0)collar(v(b.x,b.hoop[k].y,b.z),b.hoop[k].r,belts+hoops*i+k);
   }
   for(const Beacon& b:beacon)for(const Hoop& h:b.hoop)if(h.r>0)innerRing(v(b.x,h.y,b.z),h.r);
 }
};

struct Flock : Mason{
 std::vector<Mesh> fine,plain,rough;
 std::vector<V> tips;
 Vault& roof;
 static constexpr float lengths[3]={86,178,318};
 Flock(Mesh& mesh,Vault& vault):Mason{mesh,14033,1},roof(vault){
   for(int k=0;k<hangingKinds;k++)for(int s=0;s<3;s++){
     fine.push_back(hanging(k,lengths[s],s==2?.8f:1.f));
     plain.push_back(hanging(k,lengths[s],.2f));
     rough.push_back(hanging(k,lengths[s],0));
   }
 }
 void put(int kind,int size,float x,float z,float yaw,float tall,float wide,float away){
   float y=roof.hang(x,z)+9;
   place(m,(away<380?fine:away<800?plain:rough)[3*kind+size],v(x,y,z),yaw,v(wide,tall,wide),d());
   tips.push_back(v(x,y-lengths[size]*tall,z));
 }
 void build(){
   for(const Fang& f:fangs)put(f.kind,f.size,f.x,f.z,f.yaw,f.tall,1,0);
   std::vector<V> stood;
   for(const Fang& f:fangs)stood.push_back(v(f.x,34,f.z));
   for(const Roost& r:roosts){
     int kindA=d.choose(hangingKinds),kindB=d.choose(hangingKinds);
     for(int i=0,tries=0;i<r.count&&tries<90;tries++){
       float a=some(0,2*PI),out=r.reach*sqrtf(d()),x=r.x+cosf(a)*out,z=r.z+sinf(a)*out;
       int size=out<.4f*r.reach?(chance(.75f)?2:1):chance(.3f)?2:chance(.6f)?1:0;
       float girth=size==2?31.f:size==1?27.f:21.f;
       if(pierGap(x,z)<girth+46||wellGap(x,z)<girth+44||routeGap(x,z)<girth+8||viewGap(x,z)<girth)continue;
       bool clash=false;
       for(V q:stood)clash|=hypotf(q.x-x,q.z-z)<(q.y+girth)*.92f;
       if(clash)continue;
       stood.push_back(v(x,girth,z));
       int kind=chance(.4f)?kindA:chance(.4f)?kindB:d.choose(hangingKinds);
       put(kind,size,x,z,some(0,2*PI),some(.8f,1.2f)*r.length/250,some(.86f,1.16f),hypotf(x,z-160));
       i++;
     }
   }
   for(size_t i=0;i<tips.size();i++)for(size_t j=i+1;j<tips.size();j++){
     V a=tips[i],b=tips[j];
     float gap=hypotf(a.x-b.x,a.z-b.z);
     if(gap>150||!chance(.34f))continue;
     V p=a+Y*some(30,90),q=b+Y*some(30,90);
     V c=(p+q)*.5f;
     if(routeGap(c.x,c.z)<14||routeGap(p.x,p.z)<8)continue;
     rope(p,q,gap*some(.08f,.3f),some(.2f,.45f),9);
     if(chance(.25f))rope(p-Y*5,q-Y*7,gap*some(.08f,.3f),.2f,9);
   }
   for(size_t i=0;i<tips.size();i++)if(chance(.3f)){
     V a=tips[i]+Y*some(4,40),b=v(a.x+some(-60,60),0,a.z+some(-60,60));
     if(routeGap(b.x,b.z)<12||bank(b.x,b.z)<0)continue;
     b.y=floorAt(b.x,b.z)+some(6,40);
     rope(a,b,some(3,14),some(.25f,.5f),6);
   }
   for(const Fang& f:combs){
     bool clash=false;
     for(V q:stood)clash|=hypotf(q.x-f.x,q.z-f.z)<(q.y+21)*.92f;
     if(!clash)put(f.kind,f.size,f.x,f.z,f.yaw,f.tall,1,200);
   }
   Collars{m}.build();
 }
};

}
