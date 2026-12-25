#include "shared.h"
#include "../camera/film.h"
#include <OpenEXR/ImfRgbaFile.h>
#include <OpenEXR/ImfThreading.h>
#include <cstdio>
#include <vector>
#include <stdexcept>
#include <io.h>
#include <fcntl.h>
using namespace OPENEXR_IMF_NAMESPACE;
extern "C" int finish(float4*,float4**,unsigned short*,int,int,int);
void check(cudaError_t e){if(e)throw std::runtime_error(cudaGetErrorString(e));}
int main(int argc,char** argv)try{
 if(argc<5)return 2;
 _setmode(_fileno(stdout),_O_BINARY);
 setGlobalThreadCount(7);
 int w=atoi(argv[2]),h=w*9/16,n=w*h;
 std::vector<Rgba> buf(n);std::vector<float4> data(n);std::vector<unsigned short> pixels(3*n);
 float4* in=nullptr,*levels[7]{};unsigned short* out=nullptr;
 check(cudaMalloc(&in,16*n));check(cudaMalloc(&out,6*n));
 for(int i=1;i<=6;i++)check(cudaMalloc(&levels[i],(w>>i)*(h>>i)*16));
 for(int k=atoi(argv[3]);k<=atoi(argv[4]);k+=argc>5?atoi(argv[5]):1){
    char path[512];snprintf(path,sizeof(path),"%s/%05d.exr",argv[1],k);
    RgbaInputFile f(path);auto d=f.dataWindow();
    if(d.min.x||d.min.y||d.max.x!=w-1||d.max.y!=h-1||!f.isComplete())throw std::runtime_error(path);
    f.setFrameBuffer(buf.data(),1,w);f.readPixels(0,h-1);
    for(int i=0;i<n;i++)data[i]=make_float4(buf[i].r,buf[i].g,buf[i].b,1);
    check(cudaMemcpy(in,data.data(),n*16,cudaMemcpyHostToDevice));
    check(cudaError_t(finish(in,levels,out,w,h,shot::storyFrame(k))));
    check(cudaMemcpy(pixels.data(),out,n*6,cudaMemcpyDeviceToHost));
    if(fwrite(pixels.data(),6,n,stdout)!=size_t(n)||fflush(stdout))throw std::runtime_error("Could not write the graded frame");
 }
 setGlobalThreadCount(0);
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
