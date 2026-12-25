#pragma once
#include "depths_paving.h"
#include "depths_stance.h"

namespace depths {
struct Salvage : Ruin{
 Salvage(Mesh& mesh,U key):Ruin{mesh,key}{}

 struct Mound{
   V c;float reach,height;U key;
   float at(float x,float z)const{
     float u=(x-c.x)/reach,w=(z-c.z)/(1.28f*reach),r=sqrtf(u*u+w*w);
     float lumps=field(x*1.7f,z*1.7f,key)-.5f,fine=field(x*5.1f,z*5.1f,key+1)-.5f;
     return kept(x,z,height*powf(sat(1-r*(.86f+.3f*lumps)),1.25f)*(1+.7f*lumps)+.09f*fine*sat(3*(1-r))-.16f*sat(3.4f*(r-.7f)));
   }
 };
 void body(const Mound& h,U mat){
   constexpr int turns=22,rings=8;
   m.seed=0;
   float yaw=some(0,1);
   auto p=[&](int i,int j){
     float a=yaw+2*PI*(i%turns)/turns,r=h.reach*1.06f*j/rings;
     V q=h.c+v(r*sinf(a),0,1.28f*r*cosf(a));
     return v(q.x,h.c.y+h.at(q.x,q.z),q.z);
   };
   skin(turns,rings,mat,p,[](int,int){return true;});
 }
 Frame resting(const Mound& h,float x,float z,float lift,float loose){
   constexpr float e=.14f;
   float gx=(h.at(x+e,z)-h.at(x-e,z))/(2*e),gz=(h.at(x,z+e)-h.at(x,z-e))/(2*e);
   Frame f=level(v(x,h.c.y+fmaxf(h.at(x,z),waterline-.03f)+lift,z)).tilted(v(-gz,0,gx+1e-6f),fminf(.95f,atanf(hypotf(gx,gz))));
   return f.tilted(Y,some(0,2*PI)).tilted(v(some(-1,1),0,some(-1,1.01f)),some(0,loose));
 }
 void broken(const Frame& f,float w,float l,float thick,U mat){
   tint(0,.34f);
   fragment(f,w,l,thick,mat,.16f*fminf(w,l));
   int bars=2+d.choose(4);
   for(int k=0;k<bars;k++){
     float s=d()<.5f?-1.f:1.f;
     rod(f.at(s*.3f*w,-.5f*thick,some(-.32f,.32f)*l),f.turn(v(s,some(-.2f,.4f),some(-.3f,.3f))),.25f*w+some(.15f,.9f),some(.008f,.014f),some(.05f,.6f));
   }
 }
 void foothold(const folk::Post& who){
   tint(0,.3f);
   stone(level(v(who.x,ground+who.above,who.z),some(0,1)),chipped(oblong(.62f,.5f),.15f,.05f),.2f,DEEP_STONE,.02f);
 }
 void scrap(const Mound& h,float x,float z){
   float pick=d(),room=trodden(x,z);
   if(pick>.52f&&room<.6f)pick*=.52f;
   if(pick<.34f){brick(resting(h,x,z,some(0,.03f),.7f),d()<.45f);return;}
   if(pick<.52f){tint();float s=fminf(.12f+.34f*powf(d(),2),.1f+room);fragment(resting(h,x,z,.1f*s,.8f),s*some(.7f,1.3f),s*some(.6f,1),s*some(.35f,.75f),d()<.6f?DEEP_STONE:DEEP_RUBBLE,.12f*s);return;}
   Frame f=resting(h,x,z,.03f,.4f);
   if(pick<.68f){float n=fminf(some(.16f,.85f),room);spar(f.at(-n,some(-.06f,.05f),0),f.at(n,some(-.04f,.3f),0),some(.05f,.16f),some(.022f,.07f));return;}
   if(pick<.76f){pantile(f);return;}
   if(pick<.82f){tint();rod(f.o,f.turn(v(1,some(.1f,1.2f),0)),some(.4f,1.4f),some(.008f,.016f),some(0,.5f));return;}
   if(pick<.88f){can(f.tilted(X,some(.6f,1.7f)),some(.035f,.06f),some(.1f,.16f));return;}
   if(pick<.92f){tint();sheet(f.moved(0,.05f,0).tilted(X,PI/2-.1f),some(.4f,1),some(.3f,.8f),DEEP_SHEET,.09f);return;}
   constexpr U clothDice=4;
   U after=d.s+clothDice;
   tint();lump(f,v(some(.1f,.3f),some(.03f,.1f),some(.1f,.26f)),DEEP_PLATE,.2f);
   if(pick<.95f)d.s=after;
 }
 void heap(V c,float reach,float height,int coarse,int fine,U core=DEEP_RUBBLE){
   Mound h{c,reach*1.1f,height,d.s};
   body(h,core);
   auto spot=[&](float spread){float a=some(0,2*PI),r=sqrtf(d())*reach*spread;return c+v(cosf(a)*r,0,1.28f*sinf(a)*r);};
   auto free=[](V p){return trodden(p.x,p.z)>.1f;};
   for(int i=0;i<coarse;i++){
     V p=spot(.82f);
     float w=some(.7f,1.7f);
     if(trodden(p.x,p.z)<.5f*w)continue;
     broken(resting(h,p.x,p.z,some(.02f,.2f),.55f),w,w*some(.55f,.95f),some(.16f,.3f),d()<.8f?DEEP_STONE:DEEP_BRICK);
   }
   for(int i=0;i<3;i++){V p=spot(.6f);if(!free(p))continue;m.seed=.3f;V q=p+v(some(-1.4f,1.4f),0,some(-1.6f,1.6f));if(!free(q)||!free(mix(p,q,.5f)))continue;bentJoist(v(p.x,c.y+h.at(p.x,p.z)+.1f,p.z),v(q.x,c.y+h.at(q.x,q.z)+some(.2f,.8f),q.z),v(0,some(-.3f,.2f),0),.16f,.09f,4);}
   for(int i=0;i<int(2.4f*reach);i++){
     V p=spot(.55f),way=v(some(-1,1),some(.15f,.8f),some(-1,1.01f));
     float n=some(1.1f,2.3f);
     V a=v(p.x,c.y+.6f*h.at(p.x,p.z),p.z),b=a+unit(way)*n;
     if(!free(a)||!free(mix(a,b,.5f))||!free(b))continue;
     spar(a,b,some(.12f,.2f),some(.08f,.15f),DEEP_TIMBER,.7f);
   }
   for(int i=0;i<fine;i++){V p=spot(1.12f);if(free(p))scrap(h,p.x,p.z);}
   for(int i=0;i<fine*2;i++){
     V p=spot(1.3f);
     if(!free(p))continue;
     float s=.03f+.09f*powf(d(),2),y=fmaxf(h.at(p.x,p.z),bed(p.x,p.z));
     if(y<waterline-.4f*s)continue;
     tint(0,.7f);
     U kinds[]={DEEP_RUBBLE,DEEP_BRICK,DEEP_STONE,DEEP_TIMBER};
     grit(v(p.x,c.y+y+.15f*s,p.z),s,kinds[d.choose(4)]);
   }
 }
 void distant(V c,float reach,float height,int coarse,int fine){
   Mound h{c,reach*1.1f,height,d.s};
   m.seed=0;
   skin(12,4,DEEP_RUBBLE,[&](int i,int j){float a=2*PI*(i%12)/12,r=h.reach*j/4;V q=c+v(r*sinf(a),0,1.28f*r*cosf(a));return v(q.x,c.y+h.at(q.x,q.z),q.z);},[](int,int){return true;});
   for(int i=0;i<coarse+fine;i++){
     float a=some(0,2*PI),r=sqrtf(d())*reach*(i<coarse?.8f:1.1f);
     V p=c+v(cosf(a)*r,0,1.28f*sinf(a)*r);
     Frame f=resting(h,p.x,p.z,.06f,.6f);
     tint(0,.8f);
     if(i<coarse){
       V size=v(some(.8f,2.1f),some(.14f,.3f),some(.6f,1.5f));
       lump(f,size,DEEP_STONE,.34f);
       if(i%2)rod(f.at(.4f*size.x,0,0),f.x,some(.4f,1.3f),.017f,.4f,3);
     }else if(i%5==0)lump(f,v(some(.8f,1.9f),some(.05f,.1f),some(.08f,.2f)),DEEP_TIMBER,.1f);
     else grit(f.o,some(.16f,.6f),i%3?DEEP_RUBBLE:DEEP_BRICK);
   }
 }

