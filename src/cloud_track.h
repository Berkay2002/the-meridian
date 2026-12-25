#pragma once
#include "cloud.h"
#include <vector>
#include <ostream>
#include <iomanip>

namespace weatherfield {
struct SkyGrid {
 std::vector<unsigned char> volume,banks,eddying;
 SkyGrid():volume(count),banks(bankCount),eddying(lattice*lattice*lattice){
   load(volume.data(),false);
   lowpass(volume.data(),banks.data());
   eddies(eddying.data());
 }
 template<class Read> static float sample(V p,Read read){
    p=p-rgb(.5f);
    int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));
    auto fraction=[](float f){return floorf(256*(f-floorf(f))+.5f)/256;};
    auto alongX=[&](int j,int k){return mix(read(x,j,k),read(x+1,j,k),fraction(p.x));};
    auto xy=[&](int k){return mix(alongX(y,k),alongX(y+1,k),fraction(p.y));};
    return mix(xy(z),xy(z+1),fraction(p.z));
 }
 static U wrap(int i,int j,int k){
   return U(i)%lattice+lattice*(U(j)%lattice+lattice*(U(k)%lattice));
 }
 static float noise(V q){
   return sample(q,[](int i,int j,int k){return (hash32(wrap(i,j,k))&255)/255.f;});
 }
 static float noise(float x,float y,float z){return noise(v(x,y,z));}
 float front(V q)const{
   V normalized=v((q.x-x0)/pitch,(q.y-bottom)/dy,(q.z-z0)/pitch);
   return sample(normalized,[&](int i,int j,int k){
      if(U(i)>=nx||U(j)>=ny||U(k)>=nz)return 0.f;
      return volume[(i*ny+j)*nz+k]/255.f;
   });
 }
 float bank(V q)const{
   V normalized=v((q.x-x0)/(pitch*bankStride),(q.y-bottom)/dy,(q.z-z0)/(pitch*bankStride));
   return sample(normalized,[&](int i,int j,int k){
      if(U(i)>=bankX||U(j)>=ny||U(k)>=bankZ)return 0.f;
      return banks[(i*ny+j)*bankZ+k]/255.f;
   });
 }
 float lobe(V q)const{
   return sample(q*float(lattice/lobes),[&](int i,int j,int k){
      return eddying[wrap(i,j,k)]/255.f;
   })-lobeMean;
 }
 float water(V p,float t)const{
   return density(advect(p,t),1.f,t,*this);
 }
};
template<class Lens>
void track(std::ostream& out,Lens eye){
 SkyGrid grid;
 out<<std::fixed<<std::setprecision(7);
 for(int tick=28*120;tick<=118*120;tick++){
   double time=tick/120.;
   float t=float(time);
   Cam c=eye(time);
   V velocity=(eye(time+.002).o-eye(time-.002).o)*250.f;
   V right=unit(c.r),up=unit(c.u),dir=unit(velocity);
   V q=advect(c.o,t);
   out<<time<<","<<q.y<<","<<len(velocity);
   for(float span:{-1.f,0.f,1.f}){
      V pos=c.o+right*(12*span);
      float body=grid.water(pos,t);
      float leading=grid.water(pos+dir*27,t);
      float roof=grid.water(pos+up*16,t);
      out<<","<<body<<","<<leading<<","<<roof;
   }
   out<<"\n";
 }
}
}
