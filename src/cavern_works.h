#pragma once
#include "cavern_ward.h"

namespace cavern {
struct Site{float x,z,yaw,hx,hz;};
enum Landmark{GASWORKS,DOME,FACTORY,ARENA,COOLERS,LANDMARKS};
inline Site siteAt(int i){
 auto cell=[](float turn,float r,float hx,float hz){V p=radial(turn,r);return Site{p.x,p.z,turn,hx,hz};};
 switch(i){
 case GASWORKS:return cell(avenueTurn+2*PI*15.5f/24,basin+1.5f*ringPitch,28,32);
 case DOME:return cell(avenueTurn+2*PI*8.5f/12,basin+.5f*ringPitch,32,32);
 case FACTORY:return {factoryX,factoryZ,atan2f(factorySin,factoryCos),33,24};
 case ARENA:return cell(avenueTurn+2*PI*7.5f/12,basin+.5f*ringPitch,37,32);
 default:return cell(avenueTurn+2*PI*16.5f/48,basin+4.5f*ringPitch,24,32);
 }
}
inline float siteGap(float x,float z){
 float best=1e9f;
 for(int i=0;i<LANDMARKS;i++){
   Site s=siteAt(i);
   float dx=x-s.x,dz=z-s.z;
   best=fminf(best,fmaxf(fabsf(dx*cosf(s.yaw)-dz*sinf(s.yaw))-s.hx,fabsf(dx*sinf(s.yaw)+dz*cosf(s.yaw))-s.hz));
 }
 return best;
}
struct Works : Ward{
 using Ward::Ward;
 static V round(const Frame& f,float a,float r,float y){return f.at(cosf(a)*r,y,sinf(a)*r);}
 void plinth(const Frame& f,float hx,float hz){flat(f,0,.5f,0,2*hx,2*hz,STONE,.04f,.22f);}
 void hoop(const Frame& f,float r,float y,float thick,int n,int from=0,int to=1000){
   for(int k=from;k<std::min(n,to);k++)strut(round(f,2*PI*k/n,r,y),round(f,2*PI*(k+1)/n,r,y),thick,.1f,.6f);
 }
 void holder(const Frame& f,float r,float high,float bell,int standing){
   constexpr int n=16;
   for(int k=0;k<n;k++){
     float a=2*PI*k/n;
     bool up=k<standing;
     V foot=round(f,a,r+1.4f,0),top=up?round(f,a,r+1.4f,high):round(f,a,r+some(-6,1),high*some(.2f,.6f));
     strut(foot,top,1.1f,.05f,.45f);
     if(!up)continue;
     if(k+1<standing||standing==n)for(int t=1;t<3;t++){float y=high*t/3,b=a+2*PI/n;strut(round(f,a,r+1.4f,y-high/3),round(f,b,r+1.4f,y),.35f,0,.5f);strut(round(f,b,r+1.4f,y-high/3),round(f,a,r+1.4f,y),.35f,0,.5f);}
   }
   for(int t=1;t<4;t++)hoop(f,r+1.4f,high*t/3,t==3?1.3f:.8f,n,0,standing==n?n:standing-1);
   cut(STONE,.1f,.4f);
   for(int k=0;k<32;k++){
     V a=round(f,PI*k/16,r+.7f,1.8f),b=round(f,PI*(k+1)/16,r+.7f,1.8f),c=round(f,PI*k/16,r-.6f,1.8f),e=round(f,PI*(k+1)/16,r-.6f,1.8f);
     m.quad(a,b,e,c,CAVERN_MASS);m.quad(a,b,b-Y*7,a-Y*7,CAVERN_MASS);m.quad(c,e,e-Y*9,c-Y*9,CAVERN_MASS);
   }
   if(bell<=0){
     cut(HOLLOW,0,.3f);
     for(int k=0;k<24;k++)m.tri(f.at(0,-2,0),round(f,PI*k/12,r-.5f,-2),round(f,PI*(k+1)/12,r-.5f,-2),CAVERN_MASS);
     for(int k=0;k<9;k++){V p=round(f,some(0,2*PI),r*some(.1f,.8f),-1.6f);Frame q=level(p,some(0,3)).tilted(X,some(-.5f,.5f)).tilted(Z,some(-.4f,.4f));crate(q,rgb(0),v(some(3,8),.4f,some(3,9)),STEEL,.05f,.5f);}
     return;
   }
   column(f.at(0,-3,0),f.at(0,bell,0),r-1.4f,r-1.4f,STEEL,36,.12f,.3f);
   column(f.at(0,.52f*bell,0),f.at(0,.52f*bell+1,0),r-1,r-1,STEEL,36,0,.2f);
   constexpr int wedges=24;
   int hurt=d.choose(wedges);
   for(int k=0;k<wedges;k++){
     bool torn=(k-hurt+wedges)%wedges<4;
     float a=2*PI*k/wedges,b=2*PI*(k+1)/wedges,rim=r-1.4f;
     cut(torn?HOLLOW:STEEL,torn?0:k%3?.16f:.05f,torn?.3f:k%3?.3f:.14f);
     m.quad(round(f,a,rim,bell+.1f),round(f,b,rim,bell+.1f),round(f,b,.45f*rim,bell+2.6f),round(f,a,.45f*rim,bell+2.6f),CAVERN_MASS);
     cut(STEEL,.16f,.34f);m.tri(round(f,a,.45f*rim,bell+2.6f),round(f,b,.45f*rim,bell+2.6f),f.at(0,bell+3.4f,0),CAVERN_MASS);
     if(k%3==0)strut(round(f,a,rim,bell+.3f),f.at(0,bell+3.6f,0),.5f,0,.3f);
   }
 }
 void gasworks(const Frame& site){
   Frame f=site.moved(-2.5f,0,0);
   plinth(f,17,30);
   holder(f.moved(3,0,11),18.5f,33,12,16);
   holder(f.moved(-9.4f,0,-19),7.6f,21,16,16);
   holder(f.moved(9.4f,0,-19.5f),7.6f,20,0,9);
   chimney(f.at(-16.5f,0,-3.4f),52,2.1f);
   for(int k=0;k<3;k++){V p=f.at(-19.8f,0,7+4.6f*k);column(p,p+Y*9,1.5f,1.5f,STEEL,8,.1f,.5f);column(p+Y*9,p+Y*10.4f,1.6f,.3f,STEEL,8,.1f,.5f);}
   conduit(f.at(-17.4f,5.4f,20),f.at(-17.4f,5.4f,1),.6f,7);conduit(f.at(-13,5.4f,-9),f.at(16,5.4f,-9.6f),.8f,7);
   for(int k=0;k<5;k++)strut(f.at(-12+6.6f*k,0,-9.3f),f.at(-12+6.6f*k,5,-9.3f),.4f);
   heap(f,17,-7,3,3,12);
 }
 void terraceRing(const Frame& f,float r,float y,int n){
   cut(STONE,.1f,.3f);
   for(int k=0;k<n;k++){V a=round(f,2*PI*k/n,r,y),b=round(f,2*PI*(k+1)/n,r,y);m.tri(f.at(0,y,0),a,b,CAVERN_MASS);m.quad(a,b,b-Y*1.2f,a-Y*1.2f,CAVERN_MASS);}
 }
 void dome(const Frame& f){
   constexpr int sides=24,rows=7;
   constexpr float r=25,drum=17,brow=drum+1.6f;
   for(int k=0;k<3;k++)terraceRing(f,31-1.4f*k,.7f+.5f*k,sides);
   column(f.at(0,-4,0),f.at(0,6.5f,0),r+2.6f,r+2.2f,STONE,sides,.1f,.35f);
   for(int k=0;k<sides;k++){
     float a=2*PI*k/sides,b=2*PI*(k+1)/sides;
     m.seed=keyed(ROCK,.3f);
     m.quad(round(f,a,r,6),round(f,b,r,6),round(f,b,r,drum),round(f,a,r,drum),CAVERN_WALL);
     Frame q=level(round(f,a,r+.7f,0),0);
     q.z=unit(round(f,a,1,0)-f.at(0,0,0));q.x=cross(Y,q.z);
     crate(q,v(0,6+.5f*(drum-6),.1f),v(1.5f,drum-6,2),STONE,.12f,.5f);
   }
   cut(STONE,.15f,.5f);
   for(int k=0;k<sides;k++){
     V a=round(f,2*PI*k/sides,r+2.4f,drum),b=round(f,2*PI*(k+1)/sides,r+2.4f,drum),c=round(f,2*PI*k/sides,r-1.6f,drum+1.6f),e=round(f,2*PI*(k+1)/sides,r-1.6f,drum+1.6f);
     m.quad(a,b,b+Y*1.6f,a+Y*1.6f,CAVERN_MASS);m.quad(a+Y*1.6f,b+Y*1.6f,e,c,CAVERN_MASS);
   }
   auto at=[&](int i,int k,float grown){float t=.5f*PI*.9f*k/rows;return round(f,2*PI*i/sides,(r-1+grown)*cosf(t),brow+(1.02f*r+grown)*sinf(t));};
   auto torn=[&](int i,int k){float side=fabsf(fmodf(i+9.5f,float(sides))-12);return side+1.15f*fabsf(k-3.6f)<4.6f+1.5f*rnd(U(i)*77u+U(k)*131u);};
   for(int i=0;i<sides;i++)for(int k=0;k<rows;k++){
     if(torn(i,k)){if(chance(.35f)){V p=at(i,k,0);strut(p,mix(p,at(i+1,k+1,0),some(.4f,.9f))-Y*some(0,1.4f),.3f);}continue;}
     cut(STEEL,k%2?.1f:.2f,k%2?.24f:.36f);
     m.quad(at(i,k,0),at(i+1,k,0),at(i+1,k+1,0),at(i,k+1,0),CAVERN_MASS);
   }
   for(int i=0;i<sides;i+=2)for(int k=0;k<rows;k++)if(!(torn(i,k)&&chance(.3f)))strut(at(i,k,.25f),at(i,k+1,.25f),.75f,.05f,.4f);
   for(int k=1;k<=rows;k+=2)for(int i=0;i<sides;i++)strut(at(i,k,.1f),at(i+1,k,.1f),k==rows?1.1f:.5f,.05f,.4f);
   float top=brow+1.02f*r*sinf(.45f*PI);
   for(int k=0;k<8;k++)if(k!=2&&k!=3)strut(round(f,PI*k/4,3.6f,top),round(f,PI*k/4,3.2f,top+6),.7f,.1f,.5f);
   frustum(Frame{f.at(.7f,0,0),f.x,f.y,f.z}.tilted(X,.09f),top+6,top+10,3.8f,3.8f,.3f,.3f,STEEL,.05f,.3f);
   flat(f,0,2.4f,0,40,40,STONE,.2f,.5f);
   heap(f,4,6,11,5,38);
   Frame door=f.moved(0,0,r+1);
   for(int k=0;k<6;k++){float x=-11.5f+4.6f*k;if(k==4){column(door.at(x,2,4.4f),door.at(x,7,4.4f),.95f,.85f,STONE,9,.2f,.5f);continue;}column(door.at(x,2,4.4f),door.at(x,11.5f,4.4f),.95f,.78f,STONE,9,.2f,.5f);crate(door,v(x,11.8f,4.4f),v(2.3f,.7f,2.3f),STONE,.2f,.5f);}
   crate(door,v(-3,13,2.4f),v(20,1.9f,6.4f),STONE,.15f,.45f);crate(door.moved(10,3.2f,7).tilted(Z,.34f),rgb(0),v(8,1.8f,5),STONE,.15f,.45f);
   cut(STONE,.2f,.45f);m.tri(door.at(-13,14,5.6f),door.at(7,14,5.6f),door.at(-3,18.4f,5.6f),CAVERN_MASS);
 }
 void stack(const Frame& f,const Stack& s){
   constexpr int n=16;
   constexpr float brick=.6f,flue=7;
   float base=.09f*s.high,torn=some(0,2*PI),tops[n],soot[n];
   auto wide=[&](float y){return s.r*mix(1.f,s.taper,y/s.high);};
   for(int i=0;i<n;i++){
     float side=.5f+.5f*cosf(2*PI*i/n-torn);
     tops[i]=s.high-(s.lost>0?s.lost*side*side+(chance(.4f)?some(3,7):some(0,1.4f)):0);
     soot[i]=tops[i]-s.high*some(.06f,.2f);
   }
   column(f.at(0,-4,0),f.at(0,base,0),1.5f*s.r,1.3f*s.r,STONE,8,.1f,.3f);
   m.seed=keyed(STONE,some(.14f,.26f));
   U shaft=m.seed;
   for(int i=0;i<n;i++){
     int j=(i+1)%n;
     float a=2*PI*i/n,b=2*PI*(i+1)/n;
     auto skin=[&](float ya,float yb,float in){return std::pair<V,V>{round(f,a,wide(ya)-in,ya),round(f,b,wide(yb)-in,yb)};};
     auto foot=skin(0,0,0),dirt=skin(soot[i],soot[j],0),rim=skin(tops[i],tops[j],0),lip=skin(tops[i],tops[j],brick),deep=skin(tops[i]-flue,tops[j]-flue,brick);
     m.seed=shaft;m.quad(foot.first,foot.second,dirt.second,dirt.first,CAVERN_MASS);
     m.seed=keyed(HOLLOW,.4f);
     m.quad(dirt.first,dirt.second,rim.second,rim.first,CAVERN_MASS);
     m.quad(lip.first,lip.second,deep.second,deep.first,CAVERN_MASS);
     m.tri(deep.first,deep.second,f.at(0,s.high-s.lost-flue,0),CAVERN_MASS);
     m.seed=shaft;m.quad(rim.first,rim.second,lip.second,lip.first,CAVERN_MASS);
   }
   float whole=s.high-s.lost;
   for(int k=1;k<=s.bands;k++){float y=mix(base,whole-3,float(k)/s.bands);for(int i=0;i<n;i++){V a=round(f,2*PI*i/n,wide(y)+.25f,y),b=round(f,2*PI*(i+1)/n,wide(y)+.25f,y);cut(STEEL,0,.2f);m.quad(a,b,b+Y*.9f,a+Y*.9f,CAVERN_MASS);m.quad(a+Y*.9f,b+Y*.9f,round(f,2*PI*(i+1)/n,wide(y),y+.9f),round(f,2*PI*i/n,wide(y),y+.9f),CAVERN_MASS);}}
   if(s.lost<=0)for(int t=0;t<2;t++)hoop(f,wide(s.high)+.35f+.3f*t,s.high-2.2f+1.6f*t,1.1f,n);
   if(!s.ladder)return;
   constexpr float reach=1.3f,step=3.6f;
   auto rail=[&](float y,float out,float z){return f.at(wide(y)+out,y,z);};
   for(int side:{-1,1})strut(rail(base,reach,.5f*side),rail(s.high,reach,.5f*side),.3f,0,.4f);
   for(float y=base+2;y<s.high-1;y+=step)strut(rail(y,0,0),rail(y,reach,0),.3f,0,.4f);
   float deck=.72f*s.high;
   for(int t=0;t<2;t++)hoop(f,wide(deck)+1.5f,deck+1.4f*t,t?.3f:.6f,n);
   for(int k=0;k<8;k++)strut(round(f,PI*k/4,wide(deck-2),deck-2),round(f,PI*k/4,wide(deck)+1.5f,deck),.35f,0,.4f);
 }
 void factory(const Frame& f){
   plinth(f,33,24);
   sawtooth(f.moved(-31,0,22),46,25,12,.2f);
   Frame boiler=f.moved(-4,0,-4);
   shell(boiler,27,14,25);leads(boiler,27,14,25);front(boiler,27,25);
   for(int k=0;k<4;k++)crate(boiler,v(3.4f+6.8f*k,27.2f,-7),v(3,4,7.5f),STEEL,0,.3f);
   for(const Stack& s:{wideStack,tornStack,lowStack,bandedStack}){Frame foot=f.moved(s.along,0,s.back);stack(foot,s);conduit(foot.at(0,9,0),foot.at(0,9,-2.5f-s.back),1.1f,6);}
   column(f.at(-14.5f,2.2f,-20.8f),f.at(-26,1.7f,-21.4f),2.3f,2.1f,STONE,12,.08f,.2f);
   conduit(f.at(-29,12,-6.5f),f.at(-4,12,-6.5f),1.4f,8);
   truss(f.at(26,4,19),f.at(26,28,-6),3.2f,3,8,.45f);
   strut(f.at(26,0,9),f.at(26,13,9),.9f);strut(f.at(26,0,0),f.at(26,21,0),.9f);
   for(int k=0;k<2;k++){Frame h=f.moved(26,0,-11-5.4f*k);frustum(h,5,9,1,1,2.5f,2.5f,STEEL,.05f,.4f);crate(h,v(0,12,0),v(5,6,4.8f),STEEL,.05f,.4f);for(int c=0;c<4;c++)strut(h.at(c%2?2.1f:-2.1f,0,c<2?2.1f:-2.1f),h.at(c%2?2.1f:-2.1f,9,c<2?2.1f:-2.1f),.4f);}
   heap(f,21,15,5,5,18);heap(f,-27,-6,4,2.6f,10);
 }
 void arena(const Frame& site){
   Frame f=site.moved(-3,0,0);
   constexpr int parts=36,steps=5;
   constexpr float outX=34,outZ=30.5f,inX=19,inZ=13.5f,high=15;
   plinth(f,27,26);
   auto at=[&](int i,float t,float y){float a=2*PI*i/parts;return f.at(cosf(a)*mix(inX,outX,t),y,sinf(a)*mix(inZ,outZ,t));};
   auto left=[&](int i){float a=2*PI*(i%parts)/parts;return sat(1.05f-1.25f*expf(-3.4f*(a-1.05f)*(a-1.05f))-.85f*expf(-7*(a-4.1f)*(a-4.1f)));};
   flat(f,0,1.9f,0,2*inX+4,2*inZ+4,ROCK,.02f,.2f);
   for(int i=0;i<parts;i++){
     float keep=left(i);
     int whole=int(steps*keep+.5f);
     bool aisle=i%6==0;
     for(int k=0;k<steps;k++){
       float t0=float(k)/steps,t1=float(k+1)/steps,y=2.4f+(high-3)*(k+1)/steps;
       if(k>=whole){if(chance(.5f))lump(at(i,.5f*(t0+t1),1.2f+some(0,2.4f)*keep),some(2,5),STONE,.1f,.5f);continue;}
       cut(STONE,aisle?0:k%2?.16f:.26f,aisle?.06f:k%2?.24f:.4f);
       m.quad(at(i,t0,y),at(i+1,t0,y),at(i+1,t1,y),at(i,t1,y),CAVERN_MASS);
       cut(STONE,0,.12f);
       m.quad(at(i,t0,y),at(i+1,t0,y),at(i+1,t0,y-(high-3)/steps-.1f),at(i,t0,y-(high-3)/steps-.1f),CAVERN_MASS);
     }
     float wall=whole==steps?high+6*sat(4*keep-3)+(chance(.2f)?-some(1,4):0):high*keep*some(.6f,1);
     V a=at(i,1,0),b=at(i+1,1,0),along=unit(b-a),mid=(a+b)*.5f,out=unit(cross(Y,along));
     Frame q{mid,along,Y,dot(out,mid-f.o)<0?-out:out};
     float w=len(b-a);
     for(int s:{-1,1})crate(q,v(s*.42f*w,.5f*wall,0),v(.2f*w,wall,1.8f),STONE,.12f,.46f);
     for(float y=7;y<wall;y+=7)crate(q,v(0,y,0),v(w,1.5f,1.6f),STONE,.12f,.46f);
     if(whole==steps&&wall>high+4)crate(q,v(0,wall,0),v(w,.9f,2.4f),STONE,.2f,.5f);
   }
   for(int k=0;k<2;k++){float x=-12+13.f*k;building(f.moved(x,1.9f,some(0,5)),some(7,10),7,5.4f,.4f);}
   heap(f,17,22,7,4,18);heap(f,-19,-19,6,3.4f,14);
   for(int k=0;k<4;k++){V p=f.at(k%2?25.f:-25.f,0,k<2?25.f:-25.f);if(k==1)continue;mast(p,34,3.4f,6,.4f);crate(level(p+Y*35.5f,f.z.x>0?.4f:-.4f),rgb(0),v(9,4.6f,1),STEEL,0,.3f);}
 }
 void cooler(const Frame& f,float r,float high,int torn){
   constexpr int n=28,rows=8;
   auto at=[&](int i,int k,float grown){float t=float(k)/rows,u=t-.72f;return round(f,2*PI*i/n,(r+grown)*(.6f+.78f*u*u),5+high*t);};
   for(int i=0;i<n;i++){
     int lost=torn?std::max(0,torn-abs(i-9)+int(some(0,1.8f))):0;
     strut(round(f,2*PI*i/n,r*1.05f,0),at(i,0,0),.6f,.1f,.5f);strut(round(f,2*PI*(i+1)/n,r*1.05f,0),at(i,0,0),.6f,.1f,.5f);
     for(int k=0;k<rows-lost;k++){
       cut(STONE,i%7==3?0:.14f,i%7==3?.1f:.32f);
       m.quad(at(i,k,0),at(i+1,k,0),at(i+1,k+1,0),at(i,k+1,0),CAVERN_MASS);
     }
     if(!lost)strut(at(i,rows,.1f),at(i+1,rows,.1f),1,.2f,.5f);
   }
   flat(f,0,.8f,0,1.7f*r,1.7f*r,HOLLOW,0,.3f);
 }
 void coolers(const Frame& f){
   plinth(f.moved(6,0,0),17,32);
   cooler(f.moved(6,0,-14.5f),16.5f,46,0);cooler(f.moved(6.5f,0,17),14.5f,41,6);
   heap(f,18,14,6,4,16);
 }
 void raise(int which){
   Site s=siteAt(which);
   Frame f=level(v(s.x,floorAt(s.x,s.z)-.3f,s.z),s.yaw);
   d.s=hash32(U(which)*6133u+577u);
   switch(which){
   case GASWORKS:gasworks(f);break;
   case DOME:dome(f);break;
   case FACTORY:factory(f);break;
   case ARENA:arena(f);break;
   default:coolers(f);
   }
 }
};
}
