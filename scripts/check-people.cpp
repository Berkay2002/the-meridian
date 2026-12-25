#include "../src/depths.h"
#include "../src/view.h"
#include <cstdio>
#include <stdexcept>

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
Mesh peopleAt(double t){Mesh m;depths::Life{m,t}.people();return m;}
struct Stare{V eyes,look,front;};
Stare stareIn(const Mesh& m){
 V eye[2]={rgb(0),rgb(0)},look=rgb(0);float count[2]={};
 V hearth=depths::barrel()-v(.8f,0,-.7f);
 int seen=0;V first=rgb(0);
 for(size_t i=0;i<m.faces.size();i++){
   const Face& f=m.faces[i];
   if(f.mat!=DEEP_FLESH||f.seed!=depths::irisSeed)continue;
   V p=(m.vertices[3*i]+m.vertices[3*i+1]+m.vertices[3*i+2])/3;
   if(len(v(p.x-hearth.x,0,p.z-hearth.z))>1)continue;
   if(!seen++)first=p;
   int k=len(p-first)>.03f;
   eye[k]=eye[k]+p;count[k]++;if(f.smooth)look=look+m.smoothing[f.smooth-1].a;
 }
 require(count[0]>0&&count[0]==count[1],"The man at the fire has lost an eye");
 V a=eye[0]/count[0],b=eye[1]/count[1],front=unit(cross(unit(b-a),Y));
 look=unit(-look);
 return {(a+b)*.5f,look,front};
}
Stare stareAt(double t){return stareIn(peopleAt(t));}
bool hidden(const Mesh& m,V from,V to){
 V way=to-from;
 for(size_t i=0;i<m.faces.size();i++){
   if(m.faces[i].mat==DEEP_FLESH)continue;
   V a=m.vertices[3*i],e=m.vertices[3*i+1]-a,f=m.vertices[3*i+2]-a,p=cross(way,f),s=from-a,q=cross(s,e);
   float det=dot(e,p);
   if(fabsf(det)<1e-12f)continue;
   float u=dot(s,p)/det,w=dot(way,q)/det,reach=dot(f,q)/det;
   if(u>=0&&w>=0&&u+w<=1&&reach>.01f&&reach<.999f)return true;
 }
 return false;
}
void turn(){
 auto towards=[](double t,V target){
   Stare s=stareAt(t);V to=unit(target-s.eyes);
   return v(dot(s.look,to),dot(s.front,to),0);
 };
 auto lens=[](double t){Cam c=filmView(shot::moment(int(t*24+.5)));return c.o;};
 V before=towards(depths::figureTurns-.1,depths::barrel()+Y*.2f);
 printf("Before the turn: gaze on the fire %.3f, face towards it %.3f\n",before.x,before.y);
 require(before.x>.95f&&before.y>.8f,"The man does not watch his fire");
 for(int frame:{2609,2611,2613}){
   double t=frame/24.;V now=towards(t,lens(t));
   Mesh m=peopleAt(t);
   require(!hidden(m,lens(t),stareIn(m).eyes),"His hood or beard hides his eyes");
   printf("Frame %d: gaze on the lens %.3f, face towards it %.3f\n",frame,now.x,now.y);
   require(now.x>.98f&&now.y>.85f,"The man does not turn his face to the lens");
 }
}
void met(){
 int frames=0;
 for(int frame=2580;frame<=2630;frame++){
   Cam c=filmView(shot::moment(frame));Stare s=stareAt(frame/24.);
   V to=s.eyes-c.o;float away=dot(to,c.f);
   bool shown=away>0&&fabsf(dot(to,c.r))<dot(c.r,c.r)*away&&fabsf(dot(to,c.u))<dot(c.u,c.u)*away;
   frames+=shown&&dot(s.look,unit(-to))>.98f&&dot(s.front,unit(-to))>.85f;
 }
 printf("His face meets the lens for %d frames\n",frames);
 require(frames>=20,"The man leaves the picture before his face is seen");
}
void calm(){
 constexpr double step=1/48.;
 float most=0;double when=0;
 Mesh last=peopleAt(105.5);
 for(double t=105.5+step;t<111.5;t+=step){
   Mesh now=peopleAt(t);
   for(size_t i=0;i<now.vertices.size();i++){
     V p=last.vertices[i];
     if(hypotf(p.x-2.35f,p.z+40.6f)>1.5f)continue;
     float move=len(now.vertices[i]-p);
     if(move>most){most=move;when=t;}
   }
   last=std::move(now);
 }
 printf("The man at the fire moves at most %.3f m in half a frame, at %.2f s\n",most,when);
 require(most<.12f,"The man at the fire jumps");
}
void striding(){
 constexpr float step=.0005f;
 const std::vector<depths::Solid> leg{{v(0,.5f,0),v(0,0,0),.08f,.06f}};
 float most=0;V last=rgb(0);
 for(float x=-.15f;x<.15f;x+=step){
   V p=v(x,.25f,.0001f);
   depths::drape::outside(p,leg,.008f,depths::drape::yielding);
   if(x>-.15f)most=fmaxf(most,len(p-last));
   last=p;
 }
 printf("Cloth that a leg passes through moves %.1f times as fast as the leg\n",most/step);
 require(most<4*step,"Cloth flips from one side of a leg to the other");
}
void weight(){
 size_t count=0;float longest=0;
 for(int frame=2540;frame<=2760;frame+=20){
   Mesh m=peopleAt(frame/24.);
   require(!count||count==m.faces.size(),"People changed topology");
   count=m.faces.size();
   for(V p:m.vertices)require(std::isfinite(p.x+p.y+p.z),"Invalid person");
   for(size_t i=0;i<m.faces.size();i++){
     if(m.faces[i].mat!=DEEP_RAG&&m.faces[i].mat!=DEEP_SUIT)continue;
     const V* p=&m.vertices[3*i];
     longest=fmaxf(longest,fmaxf(len(p[1]-p[0]),fmaxf(len(p[2]-p[1]),len(p[0]-p[2]))));
   }
 }
 printf("%zu triangles of people, longest edge of cloth %.3f m\n",count,longest);
 require(longest<.3f,"A garment is torn out of shape");
 require(count<235000,"The people are too heavy");
}
}
int main()try{
 turn();met();calm();striding();weight();
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
