#include "../src/depths_layout.h"
#include "../src/cavern_opening.h"
#include <cstdio>
#include <stdexcept>
#include <vector>

namespace {
using namespace cavern;
constexpr int cells=640;
constexpr float accepted=.765f,drift=.025f,rayEnd=lid-3,reach=.97f*skyR;
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}

float sunShare(const Mesh& m){
 V c=skylight();
 std::vector<bool> shaded(size_t(cells)*cells);
 auto across=[&](float x){return (x/reach+1)*.5f*cells-.5f;};
 for(size_t i=0;i<m.faces.size();i++){
   if(m.faces[i].mat==CAVERN_LAMP)continue;
   float x[3],z[3];bool above=true;
   for(int k=0;k<3;k++){V p=m.vertices[3*i+k];x[k]=across(p.x+depths::sunLean*(rayEnd-p.y)-c.x);z[k]=across(p.z-c.z);above&=p.y>rayEnd;}
   float turn=(x[1]-x[0])*(z[2]-z[0])-(x[2]-x[0])*(z[1]-z[0]);
   if(above||fabsf(turn)<1e-6f)continue;
   auto first=[](float a,float b,float e){return std::max(0,int(ceilf(fminf(a,fminf(b,e)))));};
   auto last=[](float a,float b,float e){return std::min(cells-1,int(floorf(fmaxf(a,fmaxf(b,e)))));};
   for(int j=first(z[0],z[1],z[2]);j<=last(z[0],z[1],z[2]);j++)for(int k=first(x[0],x[1],x[2]);k<=last(x[0],x[1],x[2]);k++){
     bool inside=true;
     for(int e=0;e<3;e++){int f=(e+1)%3;inside&=((x[f]-x[e])*(j-z[e])-(k-x[e])*(z[f]-z[e]))*turn>=0;}
     if(inside)shaded[size_t(j)*cells+k]=true;
   }
 }
 size_t open=0,all=0;
 const V sun=unit(v(depths::sunLean,1,0));
 for(int j=0;j<cells;j++)for(int k=0;k<cells;k++){
   float x=2*(k+.5f)/cells-1,z=2*(j+.5f)/cells-1;
   if(x*x+z*z>1)continue;
   all++;
   open+=!shaded[size_t(j)*cells+k]&&depths::throughWell(v(c.x+x*reach,rayEnd-.1f,c.z+z*reach),sun)>=1;
 }
 return float(open)/all;
}
void drawnAlike(){
 require(cavern::wellDeep==depths::wellDeep,"The light and the picture of the well have two depths");
 constexpr float bay=2*PI*skyR/buttresses;
 for(int i=0;i<buttresses;i++)
   require(fabsf(posts[i].turn*buttresses-i-.5f)*bay+posts[i].half<.5f*bay,"The shader cuts a buttress off at the edge of its bay");
}
}
int main()try{
 Mesh m;
 Skylight{m}.build();
 drawnAlike();
 float share=sunShare(m);
 printf("%zu triangles, %.1f%% of the sun comes through the opening, %.1f%% was accepted\n",m.faces.size(),100*share,100*accepted);
 require(fabsf(share-accepted)<drift,"The opening lets through another amount of sun than the accepted picture");
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
