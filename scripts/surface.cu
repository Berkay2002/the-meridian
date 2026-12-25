#include "../src/exposure.cuh"

extern "C" __global__ void __raygen__film(){
 auto id=optixGetLaunchIndex(),dim=optixGetLaunchDimensions();
 int i=id.y*dim.x+id.x;
 float time=exposureTime(P.time,(i+.5f)/(dim.x*dim.y));
 V o=mix(P.a.o,P.b.o,time),d=unit(mix(P.a.f,P.b.f,time));
 Face f{};float t=0;
 bool hit=trace(o,d,f,t,time);
 V p=hit?o+d*t:rgb(0);
 P.color[i]=make_float4(p.x,p.y,p.z,hit?float(f.mat):-1.f);
 P.normals[i]=make_float4(f.normal.x,f.normal.y,f.normal.z,f.seed);
}
extern "C" __device__ void __direct_callable__material(){}
