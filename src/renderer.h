#pragma once
#include <optix_function_table_definition.h>
#include <optix_stubs.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <iostream>
using namespace std;
void check(cudaError_t e){if(e)throw runtime_error(cudaGetErrorString(e));}
void check(OptixResult e){if(e)throw runtime_error(optixGetErrorName(e));}
struct Buffer{
 CUdeviceptr ptr=0; size_t cap=0;
 void alloc(size_t size){
   if(size<=cap)return;
   if(ptr)check(cudaFree((void*)ptr));
   size_t avail,total;check(cudaMemGetInfo(&avail,&total));
   if(size+(2ull<<30)>avail)throw runtime_error("VRAM reserve breached");
   void* p;check(cudaMalloc(&p,size));cap=size;ptr=CUdeviceptr(p);
 }
 template<class T> void upload(const T* a,size_t n){alloc(n*sizeof(T));check(cudaMemcpy((void*)ptr,a,n*sizeof(T),cudaMemcpyHostToDevice));}
 template<class T> T* get(){return reinterpret_cast<T*>(ptr);}
 ~Buffer(){if(ptr)cudaFree((void*)ptr);}
};
struct Accel{Buffer data,verts,vertsEnd,faces,smoothing[2],portraits[2];OptixTraversableHandle handle;};
struct Renderer{
 OptixDeviceContext ctx{};OptixPipeline pipe{}; OptixShaderBindingTable sbt{};
 OptixDenoiser dn{}; OptixDenoiserSizes sizes{}; OptixDenoiserGuideLayer guide{}; OptixDenoiserLayer layer{};
 Buffer records,scratch,params,instances,color,normal,albedo,clean,state,intensity,paint[2];
 Accel fixed,movers,root;
 Params p{}; U w,h;
 cudaArray_t tex{},front{},banks{},eddies{},settled{};
 Renderer(U width,U height,const char* program="build/light.ptx"):w(width),h(height){
   check(cudaFree(nullptr));check(optixInit());
   OptixDeviceContextOptions opts{};
   opts.logCallbackLevel=2;
   opts.logCallbackFunction=[](U,const char* tag,const char* msg,void*){cerr<<tag<<" "<<msg<<endl;};
   check(optixDeviceContextCreate(nullptr,&opts,&ctx));
   ifstream f(program);if(!f)throw runtime_error(string("missing ")+program);
   stringstream ss;ss<<f.rdbuf();string code=ss.str();
   OptixPipelineCompileOptions po{};
   po.traversableGraphFlags=OPTIX_TRAVERSABLE_GRAPH_FLAG_ALLOW_SINGLE_LEVEL_INSTANCING;
   po.usesMotionBlur=1;po.numPayloadValues=3; po.numAttributeValues=2;po.pipelineLaunchParamsVariableName="P";
   po.pipelineLaunchParamsSizeInBytes=sizeof(Params);
   po.usesPrimitiveTypeFlags=OPTIX_PRIMITIVE_TYPE_FLAGS_TRIANGLE;
   OptixModuleCompileOptions mo{};OptixModule m{};
   check(optixModuleCreate(ctx,&mo,&po,code.data(),code.size(),nullptr,nullptr,&m));
   constexpr int programs=4;OptixProgramGroupOptions go{};OptixProgramGroupDesc g[programs]{};OptixProgramGroup groups[programs];
   g[0].kind=OPTIX_PROGRAM_GROUP_KIND_RAYGEN;g[0].raygen={m,"__raygen__film"};
   g[1].kind=OPTIX_PROGRAM_GROUP_KIND_MISS;g[1].miss={m,"__miss__void"};
   g[2].kind=OPTIX_PROGRAM_GROUP_KIND_HITGROUP;g[2].hitgroup.moduleCH=m;g[2].hitgroup.entryFunctionNameCH="__closesthit__surface";
   g[3].kind=OPTIX_PROGRAM_GROUP_KIND_CALLABLES;g[3].callables.moduleDC=m;g[3].callables.entryFunctionNameDC="__direct_callable__material";
   check(optixProgramGroupCreate(ctx,g,programs,&go,nullptr,nullptr,groups));
   OptixPipelineLinkOptions lo{};lo.maxTraceDepth=1;lo.maxTraversableGraphDepth=2;lo.maxDirectCallableDepthFromState=1;
   check(optixPipelineCreate(ctx,&po,&lo,groups,programs,nullptr,nullptr,&pipe));
   check(optixPipelineSetStackSizeFromCallDepths(pipe,1,0,1,0,2));
   constexpr int H=OPTIX_SBT_RECORD_HEADER_SIZE;
   alignas(OPTIX_SBT_RECORD_ALIGNMENT) char headers[programs*H];
   for(int i=0;i<programs;i++)check(optixSbtRecordPackHeader(groups[i],headers+i*H));
   records.upload(headers,programs*H);sbt.raygenRecord=records.ptr;
   sbt.missRecordBase=records.ptr+H;sbt.hitgroupRecordBase=records.ptr+2*H;
   sbt.missRecordStrideInBytes=sbt.hitgroupRecordStrideInBytes=H;
   sbt.missRecordCount=sbt.hitgroupRecordCount=1;
   sbt.callablesRecordBase=records.ptr+3*H;sbt.callablesRecordStrideInBytes=H;sbt.callablesRecordCount=1;
   OptixDenoiserOptions d{};d.guideNormal=d.guideAlbedo=1;
   check(optixDenoiserCreate(ctx,OPTIX_DENOISER_MODEL_KIND_HDR,&d,&dn));
   check(optixDenoiserComputeMemoryResources(dn,w,h,&sizes));
   state.alloc(sizes.stateSizeInBytes);scratch.alloc(sizes.withoutOverlapScratchSizeInBytes);intensity.alloc(4);
   check(optixDenoiserSetup(dn,0,w,h,state.ptr,state.cap,scratch.ptr,scratch.cap));
   auto image=[&](Buffer& b){b.alloc(w*h*16);return OptixImage2D{b.ptr,w,h,w*16,16,OPTIX_PIXEL_FORMAT_FLOAT4};};
   guide.normal=image(normal);guide.albedo=image(albedo);layer.input=image(color);layer.output=image(clean);
   p.color=color.get<float4>();p.normals=normal.get<float4>();p.albedo=albedo.get<float4>();
   const int N=weatherfield::lattice;vector<unsigned char> data(N*N*N);
   for(U i=0;i<data.size();i++)data[i]=hash32(i)&255;
   cudaExtent ext=make_cudaExtent(N,N,N);auto desc=cudaCreateChannelDesc<unsigned char>();
   check(cudaMalloc3DArray(&tex,&desc,ext));
   cudaMemcpy3DParms cp{};cp.dstArray=tex;cp.srcPtr=make_cudaPitchedPtr(data.data(),N,N,N);cp.extent=ext;cp.kind=cudaMemcpyHostToDevice;check(cudaMemcpy3D(&cp));
   cudaResourceDesc res{};res.resType=cudaResourceTypeArray;res.res.array.array=tex;
   cudaTextureDesc td{};td.normalizedCoords=1;td.filterMode=cudaFilterModeLinear;td.readMode=cudaReadModeNormalizedFloat;
   check(cudaCreateTextureObject(&p.noise,&res,&td,nullptr));

   weatherfield::eddies(data.data());
   check(cudaMalloc3DArray(&eddies,&desc,ext));
   cp.dstArray=eddies;
   cp.srcPtr=make_cudaPitchedPtr(data.data(),N,N,N);
   check(cudaMemcpy3D(&cp));
   res.res.array.array=eddies;
   check(cudaCreateTextureObject(&p.eddies,&res,&td,nullptr));

   using namespace weatherfield;
   data.resize(weatherfield::count);
   weatherfield::load(data.data());
   auto uploadCloud=[&](cudaArray_t& array,cudaTextureObject_t& texture,vector<unsigned char>& field,int depth,int width){
     cp.extent=make_cudaExtent(width,ny,depth);
     check(cudaMalloc3DArray(&array,&desc,cp.extent));
     cp.dstArray=array;
     cp.srcPtr=make_cudaPitchedPtr(field.data(),width,width,ny);
     check(cudaMemcpy3D(&cp));
     res.res.array.array=array;
     check(cudaCreateTextureObject(&texture,&res,&td,nullptr));
   };
   for(int axis=0;axis<3;axis++)td.addressMode[axis]=cudaAddressModeBorder;
   uploadCloud(front,p.front,data,nx,nz);
   vector<unsigned char> filtered(bankCount);
   lowpass(data.data(),filtered.data());
   uploadCloud(banks,p.banks,filtered,bankX,bankZ);
   vector<Settled> landing(settledX*settledZ);
   landingWeather(landing.data());
   auto columns=cudaCreateChannelDesc<float4>();
   check(cudaMallocArray(&settled,&columns,settledZ,settledX));
   check(cudaMemcpy2DToArray(settled,0,0,landing.data(),settledZ*sizeof(Settled),settledZ*sizeof(Settled),settledX,cudaMemcpyHostToDevice));
   res.res.array.array=settled;td.readMode=cudaReadModeElementType;
   check(cudaCreateTextureObject(&p.settled,&res,&td,nullptr));
 }
 void build(Accel& a,OptixBuildInput& in,bool quick){
   OptixAccelBuildOptions o{};o.operation=OPTIX_BUILD_OPERATION_BUILD;
   if(&a==&movers){o.motionOptions.numKeys=2;o.motionOptions.timeEnd=1;}o.buildFlags=quick?OPTIX_BUILD_FLAG_PREFER_FAST_BUILD:OPTIX_BUILD_FLAG_PREFER_FAST_TRACE;
   OptixAccelBufferSizes s{};check(optixAccelComputeMemoryUsage(ctx,&o,&in,1,&s));
   scratch.alloc(s.tempSizeInBytes);a.data.alloc(s.outputSizeInBytes);
   check(optixAccelBuild(ctx,0,&o,&in,1,scratch.ptr,scratch.cap,a.data.ptr,a.data.cap,&a.handle,nullptr,0));
 }
 void geometry(Accel& a,const Mesh& mesh,int idx,Mesh* end=nullptr){
   a.verts.upload(mesh.vertices.data(),mesh.vertices.size());a.faces.upload(mesh.faces.data(),mesh.faces.size());
   p.faces[idx]=a.faces.get<Face>();
   if(end){
     if(mesh.portraits.size()!=end->portraits.size())
       throw runtime_error("Passengers changed during exposure");
     for(size_t j=0;j<mesh.portraits.size();j++)
       if(mesh.portraits[j].identity!=end->portraits[j].identity)
         throw runtime_error("Passenger order changed during exposure");
   }
   if(!mesh.portraits.empty()){
     a.portraits[0].upload(mesh.portraits.data(),mesh.portraits.size());
     if(end)a.portraits[1].upload(end->portraits.data(),end->portraits.size());
   }
   for(int j=0;j<2;j++)p.portraits[idx][j]=a.portraits[end?j:0].get<PortraitPose>();
   if(end&&end->smoothing.size()!=mesh.smoothing.size())
     throw runtime_error("Corner normals changed topology during exposure");
   if(!mesh.smoothing.empty()){
     a.smoothing[0].upload(mesh.smoothing.data(),mesh.smoothing.size());
     if(end)a.smoothing[1].upload(end->smoothing.data(),end->smoothing.size());
   }
   p.smoothing[idx][0]=a.smoothing[0].get<CornerNormals>();
   p.smoothing[idx][1]=a.smoothing[end?1:0].get<CornerNormals>();
   OptixBuildInput in{};in.type=OPTIX_BUILD_INPUT_TYPE_TRIANGLES;auto& tri=in.triangleArray;
   U flags=OPTIX_GEOMETRY_FLAG_DISABLE_ANYHIT;tri.vertexFormat=OPTIX_VERTEX_FORMAT_FLOAT3;
   tri.numVertices=U(mesh.vertices.size());CUdeviceptr vb[2]={a.verts.ptr,0};
   if(end){
     if(end->vertices.size()!=mesh.vertices.size())throw runtime_error("topology changed during exposure");
     for(size_t j=0;j<end->vertices.size();j++)
       if(mesh.vertices[j].y<10000 && len(end->vertices[j]-mesh.vertices[j])>200)
         end->vertices[j]=mesh.vertices[j];
     a.vertsEnd.upload(end->vertices.data(),end->vertices.size());vb[1]=a.vertsEnd.ptr;
   }
   tri.vertexBuffers=vb;tri.flags=&flags;tri.numSbtRecords=1;
   build(a,in,idx!=0);
 }
 void launch(const Mesh& moving,Mesh& end){
   if(moving.paint.size()!=end.paint.size())throw runtime_error("different skiff identities at shutter close");
   if(!moving.paint.empty()){
     for(size_t j=0;j<moving.paint.size();j++){
       const auto& a=moving.paint[j];auto& b=end.paint[j];
       if(a.type!=b.type||a.livery!=b.livery||a.units!=b.units)
          throw runtime_error("skiff ordering changed during exposure");
       if(len(a.frame.o-b.frame.o)>200)b=a;
     }
     paint[0].upload(moving.paint.data(),moving.paint.size());
     paint[1].upload(end.paint.data(),end.paint.size());
     for(int i=0;i<2;++i)p.paint[i]=paint[i].get<VehiclePaint>();
   }
   geometry(movers,moving,1,&end);
   OptixInstance arr[2]{};
   for(int i=0;i<2;i++){
     auto& a=arr[i];a.transform[0]=a.transform[5]=a.transform[10]=1;a.instanceId=i;a.visibilityMask=1u<<i;
     a.traversableHandle=i?movers.handle:fixed.handle;
   }
   instances.upload(arr,2);OptixBuildInput in{};in.type=OPTIX_BUILD_INPUT_TYPE_INSTANCES;
   in.instanceArray.instances=instances.ptr;in.instanceArray.numInstances=2;
   build(root,in,true);p.scene=root.handle;
   p.height=h;
   bool clouds=(p.time>21&&p.time<43)||(p.time>99&&p.time<133);
   size_t tileSamples=clouds?2900000ull:9300000ull;
   int rows=std::max(2,std::min(int(h),int(tileSamples/(size_t(w)*p.samples))));
   for(p.firstRow=0;p.firstRow<int(h);p.firstRow+=rows){
      params.upload(&p,1);
      check(optixLaunch(pipe,0,params.ptr,sizeof(p),&sbt,w,std::min(rows,int(h)-p.firstRow),1));
   }
 }
 void render(const Mesh& moving,Mesh& end,vector<float4>& pixels){
   launch(moving,end);
   OptixDenoiserParams d{};d.hdrIntensity=intensity.ptr;d.blendFactor=.18f;
   check(optixDenoiserComputeIntensity(dn,0,&layer.input,intensity.ptr,scratch.ptr,scratch.cap));
   check(optixDenoiserInvoke(dn,0,&d,state.ptr,state.cap,&guide,&layer,1,0,0,scratch.ptr,scratch.cap));
   pixels.resize(w*h);check(cudaMemcpy(pixels.data(),clean.get<float4>(),w*h*16,cudaMemcpyDeviceToHost));
 }
 ~Renderer(){optixDenoiserDestroy(dn);optixPipelineDestroy(pipe);optixDeviceContextDestroy(ctx);cudaDestroyTextureObject(p.noise);cudaFreeArray(tex);cudaDestroyTextureObject(p.front);cudaFreeArray(front);cudaDestroyTextureObject(p.banks);cudaFreeArray(banks);cudaDestroyTextureObject(p.eddies);cudaFreeArray(eddies);cudaDestroyTextureObject(p.settled);cudaFreeArray(settled);}
};

