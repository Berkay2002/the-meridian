#pragma once
#include "carrier_kit.h"

namespace foundry {
struct Well {
 V base,point,pump;
 float finish,reach,radius;
 int index;
 bool hot;
};
inline std::array<Well,wellCount> wellLayout(int side){
 std::array<Well,wellCount> row;
 Dice d{hash32(7793+17*side)};
 for(int i=0;i<wellCount;i++){
   V b=wellBase(i,side);
   float finish=.23f+.5f*d(),reach=9+2.6f*d();
   V point=fanAxis(i,side)-Y*(.21f*d());
   V pump=b-Z*(i%2?18.f:-18.f)-Y*11;
   row[i]={b,point,pump,finish,reach,8.65f+.94f*d(),i*11+side,wellLit(i)};
 }
 return row;
}
enum Module{CARGO,PUMPS,GEAR,COOLER};
constexpr Module berths[wellCount][2]={{CARGO,CARGO},{PUMPS,CARGO},{GEAR,GEAR},{CARGO,COOLER},{PUMPS,CARGO},{COOLER,COOLER}};
inline int rotorBlades(int i){return i<3?7:9;}
inline float rotorTurn(const Well& w,float t){
 float rate=(w.point.z<0?3.47f:2.71f)*9/w.radius;
 return 2*PI*rate*(t-65)*(w.base.x>0?1:-1);
}
constexpr float rotorRise=2.05f;

struct Wells:Kit {
 int side;
 V s()const{return X*float(side);}

 void tanks(const Well& w,bool hull){
   for(int k=-1;k<=1;k++){
     V a=w.base+s()*(k*5.4f);
     m.seed=k==0?.83f:.31f+.4f*w.finish;
     if(hull){
       for(int j=0;j<4;j++)pipe(a+Z*(-42+21.f*j),a+Z*(-21+21.f*j),6.48f,6.48f,k==0?VITREOUS:PLATE,36);
       for(int e:{-1,1}){
         m.tube(a+Z*(42.f*e),a+Z*(44.3f*e),6.48f,5.2f,PLATE,36);
         m.tube(a+Z*(44.3f*e),a+Z*(45.6f*e),5.2f,2.9f,PLATE,36);
       }
       continue;
     }
     for(int j=-4;j<=4;j++){
       V p=a+Z*(9.9f*j+1.3f*k);
       m.seed=.35f+.3f*d();
       m.tube(p-Z*.36f,p+Z*.36f,6.68f,6.68f,j%2?CARRIER_STEEL:PLATE,28);
       if((j+k)%2==0){
         m.box(p-Y*6.79f,v(1.6f,.42f,1.1f),CARRIER_STEEL);
         stud(p-Y*6.8f-X*1.1f,p-Y*6.8f+X*1.1f,.17f,CARRIER_CHROME);
       }
     }
     V front=a-Z*45.6f;
     flange(front,Z,1.3f,CARRIER_STEEL,.26f);
     m.seed=.4f;
     m.tube(front-Z*1.1f,front,1.3f,1.3f,CARRIER_SAFETY,18);
     word(a+v(-1.4f,-3.1f,-45.75f),X,Y,.19f,w.index*3+k,3);
   }
 }
 void radiator(const Well& w){
   V a=w.base+s()*9.62f-Y*2;
   m.seed=.2f;
   pipe(a-Z*38,a+Z*38,3.6f,3.6f,SOCKET,20);
   for(int k=0;k<30;k++){
     V p=a+Z*(-36.5f+2.52f*k);
     m.seed=.18f+.3f*d();
     m.tube(p-Z*.13f,p+Z*.13f,k%6==0?4.35f:4.12f,k%6==0?4.35f:4.12f,k%6?RADIATOR:CARRIER_STEEL,22);
   }
   for(int k=0;k<4;k++){
     V q=w.base+s()*11-Y*6+Z*(k*16.f-29);
     finish(.4f,.7f);
     m.beam(q-s()*2-Y*3,q+s()*1.4f+Y*2,.9f,PLATE);
     m.beam(q-s()*2-Y*3,q-s()*2-Y*.4f,.5f,CARRIER_STEEL);
     bulkhead(q-Y*2.1f-Z*.5f,unit(-Y-Z*.7f),.31f);
   }
 }
 void outriggers(const Well& w){
   for(int k:{-1,1}){
     V a=w.base+Z*(k*34.f),foot=a+s()*(w.reach-.92f);
     float tip=w.base.x+float(side)*(w.reach-1.6f);
     float inner=side*5.1f;
     girder(a.z,fminf(inner,tip),fmaxf(inner,tip),-6.4f,3.9f,PLATE);
     m.seed=.44f;
     m.box(foot-Y*3.4f,v(2.1f,15.4f,2.2f),VITREOUS);
     for(int j=0;j<4;j++)m.box(foot+Y*(-9.6f+3.9f*j),v(2.4f,.46f,2.5f),CARRIER_STEEL);
     m.seed=.8f;
     m.box(foot-Y*11.3f,v(2.3f,1.9f,2.4f),CARRIER_SAFETY);
     dented(foot-X*1.35f-Y*12.1f,foot+X*1.35f-Y*12.1f,.9f,2.7f,.21f,CARRIER_RUBBER,4);
     for(int j=0;j<5;j++)m.box(foot-Z*1.27f+Y*(-7.8f+1.1f*j),v(1.7f,.62f,.42f),CARRIER_RUBBER);
     m.seed=.46f;
     m.beam(foot+Y*4.6f,a+s()*3+Y*10,3.1f,PLATE);
     ram(a+s()*(w.reach-6.3f)-Y*7.1f-Z*1.1f,foot-Y*9.2f-Z*1.35f,.36f,.58f);
     hose(a+s()*(w.reach-7)-Y*7.6f-Z*1.1f,foot-Y*4.4f-Z*1.3f,1.3f,.11f);
     m.seed=side<0?.05f:.45f;
     m.box(foot-Y*5.2f-Z*1.5f-s()*.4f,v(.62f,.44f,.35f),CARRIER_STEEL);
     m.box(foot-Y*5.2f-Z*1.7f-s()*.4f,v(.36f,.24f,.12f),CARRIER_SIGNAL);
     plaque(a+s()*(w.reach-4.4f)-Y*8.3f-Z*.42f,X,Y,.17f,w.index*5+k,3);
   }
 }

