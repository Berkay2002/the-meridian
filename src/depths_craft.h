#pragma once
#include "depths_cloth.h"
#include "depths_kit.h"

namespace depths {
struct Hunter : Kit{
 struct Station{float z,wide,high,deep;};
 static constexpr int stations=6,sides=4;
 static constexpr Station hull[stations]={{-5.7f,.5f,.5f,.3f},{-4.3f,1.2f,1.f,.8f},{-1.5f,1.8f,1.3f,1.08f},{1.9f,1.72f,1.25f,1.08f},{4.f,1.2f,.9f,.86f},{5.4f,.5f,.35f,.4f}};
 static constexpr float bay=.52f,bayBack=-1.9f,bayFront=2.3f,bayDeep=.42f,winch=-1.62f,hubX=3.5f,hubY=.15f;
 static constexpr U trim=DEEP_ARMOUR;
 static constexpr float palePaint=linenSeed+.5f,workLight=(BRAZIER+.5f)/16;
 Frame f;
 float t;
 Hunter(Mesh& mesh,const Frame& at,float film):Kit{mesh,Dice{hash32(9341)}},f(at),t(film){}

 static Station at(float z){
   int i=0;
   while(i<stations-2&&z>hull[i+1].z)i++;
   const Station &a=hull[i],&b=hull[i+1];
   float u=(z-a.z)/(b.z-a.z);
   return {z,mix(a.wide,b.wide,u),mix(a.high,b.high,u),mix(a.deep,b.deep,u)};
 }
 static V corner(const Station& a,int k){
   switch(k){
   case 0:return v(.5f*a.wide,a.high,a.z);
   case 1:return v(a.wide,.2f*a.high,a.z);
   case 2:return v(a.wide,-.3f*a.deep,a.z);
   case 3:return v(.66f*a.wide,-a.deep,a.z);
   default:return v(fminf(bay,.5f*a.wide),-a.deep,a.z);
   }
 }
 V put(V a,int s)const{return f.at(s*a.x,a.y,a.z);}
 void solid(V a,V b,V size,U mat){block(f,(a+b)*.5f,size,mat);}
 void plate(const V (&q)[4],int s,float gap,float lift,U mat){
   V n=cross(q[1]-q[0],q[3]-q[0]);
   n=unit(n)*(dot(n,(q[0]+q[2])*.5f*v(1,1,0))<0?-lift:lift);
   V foot[4],top[4];
   for(int k=0;k<4;k++){
     V p=q[k]+(unit(q[(k+1)%4]-q[k])+unit(q[(k+3)%4]-q[k]))*gap;
     foot[k]=put(p,s);top[k]=put(p+n,s);
   }
   m.quad(top[0],top[1],top[2],top[3],mat);
   for(int k=0;k<4;k++)m.quad(foot[k],foot[(k+1)%4],top[(k+1)%4],top[k],mat);
 }
 U paint(){
   float pick=d();
   m.seed=d();
   return pick<.24f?DEEP_SUIT:pick<.38f?DEEP_CABLE:DEEP_ARMOUR;
 }
 void skin(){
   for(int s:{-1,1})for(int i=0;i+1<stations;i++)for(int k=0;k<sides;k++){
     const Station &a=hull[i],&b=hull[i+1];
     m.seed=.5f;
     m.quad(put(corner(a,k),s),put(corner(b,k),s),put(corner(b,k+1),s),put(corner(a,k+1),s),DEEP_SHADE);
     int parts=std::max(1,int((b.z-a.z)/1.1f));
     for(int j=0;j<parts;j++){
       Station c=at(mix(a.z,b.z,float(j)/parts)),e=at(mix(a.z,b.z,float(j+1)/parts));
       U mat=paint();
       plate({corner(c,k),corner(e,k),corner(e,k+1),corner(c,k+1)},s,.05f,some(.03f,.07f),mat);
     }
   }
   m.seed=.5f;
   for(int i=0;i+1<stations;i++)m.quad(put(corner(hull[i],0),-1),put(corner(hull[i+1],0),-1),put(corner(hull[i+1],0),1),put(corner(hull[i],0),1),DEEP_ARMOUR);
   for(int i:{0,stations-1})for(int k=0;k<sides;k++)m.quad(put(corner(hull[i],k),-1),put(corner(hull[i],k),1),put(corner(hull[i],k+1),1),put(corner(hull[i],k+1),-1),DEEP_SHADE);
   const float worn[][2]={{-4.1f,-2.7f},{-2.62f,-1.6f},{-1.4f,.35f},{.6f,1.85f},{1.95f,2.4f},{2.75f,3.9f}};
   m.seed=palePaint;
   for(int s:{-1,1})for(const auto& w:worn){
     auto rim=[&](float z,float u){Station a=at(z);return put(mix(corner(a,3),corner(a,4),u)-v(0,.082f,0),s);};
     m.quad(rim(w[0],.3f),rim(w[1],.3f),rim(w[1],.55f),rim(w[0],.55f),DEEP_RAG);
   }
   for(int s:{-1,1})for(int k:{2,3}){
     m.seed=.6f;
     for(int i=1;i+2<stations;i++)bar(put(corner(hull[i],k)*v(1.01f,1.03f,1),s),put(corner(hull[i+1],k)*v(1.01f,1.03f,1),s),.1f,trim);
   }
 }
 void belly(){
   auto low=[&](float x,float z,float up){return f.at(x,-at(z).deep+up,z);};
   m.seed=.5f;
   const float cuts[]={hull[0].z,hull[1].z,-3.1f,bayBack,hull[2].z,hull[3].z,bayFront,3.1f,hull[4].z,hull[5].z};
   for(int i=0;i<9;i++){
     float a=cuts[i],b=cuts[i+1],p=corner(at(a),4).x,q=corner(at(b),4).x;
     m.seed=.5f;
     if(a<bayBack||b>bayFront){
       m.quad(low(-p,a,0),low(p,a,0),low(q,b,0),low(-q,b,0),DEEP_SHADE);
       for(int s:{-1,1}){
         m.seed=d();
         plate({v(.03f,-at(a).deep,a),v(.03f,-at(b).deep,b),v(q,-at(b).deep,b),v(p,-at(a).deep,a)},s,.04f,some(.03f,.06f),DEEP_ARMOUR);
       }
       continue;
     }
     m.quad(low(-p,a,bayDeep),low(p,a,bayDeep),low(q,b,bayDeep),low(-q,b,bayDeep),DEEP_ARMOUR);
     for(int s:{-1,1})m.quad(low(s*p,a,0),low(s*q,b,0),low(s*q,b,bayDeep),low(s*p,a,bayDeep),DEEP_ARMOUR);
   }
   for(float z:{bayBack,bayFront}){float p=corner(at(z),4).x;m.quad(low(-p,z,0),low(p,z,0),low(p,z,bayDeep),low(-p,z,bayDeep),DEEP_SHADE);}
   for(int s:{-1,1}){
     m.seed=.6f;
     bar(low(s*bay,bayBack,-.02f),low(s*bay,-1.5f,-.02f),.09f,trim);bar(low(s*bay,-1.5f,-.02f),low(s*bay,1.9f,-.02f),.09f,trim);bar(low(s*bay,1.9f,-.02f),low(s*bay,bayFront,-.02f),.09f,trim);
   }
   for(int k=0;k<6;k++){
     float z=mix(bayBack+.3f,bayFront-.3f,k/5.f);
     m.seed=.3f;
     bar(low(-bay,z,.1f),low(bay,z,.1f),.1f,DEEP_CABLE);
     m.seed=workLight;
     m.quad(low(-bay,z-.03f,.156f),low(bay,z-.03f,.156f),low(bay,z+.03f,.156f),low(-bay,z+.03f,.156f),DEEP_LAMP);
   }
   struct Run{float x,up,r;U mat;};
   for(Run a:{Run{-.33f,.26f,.075f,DEEP_ARMOUR},{-.12f,.29f,.05f,DEEP_CABLE},{.06f,.28f,.045f,DEEP_ARMOUR},{.31f,.25f,.09f,DEEP_SUIT}}){
     float last=bayBack+.05f;
     m.seed=.6f;
     for(float z:{-1.5f,1.9f,bayFront-.05f}){pipe(low(a.x,last,a.up),low(a.x,z,a.up),a.r,a.mat,9);last=z;}
     for(int k=0;k<4;k++){float z=mix(bayBack+.6f,bayFront-.5f,k/3.f);pipe(low(a.x,z-.05f,a.up),low(a.x,z+.05f,a.up),1.45f*a.r,DEEP_ARMOUR,9);}
   }
 }
 void vents(){
   for(int s:{-1,1})for(float z:{-2.6f,.2f}){
     Station a=at(z-.8f),b=at(z+.8f);
     V p[4]={corner(a,2),corner(b,2),corner(b,3),corner(a,3)};
     auto on=[&](float u,float w,float lift){
       V q=mix(mix(p[0],p[1],u),mix(p[3],p[2],u),w),n=unit(cross(p[3]-p[0],p[1]-p[0]));
       return put(q+(n.y<0?n:-n)*lift,s);
     };
     m.seed=.4f;
     m.quad(on(0,.12f,.085f),on(1,.12f,.085f),on(1,.88f,.085f),on(0,.88f,.085f),DEEP_VISOR);
     for(int k=0;k<5;k++){
       float w=.2f+.15f*k;
       m.seed=.5f;
       m.quad(on(0,w,.09f),on(1,w,.09f),on(1,w+.075f,.17f),on(0,w+.075f,.17f),DEEP_ARMOUR);
     }
     m.seed=.6f;
     for(float w:{.1f,.9f})bar(on(0,w,.11f),on(1,w,.11f),.08f,trim);
     for(float u:{0.f,1.f})bar(on(u,.1f,.11f),on(u,.9f,.11f),.09f,trim);
     for(int k=0;k<4;k++){
       float w=.18f+.2f*k,reach=some(.5f,1.1f);
       m.tri(on(-.04f,w,.076f),on(-.04f,w+.13f,.076f),on(-.04f-reach,w+.06f,.076f),DEEP_SHADE);
     }
   }
 }
 void gear(){
   for(int s:{-1,1}){
     auto o=[&](float x,float y,float z){return f.at(s*x,y,z);};
     m.seed=.6f;
     pipe(o(1.42f,-1.98f,-2.7f),o(1.42f,-1.98f,2.6f),.075f,trim,9);
     pipe(o(1.42f,-1.98f,2.6f),o(1.36f,-1.72f,3.3f),.075f,trim,9);
     for(float z:{-1.9f,1.7f}){bar(o(1.05f,-1.f,z),o(1.42f,-1.95f,z+.12f),.13f,DEEP_ARMOUR);bar(o(.7f,-1.06f,z+.1f),o(1.4f,-1.86f,z+.12f),.07f,DEEP_CABLE);}
     m.seed=.2f;
     pipe(o(2.16f,-.5f,-2.2f),o(2.16f,-.5f,1.5f),.33f,DEEP_ARMOUR,14);
     m.tube(o(2.16f,-.5f,1.5f),o(2.16f,-.5f,2.f),.33f,.1f,DEEP_CABLE,14);
     m.tube(o(2.16f,-.5f,-2.2f),o(2.16f,-.5f,-2.6f),.33f,.16f,DEEP_CABLE,14);
     m.seed=.6f;
     for(float z:{-1.7f,-.35f,1.f}){pipe(o(2.16f,-.5f,z-.11f),o(2.16f,-.5f,z+.11f),.37f,DEEP_CABLE,14);bar(o(1.6f,-.35f,z),o(2.f,-.4f,z),.12f,DEEP_ARMOUR);}
     m.tube(o(.62f,.1f,-5.2f),o(.68f,.1f,-6.3f),.34f,.4f,DEEP_ARMOUR,14);
     m.tube(o(.68f,.1f,-6.29f),o(.68f,.1f,-6.33f),.31f,.31f,DEEP_SHADE,14);
     pipe(o(.94f,-1.12f,-3.4f),o(.94f,-1.17f,-1.5f),.05f,DEEP_CABLE,8);
     pipe(o(.94f,-1.17f,-1.5f),o(.94f,-1.17f,1.8f),.05f,DEEP_CABLE,8);
   }
   m.seed=.4f;
   block(f,v(0,.3f,-5.15f),v(4.2f,.09f,.95f),DEEP_ARMOUR);
   for(int s:{-1,1}){block(f,v(s*2.1f,.42f,-5.2f),v(.1f,.8f,1.2f),DEEP_ARMOUR);block(f,v(s*1.2f,.24f,-5.6f),v(1.5f,.05f,.12f),DEEP_ARMOUR);}
   block(f,v(0,1.7f,-3.6f),v(.12f,1.7f,2.1f),DEEP_ARMOUR);
   block(f,v(0,1.35f,2.6f),v(1.5f,.6f,2.1f),DEEP_VISOR);
 }
 void nose(){
   m.seed=.6f;
   Station a=at(4.15f),b=at(5.2f);
   for(int s:{-1,1}){
     plate({corner(a,1),corner(b,1),corner(b,2),corner(a,2)},s,.08f,.09f,DEEP_VISOR);
     plate({corner(a,2),corner(b,2),corner(b,3),corner(a,3)},s,.06f,.09f,DEEP_VISOR);
     pipe(f.at(s*.34f,-.55f,4.9f),f.at(s*.34f,-.5f,5.9f),.03f,DEEP_ARMOUR,7);
   }
   V o=f.at(0,-1.12f,3.75f);
   m.tube(o+f.y*.35f,o,.36f,.36f,DEEP_ARMOUR,16);m.tube(o,o-f.y*.2f,.36f,.2f,DEEP_SUIT,16);
   V look=unit(f.z*.6f-f.y);
   m.tube(o-f.y*.05f,o-f.y*.05f+look*.34f,.15f,.15f,DEEP_ARMOUR,12);
   m.tube(o-f.y*.05f+look*.34f,o-f.y*.05f+look*.35f,.12f,.12f,DEEP_VISOR,12);
 }
 void cradle(){
   m.seed=.5f;
   for(int s:{-1,1}){
     block(f,v(s*.45f,-1.38f,0),v(.09f,.78f,1.3f),DEEP_ARMOUR);
     bar(f.at(s*.45f,-1.7f,-.5f),f.at(s*.45f,-2.5f,-.34f),.08f,DEEP_ARMOUR);
     bar(f.at(s*.45f,-1.7f,.5f),f.at(s*.45f,-2.5f,.34f),.08f,DEEP_ARMOUR);
     bar(f.at(s*.45f,-2.5f,-.4f),f.at(s*.45f,-2.5f,.4f),.08f,DEEP_ARMOUR);
   }
   m.seed=.2f;
   pipe(f.at(-.4f,-1.45f,0),f.at(.4f,-1.45f,0),.3f,DEEP_CABLE,14);
   for(float x:{-.36f,.36f})pipe(f.at(x-.03f,-1.45f,0),f.at(x+.03f,-1.45f,0),.37f,DEEP_ARMOUR,14);
   block(f,v(.72f,-1.32f,.2f),v(.4f,.42f,.6f),DEEP_SUIT);
 }
 void lampHouse(){
   V o=f.at(0,-1.1f,-2.45f);
   m.seed=.7f;
   for(int k=0;k<18;k++){
     auto p=[&](int n,float r,float y){float a=2*PI*n/18;return o+f.x*(r*cosf(a))+f.z*(r*sinf(a))+f.y*y;};
     m.quad(p(k,.4f,.3f),p(k+1,.4f,.3f),p(k+1,.33f,-.26f),p(k,.33f,-.26f),DEEP_ARMOUR);
     m.quad(p(k+1,.26f,.02f),p(k,.26f,.02f),p(k,.29f,-.26f),p(k+1,.29f,-.26f),DEEP_ARMOUR);
     m.quad(p(k,.29f,-.26f),p(k,.33f,-.26f),p(k+1,.33f,-.26f),p(k+1,.29f,-.26f),DEEP_ARMOUR);
   }
   for(int s:{-1,1})bar(o+f.x*(s*.1f)-f.y*.27f-f.z*.31f,o+f.x*(s*.1f)-f.y*.27f+f.z*.31f,.03f,DEEP_CABLE);
   m.seed=(PENDANT+.5f)/16;
   m.tube(o+f.y*.03f,o-f.y*.06f,.24f,.2f,DEEP_LAMP,16);
 }
 void rotors(){
   for(int s:{-1,1}){
     for(float z:{-3.1f,2.4f}){
       V hub=f.at(s*hubX,hubY,z);
       auto p=[&](int n,float r,float y){float a=2*PI*n/24;return hub+f.x*(r*cosf(a))+f.z*(r*sinf(a))+f.y*y;};
       for(int k=0;k<24;k++){
         m.seed=k%6?.3f:.9f;
         U shell=k%6?DEEP_ARMOUR:DEEP_CABLE;
         m.quad(p(k,1.62f,-.34f),p(k+1,1.62f,-.34f),p(k+1,1.55f,.42f),p(k,1.55f,.42f),shell);
         m.quad(p(k+1,1.36f,-.4f),p(k,1.36f,-.4f),p(k,1.36f,.42f),p(k+1,1.36f,.42f),DEEP_SHADE);
         m.quad(p(k,1.36f,-.4f),p(k+1,1.36f,-.4f),p(k+1,1.46f,-.47f),p(k,1.46f,-.47f),DEEP_ARMOUR);
         m.quad(p(k,1.46f,-.47f),p(k+1,1.46f,-.47f),p(k+1,1.62f,-.34f),p(k,1.62f,-.34f),shell);
         m.quad(p(k,1.36f,.42f),p(k,1.55f,.42f),p(k+1,1.55f,.42f),p(k+1,1.36f,.42f),DEEP_ARMOUR);
       }
       m.seed=.4f;
       for(int k=0;k<5;k++){
         float a=2*PI*k/5+s*11.f*t;
         V tip=f.x*cosf(a)+f.z*sinf(a),side=f.x*-sinf(a)+f.z*cosf(a);
         m.quad(hub+side*.12f,hub+tip*1.3f+side*.16f,hub+tip*1.3f-side*.16f+f.y*.12f,hub-side*.12f+f.y*.12f,DEEP_SUIT);
       }
       for(int k=0;k<3;k++){float a=PI*k/3+.5f*PI;V way=f.x*cosf(a)+f.z*sinf(a);bar(hub-way*1.4f-f.y*.32f,hub+way*1.4f-f.y*.32f,.1f,DEEP_ARMOUR);}
       m.tube(hub-f.y*.5f,hub+f.y*.3f,.2f,.27f,DEEP_ARMOUR,12);
       m.seed=.3f;
       bar(f.at(s*1.5f,.05f,z),f.at(s*2.05f,.12f,z),.34f,DEEP_SUIT);
       pipe(f.at(s*1.4f,-.2f,z+.25f),f.at(s*2.05f,-.1f,z+.25f),.06f,DEEP_ARMOUR,8);
       pipe(f.at(s*1.4f,-.2f,z-.25f),f.at(s*2.05f,-.1f,z-.25f),.05f,DEEP_CABLE,8);
     }
     m.seed=.5f;
     block(f,v(s*hubX,hubY,-.35f),v(.34f,.3f,2.6f),DEEP_ARMOUR);
     for(int e:{-1,1})bar(f.at(s*hubX+e*.17f,0,-1.6f),f.at(s*hubX+e*.17f,0,.95f),.07f,DEEP_ARMOUR);
     for(float z:{-1.3f,-.35f,.6f})block(f,v(s*hubX,hubY,z),v(.44f,.4f,.16f),DEEP_CABLE);
     V tail=f.at(s*hubX,-.24f,-4.72f);
     m.tube(tail+f.z*.24f,tail-f.z*.12f,.1f,.12f,DEEP_ARMOUR,10);
     m.seed=(TRAIN+.5f)/16;
     m.tube(tail-f.z*.121f,tail-f.z*.13f,.08f,.08f,DEEP_LAMP,10);
   }
 }
 void build(){
   skin();belly();vents();gear();nose();cradle();lampHouse();rotors();
   m.seed=.4f;
 }
};
}
