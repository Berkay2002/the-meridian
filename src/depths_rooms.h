#pragma once
#include "depths_kit.h"
#include "cavern_life_layout.h"
#include <vector>

namespace depths {
struct Opening{float width,height,sill;int kind;};
enum Kind{BOARDED,PLATED,BARRED,HOLLOW,SHUTTERED,CURTAINED,BLOCKED,KINDS};
struct Address{int house,storey,bay;};
struct Window{Frame f;Opening o;Address at;bool lit;};
struct Roof{Frame f;float width,high,front,rear;};
enum Mood{EMBER_ROOM,BLOOD_ROOM,SICK_ROOM};
enum Guest{NOBODY,STANDING,BACK_OF_ROOM,CHILD,PAIR,SEATED,LEANING,GUESTS};
struct Lodging{int mood,guest;bool curtain;float lampAcross,lampHigh;};

constexpr float faintest=.004f,brightest=.3f;
inline float glowSeed(int mood,float level){
 level=fminf(brightest,fmaxf(faintest,level));
 if(mood==SICK_ROOM)return cavern::traced(cavern::POOL,.5f+.55f*level/.4f);
 if(mood==BLOOD_ROOM&&level>.04f){
   bool strong=level>.12f;
   float share=sat((level/(strong?.29f:.126f)-.35f)/.65f);
   return cavern::traced(strong?cavern::CRACK:cavern::ROOM,(26+.98f*share)/37);
 }
 return cavern::traced(cavern::POOL,fminf(.49f,level/.62f));
}
struct Room : Kit{
 struct Blocker{V c,r;bool round;};
 Frame f;
 float wide,high,deep;
 Lodging plan;
 V lamp;
 float power=.34f,coarse=1;
 std::vector<Blocker> blockers;

 Room(Mesh& mesh,Dice dice,const Frame& floorAtWall,float w,float h,float back,Lodging lodging)
   :Kit{mesh,dice},f(floorAtWall),wide(w),high(h),deep(back),plan(lodging),
    lamp(v(lodging.lampAcross*w,lodging.lampHigh*h,-.52f*back)){}