 void truss(const std::vector<V>& low,V up,float h,float w,U gone,bool riveted){
   int n=int(low.size())-1;
   auto top=[&](int i){return low[i]+up*h;};
   for(int i=0;i<n;i++){
     for(int k:{0,1}){
       Frame g=along(k?top(i):low[i],k?top(i+1):low[i+1],up);
       float run=len(low[i+1]-low[i])+.03f,s=k?1.f:-1.f;
       tint(.1f,.6f);
       block(g,v(0,s*.03f,0),v(run,.028f,w),DEEP_IRON);
       for(int e:{-1,1}){block(g,v(0,-s*.05f,e*.035f),v(run,.13f,.018f),DEEP_IRON);if(riveted)studs(g.at(-.5f*run,-s*.055f,e*.045f),g.at(.5f*run,-s*.055f,e*.045f),g.z*float(e),7,.017f);}
       if(riveted&&k)for(int e:{-1,1})studs(g.at(-.5f*run,.045f,e*.36f*w),g.at(.5f*run,.045f,e*.36f*w),g.y,8,.018f);
     }
     tint(.1f,.6f);
     bool lost=gone>>i&1;
     V a=low[i],b=top(i+1),c=top(i),e=low[i+1];
     Frame side=along(a,e,up);
     V z=side.z;
     if(!lost){
       Frame g=along(a+z*.03f,b+z*.03f,z);block(g,rgb(0),v(len(b-a)-.1f,.018f,.085f),DEEP_IRON);
       g=along(c-z*.03f,e-z*.03f,z);block(g,rgb(0),v(len(e-c)-.1f,.018f,.085f),DEEP_IRON);
     }else{
       V p=a+z*.03f,way=unit(b-a);
       for(int k=0;k<4;k++){V q=p+way*(.2f*h);block(along(p,q,z),rgb(0),v(.21f*h,.018f,.085f),DEEP_IRON);p=q;way=unit(way+z*some(.1f,.5f)-Y*.35f);}
     }
     for(int s:{-1,1})bar(low[i]+z*(s*.045f),top(i)+z*(s*.045f),.034f,DEEP_IRON);
     if(riveted)for(int k=1;k<6;k++){V p=mix(low[i],top(i),(k+.5f)/7),q=mix(low[i],top(i),(k+1.3f)/7);bar(p+z*(k%2?.05f:-.05f),q-z*(k%2?.05f:-.05f),.018f,DEEP_IRON);}
   }
   for(int i=0;i<=n;i++)for(int k:{0,1}){
     Frame g=along(low[std::max(0,i-1)],low[std::min(n,i+1)],up);
     V p=(k?top(i):low[i])+up*(k?-.13f:.13f);
     tint(.1f,.6f);
     for(int e:{-1,1}){
       Frame f{p+g.z*(e*.062f),g.x,g.y,g.z};
       block(f,rgb(0),v(.42f,.27f,.014f),DEEP_IRON);
       if(riveted)for(int r=0;r<4;r++)for(int q:{-1,1})stud(f.at((r-1.5f)*.105f,q*.09f,e*.008f),g.z*float(e),.017f);
     }
   }
 }
 void lattice(V a,V b,float h,float w){
   std::vector<V> low;
   Frame g=along(a,b);
   int n=std::max(3,int(len(b-a)/h+.5f));
   for(int i=0;i<=n;i++)low.push_back(mix(a,b,float(i)/n)-g.y*(.5f*h));
   truss(low,g.y,h,w,U(1)<<d.choose(12),false);
 }
 void bridge(){
   V a=v(-6.4f,ground+9.4f,-36.6f),b=v(4.9f,ground+.5f,-35.2f);
   V u=unit(b-a),side=unit(cross(u,Y)),up=unit(cross(side,u));
   if(up.y<0)up=-up;
   float n=len(b-a);
   constexpr int panels=12;
   auto spine=[&](float t,float s){
     float buckle=.32f*ease(.72f,1,t)*ease(1.02f,.82f,t),sway=.16f*sinf(PI*t)+.24f*ease(.75f,1.f,t)*s;
     return mix(a,b,t)-up*(.14f*sinf(PI*t))+up*(buckle*(s>0?1.f:.4f))+side*(1.75f*s+sway*.6f);
   };
   for(int s:{-1,1}){
     std::vector<V> low;
     for(int i=0;i<=panels;i++)low.push_back(spine(float(i)/panels,float(s))-up*.22f);
     truss(low,up,1.15f,.2f,s>0?0x410u:0x082u,true);
     for(int k=0;k<5;k++)rod(low[0]+up*some(0,1.1f)+side*some(-.1f,.1f),-u+any()*.7f,some(.4f,1.3f),some(.014f,.024f),.6f);
     V last=rgb(0);
     for(int i=0;i<=panels;i++){
       V foot=low[i]+up*1.18f,head=foot+up*.62f+side*(s*(.05f+.3f*ease(.45f,.8f,i/float(panels))*field(i*.7f,s*2.f,61)));
       if(i!=4||s>0)bar(foot,head,.045f,DEEP_IRON);
       if(i&&!(s<0&&(i==4||i==5)))for(float y:{0.f,.31f}){V p=last-up*y,q=head-up*y,c=(p+q)*.5f-Y*some(0,.09f);hose(p,c,.021f,.021f,DEEP_IRON,6);hose(c,q,.021f,.021f,DEEP_IRON,6);}
       last=head;
     }
   }
   auto deck=[&](float t,float across,float high){return (spine(t,1)*(.5f+across/3.5f)+spine(t,-1)*(.5f-across/3.5f))+up*high;};
   for(int i=0;i<=panels;i++){tint(.1f,.5f);float t=float(i)/panels;joist(deck(t,-1.75f,-.16f),deck(t,1.75f,-.16f),.24f,.13f,.022f);}
   for(float z:{-1.05f,0.f,1.05f})for(int i=0;i<panels;i++)if(d()>.12f)joist(deck(float(i)/panels,z,-.06f),deck((i+1.f)/panels,z+some(-.05f,.05f),-.06f),.13f,.07f,.016f);
   float x=.12f;
   while(x<n-.7f){
     float wide=some(.17f,.27f),t=(x+.5f*wide)/n,fate=d();
     x+=wide+some(.008f,.04f);
     if(fate<.2f)continue;
     float l=-1.62f,r=1.62f;
     if(fate<.38f)(fate<.3f?l:r)*=some(-.2f,.55f);
     V p=deck(t,l,.045f),q=deck(t+some(-.004f,.004f),r,.045f);
     if(fate>.92f){q=q-up*some(.2f,.9f);p=p+u*some(-.2f,.2f);}
     tint();
     Frame f=along(p,q,up);
     lump(f,v(len(q-p),.055f,wide),DEEP_TIMBER,.012f);
     if(fate<.38f)spar(p,q,wide*.9f,.05f);
     for(int s:{-1,1})for(int e:{-1,1})stud(f.at(s*(.5f*len(q-p)-.09f),.03f,e*.28f*wide),f.y,.012f);
   }
   for(float t:{.3f,.56f,.8f}){
     tint();
     V o=deck(t,some(-.6f,.6f),-.34f);
     Frame f{o,u,up,cross(u,up)};
     plating(f.tilted(X,some(-.5f,.5f)).tilted(Z,some(-.5f,.1f)),some(.9f,1.4f),some(.8f,1.2f),.3f);
   }
   trunk(deck(.03f,1,-.45f),deck(.42f,1,-.45f),.15f,DEEP_IRON,1.6f,12);
   trunk(deck(.43f,1.02f,-.5f),deck(.68f,1.15f,-.62f),.15f,DEEP_IRON,1.6f,12);
   for(int k=0;k<6;k++)rod(deck(.43f,1,-.45f),u+any()*.5f,some(.2f,.7f),.012f,.9f);
   for(int i=0;i<16;i++){
     float t=some(.04f,.44f);
     dangle(deck(t,some(-1.7f,1.7f),-.25f),some(.5f,2.4f),some(.1f,.5f),some(.008f,.026f));
   }
   for(int i=0;i<5;i++){V p=deck(some(.06f,.4f),some(-1.6f,1.6f),-.2f),q=deck(some(.5f,.62f),some(-1.6f,1.6f),-.2f);wire(p,q,some(.4f,1.1f),some(.012f,.024f),12);}
   for(int i=0;i<5;i++)dangle(deck(some(.6f,.8f),some(-1.7f,1.7f),-.2f),some(.3f,.8f),.1f,.014f);
   Frame wall=facing(v(-6.2f,ground+9.1f,-36.6f),X);
   tint(.2f,.6f);
   for(int s:{-1,1}){block(wall,v(s*1.8f,.1f,.25f),v(.7f,1.5f,.9f),DEEP_STONE);block(wall,v(s*1.8f,-.85f,.15f),v(.5f,.5f,.6f),DEEP_STONE);}
   for(int k=0;k<9;k++)rod(wall.at(some(-2,2),some(-.6f,.7f),.5f),X+any()*.6f,some(.3f,1.2f),.014f,.7f);
 }
 void plating(const Frame& f,float w,float l,float torn){
   float key=some(0,30),curl=some(-.2f,.2f);
   constexpr int n=8;
   auto p=[&](int i,int j){
     float a=float(i)/n-.5f,b=float(j)/n-.5f,edge=ease(.2f,.5f,b);
     return f.at(w*(a+edge*torn*.24f*(field(i*.9f+key,2,71)-.5f)),l*(curl*4*b*b*(b>0?1.f:.3f)+.05f*(field(3*a+key,3*b,72)-.5f)),l*(b-edge*torn*.5f*field(i*.83f+key,1,73)));
   };
   skin(n,n,DEEP_PLATE,p,[&](int i,int j){return j<n-2||field(i*.9f+key,j*1.1f,74)>.3f;},.012f);
   for(int s:{-1,1})studs(f.at(s*.44f*w,l*curl*.3f,-.46f*l),f.at(s*.44f*w,l*curl*.05f,.1f*l),f.y,5,.02f);
   studs(f.at(-.42f*w,l*curl*.3f+.004f,-.46f*l),f.at(.42f*w,l*curl*.3f+.004f,-.46f*l),f.y,7,.02f);
 }
 void floorSlab(){
   constexpr float wide=4.4f,deep=2.7f,under=-.25f;
   constexpr int n=40,k=25;
   Frame f=level(v(-4.15f,ground+1.7f,-40.2f),.3f).tilted(Z,1.02f);
   auto jagged=[](float t,U key,U around=0){
     int a=int(floorf(t)),b=a+1;
     if(around){a%=int(around);b%=int(around);}
     return mix(rnd(U(a+4096)*7919u+key),rnd(U(b+4096)*7919u+key),t-floorf(t));
   };
   auto sound=[&](float x,float z){
     float edge=fminf(.5f*wide-fabsf(x),.5f*deep-fabsf(z)),torn=ease(-.2f,1.4f,x);
     edge=fminf(edge,fminf((1.95f-x)*.92f-(z-.5f)*.38f,(1.8f-x)*.87f+(z+.8f)*.48f));
     edge-=mix(.06f,.36f,torn)*jagged((x-z)*2.6f,821)+mix(.03f,.11f,torn)*jagged((x-z)*7.3f,823);
     float u=x-.62f,w=z+.5f,hole=hypotf(.8f*u,w)-.3f-.26f*jagged((atan2f(w,u)/(2*PI)+.5f)*11,827,11);
     return fminf(edge,hole);
   };
   auto bare=[](float x,float z){return ease(.64f,.68f,field(x*1.6f+3,z*1.6f,85)*.75f+.25f*field(x*5,z*5,86));};
   auto layer=[&](float top,float low,float inset,U mat,bool spalled){
     auto place=[&](int i,int j){
       float x=(float(i)/n-.5f)*wide+.1f*(field(i*1.7f,j*1.7f,87)-.5f),z=(float(j)/k-.5f)*deep+.1f*(field(i*1.7f,j*1.7f,88)-.5f);
       constexpr float e=.03f;
       float g=sound(x,z)-inset;
       if(fabsf(g)<.09f){
         float u=(sound(x+e,z)-sound(x-e,z))/(2*e),w=(sound(x,z+e)-sound(x,z-e))/(2*e),q=u*u+w*w;
         if(q>.1f){x-=u*g/q;z-=w*g/q;}
       }
       return v(x,0,z);
     };
     auto lowest=[&](V p){return low+(spalled?.05f*bare(p.x,p.z)+.006f*(field(p.x*9,p.z*9,89)-.5f):0);};
     auto keep=[&](int i,int j){return i>=0&&j>=0&&i<n&&j<k&&sound((float(i)+.5f-.5f*n)*wide/n,(float(j)+.5f-.5f*k)*deep/k)>inset;};
     float hue=m.seed;
     for(int j=0;j<k;j++)for(int i=0;i<n;i++){
       if(!keep(i,j))continue;
       V p[4]={place(i,j),place(i,j+1),place(i+1,j+1),place(i+1,j)};
       auto up=[&](int c){return f.at(p[c].x,top,p[c].z);};
       auto down=[&](int c){return f.at(p[c].x,lowest(p[c]),p[c].z);};
       if(!spalled&&top==0)m.quad(up(0),up(1),up(2),up(3),mat);
       for(int half:{0,2}){
         V c=(p[half]+p[half+1]+p[(half+2)%4])/3;
         bool raw=spalled&&bare(c.x,c.z)>.3f;
         m.seed=raw?hue+.6f:hue;
         m.tri(down((half+2)%4),down(half+1),down(half),raw?U(DEEP_RUBBLE):mat);
       }
       m.seed=hue;
       int beside[4][2]={{i-1,j},{i,j+1},{i+1,j},{i,j-1}};
       for(int s=0;s<4;s++)if(!keep(beside[s][0],beside[s][1])){
         int e=(s+1)%4;
         V bulge=unit(cross(Y,p[e]-p[s])+v(1e-6f,0,0))*(.05f*(field(i*2.3f+s,j*2.3f,90)-.5f));
         V a=f.at(p[s].x+bulge.x,.5f*(top+low),p[s].z+bulge.z),b=f.at(p[e].x+bulge.x,.5f*(top+low),p[e].z+bulge.z);
         m.quad(up(s),a,b,up(e),spalled?U(DEEP_RUBBLE):mat);m.quad(a,down(s),down(e),b,spalled?U(DEEP_RUBBLE):mat);
       }
     }
   };
   m.seed=.4f;layer(0,-.024f,0,DEEP_TILE,false);
   m.seed=.62f;layer(-.024f,-.085f,.05f,DEEP_PLASTER,false);
   m.seed=.16f;layer(-.085f,under,.15f,DEEP_STONE,true);
   auto bars=[&](bool lengthwise,float pitch,float r){
     float half=lengthwise?.5f*deep:.5f*wide,reach=lengthwise?.5f*wide:.5f*deep;
     for(float side=-half+.12f;side<half;side+=pitch){
       float hue=some(.1f,.5f);
       auto on=[&](float t){return lengthwise?v(t,0,side):v(side,0,t);};
       auto solid=[&](float t){V p=on(t);return sound(p.x,p.z)>.15f;};
       V way=lengthwise?f.x:f.z;
       float height=under+(lengthwise?.046f:.028f);
       bool within=false;
       constexpr float step=.11f;
       for(float t=-reach;t<reach+step;t+=step){
         m.seed=hue;
         bool now=t<reach&&solid(t);
         V p=on(t),q=on(t+step);
         if(now&&within&&bare(p.x,p.z)>.15f)hose(f.at(p.x,height,p.z),f.at(q.x,height,q.z),r,r,DEEP_IRON);
         if(now!=within&&d()<.86f){
           V tip=f.at(p.x,height,p.z);
           rod(tip,way*(now?-1.f:1.f)+any()*.22f-f.y*some(0,.35f),some(.3f,1.15f),r,some(.1f,1.3f),7);
           if(d()<.3f){m.seed=.2f;Frame g=strewn(tip+way*((now?-1.f:1.f)*some(.08f,.2f)),some(0,1.5f));float s=some(.07f,.17f);fragment(g,s,s*.8f,s*.7f,DEEP_RUBBLE,.14f*s);}
         }
         within=now;
       }
     }
   };
   bars(true,.185f,.014f);bars(false,.21f,.011f);
   m.seed=.3f;
   joist(f.at(-2.05f,under-.11f,-.86f),f.at(1.25f,under-.11f,-.8f),.2f,.11f);
   bentJoist(f.at(-1.9f,under-.11f,.8f),f.at(.95f,under-.14f,.84f),-f.y*.6f+f.z*.12f,.2f,.11f,7);
   for(float x:{-1.4f,-.3f,.8f})for(int e:{-1,1}){block(f,v(x,under-.012f,e*.82f),v(.16f,.02f,.24f),DEEP_IRON);for(int q:{-1,1})bolt(f.at(x,under-.022f,e*.82f+q*.085f),-f.y,.018f,.02f);}
   for(int i=0;i<4;i++)dangle(f.at(some(.3f,.95f),under,some(-.8f,-.25f)),some(.4f,1.5f),some(.05f,.3f),some(.008f,.014f));
 }

