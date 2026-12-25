#include "../src/cloud_track.h"
#include <vector>
#include <filesystem>
#include <chrono>
#include <stdexcept>
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <cmath>

static void checkBanks(const std::vector<unsigned char>& field,unsigned long long total){
 using namespace weatherfield;
 std::vector<unsigned char> filtered(bankCount),repeat(bankCount);
 lowpass(field.data(),filtered.data());
 lowpass(field.data(),repeat.data());
 if(filtered!=repeat)throw std::runtime_error("Distant field changed on restart");
 double mass=0;
 for(unsigned char x:filtered)mass+=x;
 double retained=mass*bankStride*bankStride/total;
 std::cout<<"Filtered grid "<<bankX<<" by "<<ny<<" by "<<bankZ<<", retained "<<retained<<"\n";
 if(retained<.992||retained>1.003)throw std::runtime_error("Distant field lost mass");

 std::vector<unsigned char> patch(count);
 int x=bankX/3,y=ny/4,z=bankZ/2;
 for(int i=-4;i<8;i++)for(int k=-4;k<8;k++){
   patch[((x*bankStride+i)*ny+y)*nz+z*bankStride+k]=255;
 }
 lowpass(patch.data(),filtered.data());
 auto at=[&](int i,int j,int k){return filtered[(i*ny+j)*bankZ+k];};
 if(at(x,y,z)!=255||!at(x-1,y,z)||at(x-1,y,z)==255||
    at(x-1,y,z)!=at(x+1,y,z)||at(x-1,y,z)!=at(x,y,z-1)||at(x,y,z-1)!=at(x,y,z+1))
   throw std::runtime_error("Distant field shifted the centre of a cloud");
 for(int i=0;i<bankX;i++)for(int j=0;j<ny;j++)for(int k=0;k<bankZ;k++)
   if(at(i,j,k)&&(j!=y||std::abs(i-x)>2||std::abs(k-z)>2))
      throw std::runtime_error("Distant field leaked out of the cell layer");
}

