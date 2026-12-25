#pragma once
#include "mesh.h"
#include "stall_layout.h"

namespace stalls {
struct Roofing {
 Mesh& m;Awning a;Dice d;
 float length;
 Roofing(Mesh& mesh,int index,int side):m(mesh),a(awning(index,side)),d{a.key*13+5},length(a.shop.length){}

 V facing(float t,float u,float hem,float time)const{
   constexpr float e=.001f;
   V along=a.at(t+e,u,hem,time)-a.at(t-e,u,hem,time);
   V down=hem>0?a.at(t,u,hem+e,time)-a.at(t,u,hem-e,time):a.at(t,u+e,hem,time)-a.at(t,u-e,hem,time);
   V n=unit(cross(along,down));
   return hem>0?n*(n.x*a.side>0?-1.f:1.f):n*(n.y<0?-1.f:1.f);
 }
 void patch(float t0,float t1,float u0,float u1,float h0,float h1,float time){
   float t[4]={t0,t1,t1,t0},u[4]={u0,u0,u1,u1},h[4]={h0,h0,h1,h1};
   float tm=.5f*(t0+t1),um=.5f*(u0+u1),hm=.5f*(h0+h1);
   V p[4],n[4];
   for(int i=0;i<4;i++){
     p[i]=a.at(t[i],u[i],h[i],time);
     n[i]=facing(mix(t[i],tm,.17f),mix(u[i],um,.17f),mix(h[i],hm,.17f),time);
   }
   m.smoothTri(p[0],p[1],p[2],STALL_CLOTH,n[0],n[1],n[2]);
   m.smoothTri(p[2],p[3],p[0],STALL_CLOTH,n[2],n[3],n[0]);
 }
 void cloth(float time){
   int columns=2*a.strips;
   constexpr int rows=12,scallop=5;
   m.seed=ROOF;
   for(int j=0;j<columns;j++)for(int k=0;k<rows;k++)
     patch(float(j)/columns,float(j+1)/columns,float(k)/rows,float(k+1)/rows,0,0,time);
   m.seed=VALANCE;
   columns=scallop*a.strips;
   for(int j=0;j<columns;j++)for(int k=0;k<2;k++)
     patch(float(j)/columns,float(j+1)/columns,1,1,.5f*k,.5f*(k+1),time);
   m.seed=FLAP;
   for(int s=0;s<2;s++)for(int k=0;k<rows;k++){
     V p=a.at(float(s),float(k)/rows,0,time),q=a.at(float(s),float(k+1)/rows,0,time);
     V fall=Y*-flapDrop+Z*((s?1.f:-1.f)*(.021f+.013f*sinf(time*2.1f+k*.7f)));
     m.quad(p,q,q+fall,p+fall,STALL_CLOTH);
   }
 }
 void slab(V o,V x,V y,V z,U mat){
   m.panel(o+x,y,z,mat);m.panel(o-x,z,y,mat);m.panel(o+y,z,x,mat);
   m.panel(o-y,x,z,mat);m.panel(o+z,x,y,mat);m.panel(o-z,y,x,mat);
 }
 void rafters(){
   constexpr int parts=7;
   for(int k=1;k<a.bays;k++){
     float t=float(k)/a.bays;
     m.seed=.31f+.4f*d();
     V last=a.at(t,.02f,0,0)-Y*.052f;
     for(int j=1;j<=parts;j++){
       V next=a.at(t,.02f+.97f*j/parts,0,0)-Y*.052f;
       m.beam(last,next,.071f,STALL_PLANK);
       last=next;
     }
   }
   for(int s:{-1,1}){
     V corner=a.at(s<0?.004f:.996f,.985f,0,0);
     V post=a.shop.p+v(-2.15f*a.side,a.shop.top-.61f,s*(.5f*length-.2f));
     m.seed=goods(ROPE,.4f);
     m.tube(corner,post,.013f,.013f,STALL_GOODS,5);
     m.tube(post-Y*.06f,post+Y*.05f,.092f,.092f,STALL_GOODS,8);
   }
 }