 void wheel(){
   V hub=v(-6.05f,ground+3.05f,-13.2f);
   Frame f=facing(hub,v(.28f,.12f,-1));
   constexpr int segments=24;
   auto polar=[&](float a,float r,float z){return f.at(r*cosf(a),r*sinf(a),z);};
   auto dented=[&](float a,float r){return r+.045f*(field(a*2.4f+20,1,91)-.5f);};
   auto missing=[&](float a){a=a<0?a+2*PI:a;return a>.42f&&a<.98f;};
   for(int side:{-1,1}){
     float z=side*.98f;
     for(int i=0;i<segments*3;i++){
       float a=2*PI*i/(segments*3),b=2*PI*(i+1)/(segments*3);
       if(side<0&&missing(a))continue;
       int part=i/3;
       m.seed=.15f+.45f*rnd(part*17u+(side>0?5u:9u));
       auto ring=[&](float r0,float r1,float z0,float z1){
         V p[2][2][2];
         for(int k=0;k<2;k++)for(int q=0;q<2;q++)for(int w=0;w<2;w++)p[k][q][w]=polar(k?b:a,dented(k?b:a,q?r1:r0),w?z1:z0);
         m.quad(p[0][1][0],p[1][1][0],p[1][1][1],p[0][1][1],DEEP_IRON);m.quad(p[1][0][0],p[0][0][0],p[0][0][1],p[1][0][1],DEEP_IRON);
         m.quad(p[0][0][1],p[0][1][1],p[1][1][1],p[1][0][1],DEEP_IRON);m.quad(p[1][0][0],p[1][1][0],p[0][1][0],p[0][0][0],DEEP_IRON);
       };
       ring(2.74f,3.26f,z-.022f,z+.022f);
       ring(3.24f,3.35f,z-.075f,z+.075f);
       ring(2.7f,2.79f,z-.06f,z+.06f);
       if(i%3==0){
         V r=unit(polar(a,1,0)-f.o),t=cross(f.z,r);
         Frame g{polar(a,3,z+side*.03f),r,t,f.z};
         tint(.1f,.5f);
         block(g,rgb(0),v(.42f,.2f,.02f),DEEP_IRON);
         for(int k=0;k<3;k++)for(int e:{-1,1})bolt(g.at((k-1)*.14f,e*.06f,side*.01f),f.z*float(side),.024f,.022f);
       }else if(i%3==1)for(int k:{0,1})stud(polar(a+.03f,k?3.18f:2.84f,z+side*.022f),f.z*float(side),.022f);
     }
   }
   for(int i=0;i<segments*2;i++){
     float a=2*PI*(i+.5f)/(segments*2);
     bool torn=rnd(i*31u+4)<.2f||missing(a);
     if(torn&&rnd(i*37u+8)<.7f)continue;
     float z0=-.96f,z1=torn?some(-.3f,.5f):.96f,wrench=torn?some(-.2f,.2f):0;
     tint(.05f,.7f);
     auto p=[&](int j,int k){
       float r=mix(3.3f,2.76f,j/3.f),t=a+wrench-.19f*powf(j/3.f,1.5f)+.03f*(field(i*3.f,k*.9f,93)-.5f);
       return polar(t,r,mix(z0,z1,k/4.f)+(torn&&k==4?.24f*(field(j*1.3f,i*2.f,94)-.5f):0));
     };
     skin(3,4,DEEP_PLATE,p,[&](int j,int k){return !(torn&&k==3&&j==1);},.012f);
   }
   for(int i=0;i<segments;i++){
     float a=2*PI*i/segments,b=a+2*PI/segments;
     if(missing(a)||rnd(i*41u+3)<.3f)continue;
     tint(.05f,.6f);
     auto p=[&](int j,int k){return polar(mix(a+.006f,b-.006f,j/2.f),2.74f+.02f*(field(i*5.f+j,k*1.1f,95)-.5f),mix(-.95f,.95f,k/3.f));};
     skin(2,3,DEEP_PLATE,p,[&](int j,int k){return field(i*3.1f+j,k*1.7f,96)>.24f;},.01f);
   }
   constexpr int arms=10;
   for(int side:{-1,1})for(int i=0;i<arms;i++){
     float a=2*PI*(i+(side>0?.0f:.12f))/arms+.19f,z=side*.72f;
     bool snapped=(side<0&&(i==1||i==6))||(side>0&&i==4);
     float reach=snapped?some(1.1f,1.7f):2.76f;
     V r=unit(polar(a,1,0)-f.o),t=cross(f.z,r);
     tint(.1f,.55f);
     V start=f.at(0,0,side*.62f)+r*.42f,end=polar(a,reach,z+side*.2f)+(snapped?t*some(-.3f,.3f):t*some(-.02f,.02f));
     constexpr int steps=4;
     V last=start;
     for(int k=1;k<=steps;k++){
       float u=float(k)/steps;
       V p=mix(start,end,u)+(snapped?f.z*(-side*.28f*u*u):f.z*(side*.03f*sinf(3*u+i)));
       Frame g=along(last,p,t);
       float deep=mix(.25f,.14f,u-.5f/steps),n=len(p-last)+.012f;
       block(g,rgb(0),v(n,deep,.022f),DEEP_IRON);
       for(int e:{-1,1})block(g,v(0,e*.5f*deep,0),v(n,.022f,.13f),DEEP_IRON);
       if(k==1||k==steps)for(int e:{-1,1})for(int q=0;q<3;q++)stud(g.at((q-1)*.12f,e*.27f*deep,(z<0?-1:1)*.013f),f.z*(z<0?-1.f:1.f),.02f);
       last=p;
     }
     if(snapped)for(int k=0;k<4;k++)rod(last,r+any()*.5f,some(.06f,.2f),.018f,.2f,2);
     else if(!missing(a)){Frame g{polar(a,2.62f,z+side*.22f),r,t,f.z};block(g,rgb(0),v(.36f,.3f,.02f),DEEP_IRON);for(int e:{-1,1})for(int q:{-1,1})bolt(g.at(q*.12f,e*.1f,side*.01f),f.z*float(side),.022f,.02f);}
   }
   for(int i=0;i<arms;i++){
     float a=2*PI*(i+.5f)/arms+.19f,b=a+2*PI/arms;
     if(i==3||i==7)continue;
     for(int side:{-1,1})bar(polar(a,1.62f,side*.76f),polar(b,1.62f,side*.76f),.042f,DEEP_IRON);
   }
   Frame g{f.o,f.x,f.z,-f.y};
   m.seed=.35f;
   lathe(g,{{.62f,-.8f},{.62f,-.74f},{.36f,-.7f},{.3f,-.3f},{.3f,.3f},{.36f,.7f},{.62f,.74f},{.62f,.8f},{.4f,.82f},{.36f,.98f},{.3f,1.02f},{.17f,1.03f},{.17f,1.22f},{.12f,1.26f},{0,1.26f}},28,DEEP_IRON);
   lathe(g,{{0,-1.36f},{.15f,-1.36f},{.17f,-1.32f},{.17f,-1.06f},{.31f,-1.04f},{.36f,-1.f},{.4f,-.84f},{.62f,-.8f}},28,DEEP_IRON);
   for(int side:{-1,1})for(int i=0;i<12;i++){float a=2*PI*i/12+.1f;bolt(polar(a,.51f,side*.805f),f.z*float(side),.036f,.04f);}
   for(int i=0;i<6;i++)bolt(polar(2*PI*i/6,.25f,-1.05f),-f.z,.026f,.03f);
   for(int side:{-1,1}){
     Frame p=level(f.at(0,0,side*1.24f),atan2f(f.z.x,f.z.z));
     float low=ground-.2f-p.o.y;
     tint(.2f,.6f);
     block(p,rgb(0),v(.62f,.44f,.22f),DEEP_IRON);block(p,v(0,.25f,0),v(.4f,.1f,.2f),DEEP_IRON);
     for(int s:{-1,1}){bolt(p.at(s*.25f,.22f,0),Y,.035f,.06f);joist(p.at(s*.24f,-.2f,0),p.at(s*.95f,low,side*.1f),.2f,.14f,.022f);}
     joist(p.at(-.7f,.62f*low,side*.06f),p.at(.7f,.62f*low,side*.06f),.14f,.1f);
     block(p,v(0,low+.2f,side*.1f),v(2.5f,.4f,.5f),DEEP_STONE);
   }
   for(int i=0;i<9;i++)dangle(polar(some(.9f,2.3f),2.76f,some(-.9f,.9f)),some(.3f,1.7f),.2f,some(.007f,.02f));
   for(int i=0;i<6;i++){float a=some(.5f,2.6f);cloth(level(polar(a,2.9f,some(-.8f,.8f)),some(0,6)).tilted(X,some(.9f,1.5f)),some(.25f,.6f),some(.5f,1.2f),.1f);}
   Frame plate=level(v(-5.05f,ground+.78f,-17.35f),PI-.35f).tilted(X,-.45f);
   casing(plate,2.6f,1.9f);
   heap(v(-6.4f,ground,-12.4f),2.9f,.75f,4,70);
 }
 void casing(const Frame& f,float w,float h){
   constexpr int across=26,rows=16;
   auto rim=[&](float u){return .97f-.1f*rnd(U(u*across+.5f)*31u+7)-.46f*powf(sat((u-.6f)/.4f),1.5f);};
   auto point=[&](float u,float s,float lift){
     float a=u-.5f,curl=ease(.7f,1.f,s)*(.03f+.13f*field(9*u,2,61))*ease(.3f,.7f,u);
     return f.at(w*a,h*(s*rim(u)-.5f),.09f*(field(4*a+3,4*s,97)-.5f)-.05f*cosf(PI*a)+curl+lift);
   };
   m.seed=.36f;
   skin(across,rows,DEEP_PLATE,[&](int i,int j){return point(float(i)/across,float(j)/rows,0);},[&](int i,int j){return field(i*.5f,j*.62f,63)>.2f;},.014f);
   auto strap=[&](float u0,float s0,float u1,float s1,float wide,int rivets){
     constexpr int parts=16;
     for(int k=0;k<parts;k++){
       auto on=[&](float q,float side){V p=point(mix(u0,u1,q),mix(s0,s1,q),.02f);return p+(u0==u1?f.x:f.y)*(side*wide);};
       float a=float(k)/parts,b=float(k+1)/parts;
       m.quad(on(a,-1),on(b,-1),on(b,1),on(a,1),DEEP_IRON);
       for(float side:{-1.f,1.f})m.quad(on(a,side),on(b,side),on(b,side)-f.z*.03f,on(a,side)-f.z*.03f,DEEP_IRON);
     }
     for(int k=0;k<rivets;k++){float q=(k+.5f)/rivets;stud(point(mix(u0,u1,q),mix(s0,s1,q),.022f),f.z,.019f);}
   };
   m.seed=.72f;
   for(float u:{.04f,.31f,.6f,.93f})strap(u,.02f,u,.97f,.035f,u>.9f?7:13);
   for(float s:{.09f,.56f})strap(.02f,s,.98f,s,.04f,21);
   for(int k=0;k<5;k++)block(f.moved(-.3f*w,.27f*h-.07f*k,.045f).tilted(X,.6f),rgb(0),v(.56f,.055f,.012f),DEEP_IRON);
   Frame patch=f.moved(-.31f*w,-.21f*h,.035f).tilted(Z,.13f);
   m.seed=.55f;
   block(patch,rgb(0),v(.5f,.4f,.014f),DEEP_SHEET);
   for(int a:{-1,0,1})for(int b:{-1,1})stud(patch.at(a*.2f,b*.16f,.008f),f.z,.016f);
   Frame hatch=f.moved(-.045f*w,-.2f*h,.05f);
   m.seed=.4f;
   block(hatch,rgb(0),v(.5f,.44f,.012f),DEEP_SHADE);
   for(int s:{-1,1}){block(hatch,v(s*.26f,0,.012f),v(.045f,.52f,.045f),DEEP_IRON);block(hatch,v(0,s*.235f,.012f),v(.52f,.045f,.045f),DEEP_IRON);}
   m.seed=.9f;
   block(hatch.moved(.17f,-.2f,.06f).tilted(Z,-.5f).tilted(X,.12f),rgb(0),v(.5f,.44f,.018f),DEEP_SHEET);
   m.seed=.2f;
   for(int k=0;k<4;k++){
     float u=.7f+.075f*k;
     V from=point(u,.96f,.01f),bend=from+f.y*(.2f+.12f*rnd(U(k)+5))+f.z*(.05f+.1f*rnd(U(k)+9));
     hose(from-f.y*.4f,from,.013f,.013f,DEEP_IRON,6);hose(from,bend,.013f,.012f,DEEP_IRON,6);hose(bend,bend+f.x*(.24f*rnd(U(k)+13)-.05f)+f.z*.1f+f.y*.05f,.012f,.01f,DEEP_IRON,6);
   }
 }

