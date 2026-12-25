#pragma once
#include "survey.h"

namespace power {
constexpr float spacing=127000.f;
FN U address(int i,int j){return hash32(U(i)*2246822519u+U(j)*3266489917u+72347u);}
FN V station(int i,int j){
 U key=address(i,j);
 return v(i+.17f+.66f*rnd(key),0,j+.17f+.66f*rnd(key+1));
}
struct Lighting {
 float depot,homes;
};
FN Lighting switchboard(U key,float radius,float incidence,float branch){
 float phase=.036f*(rnd(key+4)-.52f)-.010f*radius+.007f*(branch-.5f);
 float level=phase-incidence;
 return {ease(-.024f,.008f,level),ease(-.009f,.0095f,level)};
}
FN V upward(V ground,float incidence){
 if(incidence>.045f)return rgb(0);
 V q=survey::chart(ground)/spacing;
 int u=int(floorf(q.x)),w=int(floorf(q.z));
 V energy=rgb(0);
 float total=0;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   V offset=station(u+i,w+j)-q;
   float r2=offset.x*offset.x+offset.z*offset.z;
   if(r2>=1.26f)continue;
   U key=address(u+i,w+j);
   Lighting active=switchboard(key,sqrtf(r2),incidence,.5f);
   float weight=1-r2/1.26f;
   weight=weight*weight*weight;
   float industrial=rnd(key+3);
   float ivory=ease(.38f,.76f,rnd(key+2));
   V lamps=mix(v(.0246f,.0118f,.0047f),v(.0119f,.0156f,.0189f),ivory);
   V depot=v(.0074f,.0041f,.00167f)*(industrial*active.depot);
   V homes=lamps*(active.homes*(.44f+.52f*industrial));
   energy=energy+(depot+homes)*weight;
   total+=weight;
 }
 return energy/fmaxf(.086f,total);
}
struct Supply{
 float x,z,edge,range,seed,industry,depot,homes;
};
FN Supply network(V chart,float incidence,float branch){
 float a=chart.x/spacing,b=chart.z/spacing;
 float r=30,s=30,x=0,z=0;
 U key=0;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
    int u=int(floorf(a))+i,w=int(floorf(b))+j;
    V tap=station(u,w);
    float h=a-tap.x,k=b-tap.z,dist=h*h+k*k;
    if(dist<r){s=r;r=dist;x=h;z=k;key=address(u,w);}
    else s=fminf(s,dist);
 }
 float radius=sqrtf(r);
 float seed=rnd(key+2),works=rnd(key+3);
 Lighting demand=switchboard(key,radius,incidence,branch);
 return {x,z,sqrtf(s)-radius,radius,seed,works,demand.depot,demand.homes};
}
}
