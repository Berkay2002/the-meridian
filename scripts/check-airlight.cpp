#include "../src/airlight.h"
#include "../src/cloud.h"
#include "../camera/film.h"
#include "../src/satellite.h"
#include "../src/orbit_track.h"
#include <cstdio>
#include <algorithm>
#include <cmath>

static double integrate(double h,double mu,double scale){
 const double radius=R+h;
 const double maxHeight=32*scale;
 const double along=mu*radius;
 const double stop=std::sqrt(along*along+maxHeight*(2*radius+maxHeight))-along;
 constexpr int n=4096;
 double total=0;
 for(int k=0;k<=n;k++){
   double t=stop*k/n;
   double z=std::sqrt(radius*radius+t*(2*along+t))-R;
   total+=std::exp(-z/scale)*((!k||k==n)?1:(k%2?4:2));
 }
 return stop*total/(3*n*scale);
}
static bool climbWindow(const char*name,float(*share)(float),int first,int last,float direction){
 auto weight=[share](int frame){
    return share(float(shot::camera(frame/24.).y));
 };
 float previous=weight(first),largest=0;
 int middle=0;
 for(int f=first+1;f<=last;f++){
   float current=weight(f);
   if(!std::isfinite(current)||current<0||current>1)return false;
   float step=direction*(current-previous);
   if(step<-.00001f)return false;
   largest=fmaxf(largest,step);
   middle+=current>.1f&&current<.9f;
   previous=current;
 }
 printf("%s %d to %d, largest weight step %.5f, 10 to 90 percent %.3f seconds\n",
        name,first,last,largest,middle/24.);
 return largest<.01f&&middle>=4*24&&direction*(previous-weight(first))>.999f;
}
static bool bankWindow(int first,int last,float direction,float lower){
 float largest=0,previous=0;
 int middle=0;
 for(int f=first;f<=last;f++){
   auto p=shot::camera(f/24.);
   double slope=tan(p.vfov*PI/360);
   double angle=atan(lower*slope)-p.pitch*PI/180;
   float span=float(2*slope*(p.y-4450)/std::max(.03,sin(angle)));
   float w=weatherfield::bankWeight(span);
   if(!std::isfinite(w)||w<0||w>1)return false;
   if(f!=first){
     if((previous-w)*direction<-.00001f)return false;
     largest=fmaxf(largest,fabsf(w-previous));
   }else if(w!=(direction>0?1:0))return false;
   middle+=w>.1f&&w<.9f;
   previous=w;
 }
 printf("Distant banks %d to %d, largest weight step %.5f, 10 to 90 percent %.3f seconds\n",
        first,last,largest,middle/24.);
 return largest<.026f&&middle>=2*24&&previous==(direction>0?0:1);
}

static bool sheetWindow(int first,int last,float direction,float lower){
 float largest=0,previous=0;
 int middle=0;
 for(int f=first;f<=last;f++){
   auto p=shot::camera(f/24.);
   float slope=float(tan(p.vfov*PI/360)),pitch=float(p.pitch*PI/180);
   V eye=v(float(p.x),float(p.y),float(p.z));
   V ray=unit(v(0,sinf(pitch)-lower*slope*cosf(pitch),cosf(pitch)+lower*slope*sinf(pitch)));
   float w=weatherfield::volumeWeight(2*slope*weatherfield::slantCentre(eye,ray)/1080);
   if(!std::isfinite(w)||w<0||w>1)return false;
   if(f!=first){
     if((w-previous)*direction<-.00001f)return false;
     largest=fmaxf(largest,fabsf(w-previous));
   }else if(w!=(direction>0?0:1))return false;
   middle+=w>.05f&&w<.95f;
   previous=w;
 }
 printf("Distant sheet %d to %d, largest weight step %.5f, 5 to 95 percent %.3f seconds\n",
        first,last,largest,middle/24.);
 return largest<.12f&&middle>=12&&previous==(direction>0?1:0);
}
static bool landingWindow(int open,int landed,int away){
 auto share=[](int frame){
   auto p=shot::film(shot::moment(frame));
   V eye=v(float(p.x),float(p.y),float(p.z));
   float distance=len(v(16000,4400,-27000)-eye);
   return weatherfield::settling(float(2*distance*tan(p.vfov*PI/360)/1080));
 };
 float largest=0,previous=share(open);
 if(previous!=0||share(away)!=0)return false;
 for(int f=open+1;f<=landed;f++){
   float w=share(f);
   if(w<previous-.00001f)return false;
   largest=fmaxf(largest,w-previous);
   previous=w;
 }
 printf("Landing weather %d to %d, largest weight step %.5f, gone again by %d\n",open,landed,largest,away);
 return largest<.015f&&previous==1;
}
static bool featherWindow(int before,int soft,int after){
 auto share=[](int frame){return weatherfield::featherView(float(shot::film(shot::moment(frame)).y));};
 float largest=0;
 for(int f=before+1;f<=after;f++){
   float step=share(f)-share(f-1);
   if((f<=soft?step:-step)<-.00001f)return false;
   largest=fmaxf(largest,fabsf(step));
 }
 for(int f=after;f<4032;f++)if(share(f)!=0)return false;
 printf("Feathered clouds %d to %d, largest weight step %.5f\n",before,after,largest);
 return share(before)==0&&share(soft)==1&&largest<.095f;
}
static bool viewWindow(const char*name,float(*share)(float),int first,int last,float direction){
 float previous=share(float(shot::camera(first/24.).y)),start=previous,largest=0;
 int middle=0;
 for(int f=first+1;f<=last;f++){
   float w=share(float(shot::camera(f/24.).y));
   if((w-previous)*direction<-.00001f)return false;
   largest=fmaxf(largest,fabsf(w-previous));
   middle+=w>.05f&&w<.95f;
   previous=w;
 }
 printf("%s %d to %d, largest weight step %.5f, 5 to 95 percent %.3f seconds\n",name,first,last,largest,middle/24.);
 return largest<.035f&&middle>=30&&direction*(previous-start)>.999f;
}