 void cartwheel(const Frame& f,float r,U lost){
   constexpr int n=28,arms=12;
   for(int i=0;i<n;i++){
     float a=2*PI*i/n,b=2*PI*(i+1)/n;
     if(lost&&(i>19&&i<24))continue;
     auto ring=[&](float r0,float r1,float t,U mat,float hue){
       m.seed=hue;
       auto p=[&](float q,float s,float z){return f.at(s*cosf(q),s*sinf(q),z);};
       m.quad(p(a,r1,-t),p(b,r1,-t),p(b,r1,t),p(a,r1,t),mat);m.quad(p(b,r0,-t),p(a,r0,-t),p(a,r0,t),p(b,r0,t),mat);
       m.quad(p(a,r0,t),p(a,r1,t),p(b,r1,t),p(b,r0,t),mat);m.quad(p(b,r0,-t),p(b,r1,-t),p(a,r1,-t),p(a,r0,-t),mat);
     };
     ring(r-.075f,r-.012f,.035f,DEEP_TIMBER,.3f+.3f*rnd(i/7*13u));ring(r-.012f,r,.038f,DEEP_IRON,.3f);
   }
   for(int i=0;i<arms;i++){
     float a=2*PI*(i+.5f)/arms;
     bool gone=lost>>i&1;
     tint(.2f,.7f);
     V u=f.turn(v(cosf(a),sinf(a),0)),s=f.o+u*.07f,e=f.o+u*(gone?some(.2f,.4f)*r:r-.07f);
     if(gone)spar(s,e,.035f,.045f);else{V c=mix(s,e,.45f);hose(s,c,.027f,.021f,DEEP_TIMBER,6);hose(c,e,.021f,.019f,DEEP_TIMBER,6);}
   }
   Frame g{f.o,f.x,f.z,-f.y};
   m.seed=.4f;
   lathe(g,{{0,-.17f},{.05f,-.17f},{.06f,-.13f},{.085f,-.08f},{.1f,0},{.085f,.08f},{.06f,.13f},{.05f,.17f},{0,.17f}},14,DEEP_TIMBER);
   for(float z:{-.1f,.1f})lathe(g,{{.081f,z-.014f},{.087f,z-.014f},{.087f,z+.014f},{.081f,z+.014f}},14,DEEP_IRON);
 }
 void cart(){
   constexpr float r=.62f;
   Frame f=level(v(-5.15f,ground+.63f,1.5f),-.52f).tilted(X,.27f).tilted(Z,-.16f);
   for(int s:{-1,1})cartwheel(s<0?f.moved(-.84f,0,0).tilted(Y,PI/2):f.moved(.8f,-.06f,0).tilted(Y,PI/2).tilted(X,.12f),r,s<0?0u:0x0c1u);
   m.seed=.4f;
   bar(f.at(-.95f,0,0),f.at(.9f,-.02f,0),.075f,DEEP_TIMBER);
   for(int s:{-1,1}){spar(f.at(s*.46f,.13f,-1.15f),f.at(s*.4f,.13f,2.35f),.075f,.09f,DEEP_TIMBER,s>0?1.4f:0);block(f,v(s*.46f,.07f,0),v(.09f,.1f,.34f),DEEP_TIMBER);}
   for(float z:{-1.05f,-.35f,.4f,1.05f})spar(f.at(-.62f,.2f,z),f.at(.62f,.2f,z),.08f,.05f,DEEP_TIMBER,0);
   for(int i=0;i<8;i++){
     if(i==5)continue;
     float x=-.56f+.16f*i;
     spar(f.at(x,.245f,-1.12f-some(0,.05f)),f.at(x+some(-.015f,.015f),.245f,i==6?.2f:1.12f+some(-.03f,.05f)),.148f,.026f,DEEP_TIMBER,i==6?1:.12f);
   }
   for(int s:{-1,1}){
     for(float z:{-1.02f,-.34f,.36f,1.04f})if(s<0||z<.9f)spar(f.at(s*.63f,.12f,z),f.at(s*.74f,.82f,z),.05f,.06f,DEEP_TIMBER,0);
     for(int k=0;k<3;k++)if(s<0||k!=1)spar(f.at(s*(.66f+.036f*k),.36f+.18f*k,-1.12f),f.at(s*(.66f+.036f*k),.36f+.18f*k+(s>0?-.05f:0),s>0&&k==2?.5f:1.12f),.028f,.125f,DEEP_TIMBER,s>0?.8f:.1f);
     for(int k=0;k<4;k++)bolt(f.at(s*.68f,.2f,-1.02f+.69f*k),f.x*float(s),.018f,.02f);
   }
   for(int k=0;k<3;k++)spar(f.at(-.6f,.34f+.17f*k,-1.14f),f.at(.6f,.34f+.17f*k,-1.14f),.026f,.13f,DEEP_TIMBER,.1f);
   mattress(f.moved(-.12f,.44f,-.35f).tilted(X,.1f),.86f,1.5f);
   crate(f.moved(-.32f,.56f,.52f).tilted(Y,.2f),v(.5f,.36f,.42f),true);
   trunkCase(f.moved(.26f,.55f,.66f).tilted(Y,-.35f).tilted(Z,.16f),v(.6f,.22f,.4f));
   for(int k=0;k<3;k++){V a=f.at(-.76f,.8f,-.8f+.7f*k),b=f.at(.72f,.5f,-.7f+.7f*k);wire(a,mix(a,b,.5f)+Y*.2f,-.05f,.011f,5);wire(mix(a,b,.5f)+Y*.2f,b,-.05f,.011f,5);}
   chair(level(v(-4.05f,ground+.28f,2.75f),.7f).tilted(X,1.35f).tilted(Y,.3f));
   crate(level(v(-3.95f,ground+.1f,.45f),.5f).tilted(Z,.35f),v(.52f,.4f,.46f),true);
   Frame pot=level(v(-3.7f,ground+.12f,1.6f),1.1f).tilted(X,1.45f);
   bucket(pot,.15f);
   for(int k=0;k<8;k++){V p=v(some(-4.6f,-3.4f),ground+waterline+.01f,some(-.2f,3.4f));if(k<3)cloth(level(p-Y*.06f,some(0,6)),some(.4f,.8f),some(.4f,.7f),.09f);else{m.seed=some(.44f,.84f);leaf(level(p-Y*.028f,some(0,6)),some(.12f,.24f),some(.16f,.3f));}}
 }
 void mattress(const Frame& f,float w,float l){
   m.seed=some(.6f,.95f);
   auto p=[&](int i,int j){
     float a=2*PI*(i%12)/12,b=j/9.f-.5f,end=1-powf(fabsf(2*b),10)*.4f;
     float x=copysignf(powf(fabsf(cosf(a)),.35f),cosf(a)),y=copysignf(powf(fabsf(sinf(a)),.5f),sinf(a));
     return f.at(.5f*w*x*end,.085f*y*end*(1+.12f*sinf(9*b*PI)*cosf(6*x))+.07f*sinf(4*b),l*b);
   };
   skin(12,9,DEEP_RAG,p,[](int,int){return true;});
 }
 void trunkCase(const Frame& f,V s){
   m.seed=some(3.15f,3.9f);
   float hue=m.seed;
   lump(f,s,DEEP_RAG,.025f);
   m.seed=.3f;
   for(int k:{-1,1}){
     block(f,v(k*.3f*s.x,0,0),v(.045f,s.y+.012f,s.z+.012f),DEEP_TIMBER);
     block(f,v(k*.2f*s.x,.12f*s.y,.5f*s.z+.008f),v(.045f,.06f,.016f),DEEP_IRON);
     for(int e:{-1,1})for(int y:{-1,1})m.box(f.at(k*.49f*s.x,y*.48f*s.y,e*.49f*s.z),rgb(.04f),DEEP_IRON);
   }
   V last=f.at(-.09f,.2f*s.y,.5f*s.z+.01f);
   for(int i=1;i<=5;i++){float a=PI*i/5;V p=f.at(-.09f*cosf(a),.2f*s.y+.012f*sinf(a),.5f*s.z+.01f+.05f*sinf(a));m.seed=hue;hose(last,p,.011f,.011f,DEEP_RAG);last=p;}
 }
 void chair(const Frame& f){
   for(int s:{-1,1}){
     spar(f.at(s*.2f,0,.2f),f.at(s*.18f,.45f,.18f),.036f,.036f,DEEP_TIMBER,0);
     spar(f.at(s*.2f,0,-.2f),f.at(s*.18f,.95f,-.24f),.036f,.036f,DEEP_TIMBER,0);
     spar(f.at(s*.19f,.2f,-.19f),f.at(s*.19f,.2f,.19f),.02f,.03f,DEEP_TIMBER,0);
   }
   for(int k=0;k<4;k++)if(k!=2)spar(f.at(-.2f,.46f,-.15f+.1f*k),f.at(.2f,.46f,-.15f+.1f*k),.09f,.018f,DEEP_TIMBER,.1f);
   for(float y:{.62f,.76f,.9f})spar(f.at(-.18f,y,-.22f),f.at(.18f,y,-.22f),.018f,.06f,DEEP_TIMBER,0);
 }
 void table(const Frame& f,U legs){
   for(int k=0;k<4;k++)spar(f.at(-.6f,.72f,-.27f+.18f*k),f.at(.6f+(k==2?-.4f:0),.72f,-.27f+.18f*k),.172f,.03f,DEEP_TIMBER,k==2?1:.05f);
   int i=0;
   for(int a:{-1,1})for(int b:{-1,1}){spar(f.at(a*.52f,.7f,b*.28f),f.at(a*.53f,legs>>i&1?0:some(.3f,.5f),b*.29f),.05f,.05f,DEEP_TIMBER,legs>>i&1?0:1);i++;}
   for(int b:{-1,1})spar(f.at(-.5f,.66f,b*.28f),f.at(.5f,.66f,b*.28f),.022f,.09f,DEEP_TIMBER,0);
 }
 void bedstead(const Frame& f){
   m.seed=.3f;
   for(int e:{-1,1}){
     float tall=e<0?1.f:.7f;
     for(int s:{-1,1}){hose(f.at(s*.45f,0,e*.95f),f.at(s*.45f,tall,e*.95f),.02f,.02f,DEEP_IRON,7);bolt(f.at(s*.45f,tall,e*.95f),f.y,.032f,.04f);}
     for(float y:{.3f,tall-.02f})hose(f.at(-.45f,y,e*.95f),f.at(.45f,y,e*.95f),.014f,.014f,DEEP_IRON,6);
     for(int k=-3;k<=3;k++)if(k!=e*2)hose(f.at(k*.11f,.3f,e*.95f),f.at(k*.11f+(k==1?.05f:0),tall-.02f,e*.95f),.008f,.008f,DEEP_IRON);
   }
   for(int s:{-1,1})block(f,v(s*.45f,.3f,0),v(.03f,.05f,1.9f),DEEP_IRON);
   for(int k=-8;k<=8;k++)if(d()>.14f)hose(f.at(-.44f,.3f,k*.11f),f.at(.44f,.3f-some(0,.08f),k*.11f),.004f,.004f,DEEP_IRON);
 }
 void pram(const Frame& f){
   for(int s:{-1,1})for(float z:{-.3f,.3f}){
     Frame g=f.moved(s*.25f,z<0?.17f:.15f,z).tilted(Y,PI/2);
     m.seed=.3f;
     float r=z<0?.17f:.15f;
     V last=g.at(r,0,0);
     for(int k=1;k<=16;k++){float a=2*PI*k/16;V p=g.at(r*cosf(a),r*sinf(a),0);hose(last,p,.011f,.011f,DEEP_CABLE);if(k%2)hose(g.o,p,.003f,.003f,DEEP_IRON);last=p;}
   }
   for(float z:{-.3f,.3f})hose(f.at(-.26f,.16f,z),f.at(.26f,.16f,z),.009f,.009f,DEEP_IRON);
   for(int s:{-1,1}){hose(f.at(s*.2f,.16f,-.3f),f.at(s*.2f,.42f,.22f),.009f,.009f,DEEP_IRON);hose(f.at(s*.2f,.16f,.3f),f.at(s*.2f,.42f,-.22f),.009f,.009f,DEEP_IRON);hose(f.at(s*.2f,.5f,-.3f),f.at(s*.2f,.93f,-.62f),.01f,.01f,DEEP_IRON);}
   hose(f.at(-.2f,.93f,-.62f),f.at(.2f,.93f,-.62f),.014f,.014f,DEEP_RAG,6);
   m.seed=3.3f;
   auto tub=[&](int i,int j){float a=2*PI*(i%16)/16,y=j/4.f,k=.62f+.38f*sqrtf(y);return f.at(.23f*k*copysignf(powf(fabsf(cosf(a)),.6f),cosf(a)),.36f+.27f*y,.4f*k*copysignf(powf(fabsf(sinf(a)),.7f),sinf(a)));};
   skin(16,4,DEEP_RAG,tub,[](int,int){return true;},.012f);
   auto hood=[&](int i,int j){float a=PI*i/8.f,b=.1f+1.25f*j/4;return f.at(-.23f*cosf(a),.62f+.31f*sinf(a)*sinf(b),.12f+.3f*cosf(b)*(.4f+.6f*sinf(a)));};
   skin(8,4,DEEP_RAG,hood,[](int i,int j){return !(i==5&&j==2);},.008f);
   m.seed=.7f;
   cloth(f.moved(.05f,.6f,-.12f),.42f,.5f,.1f);
 }