 void fan(const Well& w){
   V p=w.point;
   float r=w.radius;
   auto at=[&](float a){return X*cosf(a)+Z*sinf(a);};
   auto turn=[&](float r0,float y0,float r1,float y1,U mat,int n=56,int skip=0){
     for(int k=0;k<n;k++){
       if(skip&&k%skip==0)continue;
       V a=at(k*2*PI/n),b=at((k+1)*2*PI/n);
       m.quad(p+a*(r0*r)+Y*y0,p+b*(r0*r)+Y*y0,p+b*(r1*r)+Y*y1,p+a*(r1*r)+Y*y1,mat);
     }
   };
   m.seed=w.finish;
   turn(1.1f,6.6f,1.1f,2.3f,PLATE);
   turn(1.1f,2.3f,1.05f,1.02f,PLATE);
   turn(1.05f,1.02f,1.0f,.14f,CARRIER_HOT);
   turn(1.0f,.14f,.955f,0,CARRIER_HOT);
   turn(.955f,0,.91f,.19f,CARRIER_HOT);
   turn(.91f,.19f,.865f,1.24f,CARRIER_HOT);
   turn(.865f,1.24f,.845f,3.7f,SOCKET);
   turn(.86f,3.7f,.25f,3.7f,SOCKET,28);
   turn(.84f,1.3f,.79f,1.38f,COIL,56,7);
   for(int k=0;k<14;k++){
     float a=(k+.37f)*PI/7;
     V u=at(a),c=p+u*(1.075f*r);
     finish(.35f,.72f);
     m.box(c+Y*1.8f,v(1.31f,2.2f,.62f),k%5?CARRIER_STEEL:VITREOUS,PI*.5f-a);
     stud(c+u*.4f+Y*.63f,c+u*.4f+Y*.98f,.21f,CARRIER_CHROME);
     stud(c-u*(.107f*r)+Y*.03f,c-u*(.107f*r)-Y*.07f,.14f,CARRIER_STEEL);
   }
   if(w.hot){
     m.seed=.5f;
     turn(.81f,1.5f,.43f,1.5f,KEEL_ARC,48,8);
   }
   constexpr int vanes=22;
   for(int k=0;k<vanes;k++){
     float a=k*2*PI/vanes;
     m.seed=.3f+.4f*rnd(w.index*37+k);
     V last[4];
     for(int j=0;j<=4;j++){
       float s0=j/4.f,radius=mix(.31f,.875f,s0)*r,sweep=a+.34f*s0*s0,twist=mix(.95f,.42f,s0);
       V u=at(sweep),tangent=X*(-sinf(sweep))+Z*cosf(sweep);
       V blade=tangent*sinf(twist)+Y*cosf(twist),thick=unit(cross(u,blade))*.045f;
       V c=p+u*radius+Y*.72f,h=blade*mix(.51f,.68f,s0);
       V now[4]={c-h-thick,c-h+thick,c+h+thick,c+h-thick};
       if(j>0)for(int q=0;q<4;q++)m.quad(last[q],last[(q+1)%4],now[(q+1)%4],now[q],CARRIER_HOT);
       for(int q=0;q<4;q++)last[q]=now[q];
     }
   }
   m.seed=.52f;
   m.tube(p+Y*.06f,p+Y*1.7f,.29f*r,.33f*r,PLATE,32);
   m.tube(p-Y*.12f,p+Y*.06f,.235f*r,.27f*r,CARRIER_HOT,32);
   m.tube(p-Y*.19f,p-Y*.1f,.13f*r,.13f*r,CARRIER_SAFETY,18);
   for(int k=0;k<10;k++){
     V c=p+at(k*PI/5)*(.2f*r);
     stud(c-Y*.2f,c-Y*.1f,.12f,CARRIER_CHROME);
   }
   for(int k=0;k<4;k++){
     float a=(k+.5f)*PI*.5f;
     V u=at(a),lug=p+u*(1.12f*r)+Y*2.7f;
     m.box(lug,v(1.5f,1.6f,1.2f),CARRIER_SAFETY,PI*.5f-a);
     ram(lug+Y*.3f,p+u*(1.36f*r)+Y*7.4f,.31f,.5f);
     m.beam(p+u*(1.09f*r)+Y*4.7f,p+u*(.72f*r)+Y*8.4f,.8f,PLATE);
   }
   for(int k:{-1,1}){
     float a=-PI*.5f+k*.42f;
     V from=p+at(a)*(1.1f*r)+Y*3.1f;
     hose(from,from-Z*4.1f+Y*4.6f,1.1f,.17f);
   }
   word(p+v(-1.6f,2.95f,-1.115f*r),X,Y,.2f,w.index*7+2,3);
 }
 void rotor(const Well& w,float t){
   V p=w.point+Y*rotorRise;
   int blades=rotorBlades((w.index-side)/11);
   float start=rotorTurn(w,t);
   auto at=[&](float a){return X*cosf(a)+Z*sinf(a);};
   for(int k=0;k<blades;k++){
     float a=start+k*2*PI/blades;
     m.seed=k==0?.84f:.35f;
     V last[2];
     for(int j=0;j<=3;j++){
       float s0=j/3.f,radius=mix(.26f,.83f,s0)*w.radius,half=mix(.21f,.29f,s0);
       V lead=p+at(a+half)*radius+Y*.43f,trail=p+at(a-half)*radius-Y*.31f;
       if(j>0)m.quad(last[0],lead,trail,last[1],CARRIER_STEEL);
       last[0]=lead;last[1]=trail;
     }
   }
 }

