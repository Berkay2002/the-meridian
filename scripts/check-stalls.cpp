#include "../src/world.h"
#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include <string>
using namespace trade;
static void require(bool ok,const std::string& why){
 if(!ok)throw std::runtime_error(why);
}
static std::string name(int index,int side){return (side<0?"left stall ":"right stall ")+std::to_string(index);}
static float across(const Stand& s,int side,V p){return (s.p.x-p.x)*side;}
static float nearest(const Mesh& m,V p){
 float best=1.e9f;
 for(size_t f=0;f<m.faces.size();f++){
   V a=m.vertices[3*f],b=m.vertices[3*f+1],c=m.vertices[3*f+2];
   for(int k=0;k<3;k++){
     V d=b-a;
     best=fminf(best,len(p-(a+d*sat(dot(p-a,d)/fmaxf(1.e-9f,dot(d,d))))));
     V e=a;a=b;b=c;c=e;
   }
 }
 return best;
}
static void checkTrades(){
 int sold[trades]={};
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Trade t=tradeOf(i,side);
   U kind=traders::stockKind(i,side);
   require(kind==0?t<=TEA:kind==1||kind==3?t>=FRUIT&&t<=SPICE:t>=FISH&&t<=POTS,name(i,side)+" sells goods its vendor does not handle");
   require(!i||tradeOf(i-1,side)!=t,name(i,side)+" repeats its neighbour");
   sold[t]++;
 }
 for(int t=0;t<trades;t++)require(sold[t]>0,"A trade is missing from the market");
}
static void checkBoards(){
 std::vector<V> eyes,carts;
 for(int k=82*48;k<=95*48;k++)eyes.push_back(view(k/48.).o);
 for(int k=0;k<40*24;k++)eyes.push_back(filmView(shot::moment(2280+k/8)).o);
 for(int k=82*48;k<=95*48;k++)carts.push_back(underworld::barrowAt(k/48.f).base);
 int shown[BANNER+1]={};
 float lens=100,cart=100,low=100;
 for(int id=0;id<boards;id++){
   Board b=board(id);
   std::string who="Board "+std::to_string(id>>5)+" of "+name(stallOf(id),sideOf(id));
   if(b.style==BARE)continue;
   shown[b.style]++;
   Stand s=stand(stallOf(id),sideOf(id));
   for(int i=0;i<=8;i++)for(int j=0;j<=8;j++){
     V p=b.at((i/8.f-.5f)*b.w,(j/8.f-.5f)*b.h);
     if(id>>5!=1)low=fminf(low,p.y);
     for(V e:eyes)lens=fminf(lens,len(p-e));
     for(V e:carts){
       V gap=p-e;
       float over=fmaxf(0,fmaxf(gap.y-2.1f,-.6f-gap.y));
       cart=fminf(cart,sqrtf(gap.x*gap.x+gap.z*gap.z+over*over));
     }
     if(i%8==0||j%8==0)require(b.style==MENU||lettering(b,(i/8.f-.5f)*b.w,(j/8.f-.5f)*b.h,{.33f,.57f})>.005f,who+" writes past its edge");
   }
   if(id>>5==1)continue;
   Mesh m;
   Signwright(m,stallOf(id),sideOf(id),id>>5).build();
   float held=100;
   for(int e:{-1,1})held=fminf(held,nearest(m,place(s,sideOf(id),2.15f,s.top-.31f,e*(.5f*s.length-.2f))));
   require(held<.09f,who+" has no post");
   require(nearest(m,b.at(0,0,-.03f))<fmaxf(b.w,b.h),who+" is not there");
 }
 for(int style=TUBES;style<=BANNER;style++)require(shown[style]>1,"The family of signs is not complete");
 printf("%d tube, %d painted, %d backlit, %d stacked, %d menu boards and %d banners. Lowest %.2f m, %.2f m from the camera, %.2f m from the barrow\n",
        shown[TUBES],shown[PAINTED],shown[BACKLIT],shown[STACK],shown[MENU],shown[BANNER],low,lens,cart);
 require(low>2.31f,"A sign hangs in the crowd");
 require(lens>1.1f,"The camera flies through a sign");
 require(cart>1.2f,"The barrow strikes a sign");
}
static void checkLanterns(){
 int hung=0;
 float low=100,travel=0,loose=0,clear=100;
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Mesh fixed;
   Lampmaker(fixed,i,side,41).fittings();
   for(int k=0;k<perStall;k++){
     int id=k*32+2*i+(side>0);
     Lantern last=lantern(id,82);
     if(!last.hung)continue;
     hung++;
     if(k<=2)loose=fmaxf(loose,nearest(fixed,last.top-last.axis*(k==2?.13f:.11f)));
     else{
       Lantern above=lantern(id-32,82);
       loose=fmaxf(loose,fabsf(len(last.top-above.top)-.81f));
     }
     for(int q=1;q<=48*4;q++){
       Lantern a=lantern(id,82+q/12.f);
       V foot=a.down(a.h+.02f+a.tassel);
       low=fminf(low,foot.y);
       travel=fmaxf(travel,len(foot-last.down(last.h+.02f+last.tassel)));
       last=a;
       for(int slot=0;slot<slots;slot++){
         Board b=board(named(i,side,slot));
         if(b.style==BARE)continue;
         V d=a.down(.5f*a.h)-b.c;
         V gap=v(fmaxf(0,fabsf(dot(d,b.right))-.5f*b.w),fmaxf(0,fabsf(d.y)-.5f*b.h-.5f*a.h+a.r),dot(d,b.out));
         clear=fminf(clear,len(gap)-a.r);
       }
     }
   }
 }
 printf("%d lanterns, lowest %.2f m, at most %.3f m of play at the hook, %.3f m a frame, %.3f m from the signs\n",hung,low,loose,travel*.5f,clear);
 require(hung>=64,"Lanterns are missing");
 require(loose<.05f,"A lantern hangs on nothing");
 require(low>2.05f,"A lantern hangs in the crowd");
 require(travel>.003f&&travel*.5f<.045f,"Check how the lanterns move");
 require(clear>.02f,"A lantern strikes a sign");
}
static void checkCounters(){
 size_t total=0,most=0;
 float reach=0,sellers=10;
 for(int side:{-1,1})for(int i=0;i<16;i++){
   Mesh m;
   Shopfitter(m,i,side).build();
   total+=m.faces.size();most=std::max(most,m.faces.size());
   Stand s=stand(i,side);
   V cup=counterBell(s,side),pan=traders::scales(82);
   for(size_t k=0;k<m.vertices.size();k++){
     V p=m.vertices[k];
     Face f=m.faces[k/3];
     require(std::isfinite(p.x+p.y+p.z)&&len(f.normal)>.9f,name(i,side)+" has broken goods");
     require(f.mat==TRADE_WARE&&f.seed>=0&&f.seed<wares,name(i,side)+" uses a material that does not exist");
     float u=across(s,side,p),z=p.z-s.p.z;
     if(p.y>.62f&&p.y<1.95f&&u<2.9f)reach=fmaxf(reach,u);
     require(fabsf(z)<.5f*s.length+(p.y<1?.29f:.03f),name(i,side)+" spills past its end");
     if(p.y>traders::counterTop+.001f&&p.y<1.9f&&u>1.f)sellers=fminf(sellers,u);
     require(!(u>-1.1f&&u<1.09f&&p.y>.24f&&p.y<2.3f),name(i,side)+" blocks its vendor");
     V d=p-cup;
     if(traders::teaBell(i,side)&&d.x*d.x+d.z*d.z<.19f*.19f&&p.y<cup.y+.4f)
       require(p.y<cup.y-.21f,name(i,side)+" muffles its tea bell");
     d=p-pan;
     if(traders::weighedHere(i,side,3)&&d.x*d.x+d.z*d.z<.27f*.27f&&p.y<2.2f)
       require(p.y<pan.y-.38f,name(i,side)+" has goods under its scales");
   }
 }
 printf("Counters and goods %zu triangles, at most %zu in a stall. Goods end %.3f m out and start %.3f m in\n",total,most,reach,sellers);
 require(reach<traders::outerEdge+.005f,"Goods push the customers");
 require(sellers>1.36f,"Goods cover the vendor's side of the counter");
 require(most<70000,"A stall is too heavy");
}
int main()try{
 checkTrades();
 checkBoards();
 checkLanterns();
 checkCounters();
 puts("Stalls passed");
}catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
