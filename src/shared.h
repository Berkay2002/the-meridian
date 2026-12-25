#pragma once
#include <cmath>
#include <cuda_runtime.h>
#include <optix.h>
#include "air.h"
using V=float3;
using U=unsigned;
constexpr float PI=3.14159265359f,R=6000000;
#define FN __host__ __device__ inline
FN V v(float x,float y,float z){return make_float3(x,y,z);}
FN V rgb(float a){return v(a,a,a);}
FN V operator+(V a,V b){return v(a.x+b.x,a.y+b.y,a.z+b.z);}
FN V operator-(V a,V b){return v(a.x-b.x,a.y-b.y,a.z-b.z);}
FN V operator-(V a){return rgb(0)-a;}
FN V operator*(V a,float k){return v(a.x*k,a.y*k,a.z*k);}
FN V operator*(V a,V b){return v(a.x*b.x,a.y*b.y,a.z*b.z);}
FN V operator/(V a,float k){return a*(1.f/k);}
FN float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
FN V cross(V a,V b){return v(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
FN float len(V a){return sqrtf(dot(a,a));}
FN V unit(V a){return a/fmaxf(1e-12f,len(a));}
FN float sat(float x){return fminf(1,fmaxf(0,x));}
FN float ease(float l,float h,float x){float u=sat((x-l)/(h-l));return u*u*(3-2*u);}
template<class T> FN T mix(T a,T b,float s){return a+(b-a)*s;}
FN U hash32(U x){x^=x>>16; x*=0x7feb352du; x^=x>>15; x*=0x846ca68bu;return x^(x>>16);}
FN float rnd(U x){return (hash32(x)>>8)*(1.f/16777216);}
FN float hash2(float x,float y){return rnd(U(int(floorf(x)))*2246822519u+U(int(floorf(y)))*3266489917u);}
enum Material{CITY,MOON,WALL,GLASS,ALLOY,BRASS,INK,WARM,ICE,RED,NEON,MARKET,ROAD,FIGURE,BEACON,ENGINE,CLOTH,SKIN,WINDSCREEN,PAINT,TRANSIT,HULL,OXIDE,BODY,DRIVE,TAIL,LACQUER,PANE,METRO,
 CLADDING,WEATHERED,CERAMIC,LOUVRE,ENAMEL,CABIN,NUMBER,GRATING,STRIPE,STRIPLIGHT,BASALT,BRONZE,SMOKEGLASS,
 DISTRICT,WAREHOUSE,EXCHANGE,TRACKBED,RAILWAY,
 SPUR_RECESS,SPUR_ROOF,SPUR_GLASS,SPUR_BRONZE,SPUR_LAMP,SPUR_BEACON,METROPOLIS,TRANSFORMER,
 PLATE,SOCKET,COIL,VITREOUS,FERRIC,RADIATOR,KEEL_LAMP,KEEL_ARC,
 FROSTED,SIGN_TUBE,SHUTTER,AWNING,AWNING_TRIM,BOILER_GLASS,BRICK,POTTERY,PRODUCE,WORKTOP,HAIR,BOOT,
 PORT_TILE,PORT_DARK,PORT_WINE,PORT_BRONZE,PORT_GLASS,PORT_WINDOW,PORT_MOTOR,PORT_NAV,
 CROWN_GLASS,CROWN_STONE,CROWN_REVEAL,CROWN_COPPER,CROWN_LENS,CROWN_ARCADE,CROWN_SUITE,
 CROWN_PUBLIC,CROWN_GARDEN,CROWN_CORE,CROWN_FOLIAGE,CROWN_DECK,CROWN_CREW,CROWN_BAFFLE,
 CAB_UNDER,CAB_PLATE,CAB_DRIVE,CAB_LAMP,SERVICE_LENS,APRON,
 VAN_SHELL,VAN_FRAME,VAN_STEEL,VAN_BRASS,VAN_LACQUER,VAN_GLASS,VAN_LIGHT,VAN_TAIL,VAN_IRIS,VAN_CORE,VAN_COWL,
 CUPOLA_COPPER,CUPOLA_GLASS,BAY_GLASS,TRAVERTINE,
 CANYON_STONE,CANYON_BRICK,CANYON_CONCRETE,CANYON_STEEL,CANYON_COPPER,CANYON_WOOD,CANYON_SHUTTER,CANYON_PAVING,
 CANYON_FABRIC,CANYON_LEAF,CANYON_ROOM,CANYON_INSIDE,CANYON_SIGN,CANYON_LAMP,
 LINER_IVORY,LINER_PLATE,LINER_GUNMETAL,LINER_GRAPHITE,LINER_RADIATOR,LINER_BRONZE,LINER_OXIDE,
 LINER_GLASS,LINER_CABINS,LINER_WORK,LINER_GUIDE,LINER_RED,LINER_PLASMA,LINER_HOT,
 AVENUE_ROOM,AVENUE_STONE,AVENUE_METAL,AVENUE_GLASS,AVENUE_LEAF,AVENUE_LAMP,AVENUE_SIGN,
 SCLERA,IRIS,LIP,TWILL,KNIT,COMPLEXION,TRESS,HANDRAIL,WAYFINDING,
 PATROL_COAT,PATROL_RUBBER,PATROL_SHELL,PATROL_COBALT,PATROL_ALLOY,PATROL_VISOR,PATROL_TAPE,PATROL_LENS,
 FREIGHT_WALL,FREIGHT_JOIST,FREIGHT_GATE,FREIGHT_FLOOR,FREIGHT_YELLOW,FREIGHT_LIGHT,FREIGHT_NUMBER,
 FERRY_PORCELAIN,FERRY_GRAPHITE,FERRY_STEEL,FERRY_INDIGO,FERRY_COPPER,FERRY_RED,
 FERRY_DARK,FERRY_GLASS,FERRY_CABIN,FERRY_BOARDING,FERRY_THRUST,FERRY_HOT,
 SPAN_STEEL,SPAN_ROOF,SPAN_DECK,SPAN_GLASS,SPAN_ROOM,SPAN_LAMP,
 CARRIER_BOX,CARRIER_STEEL,CARRIER_SAFETY,CARRIER_RUBBER,CARRIER_CHROME,CARRIER_HOT,CARRIER_PIPE,CARRIER_MARK,
 CARRIER_SUIT,CARRIER_SIGNAL,CARRIER_BULB,
 MARKETWALL_PLASTER,MARKETWALL_BOARD,MARKETWALL_TILE,MARKETWALL_LINEN,MARKETWALL_LEAF,MARKETWALL_PLATE,
 MARKETWALL_GLASS,MARKETWALL_SIGN,MARKETWALL_LAMP,
 STALL_CLOTH,STALL_PLANK,STALL_IRON,STALL_GOODS,TRADE_WARE,TRADE_GLOW,
 SKYTOWER_FACADE,SKYTOWER_STONE,SKYTOWER_METAL,SKYTOWER_LAMP,SKYTOWER_LEAF,
 DEEP_STONE,DEEP_BRICK,DEEP_PLASTER,DEEP_IRON,DEEP_PLATE,DEEP_SHEET,DEEP_TIMBER,DEEP_TILE,DEEP_CABLE,
 DEEP_GLASS,DEEP_PAVING,DEEP_WATER,DEEP_RUBBLE,DEEP_LIVERY,DEEP_SIGN,DEEP_RAG,DEEP_FLESH,DEEP_SHADE,
 DEEP_SUIT,DEEP_ARMOUR,DEEP_VISOR,DEEP_LAMP,DEEP_FIRE,
 STATION_SHELL,STATION_ROOMS,
 TOWN_STONE,TOWN_GLASS,TOWN_ROOF,TOWN_EDGE,
 CAVERN_WALL,CAVERN_MASS,CAVERN_LAMP,CAVERN_LIFE};
struct CornerNormals {V a,b,c;};
struct Face {
 V normal;
 U mat,smooth;
 float seed;
 FN Face():normal{},mat(0),smooth(0),seed(0){}
 FN Face(V n,U m,float s):normal(n),mat(m),smooth(0),seed(s){}
};
namespace crossings {constexpr float bay=8.8f;}
static_assert(sizeof(Face)==24,"Face layout");
FN V blendCorner(const CornerNormals& n,float u,float w){
 return n.a*(1-u-w)+n.b*u+n.c*w;
}
struct Cam{V o,f,r,u;};
namespace coachwork {enum Kind : unsigned { Passenger, Hauler, Parcel, Express, Tender, Coach, Flatbed, Tanker };
constexpr float parcelBoom=1.12f,parcelAxle=-.21f;}
struct VehiclePaint{
 Cam frame;float livery,units;unsigned type;
};
struct PortraitPose{
 Cam head;
 float stature,pigment,hair,stubble;
 U identity;
};
FN bool onHead(U m){return m==COMPLEXION||m==TRESS;}
FN V localPoint(V world,Cam a,Cam b,float t,float units){
 V delta=world-mix(a.o,b.o,t);
 V x=mix(a.r,b.r,t),y=mix(a.u,b.u,t),z=mix(a.f,b.f,t);
 V yz=cross(y,z);
 return v(dot(yz,delta),dot(cross(z,x),delta),dot(cross(x,y),delta))/(dot(x,yz)*units);
}
FN V vehiclePoint(V world,const VehiclePaint& a,const VehiclePaint& b,float t){
 return localPoint(world,a.frame,b.frame,t,a.units);
}
struct Params{
 OptixTraversableHandle scene;
 VehiclePaint* paint[2];
 const PortraitPose* portraits[2][2];
 CornerNormals* smoothing[2][2];
 Face* faces[2]; float4 *color,*normals,*albedo;
 Cam a,b,liner,station[2],courier[2];
 V sun,moon[2],carrier; float time,film,terminal; int samples,frame,firstRow,height;
 cudaTextureObject_t noise,front,banks,eddies,settled;
};
FN V arcVector(V q,V radial,V tangent,float sn,float cm1){
 float a=dot(q,radial),b=dot(q,tangent);
 return q+radial*(cm1*a-sn*b)+tangent*(cm1*b+sn*a);
}
FN Cam coast(Cam a,V velocity,float t){
 V centre=a.o+v(0,R,0);
 float radius=len(centre);
 V radial=centre/radius;
 float rise=dot(radial,velocity);
 V crossRange=velocity-radial*rise,tangent=unit(crossRange);
 float angle=len(crossRange)*t/(radius+.5f*rise*t);
 float sn=sinf(angle),halfSin=sinf(angle*.5f),cm1=-2*halfSin*halfSin;
 V p=a.o+radial*(rise*t+cm1*(radius+rise*t))+tangent*(sn*(radius+rise*t));
 return {p,arcVector(a.f,radial,tangent,sn,cm1),arcVector(a.r,radial,tangent,sn,cm1),
           arcVector(a.u,radial,tangent,sn,cm1)};
}
FN V packetVelocity(){return v(11900,17700,62400);}
FN Cam outbound(Cam a,float t){
 return coast(a,packetVelocity(),t);
}
constexpr float linerScale=143.f,berthScale=91.f,stationScale=82.f;

constexpr float spanLight=21.75f;
FN V festoon(int course,int row,int hanger){
 float t=hanger/18.f;
 float sag=5.81f+1.23f*rnd(course+143*row);
 return v(spanLight*t,15+11*rnd(course+445)+sag*t*t+2*row,-195+21.f*course+t*5-6*row);
}


FN V lanternColour(int row,float oxide){
 return row?mix(v(1.63f,.238f,.083f),v(3.21f,.714f,.23f),oxide):
            mix(v(2.19f,1.027f,.336f),v(4.17f,2.38f,1.06f),oxide);
}
FN float lanternGrade(int course,int row,int lamp){
 return rnd(19761+course*1753+row*137+lamp);
}
FN bool hasLights(int course){
 return course>=0&&course<13&&fabsf(21.f*course-195)>=18;
}
struct Stand{
 V p;float length,top,finish;
};
FN Stand stand(int stall,int side){
 U key=hash32(931*stall+side*13);
 V p=v(side*(10.3f+rnd(key+1)*1.8f),0,-152+12.f*stall+side*2);
 return {p,6.1f+rnd(key+3)*3.2f,3.45f+rnd(key+4)*1.54f,rnd(key+2)};
}
FN V counterLamp(Stand shop,int side){
 return shop.p+v(-side*2.7f,shop.top-.94f,0);
}
FN V counterBell(Stand shop,int side){
 return counterLamp(shop,side)+v(side*.281f,-.79f,.24f*shop.length);
}
FN V condenserBank(){
 Stand shop=stand(10,1);
 return shop.p+v(.52f,shop.top-.245f+.148f*.52f+.63f,-shop.length*.23f);
}
FN float condenserStrike(int j){return 92.909f+.036f*j+.0013f*j*j;}
FN V pumpControl(float seconds,int side){
 float a=(seconds-82.f)*PI/.521f;
 return side<0?v(a,11,0):v(-.71f*a+.3f,13,0);
}
FN V arcadeLight(int bay,int side){
 return v(19.51f*side,10.96f,-183.f+14.f*bay+side*2);
}
FN V arcadeHue(int bay,int side){
 return rnd(bay+17*side+413)>.55f?v(.27f,.601f,.736f):v(.92f,.481f,.161f);
}
FN V fanHub(int side){return v(side*14.75f,side<0?10.69f:11.83f,side<0?-78.f:-28.f);}
FN V fanAxis(int side){return unit(v(-.748f*side,0,-.87f));}
FN V inspectionLight(int side){
 V face=fanAxis(side);
 return fanHub(side)+face*2.23f+v(0,1,0)*4.86f+cross(v(0,1,0),face)*(side*1.94f);
}

FN Cam ferryPose(float seconds){
 float t=seconds-37.9f;
 V p=v(132*t,3338+24*sinf(.91f*t),-2600+66*t-6*sinf(.8f*t));
 V x=unit(v(132,21.84f*cosf(.91f*t),66-4.8f*cosf(.8f*t)));
 float bank=-.26f+.17f*sinf(.87f*t);
 V z=unit(cross(x,v(0,1,0))),y=cross(z,x);
 V up=y*cosf(bank)+z*sinf(bank);
 return {p,cross(x,up),x,up};
}
constexpr float ferryScale=1.19f;
FN V ferryMotor(int side){return v(-43,1,16*side);}
FN V ferryLip(int side){return ferryMotor(side)-v(5.41f,0,0);}
FN V ferryPosition(Cam frame,V local){
 return frame.o+(frame.r*local.x+frame.u*local.y+frame.f*local.z)*ferryScale;
}
FN bool ferrySurface(U mat){return mat>=FERRY_PORCELAIN&&mat<=FERRY_HOT;}

FN Cam rolledFrame(V centre,V course,V vertical,float tilt){
 V f=unit(course),right=unit(cross(vertical,f)),up=cross(f,right);
 V rx=right*cosf(tilt)+up*sinf(tilt);
 return {centre,f,rx,cross(f,rx)};
}
FN Cam carrierPose(V centre,float seconds){
 return rolledFrame(centre,v(.019f*sinf(.38f*(seconds-65)),.008f,1),
                    v(0,1,0),.045f*sinf(.41f*(seconds-64)));
}
FN V keelLight(int index,int side){
 return v(9.2f*side,-14.5f,34.f*index+side*5.1f);
}

FN V serviceLight(int lot,int side){
 U id=hash32(15349+lot*63+side);
 return v(46.85f*side,1437+31*rnd(id),120.f*lot+side*(42.6f+9*rnd(id+77)));
}
FN V lampHue(int lot,int side){
 float key=rnd(179+lot*7+side);
 return key<.38f?v(.368f,.808f,.91f):key<.77f?v(1.35f,.671f,.278f):v(.89f,.911f,.784f);
}
FN V steamOutlet(int k){
 switch(k){
 case 0:return v(-45.8f,1489,-2499);
 case 1:return v(46.4f,1425,-2221);
 case 2:return v(-46.4f,1413,-1870);
 case 3:return v(46.5f,1436,-1597);
 case 4:return v(-46.3f,1438,-1173);
 case 5:return v(46.f,1451,-851);
 default:return v(-46.7f,1387,-334);
 }
}
