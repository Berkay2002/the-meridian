#include "../src/world.h"
#include <cstdio>
#include <stdexcept>
#include <array>
static void require(bool test,const char* why){if(!test)throw std::runtime_error(why);}
static float nearest(V a,V b){
 V d=b-a;
 float x=sat(-dot(a,d)/fmaxf(dot(d,d),1.e-8f));
 return len(a+d*x);
}
static void inspectLiner(const Mesh& ship){
 float lamps[2]={},glow[3]={1e6f,1e6f,1e6f},roof=0,bow=0,stern=0;
 for(size_t i=0;i<ship.faces.size();i++){
   const Face& f=ship.faces[i];
   V a=ship.vertices[3*i],b=ship.vertices[3*i+1],c=ship.vertices[3*i+2],centre=(a+b+c)/3.f;
   float edge=fmaxf(len(a-b),fmaxf(len(b-c),len(c-a)));
   if(f.mat==PORT_NAV&&f.seed<.4f){
     bool port=centre.z>0;
     require(port==(f.seed<.2f),"Side lamp in the wrong colour");
     lamps[port]=fmaxf(lamps[port],edge);
   }
   if(f.mat==PORT_MOTOR)for(int s=0;s<3;s++)glow[s]=fminf(glow[s],len(centre-nightliner::engine(s-1)));
   if(f.mat==PORT_TILE&&fabsf(centre.x)<4)roof=fmaxf(roof,centre.y);
   bow=fminf(bow,centre.x);stern=fmaxf(stern,centre.x);
 }
 float decks=nightliner::sheer(0)+nightliner::firstDeck+(nightliner::decks-1)*nightliner::storey+nightliner::pane;
 printf("Liner %.0f m long, top row of windows %.1f m under the roof, side lamps %.2f and %.2f m, engine glow %.2f, %.2f and %.2f m from the sound\n",
        stern-bow,roof-decks,lamps[0],lamps[1],glow[0],glow[1],glow[2]);
 require(stern-bow>290&&roof>decks+.5f,"The decks do not fit under the roof of the liner");
 require(fminf(lamps[0],lamps[1])>1.2f,"Side lamps thinner than a pixel");
 require(fmaxf(glow[0],fmaxf(glow[1],glow[2]))<6,"Engines moved away from their sound");
}
static void inspectStage(const Mesh& ship,const Mesh& crown,float terminal){
 int run=0,best=0,first=0;
 float widest=0,drift=0,margin=1e6f;
 auto screen=[](Cam c,V p){
   V d=p-c.o;float depth=dot(d,c.f);
   return v(960+960*dot(d,c.r)/dot(c.r,c.r)/depth,540-540*dot(d,c.u)/dot(c.u,c.u)/depth,depth);
 };
 float last=0;
 for(int frame=3190;frame<=3310;frame++){
   float t=(frame-576)/24.f;
   Cam lens=view(t);
   port::Pose k=port::pose(0,t,terminal);
   require(k.scale==1,"The liner is drawn in metres");
   V lo=rgb(1e6f),hi=rgb(-1e6f);
   for(V p:ship.vertices){
     V q=screen(lens,k.point(p));
     lo=v(fminf(lo.x,q.x),fminf(lo.y,q.y),0);hi=v(fmaxf(hi.x,q.x),fmaxf(hi.y,q.y),0);
   }
   bool whole=lo.x>0&&hi.x<1920&&lo.y>0&&hi.y<1080&&hi.x-lo.x>=600&&hi.x-lo.x<=900;
   if(whole){
     float arch=1920;
     for(V p:crown.vertices){
       V q=screen(lens,p+Z*terminal);
       if(q.y>lo.y&&q.y<hi.y)arch=fminf(arch,q.x);
     }
     margin=fminf(margin,arch-hi.x);
     widest=fmaxf(widest,hi.x-lo.x);
     if(run)drift=fmaxf(drift,fabsf(hi.x-last));
   }
   last=hi.x;
   run=whole?run+1:0;
   if(run>best){best=run;first=frame-run+1;}
 }
 printf("Liner whole in the picture for %d frames from %d, up to %.0f px wide, %.1f px from the crown, at most %.2f px a frame sideways\n",
        best,first,widest,margin,drift);
 require(best>=40&&margin>0&&drift<4,"The liner has no clear stage beside the crown");
}
int main()try{
 std::array<float,4> radii{};
 for(int i=0;i<4;i++){
   const Mesh& mesh=port::asset(i);
   require(mesh.faces.size()>800,"Incomplete ship");
   for(auto f:mesh.faces){
     require(f.mat>=PORT_TILE&&f.mat<=PORT_NAV&&f.seed>=0&&f.seed<1,"Finish or ID invalid");
     require(std::isfinite(f.normal.x)&&len(f.normal)>.99f,"Invalid panel");
   }
   for(V p:mesh.vertices)radii[i]=fmaxf(radii[i],len(p));
   printf("Service class %d, %zu triangles, bounding radius %.1f\n",i,mesh.faces.size(),radii[i]);
 }
 inspectLiner(port::asset(port::Nightliner));
 Mesh upper;crown::build(upper,rgb(0));
 size_t panes=0;
 for(const Face& f:upper.faces){
   require(std::isfinite(f.normal.x)&&len(f.normal)>.99f,"Zero-area roof panel");
   require(f.mat==BEACON||(f.mat>=CROWN_GLASS&&f.mat<=CROWN_BAFFLE),"Unexpected roof finish");
   if(f.mat==CROWN_GLASS){
     ++panes;
     require(f.seed>=1&&f.seed<9&&fabsf(f.normal.y)<.8f,"Glazing on a roof or soffit");
   }
 }
 require(panes>9000,"Missing curtain wall");
 for(int id=1;id<=4;id++)for(int j=0;j<=crown::courses;j++){
   float y=crown::level(id,j);
   require(len(crown::section(id,y)-crown::axis(id,y))<.003f,"Frame and window axes diverged");
 }
 printf("Suspended observatory %zu triangles including %zu glazed panels.\n",upper.faces.size(),panes);
 inspectStage(port::asset(port::Nightliner),upper,liftZ()+1900);
 Mesh hall;
 skyport::build(hall,rgb(0));
 size_t foyer=0;
 float maxReach=0;
 for(const auto& f:hall.faces){
   require(len(f.normal)>.99f&&std::isfinite(f.normal.x),"Bad arcade surface");
   require(f.mat==BEACON||(f.mat>=CROWN_STONE&&f.mat<=CROWN_BAFFLE),"Unexpected gate finish");
   if(f.mat==CROWN_ARCADE)++foyer;
 }
 for(V p:hall.vertices){
   require(std::isfinite(p.x+p.y+p.z),"Invalid exchange vertex");
   require(p.y>2240&&p.y<3600,"Skyport entered a flight level");
   maxReach=fmaxf(maxReach,hypotf(p.x,p.z));
 }
 require(foyer>1000&&maxReach<700,"Check concourse enclosure and setbacks");
 printf("Exchange %zu triangles including %zu glazed. Outermost berth %.2f m.\n",hall.faces.size(),foyer,maxReach);
 Mesh levels;
 colonnade::build(levels,rgb(0));
 size_t living=0;
 for(const auto& f:levels.faces){
   require(len(f.normal)>.99f&&std::isfinite(f.normal.x),"Invalid upper tier normal");
   require(f.mat>=CROWN_STONE&&f.mat<=CROWN_BAFFLE,"Unexpected upper tier finish");
   if(f.mat==CROWN_SUITE)++living;
 }
 for(V p:levels.vertices){
   require(std::isfinite(p.x+p.y+p.z),"Invalid upper tier vertex");
   require(p.y>3275&&p.y<5035,"Upper tiers outside supporting levels");
   require(hypotf(p.x,p.z)<colonnade::radius(p.y)+60,"Overhanging tier exceeds limit");
 }
 require(living==288+24*colonnade::bays,"Missing curtain wall or shaft bays");
 for(int k=0;k<144;k++){
   V bottom=levels.vertices[6*k],top=levels.vertices[6*k+1];
   V seam=levels.vertices[6*k+4],next=levels.vertices[6*((k+1)%144)];
   require(bottom.y==colonnade::base&&top.y==colonnade::top,"Gap between the exchange and crown");
   require(len(seam-next)<.001f,"Split in the upper drum");
 }
 printf("Upper tiers %zu triangles including %zu glazed.\n",levels.faces.size(),living);

 Mesh landmark;meridian(landmark,rgb(0));
 float outer=0;
 for(V p:landmark.vertices)outer=fmaxf(outer,hypotf(p.x,p.z));
 float terminal=liftZ()+1900;
 std::array<port::Pose,port::services> a,b;
 float pier=1e6f,lens=1e6f,pair=1e6f,dt=0,altitude=1e6f;
 int first=0,second=0;
 Cam prev{};
 for(int k=0;k<=144*48;k++){
   float t=k/48.f;Cam c=view(t);
   for(int i=0;i<port::services;i++){
     b[i]=port::pose(i,t,terminal);
     auto p=b[i];
     float extent=radii[p.model]*p.scale;
     V q=p.frame.o;
     require(fabsf(dot(cross(p.frame.r,p.frame.u),p.frame.f)-1)<1.e-5f,"Bank is not orthonormal");
     altitude=fminf(altitude,q.y-extent);
     if(!k)continue;
     auto flat=[=](V q){return v(q.x,0,q.z-terminal);};
     V old=a[i].frame.o;
     pier=fminf(pier,nearest(flat(old),flat(q))-outer-extent);
     lens=fminf(lens,nearest(old-prev.o,q-c.o)-extent);
     for(int j=0;j<i;j++){
       float separation=nearest(old-a[j].frame.o,q-b[j].frame.o)-radii[b[j].model]*b[j].scale-extent;
       if(separation<pair){pair=separation;first=i;second=j;dt=t;}
     }
     if(i==0&&t>108&&t<119){
       auto screen=[&](Cam cam,V at){
         V point=at-cam.o;
         return 960*dot(point,cam.r)/(dot(cam.r,cam.r)*dot(point,cam.f));
       };
       float l=screen(c,p.point(v(-157,16,0))),r=screen(c,p.point(nightliner::engine(0)));
       if(l>960||r<-960)continue;
       float dx=2*(screen(c,q)-screen(prev,old));
       if(t>109.5f&&t<116.9f)require(dx<0,"Liner changed direction");
     }
   }
   prev=c;a=b;
 }
 printf("Pier radius %.2f m. Minimum clearance to pier %.2f, camera %.2f m. Lowest altitude %.2f m.\n",
         outer,pier,lens,altitude);
 printf("Minimum pair clearance %.2f m on services %d and %d at %.3f s\n",pair,first,second,dt);
 require(pier>0&&lens>0&&pair>0&&altitude>4300,"Airspace conflict");
 return 0;
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
