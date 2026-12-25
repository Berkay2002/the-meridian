#pragma once
#include "cavern_life_kit.h"

namespace cavern {
constexpr float swivelUp=68;
inline const V chainHooks[]={v(-47,15,0),v(31,21,8),v(31,21,-8)};

struct Rig : Smith{
 Rig(Mesh& mesh):Smith{mesh,50923,1}{}
 const V neck=v(38,0,0);

 void girders(){
   constexpr int bays=5;
   auto at=[](int i,float y,float z){return v(-58+17.2f*i,y,z);};
   for(int s:{-1,1}){
     float z=6.6f*s;
     for(float y:{-7.f,7.f})slabOn(level(rgb(0)),v(-14.6f,y,z),v(87,2.4f,1.9f),STEEL,0,.4f);
     for(int i=0;i<=bays;i++){
       strut(at(i,-7,z),at(i,7,z),1.9f);
       if(i<bays)strut(at(i,i%2?7.f:-7.f,z),at(i+1,i%2?-7.f:7.f,z),1.9f);
     }
   }
   for(int i=0;i<=bays;i++)strut(at(i,-7,-6.6f),at(i,-7,6.6f),1.6f);
   Frame f=level(rgb(0));
   for(int i=0;i<9;i++)if(i%4!=2)slabOn(f.tilted(X,some(-.05f,.05f)),v(-33+6.6f*i,8.5f,i<4?5.6f:-5.6f),v(6.2f,.6f,some(3.4f,5)),STEEL);
   for(int i=0;i<6;i++){
     if(i==2)continue;
     slabOn(f,v(-33+10.4f*i,7.6f,9.4f),v(10,.4f,2.6f),STEEL);
     strut(v(-33+10.4f*i,7.4f,9.4f),v(-33+10.4f*i,2,6.8f),.7f);
   }
   rail(v(-38,7.8f,10.6f),v(24,7.8f,10.6f),2.4f,5.2f,.5f,.22f);
 }
 void engineHouse(){
   Frame f=level(v(-51,0,0));
   slabOn(f,v(0,-7.6f,0),v(21,1.6f,20),STEEL,0,.4f);slabOn(f,v(0,3.4f,0),v(20,1,19),STEEL,0,.5f);
   Frame lid=f.tilted(Z,.05f);
   slabOn(lid,v(-1,14.4f,0),v(24,1.2f,22),STEEL,0,.5f);
   for(int s:{-1,1})for(int i=0;i<5;i++)slabOn(f,v(-9.4f+4.7f*i,3.4f,9.2f*s),v(.9f,21,.9f),STEEL,0,.4f);
   for(int s:{-1,1})for(int i=0;i<4;i++){
     if(!chance(.24f))slabOn(f,v(-7+4.7f*i,-2.2f,9*s),v(4,9.6f,.5f),chance(.5f)?STONE:STEEL);
     if(chance(.55f))slabOn(f.tilted(Z,some(-.05f,.05f)),v(-7+4.7f*i,some(5,6),9*s),v(4,some(2,4),.5f),STEEL);
   }
   for(int s:{-1,1}){slabOn(f,v(9.7f*s,-1.5f,0),v(.5f,9,15),STONE);if(s<0)slabOn(f,v(9.7f*s,8,3.6f),v(.5f,9,8),STONE);}
   column(v(-57,-1.6f,0),v(-44,-1.6f,0),4.2f,4.2f,STEEL,12,0,.4f);
   for(int i=0;i<4;i++)hoop(across(v(-56+3.6f*i,-1.6f,0),X),4,5.2f,1,14);
   constexpr float tall[]={10,14,6.5f,12};
   for(int i=0;i<4;i++){
     V a=v(-59+4.4f*i,14,i%2?5.f:-4.f),b=a+Y*tall[i];
     column(a,b,1.3f,1.2f,STEEL,8,0,.4f);
     if(i!=2)column(b-Y*.4f,b+v(-3.2f,1.8f,0),1.2f,1.5f,STEEL,8,0,.4f);
     hoop(across(mix(a,b,.6f),Y),1.2f,1.7f,.6f,8);
   }
   for(int i=0;i<4;i++){
     slabOn(level(v(-59+4.6f*i,-15.2f-.5f*(i%2),0),i==2?.12f:0),rgb(0),v(3.3f,6.4f,17),STONE,0,.5f);
     for(int s:{-1,1})strut(v(-59+4.6f*i,-12,6.5f*s),v(-59+4.6f*i,-7.8f,6.5f*s),.9f);
   }
   wheel(across(v(-62,3.4f,0),X),8.4f,1.4f,3,18);
   for(int k=0;k<6;k++){float a=PI/3*k+.2f;strut(v(-62.4f,3.4f,0),v(-62.4f,3.4f+7*sinf(a),7*cosf(a)),1.5f);}
   flight(v(-39,-7,10.6f),v(-49,3.6f,10.6f),Z*.9f,.4f);flight(v(-49,3.6f,10.6f),v(-40,14.4f,10.6f),Z*.9f,.4f);
   rail(v(-62,15,-10.4f),v(-41,15.8f,-10.4f),2.2f,3.6f,.4f,.2f);
 }
 void winches(){
   for(int i=0;i<2;i++){
     float x=-33+13.5f*i,r=i?5:6.2f;
     V o=v(x,9+r,0);
     column(o-Z*5.2f,o+Z*5.2f,.55f*r,.55f*r,STEEL,12,0,.3f);
     for(int s:{-1,1}){
       wheel(across(o+Z*(5.6f*s),Z),r,.8f,5,18);
       strut(v(x-5,8.6f,7.4f*s),o+Z*(7.4f*s),1.2f);strut(v(x+5,8.6f,7.4f*s),o+Z*(7.4f*s),1.2f);
     }
     for(int k=0;k<4;k++)hoop(across(o+Z*(-3.6f+2.4f*k),Z),.55f*r,.72f*r,1.7f,12);
   }
   for(int s:{-1,1}){rope(neck+Y*20,v(90,31,s*1.1f),1.6f,.34f,6);rope(neck+Y*20,v(-41,15.6f,s*7.f),2,.34f,6);}
 }
 void head(){
   column(neck+Y*15,neck-Y*13,12,12.6f,STEEL,24,0,.4f);
   for(float y:{15.f,-12.f})hoop(across(neck+Y*y,Y),11,14.4f,2.4f,24);
   column(neck+Y*16,neck+Y*20.4f,11.4f,6.4f,STEEL,18,0,.4f);
   gear(across(neck+Y*2.6f,Y),13.6f,2.6f,30,0,.08f);
   for(int s:{-1,1})for(int e:{-1,1})slabOn(level(v(31+2.1f*e,21,8.f*s)),rgb(0),v(1,5.6f,4),STEEL,0,.4f);
   hoop(across(neck-Y*15.4f,Y),7,15.6f,3.6f,24);
   for(int k=0;k<12;k++){
     if(k==5)continue;
     float a=2*PI*k/12+.2f;V out=v(cosf(a),0,sinf(a)),p=neck+out*14.2f-Y*16.6f;
     column(p,p+out*.5f-Y*6.4f,1.9f,.2f,STEEL,6,.3f,.9f);
   }
 }
 void auger(){
   constexpr int turn=20,parts=70;
   constexpr float from=-17,drop=37,point=9;
   auto core=[&](float t){return mix(8.6f,2.2f,t);};
   for(int k=0;k<4;k++)column(neck+Y*(from-drop*.25f*k),neck+Y*(from-drop*.25f*(k+1)),core(.25f*k),core(.25f*(k+1)),STEEL,16,0,.4f);
   auto at=[&](int i,float r,float up){float a=2*PI*i/turn+.7f;return neck+v(cosf(a)*r,from-1.5f-drop*i/parts+up,sinf(a)*r);};
   auto out=[&](int i){float t=float(i)/parts;return core(t)+mix(5.8f,2.6f,t);};
   cut(STEEL,.1f,.6f);
   for(int i=0;i<parts;i++){
     float a=out(i),b=out(i+1),c=.9f*core(float(i)/parts),e=.9f*core(float(i+1)/parts);
     m.quad(at(i,c,1.1f),at(i+1,e,1.1f),at(i+1,b,.8f),at(i,a,.8f),CAVERN_MASS);m.quad(at(i,a,-.8f),at(i+1,b,-.8f),at(i+1,e,-1.1f),at(i,c,-1.1f),CAVERN_MASS);
     m.quad(at(i,a,.8f),at(i+1,b,.8f),at(i+1,b,-.8f),at(i,a,-.8f),CAVERN_MASS);
   }
   column(neck+Y*(from-drop),neck+Y*(from-drop-point),3.6f,.2f,STEEL,12,.2f,.7f);
 }
 void leg(float turn,float lift,float hang,float splay){
   V out=v(cosf(turn),0,sinf(turn)),side=cross(Y,out);
   auto at=[&](float r,float y,float s=0){return neck+out*r+Y*y+side*s;};
   V elbow=at(11+23*cosf(lift),-4+23*sinf(lift)),knee=elbow+out*(sinf(splay)*hang)-Y*(cosf(splay)*hang);
   slabOn(depths::facing(at(11.6f,-4),out),rgb(0),v(6.4f,7,4),STEEL,0,.4f);
   for(int s:{-1,1}){
     strut(at(11,-4,1.9f*s),elbow+side*(1.5f*s),1.7f);
     strut(elbow+side*(1.2f*s),knee+side*(.8f*s),1.5f);
   }
   for(int k=1;k<5;k++){V c=mix(at(11,-4),elbow,k/5.f);strut(c-side*1.9f,c+side*1.9f,1.2f);}
   for(int k=1;k<6;k++){V c=mix(elbow,knee,k/6.f);strut(c-side*1.2f,c+side*1.2f,1.1f);}
   column(elbow-side*2.9f,elbow+side*2.9f,2.3f,2.3f,STEEL,10,0,.4f);
   ram(at(11.5f,-13),mix(at(11,-4),elbow,.72f)-Y*.6f,1.1f);
   ram(mix(at(11,-4),elbow,.5f)+Y*2.4f,mix(elbow,knee,.34f)+out*1.4f,1,.5f);
   rope(at(11,2,2.4f),mix(elbow,knee,.3f)+side*2,6,.32f,8);
   column(knee-side*2.2f,knee+side*2.2f,1.7f,1.7f,STEEL,8,0,.4f);
   Frame foot=depths::facing(knee-Y*2.6f,out).tilted(X,some(-.5f,.3f));
   slabOn(foot,v(0,-.6f,0),v(8.6f,1.7f,7),STEEL,0,.4f);
   for(int i=-1;i<=1;i++)for(int k=-1;k<=1;k+=2)column(foot.at(2.9f*i,-1,2.3f*k),foot.at(3.1f*i,-4,2.6f*k),.9f,.1f,STEEL,5,.2f,.7f);
 }
 void jib(){
   for(int s:{-1,1})slabOn(level(v(49,1,5.f*s)),rgb(0),v(5,12,1.6f),STEEL,0,.4f);
   lattice(v(48,1,0),v(90,29.6f,0),9,2.6f,8,.85f,.06f);
   wheel(across(v(91.6f,30,0),Z),2.6f,.9f,4,12);
   for(int s:{-1,1})rope(v(92.6f,29,s*.7f),v(92.6f,-13,s*.7f),0,.24f,3);
   slabOn(level(v(92.6f,-15,0)),rgb(0),v(4,5,2),STEEL,0,.4f);wheel(across(v(92.6f,-14,1.4f),Z),1.7f,.4f,3,10);
   hook(v(92.6f,-16.6f,0),3.4f);
   links(v(74,18,2),v(76,-15,2),7,2.6f,.6f);
 }
 void hoses(){
   for(int s:{-1,1})rope(v(-26,-7,5*s),neck+v(-11,-11,5*s),14+s,.9f,12);
   for(int k=0;k<3;k++)trail(v(some(-50,-10),-8,some(-7,7)),some(12,30),.44f);
   links(v(-60,-9,7),v(-61,-46,8),8,2.9f,.7f);
   links(v(-21,-7,-6),v(-20,-25,-7),4,2.7f,.65f);
   hook(v(-20,-24.6f,-7),2.6f);
 }
 void build(){
   girders();engineHouse();winches();head();auger();
   leg(.62f,.42f,30,.1f);leg(-.74f,.95f,21,.34f);leg(1.86f,.2f,13,-.18f);
   jib();hoses();
   strut(v(21.6f,-7,5.4f),v(21.6f,-10.2f,5.4f),.5f);
   glowAt(v(91.6f,33.6f,0),1.3f,WARNING);glowAt(v(-58,16.4f,0),1.2f,WARNING);glowAt(v(21.6f,-10.6f,5.4f),.6f,PILOT);
 }
};
inline Mesh borerMesh(){Mesh m;Rig{m}.build();return m;}
inline Mesh chainMesh(int links,float pitch,float wide,float w,bool ends){
 Mesh m;
 Smith k(m,2203,1);
 k.links(rgb(0),Y*(-pitch*links),links,wide,w);
 if(ends)for(V p:{rgb(0),Y*(-pitch*links)}){k.slabOn(level(p),rgb(0),v(4.6f,3.4f,2.6f),STEEL,0,.4f);k.column(p-X*3,p+X*3,1,1,STEEL,8,0,.4f);}
 return m;
}
}