static float cover(float x,float z,float footprint=0){
 using namespace weatherfield;
 Column c=airMass(x,seaLevel(v(x,0,z)),z,footprint,Lattice{});
 float water=0;
 for(int j=0;j<ny;j++)water+=dy*columnWater(c,bottom+(j+.5f)*dy);
 return water;
}
static void checkRegion(const std::vector<unsigned char>& grid){
 using namespace weatherfield;
 constexpr float pi=3.14159265f;
 constexpr int sectors=12,samples=2400;
 std::vector<double> area,wet;
 double uneven=0;
 for(float radius=60000;radius<=480000;radius+=30000){
   float share[sectors]={},total=0;
   for(int i=0;i<samples;i++){
     float angle=2*pi*i/samples,r=radius+15000*(((i*137)%200)/100.f-1);
     float covered=cover(r*sinf(angle),r*cosf(angle))>130;
     share[i*sectors/samples]+=covered*sectors/samples;
     total+=covered/samples;
   }
   float spread=0;
   for(float s:share)spread+=(s-total)*(s-total)/sectors;
   uneven+=sqrtf(spread);
   area.push_back(radius);wet.push_back(radius*total);
 }
 uneven/=area.size();
 double fall=1;
 for(size_t edge=2;edge+2<area.size();edge++){
   double within=0,beyond=0,withinArea=0,beyondArea=0;
   for(size_t i=0;i<area.size();i++){
     (i<edge?within:beyond)+=wet[i];
     (i<edge?withinArea:beyondArea)+=area[i];
   }
   fall=std::min(fall,beyond/beyondArea*withinArea/within);
 }
 std::cout<<"Cover from 60 to 480 km, least share kept beyond any radius "<<fall
          <<", spread around a ring "<<uneven<<"\n";
 if(fall<.45)throw std::runtime_error("The cover ends in a ring around the landing point");
 if(uneven<.09)throw std::runtime_error("The cover repeats around the landing point");

 double both=0,inside=0,outside=0,insideSquare=0,outsideSquare=0;
 int n=0;
 for(int i=0;i<nx;i+=5)for(int k=0;k<nz;k+=5){
   float x=x0+(i+.5f)*pitch,z=z0+(k+.5f)*pitch;
   if(std::max(std::abs(x),std::abs(z+10240))<74000)continue;
   double a=0,b=cover(x,z);
   for(int j=0;j<ny;j++)a+=dy*grid[(i*ny+j)*nz+k]/255.;
   n++;both+=a*b;inside+=a;outside+=b;insideSquare+=a*a;outsideSquare+=b*b;
 }
 double match=(both-inside*outside/n)/std::sqrt((insideSquare-inside*inside/n)*(outsideSquare-outside*outside/n));
 double ratio=inside/outside;
 std::cout<<"Edge of the volume, correlation "<<match<<" with the field outside, water ratio "<<ratio<<"\n";
 if(match<.8||ratio<.75||ratio>1.33)throw std::runtime_error("The volume does not continue into the field outside");
}
struct Texture {float mean,thin,smoothest,roughest;};
static Texture texture(float footprint){
 constexpr int tiles=13,side=25;
 constexpr float spacing=1300,extinction=.0033f;
 std::vector<float> roughness;
 double sum=0;
 int covered=0,thin=0;
 for(int a=0;a<tiles;a++)for(int b=0;b<tiles;b++){
   float o[side][side];
   double mean=0,square=0,step=0;
   for(int i=0;i<side;i++)for(int k=0;k<side;k++){
     float x=(a-tiles/2+(i+.5f)/side-.5f)*spacing*side,z=(b-tiles/2+(k+.5f)/side-.5f)*spacing*side;
     float v=o[i][k]=1-expf(-extinction*cover(x,z,footprint));
     mean+=v;square+=v*v;
     covered+=v>.08f;thin+=v>.08f&&v<.62f;
     if(i)step+=(v-o[i-1][k])*(v-o[i-1][k]);
     if(k)step+=(v-o[i][k-1])*(v-o[i][k-1]);
   }
   sum+=mean;
   mean/=side*side;
   double spread=square/(side*side)-mean*mean;
   if(spread>.02)roughness.push_back(float(std::sqrt(step/(2*side*(side-1))/spread)));
 }
 if(roughness.size()<30)throw std::runtime_error("Too few regions carry broken cloud");
 std::sort(roughness.begin(),roughness.end());
 auto at=[&](double share){return roughness[size_t(share*(roughness.size()-1))];};
 return {float(sum/(tiles*tiles*side*side)),float(thin)/covered,at(.1),at(.9)};
}
static void checkTexture(){
 Texture close=texture(0),remote=texture(900);
 std::cout<<"Texture between regions, roughness "<<close.smoothest<<" to "<<close.roughest<<", thin share "<<close.thin
          <<"; from orbit "<<remote.smoothest<<" to "<<remote.roughest<<", mean cover "<<close.mean<<" and "<<remote.mean<<"\n";
 if(close.roughest<1.8f*close.smoothest)throw std::runtime_error("Every region has the same cloud texture");
 if(close.thin<.48f)throw std::runtime_error("The cover has no thin sheets");
 if(remote.roughest>.86f*close.roughest)throw std::runtime_error("Cells smaller than a pixel stay sharp");
 if(std::abs(remote.mean/close.mean-1)>.06f)throw std::runtime_error("The cover changes when its cells fade");
}
static void checkPlanet(){
 using namespace weatherfield;
 constexpr int side=44,systems=11,block=4,cells=side/block;
 constexpr float spacing=5500,tile=side*spacing,footprint=1500;
 std::vector<double> covers;
 double sum=0,square=0,blocks=0;
 int points=0,clear=0,averages=0;
 for(int a=-systems;a<=systems;a++)for(int b=-systems;b<=systems;b++){
   if(hypotf(a*tile,b*tile)>2600000)continue;
   double total=0,mean[cells][cells]={};
   for(int i=0;i<side;i++)for(int k=0;k<side;k++){
     float x=a*tile+(i-side*.5f+.5f)*spacing,z=b*tile+(k-side*.5f+.5f)*spacing;
     Column c=airMass(x,seaLevel(v(x,0,z)),z,footprint,Lattice{});
     float o=waterOpacity(columnDepth(c),1,1,waterScale(footprint));
     total+=o;square+=o*o;clear+=o<.12f;points++;
     mean[i/block][k/block]+=o/(block*block);
   }
   for(auto& row:mean)for(double m:row){blocks+=m*m;averages++;}
   sum+=total;covers.push_back(total/(side*side));
 }
 double mean=sum/points,share=double(clear)/points;
 double large=(blocks/averages-mean*mean)/(square/points-mean*mean);
 constexpr float regions[]={700000,1300000,1900000,2600000};
 double least=1e9,most=0;
 for(int ring=1;ring<4;ring++)for(int quarter=0;quarter<4;quarter++){
   double within=0;int n=0;size_t at=0;
   for(int a=-systems;a<=systems;a++)for(int b=-systems;b<=systems;b++){
     float r=hypotf(a*tile,b*tile);
     if(r>2600000)continue;
     double value=covers[at++];
     if(r<=regions[ring-1]||r>regions[ring]||(a>0)+2*(b>0)!=quarter)continue;
     within+=value;n++;
   }
   least=std::min(least,within/n);most=std::max(most,within/n);
 }
 std::cout<<"Planet from orbit, mean cover "<<mean<<", clear share "<<share<<", regions from "<<least<<" to "<<most
          <<", variance in systems wider than 22 km "<<large<<"\n";
 if(share<.62||share>.85)throw std::runtime_error("Clouds hide the city from orbit, or are missing");
 if(least<.3*mean||most>2.2*mean)throw std::runtime_error("The weather ends in a patch on the planet");
 if(large<.6)throw std::runtime_error("From orbit the clouds are lumps instead of weather systems");
}

