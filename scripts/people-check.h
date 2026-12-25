#pragma once
#include <map>
#include <set>

namespace people {
using namespace townsfolk;
inline float soleGap(const MarketCrowd& crowd,int i,float t,V heel){
 Mesh one;
 crowd.walker(one,i,t);
 float nearest=100;
 for(size_t j=0;j<one.vertices.size();j++){
   V p=one.vertices[j];
   if(one.faces[j/3].mat==BOOT&&p.y<.0001f)nearest=fminf(nearest,len(p-heel));
 }
 return nearest;
}
inline void steps(const MarketCrowd& crowd){
 int heard=0;
 float worst=0;
 crowd.contacts([&](double t,int i,int,V heel,float,float height){
   if(t<83||t>99)return;
   worst=fmaxf(worst,soleGap(crowd,i,float(t),heel)-height*.034f);
   heard++;
 });
 printf("%d drawn footfalls in the shot, heel at most %.5f m outside its sole\n",heard,worst);
 require(heard>4000&&worst<.001f,"A drawn boot left the sounded footfall");
}
inline void variety(const MarketCrowd& crowd){
 std::map<int,int> outlines,loads,covers;
 int seen=0,lit=0,families=0,alike=0;
 std::vector<std::pair<V,const Look*>> street;
 constexpr float middle=91.5f;
 auto count=[&](V p,const Look& a,float pixels){
   if(pixels<streetlife::legible)return;
   seen++;outlines[a.outline]++;loads[a.load]++;covers[a.cover]++;
   lit+=a.load==UMBRELLA&&a.lit;
   for(auto& b:street)if(len(b.first-p)<1.6f&&b.second->outline==a.outline&&b.second->main==a.main)alike++;
   street.push_back({p,&a});
 };
 for(int i=0;i<crowd.count;i++){
   count(crowd.pose(i,middle).p,crowd.cast[i].look,crowd.framing[i].pixels);
   families+=crowd.cast[i].child!=0;
 }
 for(auto& a:crowd.company.people)count(a.p,a.look,a.size.pixels);
 auto traders=traders::cast();
 for(auto& a:traders)count(a.p,a.look,a.size.pixels);
 int most=0;
 for(auto& a:outlines)most=std::max(most,a.second);
 printf("%d legible people: %zu outlines, largest group %.0f %%, %zu loads, %zu kinds of headwear, %d umbrellas, %d lit, %d families, %d lookalikes side by side\n",
        seen,outlines.size(),100.f*most/seen,loads.size(),covers.size(),loads[UMBRELLA],lit,families,alike);
 require(outlines.size()==OUTLINES&&most<.24f*seen,"One outline fills the market");
 require(loads.size()>=LOADS-1&&covers.size()==COVERS&&loads[UMBRELLA]>=10&&lit>=5&&families>=7,"The market lost its variety");
 require(!alike,"Twins side by side");
}
inline void families(const MarketCrowd& crowd){
 float reach=0;
 for(int i=0;i<crowd.count;i++){
   const auto& who=crowd.cast[i];
   if(who.child==0)continue;
   float tall=crowd.childHeight(i),h=crowd.stature(i);
   Pose p=upright(who.look,0,0,90,true),q=upright(who.kid,0,0,90,true);
   V hand=v(who.child*.225f,crowd.handHeight(i),.03f),beside=v(who.child*crowd.childAside,0,crowd.childAhead);
   int side=who.child>0?1:-1;
   reach=fmaxf(reach,len(hand/h-shoulderOf(who.look,p,side)));
   reach=fmaxf(reach,len((hand-beside)/tall-shoulderOf(who.kid,q,-side)));
 }
 printf("Families hold hands at %.3f of an arm's %.3f\n",reach,upperArm+foreArm);
 require(reach<upperArm+foreArm,"A child is out of reach");
}
inline void standing(const MarketCrowd& crowd){
 float gap=100,passing=100,counter=100,low=100;
 auto cast=traders::cast();
 const auto& people=crowd.company.people;
 for(size_t j=0;j<people.size();j++){
   const auto& a=people[j];
   for(size_t k=0;k<j;k++)gap=fminf(gap,len(a.p-people[k].p));
   for(auto& b:cast)counter=fminf(counter,len(a.p-b.p));
   auto seen=streetlife::visit(a.p);
   for(float t=seen.from;t<=seen.to;t+=1/24.f)
     for(int i=0;i<crowd.count;i++)passing=fminf(passing,len(crowd.pose(i,t).p-a.p));
   Mesh one;
   a.emit(one,90);
   float floor=100;
   for(V p:one.vertices){
     require(std::isfinite(p.x+p.y+p.z),"Invalid bystander");
     floor=fminf(floor,p.y);
   }
   require(fabsf(floor)<.012f,"A bystander left the paving");
   low=fminf(low,floor);
   if(a.act!=PEER)require(streetlife::pavingFree(a.p),"A bystander stands in a stall or the opening");
 }
 printf("%zu bystanders: %.2f m apart, %.2f m from the counters' customers, walkers pass at %.2f m, lowest point %.4f m\n",
        people.size(),gap,counter,passing,low);
 require(people.size()>90&&gap>.5f&&counter>.55f&&passing>.42f,"Bystanders in the way");
}
inline void burdens(const MarketCrowd& crowd){
 float truck=100,yoke=100;
 for(int i=0;i<crowd.count;i++){
   Load load=crowd.cast[i].look.load;
   if(load!=TRUCK&&load!=YOKE)continue;
   for(int k=0;k<16*24;k++){
     float t=83+k/24.f;
     auto a=crowd.pose(i,t);
     V f=unit(a.velocity);
     auto clear=[&](V q){
       float h=crowd.stature(i);
       if(load==TRUCK)truck=fminf(truck,len(q-a.p-f*(.44f*h)));
       else for(int s:{-1,1})yoke=fminf(yoke,len(q-a.p-f*(s*.6f*h)));
     };
     for(int j=0;j<crowd.count;j++)if(j!=i)clear(crowd.pose(j,t).p);
     for(auto& b:crowd.company.people)clear(b.p);
   }
 }
 printf("Nearest passer-by %.2f m from a hand truck and %.2f m from a hanging basket\n",truck,yoke);
 require(truck>.3f&&yoke>.3f,"A load runs into the crowd");
}
inline void motion(const MarketCrowd& crowd){
 constexpr float shutter=1/48.f,sudden=.125f;
 const auto cast=traders::cast();
 const auto& company=crowd.company.people;
 int walkers=crowd.count,standing=int(company.size()),total=walkers+standing+int(cast.size());
 std::vector<float> worst(total);
 #pragma omp parallel for schedule(dynamic)
 for(int i=0;i<total;i++){
   auto draw=[&](Mesh& m,float t){
     if(i<walkers)crowd.walker(m,i,t);
     else if(i<walkers+standing)company[i-walkers].emit(m,t);
     else traders::Resident{m,cast[i-walkers-standing],t}.perform();
   };
   for(int k=0;k<96;k++){
     float t=83+k*.15625f;
     if(i<walkers&&dot(unit(crowd.pose(i,t).velocity),unit(crowd.pose(i,t+shutter).velocity))<.98f)continue;
     Mesh opening,closing;
     draw(opening,t);draw(closing,t+shutter);
     if(opening.vertices.size()!=closing.vertices.size()){worst[i]=100;break;}
     for(size_t j=0;j<opening.vertices.size();j++)worst[i]=fmaxf(worst[i],len(opening.vertices[j]-closing.vertices[j]));
   }
 }
 float most=*std::max_element(worst.begin(),worst.end());
 printf("%d people move at most %.3f m while the shutter is open\n",total,most);
 require(most<sudden,"An arm, a leg or a load jumps between the two ends of the shutter");
}
inline void check(const MarketCrowd& crowd){
 steps(crowd);variety(crowd);families(crowd);standing(crowd);burdens(crowd);motion(crowd);
}
}
