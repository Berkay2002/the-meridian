#pragma once
#include "depths_ruin.h"

namespace depths {
constexpr double hangingGoes=102.03;
constexpr V behindTheWall{30,-30,0};
struct Hanging : Derelict{
 float t;
 struct Line{V top;float length,r,lean,pace,turn;};
 Frame hung(const Line& a){
   return level(a.top,a.turn+.12f*sinf(.31f*a.pace*t+a.top.z)).tilted(X,a.lean*sinf(a.pace*t+a.top.x)).tilted(Z,a.lean*cosf(.8f*a.pace*t+a.top.z));
 }
 void cable(const Frame& f,float length,float r,float x=0,float z=0){m.seed=.3f;m.tube(f.at(x,0,z),f.at(x,-length,z),r,r,DEEP_SHADE,8);}
 void chain(const Frame& f,float length,float r){
   constexpr float link=1.05f,half=.24f;
   m.seed=.3f;
   for(int i=0;i<int(length/link);i++){
     V side=i%2?f.x*half:f.z*half,a=f.at(0,-link*i+.12f,0),b=f.at(0,-link*(i+1)-.12f,0);
     for(int s:{-1,1})m.tube(a+side*float(s),b+side*float(s),r,r,DEEP_SHADE,6);
     for(V p:{a,b})m.tube(p-side,p+side,r,r,DEEP_SHADE,6);
   }
 }
 void hook(const Frame& f){
   block(f,v(0,-.9f,0),v(1.3f,1.8f,.8f),DEEP_SHADE);
   for(int k=0;k<9;k++){auto p=[&](int n){float a=n*.55f;return f.at(.62f*sinf(a),-1.8f-.75f*(1-cosf(a)),0);};m.tube(p(k),p(k+1),.17f-.012f*k,.158f-.012f*k,DEEP_SHADE,8);}
 }
 void pen(const Frame& f){
   constexpr float w=1.7f,h=4.2f;
   block(f,v(0,-.1f,0),v(2*w+.2f,.24f,2*w+.2f),DEEP_SHADE);
   block(f,v(.35f,-h,.2f),v(2*w-.6f,.2f,2*w-.3f),DEEP_SHADE);
   for(int a:{-1,1})for(int b:{-1,1})bar(f.at(a*w,-.1f,b*w),f.at(a*w,-h*(a+b<0?.55f:1.f),b*w),.24f,DEEP_SHADE);
   for(int k=1;k<6;k++)for(int s:{-1,1}){
     float u=-w+2*w*k/6.f;
     m.tube(f.at(u,0,s*w),f.at(u,-h*(k%3?1.f:.6f),s*w),.055f,.055f,DEEP_SHADE,5);
     m.tube(f.at(s*w,0,u),f.at(s*w,-h*(k%4?1.f:.5f),u),.055f,.055f,DEEP_SHADE,5);
   }
   Frame gate=f.moved(-w,-1.6f,w).tilted(Y,-1.9f).tilted(X,.3f);
   for(float y:{.9f,-.9f})bar(gate.at(0,y,0),gate.at(2.6f,y,0),.16f,DEEP_SHADE);
   for(int k=0;k<6;k++)m.tube(gate.at(.5f*k,-.9f,0),gate.at(.5f*k,.9f,0),.05f,.05f,DEEP_SHADE,5);
 }
 void tornPipe(const Frame& f,float length,float r){
   m.seed=.4f;
   m.tube(f.o,f.at(0,-length,0),r,r,DEEP_SHADE,22);
   for(float y=2.4f;y<length-1;y+=4.7f)for(float o:{0.f,.34f})m.tube(f.at(0,-y-o,0),f.at(0,-y-o-.2f,0),r*1.2f,r*1.2f,DEEP_SHADE,22);
   for(int k=0;k<11;k++){
     float a=2*PI*k/11;
     V out=f.x*cosf(a)+f.z*sinf(a);
     Frame g=facing(f.at(0,-length,0)+out*r,out).tilted(X,some(-.2f,.8f));
     block(g,v(0,0,0),v(.44f,2*some(.4f,1.6f),.07f),DEEP_SHADE);
   }
 }
 void walkway(const Frame& f){
   for(int s:{-1,1})girder(f.at(-7.5f,0,s*1.5f),f.at(7.5f,0,s*1.5f),.4f,.9f,DEEP_SHADE);
   for(int k=0;k<15;k++){
     if(k==4||k==5||k==11)continue;
     block(f,v(-7+1.f*k,.5f,0),v(.86f,.1f,3),DEEP_SHADE);
   }
   for(int s:{-1,1})for(int k=0;k<7;k++)bar(f.at(-7.2f+2.4f*k,.4f,s*1.5f),f.at(-7.2f+2.4f*k,1.7f,s*1.5f),.12f,DEEP_SHADE);
   bar(f.at(-7.2f,1.7f,1.5f),f.at(3.4f,1.7f,1.5f),.12f,DEEP_SHADE);
 }
 void build(){
   constexpr float ring=gateLow+1.5f;
   Line cage{v(-7.5f,ring,5.5f),24,.13f,.012f,.62f,.5f},hoist{v(7.3f,ring,9.4f),41,.1f,.01f,.5f,.2f},bridge{v(7.6f,ring,-5.5f),92,.17f,.012f,.36f,.75f},
     car{v(-7.7f,ring,-8.5f),160,.21f,.011f,.27f,.3f},lost{v(7.9f,ring,3.5f),285,.24f,.008f,.2f,1.2f},bare{v(-3.4f,ring,11.9f),66,.12f,.02f,.45f,0},thin{v(3.1f,ring,-11.8f),128,.13f,.016f,.33f,0};
   Frame f=hung(cage);cable(f,cage.length,cage.r);pen(f.moved(0,-cage.length,0).tilted(Z,.21f));
   f=hung(hoist);chain(f,hoist.length,hoist.r);hook(f.moved(0,-hoist.length,0));
   f=hung(bridge);cable(f,bridge.length,bridge.r);
   Frame deck=f.moved(0,-bridge.length-5,0).tilted(Z,.34f);
   for(float x:{-6.4f,6.4f})m.tube(f.at(0,-bridge.length,0),deck.at(x,.4f,0),.12f,.12f,DEEP_SHADE,7);
   walkway(deck);
   for(const Line& a:{car,lost}){
     f=hung(a);cable(f,a.length,a.r);
     Frame g=f.moved(0,-a.length,0).tilted(Z,.1f);
     carriage(Frame{g.at(0,-7,-1.6f),g.y*-1.f,g.z,cross(g.y*-1.f,g.z)});
   }
   for(const Line& a:{bare,thin})cable(hung(a),a.length,a.r);
   tornPipe(level(v(-7,ring+2,-1.6f),.3f).tilted(Z,.07f),21,.85f);
 }
 Hanging(Mesh& mesh,double film):Derelict(mesh),t(float(film)){d=Dice{77213};}
};
inline void hanging(Mesh& m,double film){
 size_t first=m.vertices.size();
 float saved=m.seed;
 Hanging{m,film}.build();
 m.seed=saved;
 if(film>=hangingGoes)std::fill(m.vertices.begin()+first,m.vertices.end(),behindTheWall);
}
}
