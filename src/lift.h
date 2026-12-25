#pragma once
#include "lift_track.h"
#include "skyways.h"

namespace lifts {
struct Gate {
 static constexpr int sectors=72,bay=3;
 static constexpr float keel=-7.4f,ridge=13.1f,pylon=.79f,catwalk=-2.9f;
 Mesh& m;
 static float turn(float k){return 2*PI*k/sectors;}
 static bool open(float a){return fabsf(sinf(a))<.17f;}
 void prism(const V (&p)[4],const V (&q)[4],U mat){
   for(int i=0;i<4;i++){int j=(i+1)%4;m.quad(p[i],p[j],q[j],q[i],mat);}
   m.quad(p[3],p[2],p[1],p[0],mat);m.quad(q[0],q[1],q[2],q[3],mat);
 }
 void cell(float a,float b,float r0,float r1,float h0,float h1,U mat){
   prism({walk(a,r0,h0),walk(a,r1,h0),walk(b,r1,h0),walk(b,r0,h0)},
         {walk(a,r0,h1),walk(a,r1,h1),walk(b,r1,h1),walk(b,r0,h1)},mat);
 }
 void slope(float a,float b,float r0,float h0,float r1,float h1,float half,U mat){
   prism({walk(a,r0,h0-half),walk(a,r1,h1-half),walk(b,r1,h1-half),walk(b,r0,h0-half)},
         {walk(a,r0,h0+half),walk(a,r1,h1+half),walk(b,r1,h1+half),walk(b,r0,h0+half)},mat);
 }
 void lampPost(V foot){
   m.beam(foot-Y*.1f,foot+Y*3.1f,.16f,BRONZE);
   m.drum(foot+Y*3.02f,.43f,.24f,.43f,SPAN_LAMP,10);
   m.drum(foot+Y*3.44f,.21f,.56f,.17f,BRONZE,10);
 }
 void cable(V a,V b,float sag,float width,int parts,int bulbs){
   auto at=[&](float u){return mix(a,b,u)-Y*(4*sag*u*(1-u));};
   m.seed=.4f;
   for(int k=0;k<parts;k++)m.beam(at(k/float(parts)),at((k+1.f)/parts),width,ALLOY);
   for(int k=1;k<bulbs;k++){
     V q=at(k/float(bulbs));
     m.seed=.07f;
     m.beam(q+Y*.1f,q-Y*.8f,.09f,INK);
     m.drum(q-Y*1.16f,.41f,.17f,.27f,SPAN_LAMP,6);
   }
 }
 void walkers(int k,float edge,float floor){
   Dice d{hash32(5119+k*17)};
   int count=1+d.choose(3);
   for(int j=0;j<count;j++){
     V p=walk(turn(k+.14f+.7f*d()),5.6f+(edge-6.6f)*d(),floor);
     crossings::passer(m,p,1.58f+.27f*d(),.06f+.12f*d(),2*PI*d());
   }
 }
 void parasol(int k,float floor){
   V foot=walk(turn(k+.5f),6.6f,floor);
   m.seed=.3f;
   m.beam(foot-Y*.05f,foot+Y*2.7f,.13f,BRONZE);
   m.seed=rnd(6421+k)*.66f;
   m.drum(foot+Y*2.2f,.72f,1.66f,.12f,CLOTH,8);
   m.seed=.6f;
   m.drum(foot-Y*.03f,.79f,.52f,.61f,SPAN_STEEL,8);
   m.seed=.2f;
   m.drum(foot+Y*.74f,.3f,.16f,.2f,SPAN_LAMP,6);
 }
 void terrace(int k){
   const float a=turn(k),b=turn(k+1);
   if(open(.5f*(a+b)))return;
   constexpr float edge=8.4f,floor=.36f;
   m.seed=rnd(5519+k);
   cell(a,b,4.9f,edge,floor-.34f,floor,SPAN_DECK);
   V foot=walk(a,edge-.12f,floor),next=walk(b,edge-.12f,floor);
   m.beam(foot+Y*1.12f,next+Y*1.12f,.17f,BRONZE);
   m.beam(foot+Y*.52f,next+Y*.52f,.1f,ALLOY);
   m.beam(foot-Y*.2f,foot+Y*1.16f,.15f,BRONZE);
   if(k%2==0)m.beam(walk(a,edge-.6f,floor-.2f),walk(a,5.1f,-2.3f),.42f,WEATHERED);
   if(k%4==1)lampPost(walk(a,edge-.7f,floor));
   if(k%5==2)parasol(k,floor);
   walkers(k,edge,floor);
 }
 void deck(int k){
   const float a=turn(k),b=turn(k+1);
   m.seed=rnd(4771+k);
   cell(a,b,-5,5,-2.16f,0,BASALT);
   cell(a,b,-4.81f,4.81f,7,8.66f,WEATHERED);
   cell(a,b,-5.4f,-4.54f,6.17f,7.44f,BRONZE);
   cell(a,b,4.54f,5.4f,6.17f,7.44f,BRONZE);
   for(int s:{-1,1}){
     m.seed=.6f*rnd(2203+k/2+97*s);
     slope(a,b,1.41f*s,3.53f,1.55f*s,3.53f,3.57f,k%4?SPAN_GLASS:SPAN_ROOM);
     m.seed=rnd(4771+k);
     float lane=s*4.68f;
     V q=walk(a,lane),r=walk(b,lane);
     m.beam(q-Y*1.1f,q+Y*7,k%bay?.38f:1.04f,k%bay?CLADDING:BASALT);
     m.beam(q+Y*1.28f,r+Y*1.28f,.23f,BRONZE);
     m.beam(q+Y*.64f,r+Y*.64f,.097f,INK);
     if(k%bay==0){
       m.beam(q+Y*5.4f,r+Y*7.2f,.37f,BRONZE);
       m.beam(q+Y*5.4f,walk(a-(b-a),lane,7.2f),.37f,BRONZE);
     }
     if(k%4)m.beam(q+Y*5.83f,r+Y*5.83f,.21f,STRIPLIGHT);
     float route=2.93f*s;
     m.tube(walk(a,route,-3.14f),walk(b,route,-3.14f),.62f,.62f,LOUVRE,12);
     if(k%2==0){
       V c=walk(a,route,-3.11f);
       m.tube(c+Y*1.22f,c-Y*.87f,.52f,.51f,BRONZE,10);
     }
   }
   if(k%2)crossings::passer(m,walk(a,k%4==1?-3.4f:3.3f,0),1.6f+.22f*rnd(7714+k),.11f,-a);
 }
 void girder(int k){
   const float a=turn(k),b=turn(k+1);
   for(int s:{-1,1}){
     float r=5.1f*s,low=4.3f*s;
     m.seed=.41f+.12f*rnd(3307+k/bay);
     m.beam(walk(a,r,-2.35f),walk(b,r,-2.35f),1.1f,SPAN_STEEL);
     m.beam(walk(a,low,keel),walk(b,low,keel),.82f,SPAN_STEEL);
     m.beam(walk(a,r,-2.3f),walk(a,low,keel),k%bay?.34f:.7f,SPAN_STEEL);
     m.beam(walk(k%2?b:a,r,-2.3f),walk(k%2?a:b,low,keel),.44f,SPAN_STEEL);
   }
   m.seed=.71f+.2f*rnd(3361+k);
   m.beam(walk(a,-5.42f,-2.48f),walk(a,5.42f,-2.48f),.86f,CLADDING);
   if(k%2==0&&k%6)m.beam(walk(a,-4.4f,keel),walk(a,4.4f,keel),.4f,SPAN_STEEL);
   if(k%bay==1){
     m.beam(walk(a,-4.3f,keel),walk(b,4.3f,keel),.3f,SPAN_STEEL);
     m.beam(walk(a,4.3f,keel),walk(b,-4.3f,keel),.3f,SPAN_STEEL);
   }
   if(k%bay==0){
     for(int s:{-1,1}){
       m.seed=.2f;
       m.drum(walk(a,4.3f*s,keel-.9f),.7f,.2f,.36f,SPAN_LAMP,8);
     }
   }
   m.seed=.52f;
   cell(a,b,catwalk-.62f,catwalk+.62f,keel+.1f,keel+.24f,SPAN_DECK);
   for(int s:{-1,1}){
     float r=catwalk+.62f*s;
     m.beam(walk(a,r,keel+1.2f),walk(b,r,keel+1.2f),.09f,BRONZE);
     m.beam(walk(a,r,keel+.1f),walk(a,r,keel+1.25f),.1f,BRONZE);
   }
   if(k%2)m.beam(walk(a,catwalk,keel),walk(a,catwalk,-2.1f),.2f,SPAN_STEEL);
 }
 void cabin(int k){
   const float a=turn(k-.92f),b=turn(k+.92f);
   m.seed=.6f*rnd(8803+k);
   cell(a,b,1.9f,4.1f,-6.6f,-3.4f,SPAN_GLASS);
   m.seed=.6f*rnd(8861+k);
   cell(turn(k-.72f),turn(k+.72f),2.4f,3.6f,-6.96f,-6.55f,SPAN_GLASS);
   m.seed=.74f;
   cell(turn(k-1.f),turn(k+1.f),1.7f,4.3f,-3.5f,-2.1f,SPAN_STEEL);
   for(int s:{-1,1}){
     cell(turn(k-1.f),turn(k+1.f),s<0?1.72f:3.98f,s<0?2.02f:4.28f,-6.86f,-6.5f,SPAN_STEEL);
     for(float u:{-1.f,-.33f,.33f,.96f})
       m.beam(walk(turn(k+.93f*u),s<0?1.88f:4.12f,-6.8f),walk(turn(k+.93f*u),s<0?1.88f:4.12f,-3.3f),.19f,SPAN_STEEL);
   }
 }
 void roof(int k){
   const float a=turn(k),b=turn(k+1);
   const int part=k/bay;
   const bool rib=k%bay==0;
   for(int s:{-1,1}){
     m.seed=.44f+.4f*rnd(6143+part)+.05f*rnd(911+3*k+s);
     slope(a,b,5.62f*s,7.72f,1.71f*s,10.6f,.17f,SPAN_ROOF);
     m.seed=.57f;
     m.beam(walk(a,s*5.76f,7.79f),walk(a,s*1.67f,10.8f),rib?.79f:.2f,rib?SPAN_STEEL:BRONZE);
     m.seed=.58f*rnd(8117+part+s);
     if(!rib)slope(a,b,2.9f*s,9.83f,2.05f*s,10.46f,.23f,SPAN_GLASS);
     slope(a,b,1.6f*s,11.25f,1.72f*s,11.25f,.86f,SPAN_GLASS);
     m.seed=.31f;
     m.beam(walk(a,s*1.69f,10.4f),walk(a,s*1.69f,12.2f),rib?.44f:.18f,BRONZE);
     m.seed=.44f+.4f*rnd(3911+part);
     slope(a,b,2.38f*s,12.02f,0,ridge-.04f,.15f,SPAN_ROOF);
     if(k%bay==1)dormer(k,s);
   }
   m.seed=.31f;
   m.beam(walk(a,0,ridge+.1f),walk(b,0,ridge+.1f),.4f,BRONZE);
   if(k%4==2){
     V q=walk(a,-3.6f,9.1f);
     m.seed=.5f;
     m.drum(q,1.2f,.34f,.34f,SPAN_STEEL,8);
     m.drum(q+Y*1.15f,.42f,.7f,.2f,SPAN_ROOF,8);
   }
 }
 void dormer(int k,int s){
   const float a=turn(k+.16f),b=turn(k+.84f),middle=turn(k+.5f);
   m.seed=.55f*rnd(1259+k*3+s);
   cell(a,b,5.2f*s,3.3f*s,7.9f,9.72f,SPAN_GLASS);
   m.seed=.3f+.1f*rnd(k);
   for(float u:{a,b})m.beam(walk(u,5.24f*s,7.8f),walk(u,5.24f*s,9.8f),.2f,BRONZE);
   m.seed=.5f;
   for(float u:{turn(k+.06f),turn(k+.94f)}){
     V p=walk(u,5.5f*s,9.55f),q=walk(middle,5.5f*s,10.5f),r=walk(middle,2.6f*s,10.5f),t=walk(u,2.9f*s,9.95f),lift=Y*.13f;
     prism({p,q,r,t},{p+lift,q+lift,r+lift,t+lift},SPAN_ROOF);
   }
 }
 void lookout(int k){
   const float a=turn(k-.8f),b=turn(k+.8f);
   m.seed=.81f;
   cell(turn(k-1.f),turn(k+1.f),-2,2,12.1f,13.4f,SPAN_STEEL);
   m.seed=.5f*rnd(433+k);
   cell(a,b,-1.6f,1.6f,13.3f,15.9f,SPAN_GLASS);
   m.seed=.6f;
   cell(turn(k-1.05f),turn(k+1.05f),-2.1f,2.1f,15.8f,16.2f,SPAN_ROOF);
   V top=walk(turn(k),0,16.1f);
   m.drum(top,1.3f,1.5f,.3f,SPAN_ROOF,8);
   m.beam(top+Y*1.2f,top+Y*5.6f,.2f,ALLOY);
   m.seed=.1f;
   m.drum(top+Y*5.3f,.5f,.3f,.3f,SPAN_LAMP,8);
 }
 void luminaire(int n){
   V q=luminaires(n);
   m.drum(q,1.93f,1.38f,1.13f,WEATHERED,24);
   m.drum(q-Y*.27f,.43f,1.32f,1.56f,BRONZE,24);
   m.drum(q-Y*.66f,.43f,.941f,1.13f,FROSTED,24);
   for(int j:{-1,1})
     m.beam(q+Y*.59f,walk(turn(6*n+1),j*4.7f,-2.49f),.32f,BRONZE);
 }
 void turret(float theta){
   V foot=walk(theta,7.1f,-6.4f);
   constexpr float radius=3.1f;
   m.seed=.31f;
   m.drum(foot-Y*2.7f,2.7f,.9f,radius,WEATHERED,12);
   m.drum(foot-Y*2.86f,.23f,1.14f,1.14f,BRONZE,12);
   m.drum(foot-Y*3.07f,.24f,.71f,.86f,SPAN_LAMP,12);
   m.drum(foot,20.6f,radius,radius,BASALT,12);
   for(int j=0;j<12;j++){
     float a=j*PI/6;
     V out=v(cosf(a),0,sinf(a))*radius;
     m.beam(foot+out-Y*.2f,foot+out+Y*20.7f,.34f,BRONZE);
   }
   for(int j=0;j<5;j++){
     m.seed=rnd(U(911+j+theta*97));
     m.drum(foot+Y*(1.6f+3.8f*j),2.2f,radius+.07f,radius+.07f,j==1?SPAN_ROOM:SPAN_GLASS,12);
     m.seed=.4f;
     m.drum(foot+Y*(4.1f+3.8f*j),.36f,radius+.31f,radius+.31f,BRONZE,12);
   }
   V crown=foot+Y*20.5f;
   m.seed=.71f;
   m.drum(crown,.52f,radius+.72f,radius+.72f,BRONZE,12);
   m.drum(crown+Y*.5f,1.9f,radius+.4f,1.36f,SPAN_ROOF,12);
   m.seed=.18f;
   m.drum(crown+Y*2.3f,1.7f,1.21f,1.21f,SPAN_LAMP,12);
   m.seed=.63f;
   m.drum(crown+Y*3.94f,1.3f,1.63f,.8f,SPAN_ROOF,12);
 }
 void mast(float theta,int hand,int j){
   V foot=walk(theta,7.1f,19),head=foot+Y*22;
   m.seed=.52f;
   for(int k=0;k<4;k++){
     float a=PI*(k+.5f)/2,b=a+.5f*PI;
     auto leg=[&](float u,float r){return mix(foot,head,u)+v(cosf(r),0,sinf(r))*mix(1.15f,.45f,u);};
     m.beam(leg(0,a),leg(1,a),.36f,SPAN_STEEL);
     for(int l=0;l<6;l++)m.beam(leg(l/6.f,l%2?a:b),leg((l+1)/6.f,l%2?b:a),.2f,SPAN_STEEL);
   }
   m.drum(head-Y*.3f,.9f,1.1f,1.1f,BRONZE,10);
   m.seed=.1f;
   m.drum(head+Y*.5f,1.5f,.62f,.62f,SPAN_LAMP,10);
   m.seed=.6f;
   m.drum(head+Y*1.9f,1.1f,1.05f,.1f,SPAN_ROOF,10);
   for(int side:{-1,1})for(int k=0;k<5;k++){
     float a=theta+side*(.17f+.115f*k);
     if(open(a))continue;
     cable(head-Y*(.1f+.5f*k),walk(a,8.2f,1.4f),0,.27f,1,0);
   }
   for(int k=0;k<3;k++)
     cable(head-Y*(.3f+1.6f*k),v(hand*56.f,level+63-9.f*k,head.z-(3+4.f*k)),1.6f+.5f*k,.43f,8,k==2?7:0);
 }
 void portal(int hand){
   V s=X*float(hand);
   V q=walk(hand<0?PI:0,4);
   m.box(q+s*11-Y*1.26f,v(28,2.52f,15),BASALT);
   m.box(q+s*11+Y*7.6f,v(28,1.1f,15.5f),BRONZE);
   constexpr int across=10,along=8;
   auto arch=[&](int i,int n,float lift){
     float a=PI*i/across;
     return q+s*(-3+28.f*n/along)+Z*((7.4f+lift)*cosf(a))+Y*(8.1f+(4.6f+lift)*sinf(a));
   };
   for(int n=0;n<along;n++)for(int i=0;i<across;i++){
     bool pane=i==2||i==7||i==4||i==5;
     m.seed=pane?.58f*rnd(3203+n*11+i/2):.5f+.2f*rnd(3307+n);
     m.quad(arch(i,n,0),arch(i,n+1,0),arch(i+1,n+1,0),arch(i+1,n,0),pane?SPAN_GLASS:SPAN_ROOF);
     m.seed=.31f;
     m.beam(arch(i,n,.06f),arch(i+1,n,.06f),.46f,BRONZE);
     if(i==2||i==3||i==4||i==6||i==7||i==8)m.beam(arch(i,n,.04f),arch(i,n+1,.04f),.17f,BRONZE);
   }
   m.seed=.31f;
   for(int j:{-1,1}){
     V corner=q+Z*(7.2f*j);
     m.beam(corner-Y*2,corner+s*20-Y*23,2.83f,WEATHERED);
     m.beam(corner-Y*2,corner+s*22-Y*14,1.72f,BRONZE);
     m.beam(corner-Y*1.14f,corner+Y*8,1.4f,CLADDING);
     for(int l=1;l<4;l++){
       V p=corner+s*(l*4.17f);
       m.beam(p,p+Y*8,.73f,CLADDING);
     }
   }
 }
 void build(){
   for(int k=0;k<sectors;k++){
     deck(k);girder(k);roof(k);terrace(k);
     if(k%6==0)luminaire(k/6);
     if(k%6==3&&!open(turn(k)))cabin(k);
     if(k%12==6)lookout(k);
   }
   for(int hand:{-1,1})for(int j:{-1,1}){
     float theta=hand>0?j*pylon:PI-j*pylon;
     turret(theta);
     mast(theta,hand,j);
   }
   for(int hand:{-1,1})portal(hand);
 }
};
inline void civicWalk(Mesh& m){Gate{m}.build();}
inline void northGallery(Mesh& m){
 for(int i=-12;i<12;i++){
   V a=apron(i*5.f),b=apron((i+1)*5.f);
   m.seed=.21f+.72f*rnd(i+1207);
   m.beam(a,b,10.45f,i%4?SMOKEGLASS:BASALT);
   for(int s:{-1,1}){
     V u=Z*(5.72f*s);
     m.beam(a+u-Y*4.86f,b+u-Y*4.86f,1.47f,WEATHERED);
     m.beam(a+u+Y*4.86f,b+u+Y*4.86f,1.47f,BRONZE);
     m.beam(a+u+Y*(i%2?4.7f:-4.7f),b+u+Y*(i%2?-4.7f:4.7f),.83f,CLADDING);
     m.beam(a+u,b+u,.42f,BRONZE);
     m.tube(a+u*.36f-Y*6.66f,b+u*.36f-Y*6.66f,1.14f,1.14f,ENAMEL,10);
     if(i%2)
        m.beam(a+u*.25f-Y*5.88f,a+u-Y*4.66f,1.44f,BRONZE);
     if(i%5)m.beam(a+u+Y*3.46f,b+u+Y*3.46f,.28f,STRIPLIGHT);
   }
   m.beam(a-Z*5.93f-Y*5.5f,a+Z*5.93f-Y*5.5f,.95f,WEATHERED);
   if(i%3==0)m.beam(a-Y*7.84f-Z*3,a-Y*7.84f+Z*3,.74f,BRONZE);
 }
 for(int hand:{-1,1}){
   V q=station(hand);
   m.box(q+Y*.34f,v(5,2.7f,4.01f),WEATHERED);
   m.box(q-Y*.99f,v(5.41f,.42f,4.35f),BRONZE);
   m.box(q-Y*1.32f,v(3.43f,.61f,2.47f),STRIPLIGHT);
   V p=apron(hand*44.f);
   m.box(p,v(7,18.3f,16),BASALT);
   m.beam(p-Y*35+X*(11.f*hand),apron(hand*29.f)-Y*5,3.26f,BRONZE);
 }
}

inline void guides(Mesh& m,int hand){
 V s=X*float(hand);
 m.seed=hand<0?.176f:.618f;
 V root=s*44+Z*38.5f;
 m.box(root+s*7+Y*415,v(8,728,18),LOUVRE);
 for(int j:{-1,1}){
    V track=root+Z*(j*5.36f);
    m.box(track+Y*415,v(1.11f,729.f,.618f),BRONZE);
    m.box(track+s*1.25f+Y*415,v(2.2f,729.f,.44f),CLADDING);
    m.box(track+Z*(j*2.88f)+s*1.26f+Y*415,v(1.82f,729,1.05f),BASALT);
    for(int k=0;k<34;k++){
      V q=track+Y*(57+21.64f*k);
      m.beam(q+s*.77f,q+s*10,1.87f,WEATHERED);
      m.beam(q+s*1.18f,q+s*9.5f-Y*6.2f,1.13f,CLADDING);
      V marker=q+s+Z*(j*2.85f);
      m.box(marker,v(2.3f,2.1f,1.34f),INK);
      m.box(marker-s*1.21f,v(.228f,1.37f,.864f),k%7?STRIPLIGHT:TAIL);
    }
    for(int k=0;k<3;k++){
      V wire=track+s*(1.f+.33f*k)-Z*(j*1.4f);
      m.tube(wire+Y*56,wire+Y*769,.093f,.093f,ALLOY,6);
    }
 }
 for(float y:{53.f,776.f}){
    m.box(root+Y*y+s,v(16,6.8f,19),WEATHERED);
    m.box(root+Y*y-s*7,v(.62f,.34f,17.1f),STRIPLIGHT);
 }
}
inline void car(Mesh& m,int hand,float time){
 V s=X*float(hand),o=cabin(hand,time);
 m.seed=hand<0?.329f:.713f;
 auto box=[&](float x,float y,float z,float a,float b,float c,U mat){
   m.box(o+s*x+Y*y+Z*z,v(a,b,c),mat);
 };
 box(.76f,0,0,5.6f,19.5f,11.86f,WEATHERED);
 for(int k=-1;k<=1;k++){
   float floor=5.24f*k;
   box(-.74f,floor,0,4.92f,4.86f,10.45f,BOILER_GLASS);
   box(-.61f,floor-2.44f,0,6.1f,.47f,10.81f,BRONZE);
   box(-3.29f,floor-1.11f,0,.32f,.16f,10.6f,BRONZE);
   box(-3.2f,floor+2.36f,0,.47f,.19f,9.78f,STRIPLIGHT);
   for(int a:{-1,1}){
     box(-3.29f,floor,2.12f*a,.46f,5.2f,.17f,CLADDING);
     box(-.36f,floor,5.28f*a,.12f,4.98f,.39f,CLADDING);
   }
 }
 for(int j:{-1,1}){
   box(-2.39f,0,5.58f*j,2.37f,17.7f,.73f,CLADDING);
   box(-2.61f,0,5.99f*j,.63f,15.92f,.23f,BRONZE);
   box(.18f,j*8.9f,0,7.72f,1.86f,12.7f,ENAMEL);
   box(-3.84f,j*8.92f,0,.3f,.21f,11.88f,hand>0?TAIL:STRIPLIGHT);
   for(int k:{-1,1}){
      V a=o+s*3.283f+Z*(5.36f*j)+Y*(6.f*k);
      m.tube(a-Z*.64f,a+Z*.64f,.735f,.735f,INK,16);
      m.tube(a-Z*.48f,a+Z*.48f,.762f,.762f,ALLOY,16);
   }
   for(int k=-3;k<=3;k++)
     box(.21f,j*9.94f,k*1.42f,5.09f,.48f,.51f,BRONZE);
   box(-3.03f,10.f*j,0,.71f,.49f,6.4f,STRIPLIGHT);
 }
}
inline void washLights(passage::Front& q,float wall,float y,float a,U key){
 float keep=q.m.seed;
 Dice dice{key};
 bool wide=dice()>.64f;
 float half=3.78f+1.66f*dice();
 int count=wide?3:2;
 q.block(wall-.071f,y+.39f,a,.18f,.124f,2*half+3.24f,BRONZE);
 for(int k=0;k<count;k++){
    float z=a+half*(2.f*k/(count-1)-1);
    float span=wide?2.16f:2.86f;
    q.m.seed=.09f+.82f*dice();
    q.block(wall-.141f,y,z,.348f,.69f,span+.27f,INK);
    q.block(wall-.292f,y,z,.136f,.41f,span-.19f,SERVICE_LENS);
    q.block(wall-.216f,y+.298f,z,.57f,.113f,span+.56f,WEATHERED);
    q.block(wall-.14f,y-.276f,z,.393f,.146f,span+.37f,BRONZE);
    for(int s:{-1,1}){
       q.block(wall-.18f,y,z+s*span*.487f,.414f,.627f,.208f,CLADDING);
       q.block(wall-.367f,y,z+s*span*.159f,.072f,.547f,.058f,BRONZE);
    }
 }
 q.m.seed=keep;
}
inline void facades(Mesh& m,int hand,int lot){
 float z=120.f*lot;
 passage::Front q{m,hand,z,Dice{hash32(63862+lot*173+hand)},X*float(hand)};
 auto& d=q.d;
 for(int i=0;i<5;i++){
   float a=-47.2f+23.4f*i;
   m.seed=.19f+.62f*d();
   float w=4.81f+3.1f*d();
   q.wall(48,57,51,1165,a,w,i%3?BASALT:BRONZE);
   q.block(47.84f,608,a,1.61f,1114,1.42f,LOUVRE);
   for(int j=0;j<20;j++){
     float y=63+56.f*j;
     q.block(48.5f,y,a,4.3f,3.8f,w+1,CLADDING);
     q.block(46.4f,y+.81f,a,1.f,.92f,w+1.4f,BRONZE);
   }
 }
 for(int i=0;i<4;i++){
   float a=-35.6f+23.4f*i;
   int style=d.choose(4);
   for(int j=0;j<10;j++){
     float y=57+110.f*j;
     bool station=((style+j)%4==2);
     bool water=((i+lot+(hand>0))%4==0&&j<7);
     m.seed=.16f+.64f*d();
     if(water){
       q.wall(51,58,y,y+110,a,17.86f,INK);
       for(int l=-1;l<=1;l++)q.column(48.3f+(l==1?1.81f:0),y,y+110,a+5.33f*l,
                                    l==0?2.16f:1.28f,l==-1?BRONZE:ENAMEL);
     }else{
       float front=51+2.1f*d();
       q.wall(front,57,y,y+110,a,18.86f,station?BOILER_GLASS:SMOKEGLASS);
       for(int h=0;h<5;h++){
         V balance=q.at(front-2,y+22.f*h+1,a);
         q.block(front-1.7f,balance.y,a,5.44f,2.86f,18.92f,h%3?LOUVRE:CLADDING);
         if(!h||d()>.73f)washLights(q,front-4.42f,balance.y-.67f,a,
                        hash32(32067+hand*9503+lot*1009+317*i+11*j+h));
         if(station){
           q.arch(front-3.1f,balance.y+.63f,a,16.3f,12.75f,3.68f,BASALT,10);
           for(int r=-2;r<=2;r++)q.block(front-.44f,balance.y+9.4f,a+r*2.56f,.59f,15.58f,.26f,BRONZE);
         }
       }
     }
     if(j%2==(i%2)){
       float face=y>770?44.7f:39.51f+4.77f*d();
       if(lot==0&&i==3)face=47;
       q.deck(face,55,y+62,a,19.35f,station&&j<5);
       q.block(face+2.3f,y+65.5f,a,.67f,6.9f,1.18f,WEATHERED);
       q.block(face+1.94f,y+67.4f,a,.31f,1.21f,1.08f,STRIPLIGHT);
     }
   }
 }
 for(int k=0;k<9;k++){
    float y=87+126*k+14*d();
    float front=y>740?44.f:(lot?34.26f:44.f);
    float mid=(lot?0.f:-12.5f),depth=lot?116:84;
    q.deck(front,57,y,mid,depth,k%4==0&&k<5);
    for(int i=-2;i<=2;i++){
      V a=q.at(front+1,y-2,mid+depth*i*.19f);
      m.beam(a,a+q.s*(56-front)-Y*13,1.62f,WEATHERED);
    }
 }
}
inline void district(Mesh& m){
 for(int s:{-1,1}){
   for(int lot=-2;lot<=1;lot++)facades(m,s,lot);
   guides(m,s);
 }
 civicWalk(m);
 northGallery(m);
}
}