 void crate(const Frame& f,V size,bool open){
   int n=std::max(2,int(size.y/.13f)),across=std::max(2,int(size.x/.15f));
   for(int s:{-1,1}){
     for(int i=0;i<n;i++){
       float y=((i+.5f)/n-.5f)*size.y,h=size.y/n-.014f;
       if(d()>.08f)spar(f.at(-.5f*size.x,y,s*.5f*size.z),f.at(.5f*size.x,y+some(-.008f,.008f),s*.5f*size.z),.02f,h,DEEP_TIMBER,.07f);
       if(d()>.08f)spar(f.at(s*.5f*size.x,y,-.48f*size.z),f.at(s*.5f*size.x,y+some(-.008f,.008f),.48f*size.z),.02f,h,DEEP_TIMBER,0);
     }
     for(int e:{-1,1}){tint();block(f,v(e*(.5f*size.x-.035f),0,s*(.5f*size.z+.02f)),v(.07f,size.y+.01f,.022f),DEEP_TIMBER);for(int k=0;k<n;k++)stud(f.at(e*(.5f*size.x-.035f),((k+.5f)/n-.5f)*size.y,s*(.5f*size.z+.031f)),f.z*float(s),.009f);}
   }
   m.seed=.5f;
   block(f,v(0,-.46f*size.y,0),v(size.x-.03f,.02f,size.z-.03f),DEEP_SHADE);
   if(!open){for(int i=0;i<across;i++)if(d()>.1f)spar(f.at((i+.5f)*size.x/across-.5f*size.x,.5f*size.y+.012f,-.52f*size.z),f.at((i+.5f)*size.x/across-.5f*size.x,.5f*size.y+.012f+some(0,.02f),.52f*size.z),size.x/across-.012f,.02f,DEEP_TIMBER,.08f);return;}
   cloth(f.moved(0,.12f*size.y,0),.9f*size.x,.9f*size.z,.3f*size.y);
   for(int k=0;k<4;k++){Frame g=f.moved(some(-.3f,.3f)*size.x,.05f*size.y,some(-.3f,.3f)*size.z).tilted(any(.1f),some(0,.7f));if(k%2)bottle(g,.26f);else can(g,.05f,.14f);}
   spar(f.at(.62f*size.x,-.3f*size.y,-.4f*size.z),f.at(.5f*size.x,.62f*size.y,.34f*size.z),.13f,.02f);
 }
 void drumCan(V p,float r,float h,float tilt,bool open,int vents=0){
   Frame f=level(p,some(0,6)).tilted(X,tilt);
   tint();
   float key=some(0,20),turn=some(0,6),deep=vents?.05f:some(.05f,.17f),at=some(.3f,.7f)*h;
   auto warp=[&](V q,float a){
     float dent=deep*ease(.35f,1,cosf(a-turn))*expf(-powf((q.y-at)/(.24f*h),2))+.018f*(field(a*1.6f+key,q.y*4,101)-.5f);
     return v(q.x*(1-dent),q.y,q.z*(1-dent));
   };
   float s=r/.3f;
   lathe(f,{{.97f*r,0},{r+.012f*s,0},{r+.014f*s,.018f},{r,.03f},{r,.31f*h},{r+.013f*s,.325f*h},{r+.013f*s,.345f*h},{r,.36f*h},{r,.64f*h},{r+.013f*s,.655f*h},{r+.013f*s,.675f*h},{r,.69f*h},{r,h-.03f},{r+.014f*s,h-.018f},{r+.012f*s,h},{r-.008f,h},{r-.012f,h-.03f}},26,DEEP_PLATE,warp);
   if(open)lathe(f,{{r-.012f,h-.03f},{r-.012f,.1f},{0,.1f}},26,DEEP_SHADE,warp);
   else{
     lathe(f,{{r-.012f,h-.03f},{.4f*r,h-.026f},{0,h-.026f}},26,DEEP_PLATE);
     bolt(f.at(.62f*r,h-.028f,0),f.y,.035f,.022f);bolt(f.at(-.66f*r,h-.028f,.1f*r),f.y,.02f,.018f);
   }
   lathe(f,{{0,.012f},{.97f*r,.012f},{.97f*r,0}},16,DEEP_PLATE);
   for(int k=0;k<vents;k++){
     float a=2*PI*(k+.3f)/vents,y=k%2?.13f*h:.2f*h;
     Frame g=facing(f.at(r*1.004f*cosf(a),y,r*1.004f*sinf(a)),f.turn(v(cosf(a),0,sinf(a))));
     m.seed=.5f;
     m.tri(g.at(-.036f,-.028f,.004f),g.at(.036f,-.028f,.004f),g.at(0,.036f,.004f),DEEP_SHADE);
     m.seed=.3f;
     m.quad(g.at(-.036f,-.028f,.004f),g.at(-.03f,-.05f,.034f),g.at(.03f,-.05f,.034f),g.at(.036f,-.028f,.004f),DEEP_IRON);
   }
 }
 void cask(const Frame& f,float r,float h,U gone,bool lid){
   constexpr int staves=16;
   auto girth=[&](float y){float u=2*y/h-1;return r*(1-.17f*u*u);};
   for(int i=0;i<staves;i++){
     bool loose=gone>>i&1;
     if(loose&&i%3==0)continue;
     tint(.1f,.8f);
     float a0=2*PI*(i+.03f)/staves,a1=2*PI*(i+.97f)/staves,lean=loose?some(.15f,.5f):0,top=loose?some(.75f,1.02f):1+some(-.008f,.008f);
     auto p=[&](int j,int k){float a=j?a1:a0,y=h*top*k/5,q=girth(y)+lean*y;return f.at(q*cosf(a),y*(1-.2f*lean),q*sinf(a));};
     skin(1,5,DEEP_TIMBER,p,[](int,int){return true;},.024f);
   }
   for(float t:{.07f,.27f,.73f,.93f}){
     if(gone&&t>.7f)continue;
     m.seed=some(.2f,.6f);
     float q=girth(t*h)+.006f,b=.022f*h/.8f,slope=girth(t*h+b)-girth(t*h-b);
     lathe(f,{{q-.5f*slope-.008f,t*h-b},{q-.5f*slope,t*h-b},{q+.5f*slope,t*h+b},{q+.5f*slope-.008f,t*h+b}},24,DEEP_IRON);
   }
   if(gone){m.seed=.4f;V o=f.at(r+.18f,.03f,.2f);lathe(level(o,.4f).tilted(X,.12f),{{.9f*r,0},{.9f*r+.005f,0},{.9f*r+.005f,.035f},{.9f*r,.035f}},24,DEEP_IRON);}
   m.seed=.5f;
   float y=lid?.95f*h:.3f*h,q=girth(y)-.02f;
   for(int k=0;k<5;k++){
     float x0=q*(2*k/5.f-1)+.004f,x1=q*(2*(k+1)/5.f-1)-.004f,x=.5f*(x0+x1),z=sqrtf(fmaxf(0,q*q-x*x));
     tint(.2f,.7f);
     block(f,v(x,y,0),v(x1-x0,.02f,2*z),lid?DEEP_TIMBER:DEEP_SHADE);
   }
 }

