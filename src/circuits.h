#pragma once
#include "world.h"
#include "power.h"
#include <array>
#include <vector>

namespace circuits{
struct Node{ V point,up; float scale,branch; };
inline std::vector<Node> meters(){
 std::vector<Node> nodes;
 auto add=[&](V p,float scale,float branch){
    nodes.push_back({p,unit(p+v(0,R,0)),scale,branch});
 };
 for(int i=-18;i<=18;i++)for(int j=-11;j<=25;j++){
    U key=power::address(i,j);
    V p=survey::curved(v(7300*(i+rnd(key+9)-.5f),0,7300*(j+rnd(key+10)-.5f)),0);
    add(p,7300,.19f+.62f*rnd(key+11));
 }
 for(int i=-31;i<=12;++i)for(int j=-16;j<=37;++j){
    V tap=power::station(i,j)*power::spacing;
    V ground=survey::flatten(tap.x,tap.z);
    if(len(ground)>R*.95f||len(ground)<127000)continue;
    add(survey::curved(ground,0),power::spacing,.50f);
 }
 return nodes;
}
struct Reading{float depot=0,homes=0;};
using Meters=std::array<Reading,5>;
inline Meters sample(const std::vector<Node>& nodes,double t){
 Meters bands{};
 Cam c=view(t);
 V light=sun(t);
 for(auto& node:nodes){
   V d=node.point-c.o;
   float z=dot(d,c.f),cosine=-dot(node.up,d)/len(d);
   if(z<=0||cosine<=0)continue;
   float x=dot(d,c.r)/(dot(c.r,c.r)*z),y=dot(d,c.u)/(dot(c.u,c.u)*z);
   if(fabsf(x)>1||fabsf(y)>1)continue;
   float surface=dot(light,node.up);
   if(fabsf(surface)>.062f)continue;
   auto f=power::network(survey::chart(node.point),surface,node.branch);
   float vis=ease(1,.79f,fabsf(x))*ease(1,.83f,fabsf(y))*ease(.015f,.33f,cosine);
   float fraction=fminf(.19f,node.scale/z);
   float response=vis*fraction*fraction*(.48f+.52f*f.industry);
   for(int i=0;i<5;i++){
     float w=ease(1,0,fabsf(x*2+2-i))*response;
     bands[i].depot+=w*4*f.depot*(1-f.depot);
     bands[i].homes+=w*4*f.homes*(1-f.homes);
   }
 }
 return bands;
}
}
