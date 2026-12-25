#pragma once
#include "cavern_river.h"
#include "cavern_works.h"

namespace cavern {
namespace skyway{
struct Route{int points;float at[24][3];float pace,gap,sway;bool twoWay;const char* name;};
#include "cavern_lanes.h"
}
inline float headroom(float x,float z,float wide){
 constexpr float craft=17,side=11,bend=14,wander=20;
 float top=lid;
 for(const skyway::Route& r:skyway::routes)for(int i=0;i+1<r.points;i++){
   const float *a=r.at[i],*b=r.at[i+1];
   float ex=b[0]-a[0],ez=b[2]-a[2],t=sat(((x-a[0])*ex+(z-a[2])*ez)/(ex*ex+ez*ez));
   if(hypotf(x-a[0]-ex*t,z-a[2]-ez*t)<wide+craft+side+bend+r.sway)top=fminf(top,mix(a[1],b[1],t)-craft-wander);
 }
 return top;
}
struct Lot{Frame f;float hx,hz;};
struct Quarter : Works{
 using Works::Works;
 std::vector<Lot> lots;
 void shaft(V c,float hx,float hz,float high,float yaw=0){
   Plan p{c,yaw,hx,hz,4};
   stage(p,-6,high,some(0,1),.3f);
   deck(p,.35f,high+.5f,1.1f,chance(.5f)?STEEL:STONE);
 }
 void crownOf(V top,float wide,float high,int masts){
   for(int i=0;i<masts;i++){
     V foot=top+v(wide*some(-.6f,.6f),0,wide*some(-.6f,.6f));
     float h=high*some(.35f,1),r=some(.5f,1.1f);
     column(foot,foot+Y*(.45f*h),r*1.6f,r*1.3f,STEEL,6,0,.5f);column(foot+Y*(.45f*h),foot+Y*h,.6f*r,.12f*r,STEEL,4,0,.5f);
     if(i==0&&fmodf(7.3f*h,1)<.22f)glowAt(foot+Y*(h+.6f),1.2f,WARNING);
   }
 }
 void bundled(V c,float wide,float high,float yaw){
   Frame f=level(c,yaw);
   Plan p{c,yaw,.62f*wide,.56f*wide,4};
   float y=-6,top=high*.9f;
   int stages=3+d.choose(2);
   for(int i=0;i<stages;i++){
     float to=i==stages-1?top:mix(-6.f,top,(i+some(.75f,1))/stages);
     stage(p,y,to,some(0,1),.1f);deck(p,some(.8f,2.2f),to+.6f,some(1.4f,2.6f),chance(.5f)?STEEL:STONE,0,.7f);
     if(chance(.6f))deckLamps(p,1.3f,to-1.4f,some(3,6),.75f,chance(.6f)?FROST:BULB);
     y=to;p.hx*=some(.8f,.92f);p.hz*=some(.8f,.92f);
   }
   int around=7+d.choose(4);
   for(int i=0;i<around;i++){
     float a=2*PI*(i+some(-.2f,.2f))/around,r=wide*some(.55f,.74f),w=wide*some(.12f,.24f);
     V at=f.at(cosf(a)*r,0,sinf(a)*r);
     float h=high*(.38f+.62f*d());
     shaft(at,w,wide*some(.12f,.22f),h,yaw);
     if(care>0&&chance(.34f)){V edge=at+f.x*(1.06f*w*(cosf(a)>0?1.f:-1.f))-f.z*(.24f*wide);lampLine(edge+Y*(h*some(.1f,.5f)),edge+Y*(h*some(.75f,1)),some(3.4f,7),.8f,chance(.7f)?FROST:TUBE);}
     if(chance(.45f))crownOf(at+Y*h,.5f*w,high*some(.05f,.13f),1);
     if(chance(.5f*care))conduit(f.at(cosf(a)*(r+w+1),0,sinf(a)*(r+w+1)),f.at(cosf(a)*(r+w+1),h*some(.4f,.95f),sinf(a)*(r+w+1)),some(.5f,1.2f),11,6);
   }
   for(int k=0;k<4;k++){float at=high*some(.12f,.82f);deck({c,yaw,wide*some(.72f,.92f),wide*some(.7f,.86f),4},0,at,some(1.2f,3.4f),k%2?STEEL:STONE,0,.7f);}
   crownOf(c+Y*top,p.hx,high*.16f,3);
 }
 void slabs(V c,float wide,float high,float yaw){
   Frame f=level(c,yaw);
   int leaves=4;
   for(int i=0;i<leaves;i++){
     float x=wide*(-.72f+1.44f*(i+.5f)/leaves),h=high*(i==1?1.f:some(.56f,.93f));
     Plan p{f.at(x,0,wide*some(-.12f,.12f)),yaw,.72f*wide/leaves-.5f,wide*some(.62f,.9f),4};
     float knee=h*some(.5f,.78f);
     stage(p,-6,knee,some(0,1),.12f);deck(p,1.1f,knee+.6f,2,STEEL,0,.6f);if(chance(.7f))deckLamps(p,1.2f,knee-1.7f,some(3,6),.75f,chance(.6f)?FROST:BULB);
     p.hz*=some(.66f,.86f);stage(p,knee,h,some(0,1),.12f);deck(p,.7f,h+.6f,1.6f,STONE,0,.7f);
     crownOf(p.c+Y*h,.7f*p.hx,high*some(.06f,.15f),1+(i==1));
   }
   for(int k=0;k<3;k++)deck({c,yaw,.8f*wide,.93f*wide,4},0,high*some(.1f,.5f),some(1.6f,4),k%2?STONE:STEEL,0,.7f);
 }
 void drumTower(V c,float wide,float high,float yaw){
   float y=-6,r=.86f*wide;
   int parts=5+d.choose(3);
   for(int i=0;i<parts;i++){
     float to=high*.92f*(i+1)/parts;
     Plan p{c,yaw+.13f*i,r,r,12};
     stage(p,y,to,some(0,1),.16f);
     float eave=some(1.4f,5);
     deck(p,eave,to+.7f,some(1.6f,3.6f),i%2?STEEL:STONE,0,.7f);if(chance(.6f))deckLamps(p,eave-.4f,to-3.2f,some(3,6),.75f,chance(.6f)?FROST:BULB);
     y=to;r*=some(.84f,.99f);
   }
   for(int k=0;k<3;k++){float a=some(0,2*PI),h=high*some(.5f,.9f);shaft(c+v(cosf(a),0,sinf(a))*(.84f*wide),wide*.16f,wide*.16f,h,yaw);}
   crownOf(c+Y*y,.6f*r,high*.15f,4);
 }
 void keep(int kind,V c,float wide,float high,float yaw){
   if(kind==0)bundled(c,wide,high,yaw);else if(kind==1)drumTower(c,wide,high,yaw);else slabs(c,wide,high,yaw);
 }
 void pool(V p,float r,bool cold){
   constexpr float out[4]={0,.38f,.7f,1},level[3]={.9f,.42f,.12f};
   for(int ring=0;ring<3;ring++){
     m.seed=traced(POOL,(cold?.5f:0.f)+.499f*level[ring]);
     for(int k=0;k<8;k++){
       auto at=[&](int i,float o){float a=PI/4*i;return p+v(cosf(a)*r*o,0,sinf(a)*r*o);};
       if(ring)m.quad(at(k,out[ring]),at(k+1,out[ring]),at(k+1,out[ring+1]),at(k,out[ring+1]),CAVERN_LIFE);
       else m.tri(p,at(k,out[1]),at(k+1,out[1]),CAVERN_LIFE);
     }
   }
 }
 void yardLamp(V p,float side){
   bool cold=chance(.3f);
   strut(p,p+Y*6.4f,.3f,0,.4f);strut(p+Y*6.4f,p+v(0,6.8f,side*1.8f),.24f,0,.4f);
   if(chance(.18f))return;
   glowAt(p+v(0,6.5f,side*1.8f),.7f,cold?FROST:BULB);
   pool(p+v(0,.12f,side*1.8f),some(4.4f,6),cold);
 }
 void lamplit(const Frame& f,float x,float z,float side){
   V p=f.at(x,.5f,z);
   if(care>.2f&&alive(p.x,p.z)>.5f)yardLamp(p,f.z.z*side>0?1.f:-1.f);
 }
 void market(const Frame& f,float hx,float hz,float eave){
   float deep=fminf(20,hz*.8f);
   vault(f.moved(-hx,0,hz),2*hx*.72f,deep,8.5f);
   terrace(turned(f,PI).moved(-hx,0,hz),2*hx,10,eave,.2f);
   float z=.5f*(hz-deep-hz+10);
   flat(f,0,.7f,z,2*hx,2*hz-deep-10,STONE,.1f,.3f);
   for(int k=0;k<3;k++)crate(f,v(.3f*hx,.7f+.5f*k,z),v(9-2.4f*k,.6f,9-2.4f*k),STONE,.16f,.4f);
   column(f.at(.3f*hx,2,z),f.at(.3f*hx,9.5f,z),1,.8f,STONE,8,.2f,.5f);column(f.at(.3f*hx+2,1.4f,z+3),f.at(.3f*hx+8,1.1f,z+4.5f),.8f,.7f,STONE,8,.2f,.5f);
   for(int k=0;k<7;k++){Frame q=level(f.at(hx*some(-.9f,.9f),.7f,z+some(-4,4)),some(0,3));cut(chance(.5f)?STEEL:STONE,.05f,.4f);m.quad(q.at(-2,2.7f,-1.5f),q.at(2,2.4f,-1.5f),q.at(2,3,1.5f),q.at(-2,3.1f,1.5f),CAVERN_MASS);crate(q,v(0,.6f,0),v(3.4f,1.2f,2),STEEL,0,.3f);for(int s:{-1,1})strut(q.at(1.8f*s,0,-1.3f),q.at(1.8f*s,2.6f,-1.3f),.18f);}
   lamplit(f,-.4f*hx,z,1);
 }
 void works(const Frame& f,float hx,float hz,float eave){
   float deep=fminf(1.25f*hz,2*hz-13);
   sawtooth(f.moved(-hx,0,hz),2*hx*.8f,deep,some(8,11));
   chimney(f.at(.8f*hx,0,hz-6),some(34,58),2.2f,chance(.3f));
   terrace(turned(f,PI).moved(-hx,0,hz),1.2f*hx,9.5f,eave,.4f);
   for(int k=0;k<3;k++){float r=some(2,3.6f),h=some(5,9);V p=f.at(-.4f*hx-7.4f*k,0,-hz+6);if(k*7.4f>.5f*hx)break;column(p,p+Y*h,r,r,STEEL,care>.2f?12:7,.06f,.4f);column(p+Y*h,p+Y*(h+.8f),1.05f*r,.4f*r,STEEL,care>.2f?12:7,.1f,.5f);}
   if(care>.2f)heap(f,.78f*hx,-.2f*hz,4,2.6f,9);
   lamplit(f,.5f*hx,-.2f*hz,-1);
 }
 void homes(const Frame& f,float hx,float hz,float eave){
   float slim=fminf(hx,hz),pick=d();
   if(slim<12.5f){
     bool across=hx<hz;
     Frame q=across?turned(f,PI/2):f;
     float a=across?hz:hx,b=across?hx:hz;
     if(b<7)terrace(q.moved(-a,0,b),2*a,2*b,eave);
     else{terrace(q.moved(-a,0,b),2*a,b-.6f,eave);terrace(turned(q,PI).moved(-a,0,b),2*a,b-.6f,eave);}
     return;
   }
   float deep=fminf(some(9.5f,11.5f),slim-3);
   if(pick<.34f||slim<17){
     court(f,hx-deep,hz-deep,eave);
     perimeter(f,hx,hz,deep,eave,.24f);
     lamplit(f,0,0,1);
   }else if(pick<.56f&&hx>27){
     for(int s:{-1,1}){Frame q=f.moved(s*.5f*(hx-.5f*deep),0,0);court(q,.5f*(hx-1.5f*deep),hz-deep,eave);}
     terrace(turned(f,PI/2).moved(-(hz-deep),0,.5f*deep),2*(hz-deep),deep,eave,.3f);
     perimeter(f,hx,hz,deep,eave,.24f);
   }else if(pick<.74f){rows(f,hx,hz,eave);lamplit(f,some(-.7f,.7f)*hx,0,1);}
   else if(pick<.84f)tenements(f,hx,hz,eave);
   else if(pick<.92f)works(f,hx,hz,eave);
   else if(pick<.97f)market(f,hx,hz,eave);
   else{
     float was=decay;decay=.8f;
     perimeter(f,hx,hz,deep,.8f*eave,.3f);
     decay=was;
     heap(f,0,0,.6f*(slim-deep)+4,3,care>.2f?22:6);
   }
 }
 void tower(int kind,V c,float wide,float high,float yaw){
   constexpr float masts=1.17f;
   keep(kind,c,wide,fminf(high,(headroom(c.x,c.z,1.4f*wide)-c.y)/masts),yaw);
 }
 void quarter(const Frame& f,float hx,float hz,int grade,float tall){
   crate(f,v(0,-3,0),v(2*hx,7,2*hz),STONE,.04f,ordered?.12f:.26f);
   lots.push_back({f.moved(0,.5f,0),hx,hz});
   hx-=1.4f;hz-=1.4f;
   float eave=storey*some(2.4f,4.4f)*tall;
   if(grade==0||fminf(hx,hz)<15){homes(f,hx,hz,eave);return;}
   int kind=d.choose(3);
   float side=chance(.5f)?1.f:-1.f,yaw=atan2f(f.z.x,f.z.z),deep=fminf(11,.6f*hz);
   terrace(f.moved(-hx,0,hz),2*hx,deep,1.2f*eave,.4f);
   if(grade==1){
     terrace(turned(f,-side*PI/2).moved(-(hz-deep),0,hx),2*hz-deep,fminf(11,.5f*hx),1.2f*eave,.4f);
     tower(kind,f.at(side*.44f*hx,0,-.34f*hz),fminf(some(12,15),.46f*hz),some(66,128)*tall,yaw+PI/2*d.choose(4));
     return;
   }
   tower(kind,f.at(-.5f*hx,0,-.34f*hz),fminf(some(13,16),.48f*hz),some(118,196)*tall,yaw);
   tower((kind+1)%3,f.at(.5f*hx,0,-.36f*hz),fminf(some(10,14),.44f*hz),some(74,150)*tall,yaw+PI/2);
 }
};
struct Plots{
 static constexpr int side=900;
 static constexpr float west=-530,south=-130;
 std::vector<float> ground=std::vector<float>(size_t(side)*side);
 std::vector<char> built=std::vector<char>(size_t(side)*side);
 static int cell(float x,float z){int i=int(x-west),j=int(z-south);return x>west&&z>south&&i<side&&j<side?j*side+i:-1;}
 explicit Plots(const std::vector<Lot>& lots){
   for(int j=0;j<side;j++)for(int i=0;i<side;i++)ground[size_t(j)*side+i]=floorAt(west+i+.5f,south+j+.5f);
   for(const Lot& l:lots)for(float x=-l.hx;x<=l.hx;x+=.7f)for(float z=-l.hz;z<=l.hz;z+=.7f){V p=l.f.at(x,0,z);int c=cell(p.x,p.z);if(c>=0)ground[c]=fmaxf(ground[c],p.y);}
 }
 void survey(const Mesh& m,size_t from){
   constexpr float knee=.9f,overhead=14;
   for(size_t i=from;i<m.faces.size();i++){
     V a=m.vertices[3*i],b=m.vertices[3*i+1],c=m.vertices[3*i+2],p=(a+b+c)/3;
     if(cell(p.x,p.z)<0)continue;
     int n=1+int(fmaxf(len(b-a),fmaxf(len(c-a),len(c-b)))/.8f);
     for(int u=0;u<=n;u++)for(int w=0;u+w<=n;w++){
       V q=a+(b-a)*(float(u)/n)+(c-a)*(float(w)/n);
       int k=cell(q.x,q.z);
       if(k>=0&&q.y>ground[k]+knee&&q.y<ground[k]+overhead)built[k]=1;
     }
   }
 }
 void take(const Frame& f,float w,float deep){for(float x=0;x<=w;x+=.7f)for(float z=0;z<=deep;z+=.7f){V p=f.at(x,0,-z);int k=cell(p.x,p.z);if(k>=0)built[k]=1;}}
 bool vacant(const Frame& f,float w,float deep,float lane,float& foot)const{
   constexpr float slope=3.6f;
   float low=1e9f;foot=-1e9f;
   for(float x=-lane;x<=w+lane;x+=1)for(float z=-lane;z<=deep+lane;z+=1){
     V p=f.at(x,0,-z);
     int k=cell(p.x,p.z);
     if(k<0||built[k])return false;
     if(x>=0&&x<=w&&z>=0&&z<=deep){low=fminf(low,ground[k]);foot=fmaxf(foot,ground[k]);}
   }
   return foot-low<slope;
 }
};
struct Ground : Quarter{
 Ground(Mesh& mesh):Quarter{mesh,32911,1}{}
 static constexpr float portalEnd=124;
 bool street(float x,float z){return (fabsf(x)<16&&z>-72&&z<20)||(fabsf(x)<34&&z>8&&z<81);}
 void land(){
   static constexpr int n=230;
   auto line=[](int i){float t=2.f*i/n-1;return shore*(.42f*t+.58f*t*t*t);};
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     float x0=line(i),x1=line(i+1),z0=line(j)+200,z1=line(j+1)+200;
     if(hypotf(.5f*(x0+x1),.5f*(z0+z1)-200)>shore)continue;
     auto p=[&](float x,float z){return v(x,floorAt(x,z),z);};
     cut(d()<.6f?STONE:ROCK,0,.5f);
     m.quad(p(x0,z0),p(x0,z1),p(x1,z1),p(x1,z0),CAVERN_MASS);
   }
   for(int i=0;i<bends-1;i++){
     Bend a=bend(i),b=bend(i+1);
     constexpr int parts=10;
     for(int k=0;k<parts;k++){
       float t=float(k)/parts,u=float(k+1)/parts;
       V p=v(mix(a.x,b.x,t),tide,mix(a.z,b.z,t)),q=v(mix(a.x,b.x,u),tide,mix(a.z,b.z,u));
       V along=unit(v(b.x-a.x,0,b.z-a.z)),side=v(along.z,0,-along.x);
       float w=mix(a.half,b.half,t)+22,o=mix(a.half,b.half,u)+22;
       m.seed=.5f;
       m.quad(p-side*w,p+side*w,q+side*o,q-side*o,DEEP_WATER);
     }
   }
   float saved=m.seed;
   m.seed=.5f;
   V hub=v(bend(3).x,tide+.01f,bend(3).z);
   for(int k=0;k<28;k++)m.tri(hub,hub+v(cosf(2*PI*k/28),0,sinf(2*PI*k/28))*124,hub+v(cosf(2*PI*(k+1)/28),0,sinf(2*PI*(k+1)/28))*124,DEEP_WATER);
   m.seed=saved;
 }
 void shoreWall(){
   constexpr int around=180,rows=7;
   Mason own(m,70001,1);
   auto at=[&](int i,int k){
     float a=2*PI*(i%around)/around,out=2470-95*rnd(hash32(U(i%around)*7919u+U(k)*104729u))+26*k*(k-rows)/3.f;
     return v(cosf(a)*out,mix(bed-70,lid+9,float(k)/rows),200+sinf(a)*out);
   };
   for(int i=0;i<around;i++)for(int k=0;k<rows;k++){
     own.cut(own.chance(.7f)?ROCK:STONE,0,.6f);
     m.quad(at(i,k),at(i+1,k),at(i+1,k+1),at(i,k+1),CAVERN_MASS);
   }
 }
 float valley(float x,float z){
   V c=skylight();
   float t=sat((z+130)/(c.z+130)),axis=mix(-50.f,c.x,t);
   if(z>c.z)axis=c.x+.18f*(z-c.z);
   return fabsf(x-axis);
 }
 bool room(V c,float yaw,float hx,float hz){
   for(int i=-1;i<=1;i++)for(int k=-1;k<=1;k++){
     V p=c+v(cosf(yaw)*hx*i+sinf(yaw)*hz*k,0,cosf(yaw)*hz*k-sinf(yaw)*hx*i);
     if(siteGap(p.x,p.z)<1||bank(p.x,p.z)<quayEnd+1||pierGap(p.x,p.z)<24||routeGap(p.x,p.z)<8||keepGap(p.x,p.z)<3||boulevardGap(p.x,p.z)<2)return false;
   }
   return true;
 }
 void fill(V c,float yaw,float hx,float hz,int depth){
   float out=hypotf(c.x,c.z-90);
   if(!room(c,yaw,hx,hz)){
     if(depth>1)return;
     for(int i:{-1,1})for(int k:{-1,1})fill(c+v(cosf(yaw)*.5f*hx*i+sinf(yaw)*.5f*hz*k,0,cosf(yaw)*.5f*hz*k-sinf(yaw)*.5f*hx*i),yaw,.5f*hx,.5f*hz,depth+1);
     return;
   }
   float aside=valley(c.x,c.z),ward=.5f+.5f*swell(.8f*c.x+90,.7f*c.z+400),open=ease(40,150,boulevardGap(c.x,c.z));
   float rise=open*(ease(90,330,aside)*ease(60,190,routeGap(c.x,c.z))*(.45f+.75f*ward)+.3f*ease(1000,1700,out));
   float pick=d();
   int grade=depth||rise<.12f||pick>.35f+.75f*rise?0:pick>.12f+.42f*rise?1:2;
   if(hypotf(c.x+60,c.z-150)<430&&grade==1&&pick>.3f)grade=0;
   float tall=grade?some(.75f,1.2f)*mix(.7f,1.25f,sat(rise)):mix(.82f,1.5f,sat(rise));
   ordered=sunlit(c.x,c.z);
   care=out<330||ordered?1.f:out<760?.4f:0;
   quarter(level(v(c.x,floorAt(c.x,c.z)-.4f,c.z),yaw),hx,hz,grade,tall);
   care=1;ordered=false;
 }
 void city(){
   for(int ring=0;ring<27;ring++){
     float r=basin+(ring+.5f)*ringPitch;
     int n=sectors(r-1);
     for(int j=0;j<n;j++){
       bool left=(j*(finest/n))%16==0,right=((j+1)*(finest/n))%16==0;
       constexpr float extra=avenueHalf-laneHalf;
       float turn=avenueTurn+2*PI*(j+.5f)/n,arc=2*PI*(r-.3f*ringPitch)/n-2*laneHalf-(left?extra:0)-(right?extra:0);
       V c=radial(turn,r)+v(cosf(turn),0,-sinf(turn))*(.5f*((left?extra:0)-(right?extra:0)));
       if(hypotf(c.x,c.z-200)>2180)continue;
       d.s=hash32(U(ring)*7919u+U(j)*104729u);
       fill(c,turn,.5f*arc,.5f*ringPitch-laneHalf,0);
     }
   }
   for(int i=0;i<LANDMARKS;i++)raise(i);
   for(int i=0;i<keeps;i++){
     Keep k=keepAt(i);
     Mesh part;
     Quarter q(part,88001u+307u*i,k.z<700?1.f:.4f);
     q.bold=i<3?2.2f:i<9?1.5f:1;
     q.keep(k.kind,rgb(0),k.wide,k.high,k.yaw);
     place(m,part,v(k.x,floorAt(k.x,k.z),k.z),0,rgb(1),.13f*i);
   }
 }
 void lamps(){
   auto post=[&](V p,V over,int kind,float size){
     p.y=floorAt(p.x,p.z);
     if(routeGap(p.x,p.z)<6||pierGap(p.x,p.z)<12)return;
     strut(p,p+Y*8,.34f);strut(p+Y*8,p+Y*8.6f+over*2.6f,.26f);
     if(alive(p.x,p.z)>.5f)glowAt(p+Y*8.3f+over*2.6f,size,kind);
   };
   for(int i=0;i<lanes;i++){
     Lane l=laneAt(i);
     V run=l.b-l.a,side=unit(v(run.z,0,-run.x));
     int count=int(len(run)/24);
     for(float row=l.half-1.2f;row>2;row-=13)for(int k=0;k<count;k++)for(int s:{-1,1}){
       if(chance(.24f))continue;
       V p=mix(l.a,l.b,(k+.5f+.25f*s)/count)+side*(s*row);
       if(bank(p.x,p.z)<2)continue;
       post(p,side*float(-s),l.tint==SODIUM?BULB:FROST,mix(.8f,1.7f,ease(300,1200,len(p))));
     }
   }
   for(int ring=2;ring<8;ring++){
     float r=basin+ring*ringPitch;
     int around=int(2*PI*r/23),step=finest/sectors(r+1);
     auto corner=[&](V p,V over){if(hypotf(p.x+80,p.z-120)<320&&bank(p.x,p.z)>quayFrom+2*quayHalf+2&&!chance(.3f))post(p,over,chance(.72f)?BULB:TUBE,.8f);};
     for(int k=0;k<around;k++){float turn=2*PI*k/around,s=k%2?1.f:-1.f;corner(radial(turn,r+s*(laneHalf-.8f)),radial(turn,-s)-radial(turn,0));}
     for(int k=0;k<finest;k+=step)for(int j=0;j<3;j++){float turn=spokeTurn(k),s=(j+k/step)%2?1.f:-1.f;V over=v(cosf(turn),0,-sinf(turn));corner(radial(turn,r+ringPitch*(j+.7f)/3.4f)+over*(s*(laneHalf-.8f)),over*-s);}
   }
   for(int i=1;i<bends-1;i++){
     Bend a=bend(i),b=bend(i+1);
     V along=unit(v(b.x-a.x,0,b.z-a.z)),side=v(along.z,0,-along.x);
     int count=int(hypotf(b.x-a.x,b.z-a.z)/21);
     for(int k=0;k<count;k++)for(int s:{-1,1}){
       float t=(k+.5f)/count;
       if(chance(.18f))continue;
       V p=v(mix(a.x,b.x,t),0,mix(a.z,b.z,t))+side*(s*(mix(a.half,b.half,t*t*(3-2*t))+quayFrom+.5f));
       if(bank(p.x,p.z)>2)post(p,side*float(-s),BULB,mix(.85f,1.8f,ease(300,1200,len(p))));
     }
   }
 }
 void stall(const Frame& f,float side,float half){
   float w=some(3,8),h=some(2.6f,4.2f);
   slabOn(f,v(side*(half+.2f),.5f*h,0),v(2.6f,h,w+.8f),STEEL,0,.4f);
   slabOn(f.tilted(Z,side*some(.05f,.2f)),v(side*(half-1.8f),h+.4f,0),v(some(3,5),.2f,w+some(.5f,2)),STEEL,0,.3f);
   if(chance(.55f)){m.seed=traced(SHOP,(SODIUM+.02f+.96f*d())/TINTS);block(f,v(side*(half-1.12f),.5f*h,0),v(.1f,.6f*h,.8f*w),CAVERN_LIFE);}
 }
 void overpass(const Frame& f,float half){
   float y=some(6.5f,11),w=some(2.4f,6.5f),reach=half+some(2,7);
   slabOn(f,v(0,y,0),v(2*reach,some(.7f,1.6f),w),STEEL,0,.3f);
   for(int s:{-1,1}){
     slabOn(f,v(s*(half+1.4f),.5f*y,0),v(1.3f,y,.7f*w),STONE,0,.4f);
     strut(f.at(-reach,y+1.7f,s*.5f*w),f.at(reach,y+1.7f,s*.5f*w),.2f);
   }
   if(chance(.4f)){float h=some(2.6f,5),lengthy=some(.5f,1.3f)*half;slabOn(f,v(some(-.4f,.4f)*half,y+.5f*h+.5f,0),v(lengthy,h,w+some(-.8f,1.6f)),STEEL,0,.4f);}
 }
 void traffic(const Frame& f,float half){
   for(float x=1.5f-half;x<half-1;x+=2.9f){
     if(chance(.5f))continue;
     bool lengthy=chance(.16f);
     float h=lengthy?some(2.6f,3.6f):some(1.3f,2),length=lengthy?some(8,12):some(3.6f,5.4f);
     slabOn(f.tilted(Y,some(-.05f,.05f)),v(x+some(-.3f,.3f),.35f+.5f*h,some(-4,4)),v(1.9f,h,length),STEEL,0,.35f);
   }
 }
 void roadside(V p,float yaw,float half){
   p.y=floorAt(p.x,p.z);
   if(routeGap(p.x,p.z)<8||pierGap(p.x,p.z)<10)return;
   Frame f=level(p,yaw);
   float light=alive(p.x,p.z);
   traffic(f,half);
   if(chance(.2f))overpass(f,half);
   for(int s:{-1,1}){
     if(chance(.3f*light))stall(f,s,half);
     if(chance(.26f)){float w=some(.4f,1.1f)*half;slabOn(f.tilted(Z,some(-.06f,.06f)),v(s*(half+1.5f-.5f*w),some(4.4f,7),some(-3,3)),v(w+3,.35f,some(6,17)),STEEL,0,.3f);}
   }
 }
 void roadsides(){
   constexpr float step=13;
   for(int i=0;i<lanes;i++){
     Lane l=laneAt(i);
     V run=l.b-l.a;
     int count=int(len(run)/step);
     for(int k=0;k<count;k++){
       V p=mix(l.a,l.b,(k+.5f)/count);
       if(bank(p.x,p.z)>l.half+3)roadside(p,atan2f(run.x,run.z),l.half);
     }
   }
   for(int i=1;i<bends-1;i++){
     Bend a=bend(i),b=bend(i+1);
     V run=v(b.x-a.x,0,b.z-a.z),side=unit(v(run.z,0,-run.x));
     int count=int(len(run)/step);
     for(int k=0;k<count;k++)for(int s:{-1,1}){
       float t=(k+.5f)/count;
       V p=v(mix(a.x,b.x,t),0,mix(a.z,b.z,t))+side*(s*(mix(a.half,b.half,t*t*(3-2*t))+quayFrom+quayHalf));
       if(fabsf(bank(p.x,p.z)-quayFrom-quayHalf)<3)roadside(p,atan2f(run.x,run.z),quayHalf);
     }
   }
 }
 void shack(V p,float yaw,float s){
   Frame f=level(p,yaw);
   V size=v(some(4,8),some(2.8f,6.2f),some(3.6f,6.4f))*s;
   m.seed=keyed(d.choose(SKINS),d());block(f,v(0,.5f*size.y-.5f,0),size+Y,CAVERN_WALL);
   Frame lid=f.tilted(Z,some(-.13f,.13f)).tilted(X,some(-.1f,.1f));
   slabOn(lid,v(0,size.y+.3f,0),v(size.x+1.3f,.24f,size.z+1.6f),STEEL);
   if(chance(.45f))slabOn(f,v(.5f*size.x+1.2f,.3f*size.y,some(-1,1)),v(2.5f,.6f*size.y,some(2,4)),chance(.5f)?STEEL:STONE);
   if(s>=.8f&&chance(.3f))column(f.at(some(-1,1),size.y,some(-1,1)),f.at(some(-1,1),size.y+some(2,5),some(-1,1)),.28f,.24f,STEEL,6);
   if(chance(.05f))glowAt(f.at(.5f*size.x+.5f,.8f*size.y,-.5f*size.z-.4f),.5f,BULB);
 }
 void debris(V p,float s){
   int bits=4+d.choose(6);
   for(int i=0;i<bits;i++){
     float a=some(0,2*PI),out=s*sqrtf(d()),big=(1.25f-.8f*out/s)*some(.5f,1)*s;
     slabOn(level(p+v(cosf(a)*out,.12f*big,sinf(a)*out),some(0,PI)).tilted(X,some(-.7f,.7f)).tilted(Z,some(-.5f,.5f)),rgb(0),v(big,some(.16f,.5f)*big,some(.4f,.8f)*big),chance(.8f)?STONE:STEEL);
   }
 }
 void yard(){
   constexpr float pitch=11.5f;
   for(int i=-38;i<=38;i++)for(int j=-26;j<=48;j++){
     float x=i*pitch+some(-2,2),z=j*pitch+some(-2,2),out=hypotf(x,z-90);
     if(street(x,z)||bank(x,z)<9||pierGap(x,z)<9||(routeGap(x,z)>8&&pierGap(x,z)>24))continue;
     V p=v(x,floorAt(x,z),z);
     float turn=.35f*swell(.4f*x,.4f*z),crowd=.5f+.5f*swell(3.1f*x+40,2.7f*z-900),pick=d();
     if(chance(.62f))slabOn(level(p,turn).tilted(X,some(-.035f,.035f)).tilted(Z,some(-.035f,.035f)),v(0,some(-.3f,.2f),0),v(some(6,11.2f),.9f,some(6,11.2f)),chance(.85f)?STONE:STEEL);
     if(routeGap(x,z)<14)continue;
     if(pick<.28f*crowd)for(int k=0;k<1+d.choose(3);k++)shack(p+v(some(-5,5),0,some(-5,5)),turn+PI/2*d.choose(4)+some(-.2f,.2f),some(.8f,1.1f));
     else if(pick<.4f)debris(p,some(2,5.5f));
     else if(pick<.5f)slabOn(level(p,turn+(chance(.5f)?0:PI/2)).tilted(X,some(-.06f,.06f)),v(0,1.6f,0),v(some(5,14),some(2,6.5f),some(.6f,1.1f)),STONE);
     else if(pick<.56f){float r=some(.5f,1.3f);Frame f=level(p,turn);conduit(f.at(0,r+.4f,-17),f.at(some(-3,3),r+.2f,17),r,9,7);}
     else if(pick<.61f){V top=p+v(some(-1,1),some(8,12),some(-1,1));strut(p,top,.42f);V arm=top+v(some(-3,3),-.3f,some(-3,3));strut(top,arm,.3f);if(chance(.22f))glowAt(arm-Y*.4f,.6f,chance(.8f)?BULB:TUBE);else if(chance(.4f))trail(arm,some(2,5),.08f);}
     else if(pick<.635f)column(p-Y,p+Y*some(3,7),some(1.6f,3.2f),some(1.5f,3),STEEL,10);
   }
 }
 void hamlet(){
   constexpr float first=94,pitch=12.6f,low=6.9f;
   for(int row=0;row<5;row++)for(float x=-56+some(0,4);x<54;){
     float z=first+row*pitch,w=some(6.5f,11),deep=some(5.6f,7.2f),middle=x+.5f*w;
     Frame f=level(v(x,bed-.5f,z+some(-.8f,.8f)),some(-.07f,.07f));
     x+=w+(chance(.3f)?some(2.4f,4):.3f);
     if(fabsf(middle-10-.85f*(z-75))<14.5f+.5f*w||pierGap(middle,z)<8||pierGap(middle,z-deep)<8)continue;
     bool tall=z-deep>portalEnd+1;
     care=tall?1.f:.2f;
     if(chance(.12f)){heap(f,.5f*w,-.5f*deep,.4f*deep,2,9);continue;}
     ruin(f,w,deep,tall?some(6,10.5f):low*some(.6f,1),chance(tall?.5f:.34f));
   }
   care=1;
 }
 void approach(){
   V a=v(17,bed-.5f,88),b=v(61,bed-.5f,137),run=unit(b-a),side=v(run.z,0,-run.x);
   float yaw=atan2f(run.x,run.z),length=len(b-a);
   for(int k=0;k<8;k++)for(int s:{-1,1}){
     V p=a+run*(length*(k+.5f)/8)+side*(s*11.f);
     Frame f=level(p,yaw);
     float h=chance(.35f)?some(.8f,2.2f):some(3.2f,5.6f);
     slabOn(f,v(0,.5f,0),v(3.6f,1.4f,3.6f),STONE);slabOn(f,v(0,1.4f,0),v(2.8f,.6f,2.8f),STONE);
     column(p+Y*1.5f,p+Y*(1.5f+h-.8f),1.05f,.92f,STONE,10);
     if(h>3)slabOn(f.tilted(Z,some(-.1f,.1f)),v(0,h+.6f,0),v(2.5f,.7f,2.5f),STONE);
     else{Frame lying=level(p+side*(s*some(2.5f,4.5f)),yaw+some(-.7f,.7f));column(lying.at(0,1,-2.4f),lying.at(0,1,some(1,3)),1,.95f,STONE,10);}
     if(k==6&&s>0)glowAt(p+Y*(h+1.4f),.7f,BULB);
   }
   for(int k=0;k<7;k++)slabOn(level(a+run*(length*(k+.5f)/7),yaw).tilted(Z,some(-.02f,.02f)),v(some(-.4f,.4f),.1f,0),v(17,.8f,length/7-.35f),STONE,.3f,.8f);
 }
 void lines(){
   Spans own(m,61403,1);
   own.viaduct(v(15,bed+63,302),v(-690,bed+71,398),.27f,.42f,true,.24f,5);
   own.viaduct(v(104,bed+48,190),v(640,bed+58,30),.44f,.56f,false,.24f);
   own.viaduct(v(-352,bed+58,486),v(6,bed+62,462),.37f,.62f,true,.8f);
   own.care=.2f;
   own.viaduct(v(-520,bed+88,1010),v(560,bed+96,900),.3f,.37f,false,.24f);
   own.viaduct(v(-364,bed+74,632),v(-4,bed+70,612),2,2,false,.8f);
   own.viaduct(v(-352,bed+50,806),v(-52,bed+55,786),2,2,true,.8f);
 }
 bool plot(const Frame& f,float w,float deep){
   for(int i=0;i<3;i++)for(int k=0;k<3;k++){
     V p=f.at(.5f*w*i,0,-.5f*deep*k);
     if(bank(p.x,p.z)<quayEnd+1||routeGap(p.x,p.z)<15||pierGap(p.x,p.z)<8||streetAt(p.x,p.z).gap<1.2f)return false;
   }
   return true;
 }
 void infill(size_t from){
   constexpr float inner=basin-60,outer=430,step=2,yard=3;
   Plots plots(lots);
   plots.survey(m,from);
   ordered=true;
   for(float r=inner;r<outer;r+=step)for(float a=0;a<2*PI;a+=step/r){
     V p=radial(a,r);
     if(!sunlit(p.x,p.z)&&hypotf(p.x,p.z-90)>330)continue;
     float w=some(8,15),deep=some(7,10),lane=siteGap(p.x,p.z)<0?yard:1.1f,ward=.5f+.5f*swell(4*p.x,4*p.z+300);
     int facing=d.choose(4);
     if(chance(.1f))continue;
     Frame f=level(p,a+PI/2*facing+some(-.05f,.05f));
     float foot=0;
     if(!plot(f,w,deep)||!plots.vacant(f,w,deep,lane,foot))continue;
     f.o.y=foot;
     plots.take(f,w,deep);
     row={some(.84f,1.1f),.36f+.2f*sat(ward)};
     building(f,w,deep,storey*(1+d.choose(3))+.8f,.14f);
   }
   ordered=false;
 }
 void wet(size_t from,size_t town){
   constexpr float tallest=100;
   for(size_t i=from;i<m.faces.size();i++){
     V p=(m.vertices[3*i]+m.vertices[3*i+1]+m.vertices[3*i+2])/3;
     if(m.faces[i].mat==CAVERN_MASS&&p.y<bed+tallest&&sunlit(p.x,p.z))m.faces[i].seed=i<town?keyed(HOLLOW,.3f):wetted(m.faces[i].seed);
   }
 }
 void build(){
   size_t from=m.faces.size();
   land();
   size_t town=m.faces.size();
   shoreWall();city();
   d.s=40961;lamps();d.s=52631;yard();d.s=58211;hamlet();d.s=61057;approach();
   lines();
   River(m,70879,1).build();
   d.s=90121;roadsides();
   d.s=95773;infill(town);
   wet(from,town);
 }
};

}
