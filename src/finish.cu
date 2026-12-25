#include "shared.h"
__device__ V get(const float4* data,int w,int h,int x,int y){
 auto a=data[min(h-1,max(0,y))*w+min(w-1,max(0,x))];return v(a.x,a.y,a.z);
}
__device__ V bilinear(const float4* data,int w,int h,float x,float y){
 int i=int(floorf(x)),j=int(floorf(y));
 return mix(mix(get(data,w,h,i,j),get(data,w,h,i+1,j),x-i),
            mix(get(data,w,h,i,j+1),get(data,w,h,i+1,j+1),x-i),y-j);
}
__global__ void reduce(const float4* src,int w,int h,float4* dst,int a,int b,bool first){
 int x=blockIdx.x*16+threadIdx.x,y=blockIdx.y*16+threadIdx.y;
 if(x>=a||y>=b)return;
 V c=rgb(0);
 for(int i=-1;i<=2;i++)for(int j=-1;j<=2;j++){
    V s=get(src,w,h,x*2+i,y*2+j);
    if(first)s=s*ease(.24f,1.3f,dot(s,v(.26f,.63f,.11f)));
    c=c+s*((i==0||i==1?3:1)*(j==0||j==1?3:1)/64.f);
 }
 dst[y*a+x]=make_float4(c.x,c.y,c.z,1);
}
__global__ void diffuse(const float4* src,int w,int h,float4* dst,int a,int b){
 int x=blockIdx.x*16+threadIdx.x,y=blockIdx.y*16+threadIdx.y;
 if(x>=a||y>=b)return;
 V u=bilinear(src,w,h,.5f*x-.25f,.5f*y-.25f);
 V s=get(dst,a,b,x,y)+u*.856f;
 dst[y*a+x]=make_float4(s.x,s.y,s.z,1);
}
__device__ float curve(float x){
 x=fmaxf(0,x-.0012f);
 return sat((x*(2.51f*x+.034f))/(x*(2.43f*x+.59f)+.14f));
}
__global__ void grade(const float4* src,int w,int h,const float4* halo,unsigned short* rgb48,int frame){
 int x=blockIdx.x*16+threadIdx.x,y=blockIdx.y*16+threadIdx.y;
 if(x>=w||y>=h)return;
 int i=w*y+x;
 float u=(x+.5f)/w-.5f,t=(y+.5f)/h-.5f;
 V c=get(src,w,h,x,y);
 V bloom=bilinear(halo,w/2,h/2,.5f*x-.25f,.5f*y-.25f);
 c=(c+bloom*.084f)*(.86f-.47f*(u*u+t*t));
 float lum=dot(c,v(.23f,.69f,.08f));
 c=mix(c,rgb(lum),.105f*ease(.22f,2,lum));
 c=c*v(1.025f,.982f,1.004f);
 float grain=(rnd(i+frame*1837291u)-.5f)*.0065f;
 for(int k=0;k<3;k++){
   float z=curve(k==0?c.x:k==1?c.y:c.z);
   rgb48[i*3+k]=(unsigned short)(65535*sat(powf(z,1.f/2.2f)+grain)+.5f);
 }
}
extern "C" int finish(float4* input,float4** pyramid,unsigned short* output,int w,int h,int frame){
 dim3 threads(16,16);
 for(int i=1;i<=6;i++){
   int a=w>>i,b=h>>i;
   reduce<<<dim3((a+15)/16,(b+15)/16),threads>>>(i==1?input:pyramid[i-1],w>>(i-1),h>>(i-1),pyramid[i],a,b,i==1);
 }
 for(int i=5;i>=1;i--){
   int a=w>>i,b=h>>i;
   diffuse<<<dim3((a+15)/16,(b+15)/16),threads>>>(pyramid[i+1],a/2,b/2,pyramid[i],a,b);
 }
 grade<<<dim3((w+15)/16,(h+15)/16),threads>>>(input,w,h,pyramid[1],output,frame);
 return int(cudaGetLastError());
}
