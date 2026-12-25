#include "air.h"
#include <nanovdb/tools/GridBuilder.h>
#include <nanovdb/tools/CreateNanoGrid.h>
#include <nanovdb/tools/GridChecksum.h>
#include <nanovdb/io/IO.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>

#define STRINGIFY1(x) #x
#define STRINGIFY(x) STRINGIFY1(x)
namespace weatherfield {
namespace {
namespace fs=std::filesystem;
using namespace nanovdb;
constexpr char name[]="Meridian-" STRINGIFY(WEATHER_REVISION);
float lerp(float a,float b,float t){return a+(b-a)*t;}
float clamp01(float x){return std::max(0.f,std::min(x,1.f));}
float smooth(float v){return v*v*(3-2*v);}
float hash(int i,int j,int k){
 uint32_t v=uint32_t(i)*1597334677u+uint32_t(j)*3812015801u+uint32_t(k)*2798796415u;
 v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;v^=v>>16;
 return (v>>8)*(1.f/16777216);
}
float field(float x,float y,float z){
 int i=int(floorf(x)),j=int(floorf(y)),k=int(floorf(z));
 float u=smooth(x-i),v=smooth(y-j),w=smooth(z-k);
 auto slice=[&](int a){
   return lerp(lerp(hash(i,j,a),hash(i+1,j,a),u),lerp(hash(i,j+1,a),hash(i+1,j+1,a),u),v);
 };
 return lerp(slice(k),slice(k+1),w);
}

struct Draught {Column column;float shear,wind;};
struct Origin {Settled weather;float shear,wind;};
Origin origin(float x,float z){
 float a=x,b=z,heat=0;
 for(int i=0;i<12;i++){
   float wind=-12+9.4f*sinf(.000136f*b+.000044f*a)+5.7f*sinf(.000341f*b-.00017f*a);
   float drift=2.3f+7.7f*cosf(.00011f*a-.000077f*b)-4.5f*sinf(.000236f*a+.000078f*b);
   a-=60*wind;b-=60*drift;
   heat+=field(a*.00023f,b*.00018f,9.24f)/12.f;
 }
 float front=b+.46f*a+6800*sinf(.000159f*a)+3980*cosf(.00029f*b-.000171f*a);
 float bank=field(a*.000025f+8.83f,front*.000064f-18.7f,53.42f);
 float ribbons=field(a*.000071f,front*.000203f,31.12f);
 float humidity=.52f+.59f*(bank-.5f)+.38f*(ribbons-.5f)+.35f*(heat-.5f);
 float lift=field(x*.000364f,34.38f,z*.000384f);
 humidity+=.185f*(lift-.5f);
 float inversion=field(a*.000104f,b*.000133f,68.42f);
 float floor=3840+280*(heat-.5f)+170*(lift-.5f)+120*(ribbons-.5f);
 float ceiling=4430+1270*(humidity-.39f)+560*(inversion-.5f)+390*(lift-.5f);
 float near=expf(-.000000006f*(x*x+z*z));
 ceiling=lerp(ceiling,std::min(4980.f,ceiling),near);
 float terrace=field(x*.000047f,71.2f,z*.000047f)-.5f;
 float home=ramp(66000,40000,hypotf(x-16000,z+27000)+21000*terrace);
 return {{humidity,floor,ceiling,home},430*cosf(b*.00024f)-255,390*sinf(a*.00019f)+149};
}
Draught evolve(float x,float z){
 Origin o=origin(x,z);
 return {landed(airMass(x,-(x*x+z*z)*(.5f/6000000),z,0,Lattice{}),o.weather,0),o.shear,o.wind};
}

GridHandle<> simulate(){
 std::vector<Draught> columns(nx*nz);
 for(int i=0;i<nx;i++)for(int k=0;k<nz;k++){
   float x=x0+(i+.5f)*pitch,z=z0+(k+.5f)*pitch;
   columns[i*nz+k]=evolve(x,z);
 }
 tools::build::Grid<float> grid(0.f,name,GridClass::FogVolume);
 auto density=[&](const Coord& c)->float{
   int i=c[0],j=c[1],k=c[2];
   const auto& [col,shear,wind]=columns[i*nz+k];
   float y=bottom+(j+.5f)*dy;
   if(y<col.base-265||y>col.limit+1800||col.moisture<.245f)return 0;
   float t=(y-col.base)*.001f-.32f;
   float x=x0+(i+.5f)*pitch-t*shear,z=z0+(k+.5f)*pitch-t*wind;
   float cell=field(x*.00121f,y*.00203f,z*.00152f);
   float lobes=field(x*.00056f-.32f,y*.00115f,z*.00076f+9.23f);
   float swell=field(x*.00029f+4.7f,y*.0006f,z*.00033f+61.2f)-.5f;
   float rough=ramp(-.27f,.31f,swell+.5f*(lobes-.5f));
   float vigour=ramp(.27f,.74f,field(x*.000083f+2.1f,17.4f,z*.000097f));
   float outer=ramp(9000,26000,hypotf(x,z));
   float dome=field(x*.000141f+5.2f,y*.0004f+33.1f,z*.000162f)-.5f;
   float rise=lerp(488,110+560*vigour,outer)*(lobes-.5f)+(90+390*rough)*lerp(1,.25f+vigour,outer)*(cell-.5f);
   float ruffled=1-.83f*col.calm;
   float cap=settle(col.limit+ruffled*(rise+(230+1050*vigour)*swell)+(1150-700*col.calm)*outer*dome);
   float base=col.base+183*(cell-.5f)-95*(lobes-.5f);
   float edge=std::min((y-base)/342,(cap-y)/524);
   float moisture=col.moisture+ruffled*(.34f*(cell-.5f)+.27f*(lobes-.5f));
   float water=clamp01(condensed(moisture,col.calm))*smooth(clamp01(edge+.086f));
   return water>.007f?water:0.f;
 };
 grid(density,CoordBBox(Coord(0),Coord(nx-1,ny-1,nz-1)));
 auto result=tools::createNanoGrid(grid);
 tools::updateChecksum(result.grid<float>(),CheckMode::Full);
 return result;
}

uint32_t fileChecksum(const fs::path& path){
 std::vector<char> bytes(1u<<20);
 uint32_t lut[256],checksum=0;
 nanovdb::util::initCrc32Lut(lut);
 std::ifstream input(path,std::ios::binary);
 if(!input)throw std::runtime_error("Cannot read weather field");
 while(input){
   input.read(bytes.data(),bytes.size());
   checksum=nanovdb::util::crc32(bytes.data(),size_t(input.gcount()),lut,checksum);
 }
 if(!input.eof())throw std::runtime_error("Incomplete weather field");
 return checksum;
}
bool intact(const fs::path& file,const fs::path& stamp){
 std::ifstream in(stamp);
 uint64_t bytes=0;
 uint32_t crc=0;
 return (in>>bytes>>crc)&&bytes>sizeof(GridData)&&bytes<512*1024*1024
       &&fs::is_regular_file(file)&&fs::file_size(file)==bytes&&fileChecksum(file)==crc;
}
bool acceptable(const GridHandle<>& data){
 auto* grid=data.grid<float>();
 if(!grid||grid->gridName()!=std::string(name)||!grid->isFogVolume())return false;
 auto v=grid->activeVoxelCount();
 return v>count*.008&&v<count*.66&&tools::validateChecksum(grid,CheckMode::Full);
}
}

float Lattice::noise(float x,float y,float z)const{
 x-=.5f;y-=.5f;z-=.5f;
 int i=int(floorf(x)),j=int(floorf(y)),k=int(floorf(z));
 auto cell=[&](int a,int b,int c){
   auto wrap=[](int n){return uint32_t(n)%lattice;};
   uint32_t v=wrap(i+a)+lattice*(wrap(j+b)+lattice*wrap(k+c));
   v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;v^=v>>16;
   return (v&255)/255.f;
 };
 auto slice=[&](int c){
   return lerp(lerp(cell(0,0,c),cell(1,0,c),x-i),lerp(cell(0,1,c),cell(1,1,c),x-i),y-j);
 };
 return lerp(slice(0),slice(1),z-k);
}

void landingWeather(Settled* destination){
 for(int i=0;i<settledX;i++)for(int k=0;k<settledZ;k++)
   *destination++=origin(x0+(i+.5f)*settledStride*pitch,z0+(k+.5f)*settledStride*pitch).weather;
}
void lowpass(const unsigned char* input,unsigned char* output){
 constexpr unsigned weights[]={1,11,55,165,330,462,462,330,165,55,11,1};
 constexpr int radius=4;
 constexpr unsigned normalization=1u<<22;
 std::vector<unsigned> plane(nx*bankZ);
 for(int j=0;j<ny;j++){
   for(int i=0;i<nx;i++)for(int k=0;k<bankZ;k++){
     int z=k*bankStride-radius;
     const auto* row=input+(i*ny+j)*nz;
     unsigned sum=0;
     for(int l=0;l<12;l++)if(unsigned(z+l)<nz)sum+=row[z+l]*weights[l];
     plane[i*bankZ+k]=sum;
   }
   for(int i=0;i<bankX;i++)for(int k=0;k<bankZ;k++){
     int x=i*bankStride-radius;
     unsigned sum=0;
     for(int l=0;l<12;l++)if(unsigned(x+l)<nx)sum+=plane[(x+l)*bankZ+k]*weights[l];
     output[(i*ny+j)*bankZ+k]=static_cast<unsigned char>((sum+normalization/2)/normalization);
   }
 }
}
void eddies(unsigned char* destination){
 constexpr int L=lobes;
 static_assert(lattice%L==0);
 static_assert((L&(L-1))==0);
 struct Site{float x,y,z,radius;};
 std::vector<Site> sites(L*L*L);
 auto get=[&](int i,int j,int k)->Site&{
   return sites[((k&(L-1))*L+(j&(L-1)))*L+(i&(L-1))];
 };
 for(int k=0;k<L;k++)for(int j=0;j<L;j++)for(int i=0;i<L;i++){
   float h=hash(i+63,j,k);
   float w=.45f+.55f*h*h;
   get(i,j,k)={.045f+.91f*hash(i+17,j,k),
               .045f+.91f*hash(i,j+45,k),
               .045f+.91f*hash(i,j,k+78),w};
 }
 constexpr int n=lattice/L;
 for(int k=0;k<lattice;k++)for(int j=0;j<lattice;j++)for(int i=0;i<lattice;i++){
   float x=(i%n+.5f)/n,y=(j%n+.5f)/n,z=(k%n+.5f)/n;
   float swell=0;
   for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++){
     auto p=get(i/n+c,j/n+b,k/n+a);
     float u=p.x+c-x,v=p.y+b-y,w=p.z+a-z;
     swell=std::max(swell,p.radius-sqrtf(u*u+v*v+w*w));
   }
   *destination++=static_cast<unsigned char>(.5f+255*clamp01(1.42f*swell));
 }
}

