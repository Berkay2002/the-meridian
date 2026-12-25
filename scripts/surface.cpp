#include "../src/world.h"
#include "../src/renderer.h"
#include <map>
#include <cstdio>

int main(int argc,char** argv)try{
 if(argc<4||(argc-1)%3)throw runtime_error("Pass groups of frame x y at 1920x1080");
 Renderer renderer(16,16,"build/surface.ptx");
 int belt=-1;
 for(int i=1;i<argc;i+=3){
   int frame=stoi(argv[i]);
   float x=stof(argv[i+1]),y=stof(argv[i+2]);
   if(x<0||y<0||x>=1920||y>=1080||frame<0||frame>=shot::frames)throw runtime_error("Outside picture");
   if(belt!=int(metropolis::arriving(frame))){
     belt=metropolis::arriving(frame);
     Mesh city;district(city,renderer.p,belt);
     renderer.geometry(renderer.fixed,city,0);
   }
   const auto opens=shot::moment(frame),closes=shot::moment(frame,1./48);
   auto at=[&](shot::Moment when){
     Cam c=filmView(when);
     c.f=c.f+c.r*(2*(x+.5f)/1920-1)+c.u*(1-2*(y+.5f)/1080);
     return c;
   };
   Mesh a,b;animate(a,opens);animate(b,closes);
   auto& p=renderer.p;
   p.frame=shot::storyFrame(frame);p.time=float(opens.story);p.film=float(opens.film);p.a=at(opens);p.b=at(closes);p.samples=1;
   renderer.launch(a,b);
   float4 hits[256],info[256];
   check(cudaMemcpy(hits,p.color,sizeof(hits),cudaMemcpyDeviceToHost));
   check(cudaMemcpy(info,p.normals,sizeof(info),cudaMemcpyDeviceToHost));
   map<int,vector<int>> byMaterial;
   for(int j=0;j<256;j++)byMaterial[int(hits[j].w)].push_back(j);
   for(auto& row:byMaterial){
     int k=row.second[row.second.size()/2];
     auto point=hits[k],q=info[k];
     printf("hit %d %.1f %.1f %d %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.4f\n",
       frame,x,y,row.first,row.second.size()*100./256,point.x,point.y,point.z,q.x,q.y,q.z,q.w);
   }
 }
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
