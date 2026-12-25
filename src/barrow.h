#pragma once
#include "officer.h"
#include "townsfolk.h"

namespace underworld {
inline const townsfolk::Look& porterLook(){
 static const townsfolk::Look dressed=[]{
   using namespace townsfolk;
   Look a=lookOf(JACKET,83);
   a.woman=false;a.cover=WRAP;a.locks=CROP;a.load=EMPTY;
   a.build={.136f,.109f,.095f,.097f,.004f,.985f,.484f};
   a.skin=.57f;a.key=.31f;a.leather=.43f;
   a.main=dye::pack(v(.041f,.216f,.223f));
   a.second=dye::pack(v(.531f,.461f,.337f));
   a.accent=dye::pack(v(.79f,.31f,.031f));
   a.legs=dye::pack(v(.227f,.127f,.061f));
   return a;
 }();
 return dressed;
}
struct Porter : townsfolk::Figure {
 const BarrowPose& ride;
 const townsfolk::Look& look;
 float time;
 const float scarf=dye::pack(v(.64f,.053f,.027f));
 Porter(Mesh& dst,const BarrowPose& body,float t)
 :townsfolk::Figure(dst,Z*stepBoard,porterHeight,0,porterLook(),2,true),ride(body),look(porterLook()),time(t){}
 V grip(int side)const{return gripPoint(side);}
 V pelvis()const{
   float pulse=.004f*sinf(time*3.47f)+.0016f*sinf(time*9.67f);
   float sink=.021f*ride.run+.372f*ride.lean*ride.lean+.411f*ride.push*ride.push;
   return v(.365f*ride.lean,.484f-sink+pulse,.004f*ride.run+.351f*reach());
 }
 float reach()const{return fminf(.109f,fmaxf(-.132f,ride.push));}
 V shoulder()const{
   return pelvis()+v(.284f*ride.lean,.219f+.0033f*sinf(time*4.77f),.011f+.014f*ride.run+.252f*reach());
 }
 V ankle(int s)const{return v(.091f*s,.049f,s*.068f);}
 V neckCentre()const{return shoulder()+v(.131f*ride.lean,.077f,.011f+.089f*reach());}
 townsfolk::Pose stance()const{
   float glance=ease(86.21f,86.84f,time)*(1-ease(87.49f,88.18f,time));
   float scan=ease(87.63f,88.26f,time)*(1-ease(88.89f,89.37f,time));
   townsfolk::Pose p{};
   p.hip=pelvis();p.chest=shoulder();p.neck=neckCentre();
   for(int s:{-1,1}){
     p.wrist[s>0]=grip(s)+v(.004f*s,.007f,-.031f);
     p.ankle[s>0]=ankle(s);
     p.pole[s>0]=v(.61f*s,-1,-.28f);
   }
   p.yaw=.677f*glance-.616f*scan+.055f*sinf(1.776f*time);
   p.pitch=.084f*glance-.113f+.038f*sinf(time*2.56f);
   p.pace=ride.run;p.phase=3.7f*time;
   return p;
 }
 V hip(int s)const{return pelvis()+v(s*.049f*look.build.hip/.092f,0,0);}
 V upper(int s)const{return townsfolk::shoulderOf(look,stance(),s);}
 V eyes()const{return skull(stance()).c;}
 void draw(){
   const townsfolk::Pose p=stance();
   for(int s:{-1,1}){
     V knee=kneeOf(p,s),ankle=p.ankle[s>0];
     limb(hip(s)+Y*.018f,knee,.063f,.057f,TWILL,look.legs,1.3f);
     limb(knee+Y*.013f,mix(knee,ankle,.71f),.057f,.043f,TWILL,look.legs,1.3f);
     limb(mix(knee,ankle,.63f),ankle+Y*.013f,.037f,.031f,TWILL,look.second,.7f);
     shoe(ankle,knee);
   }
   garment(p,{.347f,.143f,.127f,7,.071f},TWILL,[&](float q,float phi){
     float front=fabsf(remainderf(phi,2*PI));
     if(q>.13f&&q<.37f)return dye::shade(scarf,.86f+.21f*sinf(31*q+2*phi));
     if(q>.9f||front<(q<0?.31f:.57f))return look.second;
     return q<-.78f?look.accent:look.main;
   },1,.013f);
   V knot=p.spine(.24f)+v(.089f,0,.031f);
   ball(knot,v(.021f,.023f,.023f),TWILL,scarf);
   for(int k:{0,1}){
     V tail=knot+v(.021f+.011f*k,-.127f-.043f*k,-.061f*ride.run-.027f*k+.011f*sinf(7.3f*time+k));
     limb(knot,tail,.013f,.024f,TWILL,dye::shade(scarf,k?.77f:1.f),1,.37f);
   }
   V bag=p.hip+v(-.127f,-.037f,-.027f);
   crate(bag,v(.047f,.099f,.121f),BOOT,.43f);
   crate(bag+v(-.019f,.021f,0),v(.019f,.063f,.127f),BOOT,.71f);
   for(int s:{-1,1}){
     m.seed=.47f;
     V over=p.chest+v(.061f,.057f,.019f*s);
     cord(bag+v(.007f,.047f,.043f*s),mix(bag,over,.5f)+Z*(.117f*s),.0087f,BOOT);
     cord(mix(bag,over,.5f)+Z*(.117f*s),over,.0087f,BOOT);
   }
   for(int s:{-1,1})arm(p,s,townsfolk::WIDE,look.second,true);
   head(p,time);
   V neck=p.neck;
   m.seed=scarf;
   for(int k=0;k<4;k++){
     V q=neck-Y*(.009f*k);
     oval<18>(q,X*(.075f+.003f*k),Y*.022f+X*(.004f*k),Z*.076f,KNIT,5);
   }
   auto ribbon=[&](int i,int j,int face){
     float f=i/19.f;
     float u=(j-4)*.25f;
     float ripple=f*ride.run*sinf(9.71f*f-11*time);
     float angle=-.67f+.44f*sinf(4.7f*f+time*8.15f)+1.93f*f+.36f*ripple;
     float width=(.036f-.014f*f)*u;
     float fold=.0076f*cosf(5.83f*u+f*6.4f+time*3.1f)*(.41f+.59f*f)+.00137f*face;
     V normal=v(cosf(angle),sinf(angle),0);
     V across=v(-sinf(angle),cosf(angle),0);
     V position=neck+v(.051f+.057f*f+.021f*ripple-.267f*ride.lean*f*f,
                        -.017f-f*(.368f-.178f*ride.run)+.052f*ripple,
                        -.04f-.136f*sinf(1.69f*f)-.17f*f*ride.run+.031f*ripple);
     position.z-=.026f*f*(1-u*u);
     return world(position+across*width+normal*fold);
   };
   for(int i=0;i<19;i++){
     m.seed=i==16||i==18?look.second:scarf;
     for(int s:{-1,1}){
       for(int j=0;j<8;j++){
          V a=ribbon(i,j,s),b=ribbon(i,j+1,s),c=ribbon(i+1,j+1,s),d=ribbon(i+1,j,s);
          if(s>0)m.quad(a,b,c,d,KNIT);else m.quad(b,a,d,c,KNIT);
       }
       int edge=s<0?0:8;
       m.quad(ribbon(i,edge,-1),ribbon(i,edge,1),ribbon(i+1,edge,1),ribbon(i+1,edge,-1),KNIT);
     }
   }
   for(int j=0;j<8;j++)m.quad(ribbon(19,j,-1),ribbon(19,j,1),ribbon(19,j+1,1),ribbon(19,j+1,-1),KNIT);
 }
};
struct Barrow : wardrobe::Form {
 static constexpr float axleLine=.131f,axleHeight=-.097f,wheelRadius=.383f;
 float roll;
 Barrow(Mesh& dst,float t):wardrobe::Form{{dst,rgb(0),1,1,0}},roll(1.7f*fmaxf(0,t-dispatch)){}
 void strut(V a,V b,float w,U mat){m.beam(world(a),world(b),w,mat);}
 void ring(V p,float h,float r,float top,U mat){m.drum(world(p),h,r,top,mat,20);}
 void rod(V a,V b,float r,U mat,int sides=12){m.tube(world(a),world(b),r,r,mat,sides);}
 template<int N>
 void line(const V (&path)[N],float r,U mat){for(int k=1;k<N;k++)rod(path[k-1],path[k],r,mat,6);}
 void nacelle(int s,int j){
   V p=v(.439f*s,-.199f,j>0?.936f:-.831f);
   m.seed=.281f;
   ring(p-Y*.27f,.087f,.169f,.226f,FREIGHT_JOIST);
   ring(p-Y*.191f,.145f,.206f,.258f,FREIGHT_GATE);
   ring(p-Y*.051f,.096f,.262f,.261f,FREIGHT_JOIST);
   ring(p+Y*.036f,.079f,.26f,.214f,FREIGHT_GATE);
   m.seed=.627f;
   ring(p-Y*.163f,.042f,.236f,.243f,FREIGHT_YELLOW);
   for(int i=0;i<12;i++){
     float a=2*PI*i/12;
     V q=v(sinf(a),0,cosf(a));
     strut(p+q*.219f-Y*.181f,p+q*.262f+Y*.024f,.021f,BRONZE);
   }
   m.seed=runnerLamp;
   ring(p-Y*.25f,.015f,.213f,.219f,FREIGHT_LIGHT);
   V casing=v(.429f*s,-.11f,j>0?1.311f:-1.188f);
   m.seed=.319f;
   box(casing,v(.21f,.153f,.14f),FREIGHT_GATE);
   box(casing+Z*(j*.073f),v(.171f,.107f,.033f),INK);
   m.seed=j>0?runnerLamp:runnerTail;
   box(casing+v(0,.013f,j*.095f),v(.133f,.071f,.02f),FREIGHT_LIGHT);
 }
 void wheel(int s){
   constexpr int parts=20,spokes=10;
   const V hub=v(.627f*s,axleHeight,axleLine);
   auto at=[&](float turn,float r,float x){return hub+v(x,r*cosf(turn+roll),r*sinf(turn+roll));};
   auto band=[&](float inner,float outer,float wide,U mat){
     for(int k=0;k<parts;k++){
       float a=2*PI*k/parts,b=2*PI*(k+1)/parts;
       m.quad(world(at(a,outer,-wide)),world(at(b,outer,-wide)),world(at(b,outer,wide)),world(at(a,outer,wide)),mat);
       m.quad(world(at(a,inner,wide)),world(at(b,inner,wide)),world(at(b,inner,-wide)),world(at(a,inner,-wide)),mat);
       for(float x:{-wide,wide})m.quad(world(at(a,inner,x)),world(at(a,outer,x)),world(at(b,outer,x)),world(at(b,inner,x)),mat);
     }
   };
   auto spoke=[&](float a,float r0,float r1,float w,U mat){
     V side=v(0,-sinf(a+roll),cosf(a+roll))*w;
     const V ring[]={X*w+side,side-X*w,-X*w-side,X*w-side};
     for(int k=0;k<4;k++){
       V p=ring[k],q=ring[(k+1)%4];
       m.quad(world(at(a,r0,0)+p),world(at(a,r1,0)+p),world(at(a,r1,0)+q),world(at(a,r0,0)+q),mat);
     }
     m.quad(world(at(a,r0,0)+ring[0]),world(at(a,r0,0)+ring[1]),world(at(a,r0,0)+ring[2]),world(at(a,r0,0)+ring[3]),mat);
   };
   m.seed=.71f;
   band(.297f,.361f,.031f,FREIGHT_YELLOW);
   m.seed=.13f;
   band(.359f,wheelRadius,.034f,FREIGHT_JOIST);
   for(int k=0;k<spokes;k++){
     float a=2*PI*(k+.5f)/spokes;
     m.seed=.67f;
     spoke(a,.061f,.307f,.0235f,FREIGHT_YELLOW);
     m.seed=.34f;
     spoke(a,.267f,.301f,.0317f,BRONZE);
   }
   m.seed=.31f;
   rod(hub-X*(.051f*s),hub+X*(.059f*s),.089f,FREIGHT_GATE);
   m.seed=.47f;
   for(float x:{-.043f,.041f})rod(hub+X*(s*(x-.011f)),hub+X*(s*(x+.011f)),.097f,BRONZE);
   rod(hub+X*(.057f*s),hub+X*(.107f*s),.047f,BRASS);
   for(int j=0;j<3;j++){
     float half=.327f-.083f*j;
     auto leaf=[&](float u){return v(.507f*s,axleHeight+.047f+.021f*j-.061f*(1-u*u)*(1-.2f*j),axleLine+half*u);};
     m.seed=.3f+.1f*j;
     for(int k=-2;k<2;k++)strut(leaf(k*.5f),leaf(k*.5f+.5f),.031f,BRONZE);
   }
 }
 void chassis(){
   for(int i=0;i<6;i++){
     m.seed=.21f+.61f*rnd(6011+i);
     box(v((i-2.5f)*.178f,-.023f,.05f+.021f*(rnd(6031+i)-.5f)),v(.169f,.046f,2.39f),FREIGHT_FLOOR);
   }
   m.seed=.27f;
   for(float z:{-1.09f,-.52f,.47f,1.19f})box(v(0,-.081f,z),v(1.03f,.071f,.093f),FREIGHT_JOIST);
   for(int s:{-1,1}){
     m.seed=.351f;
     box(v(s*.427f,-.121f,.05f),v(.081f,.149f,2.39f),FREIGHT_GATE);
     m.seed=.619f;
     box(v(s*.543f,-.027f,.05f),v(.027f,.063f,2.42f),FREIGHT_YELLOW);
     for(int j:{-1,1})nacelle(s,j);
     wheel(s);
     m.seed=.43f;
     for(int i=0;i<4;i++){
       float z=.037f+.403f*i;
       box(v(s*.557f,.121f,z),v(.037f,.427f,.057f),FREIGHT_GATE);
       box(v(s*.563f,-.031f,z),v(.047f,.047f,.081f),BRONZE);
     }
     m.seed=.67f;
     box(v(s*.533f,.103f,.643f),v(.027f,.151f,1.263f),FREIGHT_GATE);
     m.seed=.53f;
     box(v(s*.533f,.253f,.643f),v(.027f,.109f,1.263f),FREIGHT_GATE);
     m.seed=.7f;
     box(v(s*.541f,.323f,.643f),v(.053f,.033f,1.283f),FREIGHT_YELLOW);
     const V rail[]={v(s*.527f,.013f,-1.088f),v(s*.527f,.361f,-1.031f),v(s*.527f,.361f,-.263f),v(s*.527f,.013f,-.207f)};
     m.seed=.44f;
     line(rail,.021f,BRASS);
     rod(v(s*.527f,.013f,-.647f),v(s*.527f,.361f,-.647f),.015f,BRASS,6);
   }
   m.seed=.23f;
   rod(v(-.6f,axleHeight,axleLine),v(.6f,axleHeight,axleLine),.041f,FREIGHT_JOIST);
   m.seed=.67f;
   box(v(0,.103f,1.267f),v(1.09f,.151f,.029f),FREIGHT_GATE);
   m.seed=.7f;
   box(v(0,.193f,1.267f),v(1.11f,.033f,.047f),FREIGHT_YELLOW);
   box(v(0,-.089f,-1.166f),v(1.05f,.073f,.043f),FREIGHT_YELLOW);
   m.seed=.31f;
   box(v(0,-.053f,-1.201f),v(.271f,.143f,.027f),FREIGHT_WALL);
   for(int k:{-2,-1,1})box(v(.043f*k,-.053f,-1.217f),v(.021f,.067f,.007f),INK);
 }
 void controls(const Porter& driver){
   m.seed=.127f;
   V base=v(0,.033f,-.023f),clamp=handle();
   strut(base,clamp,.06f,FREIGHT_JOIST);
   strut(base,mix(base,clamp,.48f),.121f,FREIGHT_GATE);
   strut(mix(base,clamp,.45f),mix(base,clamp,.50f),.134f,FREIGHT_YELLOW);
   rod(clamp-X*.363f,clamp+X*.363f,.026f,BRONZE);
   for(int s:{-1,1}){
     V tip=driver.grip(s)*porterHeight+Z*stepBoard;
     rod(tip-X*.064f,tip+X*.064f,.03f,BOOT);
     strut(clamp+X*(s*.19f),mix(base,clamp,.8f),.021f,BRONZE);
     box(tip+X*(s*.082f),v(.041f,.062f,.062f),FREIGHT_YELLOW);
   }
   box(clamp+Z*.048f,v(.237f,.13f,.073f),FREIGHT_GATE);
   m.seed=tillerLens;
   box(tillerLight(),v(.158f,.031f,.034f),FREIGHT_LIGHT);
 }
 void pallet(V p,int lot,bool open){
   m.seed=.09f+.31f*rnd(6101+lot);
   box(p+Y*.129f,v(.437f,.251f,.509f),FREIGHT_JOIST);
   for(int s:{-1,1}){
     m.seed=.09f+.31f*rnd(6101+lot);
     for(int j:{-1,1})box(p+v(s*.231f,.161f,j*.247f),v(.041f,.321f,.057f),FREIGHT_GATE);
     for(int i=0;i<3;i++){
       m.seed=.05f+.36f*rnd(6143+lot*7+i);
       box(p+v(s*.231f,.057f+.105f*i,0),v(.031f,.079f,.509f),FREIGHT_GATE);
       box(p+v(0,.057f+.105f*i,s*.259f),v(.461f,.079f,.031f),FREIGHT_GATE);
     }
   }
   if(!open)return;
   Dice rng{hash32(53821+lot)};
   for(int j=0;j<2;j++)for(int x=0;x<3-j;x++)for(int z=0;z<4-j;z++){
     float r=.061f+.011f*rng();
     m.seed=(lot%3==0?.098f:lot%3==1?.269f:.541f)+.091f*rng();
     V centre=p+v((x-1+.5f*j)*.123f+.013f*rng(),.303f+.099f*j+.012f*rng(),(z-1.5f+.5f*j)*.121f);
     oval<8>(centre,X*r,Y*(r*1.07f)+X*(.017f*rng()),Z*r,PRODUCE,4);
   }
 }
 void bolt(V a,V b,float r,V hue){
   m.seed=dye::pack(hue);
   rod(a,b,r,TWILL,14);
   m.seed=dye::pack(hue*.31f+rgb(.23f));
   V along=unit(b-a);
   rod(a-along*.007f,a,r*.77f,TWILL,12);rod(b,b+along*.007f,r*.77f,TWILL,12);
   m.seed=dye::pack(hue*.43f);
   rod(a-along*.013f,a,r*.37f,TWILL,8);rod(b,b+along*.013f,r*.37f,TWILL,8);
   m.seed=dye::pack(rope);
   for(float u:{.17f,.79f}){V p=mix(a,b,u);rod(p-along*.017f,p+along*.017f,r+.009f,KNIT,14);}
 }
 void sack(V foot,V size,V hue,float turn){
   m.seed=dye::pack(hue);
   V side=v(cosf(turn),0,sinf(turn)),front=v(-sinf(turn),0,cosf(turn));
   loft<14>(8,TWILL,[&](int j,float phi,float s,float c){
     constexpr float rise[]={0,.03f,.17f,.39f,.61f,.79f,.89f,.93f,1.07f},girth[]={.81f,.96f,1.04f,1,.89f,.59f,.21f,.19f,.33f};
     float fold=1+(j>4?.09f:.027f)*sinf(5*phi+j);
     return foot+Y*(size.y*rise[j])+side*(s*size.x*girth[j]*fold)+front*(c*size.z*girth[j]*fold);
   });
   m.seed=dye::pack(rope);
   ring(foot+Y*(size.y*.89f),size.y*.05f,size.x*.27f,size.x*.27f,KNIT);
 }
 static constexpr V rope{.67f,.51f,.23f};
 void lash(std::initializer_list<V> path){
   m.seed=dye::pack(rope);
   const V* p=path.begin();
   for(size_t k=1;k<path.size();k++)rod(p[k-1],p[k],.0147f,KNIT,6);
   for(V end:{p[0],p[path.size()-1]}){
     m.seed=dye::pack(rope*.8f);
     oval<8>(end,X*.031f,Y*.037f,Z*.031f,KNIT,4);
     m.seed=.4f;
     box(end-Y*.043f,v(.047f,.041f,.061f),BRONZE);
   }
 }
 void loadBed(float t){
   for(int j=0;j<2;j++){
     float z=.327f+.591f*j;
     for(int i=0;i<2;i++)pallet(v(-.257f,.006f+.323f*i,z),11+3*j+i,false);
     for(int i=0;i<2-j;i++)pallet(v(.257f,.006f+.323f*i,z),j?21:15+i,i==1);
   }
   const float cloth=dye::pack(v(.053f,.107f,.273f)),stripe=dye::pack(v(.531f,.443f,.283f));
   auto tarp=[&](int j,int i){
     constexpr V fold[]={{-.549f,.207f,0},{-.541f,.409f,0},{-.519f,.671f,0},{-.387f,.693f,0},{-.197f,.689f,0},{-.013f,.683f,0},{.007f,.547f,0}};
     float u=i/9.f,ripple=(j<2?.019f:.007f)*sinf(17*u+2.3f*j);
     return world(fold[j]+v(-ripple*(j<3),ripple*(j>2)-(j==0?.031f*sinf(9*u+.7f):0),.023f+1.21f*u));
   };
   for(int j=0;j<6;j++)for(int i=0;i<9;i++){
     m.seed=j==1||j==4?stripe:cloth;
     m.quad(tarp(j,i),tarp(j,i+1),tarp(j+1,i+1),tarp(j+1,i),TWILL);
   }
   bolt(v(-.423f,.773f,-.057f),v(-.419f,.773f,1.171f),.079f,v(.59f,.047f,.031f));
   bolt(v(-.257f,.771f,.013f),v(-.253f,.771f,1.247f),.077f,v(.043f,.297f,.273f));
   bolt(v(-.093f,.773f,-.093f),v(-.097f,.773f,1.113f),.079f,v(.71f,.379f,.057f));
   bolt(v(-.341f,.909f,-.023f),v(-.331f,.909f,1.147f),.073f,v(.107f,.091f,.361f));
   bolt(v(-.173f,.907f,.049f),v(-.181f,.907f,1.193f),.073f,v(.573f,.463f,.301f));
   sack(v(.147f,.329f,.923f),v(.127f,.367f,.217f),v(.427f,.319f,.181f),.13f);
   sack(v(.379f,.329f,.897f),v(.121f,.319f,.207f),v(.517f,.437f,.293f),-.17f);
   lash({v(-.571f,.193f,.133f),v(-.527f,.731f,.187f),v(-.411f,.993f,.293f),v(-.257f,1.001f,.401f),v(-.093f,.989f,.503f),v(.031f,.807f,.601f),v(.257f,.667f,.767f),v(.443f,.611f,.913f),v(.539f,.437f,1.021f),v(.573f,.193f,1.093f)});
   lash({v(-.571f,.193f,1.107f),v(-.527f,.731f,1.047f),v(-.411f,.993f,.941f),v(-.257f,1.001f,.833f),v(-.093f,.989f,.731f),v(.031f,.807f,.637f),v(.257f,.713f,.609f),v(.489f,.657f,.603f),v(.573f,.193f,.597f)});
   lash({v(.573f,.193f,.077f),v(.501f,.673f,.113f),v(.257f,.853f,.163f),v(.013f,.857f,.217f),v(-.107f,.871f,.231f)});
   lash({v(.573f,.193f,.553f),v(.501f,.673f,.519f),v(.257f,.853f,.467f),v(.013f,.857f,.431f),v(-.107f,.871f,.423f)});
 }
};
inline void deliver(Mesh& m,float t){
 auto ride=barrowAt(t);
 Barrow cart(m,t);
 Porter porter(m,ride,t);
 size_t start=m.faces.size(),normal=m.smoothing.size(),head=m.portraits.size();
 cart.chassis();
 cart.controls(porter);
 cart.loadBed(t);
 porter.draw();
 for(size_t j=start*3;j<m.vertices.size();j++)m.vertices[j]=ride.point(m.vertices[j]);
 for(size_t j=start;j<m.faces.size();j++)m.faces[j].normal=ride.direction(m.faces[j].normal);
 for(size_t j=normal;j<m.smoothing.size();j++){
   auto& f=m.smoothing[j];
   f={ride.direction(f.a),ride.direction(f.b),ride.direction(f.c)};
 }
 for(size_t j=head;j<m.portraits.size();j++){
   auto& p=m.portraits[j].head;
   p={ride.point(p.o),ride.direction(p.f),ride.direction(p.r),ride.direction(p.u)};
 }
}
}