static bool windowScatter(){
 using namespace airlight;
 float seam=0;
 double surface=0,limb=0,high=0;
 constexpr int samples=256;
 for(int k=0;k<samples;k++){
   float turn=2*PI*k/samples;
   V up=v(sinf(turn),cosf(turn),0);
   V eye=up*R-v(0,R,0);
   V sky=unit(up*(-.43f)+v(0,0,.91f));
   V ray=v(0,0,1);
   V a=shade(rgb(0),eye+up*2.7e6f,-up,2.7e6f,sky);
   V b=shade(rgb(0),eye-ray*4.e6f,ray,4.e6f,sky);
   V c=shade(rgb(0),eye-ray*4.e6f+up*42000,ray,8.e6f,sky);
   if(!std::isfinite(a.x+b.y+c.z)||a.x<0||b.x>.04f||b.z>.034f)return false;
   surface+=a.x;
   limb+=b.x;
   high+=c.x;
   V ground=survey::flatten((k-128)*power::spacing,((k%59)-30.237f)*power::spacing);
   V left=power::upward(ground-v(2,0,0),-.27f);
   V right=power::upward(ground+v(2,0,0),-.27f);
   seam=fmaxf(seam,len(left-right));
   V former=rgb(0);
   for(int j=0;j<=60;j++){
     V next=power::upward(ground,.07f-.002f*j);
     if(next.x<former.x||next.y<former.y||next.z<former.z)return false;
     if(!j&&len(next)!=0)return false;
     former=next;
   }
 }
 surface/=samples;limb/=samples;high/=samples;
 printf("Night red channel, surface %.6f limb %.6f at 42 km %.6f, largest boundary change %.7f\n",surface,limb,high,seam);
 return surface<.0017&&limb>.008&&limb<.03&&high<.0005&&seam<.00005f;
}

static bool shadowIntegral(){
 using namespace weatherfield;
 constexpr int samples=4096;
 float largest=0;
 for(int k=0;k<=13;k++)for(int j=0;j<=9;j++){
   float cosine=k/13.f,transmission=j/9.f;
   float energy=shadowLoss(cosine,transmission,1,1);
   int counts[3]={};
   for(int i=0;i<samples;i++){
     float s=shadowSample(cosine,transmission,(i+.5f)/samples);
     if(s!=0&&s!=1&&s!=-1)return false;
     counts[int(s)+1]++;
   }
   for(int mask=0;mask<8;mask++){
     float exact=shadowLoss(cosine,transmission,mask&1,.5f*((mask>>1&1)+(mask>>2&1)));
     int hits=(mask&1?counts[1]:0)+(mask&2?counts[0]:0)+(mask&4?counts[2]:0);
     largest=fmaxf(largest,fabsf(exact-energy*hits/samples));
   }
 }
 printf("Solar and sky sampling, largest loss error %.6f\n",largest);
 return largest<.00028f;
}