 V plane(float x,float z,float lift=0)const{return a.onRoof(x,z,lift);}
 V down()const{return unit(plane(0,0)-plane(1,0));}
 V up()const{return unit(v(-a.side*roofPitch,1,0));}
 static float goods(Goods kind,float tone){return float(kind)+.02f+.96f*sat(tone);}
 void planks(){
   constexpr float lap=.271f;
   int rows=int(reach/lap);
   for(int i=0;i<rows;i++){
     float x=backEdge-lap*(i+.5f),z=-.5f*length-.09f*d();
     while(z<.5f*length-.1f){
       float span=1.3f+1.9f*d(),end=fminf(z+span,.5f*length+.09f*d());
       if(.5f*length-end<.6f)end=.5f*length+.09f*d();
       m.seed=.02f+.96f*d();
       V tilt=unit(down()-up()*(.093f+.031f*d()));
       V centre=plane(x,.5f*(z+end),.034f+.009f*d());
       slab(centre,tilt*(.5f*lap+.017f),unit(cross(Z,tilt))*.013f,Z*(.5f*(end-z)-.004f),STALL_PLANK);
       z=end;
     }
   }
   for(int s:{-1,1}){
     m.seed=.2f+.3f*d();
     float z=s*(.47f*length);
     m.beam(plane(backEdge,z,.093f),plane(frontEdge,z,.093f),.062f,STALL_PLANK);
     m.beam(plane(backEdge-.1f,z*.97f,-.07f),plane(frontEdge+.05f,z*.97f,-.07f),.093f,STALL_PLANK);
   }
   for(float x:{-3.2f,-1.1f,1.f,2.2f}){
     m.seed=.3f;
     m.beam(plane(x,-.48f*length,-.071f),plane(x,.48f*length,-.071f),.084f,STALL_PLANK);
   }
 }
 void sheets(){
   constexpr int crests=4,segments=8*crests;
   int count=int(roundf(length/(crests*wave)));
   for(int row=0;row<2;row++)for(int k=0;k<count;k++){
     float from=row?-.31f:backEdge,to=row?frontEdge-.05f*d():-.52f;
     float kind=d();
     bool clear=row&&k%4==1+a.index%3;
     Iron skin=clear?FIBREGLASS:kind<.52f?GALVANISED:kind<.77f?PAINTED:RUSTED;
     m.seed=float(skin)+.02f+.96f*d();
     float z0=(k-.5f*count)*crests*wave,skew=.021f*(d()-.5f),lift=.029f+(row?0:.017f)+.011f*(k%2);
     auto edge=[&](float x,int j){
       float z=z0+(crests*wave+.07f)*j/segments;
       return plane(x,z+skew*(x-from),lift+.029f*sinf(2*PI*z/wave));
     };
     auto normal=[&](int j){
       float z=z0+(crests*wave+.07f)*j/segments;
       return unit(up()-Z*(.029f*2*PI/wave*cosf(2*PI*z/wave)));
     };
     for(int j=0;j<segments;j++){
       V p=edge(from,j),q=edge(from,j+1),r=edge(to,j+1),s=edge(to,j),n0=normal(j),n1=normal(j+1);
       m.smoothTri(p,q,r,STALL_IRON,n0,n1,n1);
       m.smoothTri(r,s,p,STALL_IRON,n1,n0,n0);
     }
   }
   for(float x:{-3.1f,-1.3f,.4f,2.1f}){
     m.seed=.3f;
     m.beam(plane(x,-.48f*length,-.052f),plane(x,.48f*length,-.052f),.084f,STALL_PLANK);
   }
 }
 void gutter(){
   constexpr float radius=.083f;
   constexpr int steps=6;
   float low=a.key&1?1.f:-1.f;
   auto at=[&](float z,float angle,float r){
     return plane(frontEdge-.07f,z,-.047f-.021f*z*low/length)+v(-a.side*r*cosf(angle),-r*sinf(angle),0);
   };
   m.seed=float(PAINTED)+.21f;
   float e=.5f*length+.05f;
   for(int j=0;j<steps;j++){
     float b=PI*j/steps,c=PI*(j+1)/steps;
     m.quad(at(-e,b,radius),at(e,b,radius),at(e,c,radius),at(-e,c,radius),STALL_IRON);
     for(int s:{-1,1})m.tri(at(s*e,0,0),at(s*e,b,radius),at(s*e,c,radius),STALL_IRON);
   }
   m.seed=goods(ZINC,.2f);
   for(float z=-e+.4f;z<e;z+=1.13f)
     m.beam(plane(frontEdge+.12f,z,-.021f),at(z,0,radius+.01f),.024f,STALL_GOODS);
   V mouth=at(low*(e-.17f),.5f*PI,radius),elbow=mouth-Y*.13f;
   V post=a.shop.p+v(-2.15f*a.side,a.shop.top-1.13f,low*(.5f*length-.2f))-X*(.13f*a.side);
   m.tube(mouth+Y*.03f,elbow,.041f,.041f,STALL_GOODS,8);
   m.tube(elbow,post,.041f,.041f,STALL_GOODS,8);
   m.tube(post,v(post.x,.23f,post.z),.041f,.041f,STALL_GOODS,8);
 }