static float carried(const std::vector<weatherfield::Settled>& landing,float x,float z,float footprint,bool aware){
 using namespace weatherfield;
 V q=v(x,4450,z);
 Column c=airMass(x,seaLevel(v(x,0,z)),z,footprint,Lattice{});
 if(!aware)return waterOpacity(columnDepth(c),1,1,waterScale(footprint));
 int i=int((x-x0)/(settledStride*pitch)),k=int((z-z0)/(settledStride*pitch));
 return waterOpacity(columnDepth(landed(c,landing[i*settledZ+k],footprint),opening(q)),1,1,waterScale(footprint));
}
static void checkArrival(){
 using namespace weatherfield;
 Column region={.61f,3890,4700,.4f};
 Settled dry={.31f,3700,4100,1};
 if(settling(orbitalFootprint)!=0||settling(landingFootprint)!=1)throw std::runtime_error("The landing weather misses its window");
 Column orbit=landed(region,dry,orbitalFootprint),ground=landed(region,dry,landingFootprint);
 if(orbit.moisture!=region.moisture||orbit.base!=region.base||orbit.limit!=region.limit||orbit.calm!=region.calm)
   throw std::runtime_error("The landing weather leaves a disc in the clouds from orbit");
 if(std::abs(ground.moisture-dry.moisture)>1e-6f||ground.calm!=0)throw std::runtime_error("The landing weather is missing on arrival");
}
static void checkHandoff(){
 using namespace weatherfield;
 constexpr int blocks=22,side=8;
 constexpr float footprint=330,spacing=400;
 SkyGrid grid;
 std::vector<Settled> landing(settledX*settledZ);
 landingWeather(landing.data());
 const Scale scale=scaleOf(footprint*1080,1080);
 auto difference=[&](bool aware){
   double square=0,worst=0;
   for(int a=0;a<blocks;a++)for(int b=0;b<blocks;b++){
     double gap=0;
     for(int i=0;i<side;i++)for(int k=0;k<side;k++){
       float x=((a-blocks/2)*side+i+.5f)*spacing,z=((b-blocks/2)*side+k+.5f)*spacing-3500;
       float depth=0;
       for(int j=0;j<ny;j++)depth+=dy*density(v(x,bottom+(j+.5f)*dy,z),0,0,grid,scale);
       gap+=(waterOpacity(depth,1,1,waterScale(footprint))-carried(landing,x,z,footprint,aware))/(side*side);
     }
     square+=gap*gap/(blocks*blocks);
     if(std::max(std::abs(a-blocks/2+.5),std::abs(b-blocks/2+.5))<2)worst=std::max(worst,std::abs(gap));
   }
   return std::pair<double,double>(std::sqrt(square),worst);
 };
 auto [overall,terminal]=difference(true);
 auto [before,uncovered]=difference(false);
 std::cout<<"Far map against the volume around the landing point, cover differs by "<<overall<<", over the terminal "<<terminal
          <<"; without the landing weather "<<before<<" and "<<uncovered<<"\n";
 if(overall>.17||terminal>.35)throw std::runtime_error("Clouds change when the volume takes over from the far map");
}