static bool penumbra(){
 using namespace weatherfield;
 V sun=unit(v(-.14f,.181f,.98f));
 V horizontal=unit(cross(sun,Y));
 float reach=1740;
 float gradient=0,previous=0;
 int spread=0;
 for(int k=-44;k<=44;k++){
   float x=k*10.f;
   double loss=0;
   for(int j=0;j<4096;j++){
     float phase=2*PI*rnd(j);
     float radius=sqrtf(rnd(j+5593));
     V direction=skyOffset(sun,horizontal,.49f,phase,radius);
     if(direction.y>=sun.y||direction.y<=-sun.y)return false;
     float a=reach*dot(direction,horizontal);
     float extended=.5f*((x+a>0)+(x-a>0));
     float direct=x+reach*.013f*radius*cosf(phase)>0?1.f:0.f;
     loss+=shadowLoss(.49f,.65f,direct,extended);
   }
   float current=float(loss/4096);
   if(current<previous-.0001f)return false;
   gradient=fmaxf(gradient,current-previous);
   if(current>.064f&&current<.575f)spread+=10;
   previous=current;
 }
 printf("Cross-sun cloud shadow. Transition %d m, peak loss per 10 m %.4f, full loss %.4f\n",spread,gradient,previous);
 for(int j=0;j<=100;j++){
   float cosine=j*.01f;
   if(shadowLoss(cosine,1,1,1)>.94f||shadowLoss(cosine,0,0,0)!=0)return false;
 }
 return spread>390&&gradient<.066f&&previous>.56f&&previous<.72f;
}

int main(){
 if(!bankWindow(515,770,1,0)||!bankWindow(2832,3192,-1,.72f))return 10;
 if(!sheetWindow(470,570,1,0)||!sheetWindow(3060,3230,-1,.4f))return 12;
 if(!landingWindow(264,518,3850))return 16;
 if(!viewWindow("Orbital light",weatherfield::orbitalView,440,560,-1)||!viewWindow("Orbital light",weatherfield::orbitalView,3100,3330,1))return 13;
 if(!viewWindow("Glow at the terminator",weatherfield::upperView,3080,3230,1))return 15;
 if(!viewWindow("Evening clouds",weatherfield::eveningView,3000,3140,1)||!viewWindow("Evening clouds",weatherfield::eveningView,3190,3254,-1))return 17;
 if(!featherWindow(3708,3772,3810))return 18;
 if(!windowScatter())return 11;
 if(!shadowIntegral()||!penumbra())return 9;
 if(!climbWindow("Weather",weatherfield::aerialWeight,432,800,1)||!climbWindow("Weather",weatherfield::aerialWeight,2904,3300,-1))return 8;
 if(!climbWindow("Sky to space",airlight::darkness,520,780,-1)||!climbWindow("Sky to space",airlight::darkness,2900,3200,1))return 14;
 double worst=0;
 for(float scale:{8050.f,2410.f})for(float h:{0.f,1000.f,17000.f,54000.f,91000.f})
 for(int k=0;k<=100;k++){
   float mu=k*.01f;
   double exact=integrate(h,mu,scale);
   double value=airlight::column(h,mu,scale);
   if(!std::isfinite(value)||value<0)return 1;
   worst=std::max(worst,std::abs(value/exact-1));
 }
 printf("1010 optical columns, max relative error %.6g\n",worst);
 if(worst>.0015)return 2;
 V gas=rgb(.01f),sun=unit(X+Y);
 for(float t:{0.f,10000.f,300000.f}){
    if(len(airlight::shade(gas,Y*500000,-Y,t,sun)-gas)>1e-6f)return 3;
 }
 if(len(airlight::shade(gas,Y*500000,-Y,500000,sun)-gas)<.001f)return 4;
 for(int id:{0,1}){
    Mesh m;
    int n=id?476:176;
    const V centre=satelliteCentre(id);
    satellite::Moon(centre,id).build(m,n);
    if(m.faces.size()!=4*n*(n-1)||m.vertices.size()!=m.faces.size()*3)return 5;
    float least=1,most=0,lo=1,hi=0;
    for(size_t i=0;i<m.faces.size();++i){
       auto f=m.faces[i];
       V a=m.vertices[3*i]-centre;
       float facing=dot(unit(a),f.normal);
       float rel=len(a)/(id?3465800.f:712000.f);
       if(!std::isfinite(facing+rel+f.seed)||int(f.seed)!=id||f.mat!=MOON||
          (f.seed-id)>.75001f||fabsf(len(f.normal)-1)>1.e-5f)return 6;
       least=fminf(least,facing);most=fmaxf(most,facing);
       lo=fminf(lo,rel);hi=fmaxf(hi,rel);
    }
    printf("satellite %d: %zu triangles, outward dot %.4f..%.4f, relative radius %.4f..%.4f\n",id,m.faces.size(),least,most,lo,hi);
    if(least<=0||hi-lo<(id?.015f:.2f)||lo<.67f||hi>1.3f)return 7;
 }
}