 void lift(){
   Frame f=level(v(5.1f,ground+1.05f,5.2f),.42f).tilted(Z,.31f);
   tint(.1f,.5f);
   auto post=[&](V a,V b){for(int k:{0,1}){Frame g=along(f.at(a.x,a.y,a.z),f.at(b.x,b.y,b.z));block(g,k?v(0,.03f,0):v(0,0,.03f),k?v(len(b-a),.012f,.08f):v(len(b-a),.08f,.012f),DEEP_IRON);}};
   for(int a:{-1,1})for(int b:{-1,1}){
     float bend=a>0&&b<0?.16f:0;
     post(v(a*1.1f,-1,b*1.2f),v(a*1.1f+.5f*bend,.2f,b*1.2f-bend));post(v(a*1.1f+.5f*bend,.2f,b*1.2f-bend),v(a*1.1f,1.35f,b*1.2f));
     for(float y:{-1.f,1.35f}){block(f,v(a*1.02f,y,b*1.24f),v(.26f,.26f,.014f),DEEP_IRON);for(int k=0;k<4;k++)bolt(f.at(a*1.02f+(k&1?.07f:-.07f),y+(k&2?.07f:-.07f),b*1.247f),f.z*float(b),.018f,.018f);}
   }
   for(float y:{-1.f,.15f,1.35f})for(int a:{-1,1}){post(v(a*1.1f,y,-1.2f),v(a*1.1f,y,1.2f));if(a<0||y!=.15f)post(v(-1.1f,y,a*1.2f),v(1.1f,y,a*1.2f));}
   plating(f.moved(0,-.99f,0),2.2f,2.4f,.15f);
   plating(f.moved(.1f,1.38f,.05f).tilted(X,.05f),2.1f,2.2f,.7f);
   for(int s:{-1,1})for(int k=-5;k<=5;k++){
     if(d()<.13f)continue;
     float kink=d()<.2f?some(-.12f,.12f):0;
     V a=f.at(s*1.1f,-1,k*.21f),b=f.at(s*1.1f+kink,some(-.2f,.5f),k*.21f+kink),c=f.at(s*1.1f,1.35f,k*.21f);
     hose(a,b,.011f,.011f,DEEP_IRON);hose(b,c,.011f,.011f,DEEP_IRON);
   }
   for(int k=0;k<9;k++){
     float x=-1.05f+.105f*k,y0=-.98f,y1=.1f;
     for(int e:{0,1}){V a=f.at(x+(e?.1f:0),y0,-1.22f-.015f*e),b=f.at(x+(e?0:.1f),y1,-1.22f-.015f*e);block(along(a,b,f.z),rgb(0),v(len(b-a),.012f,.02f),DEEP_IRON);}
   }
   joist(f.at(-1.25f,1.5f,0),f.at(1.25f,1.5f,0),.2f,.12f);
   Frame sheave=f.moved(0,1.78f,0);
   Frame g{sheave.o,sheave.x,sheave.z,-sheave.y};
   lathe(g,{{0,-.05f},{.24f,-.05f},{.25f,-.02f},{.2f,0},{.25f,.02f},{.24f,.05f},{0,.05f}},20,DEEP_IRON);
   for(int s:{-1,1})block(f,v(0,1.7f,s*.08f),v(.12f,.4f,.02f),DEEP_IRON);
   V last=f.at(.2f,1.8f,0);
   for(int k=1;k<=14;k++){float t=k/14.f,a=7*t;V p=mix(f.at(.2f,1.8f,0),v(3.4f,ground+.09f,7.6f),t)+v(.5f*sinf(a)*t,-1.f*t*(1-t),.5f*cosf(a)*t);p.y=fmaxf(p.y,ground+waterline+.01f);hose(last,p,.016f,.016f,DEEP_CABLE);last=p;}
 }
 void stairs(){
   for(int i=0;i<9;i++){
     if(i==6)continue;
     V p=v(-6.6f+.08f*i,ground+.3f+.19f*i,4.3f+.29f*i);
     tint(.2f,.6f);
     stone(level(p,.2f).tilted(X,.12f).tilted(Z,some(-.05f,.05f)),chipped(oblong(some(1.2f,1.6f),.34f),.25f,.05f),.1f,DEEP_STONE,.012f,true);
   }
   for(float x:{-7.2f,-5.9f})bentJoist(v(x,ground+.05f,4.f),v(x+.6f,ground+1.8f,6.7f),v(0,-.1f,0),.2f,.09f,3);
 }

