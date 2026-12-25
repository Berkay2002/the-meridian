#include "../src/belt.h"
#include "../src/terraces.h"
#include "../src/view.h"
#include <cstdio>
#include <array>
#include <cstring>
namespace {
bool checkTerminals(){
 using namespace survey;
 float error=0,dimmest=2;
 Mesh mesh;
 for(int i=0;i<stopCount;i++){
   Site site=stopSite(i);
   Stop station{site,mesh};
   float w=site.kind==StopKind::platform?1615:site.kind==StopKind::slipway?5220:14445;
   for(float h:{-200.f,0.f,2350.f}){
     V world=station.point(0,w,h),q=chart(world);
     if(districtWeight(world)!=1)return false;
     V uv=siteCoordinates(site,q);
     error=fmaxf(error,hypotf(uv.x,uv.z-w));
     for(float footprint:{25.f,310.f,1150.f,2600.f}){
       V flux=terminalLights(q,footprint);
       if(!std::isfinite(flux.x)||flux.x<.025f||flux.z>3.f)return false;
       dimmest=fminf(dimmest,flux.x);
     }
   }
 }
 float gradient=0;
 for(int j=0;j<360;j++){
    float angle=j*PI/180;
    V along=v(cosf(angle),0,sinf(angle));
    float last=1;
    for(int k=500;k<=1300;k++){
      float weight=districtWeight(curved(along*(k*1000.f),0));
      if(weight<0||weight>1||!std::isfinite(weight))return false;
      gradient=fmaxf(gradient,fabsf(weight-last));last=weight;
    }
    if(last!=0)return false;
 }
 printf("%d stations. Maximum light alignment error %.4f m, minimum red %.4f. Peak blend change per km %.5f\n",stopCount,error,dimmest,gradient);
 return error<.14f&&gradient<.009f;
}

bool checkSpur(){
 namespace spur=survey::spur;
 float error=0,clearance=1e8f;
 for(int j=0;j<=1360;j++){
   float s=mix(-spur::length(),10900.f,j/1360.f);
   for(float a:{-1.f,0.f,1.f}){
      V p=spur::point(s,a*spur::width(s),0);
      V q=survey::chart(p),b=spur::coordinates(q);
      error=fmaxf(error,hypotf(b.x-s,b.z-a*spur::width(s)));
      clearance=fminf(clearance,hypotf(p.x,p.z));
      if(s>120-spur::length()&&survey::corridor(q)>-100)return false;
   }
 }
 float gap=1e6f,roof=1e6f,outer=1e6f;
 size_t count=0;
 for(int i=0;i<=576;i++){
    Mesh cars;
    survey::spur::carriages(cars,i*.25f);
    if(i&&count!=cars.faces.size())return false;
    count=cars.faces.size();
    for(auto& f:cars.faces)if(!(len(f.normal)>.99f))return false;
    for(V p:cars.vertices){
       V b=spur::coordinates(survey::chart(p));
       float h=p.y-survey::curved(p,spur::deck(b.x)).y;
       if(b.x<-spur::length()||b.x>8500||!std::isfinite(b.x+b.z+h))return false;
       gap=fminf(gap,h-38);
       roof=fminf(roof,420-h);
       outer=fminf(outer,spur::width(b.x)*.69f-fabsf(b.z));
    }
 }
 printf("Spur %.1f km. Map error %.3f m. District clearance %.1f m. Train triangles %zu\n",spur::length()*.001f,error,clearance,count);
 printf("Smallest vertical rail gap %.2f m, overhead %.1f m, lateral %.1f m\n",gap,roof,outer);
 return error<.15f&&clearance>25500&&gap>1&&roof>100&&outer>50&&count>0;
}

bool checkTerminalMesh(){
 namespace spur=survey::spur;
 Mesh m;
 spur::Viaduct{m}.build();
 float viaduct=-1e6f,gantries=-1e6f,vaults=-1e6f,widest=0,reserve=-1e6f;
 for(auto& f:m.faces)if(!(len(f.normal)>.99f)||f.mat<SPUR_RECESS||f.mat>SPUR_BEACON||f.seed<0||f.seed>1)return false;
 for(V p:m.vertices){
    V q=survey::chart(p),b=spur::coordinates(q);
    float h=p.y-survey::curved(p,spur::deck(b.x)).y;
    if(!std::isfinite(b.x+b.z+h))return false;
    float& zone=b.x>-10100?vaults:b.x>-34300&&b.x<-24400?gantries:viaduct;
    zone=fmaxf(zone,h);
    reserve=fmaxf(reserve,spur::clear(q));
    if(b.x>-10100)widest=fmaxf(widest,fabsf(b.z));
 }
 printf("Terminal triangles %zu. Highest point: viaduct %.0f m, gantries %.0f m, vaults %.0f m. Half width %.0f m\n",
        m.faces.size(),viaduct,gantries,vaults,widest);
 return viaduct<420&&gantries<1170&&vaults<1740&&widest<5965&&reserve<1&&m.faces.size()<450000;
}

bool checkTenders(){
 namespace spur=survey::spur;
 float lowest=1e6f,fastest=0,widest=0;
 size_t count=0;
 for(int i=0;i<=1152;i++){
    float t=i*.125f;
    Mesh craft;
    spur::tenders(craft,t);
    if(i&&count!=craft.faces.size())return false;
    count=craft.faces.size();
    for(auto& f:craft.faces)if(!(len(f.normal)>.99f))return false;
    for(V p:craft.vertices){
       V b=spur::coordinates(survey::chart(p));
       lowest=fminf(lowest,p.y-survey::curved(p,spur::deck(b.x)).y);
       widest=fmaxf(widest,fabsf(b.z));
    }
    for(int k=0;k<spur::tenderCount;k++)
       fastest=fmaxf(fastest,len(spur::tenderPosition(k,t+.125f)-spur::tenderPosition(k,t))*8);
 }
 printf("Tender triangles %zu. Lowest %.0f m over the deck, fastest %.0f m/s, farthest aside %.0f m\n",count,lowest,fastest,widest);
 return count>0&&lowest>1840&&fastest<260&&widest<6820;
}

bool checkStationNight(){
 namespace spur=survey::spur;
 constexpr float close=9,distant=300,allowed=.08f;
 struct Part{const char* name;U material;bool wall;float from,to;};
 const Part parts[]={{"glass",SPUR_GLASS,false,-9800,6400},{"roofs",SPUR_ROOF,false,-9800,6400},
                     {"walls",SPUR_RECESS,true,-9800,6400},{"causeway",SPUR_RECESS,false,-30000,-12000}};
 bool steady=true;
 for(const Part& a:parts){
   float seen[2]={};
   Dice d{9113};
   constexpr int count=400000;
   for(int j=0;j<count;j++){
     float s=mix(a.from,a.to,d()),x=(a.from<-20000?spur::width(s):5900)*(2*d()-1),h=900*d(),tone=d();
     for(int k=0;k<2;k++){
       V light=spur::stationNight(s,x,h,a.wall,a.material,tone,k?distant:close);
       seen[k]+=dot(light,rgb(1.f/(3*count)));
     }
   }
   printf("Night light of the station %s %.3f close, %.3f from afar\n",a.name,seen[0],seen[1]);
   steady=steady&&seen[0]>.02f&&fabsf(seen[1]/seen[0]-1)<allowed;
 }
 return steady;
}
float altitude(V p){return p.y-survey::curved(p,0).y;}
bool checkQuarters(){
 using namespace survey;
 Mesh field;quarters(field);
 float intrusion=0,summit=0,crossing=0,route=1e8f;
 for(size_t i=0;i<field.faces.size();i++){
   if(!(len(field.faces[i].normal)>.99f))return false;
   for(int k=0;k<3;k++){
     V p=field.vertices[3*i+k];
     float h=altitude(p);
     if(!std::isfinite(p.x+p.y+p.z)||field.faces[i].mat==CITY)return false;
     if(h>90)intrusion=fmaxf(intrusion,-downtown(p.x,p.z));
     summit=fmaxf(summit,h);
     if(p.z>-4000&&p.z<600)crossing=fmaxf(crossing,h);
     route=fminf(route,corridor(chart(p))+(h>140?0.f:1300.f));
   }
 }
 float sky=1e8f;
 for(int j=0;j<=1440;j++){
   V eye=view(j*.1).o;
   if(claimed(eye))sky=fminf(sky,altitude(eye)-summit);
 }
 bool straight=true;
 for(float z=way(0).start+150;z<way(0).finish-150;z+=100){
   straight=straight&&wayCentre(way(0),z)==0&&wayGap(v(0,0,z))<-120&&corridor(chart(v(0,0,z)))>wayHalf(way(0),z);
 }
 Mesh blocks,kept;cityworks::foundations(blocks);keepUnclaimed(kept,blocks);
 for(V p:kept.vertices)if(downtown(p.x,p.z)>700&&claimed(p)&&quarter(p.x,p.z).edge>400)return false;
 printf("Quarter triangles %zu, highest %.0f m, %.0f m under the flight crossing. Inner city overlap %.0f m\n",field.faces.size(),summit,crossing,intrusion);
 printf("Quarters to main lines %.0f m. Camera above the highest roof %.0f m\n",route,sky);
 return straight&&field.faces.size()<4000000&&summit<3100&&crossing<2250&&intrusion<160&&route>-160&&sky>800;
}

U fingerprint(const Mesh& m){
 U h=U(m.faces.size());
 for(V p:m.vertices)for(float a:{p.x,p.y,p.z}){U bits;memcpy(&bits,&a,4);h=(h^bits)*16777619u;}
 for(auto& f:m.faces){U bits;memcpy(&bits,&f.seed,4);h=(h^bits)*16777619u;}
 return h;
}
bool checkArrivalMesh(){
 using namespace metropolis;
 Mesh m,again;blocks(m);blocks(again);
 if(fingerprint(m)!=fingerprint(again)){printf("The day belt differs between two builds\n");return false;}
 float closest=1e8f,farthest=0,summit=0,lines=1e8f;
 size_t roofs=0,paved=0;
 for(size_t i=0;i<m.faces.size();i++){
   const Face& f=m.faces[i];
   if(f.mat!=METROPOLIS||!(fabsf(len(f.normal)-1)<.01f)||!(f.seed>=0&&f.seed<=1))return false;
   V middle=(m.vertices[3*i]+m.vertices[3*i+1]+m.vertices[3*i+2])/3;
   if(!std::isfinite(middle.x+middle.y+middle.z))return false;
   if(i%23)continue;
   V q=plan(middle);
   float range=len(q);
   closest=fminf(closest,range);farthest=fmaxf(farthest,range);
   summit=fmaxf(summit,altitude(middle));
   lines=fminf(lines,claimed(q));
   if(dot(f.normal,unit(middle+Y*R))<.9f)continue;
   Ward w=ward(q);
   Plot p=plot(w,weave(w),q);
   float kerb=fminf(fminf(p.u,p.spanU-p.u),fminf(p.w,p.spanW-p.w));
   roofs++;paved+=w.nature!=Terrace&&kerb<avenueHalf(w.nature)-2;
 }
 float astray=float(paved)/roofs;
 printf("Day belt triangles %zu from %.1f to %.0f km, highest %.0f m, %.0f m from the main lines. Roofs on painted streets %.4f\n",
        m.faces.size(),closest*.001f,farthest*.001f,summit,lines,astray);
 return m.faces.size()<17000000&&closest>18000&&farthest<900000&&summit<3700&&lines>0&&astray<.02f;
}
bool checkArrivalTiming(){
 using namespace metropolis;
 bool quiet=true,whole=true,swap=arrival(firstFrame/24.f,firstFrame/24.f)==1&&arrival(lastFrame/24.f,lastFrame/24.f)==0;
 for(int f=0;f<shot::frames;f++){
   auto m=shot::moment(f);
   float weight=arrival(float(m.story),float(m.film));
   if(f<=240||f>1104)quiet=quiet&&weight==0;
   if(f>=firstFrame&&f<=888)whole=whole&&weight==1;
   if(f<=firstFrame)swap=swap&&modelled(1,float(m.story))==0;
 }
 float exposed=-1;
 for(int f=firstFrame;f<lastFrame;f+=6){
   auto now=shot::moment(f);
   if(now.film>95)break;
   V eye=filmView(now).o;
   for(int k=0;k<4000;k++){
     float a=2*PI*rnd(k*3+1),b=2*PI*rnd(k*3+2),range=60000+800000*rnd(k*3+3);
     V p=ground(v(cosf(a)*range,0,sinf(a)*range)),up=unit(p+Y*R);
     V n=unit(v(cosf(b),0,sinf(b))-up*dot(v(cosf(b),0,sinf(b)),up));
     if(unseen(p,n))exposed=fmaxf(exposed,dot(n,unit(eye-p)));
   }
 }
 printf("Day belt timing: quiet %d, whole %d, swap %d. Missing walls face away by %.3f\n",quiet,whole,swap,-exposed);
 return quiet&&whole&&swap&&exposed<0;
}
bool checkOverview(){
 using namespace metropolis;
 float astray=0;
 bool ordered=true,shown=true,gone=true;
 for(U salt=0;salt<64;salt++){
   float last=uneven(-24,.4f,salt);
   for(int k=1;k<=12000;k++){
     float a=-24+.004f*k,b=uneven(a,.4f,salt);
     ordered=ordered&&b>last&&floorf(b)>=floorf(last)&&b-last<.02f;
     astray=fmaxf(astray,fabsf(b-a));last=b;
   }
 }
 for(int f=240;f<=1104;f++){
   float altitude=filmView(shot::moment(f)).o.y;
   if(f<=480)shown=shown&&fromOrbit(640,altitude)==1;
   if(f>=560)gone=gone&&fromOrbit(1.e6f,altitude)==0;
 }
 bool bare=true;
 for(int k=0;k<4000;k++){
   Road road=trunk(v(homeReach*.7f*(2*rnd(k)-1),0,homeReach*.7f*(2*rnd(k+9001)-1)));
   bare=bare&&road.gap>homeReach&&fabsf(road.across)>homeReach;
 }
 printf("Streets from orbit: in order %d, at most %.2f of a block aside, shown to 480 %d, gone from 560 %d, no road over the home district %d\n",ordered,astray,shown,gone,bare);
 return ordered&&astray<.25f&&shown&&gone&&bare;
}
}