 struct Spot{V o,x,y,z;};
 Spot spot(float x,float z,float turn,float lift)const{
   V n=up(),f=down(),s=cross(f,n);
   float c=cosf(turn),e=sinf(turn);
   return {plane(x,z,lift),f*c+s*e,n,s*c-f*e};
 }
 void crate(Spot s,float w,float h,float depth,float tone){
   auto at=[&](float x,float y,float z){return s.o+s.x*x+s.y*y+s.z*z;};
   m.seed=goods(CRATE,tone);
   for(int i:{-1,1})for(int k:{-1,1})
     slab(at(i*(.5f*w-.02f),.5f*h,k*(.5f*depth-.02f)),s.x*.019f,s.y*(.5f*h),s.z*.019f,STALL_GOODS);
   slab(at(0,.021f,0),s.x*(.5f*w-.01f),s.y*.011f,s.z*(.5f*depth-.01f),STALL_GOODS);
   for(int j=0;j<3;j++){
     m.seed=goods(CRATE,tone+.21f*(d()-.5f));
     float y=h*(.17f+.32f*j);
     for(int i:{-1,1}){
       slab(at(i*(.5f*w+.006f),y,0),s.x*.008f,s.y*(.115f*h),s.z*(.5f*depth),STALL_GOODS);
       slab(at(0,y,i*(.5f*depth+.006f)),s.x*(.5f*w),s.y*(.115f*h),s.z*.008f,STALL_GOODS);
     }
   }
 }
 void crates(float x,float z){
   float turn=.5f*(d()-.5f),tone=d();
   crate(spot(x,z,turn,.05f),.43f,.31f,.59f,tone);
   if(d()<.67f)crate(spot(x+.03f,z+.04f,turn+.3f*(d()-.5f),.37f),.41f,.27f,.55f,tone+.3f*(d()-.5f));
   crate(spot(x+.05f,z+.67f,turn-.31f,.05f),.43f,.31f,.53f,d());
 }
 void tub(float x,float z){
   float r=.29f+.07f*d(),h=.41f+.17f*d();
   V o=plane(x,z,-.03f);
   U wall=d()<.5f?ZINC:ENAMELLED;
   m.seed=goods(Goods(wall),d());
   constexpr int sides=18;
   auto ring=[&](int i,float radius,float y){float q=2*PI*i/sides;return o+v(cosf(q)*radius,y,sinf(q)*radius);};
   for(int i=0;i<sides;i++){
     m.quad(ring(i,.87f*r,0),ring(i,r,h),ring(i+1,r,h),ring(i+1,.87f*r,0),STALL_GOODS);
     m.quad(ring(i,r-.02f,h),ring(i,.93f*r,h-.09f),ring(i+1,.93f*r,h-.09f),ring(i+1,r-.02f,h),STALL_GOODS);
     m.quad(ring(i,r+.016f,h),ring(i,r-.02f,h),ring(i+1,r-.02f,h),ring(i+1,r+.016f,h),STALL_GOODS);
     m.quad(ring(i,r+.016f,h),ring(i+1,r+.016f,h),ring(i+1,r+.016f,h-.03f),ring(i,r+.016f,h-.03f),STALL_GOODS);
   }
   m.drum(o+Y*(.31f*h),.027f,.95f*r,.96f*r,STALL_GOODS,sides);
   m.seed=goods(WATER,.5f);
   for(int i=0;i<sides;i++)m.tri(o+Y*(h-.07f),ring(i+1,.95f*r,h-.07f),ring(i,.95f*r,h-.07f),STALL_GOODS);
 }
 void bucket(float x,float z){
   V o=plane(x,z,-.01f);
   m.seed=goods(d()<.6f?ZINC:ENAMELLED,d());
   m.drum(o,.26f,.103f,.141f,STALL_GOODS,12);
   m.drum(o+Y*.26f,.017f,.149f,.149f,STALL_GOODS,12);
   for(int k=0;k<6;k++){
     float p=PI*k/6,q=PI*(k+1)/6;
     m.tube(o+v(0,.26f+.09f*sinf(p),.141f*cosf(p)),o+v(0,.26f+.09f*sinf(q),.141f*cosf(q)),.007f,.007f,STALL_GOODS,5);
   }
 }
 void coil(float x,float z){
   V o=plane(x,z,.045f),n=up(),f=down(),s=cross(f,n);
   m.seed=goods(RUBBER,d());
   constexpr int steps=16;
   for(int turn=0;turn<4;turn++){
     float r=.27f-.019f*(turn%2),h=.031f*turn;
     V drift=f*(.024f*(d()-.5f))+s*(.024f*(d()-.5f));
     for(int i=0;i<steps;i++){
       auto at=[&](int k){float q=2*PI*k/steps;return o+drift+n*h+f*(r*cosf(q))+s*(r*sinf(q));};
       m.tube(at(i),at(i+1),.017f,.017f,STALL_GOODS,5);
     }
   }
 }
 void folded(float x,float z){
   Spot s=spot(x,z,.7f*(d()-.5f),.03f);
   int layers=3+d.choose(3);
   float y=.02f;
   for(int k=0;k<layers;k++){
     float h=.031f+.022f*d(),w=.31f-.017f*k+.03f*d(),l=.41f-.019f*k+.04f*d();
     m.seed=goods(FOLDED,k%2?.31f:.31f+.6f*d());
     V o=s.o+s.y*(y+h)+s.x*(.03f*(d()-.5f))+s.z*(.03f*(d()-.5f));
     slab(o,s.x*w,s.y*(.72f*h),s.z*l,STALL_GOODS);
     slab(o,s.x*(w+.014f),s.y*(.37f*h),s.z*(l+.009f),STALL_GOODS);
     y+=2*h*.81f;
   }
 }
 void bricks(float x,float z){
   m.seed=goods(CLAY,.2f+.3f*d());
   for(int k=0;k<3;k++){
     Spot s=spot(x+.05f*(d()-.5f),z+.23f*k,.5f*(d()-.5f),.085f);
     slab(s.o,s.x*.107f,s.y*.036f,s.z*.053f,STALL_GOODS);
   }
 }
 void cable(V from,V to,float droop,float radius,float tone){
   constexpr int steps=10;
   m.seed=goods(RUBBER,tone);
   auto at=[&](int k){float q=float(k)/steps;return mix(from,to,q)-Y*(droop*4*q*(1-q));};
   for(int k=0;k<steps;k++)m.tube(at(k),at(k+1),radius,radius,STALL_GOODS,6);
 }
 void ventilator(float x,float z){
   V o=plane(x,z,-.02f);
   m.seed=goods(ZINC,.7f);
   m.drum(o,.06f,.19f,.15f,STALL_GOODS,14);
   m.drum(o+Y*.06f,.27f,.121f,.121f,STALL_GOODS,14);
   constexpr int blades=14;
   for(int k=0;k<blades;k++){
     float q=2*PI*k/blades,w=q+.41f;
     auto at=[&](float angle,float r,float y){return o+v(cosf(angle)*r,.33f+y,sinf(angle)*r);};
     m.quad(at(q,.09f,.29f),at(q,.187f,.13f),at(w,.177f,.13f),at(w,.08f,.29f),STALL_GOODS);
     m.quad(at(q,.187f,.13f),at(q,.127f,0),at(w,.117f,0),at(w,.177f,.13f),STALL_GOODS);
   }
   m.seed=goods(ZINC,.3f);
   m.drum(o+Y*.61f,.03f,.107f,.06f,STALL_GOODS,14);
 }
 void deskFan(float x,float z,float height){
   V o=plane(x,z,height),face=unit(v(-.83f*a.side,.31f,-.46f)),side=unit(cross(Y,face)),up=cross(face,side);
   m.seed=goods(ENAMELLED,.72f);
   m.drum(o,.04f,.13f,.11f,STALL_GOODS,14);
   V hub=o+Y*.39f;
   m.tube(o+Y*.04f,hub-Y*.06f,.021f,.021f,STALL_GOODS,7);
   m.tube(hub-face*.13f,hub+face*.02f,.061f,.047f,STALL_GOODS,10);
   auto rim=[&](float angle,float r,float out){return hub+side*(cosf(angle)*r)+up*(sinf(angle)*r)+face*out;};
   for(int k=0;k<4;k++){
     float q=.5f*PI*k+.3f;
     m.quad(rim(q,.04f,.05f),rim(q-.24f,.19f,.03f),rim(q+.31f,.2f,.09f),rim(q+.7f,.05f,.07f),STALL_GOODS);
   }
   m.seed=goods(ZINC,.8f);
   constexpr int steps=18;
   for(int k=0;k<steps;k++){
     float q=2*PI*k/steps,w=2*PI*(k+1)/steps;
     m.tube(rim(q,.23f,.05f),rim(w,.23f,.05f),.0091f,.0091f,STALL_GOODS,5);
     m.tube(rim(q,.13f,.12f),rim(w,.13f,.12f),.0047f,.0047f,STALL_GOODS,4);
     m.tube(rim(q,.23f,.05f),rim(q,.031f,.13f),.0047f,.0047f,STALL_GOODS,4);
   }
 }
 void canvas(float x,float z,float wide,float deep,float tone){
   constexpr int n=9;
   float phase=9*d();
   auto lift=[&](float a,float b){
     float rim=fminf(fminf(a,1-a),fminf(b,1-b));
     return .047f+ease(0,.2f,rim)*(.047f*sinf(a*9.1f+2.3f*b+phase)+.031f*sinf(b*13.7f-3.1f*a+2*phase)+.071f);
   };
   auto at=[&](float a,float b){return plane(x+(a-.5f)*deep+.04f*sinf(b*7+phase),z+(b-.5f)*wide+.05f*sinf(a*5+phase),lift(a,b));};
   auto normal=[&](float a,float b){
     V n=unit(cross(at(a,b+.02f)-at(a,b-.02f),at(a+.02f,b)-at(a-.02f,b)));
     return n.y<0?-n:n;
   };
   m.seed=goods(FOLDED,tone);
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     float a=float(i)/n,b=float(j)/n,e=1.f/n;
     V p=at(a,b),q=at(a+e,b),r=at(a+e,b+e),s=at(a,b+e);
     V np=normal(a,b),nq=normal(a+e,b),nr=normal(a+e,b+e),ns=normal(a,b+e);
     m.smoothTri(p,q,r,STALL_GOODS,np,nq,nr);
     m.smoothTri(r,s,p,STALL_GOODS,nr,ns,np);
   }
   for(float a:{.08f,.92f})for(float b:{.1f,.88f}){
     m.seed=goods(CLAY,d());
     V o=at(a,b);
     slab(o+Y*.031f,X*.107f,Y*.036f,Z*.053f,STALL_GOODS);
   }
 }
 void extractor(V o){
   constexpr float radius=.263f;
   constexpr int steps=20;
   auto at=[&](float angle,float r,float out){return o+v(cosf(angle)*r,sinf(angle)*r,-out);};
   m.seed=goods(ZINC,.1f);
   m.box(o+Z*.013f,v(.67f,.63f,.071f),STALL_GOODS);
   m.seed=goods(RUBBER,.1f);
   for(int k=0;k<steps;k++)m.tri(at(0,0,.027f),at(2*PI*k/steps,radius,.027f),at(2*PI*(k+1)/steps,radius,.027f),STALL_GOODS);
   m.seed=goods(ENAMELLED,.23f);
   for(int k=0;k<3;k++){
     float q=2*PI*k/3+.4f;
     m.quad(at(q,.05f,.043f),at(q-.31f,.23f,.031f),at(q+.71f,.237f,.057f),at(q+1.3f,.06f,.049f),STALL_GOODS);
   }
   m.tube(at(0,0,.03f),at(0,0,.063f),.057f,.047f,STALL_GOODS,10);
   m.seed=goods(RUBBER,.7f);
   for(int k=0;k<steps;k++){
     float q=2*PI*k/steps,w=2*PI*(k+1)/steps;
     m.quad(at(q,radius+.023f,.024f),at(w,radius+.023f,.024f),at(w,radius,.057f),at(q,radius,.057f),STALL_GOODS);
     for(float r:{.11f,.19f})m.tube(at(q,r,.069f),at(w,r,.069f),.0061f,.0061f,STALL_GOODS,4);
   }
   m.tube(at(.5f*PI,radius,.063f),at(-.5f*PI,radius,.063f),.0073f,.0073f,STALL_GOODS,4);
 }
 void clutter(){
   constexpr float strip=-2.57f;
   float cell=length*.94f/7;
   int order=int(a.key%5),turn=a.key&8?1:-1;
   for(int k=0;k<7;k++){
     float x=strip+.31f*(d()-.5f),z=turn*(k-3)*cell+.13f*(d()-.5f);
     switch((k+order)%7){
       case 0:crates(x,z-.2f);break;
       case 1:coil(x,z);break;
       case 2:tub(x+.1f,z);break;
       case 3:folded(x,z);break;
       case 4:bucket(x,z);bricks(x+.4f,z+.2f);break;
       case 5:deskFan(x,z,.03f);break;
       default:bricks(x-.3f,z);
     }
   }
   ventilator(.57f,0);
   canvas(-2.61f,turn*.23f*length,1.93f,1.21f,a.dye==0?.7f:a.dye==1?.5f:.9f);
   for(int k:{-1,1})for(int s:{-1,1})
     extractor(plane(.52f,(k*.23f-.175f)*length)+v(.57f*s,.43f,-.011f));
   crate(spot(2.03f,-.31f*length,.2f,.05f),.41f,.29f,.57f,d());
   folded(2.05f,.13f*length);
   for(int k:{-1,1}){
     float z=k*.23f*length;
     V box=plane(-1.41f,z,.26f);
     cable(box,plane(-1.93f,z-.6f*k,.034f),-.05f,.017f,.3f);
     cable(plane(-1.93f,z-.6f*k,.034f),plane(-2.01f,-.46f*length,.037f),-.003f,.017f,.3f);
     cable(plane(1.71f,z,.37f),plane(2.4f,z+.7f,1.31f),.21f,.021f,.5f);
   }
   cable(plane(-2.01f,-.46f*length,.037f),plane(-2.2f,-.47f*length,-.4f),0,.019f,.3f);
 }
 void build(){
   if(!a.rigid()){rafters();return;}
   if(a.cover==PLANKS)planks();else sheets();
   gutter();
   clutter();
 }
};
}