 void skiff(){
   Frame f=level(v(-.35f,ground+.34f,3.6f),.95f).tilted(Z,.3f).tilted(X,-.07f);
   m.seed=.35f;
   auto beam=[](float t){return t>0?.6f*(1-powf(t,2.3f))+.015f:.6f*(1-.38f*t*t);};
   auto hull=[&](int i,int j){
     float t=j/7.f-1,a=(i/10.f-.5f)*PI,c=powf(fmaxf(0,cosf(a)),.6f);
     return f.at(beam(t)*sinf(a)*(1+.012f*(i&1)),.2f*t*t-.46f*c*(1-.3f*t*t),1.85f*t);
   };
   skin(10,14,DEEP_TIMBER,hull,[](int i,int j){return !((i<3&&j>8&&j<12)||(i==3&&j==10)||(i==8&&j==3));},.022f);
   for(int s:{-1,1})for(int j=0;j<14;j++){
     float a=j/7.f-1,b=(j+1)/7.f-1;
     if(s<0&&j>8&&j<12)continue;
     spar(f.at(s*beam(a),.2f*a*a+.012f,1.85f*a),f.at(s*beam(b),.2f*b*b+.012f,1.85f*b),.05f,.045f,DEEP_TIMBER,0);
   }
   for(float t:{-.75f,-.42f,-.1f,.22f,.52f}){V last=rgb(0);for(int i=0;i<=8;i++){float a=(i/8.f-.5f)*2.9f;V p=f.at(beam(t)*.95f*sinf(a),.2f*t*t-.42f*powf(cosf(a),.6f),1.85f*t);if(i)hose(last,p,.02f,.02f,DEEP_TIMBER);last=p;}}
   for(float t:{-.62f,-.02f,.5f})if(t<.4f)spar(f.at(-beam(t)*.94f,-.1f,1.85f*t),f.at(beam(t)*.94f,-.1f,1.85f*t),.2f,.03f,DEEP_TIMBER,0);
   V a=f.at(.1f,-.05f,-1.1f),b=f.at(1.35f,.42f,.95f);
   m.seed=.6f;hose(a,b,.02f,.024f,DEEP_TIMBER,7);spar(mix(a,b,.98f),mix(a,b,1.24f),.13f,.018f,DEEP_TIMBER,.3f);
   V last=f.at(0,.2f,1.85f);
   for(int k=1;k<=12;k++){float t=k/12.f;V p=mix(f.at(0,.2f,1.85f),v(-3.45f,ground+.2f,7.9f),t)-Y*(.7f*t*(1-t));p.y=fmaxf(p.y,ground+waterline-.004f);hose(last,p,.011f,.011f,DEEP_CABLE);last=p;}
 }
 void fallen(){
   broken(level(v(2.2f,ground+.34f,5.2f),.7f).tilted(Z,.36f).tilted(X,.2f),2.3f,1.7f,.3f,DEEP_STONE);
   broken(level(v(.7f,ground+.12f,7.6f),2.1f).tilted(Z,.22f),1.3f,1.1f,.22f,DEEP_STONE);
   broken(level(v(2.7f,ground+.16f,.3f),1.2f).tilted(X,-.26f),1.2f,.9f,.24f,DEEP_STONE);
   m.seed=.3f;
   bentJoist(v(3.3f,ground-.05f,4.6f),v(1.5f,ground+1.3f,7.6f),v(-.2f,-.2f,.3f),.3f,.16f,7);
   bentJoist(v(-3.f,ground-.02f,-1.6f),v(-1.7f,ground+.28f,1.9f),v(.3f,.2f,0),.26f,.14f,6);
   for(int k=0;k<4;k++)rod(v(1.3f+some(-.06f,.06f),ground+1.1f,7.9f),v(some(-.6f,.1f),some(-.1f,.5f),.8f),some(.4f,1),.02f,.5f);
   plating(level(v(-2.3f,ground+.17f,.5f),.5f).tilted(Z,.16f),1.5f,1.7f,.6f);
   plating(level(v(1.9f,ground+.13f,-5.3f),1.9f).tilted(X,.12f),1.1f,1.3f,.7f);
   for(int i=0;i<46;i++){V p=v(some(-3.4f,3.4f),0,some(-6,9));float low=silt(p.x,p.z);if(trodden(p.x,p.z)<.2f)continue;tint(0,.7f);float s=some(.12f,.4f);fragment(strewn(v(p.x,ground+fmaxf(low,-.02f)+.3f*s,p.z),some(0,.5f)),s,s*some(.6f,1),s*some(.4f,.7f),d()<.6f?DEEP_STONE:DEEP_RUBBLE,.14f*s);}
 }

 void sandbags(){
   auto wall=[&](V a,V b,int rows){
     V u=unit(b-a);
     float n=len(b-a),yaw=atan2f(u.x,u.z)-PI/2;
     for(int j=0;j<rows;j++)for(float x=(j&1?.24f:0)+j*some(.05f,.3f);x<n-.2f-.3f*j;x+=.47f){
       if(d()<.05f+.08f*j)continue;
       V p=a+u*(x+some(-.03f,.03f))+Y*(.08f+.135f*j)+cross(u,Y)*some(-.04f,.04f);
       if(trodden(p.x,p.z)<.3f)continue;
       sack(level(p,yaw+some(-.12f,.12f)).tilted(X,some(-.1f,.1f)),v(some(.25f,.29f),.082f,some(.15f,.18f)));
     }
   };
   wall(v(3.12f,ground+.1f,-26.8f),v(3.3f,ground+.1f,-19.4f),3);
   wall(v(-3.15f,ground+.1f,-33.4f),v(-3.3f,ground+.1f,-31.9f),4);
   for(int i=0;i<9;i++){V p=v(some(2.5f,3.3f),ground+.1f,some(-27.6f,-19));if(trodden(p.x,p.z)>.3f)sack(strewn(p,some(0,.3f)),v(.27f,.075f,.17f));}
 }
 void causeway(){
   V a=v(-3.2f,ground+.25f,-24.7f),b=v(3.1f,ground+.25f,-23.3f);
   V u=unit(b-a),side=cross(u,Y);
   float n=len(b-a);
   for(int i=0;i<=4;i++){
     V p=a+u*(n*i/4);
     for(int k=0;k<2;k++)for(int s:{-1,1})for(int e=0;e<2;e++)brick(level(p+side*(s*.17f)+Y*(-.24f+.07f*k)+u*((e-.5f)*.12f),some(-.2f,.2f)+(k&1?PI/2:0)),false);
     spar(p-side*.42f-Y*.075f,p+side*.42f-Y*.075f,.12f,.07f);
   }
   for(int k=-1;k<=1;k++)for(int i=0;i<2;i++){
     V p=a+u*(n*(i*.5f)-(i?.12f:.05f))+side*(k*.235f),q=a+u*(n*(.5f+.5f*i)+some(-.05f,.15f))+side*(k*.235f+some(-.03f,.03f));
     if(k==1&&i==1)q=mix(p,q,.42f)-Y*.16f;
     spar(p-Y*.02f,q-Y*.02f-Y*(i?.012f:0),some(.19f,.225f),.036f,DEEP_TIMBER,k==1&&i==1?1.2f:.25f);
   }
 }
 void leftBehind(){
   auto rest=[&](float x,float z,float yaw){return level(v(x,ground+fmaxf(bed(x,z),waterline-.04f),z),yaw);};
   trunkCase(rest(3.45f,-32.6f,.4f).moved(0,.13f,0),v(.72f,.24f,.46f));
   trunkCase(rest(3.5f,-32.5f,-.2f).moved(0,.36f,0).tilted(Z,.05f),v(.6f,.2f,.4f));
   trunkCase(rest(3.05f,-31.7f,1.2f).moved(0,.2f,0).tilted(X,.9f),v(.56f,.18f,.38f));
   cloth(rest(2.75f,-31.4f,.3f).moved(0,.03f,0),.7f,.55f,.14f,0,.2f);cloth(rest(3.2f,-31.1f,1.f).moved(0,.03f,0),.5f,.6f,.12f,0,.2f);
   pram(rest(-2.35f,-28.1f,2.5f).moved(0,.03f,0).tilted(Z,.12f));
   bedstead(rest(-4.f,-35.3f,.14f).moved(.1f,.12f,0).tilted(Z,-1.02f));
   table(rest(4.15f,-46.4f,.3f).moved(0,.28f,0).tilted(X,1.45f),5);
   chair(rest(-3.55f,-48.2f,.8f));chair(rest(3.5f,-34.2f,2.f).moved(0,.24f,0).tilted(Z,1.4f));
   chair(level(v(1.35f,ground-.02f,-33.1f),2.6f).tilted(X,.12f).tilted(Z,-.55f));
   bucket(rest(-3.6f,-29.f,0),.16f);bucket(rest(-3.25f,-29.35f,1),.14f);bucket(rest(3.4f,-28.6f,1).moved(0,.12f,0).tilted(X,1.5f),.16f);
   cask(rest(-3.75f,-33.2f,.2f),.29f,.82f,0,true);cask(rest(-4.25f,-32.6f,1.f),.29f,.82f,0,false);cask(rest(-3.35f,-34.4f,.4f).moved(0,.27f,-.4f).tilted(X,PI/2),.28f,.8f,0,true);
   cask(rest(-7.6f,3.2f,.4f),.31f,.86f,0x3c0u,false);cask(rest(-3.2f,3.9f,1.3f).moved(0,.26f,-.4f).tilted(X,PI/2-.06f),.29f,.82f,0,false);
   cask(rest(6.9f,-1.9f,.3f),.3f,.84f,0,true);cask(rest(7.3f,-1.2f,.3f),.3f,.84f,0x00eu,false);
   for(float z:{-46.8f,-34.9f,-21.4f,-19.2f}){V p=v(z<-30?-4.f:3.7f,0,z);p.y=ground+bed(p.x,p.z);for(int k=0;k<3;k++)bottle(level(p+v(some(-.2f,.2f),0,some(-.2f,.2f)),0),.27f);}
 }
 void furnish(){
   for(int i=0;i<5;i++)crate(level(v(some(3.1f,3.6f),ground+(i==4?.75f:.27f),i==4?-48.4f:-50.4f+1.f*i+some(-.2f,.2f)),some(-.3f,.3f)),v(some(.5f,.8f),some(.4f,.55f),some(.5f,.8f)),i==2);
   crate(level(v(4.45f,ground+.3f,-39.7f),.3f),v(.8f,.5f,.6f),false);
   crate(level(v(4.7f,ground+.4f,-42.3f),-.2f),v(.9f,.7f,.8f),true);
   crate(level(v(4.35f,ground+.72f,-39.75f),.8f),v(.5f,.34f,.42f),true);
   drumCan(v(3.3f,ground,-53.f),.3f,.88f,0,false);
   drumCan(v(2.75f,ground+.28f,-53.9f),.3f,.88f,PI/2-.04f,false);
   V b=barrel();
   drumCan(v(b.x,ground+.02f,b.z),.31f,.92f,.03f,true,9);
   for(int i=0;i<9;i++)spar(v(b.x+some(-.2f,.2f),ground+.6f,b.z+some(-.2f,.2f)),v(b.x+some(-.33f,.33f),ground+some(.98f,1.16f),b.z+some(-.33f,.33f)),some(.03f,.06f),some(.03f,.05f),DEEP_TIMBER,.6f);
   for(int i=0;i<9;i++){V p=v(some(2.7f,4.3f),ground+.1f,some(-42.9f,-39.7f));if(trodden(p.x,p.z)<.05f)continue;Frame f=strewn(p,some(0,.12f));float n=some(.12f,.36f);spar(f.at(-n,0,0),f.at(n,0,0),some(.04f,.09f),some(.03f,.06f));}
   for(int i=0;i<6;i++)drumCan(v(some(3.55f,3.85f),ground+.1f,-27+1.4f*i),.29f,.86f,some(-.05f,.05f),i%3==0);
   drumCan(v(3.2f,ground+.36f,-18.9f),.29f,.86f,PI/2-.02f,true);
 }