int main(){
 if(!checkOverview())return 10;
 if(!checkArrivalTiming())return 8;
 if(!checkArrivalMesh())return 9;
 if(!checkQuarters())return 7;
 if(!checkSpur())return 3;
 if(!checkTerminalMesh())return 5;
 if(!checkTenders())return 6;
 if(!checkStationNight())return 10;
 if(!checkTerminals())return 4;
 float error=0,clear=1e8f;
 for(int u=-31;u<=31;u++)for(int w=-31;w<=31;w++){
   V p=v(36731.f*u,0,34517.f*w);
   V q=survey::chart(survey::flatten(p.x,p.z));
   error=fmaxf(error,len(q-p));
 }
 for(int j=0;j<4;j++)for(int i=-2000;i<=2000;i++){
   V p=survey::routePoint(j,i*577.f,0,500);
   clear=fminf(clear,hypotf(p.x,p.z)-survey::gauge(j));
 }
 float trench=1.e8f,offset=0;
 for(int k=0;k<survey::cuts;++k)for(int j=-1300;j<=1300;++j){
    float t=j*512.f;
    float width=survey::reserve(k,t);
    V p=survey::cutPoint(k,t,0,50);
    V q=survey::chart(p);
    float along=survey::alongZ(k)?q.z:q.x;
    float cross=survey::alongZ(k)?q.x:q.z;
    offset=fmaxf(offset,fabsf(cross-survey::spine(k,along)));
    trench=fminf(trench,hypotf(p.x,p.z)-width);
    if(!(width>0&&survey::freightClear(q)<-.99f*width))return 2;
 }
 printf("Freight reservation error %.3f m, minimum clearance %.1f m\n",offset,trench);
 Mesh m;outerBelt(m);
 std::array<size_t,TRANSFORMER-DISTRICT+1> types{};
 size_t invalid=0;
 for(auto& f:m.faces){
   if(f.mat<DISTRICT||f.mat>TRANSFORMER||!(len(f.normal)>.99f))++invalid;
   else types[f.mat-DISTRICT]++;
 }
 for(V p:m.vertices)if(!std::isfinite(p.x+p.y+p.z))++invalid;
 printf("Tangent chart error %.3f m, minimum rail distance %.1f m\n",error,clear);
 printf("Regional triangles %zu (%zu invalid)\n",m.faces.size(),invalid);
 for(int j=0;j<int(types.size());j++)printf("Material %d has %zu triangles\n",j,types[j]);
 return invalid||offset>.5f||trench<29800||error>.6f||clear<29000||m.faces.empty()||m.faces.size()>23500000;
}
