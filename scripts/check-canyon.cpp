#include "lettering.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <stdexcept>

namespace {
constexpr float inner=43.6f,resolvable=2000;
constexpr size_t budget=6300000;
void require(bool pass,const char* why){if(!pass)throw std::runtime_error(why);}

void layouts(){
 for(U k=0;k<200000;k++){
   U a=hash32(k),b=hash32(k+91777);
   canyon::Lattice g{a&7,a>>3&31,a>>8&7,a>>11&31,a>>16&7,a>>19&3,a>>21&7};
   canyon::Lattice h=canyon::lattice(canyon::pack(g));
   require(g.storey==h.storey&&g.lift==h.lift&&g.bay==h.bay&&g.shift==h.shift&&g.use==h.use&&g.hue==h.hue&&g.level==h.level,"A room code changes when it is read back");
   canyon::Skin s{b&7,b>>3&31,b>>8&7,b>>11&31,b>>16&31,b>>21&7},t=canyon::skin(canyon::pack(s));
   require(s.storey==t.storey&&s.lift==t.lift&&s.palette==t.palette&&s.tone==t.tone&&s.grain==t.grain&&s.wet==t.wet,"A wall code changes when it is read back");
   canyon::Sign w{a&7,a>>3&31,a>>8&7,a>>11&31,a>>16&7,a>>19&31},x=canyon::sign(canyon::pack(w));
   require(w.size==x.size&&w.lift==x.lift&&w.manner==x.manner&&w.shift==x.shift&&w.hue==x.hue&&w.key==x.key,"A sign code changes when it is read back");
 }
}
void alignment(){
 Mesh m;float worst=0,turned=0;
 for(int trial=0;trial<4000;trial++){
   Dice d{hash32(U(trial)+5501)};
   int side=trial%2?1:-1;
   V lane=X*float(-side),out=trial%4<2?lane:-Z,run=trial%4<2?Z:X*float(side);
   if(trial%3==0){V q=(run+out)*.70710678f;out=(out-run)*.70710678f;run=q;}
   bool world=trial%3!=0;
   V corner=X*(side*(44+45*d()))+Z*(3600*d()-3100);
   canyon::Kit k{m,side,d,!world?corner:trial%4<2?X*corner.x:Z*corner.z,run,out};
   float a=world?(trial%4<2?corner.z:fabsf(corner.x)):20*d(),y=1164+430*d();
   canyon::Grid g=k.grid(a,a+9+40*d(),y,y+20+30*d(),U(d.choose(7)),U(d.choose(8)));
   canyon::Lattice code=canyon::lattice(k.rooms(g,0,0,0));
   for(int i:{0,g.n}){
     float c=canyon::column(k.at(g.line(i),g.floor(1)),out,code),f=canyon::floors(k.at(0,g.floor(1)),code);
     float error=fmaxf(fabsf(c-roundf(c))*g.w,fabsf(f-roundf(f))*g.h);
     if(world)worst=fmaxf(worst,error);else turned=fmaxf(turned,error/g.w);
   }
 }
 printf("Rooms and mullions agree within %.1f mm on walls, %.2f%% of a bay on turned bays\n",worst*1000,turned*100);
 require(worst<.004f&&turned<.017f,"Painted rooms drift away from their windows");
}
void culling(){
 Mesh m;canyon::Kit kits[]={{m,-1,Dice{1},rgb(0),Z,X},{m,1,Dice{1},rgb(0),Z,-X}};
 const float q=.70710678f;
 std::vector<V> normals={X,-X,Z,Y,-Y,v(q,0,q),v(-q,0,q),v(q,0,-q),v(-q,0,-q)};
 for(float rise:{-.59f,-.3f,-.045f,.045f,.3f,.59f})for(int k=0;k<8;k++){
   float a=k*PI/4,level=sqrtf(1-rise*rise);normals.push_back(v(level*cosf(a),rise,level*sinf(a)));
 }
 int watched=0,frame=0;float worst=0;V place{},side0{};
 for(int f=0;f<=3455;f+=f<960||f>2616?6:3){
   Cam c=view(f/24.);
   for(auto& k:kits)for(float z=-3090;z<470;z+=37)for(float y=1170;y<1690;y+=26)for(float x:{47.f,60.f,82.f}){
     V p=v(x*k.side,y,z);float sx,sy,depth;
     if(!canyon::Sight::shown(c,p,sx,sy,depth)||depth>resolvable)continue;
     for(V n:normals)if(k.hidden(n,p)){
       V d=c.o-p;float facing=dot(n,d)/len(d);
       watched++;if(facing>worst){worst=facing;frame=f;place=p;side0=n;}
     }
   }
 }
 printf("%d sampled places for an omitted face, largest cosine toward the lens %.4f, normal %.1f %.1f %.1f in frame %d at %.0f %.0f %.0f\n",
   watched,worst,side0.x,side0.y,side0.z,frame,place.x,place.y,place.z);
 require(watched>100000&&worst<.02f,"The camera can see a face that is left out");
}
bool blocked(const Mesh& m,V o,V target){
 V d=target-o;
 for(size_t i=0;i<m.faces.size();i++){
   V a=m.vertices[3*i],b=m.vertices[3*i+1],c=m.vertices[3*i+2];
   V u=b-a,w=c-a,p=cross(d,w);float det=dot(u,p);
   if(fabsf(det)<1e-9f)continue;
   V t=o-a;float x=dot(t,p)/det;if(x<0||x>1)continue;
   V q=cross(t,u);float y=dot(d,q)/det;if(y<0||x+y>1)continue;
   float s=dot(w,q)/det;if(s>.004f&&s<1)return true;
 }
 return false;
}
Mesh around(const Mesh& m,V c,float reach){
 Mesh out;
 for(size_t i=0;i<m.faces.size();i++){
   V a=m.vertices[3*i],b=m.vertices[3*i+1],e=m.vertices[3*i+2];
   if(fminf(a.z,fminf(b.z,e.z))>c.z+reach||fmaxf(a.z,fmaxf(b.z,e.z))<c.z-reach)continue;
   if(fminf(a.y,fminf(b.y,e.y))>c.y+reach||fmaxf(a.y,fmaxf(b.y,e.y))<c.y-reach||a.x*c.x<0)continue;
   out.vertices.insert(out.vertices.end(),{a,b,e});out.faces.push_back(m.faces[i]);
 }
 return out;
}
void fittings(const Mesh& walls){
 int lamps=0,hidden=0,loose=0;
 for(int side:{-1,1})for(int lot=-23;lot<=2;lot++){
   V a=serviceLight(lot,side);
   Mesh local=around(walls,a,46);
   if(blocked(local,a-Y*.4f,v(0,a.y-22,a.z-34))){printf("lamp %d %d at %.1f %.1f %.1f\n",lot,side,a.x,a.y,a.z);hidden++;}
   if(!blocked(local,a+Y*2.7f,a+Y*2.7f+X*(side*21.f))){printf("bracket %d %d at %.1f %.1f %.1f\n",lot,side,a.x,a.y,a.z);loose++;}
   lamps++;
 }
 require(!hidden,"A wall hides a service lamp from the lane");
 require(!loose,"A service lamp has no wall behind its bracket");
 for(int k=0;k<7;k++){
   V a=steamOutlet(k);
   Mesh local=around(walls,a,40);
   require(!blocked(local,a+Y*.3f,a+Y*9-X*copysignf(9,a.x)),"A wall closes a steam outlet");
   require(blocked(local,a-Y*8,a-Y*8+X*copysignf(29,a.x)),"A steam outlet stands away from the walls");
 }
 printf("%d service lamps and 7 steam outlets are fixed to a wall and open to the lane\n",lamps);
}
float overlap(const V* face,V lo,V hi){
 std::vector<V> part={face[0]-lo,face[1]-lo,face[2]-lo};V size=hi-lo;
 for(int edge=0;edge<4;edge++){
   auto inside=[&](V p){return edge==0?p.x:edge==1?size.x-p.x:edge==2?p.z:size.z-p.z;};
   std::vector<V> kept;
   for(size_t k=0;k<part.size();k++){
     V p=part[k],q=part[(k+1)%part.size()];float s=inside(p),t=inside(q);
     if(s>=0)kept.push_back(p);
     if((s<0)!=(t<0))kept.push_back(mix(p,q,s/(s-t)));
   }
   part=kept;
 }
 float twice=0;
 for(size_t k=0;k<part.size();k++){V p=part[k],q=part[(k+1)%part.size()];twice+=p.x*q.z-q.x*p.z;}
 return .5f*fabsf(twice);
}
void gardenCeilings(const Mesh& walls){
 constexpr float samePlane=.005f,noticeable=.5f;
 std::multimap<float,size_t> levels;std::vector<size_t> ceilings;
 for(size_t i=0;i<walls.faces.size();i++){
   const V* p=&walls.vertices[3*i];
   if(fmaxf(fabsf(p[1].y-p[0].y),fabsf(p[2].y-p[0].y))>.001f)continue;
   levels.insert({p[0].y,i});
   if(i+3>=walls.faces.size()||walls.faces[i].mat!=CANYON_PAVING||walls.faces[i+2].mat!=CANYON_PAVING||walls.faces[i].seed!=walls.faces[i+2].seed)continue;
   float height=p[0].y-p[6].y;bool overFloor=height>1;
   for(int k=0;k<6;k++)overFloor=overFloor&&len(p[k]-p[k+6]-Y*height)<.002f;
   if(overFloor)ceilings.push_back(i);
 }
 int shared=0;
 for(size_t i:ceilings){
   V a=walls.vertices[3*i],c=walls.vertices[3*i+2],lo=v(fminf(a.x,c.x),0,fminf(a.z,c.z)),hi=v(fmaxf(a.x,c.x),0,fmaxf(a.z,c.z));
   float area=0;
   for(auto it=levels.lower_bound(a.y-samePlane);it!=levels.end()&&it->first<=a.y+samePlane;++it)
     if(it->second!=i&&it->second!=i+1)area+=overlap(&walls.vertices[3*it->second],lo,hi);
   if(area<noticeable)continue;
   if(!shared++)printf("ceiling at height %.2f, x %.1f to %.1f, z %.1f to %.1f shares %.1f m2\n",a.y,lo.x,hi.x,lo.z,hi.z,area);
 }
 printf("%zu garden ceilings, %d in one plane with another face\n",ceilings.size(),shared);
 require(ceilings.size()>300,"The garden ceilings are not found");
 require(!shared,"A garden ceiling lies in the plane of another face");
}
}
int main()try{
 layouts();alignment();culling();
 Mesh walls;canyon::walls(walls);
 require(walls.vertices.size()==3*walls.faces.size(),"Loose corner");
 float reach=1.e6f,top=0;
 for(size_t i=0;i<walls.faces.size();i++){
   const Face& f=walls.faces[i];
   require(len(f.normal)>.99f&&std::isfinite(f.seed),"Collapsed face in a wall");
   for(int k=0;k<3;k++){
     V p=walls.vertices[3*i+k];
     require(std::isfinite(p.x+p.y+p.z),"Bad vertex in a wall");
     if(p.y>780)reach=fminf(reach,fabsf(p.x));
     if(fabsf(p.x)>53)top=fmaxf(top,p.y);
   }
 }
 printf("%zu wall triangles, nearest %.2f m from the centre, %.1f m high under the ledge\n",walls.faces.size(),reach,top);
 require(reach>=inner,"A wall part reaches into the lanes");
 require(top<=1650,"A wall part passes the ledge where the towers begin");
 require(walls.faces.size()<=budget,"The walls use more triangles than planned");
 Mesh again;canyon::walls(again);
 require(again.faces.size()==walls.faces.size()&&!memcmp(again.vertices.data(),walls.vertices.data(),walls.vertices.size()*sizeof(V)),"The walls change between builds");
 for(int side:{-1,1}){
   std::set<int> uses;int previous=-1;float at=-3120;
   for(auto& a:canyon::sites)if(a.side==side){
     require(a.z0==at,"A gap between two buildings");at=a.z1;
     require(a.style!=previous,"The same building twice in a row");
     previous=a.style;uses.insert(a.style);
   }
   require(at==481&&uses.size()>=8,"Too little variety along the street");
 }
 fittings(walls);
 gardenCeilings(walls);
 wholeSigns(walls);
 puts("Canyon walls passed");
}catch(const std::exception& e){fprintf(stderr,"check-canyon: %s\n",e.what());return 1;}