 void pallet(V c,float w,float l){
   for(int k:{-1,1}){
     finish(.38f,.7f);
     dented(c+v(-w*.5f,.5f,k*l*.5f),c+v(w*.5f,.5f,k*l*.5f),1.2f,.8f,.12f,PLATE,8);
     for(int j=0;j<3;j++){
       V a=c+v(k*w*.5f,-.1f,l*(j/3.f-.5f)+.3f);
       m.box(a+Z*(l/6-.3f),v(.7f,1.1f,l/3-.6f),PLATE);
       m.box(a-Z*.3f,v(.96f,1.36f,.62f),CARRIER_STEEL);
     }
     for(int j:{-1,1}){
       V q=c+v(j*w*.5f,0,k*l*.5f);
       m.seed=.8f;
       m.box(q,v(1.3f,1.5f,1.3f),CARRIER_SAFETY);
       m.beam(q+Y*.6f,q+Y*4.3f,.7f,PLATE);
       stud(q-Y*.74f,q-Y*.95f,.34f,CARRIER_STEEL);
     }
   }
   rivets(c+v(-w*.45f,.1f,-l*.5f-.41f),c+v(w*.45f,.1f,-l*.5f-.41f),.55f,.085f,-Z);
 }
 void cargo(const Well& w){
   V c=w.pump+Y*.9f;
   pallet(c,14.6f,21.4f);
   for(int k:{-1,1})for(int j=0;j<5;j++){
     m.seed=.42f;
     m.box(c+v(4.7f*k,.15f,-8.4f+4.2f*j),v(.7f,.85f,3.7f),CARRIER_STEEL);
   }
   constexpr float liveries[]={.06f,.21f,.38f,.55f,.71f,.88f};
   int start=int(6*d()),gap=1+d.choose(4);
   for(int j=0;j<5;j++){
     V q=c+v(.24f*(d()-.5f),-1.86f,-8.4f+4.2f*j);
     if(j!=gap){
       container(q,12.4f,liveries[(start+j*5)%6],w.index*13+j*7+2*side);
       for(int s:{-1,1})for(int k:{-1,1}){
         V clamp=q+v(s*4.7f,1.62f,k*1.24f);
         m.box(clamp,v(.62f,.5f,.42f),CARRIER_SAFETY);
         stud(clamp-Y*.5f-X*.42f,clamp-Y*.5f+X*.42f,.11f,CARRIER_CHROME);
       }
     }else{
       for(int s:{-1,1}){
         V hang=q+X*(s*4.7f);
         m.beam(hang+Y*1.4f,hang+Y*.2f+Z*.4f,.21f,CARRIER_SAFETY);
         m.box(hang+Y*.05f+Z*.4f,v(.55f,.31f,.7f),CARRIER_STEEL);
       }
       winch(q+Y*1.3f,3.4f,1.1f);
     }
   }
   V front=c+v(0,-1.86f,-10.2f);
   for(int s:{-1,1}){
     pipe(front+v(s*5.9f,1.7f,.1f),front+v(s*1.7f,-1.2f,.2f),.055f,.055f,CARRIER_CHROME,6);
     pipe(front+v(s*1.7f,1.7f,.1f),front+v(s*5.9f,-1.2f,.2f),.055f,.055f,CARRIER_CHROME,6);
   }
 }
 void pumps(const Well& w){
   V c=w.pump+Y*.7f;
   pallet(c,14.6f,21.4f);
   for(int j=0;j<3;j++){
     V q=c+v(-3.6f*side,.5f,-6.2f+6.1f*j);
     m.seed=j==1?.9f:.3f;
     m.tube(q-X*2.1f,q+X*2.1f,1.55f,1.55f,j==1?VITREOUS:PLATE,24);
     for(int e:{-1,1}){
       flange(q+X*(2.1f*e),X,1.42f,CARRIER_STEEL,.2f);
       m.tube(q+X*(2.2f*e),q+X*(2.8f*e),1.2f,.7f,CARRIER_STEEL,20);
     }
     V motor=q+X*(3.1f*side);
     m.seed=.45f;
     m.tube(motor,motor+X*(3.4f*side),1.05f,1.05f,CARRIER_SAFETY,20);
     for(int k=0;k<9;k++)m.tube(motor+X*(side*(.34f+.34f*k)),motor+X*(side*(.45f+.34f*k)),1.21f,1.21f,RADIATOR,18);
     m.box(motor+v(1.7f*side,-1.23f,0),v(1.1f,.5f,.9f),CARRIER_STEEL);
     bulkhead(motor+v(3.4f*side,-.2f,0),X*float(side),.16f);
     m.seed=.2f+.3f*j;
     V start=q-Y*1.2f-X*(1.1f*side);
     const V feed[]={start,start-Y*1.24f,start-Y*1.24f+Z*2.9f,start+Z*2.9f+Y*1.9f};
     route(feed,.34f,CARRIER_PIPE,12);
     valve(start-Y*1.24f+Z*1.5f,Z,.34f,-X*float(side),1.02f);
     flange(start-Y*.4f,Y,.34f,CARRIER_STEEL);
   }
   float hinge=c.y-.7f,rear=c.z+10.6f;
   m.seed=.62f;
   V leaf=v(c.x,hinge-1.5f,rear);
   m.box(leaf,v(13.2f,2.9f,.24f),PLATE);
   for(int k=0;k<6;k++)m.box(leaf+v(-5.5f+2.2f*k,0,-.2f),v(.26f,2.7f,.21f),CARRIER_STEEL);
   m.seed=.8f;
   m.box(leaf-Y*1.33f-Z*.2f,v(13.2f,.36f,.22f),CARRIER_SAFETY);
   for(int k:{-1,1}){
     m.tube(v(c.x+k*5.2f-1,hinge,rear),v(c.x+k*5.2f+1,hinge,rear),.24f,.24f,CARRIER_CHROME,10);
     ram(v(c.x+k*6.1f,hinge+.4f,rear-2.7f),v(c.x+k*6.1f,hinge-1.9f,rear-.2f),.17f);
   }
   m.seed=.2f;
   word(leaf+v(-3.2f,-.45f,-.17f),X,Y,.21f,w.index*17+5,5);
   V lamp=workLamp((w.index-side)/11,side);
   m.box(lamp+Y*.42f,v(1.9f,.32f,.7f),CARRIER_STEEL);
   m.box(lamp+Y*.2f,v(1.6f,.16f,.46f),CARRIER_BULB);
   m.beam(lamp+Y*.5f,lamp+Y*2.7f,.16f,CARRIER_STEEL);
   V a=v(c.x-6.4f,c.y-2.72f,c.z-9.3f),b=a+X*12.8f;
   walkway(a,b,1.15f);
   rail(a-Z*.55f,b-Z*.55f);
   for(int k=0;k<4;k++)m.beam(mix(a,b,k/3.f)+Z*.55f,mix(a,b,k/3.f)+Z*.55f+Y*3.1f,.12f,CARRIER_STEEL);
   ladder(b-X*.5f+Z*.4f,b-X*.5f+Z*.4f+Y*4.4f,X);
 }
 void gear(const Well& w){
   V c=w.pump+Y*.9f;
   pallet(c,14.6f,21.4f);
   V hip=c+v(0,.9f,8.3f),ankle=c+v(0,-1.7f,-5.4f),axis=unit(ankle-hip);
   m.seed=.55f;
   m.tube(hip-X*3.2f,hip+X*3.2f,1.15f,1.15f,CARRIER_STEEL,20);
   for(int k:{-1,1}){
     m.box(hip+X*(3.4f*k)+Y*.8f,v(.8f,3.2f,2.7f),PLATE);
     flange(hip+X*(3.9f*k),X,.72f,CARRIER_STEEL,.2f);
   }
   V knee=hip+axis*8.6f;
   m.seed=.71f;
   pipe(hip,knee,1.02f,.94f,VITREOUS,22);
   for(int k=0;k<4;k++){
     V q=mix(hip,knee,.24f+.23f*k);
     m.tube(q-axis*.2f,q+axis*.2f,1.16f,1.16f,CARRIER_STEEL,20);
   }
   pipe(knee,ankle,.61f,.61f,CARRIER_CHROME,20);
   flange(knee,axis,.9f,CARRIER_STEEL,.24f);
   V elbow=mix(knee,ankle,.52f)-Y*1.35f;
   for(int k:{-1,1}){
     m.beam(knee+X*(.5f*k)-Y*.5f,elbow+X*(.36f*k),.34f,CARRIER_STEEL);
     m.beam(elbow+X*(.36f*k),ankle+X*(.5f*k)-Y*.2f,.34f,CARRIER_STEEL);
     ram(c+v(4.9f*k,1.1f,2.6f),mix(hip,knee,.83f)+X*(1.05f*k),.42f,.56f);
     hose(hip+X*(1.3f*k)-Y*.7f,ankle+X*(.7f*k)+Y*.3f,.9f,.1f);
   }
   m.tube(elbow-X*.71f,elbow+X*.71f,.24f,.24f,CARRIER_CHROME,10);
   m.tube(ankle-X*1.24f,ankle+X*1.24f,.52f,.52f,CARRIER_STEEL,16);
   V pad=ankle+v(0,-.31f,-2.1f);
   m.seed=.5f;
   for(int k=-1;k<=1;k++){
     V toe=pad+X*(2.35f*k);
     dented(toe+Z*2.4f,toe-Z*(k?2.1f:2.9f),.62f,2.15f,.09f,CARRIER_STEEL,5);
     for(int j=0;j<4;j++)m.box(toe+v(0,-.7f,1.8f-1.25f*j),v(2.02f,.32f,.61f),CARRIER_RUBBER);
     m.beam(ankle+X*(.8f*k),toe-Z*.8f+Y*.1f,.44f,CARRIER_STEEL);
   }
   m.seed=.8f;
   m.box(pad+v(0,-.1f,-3.02f),v(6.7f,.55f,.18f),CARRIER_SAFETY);
   for(int k:{-1,1})for(int j=0;j<2;j++){
     V q=c+v(6.6f*k,-1.9f,-5.1f+10.2f*j);
     V down=unit(v(.42f*k,-1,0)),out=unit(v(1.f*k,.42f,0));
     finish(.5f,.8f);
     m.panel(q+out*.09f,Z*4.9f,down*1.5f,PLATE);
     m.panel(q-out*.09f,down*1.5f,Z*4.9f,PLATE);
     m.panel(q-Z*4.9f,out*.09f,down*1.5f,PLATE);
     m.panel(q+down*1.5f,Z*4.9f,out*.09f,CARRIER_STEEL);
     for(int f=-1;f<=1;f++)m.box(q+down*1.42f+Z*(3.6f*f),v(.42f,.42f,1.3f),CARRIER_SAFETY);
     for(int f=0;f<6;f++)m.beam(q-out*.21f-down*1.4f+Z*(-4.6f+1.84f*f),q-out*.21f+down*1.4f+Z*(-4.6f+1.84f*f),.2f,CARRIER_STEEL);
     ram(q-out*2.4f-down*1.6f,q-out*.3f+down*.4f,.14f);
   }
 }
 void cooler(const Well& w){
   V c=w.pump+Y*.9f;
   pallet(c,14.6f,21.4f);
   for(int k:{-1,1})for(int j=0;j<2;j++){
     V q=c+v(3.4f*k,-1.32f,-5+10.f*j);
     fins(q,5.9f,1.9f,8.6f,17,.25f+.5f*float(j==k*side));
     V in=q+v(0,-.55f,-4.9f);
     m.seed=.3f+.35f*j;
     const V loop[]={in+X*1.9f+Y*2,in+X*1.9f,in-X*1.9f,in-X*1.9f+Y*2};
     route(loop,.27f,j?COIL:CARRIER_PIPE,12);
     valve(in,X,.27f,-Z,.78f);
     for(int e:{-1,1})flange(in+X*(1.3f*e),X,.27f,CARRIER_STEEL);
   }
   m.seed=.4f;
   for(int j=0;j<7;j++)m.box(c+v(0,-1.1f,-9.f+3*j),v(.72f,1.2f,.5f),CARRIER_STEEL);
   plaque(c+v(-4.1f,.02f,-11.2f),X,Y,.17f,w.index*19+1,4);
 }
 void feeds(const Well& w){
   float dir=w.pump.z>w.point.z?1.f:-1.f;
   for(int k:{-1,1}){
     float r=k<0?.48f:.31f;
     V a=w.point+v(3.1f*k,3.4f,dir*(w.radius*1.02f));
     V b=v(a.x,w.pump.y+.6f,w.pump.z-dir*10.9f);
     V rise=v(a.x+1.4f*k,-7.2f,mix(a.z,b.z,.5f));
     m.seed=k<0?.86f:.35f;
     const V path[]={a,v(a.x,a.y,rise.z),rise,v(rise.x,b.y,rise.z+dir*.1f),b};
     bend(path[0],path[1],path[2],r,CARRIER_PIPE);
     bend(path[2],path[3],path[4],r,CARRIER_PIPE);
     flange(a,Z,r,CARRIER_STEEL);
     flange(b,Z,r,CARRIER_STEEL);
   }
   float outer=w.point.z-dir*(w.radius*1.1f+1.9f);
   V left=v(w.base.x-7.5f,-10.9f,outer),right=v(w.base.x+7.5f,-10.9f,outer);
   m.seed=.35f+.3f*d();
   crossFeed(left,right,.52f);
   for(int k:{-1,0,1}){
     V q=mix(left,right,.5f+.33f*k);
     if(k)valve(q,X,.52f,-Y,1.55f);
     else flange(q,X,.52f,CARRIER_STEEL);
   }
 }
 void crossFeed(V a,V b,float r){
   pipe(a,b,r,r,CARRIER_PIPE,16);
   for(V p:{a,b}){
     flange(p,X,r,CARRIER_STEEL);
     V up=p+Y*3.9f;
     bend(p,p+X*(p.x>a.x?1.2f:-1.2f),p+X*(p.x>a.x?1.2f:-1.2f)+Y*1.2f,r,CARRIER_PIPE,16);
     pipe(p+X*(p.x>a.x?1.2f:-1.2f)+Y*1.2f,up+X*(p.x>a.x?1.2f:-1.2f),r,r,CARRIER_PIPE,16);
   }
 }
 void coupling(V c){
   m.seed=.5f;
   m.box(c+Y*.35f,v(3.6f,.7f,3.1f),PLATE);
   for(int k:{-1,1}){
     V p=c+v(.88f*k,0,-.2f*k);
     m.seed=.3f+.2f*k;
     m.tube(p,p-Y*1.05f,.56f,.56f,CARRIER_PIPE,14);
     flange(p-Y*1.1f,Y,.56f,CARRIER_STEEL);
     m.seed=.8f;
     m.tube(p-Y*1.28f,p-Y*1.52f,.63f,.41f,k<0?CARRIER_SAFETY:FERRIC,14);
     m.beam(p+v(-.5f,-1.42f,0),p+v(.5f,-1.42f,0),.15f,CARRIER_STEEL);
   }
   valve(c+v(0,-.45f,-1.7f),X,.21f,-Z,.66f);
 }
 void bottles(V c){
   m.seed=.4f;
   for(int e:{-1,1})m.box(c+v(1.55f*e,-.55f,0),v(.22f,1.9f,3.7f),CARRIER_STEEL);
   for(int k=0;k<4;k++){
     V p=c+v(0,-.72f+.2f*(k%2),-1.35f+.9f*k);
     m.seed=k==1?.12f:.87f;
     pipe(p-X*1.9f,p+X*1.9f,.42f,.42f,CARRIER_PIPE,12);
     for(int e:{-1,1})m.tube(p+X*(1.9f*e),p+X*(2.25f*e),.42f,.13f,CARRIER_PIPE,12);
   }
   hose(c+v(2.2f,-.7f,-1.3f),c+v(2.2f,-.5f,1.3f),.36f,.07f);
 }
 void chest(V c,int code){
   finish(.31f,.72f);
   m.box(c-Y*.5f,v(4.1f,2.1f,4.2f),code%3?PLATE:VITREOUS);
   if(code%2)louvre(c+v(-.4f,-.55f,-2.13f),2.6f,1.3f,6,-Z,Y);
   else{hatch(c+v(-.9f,-.55f,-2.11f),1.5f,1.4f,-Z,Y);plaque(c+v(1.1f,-.5f,-2.12f),X,Y,.09f,code,3);}
   hatch(c+v(.2f,-1.56f,.1f),2.5f,2.7f,-Y,-Z,code%5==1?FERRIC:PLATE);
   m.box(c+v(1.5f,-1.7f,1.4f),v(.6f,.35f,.6f),CARRIER_STEEL);
   hose(c+v(1.9f,-1,1.2f),c+v(5.1f,.5f,2.1f),.7f,.09f);
 }
 void undersides(const Well& w){
   float dir=w.pump.z>w.point.z?1.f:-1.f;
   for(float offset:{-39.f,-29.f,1.9f,39.2f})for(int k=-1;k<=1;k++){
     int code=int(29*d());
     V c=w.base+v(5.4f*k,-7.05f,dir*offset+1.7f*(d()-.5f));
     switch(code%4){
       case 0:coupling(c-Y*.3f);break;
       case 1:bottles(c-Y*.2f);break;
       case 2:fins(c-Y*.6f,3.7f,1.6f,4.1f,9,.2f+.5f*d());break;
       default:chest(c,code);
     }
   }
   for(float offset:{-43.f,-20.f,5.9f}){
     m.seed=.2f+.6f*d();
     V a=w.base+v(-8.1f,-7.1f,dir*offset),b=a+X*16.2f;
     pipe(a,b,.24f,.24f,CARRIER_PIPE,10);
     for(int k=0;k<4;k++)m.box(mix(a,b,(k+.5f)/4),v(.35f,.72f,.55f),CARRIER_STEEL);
   }
 }
 void fitOut(){
   for(const auto& w:wellLayout(side)){
     int i=(w.index-side)/11;
     tanks(w,false);
     undersides(w);
     outriggers(w);
     radiator(w);
     feeds(w);
     switch(berths[i][side>0]){
       case CARGO:cargo(w);break;
       case PUMPS:pumps(w);break;
       case GEAR:gear(w);break;
       case COOLER:cooler(w);break;
     }
   }
 }
};
}