void load(unsigned char* destination,bool announce){
 fs::path file=fs::path("build")/(std::string(name)+".nvdb");
 auto stamp=file;stamp+=".crc";
 GridHandle<> handle;
 if(intact(file,stamp)){
   try{handle=io::readGrid(file.string());}
   catch(const std::exception&){std::cerr<<"Incomplete weather field, regenerating.\n";}
 }
 if(!handle||!acceptable(handle)){
   handle=simulate();
   if(!acceptable(handle))throw std::runtime_error("Invalid regional weather field");
   auto pending=file;pending+=".part";
   io::writeGrid(pending.string(),handle);
   auto proof=stamp;proof+=".part";
   {
     std::ofstream out(proof);
     out.exceptions(std::ios::failbit|std::ios::badbit);
     out<<fs::file_size(pending)<<" "<<fileChecksum(pending)<<"\n";
     out.close();
   }
   fs::rename(pending,file);
   fs::rename(proof,stamp);
 }
 const auto* grid=handle.grid<float>();
 if(announce)std::cout<<"NanoVDB "<<name<<" active "<<grid->activeVoxelCount()
          <<" of "<<count<<" grid bytes "<<handle.size()<<std::endl;
 auto access=grid->getAccessor();
 for(int i=0;i<nx;i++)for(int j=0;j<ny;j++)for(int k=0;k<nz;k++)
   *destination++=static_cast<unsigned char>(.5f+255*access.getValue(Coord(i,j,k)));
}
}
