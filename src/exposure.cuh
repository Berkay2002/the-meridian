#pragma once
#include "shared.h"
#include "shutter.h"
extern "C" {__constant__ Params P;}
static __noinline__ __device__ float shutterShare(){return exposureTime(P.time,1)-exposureTime(P.time,0);}
extern "C" __global__ void __miss__void(){optixSetPayload_0(0xffffffffu);}
extern "C" __global__ void __closesthit__surface(){
 const float2 uv=optixGetTriangleBarycentrics();
 U uv15=__float2uint_rn(uv.x*32767.f)|(__float2uint_rn(uv.y*32767.f)<<15);
 optixSetPayload_0(optixGetPrimitiveIndex());
 optixSetPayload_1(optixGetInstanceId()|(uv15<<1));
 optixSetPayload_2(__float_as_uint(optixGetRayTmax()));
}
static __forceinline__ __device__ bool trace(V o,V d,Face& face,float& t,float time=.5f,bool shade=false,float start=.015f){
 U a=0,b=0,c=0;
 optixTrace(P.scene,o,d,start,1.e9f,time,255,OPTIX_RAY_FLAG_DISABLE_ANYHIT,0,1,0,a,b,c);
 if(a==0xffffffffu){t=1e9f;return false;}
 U instance=b&1;
 face=P.faces[instance][a];t=__uint_as_float(c);
 if(onHead(face.mat))face.seed=2*face.seed+float(instance);
 if(shade&&face.smooth){
   U i=face.smooth-1;
   float u=((b>>1)&32767)/32767.f,w=(b>>16)/32767.f;
   V n=blendCorner(P.smoothing[instance][0][i],u,w);
   if(instance)n=mix(n,blendCorner(P.smoothing[instance][1][i],u,w),time);
   if(dot(n,n)>.012f)face.normal=unit(n);
 }
 return true;
}
