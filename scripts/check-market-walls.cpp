#include "../src/world.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <numeric>
#include <string>
#include <unordered_map>

using namespace marketwall;

static int faults=0;
static void require(bool ok,const std::string& why){
 if(ok)return;
 ++faults;
 fprintf(stderr,"%s\n",why.c_str());
}
static std::string name(int bay,int side){return std::string(side<0?"left":"right")+" bay "+std::to_string(bay);}

struct Bounds{
 V lo=v(1.e9f,1.e9f,1.e9f),hi=v(-1.e9f,-1.e9f,-1.e9f);
 void add(V p){
   lo=v(fminf(lo.x,p.x),fminf(lo.y,p.y),fminf(lo.z,p.z));
   hi=v(fmaxf(hi.x,p.x),fmaxf(hi.y,p.y),fmaxf(hi.z,p.z));
 }
 float gap2(const Bounds& b)const{
   V d=v(fmaxf(0,fmaxf(b.lo.x-hi.x,lo.x-b.hi.x)),fmaxf(0,fmaxf(b.lo.y-hi.y,lo.y-b.hi.y)),fmaxf(0,fmaxf(b.lo.z-hi.z,lo.z-b.hi.z)));
   return dot(d,d);
 }
};
struct Tri{V a,b,c;Bounds box;U mat;};
static std::vector<Tri> triangles(const Mesh& m){
 std::vector<Tri> out(m.faces.size());
 for(size_t i=0;i<out.size();i++){
   Tri& t=out[i];
   t.a=m.vertices[3*i];t.b=m.vertices[3*i+1];t.c=m.vertices[3*i+2];t.mat=m.faces[i].mat;
   for(V p:{t.a,t.b,t.c}){
     require(std::isfinite(p.x+p.y+p.z),"Vertex is not a number");
     t.box.add(p);
   }
 }
 return out;
}
static float pointGap2(V p,const Tri& t){
 V ab=t.b-t.a,ac=t.c-t.a,ap=p-t.a;
 float d1=dot(ab,ap),d2=dot(ac,ap);
 if(d1<=0&&d2<=0)return dot(ap,ap);
 V bp=p-t.b;float d3=dot(ab,bp),d4=dot(ac,bp);
 if(d3>=0&&d4<=d3)return dot(bp,bp);
 float vc=d1*d4-d3*d2;
 if(vc<=0&&d1>=0&&d3<=0){V q=ap-ab*(d1/(d1-d3));return dot(q,q);}
 V cp=p-t.c;float d5=dot(ab,cp),d6=dot(ac,cp);
 if(d6>=0&&d5<=d6)return dot(cp,cp);
 float vb=d5*d2-d1*d6;
 if(vb<=0&&d2>=0&&d6<=0){V q=ap-ac*(d2/(d2-d6));return dot(q,q);}
 float va=d3*d6-d5*d4;
 if(va<=0&&d4-d3>=0&&d5-d6>=0){V q=bp-(t.c-t.b)*((d4-d3)/((d4-d3)+(d5-d6)));return dot(q,q);}
 float w=1/(va+vb+vc);
 V q=ap-ab*(vb*w)-ac*(vc*w);
 return dot(q,q);
}
static float edgeGap2(V p,V q,V r,V s){
 V d1=q-p,d2=s-r,w=p-r;
 float a=dot(d1,d1),e=dot(d2,d2),f=dot(d2,w),c=dot(d1,w),b=dot(d1,d2),det=a*e-b*b;
 float u=det>1.e-9f?sat((b*f-c*e)/det):0;
 float t=e>1.e-12f?(b*u+f)/e:0;
 if(t<0){t=0;u=a>1.e-12f?sat(-c/a):0;}
 else if(t>1){t=1;u=a>1.e-12f?sat((b-c)/a):0;}
 V g=w+d1*u-d2*t;
 return dot(g,g);
}
static bool pierces(V p,V q,const Tri& t){
 V d=q-p,e1=t.b-t.a,e2=t.c-t.a,h=cross(d,e2);
 float det=dot(e1,h);
 if(fabsf(det)<1.e-9f)return false;
 V s=p-t.a;float u=dot(s,h)/det;
 V k=cross(s,e1);float w=dot(d,k)/det,at=dot(e2,k)/det;
 return u>=0&&w>=0&&u+w<=1&&at>=0&&at<=1;
}
static bool touching(const Tri& s,const Tri& t,float reach){
 float limit=reach*reach;
 if(s.box.gap2(t.box)>limit)return false;
 const V a[3]={s.a,s.b,s.c},b[3]={t.a,t.b,t.c};
 for(int i=0;i<3;i++)if(pointGap2(a[i],t)<limit||pointGap2(b[i],s)<limit)return true;
 for(int i=0;i<3;i++)if(pierces(a[i],a[(i+1)%3],t)||pierces(b[i],b[(i+1)%3],s))return true;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)if(edgeGap2(a[i],a[(i+1)%3],b[j],b[(j+1)%3])<limit)return true;
 return false;
}
struct Groups{
 std::vector<int> parent;
 explicit Groups(size_t n):parent(n){std::iota(parent.begin(),parent.end(),0);}
 int find(int i){while(parent[i]!=i)i=parent[i]=parent[parent[i]];return i;}
 void join(int a,int b){parent[find(a)]=find(b);}
};
static Groups connected(const std::vector<Tri>& tris,float reach){
 constexpr float cell=.71f;
 std::unordered_map<long long,std::vector<int>> cells;
 Groups groups(tris.size());
 for(int i=0;i<int(tris.size());i++){
   const Tri& t=tris[i];
   auto at=[=](float x,float pad){return (long long)floorf((x+pad)/cell);};
   for(long long x=at(t.box.lo.x,-reach);x<=at(t.box.hi.x,reach);x++)
     for(long long y=at(t.box.lo.y,-reach);y<=at(t.box.hi.y,reach);y++)
       for(long long z=at(t.box.lo.z,-reach);z<=at(t.box.hi.z,reach);z++){
         V centre=v((x+.5f)*cell,(y+.5f)*cell,(z+.5f)*cell);
         if(pointGap2(centre,t)>(.87f*cell+reach)*(.87f*cell+reach))continue;
         auto& here=cells[((x+4096)<<40)|((y+4096)<<20)|(z+4096)];
         for(int j:here)if(groups.find(i)!=groups.find(j)&&touching(t,tris[j],reach))groups.join(i,j);
         here.push_back(i);
       }
 }
 return groups;
}
static void grounded(const std::vector<Tri>& tris,const std::string& where,float reach,float wall,int bay,int side){
 Groups groups=connected(tris,reach);
 std::vector<bool> held(tris.size());
 for(int i=0;i<int(tris.size());i++){
   const Tri& t=tris[i];
   if(t.box.lo.y<.01f||fmaxf(fabsf(t.box.lo.x),fabsf(t.box.hi.x))>wall)held[groups.find(i)]=true;
 }
 for(int i=0;i<int(tris.size());i++)if(!held[groups.find(i)]){
   V p=(tris[i].a+tris[i].b+tris[i].c)/3;
   if(side)p=local(bay,side,p);
   Bounds part;
   for(int j=i;j<int(tris.size());j++)if(groups.find(j)==groups.find(i))for(V q:{tris[j].a,tris[j].b,tris[j].c})part.add(q);
   V size=part.hi-part.lo;
   char text[190];
   snprintf(text,sizeof text,"%s: material %u floats at %.2f %.2f %.2f, %.2f by %.2f by %.2f",where.c_str(),tris[i].mat,p.x,p.y,p.z,size.x,size.y,size.z);
   require(false,text);
   held[groups.find(i)]=true;
 }
}
static void clear(const std::vector<Tri>& tris,int bay,int side,V lo,V hi,const char* what){
 Bounds zone;
 zone.add(place(bay,side,lo));zone.add(place(bay,side,hi));
 V a=zone.lo,b=zone.hi;
 auto corner=[=](int i){return v(i&1?b.x:a.x,i&2?b.y:a.y,i&4?b.z:a.z);};
 constexpr int faces[12][3]={{0,1,3},{0,3,2},{4,6,7},{4,7,5},{0,4,5},{0,5,1},{2,3,7},{2,7,6},{0,2,6},{0,6,4},{1,5,7},{1,7,3}};
 std::array<Tri,12> hull;
 for(int i=0;i<12;i++){
   hull[i]={corner(faces[i][0]),corner(faces[i][1]),corner(faces[i][2]),{},0};
   for(V p:{hull[i].a,hull[i].b,hull[i].c})hull[i].box.add(p);
 }
 for(const Tri& t:tris){
   if(zone.gap2(t.box)>0)continue;
   bool hit=t.a.x>a.x&&t.a.x<b.x&&t.a.y>a.y&&t.a.y<b.y&&t.a.z>a.z&&t.a.z<b.z;
   for(int i=0;i<12&&!hit;i++)hit=touching(t,hull[i],.0001f);
   if(!hit)continue;
   V p=local(bay,side,(t.a+t.b+t.c)/3);
   char text[190];
   snprintf(text,sizeof text,"%s: material %u blocks the %s at %.2f %.2f %.2f",name(bay,side).c_str(),t.mat,what,p.x,p.y,p.z);
   require(false,text);
   return;
 }
}
static void passages(const std::vector<Tri>& tris,int bay,int side){
 constexpr float tall=2.03f;
 Kind type=kind(bay,side);
 clear(tris,bay,side,v(19.47f,deck+.03f,-6.99f),v(19.93f,deck+tall,6.99f),"gallery walk");
 clear(tris,bay,side,v(21.61f,.03f,-6.99f),v(22.19f,tall,6.99f),"walk below the gallery");
 if(side<0&&bay==underworld::accessBay)
   clear(tris,bay,side,v(18.9f,deck+.03f,-3.17f),v(19.6f,deck+tall,3.17f),"way to the freight lift");
 if(hasFlight(bay,side)){
   float way=float(climb(bay,side)),head=headOfFlight(bay,side),a=head+way*.17f,b=head+way*(landing-.17f);
   clear(tris,bay,side,v(18.9f,deck+.03f,fminf(a,b)),v(19.6f,deck+tall,fmaxf(a,b)),"head of the street stair");
   for(int k=0;k<34;k++){
     float t=(k+.5f)/34,z=mix(-head,head,t),y=deck*t;
     clear(tris,bay,side,v(flightInner+.17f,y+.31f,z-.05f),v(flightOuter-.17f,y+tall,z+.05f),"street stair");
   }
 }
 if(type==HOMES)for(int j=0;j<2;j++){
   float x=house(bay,side,j).front[1],z=doorway(bay,side,j);
   clear(tris,bay,side,v(x-1.13f,deck+.15f,z-.41f),v(x-.55f,deck+tall,z+.41f),"front door");
 }
 if(type==STAIRWAY)for(int k=0;k<20;k++){
   float t=(k+.5f)/20,y=mix(deck,house(bay,side,0).floor[2],t);
   clear(tris,bay,side,v(23.47f,y+.31f,mix(5.21f,.21f,t)-.05f),v(24.1f,y+tall,mix(5.21f,.21f,t)+.05f),"stair to the homes");
 }
}
static void lights(const std::vector<Tri>& tris,int bay,int side){
 Kind type=kind(bay,side);
 for(int k=0;k<fixtures(type);k++){
   V at=fixture(bay,side,k).p;
   int found=0;
   for(const Tri& t:tris)found+=t.mat==MARKETWALL_LAMP&&pointGap2(at,t)<.61f*.61f;
   require(found>9,name(bay,side)+": light "+std::to_string(k)+" has no lamp around it");
   require(within(at),name(bay,side)+": light outside the lit region");
 }
 V street=arcadeLight(bay,side);
 int tube=0;
 for(const Tri& t:tris)tube+=t.mat==SIGN_TUBE&&pointGap2(street,t)<.43f*.43f;
 require(tube>9,name(bay,side)+": street lamp is missing");
 if(hasEmblem(bay,side)){
   V at=emblem(bay,side).p;
   int face=0;
   for(const Tri& t:tris)face+=t.mat==MARKETWALL_SIGN&&pointGap2(at,t)<.11f*.11f;
   require(face>0,name(bay,side)+": sign is missing");
 }
}
static void rooms(const std::vector<Tri>& tris,int bay,int side){
 Kind type=kind(bay,side);
 int panes=0;
 for(const Tri& t:tris)if(t.mat==MARKETWALL_GLASS){
   ++panes;
   V q=local(bay,side,(t.a+t.b+t.c)/3);
   House h=house(bay,side,houseAt(type,q.z));
   bool street=q.y<ceiling;
   float top=h.floor[h.levels];
   if(q.y>top+.03f)continue;
   int k=storeyAt(h,q.y);
   require(fabsf(q.z-h.z)<h.half+.06f,name(bay,side)+(street?": shop pane":": pane")+" outside its house");
   require(k==0||(t.box.lo.y>h.floor[k]&&t.box.hi.y<h.floor[k+1]),name(bay,side)+": pane crosses a floor");
 }
 require(panes>3||type==BARE,name(bay,side)+": no windows");
}

