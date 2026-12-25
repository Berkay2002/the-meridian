#include "../src/world.h"
#include <cstdio>
#include <algorithm>
#include <tuple>

struct Pass {
 const char* name;std::vector<V> points;
 int runs=0,first=-1,last=-1;float minDist=1.e10f,maxWidth=0,maxSpeed=0,maxAccel=0;
 bool on=false,prior=false;
 V position{},velocity{};
 Pass(const char* label,Mesh mesh):name(label),points(std::move(mesh.vertices)){
    auto key=[](V a){return std::tuple<float,float,float>(a.x,a.y,a.z);};
    std::sort(points.begin(),points.end(),[&](V a,V b){return key(a)<key(b);});
    auto end=std::unique(points.begin(),points.end(),[&](V a,V b){return key(a)==key(b);});
    points.erase(end,points.end());
    for(auto f:mesh.faces)if(!(fabsf(len(f.normal)-1)<1.e-4f))throw "invalid normal";
 }
 void sample(int k,Cam c,Cam frame,float roll,float size,V anchor){
    V x=unit(frame.r),z=unit(cross(x,frame.u)),y=cross(z,x);
    y=y*cosf(roll)+z*sinf(roll);z=cross(x,y);
    V from=frame.o-c.o;
    auto transform=[&](V a){return v(dot(x,a),dot(y,a),dot(z,a));};
    V o=transform(-from)/size;
    V u=transform(c.r)*(960/dot(c.r,c.r)),w=transform(c.u)*(540/dot(c.u,c.u)),f=transform(c.f);
    float lo=960,hi=-960;int count=0;
    for(V p:points){
       V d=p-o;
       float depth=dot(d,f);
       if(depth<=0)continue;
       float b=dot(d,w);
       if(fabsf(b)>540*depth)continue;
       float a=dot(d,u);
       if(fabsf(a)>960*depth)continue;
       count++;lo=fminf(lo,a/depth);hi=fmaxf(hi,a/depth);
    }
    if(!count){on=false;prior=false;return;}
    minDist=fminf(minDist,len(from));maxWidth=fmaxf(maxWidth,hi-lo);
    if(!on)runs++;
    if(first<0)first=k;
    last=k;
    V d=anchor-o;
    if(dot(d,f)<.001f)throw "mark behind eye";
    V pos=v(dot(d,u),dot(d,w),0)/dot(d,f);
    if(!std::isfinite(pos.x+pos.y))throw "bad camera";
    if(on){
       V step=(pos-position)*2;
       maxSpeed=fmaxf(maxSpeed,len(step));
       if(prior)maxAccel=fmaxf(maxAccel,2*len(velocity-step));
       prior=true;velocity=step;
    }
    position=pos;on=true;
 }
 void report()const{
    printf("%s %zu vertices, %d appearances %.3f through %.3f s, max width %.0f px, peak %.2f px/frame, change %.2f px/frame^2\n",
       name,points.size(),runs,first/48.,last/48.,maxWidth,maxSpeed,maxAccel);
 }
};
inline bool returnBerth(){
 Pass port("return berth",orbital::anchorage());
 float start=0,fast=0;
 for(int k=132*48;k<144*48;k++){
   float t=k/48.f;
   V before=port.position;
   port.sample(k,view(t),berthFrame(t),.32f,91,rgb(0));
   if(k==140*48)start=port.position.x;
   if(k>140*48)fast=fmaxf(fast,2*len(port.position-before));
 }
 port.report();
 float distance=start-port.position.x;
 printf("Berth closes at %.2f %.2f shift %.2f, peak %.3f pixels per frame\n",port.position.x,port.position.y,distance,fast);
 if(port.runs!=1||port.first<135*48||port.first>=137*48||port.last!=144*48-1)return false;
 return port.maxWidth<72&&port.maxSpeed<61&&port.maxAccel<6.2f&&fast<.66f
    &&distance>24&&distance<41&&fabsf(port.position.y)<24;
}
inline bool shadedWhereBuilt(){
 const Mesh design=orbital::station(),asset=orbital::anchorage();
 float drift=0;
 for(float t:{0.f,5.f,137.f,143.f}){
   Mesh placed;
   Cam berth=berthFrame(t),pose=stationFrame(t);
   orbital::place(placed,asset,berth.o,berth.r,berth.u,berthRoll,berthScale);
   for(size_t i=0;i<placed.vertices.size();i++)
     drift=fmaxf(drift,len(localPoint(placed.vertices[i],pose,pose,0,stationScale)-design.vertices[i]));
 }
 printf("Station finish drifts %.4f units from its mesh\n",drift);
 return drift<.02f;
}
int main(){
 if(!shadedWhereBuilt())return 4;
 if(!returnBerth())return 3;
 Pass liner("packet",orbital::packet()),berth("berth",orbital::anchorage()),cargo("cargo",orbital::lighter());
 for(V p:liner.points)if(!(p.x>=-286&&p.x<=208&&p.y>=-54&&p.y<=62&&fabsf(p.z)<=64))return 2;
 float closest=1.e9f,at=0;
 for(int k=0;k<960;k++){
    float t=k/48.f;Cam c=view(t),a=outbound(linerFrame(),t);
    V q=packet::local(a,c.o-a.o)/linerScale;
    V gap=v(fmaxf(0,fmaxf(q.x-208,-286-q.x)),fmaxf(0,fmaxf(q.y-62,-54-q.y)),fmaxf(0,fabsf(q.z)-64));
    if(len(gap)<closest){closest=len(gap);at=t;}
    liner.sample(k,c,a,0,linerScale,v(-277,-13,-11));
    berth.sample(k,c,berthFrame(t),.32f,91,rgb(0));
    cargo.sample(k,c,cargoFrame(t),-.13f,29,rgb(0));
 }
 liner.report();berth.report();cargo.report();
 printf("minimum clearance to whole box %.2f m at %.3f s, empty interval %.2f s\n",
        closest*linerScale,at,(cargo.first-liner.last)/48.);
 if(liner.runs!=1||berth.runs!=1||cargo.runs!=1||liner.first||closest<20||
    liner.last<9*48||liner.maxWidth<1152||cargo.first-liner.last<48)return 1;
 if(liner.maxSpeed>65||liner.maxAccel>3.5f||cargo.maxSpeed>26||cargo.maxAccel>.85f||
    berth.maxSpeed>15||berth.maxAccel>.6f)return 1;
 return 0;
}
