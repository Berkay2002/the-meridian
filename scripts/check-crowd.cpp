#include "../src/world.h"
#include "../src/paving.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <algorithm>
#include <utility>
static void require(bool ok,const char* why){
 if(!ok)throw std::runtime_error(why);
}
#include "underworld-check.h"
#include "people-check.h"
static void checkBalance(){
 float rest=traders::scales(85).y,drop=0,lift=0,step=0;
 V shelf=traders::worktop(stand(5,1),1,3);
 Mesh previous;
 for(int k=86*96;k<=90*96;k++){
   float t=k/96.f;
   V pan=traders::scales(t);
   drop=fmaxf(drop,rest-pan.y);
   lift=fmaxf(lift,pan.y-rest);
   require(pan.y-.214f<shelf.y+.269f&&pan.y-.214f>shelf.y+.078f,"Unsupported pan stem");
   require(pan.y-.039f>shelf.y+.269f,"Weighing pan struck its base");
   Mesh current;
   traders::basket(current,t);
   require(!current.vertices.empty(),"Missing balance");
   if(!previous.vertices.empty()){
     require(current.vertices.size()==previous.vertices.size(),"Basket topology changed");
     for(size_t j=0;j<current.vertices.size();j++){
       V p=current.vertices[j],motion=p-previous.vertices[j];
       require(p.y>shelf.y&&p.y<shelf.y+.815f&&motion.x==0&&motion.z==0,"Scale escaped its guides");
       step=fmaxf(step,fabsf(motion.y));
     }
   }
   std::swap(previous,current);
 }
 printf("Counter travel %.3f m down, %.3f m up, %.4f m per quarter frame\n",drop,lift,step);
 require(drop>.048f&&lift>.017f&&step<.038f,"Check motion of scales");
}
static void continuity(){
 checkBalance();
 int fixtures=0,anchors=0;
 for(int course=0;course<13;course++)if(hasLights(course)){
   for(int row=0;row<2;row++){
     Mesh rig;
     pumping::festoons(rig,course,row);
     for(int k=-15;k<=15;k+=3){
       V hook=festoon(course,row,k);
       std::vector<std::pair<float,float>> spans;
       bool cable=false,cap=false,stem=false,body=false;
       for(size_t j=0;j<rig.faces.size();j++){
         auto face=rig.faces[j];
         V a=rig.vertices[j*3]-hook,b=rig.vertices[j*3+1]-hook,c=rig.vertices[j*3+2]-hook;
         auto distance=[](V p){return p.x*p.x+p.z*p.z;};
         if(face.mat==INK&&std::min({len(a),len(b),len(c)})<.001f&&
            std::max({len(a),len(b),len(c)})<.077f)cable=true;
         float radius=std::max({distance(a),distance(b),distance(c)});
         if(radius>.47f*.47f)continue;
         float low=std::min({a.y,b.y,c.y}),high=std::max({a.y,b.y,c.y});
         if(face.mat==FROSTED){
           require(fabsf(face.seed-((row?.5f:0)+.49f*lanternGrade(course,row,k)))<.00001f,
                   "Glass and light have different finishes");
           body=true;
         }
         if(face.mat==INK&&high<-.18f&&low>-.8f&&radius<.071f*.071f&&high-low>.41f)stem=true;
         if(face.mat==BRONZE&&low<-.81f)cap=true;
         if(face.mat==INK&&radius>.071f*.071f&&high>-.63f)continue;
         spans.push_back({low,high});
       }
       require(cable&&cap&&stem&&body,"Missing cable, stem, cap or glass");
       std::sort(spans.begin(),spans.end());
       float reached=-1.43f;
       for(auto a:spans)if(a.first<reached+.001f)reached=fmaxf(reached,a.second);
       require(reached>-.0005f,"Gap between the lantern body and support");
       ++fixtures;
     }
     for(int s:{-1,1}){
       V q=festoon(course,row,s*18);
       bool eye=false,bracket=false;
       for(size_t j=0;j<rig.faces.size();j++)for(int n=0;n<3;n++){
         V p=rig.vertices[3*j+n]-q;
         if(rig.faces[j].mat==INK&&len(p)<.001f)eye=true;
         if(rig.faces[j].mat==BASALT&&p.x*s>3.74f)bracket=true;
       }
       require(eye&&bracket,"Missing wall anchor");
       anchors++;
     }
   }
 }
 require(fixtures>200&&anchors>32,"Lantern courses missing");
 printf("%d lantern bodies supported, %d wall anchors\n",fixtures,anchors);
}
static void checkCounters(){
 auto cast=traders::cast();
 int vendors=0,buyers=0,fitted=0,faces=0,reply=0;
 float gap=100,edge=100,high=0,travel=0,clearance=100;
 Mesh m;
 for(const auto& a:cast){
   for(const auto& b:cast)if(a.id!=b.id)gap=fminf(gap,len(a.p-b.p));
   bool selling=a.role==traders::VENDOR;
   if(selling)vendors++;
   else buyers++;
   fitted+=a.size.fitted();
   faces+=a.size.nearFace();
   V axis=X*(a.p.x<0?-1.f:1.f);
   float counter=a.counterDistance;
   V last=rgb(0),start=rgb(0);
   size_t n=0,nn=0;
   float peak=0;
   for(int k=-78;k<=78;k++){
     float time=a.beat+k/48.f;
     traders::Resident r{m,a,time};
     if(selling){
       V c=r.world(r.action.object);
       if(k>-78)travel=fmaxf(travel,len(c-last));
       last=c;
       if(k==-78)start=c;
       peak=fmaxf(peak,len(c-start));
       float h=c.y-traders::counterTop;
       require(h>=-.00001f&&h<.27f,"Market props left the stage");
       if(k==-78||k==78||a.task==traders::POLISH)
         require(fabsf(h)<1.e-5f,"Goods floating at rest");
       if(h<.001f){
         float z=dot(a.p-c,axis)+traders::sellerMark;
         float radius=(a.task==traders::POLISH?.041f:.04f)*a.h;
         edge=fminf(edge,fminf(z-traders::innerEdge,1.364f-z)-radius);
       }
     }
     if(k%(selling?4:13)!=0)continue;
     m.faces.clear();m.vertices.clear();m.smoothing.clear();m.portraits.clear();
     r.perform();
     if(!n){n=m.faces.size();nn=m.smoothing.size();}
     require(n&&n==m.faces.size()&&nn==m.smoothing.size(),"A stallholder changed topology during exposure");
     require(m.portraits.size()==size_t(a.size.nearFace()),"Cast changed face resolution");
     if(!m.portraits.empty())require(m.portraits[0].identity==a.id,"Mixed up faces in the market");
     float low=100,shoulder=0;
     for(V point:m.vertices){
       require(std::isfinite(point.x+point.y+point.z),"Invalid market cast");
       low=fminf(low,point.y);high=fmaxf(high,point.y);
       float q=dot(a.p-point,axis)+counter;
       if(point.y>traders::counterTop-.14f&&point.y<traders::counterTop-.0001f)
         clearance=fminf(clearance,selling?traders::innerEdge-q:q-traders::outerEdge);
       if(!selling&&point.y>1.17f)shoulder=fmaxf(shoulder,dot(point-a.p,axis));
     }
     require(fabsf(low-a.p.y)<.00001f,"Customer or seller lifted off the floor");
     if(!selling&&k==13&&shoulder>.34f)reply++;
   }
   if(selling)require(peak>.126f,"Frozen vendor");
 }
 printf("Counter cast %d sellers and %d customers, %d fitted, %d close, %d responses. Minimum spacing %.3f m, counter margin %.4f, prop edge %.4f, peak step %.4f, height %.3f\n",vendors,buyers,fitted,faces,reply,gap,clearance,edge,travel,high);
 require(vendors==32&&buyers>=128&&fitted>=80&&faces>=20&&reply>=80,"Inactive market");
 require(gap>.63f&&clearance>=-.0001f&&edge>.012f&&travel<.032f&&high<2.10f,"Unsafe counter motion");
}
static void footing(){
 float peak=0;
 for(int leg:{-1,1}){
   float reference=0;
   for(int k=0;k<=60;k++){
     Mesh sample;
     float height=1.81f,phase=(leg>0?PI:0)+(k-30)*.049f;
     V p=Z*(phase*height/7.84f);
     wardrobe::person(sample,p,height,0,85,phase,1,86+phase*.18f);
     int hit=0;float z=0;
     for(size_t i=0;i<sample.vertices.size();i++){
       V a=sample.vertices[i];
       require(std::isfinite(a.x+a.y+a.z)&&a.y>=-.00001f,"Ground penetration");
       if(a.y<.00001f&&a.x*leg>0&&sample.faces[i/3].mat==BOOT){
         z+=a.z;++hit;
       }
     }
     require(hit>0,"Sole lost contact in stance");
     if(!k)reference=z/hit;
     peak=fmaxf(peak,fabsf(reference-z/hit));
   }
 }
 require(peak<.0001f,"Planted foot slides on a straight path");
 printf("Maximum straight walk stance drift %.6f m\n",peak);
}
int main()try{
 underworld::check();
 continuity();
 footing();
 checkCounters();
 MarketCrowd full;
 int contacts=0,wet=0,dry=0;
 int lastSide[MarketCrowd::count]={};
 full.contacts([&](double t,int i,int side,V heel,float speed,float height){
   require(t>74&&t<=110&&speed>0,"Invalid heel-strike event");
   double at=(t-74)*full.hz;
   int k=std::min(int(at),full.steps-1);
   auto a=full.samples[k][i],b=full.samples[k+1][i];
   V q=mix(a.p,b.p,float(at-k)),vel=mix(a.velocity,b.velocity,float(at-k));
   float phase=mix(a.walk,b.walk,float(at-k))*7.84f/height;
   float wetness=waterLevel(heel);
   require(wetness>=0&&wetness<=1,"Invalid moisture under boot");
   if(wetness>.75f)wet++;
   if(wetness<.18f)dry++;
   require(lastSide[i]!=side,"Consecutive contacts from the same foot");
   lastSide[i]=side;
   Mesh sample;
   wardrobe::person(sample,q,height,atan2f(vel.x,vel.z),U(i+1),phase,
                    ease(.03f,.59f,len(vel)),float(t));
   float nearest=100;
   for(size_t j=0;j<sample.vertices.size();j++){
     V p=sample.vertices[j];
     if(sample.faces[j/3].mat!=BOOT||p.y>.0001f)continue;
     nearest=fminf(nearest,len(p-heel));
   }
   require(fabsf(nearest-height*.034f)<.001f,"Sound and boot are separated");
   contacts++;
 });
 require(contacts>10000&&wet>100&&dry>100,"Missing market contacts");
 printf("%d heel contacts, %d wet and %d dry\n",contacts,wet,dry);
 people::check(full);
 float closest=100,maxDisplacement=0;
 for(int i=83*48;i<=100*48;i++){
   float at=(i-74*48)/4.f;
   int k=int(at);
   std::array<V,MarketCrowd::count> pos;
   for(int j=0;j<full.count;j++){
     auto a=full.samples[k][j],b=full.samples[k+1][j];
     V q=mix(a.p,b.p,at-k);
     require(std::isfinite(q.x+q.y+q.z)&&fabsf(q.x)<6,"Out of bounds");
     pos[j]=q;
     maxDisplacement=fmaxf(maxDisplacement,len(a.p-b.p)*.25f);
     for(int l=0;l<j;l++)closest=fminf(closest,len(pos[l]-q));
   }
 }
 printf("Minimum centre distance %.4f m, maximum half-frame move %.4f m\n",closest,maxDisplacement);
 require(closest>.47f,"Pedestrian overlap");
 require(maxDisplacement<.075f,"Abrupt movement");
 Mesh lead,forward,restart,close;
 full.emit(lead,84);
 full.emit(forward,91.25f);
 full.emit(close,91.25f+1.f/48);
 MarketCrowd resumed;
 resumed.emit(restart,91.25f);
 require(forward.vertices.size()==restart.vertices.size()&&forward.vertices.size()==close.vertices.size()&&
         forward.vertices.size()==lead.vertices.size(),
         "Motion topology changed");
 require(!memcmp(forward.vertices.data(),restart.vertices.data(),forward.vertices.size()*sizeof(V)),
         "Vertex mismatch after restart");
 require(!memcmp(forward.faces.data(),restart.faces.data(),forward.faces.size()*sizeof(Face)),
         "Material mismatch after restart");
 for(size_t i=0;i<forward.faces.size();i++){
   auto a=forward.faces[i],b=close.faces[i];
   require(a.mat==b.mat&&a.seed==b.seed,"Unstable wardrobe");
 }
 printf("Restart reproduced %zu triangles. Stable clothing over exposure.\n",forward.faces.size());
 Mesh previous,current;
 float clearance=100,step=0;
 for(int i=83*48;i<=100*48;i++){
   current.vertices.clear();current.faces.clear();current.smoothing.clear();
   bazaar(current,false,i/48.f);
   require(!current.vertices.empty(),"Missing canopies");
   if(!previous.vertices.empty()){
     require(current.vertices.size()==previous.vertices.size(),"Canopy topology changed");
     for(size_t j=0;j<current.vertices.size();j++){
       V p=current.vertices[j];
       require(std::isfinite(p.x+p.y+p.z),"Invalid awning geometry");
       clearance=fminf(clearance,p.y);
       step=fmaxf(step,len(p-previous.vertices[j]));
     }
   }
   std::swap(previous,current);
 }
 printf("Minimum cloth height %.3f m, peak half-frame move %.4f m\n",clearance,step);
 require(clearance>2.05f&&step>0&&step<.045f,"Check awning clearance or movement");
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