static void bridgePassages(const std::vector<Tri>& tris){
 float low=1.e9f;
 for(const Tri& t:tris)if(fminf(fabsf(t.box.lo.x),fabsf(t.box.hi.x))<towerLine-towerHalf-.3f||t.box.lo.x*t.box.hi.x<0)low=fminf(low,t.box.lo.y);
 printf("Bridges clear the street by %.2f m\n",low);
 require(low>4.3f,"Bridge hangs too low over the crowd");
 for(int rank=0;rank<3;rank++)for(int k=0;k<crossingLamps(rank);k++){
   V at=crossingLamp(rank,k).p;
   int found=0;
   for(const Tri& t:tris)found+=t.mat==MARKETWALL_LAMP&&pointGap2(at,t)<.61f*.61f;
   require(found>9,"Bridge light "+std::to_string(rank)+"/"+std::to_string(k)+" has no lamp around it");
 }
 for(const Tri& t:tris)if(t.mat==MARKETWALL_GLASS){
   V c=(t.a+t.b+t.c)/3;
   int row=spanAt(c),cell=cellAt(c.x);
   bool hall=inTower(c);
   Cabin room=hall?towerHall(c.x):cabin(row,0,cell);
   char at[90];
   snprintf(at,sizeof at,"Bridge pane at %.2f %.2f %.2f ",c.x,c.y,c.z);
   require(spanned(c)&&cabinLevels(row,cell)>0,at+std::string("has no room"));
   require(t.box.lo.x>=room.left-.03f&&t.box.hi.x<=room.right+.03f,at+std::string("crosses into the next room"));
   if(!hall&&cabinLevels(row,cell)>1&&t.box.lo.y>room.high)room=cabin(row,1,cell);
   require(t.box.lo.y>room.high||(t.box.lo.y>room.low&&t.box.hi.y<room.high),at+std::string("crosses a floor"));
 }
}
static void cameraRoom(const std::vector<Tri>& tris){
 float closest=1.e9f,when=0;
 for(int k=84*48;k<=99*48;k++){
   V eye=view(k/48.).o;
   Bounds lens;lens.add(eye);
   for(const Tri& t:tris){
     if(t.box.gap2(lens)>=closest)continue;
     float gap=pointGap2(eye,t);
     if(gap<closest){closest=gap;when=k/48.f;}
   }
 }
 printf("Camera passes %.2f m from the walls at %.2f s\n",sqrtf(closest),when);
 require(sqrtf(closest)>5.3f,"Walls are too close to the camera");
}
static bool crosses(V a,V b,const Tri& t){
 V way=b-a,u=t.b-t.a,w=t.c-t.a,h=cross(way,w);
 float det=dot(u,h);
 if(fabsf(det)<1.e-9f)return false;
 V s=a-t.a,q=cross(s,u);
 float i=dot(s,h)/det,j=dot(way,q)/det,k=dot(w,q)/det;
 return i>=0&&j>=0&&i+j<=1&&k>0&&k<1;
}
static void signSight(const std::vector<Tri>& ways){
 constexpr int rows=5;
 int most=0;
 for(int side:{-1,1})for(int bay=0;bay<bays;bay++)if(hasEmblem(bay,side)){
   Emblem e=emblem(bay,side);
   std::vector<Tri> beside;
   for(const Tri& t:ways)if(t.a.x*side>0&&t.box.hi.y>e.p.y-e.tall&&fabsf(t.a.z-e.p.z)<14)beside.push_back(t);
   int worst=0;
   for(int k=84*10;k<=99*10;k++){
     auto eye=view(k/10.);
     V gap=e.p-eye.o;
     if(len(gap)>60||dot(gap,eye.f)<.5f*len(gap))continue;
     int hidden=0;
     for(int i=0;i<rows*rows;i++){
       V at=e.p+X*(.9f*e.wide*((i%rows)/(rows-1.f)-.5f))+Y*(.9f*e.tall*((i/rows)/(rows-1.f)-.5f));
       hidden+=std::any_of(beside.begin(),beside.end(),[&](const Tri& t){return crosses(eye.o,at,t);});
     }
     worst=std::max(worst,hidden);
   }
   require(worst*5<=rows*rows,name(bay,side)+": the walkway hides "+std::to_string(worst)+" of 25 points of the sign");
   most=std::max(most,worst);
 }
 printf("The walkways hide at most %d of 25 points of a sign\n",most);
}
static void festoonRoom(const std::vector<Tri>& tris){
 float closest=1.e9f;
 V struck=v(0,0,0);
 int anchors=0;
 for(int course=0;course<13;course++)if(hasLights(course))for(int row=0;row<2;row++){
   for(int k=-15;k<=15;k+=3){
     V p=festoon(course,row,k)-Y*1.2f;
     for(const Tri& t:tris){
       if(t.box.hi.y>21.7f)continue;
       float gap=pointGap2(p,t);
       if(gap<closest){closest=gap;struck=(t.a+t.b+t.c)/3;}
     }
   }
   for(int s:{-1,1}){
     V root=festoon(course,row,18*s)+v(s*(2.66f+.87f+1.175f),1.42f,s*.8f);
     int bay=bayAt(root);
     if(bay<0||bay>=bays)continue;
     Kind type=kind(bay,s);
     bool hollow=type==TEAROOM||type==WORKSHOP;
     require(fabsf(root.x)>oldWall&&root.y<41&&(!hollow||root.y>house(bay,s,0).floor[2]),"Lantern anchor has no wall behind it");
     ++anchors;
   }
 }
 printf("%d lantern anchors held, nearest lantern %.2f m from the walls at %.2f %.2f %.2f\n",anchors,sqrtf(closest),struck.x,struck.y,struck.z);
 require(closest>.7f*.7f,"A lantern strikes the walls");
}

