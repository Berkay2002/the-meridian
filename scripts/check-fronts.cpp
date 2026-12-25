#include "../src/view.h"
#include "../src/depths.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <stdexcept>

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}

void lodgings(const depths::Quarter& street){
 std::map<int,float> widest;
 std::map<int,int> dark,alight;
 for(const depths::Window& w:street.windows){
   float area=w.o.width*w.o.height;
   if(w.lit)alight[w.at.house]++;
   else{widest[w.at.house]=fmaxf(widest[w.at.house],area);dark[w.at.house]++;}
 }
 for(const depths::Tenant& t:depths::Quarter::lodgers){
   int found=0;
   for(const depths::Window& w:street.windows)found+=w.lit&&w.at.house==t.at.house&&w.at.storey==t.at.storey&&w.at.bay==t.at.bay;
   require(found==1,"A lodger has no window");
 }
 for(const depths::Window& w:street.windows)if(w.lit&&w.at.house>=0&&w.at.house<depths::Quarter::houses){
   require(w.o.width*w.o.height<=1.02f*widest[w.at.house],"A lit window is larger than the dead ones of its house");
   require(alight[w.at.house]*10<=dark[w.at.house],"A house has too many lit windows");
 }
}

bool crosses(const Mesh& set,V a,V b){
 V way=b-a;
 for(size_t i=0;i<set.faces.size();i++){
   V p=set.vertices[3*i],e=set.vertices[3*i+1]-p,g=set.vertices[3*i+2]-p,h=cross(way,g);
   float det=dot(e,h);
   if(fabsf(det)<1e-9f)continue;
   V s=a-p;
   float u=dot(s,h)/det;
   if(u<0||u>1)continue;
   V q=cross(s,e);
   float w=dot(way,q)/det;
   if(w<0||u+w>1)continue;
   float t=dot(g,q)/det;
   if(t>0&&t<1)return true;
 }
 return false;
}
float open(const Mesh& set,V centre,float width,float height,float before,float behind){
 constexpr int across=9,up=7;
 int clear=0;
 for(int i=0;i<across;i++)for(int j=0;j<up;j++){
   V p=centre+v(0,((j+.5f)/up-.5f)*height,((i+.5f)/across-.5f)*width);
   clear+=!crosses(set,p+X*before,p-X*behind);
 }
 return float(clear)/(across*up);
}
}
int main()try{
 Mesh set;
 depths::Quarter street{set};
 street.build();
 lodgings(street);
 V door=depths::doorway(),gap=depths::slit();
 require(open(set,door+Y*1.2f,.95f,2,1.6f,.6f)>.97f,"The house front closes the doorway");
 require(open(set,gap,.8f,.62f,1,.3f)>.72f,"The shed closes the slit");
 int standing=0,lying=0;
 for(const Face& face:set.faces)if(face.mat==DEEP_TIMBER){
   require(face.seed>=0&&face.seed<2,"A board has a seed the wood grain cannot read");
   (face.seed>=1?standing:lying)++;
 }
 require(4*standing>lying,"The boards of the street have lost their upright grain");
 for(size_t i=0;i<set.vertices.size();i++)require(std::isfinite(set.vertices[i].x+set.vertices[i].y+set.vertices[i].z),"A house has a broken corner");
 printf("%zu windows, %zu lit by lodgers, %zu triangles in the street\n",street.windows.size(),std::size(depths::Quarter::lodgers),set.faces.size());
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