int main()try{
 namespace fs=std::filesystem;
 using namespace weatherfield;
 {
   constexpr int n=lattice;
   std::vector<unsigned char> map(n*n*n),second(map.size());
   eddies(map.data());eddies(second.data());
   if(map!=second)throw std::runtime_error("Cell field changed on restart");
   double seam[3]={},internal[3]={},total=0;
   for(int z=0;z<n;z++)for(int y=0;y<n;y++)for(int x=0;x<n;x++){
     int i=(z*n+y)*n+x;
     int a[3]={x,y,z},step[3]={1,n,n*n};
     total+=map[i];
     for(int k=0;k<3;k++){
       int offset=a[k]?step[k]:step[k]*(1-n);
       (a[k]?internal:seam)[k]+=std::abs(int(map[i])-map[i-offset]);
     }
   }
   double mean=total/(255.*map.size());
   std::cout<<"Sub-grid cloudlets, mean "<<mean<<", seam ratios";
   if(std::abs(mean-lobeMean)>.004)throw std::runtime_error("The shader removes another mean");
   if(mean<.23||mean>.66)throw std::runtime_error("Check erosion cell distribution");
   for(int k=0;k<3;k++){
     double r=seam[k]*(n-1)/internal[k];
     std::cout<<" "<<r;
     if(!(r>.8&&r<1.2))throw std::runtime_error("Cell seam");
   }
   std::cout<<"\n";
 }
 auto name="air-test-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
 auto root=fs::canonical("build")/name;
 if(!fs::create_directory(root)||!fs::create_directory(root/"build"))return 1;
 fs::current_path(root);
 std::vector<unsigned char> original(count),recovered(count);
 load(original.data());
 unsigned long long total=0;int filled=0;unsigned int digest=1;
 for(int i=0;i<nx;i++)for(int k=0;k<nz;k++){
   int amount=0;
   for(int j=0;j<ny;j++){
     unsigned char x=original[(i*ny+j)*nz+k];
     amount+=x;digest=(digest^x)*16777619u;
     if((!j||j==ny-1)&&x)throw std::runtime_error("Cloud cropped at volume edge");
   }
   total+=amount;if(amount>255)filled++;
 }
 double depth=total*dy/(255.*nx*nz),coverage=double(filled)/(nx*nz);
 std::cout<<"Equivalent depth "<<depth<<" m, coverage "<<coverage<<", digest "<<digest<<"\n";
 if(depth<20||depth>650||coverage<.11||coverage>.8)throw std::runtime_error("Unexpected coverage");
 checkBanks(original,total);
 checkRegion(original);
 checkTexture();
 checkPlanet();
 checkArrival();
 checkHandoff();
 load(recovered.data());
 if(recovered!=original)throw std::runtime_error("Cache reload changed the layer");
 fs::path file;
 for(auto& path:fs::directory_iterator("build")){
   if(path.path().extension()==".nvdb")file=path.path();
 }
 if(file.empty()||!fs::is_regular_file(file)||fs::is_symlink(file))return 1;
 fs::resize_file(file,0);
 load(recovered.data());
 if(recovered!=original)throw std::runtime_error("Interrupted grid changed the layer");
 {
   std::fstream f(file,std::ios::in|std::ios::out|std::ios::binary);
   char ch=0;
   f.get(ch);f.seekp(0);f.put(char(ch^0x7f));
   if(!f)return 1;
 }
 load(recovered.data());
 if(recovered!=original)throw std::runtime_error("Corrupted grid changed the layer");
 std::cout<<"Fresh load, reload, empty cache and damaged header reproduced the same grid\n";
 fs::remove(file.string()+".crc");fs::remove(file);fs::remove("build");fs::current_path(root.parent_path());fs::remove(root);
 return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