 void hung(V a,V along,float w,float h){
   float pick=d(),key=some(0,30),swing=some(-.12f,.12f);
   m.seed=some(0,.86f);
   V out=unit(cross(along,Y));
   int kind=w>.85f||pick<.4f?0:pick<.66f?1:pick<.85f?2:3;
   auto fold=[&](float u,float s){
     return .055f*(.25f+s)*(sinf(11*u*w/.7f+key+1.4f*s)+.5f*sinf(23*u*w/.7f+2*key))+swing*s*s*h+.03f*(field(5*u+key,5*s,111)-.5f);
   };
   auto place=[&](float x,float y,float u,float s){return a+along*x-Y*(y+(kind==0?.05f*w*4*u*(1-u)*(1-s):0))+out*fold(u,s);};
   if(kind==0){
     constexpr int n=12,k=10;
     float bite=some(.1f,.9f),deep=some(0,.5f);
     auto p=[&](int i,int j){
       float u=float(i)/n,s=float(j)/k,edge=1-deep*expf(-powf((u-bite)/.16f,2))-.08f*field(u*9+key,2,112);
       return place(w*(u+.05f*s*sinf(key+4*u)),h*s*edge,u,s);
     };
     skin(n,k,DEEP_RAG,p,[&](int i,int j){return !(j>1&&field(i*.72f+key,j*.72f,113)<.12f);});
   }else if(kind==1){
     auto torso=[&](int i,int j){float u=i/8.f,s=j/8.f;return place(w*(.18f+.64f*u)+.04f*w*s*(u-.5f),.74f*h*s+.05f*h*(j==0?sinf(PI*u):0),u,s);};
     skin(8,8,DEEP_RAG,torso,[&](int i,int j){return !(j>4&&field(i*.8f+key,j*.8f,114)<.13f);});
     for(int e:{0,1}){
       float x=e?.82f*w:.18f*w,s0=e?1.f:-1.f,len0=some(.5f,.66f)*h;
       auto sleeve=[&](int i,int j){float u=i/3.f,s=j/6.f;return a+along*(x+s0*(.17f*w*sat(2.5f*s)*(.55f+.45f*u)+.02f*w)-s0*.12f*w*(1-u)*(s<.2f?1.f:.55f))-Y*(len0*s+.02f*h*u)+out*(.05f*sinf(4*u+key+3*s)+swing*s*s*h*.8f);};
       skin(3,6,DEEP_RAG,sleeve,[](int,int){return true;});
     }
   }else if(kind==2){
     for(int e:{0,1}){
       float x=e?.5f*w:.12f*w,full=h*(e?1.f:some(.6f,1));
       auto leg=[&](int i,int j){float u=i/5.f,s=j/9.f;return place(x+.36f*w*(u*(1-.16f*s)+.08f*s+(e?.05f:-.05f)*s),full*s,u+.4f*e,s);};
       skin(5,9,DEEP_RAG,leg,[&](int i,int j){return !(j==8&&field(i+key,e*3.f,115)<.4f);});
     }
   }else for(int e=0;e<3;e++){
     float x=w*(.08f+.32f*e),n=h*some(.4f,1);
     auto strip=[&](int i,int j){float u=i/2.f,s=j/8.f;return place(x+.22f*w*u*(1-.3f*s)+.05f*sinf(4*s+e+key),n*s,.3f*e+.1f*u,s);};
     skin(2,8,DEEP_RAG,strip,[](int,int){return true;});
   }
   for(float u:{.04f,.5f,.96f}){V p=a+along*(kind==1?w*(.18f+.64f*u):w*u);Frame f=facing(p+Y*.012f,out);m.seed=.5f;block(f,rgb(0),v(.014f,.075f,.03f),DEEP_TIMBER);}
 }
 void insulated(V a,V b,float sag,float r){
   float full=len(b-a);
   for(float s:{.45f,full-.85f}){
     float t=s/full,e=(s+.34f)/full;
     insulator(mix(a,b,t)-Y*(4*sag*t*(1-t)),mix(a,b,e)-Y*(4*sag*e*(1-e)),.05f+r);
   }
   if(d()<.5f){
     float t=some(.2f,.8f);
     V p=mix(a,b,t)-Y*(4*sag*t*(1-t));
     dangle(p,some(.5f,2.4f),some(.1f,.6f),.8f*r);
   }
 }
 void corrugated(const Frame& f,float w,float h,int waves,float key){
   int n=waves*6;
   constexpr int k=9;
   auto p=[&](int i,int j){
     float u=float(i)/n-.5f,s=float(j)/k-.5f,corner=ease(.18f,.5f,u)*ease(.2f,.5f,s),low=ease(-.3f,-.5f,s)*ease(-.1f,-.5f,u);
     float flute=.27f*w/waves*sinf(2*PI*waves*u)*(1-.55f*corner),bow=.07f*(field(3*u+key,3*s,121)-.5f);
     return f.at(w*u-.07f*corner,h*s-.1f*corner+.05f*h*ease(.42f,.5f,fabsf(s))*(field(9*u+key,s>0?1.f:2.f,122)-.5f),flute+bow-.34f*corner*corner+.2f*low*low);
   };
   skin(n,k,DEEP_SHEET,p,[&](int i,int j){return !(j==0&&field(i*.23f+key,3,123)<.3f)&&!(j==k-1&&field(i*.19f+key,5,123)<.24f)&&!(j>1&&j<4&&i>n*.62f&&i<n*.7f);},.006f);
   for(int c=0;c<waves;c+=3)for(float s:{-.36f,.34f}){float u=(c+.25f)/waves-.5f;V q=f.at(w*u,h*s,.033f+.07f*(field(3*u+key,3*s,121)-.5f));bolt(q,f.z,.016f,.01f);}
 }
 void pole(V foot,float yaw,float lean,float high){
   Frame f=level(foot,yaw).tilted(Z,lean);
   m.seed=.45f;
   V last=f.o;
   for(int k=1;k<=5;k++){V p=f.at(.03f*sinf(2.f*k),high*k/5,0);hose(last,p,.15f-.012f*(k-1),.15f-.012f*k,DEEP_TIMBER,10);last=p;}
   bolt(f.at(0,high-.02f,0),f.y,.09f,.05f,DEEP_TIMBER);
   for(float y:{high-.35f,high-1.05f}){
     bool cracked=y<high-.7f;
     Frame g=f.moved(0,y,.13f).tilted(Z,cracked?.3f:.03f);
     spar(g.at(-1.f,0,0),g.at(cracked?.5f:1.f,0,0),.09f,.11f,DEEP_TIMBER,cracked?1:.1f);
     for(int s:{-1,1}){m.seed=.3f;bar(g.at(s*.45f,-.04f,.03f),f.at(0,y-.45f,.13f),.03f,DEEP_IRON);}
     for(float x:{-.9f,-.5f,.4f,.88f}){
       if(cracked&&x>.45f)continue;
       hose(g.at(x,.05f,0),g.at(x,.16f,0),.011f,.011f,DEEP_IRON);insulator(g.at(x,.13f,0),g.at(x,.31f,0),.05f);
       dangle(g.at(x,.2f,.05f),some(1.2f,4.2f),some(.2f,1.1f),.011f);
     }
   }
   for(int k=0;k<9;k++){m.seed=.3f;float y=1.8f+.42f*k;V p=f.at(k&1?.13f:-.13f,y,0);hose(p,p+f.x*(k&1?.17f:-.17f),.011f,.011f,DEEP_IRON);}
   lathe(f.moved(0,1.4f,0),{{.152f,0},{.16f,0},{.16f,.05f},{.152f,.05f}},10,DEEP_IRON);
 }
};
}
