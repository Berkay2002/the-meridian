#include "../src/world.h"
#include <cstdio>
#include <stdexcept>

namespace {
void require(bool test,const char* why){if(!test)throw std::runtime_error(why);}
struct Bounds{
 V lo=rgb(1.e8f),hi=rgb(-1.e8f);
 void add(V p){
   lo=v(fminf(lo.x,p.x),fminf(lo.y,p.y),fminf(lo.z,p.z));
   hi=v(fmaxf(hi.x,p.x),fmaxf(hi.y,p.y),fmaxf(hi.z,p.z));
 }
};
constexpr float passFrom=61,passUntil=68.4f,headroom=3,shutter=1/48.f;
const V envelopeLow=v(-37.5f,-15.21f,-392.6f),envelopeHigh=v(37.5f,29.9f,407.1f);

Cam poseAt(float t){return carrierPose(view(65).o+Y*39-Z*((t-65)*51),t);}
void soundMesh(const Mesh& m,const char* name){
 require(m.vertices.size()==3*m.faces.size(),"Triangles and vertices disagree");
 Bounds b;
 for(V p:m.vertices){
   require(std::isfinite(p.x+p.y+p.z),"Vertex is not finite");
   b.add(p);
 }
 for(size_t i=0;i<m.faces.size();i++){
   const auto& f=m.faces[i];
   const V* p=&m.vertices[3*i];
   bool globePole=f.mat==CARRIER_SUIT&&len(cross(p[1]-p[0],p[2]-p[0]))<1.e-8f;
   require(globePole||(std::isfinite(f.normal.x)&&fabsf(len(f.normal)-1)<.01f),"Collapsed triangle");
   require(f.smooth<=m.smoothing.size(),"Corner normals out of range");
   require(foundry::surface(f.mat)||f.mat==CARRIER_SUIT,"Material without a finish");
 }
 for(const auto& n:m.smoothing)for(V a:{n.a,n.b,n.c})require(fabsf(len(a)-1)<.01f,"Corner normal is not a unit");
 printf("%-9s %7zu triangles, x %.2f..%.2f  y %.2f..%.2f  z %.2f..%.2f\n",name,m.faces.size(),b.lo.x,b.hi.x,b.lo.y,b.hi.y,b.lo.z,b.hi.z);
 require(b.lo.x>=envelopeLow.x&&b.lo.y>=envelopeLow.y&&b.lo.z>=envelopeLow.z,"Outside the envelope the flight checks use");
 require(b.hi.x<=envelopeHigh.x&&b.hi.y<=envelopeHigh.y&&b.hi.z<=envelopeHigh.z,"Outside the envelope the flight checks use");
}
void noScratches(const Mesh& m){
 constexpr float thin=.25f,run=12;
 for(size_t i=0;i<m.vertices.size();i+=3){
   Bounds b;
   for(int k=0;k<3;k++)b.add(m.vertices[i+k]);
   require(b.hi.z-b.lo.z<run||b.hi.x-b.lo.x+b.hi.y-b.lo.y>thin,"A thin strip along the travel reads as a scratch in the blur");
 }
}
float clearance(const Mesh& m){
 float least=1.e8f,at=0;
 for(int i=0;i<=int((passUntil-passFrom)*48);i++){
   float t=passFrom+i*shutter;
   Cam pose=poseAt(t);
   V eye=view(t).o-pose.o,local=v(dot(eye,pose.r),dot(eye,pose.u),dot(eye,pose.f));
   for(V p:m.vertices){
     V d=p-local;
     float r=dot(d,d);
     if(r<least){least=r;at=t;}
   }
 }
 printf("Camera keeps %.2f m from the nearest part, at %.2f s\n",sqrtf(least),at);
 return sqrtf(least);
}
void steadyTopology(){
 for(int i=int(passFrom*24);i<=int(passUntil*24);i++){
   Mesh a,b;
   foundry::crewAndRotors(a,i/24.f);
   foundry::crewAndRotors(b,i/24.f+shutter);
   require(a.faces.size()==b.faces.size()&&a.smoothing.size()==b.smoothing.size(),"Moving parts change over the shutter");
   for(size_t k=0;k<a.faces.size();k++)require(a.faces[k].mat==b.faces[k].mat&&a.faces[k].seed==b.faces[k].seed,"Moving parts trade places over the shutter");
 }
 for(float edge:{foundry::fittingsFrom,foundry::fittingsUntil}){
   int frame=int(floorf(edge*24));
   for(int k:{frame,frame+1}){
     Mesh a,b;
     freighter(a,poseAt(k/24.f),k/24.f);
     freighter(b,poseAt(k/24.f+shutter),k/24.f+shutter);
     require(a.faces.size()==b.faces.size(),"The fittings appear inside an exposure");
   }
 }
}
void crewOnDeck(){
 for(float t=passFrom;t<=passUntil;t+=.05f){
   Mesh m;
   foundry::walker(m,t);
   Bounds b;
   for(V p:m.vertices)b.add(p);
   require(fabsf(b.lo.y-foundry::gantryFloor)<.03f,"The walker leaves the gantry floor");
   require(b.lo.x>-13&&b.hi.x<13&&fabsf(.5f*(b.lo.z+b.hi.z)-foundry::gantryZ)<.63f,"The walker leaves the gantry");
 }
}
void rotorsClear(){
 for(int side:{-1,1})for(const auto& w:foundry::wellLayout(side)){
   Mesh m;
   foundry::Wells works{{m,{1}},side};
   works.rotor(w,65);
   for(V p:m.vertices){
     V q=p-w.point;
     require(hypotf(q.x,q.z)<.865f*w.radius&&q.y>1.4f&&q.y<3.7f,"A rotor touches its housing");
   }
 }
}
}
int main()try{
 Mesh hull=foundry::hull(),fittings=foundry::fittings(),active;
 foundry::crewAndRotors(active,65);
 soundMesh(hull,"hull");
 soundMesh(fittings,"fittings");
 soundMesh(active,"active");
 size_t total=hull.faces.size()+fittings.faces.size()+active.faces.size();
 printf("%zu triangles while the fittings are drawn, %zu otherwise\n",total,hull.faces.size());
 require(total<900000&&hull.faces.size()<115000,"Over the triangle budget");
 noScratches(fittings);
 steadyTopology();
 crewOnDeck();
 rotorsClear();
 Mesh whole;
 for(const Mesh* part:{&hull,&fittings,&active})whole.vertices.insert(whole.vertices.end(),part->vertices.begin(),part->vertices.end());
 require(clearance(whole)>=headroom,"The camera comes too near the carrier");
 puts("PASS  freight carrier");
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