 void emit(float level){m.seed=glowSeed(plan.mood,level);}
 bool shaded(V p,V q)const{
   V way=q-p;
   for(const Blocker& b:blockers){
     V o=v((p.x-b.c.x)/b.r.x,(p.y-b.c.y)/b.r.y,(p.z-b.c.z)/b.r.z),u=v(way.x/b.r.x,way.y/b.r.y,way.z/b.r.z);
     if(b.round){
       float a=dot(u,u),h=dot(o,u),root=h*h-a*(dot(o,o)-1);
       if(root<=0)continue;
       float t=(-h-sqrtf(root))/a;
       if(t>.02f&&t<.98f)return true;
     }else{
       float lo=.02f,hi=.98f;
       for(int k=0;k<3;k++){
         float s=(&o.x)[k],g=(&u.x)[k];
         if(fabsf(g)<1e-6f){if(fabsf(s)>1)hi=-1;continue;}
         float a=(-1-s)/g,b2=(1-s)/g;
         lo=fmaxf(lo,fminf(a,b2));hi=fminf(hi,fmaxf(a,b2));
       }
       if(lo<hi)return true;
     }
   }
   return false;
 }
 float lightAt(V p,V n)const{
   constexpr int tries=6;
   float sum=0;
   for(int k=0;k<tries;k++){
     V q=lamp+v(.07f*cosf(k*2.4f),.05f*sinf(k*1.7f),.07f*sinf(k*2.4f)),way=q-p;
     float r2=dot(way,way),slant=dot(n,way)/sqrtf(r2+1e-6f);
     if(slant<=0||shaded(p+n*.01f,q))continue;
     sum+=slant/(r2+.09f);
   }
   float corner=fminf(1,.35f+.8f*fminf(.5f*wide-fabsf(p.x),fminf(fminf(p.y,high-p.y),fminf(-p.z,deep+p.z))));
   return power*(sum/tries*.55f+.055f*fmaxf(.2f,corner));
 }
 void lit(V o,V a,V b,int across,int along,float albedo){
   V n=unit(cross(a,b));
   for(int i=0;i<across;i++)for(int j=0;j<along;j++){
     V c=o+a*((i+.5f)/across)+b*((j+.5f)/along);
     emit(albedo*lightAt(c,n));
     auto at=[&](int x,int y){V p=o+a*(float(x)/across)+b*(float(y)/along);return f.at(p.x,p.y,p.z);};
     m.quad(at(i,j),at(i+1,j),at(i+1,j+1),at(i,j+1),CAVERN_LIFE);
   }
 }
 void boarded(V o,V a,V b,float plank,float cell,float albedo){
   float span=len(a);
   int n=std::max(1,int(span/(coarse*plank)+.5f)),along=std::max(1,int(len(b)/(coarse*cell)+.5f));
   for(int i=0;i<n;i++){
     float own=albedo*some(.62f,1.1f);
     V from=o+a*(float(i)/n),step=a*((1-.05f)/n);
     lit(from,step,b,1,along,own);
   }
 }
 void solid(V lo,V hi,float albedo,float cell=.16f,bool blocks=true){
   V s=hi-lo;
   cell*=coarse;
   int i=std::max(1,int(s.x/cell+.5f)),j=std::max(1,int(s.y/cell+.5f)),k=std::max(1,int(s.z/cell+.5f));
   lit(v(lo.x,lo.y,hi.z),v(s.x,0,0),v(0,s.y,0),i,j,albedo);
   lit(v(lo.x,lo.y,lo.z),v(0,0,s.z),v(0,s.y,0),k,j,albedo);
   lit(v(hi.x,lo.y,hi.z),v(0,0,-s.z),v(0,s.y,0),k,j,albedo);
   lit(v(lo.x,hi.y,hi.z),v(s.x,0,0),v(0,0,-s.z),i,k,albedo);
   lit(v(lo.x,lo.y,lo.z),v(s.x,0,0),v(0,0,s.z),i,k,albedo);
   if(blocks)blockers.push_back({(lo+hi)*.5f,s*.5f,false});
 }
 void dark(V c,V size){m.seed=.5f;block(f,c,size,DEEP_SHADE);}
 void limb(V a,V b,float r,float q){m.seed=.5f;m.tube(f.at(a.x,a.y,a.z),f.at(b.x,b.y,b.z),r,q,DEEP_SHADE,10);}
 void person(V feet,float tall,float lean,bool seated,int reach){
   float k=tall/1.75f;
   auto at=[&](float x,float y,float z){return feet+v(x*k+lean*y*k,y*k,z*k);};
   float drop=seated?.45f:0;
   limb(at(0,1.5f-drop,.02f),at(0,1.6f-drop,.03f),.062f*k,.082f*k);
   limb(at(0,1.6f-drop,.03f),at(0,1.68f-drop,.035f),.082f*k,.088f*k);
   limb(at(0,1.68f-drop,.035f),at(0,1.75f-drop,.03f),.088f*k,.045f*k);
   limb(at(0,1.38f-drop,0),at(0,1.52f-drop,.02f),.1f*k,.052f*k);
   for(int s:{-1,1}){
     V neck=at(s*.04f,1.45f-drop,0),shoulder=at(s*.2f,1.36f-drop,0);
     limb(neck,shoulder,.075f*k,.068f*k);
     bool raised=reach==s||reach==2;
     V elbow=raised?at(s*.33f,1.18f-drop,.14f):at(s*.26f,1.06f-drop,-.02f),hand=raised?at(s*.27f,1.42f-drop,.3f):at(s*.25f,.76f-drop,.05f);
     limb(shoulder,elbow,.06f*k,.046f*k);limb(elbow,hand,.044f*k,.03f*k);
     limb(hand,hand+unit(hand-elbow)*(.13f*k),.036f*k,.016f*k);
   }
   limb(at(0,1.4f-drop,0),at(0,1.0f-drop,0),.17f*k,.15f*k);
   limb(at(0,1.0f-drop,0),at(0,.3f,0),.16f*k,.24f*k);
   blockers.push_back({at(0,1.63f-drop,.03f),v(.095f,.13f,.1f)*k,true});
   blockers.push_back({at(0,1.12f-drop,0),v(.23f,.36f,.15f)*k,true});
   blockers.push_back({at(0,.6f,0),v(.22f,.6f,.17f)*k,true});
 }
 void fixture(){
   bool standing=plan.lampHigh<.55f;
   V p=lamp;
   m.seed=cavern::traced(cavern::CABIN,plan.mood==EMBER_ROOM?.99f:.7f);
   if(standing){
     m.box(f.at(p.x,p.y,p.z),v(.035f,.09f,.035f),CAVERN_LIFE);
     dark(v(p.x,p.y-.13f,p.z),v(.09f,.14f,.09f));
     solid(v(p.x-.34f,p.y-.27f,p.z-.26f),v(p.x+.34f,p.y-.21f,p.z+.26f),.5f);
     for(int a:{-1,1})for(int b:{-1,1})dark(v(p.x+.3f*a,.5f*(p.y-.24f),p.z+.21f*b),v(.045f,p.y-.24f,.045f));
     return;
   }
   m.box(f.at(p.x,p.y,p.z),v(.06f,.085f,.06f),CAVERN_LIFE);
   m.seed=.4f;
   m.tube(f.at(p.x,p.y+.09f,p.z),f.at(p.x,high,p.z),.012f,.012f,DEEP_CABLE,6);
   m.tube(f.at(p.x,p.y+.03f,p.z),f.at(p.x,p.y+.15f,p.z),.19f,.045f,DEEP_SHADE,12);
 }
 void furnish(){
   float side=plan.lampAcross>0?-1.f:1.f,w=.5f*wide;
   float cupboard=some(.55f,.8f),tall=some(1.75f,2.05f);
   V corner=v(side*(w-.5f*cupboard-.06f),0,-deep+.3f);
   solid(corner+v(-.5f*cupboard,.06f,-.24f),corner+v(.5f*cupboard,tall,.2f),.42f);
   dark(corner+v(0,.5f*tall,.205f),v(.018f,tall-.16f,.012f));
   for(int s:{-1,1})dark(corner+v(s*.06f,.5f*tall,.22f),v(.02f,.12f,.03f));
   float shelf=high*some(.52f,.6f),other=-side;
   for(int row=0;row<2;row++){
     float y=shelf+.38f*row;
     solid(v(other*w-(other>0?.95f:0),y,-deep+.02f),v(other*w+(other>0?0:.95f),y+.03f,-deep+.24f),.7f,.16f,false);
     for(int i=0;i<6;i++)if(d()<.72f){
       float x=other*(w-.1f-.15f*i),tallness=some(.09f,.26f),fat=some(.03f,.06f);
       dark(v(x,y+.03f+.5f*tallness,-deep+some(.08f,.17f)),v(2*fat,tallness,2*fat));
     }
   }
   for(int i=0;i<2;i++){
     float x=side*w*some(-.25f,.2f)+(i-.5f)*.62f,y=high*some(.5f,.62f),a=some(.2f,.34f),b=some(.26f,.42f);
     dark(v(x,y,-deep+.025f),v(a,b,.03f));
     lit(v(x-.38f*a,y-.38f*b,-deep+.045f),v(.76f*a,0,0),v(0,.76f*b,0),1,2,.5f);
   }
 }
 void shell(){
   constexpr float cell=.11f;
   boarded(v(-.5f*wide,0,-deep),v(wide,0,0),v(0,high,0),.17f,cell,1);
   boarded(v(-.5f*wide,0,0),v(0,0,-deep),v(0,high,0),.2f,cell,.86f);
   boarded(v(.5f*wide,0,-deep),v(0,0,deep),v(0,high,0),.2f,cell,.86f);
   boarded(v(-.5f*wide,high,-deep),v(wide,0,0),v(0,0,deep),.21f,cell,.72f);
   boarded(v(-.5f*wide,0,0),v(wide,0,0),v(0,0,-deep),.19f,cell,.6f);
   int joists=std::max(2,int(deep/.55f));
   for(int i=0;i<joists;i++){
     float z=-deep*(i+.5f)/joists;
     solid(v(-.5f*wide,high-.13f,z-.045f),v(.5f*wide,high,z+.045f),.7f,.14f,false);
   }
 }
 void drape(const Opening& o){
   float side=plan.lampAcross>0?1.f:-1.f,across=o.width*some(.42f,.6f),top=o.sill+o.height-.05f,drop=o.height*some(.78f,.94f);
   float outer=side*.5f*o.width;
   int n=26,rows=14;
   auto at=[&](float u,float s){
     float torn=s>.85f?.05f*sinf(31*u+plan.guest):0;
     return v(outer-side*across*u*(1-.16f*s*s),top-drop*s+torn,-.13f+.035f*sinf(24*u+2*s)+.02f*sinf(9*u));
   };
   for(int i=0;i<n;i++)for(int j=0;j<rows;j++){
     float u=(i+.5f)/n,s=(j+.5f)/rows;
     V p=at(u,s);
     float fold=.5f+.5f*sinf(24*u+2*s);
     emit(.62f*lightAt(p,Z*-1.f)*mix(.35f,1.15f,fold*fold));
     auto q=[&](int a,int b){V c=at(float(a)/n,float(b)/rows);return f.at(c.x,c.y,c.z);};
     m.quad(q(i,j),q(i+1,j),q(i+1,j+1),q(i,j+1),CAVERN_LIFE);
   }
   dark(v(0,top+.02f,-.12f),v(o.width+.2f,.03f,.03f));
 }
 void reveal(const Opening& o,float thickness){
   float x=.5f*o.width,y0=o.sill,y1=o.sill+o.height;
   int n=std::max(2,int(o.height/.2f)),k=3;
   lit(v(-x+.004f,y0,thickness),v(0,0,-thickness),v(0,o.height,0),k,n,.7f);
   lit(v(x-.004f,y0,0),v(0,0,thickness),v(0,o.height,0),k,n,.7f);
   lit(v(-x,y1-.004f,0),v(2*x,0,0),v(0,0,thickness),n,k,.55f);
   lit(v(-x,y0+.004f,thickness),v(2*x,0,0),v(0,0,-thickness),n,k,.8f);
 }
 void build(const Opening& o,float thickness){
   fixture();
   furnish();
   constexpr float seenAhead=.27f;
   float side=plan.lampAcross>0?-1.f:1.f,alongStreet=f.x.z;
   switch(plan.guest){
   case STANDING:person(v(fabsf(alongStreet)>.5f?alongStreet*seenAhead:side*.12f*o.width,0,-.24f),some(1.72f,1.84f),some(-.02f,.02f),false,0);break;
   case BACK_OF_ROOM:person(v(side*.24f*wide,0,-deep+.62f),some(1.84f,1.95f),.02f*side,false,0);break;
   case CHILD:person(v(side*.1f*o.width,fmaxf(0,o.sill-.42f),-.26f),1.12f,0,false,side>0?1:-1);break;
   case PAIR:person(v(-.2f*o.width,0,-.42f),1.74f,.02f,false,0);person(v(.2f*o.width,fmaxf(0,o.sill-.5f),-.3f),1.18f,-.02f,false,0);break;
   case SEATED:person(v(side*.16f*wide,.12f,-.55f*deep),1.7f,-.06f*side,true,0);solid(v(side*.16f*wide-.22f,.0f,-.55f*deep-.24f),v(side*.16f*wide+.22f,1.02f,-.55f*deep-.18f),.4f);break;
   case LEANING:person(v(side*.2f*o.width,0,-.24f),1.78f,-.07f*side,false,side>0?1:-1);break;
   default:break;
   }
   shell();
   if(plan.curtain)drape(o);
   reveal(o,thickness);
 }
};
}