int main(){
 size_t total=0,most=0,residents=0,ways=0,longest=0;
 std::string heaviest,busiest;
 int lamps=0,kinds[6]={};
 std::vector<Tri> all,walkways;
 for(int side:{-1,1})for(int bay=0;bay<bays;bay++){
   Mesh full;
   Facade(full,bay,side).build();
   Mesh bare;
   Facade shell(bare,bay,side);
   shell.folk=false;
   shell.build();
   size_t here=bare.faces.size();
   Promenade(bare,bay,side).build();
   std::vector<Tri> tris=triangles(bare);
   size_t walk=tris.size()-here;
   ways+=walk;
   if(walk>longest){longest=walk;busiest=name(bay,side);}
   total+=here;
   if(here>most){most=here;heaviest=name(bay,side);}
   residents+=full.faces.size()-here;
   int stray=0;
   for(const Tri& t:tris){
     float inner=fminf(fabsf(t.box.lo.x),fabsf(t.box.hi.x));
     stray+=inner<(t.box.lo.y>20?15.7f:16.5f)||t.box.lo.y<-.01f||t.box.hi.y>41.1f;
   }
   require(!stray,name(bay,side)+": "+std::to_string(stray)+" faces reach over the street or below it");
   grounded(tris,name(bay,side),.031f,29,bay,side);
   passages(tris,bay,side);
   lights(tris,bay,side);
   rooms(tris,bay,side);
   lamps+=fixtures(kind(bay,side));++kinds[kind(bay,side)];
   all.insert(all.end(),tris.begin(),tris.end());
   walkways.insert(walkways.end(),tris.begin()+here,tris.end());
 }
 printf("%d homes, %d workshops, %d tea rooms, %d stairways, %d closed; %d lamps held\n",
        2*kinds[HOMES],kinds[WORKSHOP],kinds[TEAROOM],kinds[STAIRWAY],kinds[PLANT],lamps);
 Mesh across;
 bridges(across);
 std::vector<Tri> spans=triangles(across);
 Mesh open;
 for(int row=0;row<2;row++){
   Crossing frame(open,row);
   frame.folk=false;
   frame.build();
 }
 residents+=across.faces.size()-open.faces.size();
 spans=triangles(open);
 grounded(spans,"bridges",.031f,27.3f,0,0);
 bridgePassages(spans);
 total+=spans.size();
 all.insert(all.end(),spans.begin(),spans.end());
 cameraRoom(all);
 signSight(walkways);
 festoonRoom(all);
 printf("%zu triangles, at most %zu in one bay (%s), %zu in the bridges, and %zu in the people\n",total,most,heaviest.c_str(),spans.size(),residents);
 require(most<9000&&total<250000,"Walls exceed the triangle budget");
 printf("%zu triangles in the walkways, at most %zu in one bay (%s)\n",ways,longest,busiest.c_str());
 require(longest<9000&&ways<200000,"Walkways exceed the triangle budget");
 if(faults)return 1;
 puts("Market walls passed");
}
