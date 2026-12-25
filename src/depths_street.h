#pragma once
#include "depths_wrecks.h"
#include "cavern_life_layout.h"
#include "depths_sheds.h"
#include <cassert>
#include <vector>

namespace depths {
struct Quarter : Kit{
 static constexpr U pavingDice=34812,plazaDice=5627,bridgeDice=5762,wheelDice=1496,fireDice=187,ragDice=8,canDice=4;
 explicit Quarter(Mesh& mesh):Kit{mesh,Dice{339217}}{}
 std::vector<Window> windows;
 std::vector<Roof> roofs;
 float seedling=.4f;
 void rag(V a,V along,float w,float h){U key=d.s;Salvage{m,key}.hung(a,along,w,h);tint();d.s=key+ragDice;}
 void upper(V base,int s,float w,float h,int floors,int character){
   Dice street=d;
   Mason a{m,U(7*fabsf(base.z)+1300*(s+2)),windows,roofs};
   a.care=0;
   a.crown(facing(base,v(-s,0,0)),w,h,floors,{character,ASHLAR,NO_EXTRA,2.4f,.5f},-1,0,{});
   resume(street);
 }

 struct Passed{U from,to;};
 static constexpr Passed passed[]={
   {9617,9666},{9655,9702},{9697,9749},{9730,9768},{10148,10188},{10160,10212},{10209,10247},{10232,10281},
   {10503,10555},{10549,10587},{10712,10759},{10771,10814},{10924,10971},{11157,11200},{11225,11272},{11328,11366},
   {11391,11438},{11785,11834},{11853,11905},{51871,52761},{52762,52809},{52810,52853},{52854,52905},{52906,52964},
   {52965,53014},{53015,53064},{53065,53121},{53122,53173},{53174,53221},{53222,53270},{53271,53315},{53316,53371},
   {53372,53428},{53429,53476},{53477,53526},{53527,53574},{53575,53634},{53635,53675},{105076,106832},{106838,107768},
   {107774,108526},{108532,110018},{110024,110886},{123364,124956},{124962,126426},{126432,127742},{127748,129187},{129193,130128},
   {377962,379600},{379600,381120},{381120,382756},{382756,383532},{383532,383828},{383828,386039},{386039,387550},{387550,389332},
   {389332,390617},{390617,392321},{392321,395596},{395668,397610},{397610,399748},{399748,402266},{402266,403637},{403646,405070},
   {405070,407745},{407745,410097},{410097,411414},{443468,443601},{443788,443947},{443947,444113}};
 void resume(Dice before){
   d=before;
   for(const Passed& p:passed)if(p.from==before.s){d.s=p.to;return;}
   assert(!"The dice of the street stand where no house was built");
 }
 static constexpr int houses=18;
 static constexpr float ochre=.12f,moss=.35f,slate=.56f,clay=.75f,lime=.92f;
 static constexpr Plan plans[houses]={
   {PRECAST,SHOPS,NO_EXTRA,2.2f,.5f},{STEELWORK,ROLLERS,NO_EXTRA,2.6f,.5f},{BRICKWORK,ASHLAR,BIG_PIPES|CALM,2.1f,slate},{PLASTERED,GRILLES,BLADE|CALM,2.3f,lime},{PLASTERED,SHOPS,BALCONIES|STACKS|CALM,2.4f,moss},
   {PLASTERED,GRILLES,NO_EXTRA,2.2f,slate},{BRICKWORK,SHOPS,NO_EXTRA,2.3f,lime},{PLASTERED,SHOPS,ORIEL,2.6f,slate},{PRECAST,ROLLERS,CAGES|BLADE,2.2f,.7f},{BRICKWORK,WORKSHOP,STAIRS|BIG_PIPES,2.5f,moss},
   {STEELWORK,ASHLAR,BIG_PIPES,2.4f,.5f},{PLASTERED,ASHLAR,ORIEL|BALCONIES,2.3f,lime},{PRECAST,SHOPS,CAGES|STACKS,2.2f,.86f},{BRICKWORK,GRILLES,STAIRS,2.2f,lime},
   {BRICKWORK,ASHLAR,STACKS|BALCONIES|BLADE,2.4f,moss},{PLASTERED,ROLLERS,JOISTS|CAGES|BIG_PIPES,2.2f,moss},{PLASTERED,SHOPS,BALCONIES,2.6f,lime},{PRECAST,ASHLAR,ORIEL|CAGES,2.2f,.8f}};
 static constexpr int detail[houses]={0,1,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,2};
 enum{PERCHES=100,LODGES=200,GUARDROOM=300};
 static constexpr Tenant lodgers[]={
   {{8,1,0},{EMBER_ROOM,STANDING,true,.2f,.8f}},{{12,3,2},{EMBER_ROOM,BACK_OF_ROOM,false,-.2f,.8f}},{{13,5,1},{BLOOD_ROOM,NOBODY,true,-.2f,.8f}},
   {{15,2,2},{EMBER_ROOM,STANDING,false,.22f,.82f}},{{16,1,1},{EMBER_ROOM,STANDING,false,.2f,.8f}},{{17,3,0},{SICK_ROOM,CHILD,false,.1f,.4f}},
   {{PERCHES+9,0,0},{EMBER_ROOM,NOBODY,true,.2f,.8f}},{{PERCHES+15,0,0},{EMBER_ROOM,STANDING,false,-.24f,.8f}}};
 static Lodgers household(){return {lodgers,int(std::size(lodgers))};}
 int built=0;
 void house(int s,float z0,float z1,float x,float lean,int storeys,int character,int floors){
   Dice street=d;
   Mason a{m,U(40009+613*built+17*character),windows,roofs};
   a.care=detail[built];
   a.house(s,z0,z1,x,lean,storeys,floors,plans[built],built,household());
   built++;
   scrapline(facing(v(s*x,ground,.5f*(z0+z1)),v(-s,-lean,0)),z1-z0);
   resume(street);
 }

 void scrapline(const Frame& f,float w){
   int n=int(w*3);
   for(int i=0;i<n;i++){
     V p=f.at(some(-.5f,.5f)*w,some(.02f,.2f),some(.1f,.7f));
     tint();
     U kinds[]={DEEP_RUBBLE,DEEP_TIMBER,DEEP_PLATE,DEEP_BRICK,DEEP_RAG,DEEP_IRON};
     shard(p,some(.08f,.4f),kinds[d.choose(6)],1);
   }
 }
 void flags(float from,int rows){
   for(int j=0;j<rows;j++){
     float z=from+1.18f*(j+.5f);
     bool plaza=z>-17.6f&&z<13.4f;
     float half=plaza?9.8f:z>0?squareHalf-1:6.9f;
     float x=-half-some(0,.8f);
     while(x<half){
       float w=some(.75f,1.5f),c=x+.5f*w;
       x+=w;
       bool pool=plaza&&fabsf(c)<3.6f&&fabsf(z)<9.3f;
       if(d()<(pool?.8f:z>14?.18f:.055f))continue;
       float sink=.035f*sinf(.31f*z+1.7f)+.035f*sinf(.77f*c-.2f*z)-.05f*ease(3.4f,.2f,fabsf(c+.5f));
       Frame f=level(v(c,ground+sink-.1f,z+some(-.02f,.02f)),some(-.02f,.02f)).tilted(v(some(-1,1),.01f,some(-1,1)),some(0,d()<.12f?.09f:.022f));
       tint();
       block(f,rgb(0),v(w-.035f,.32f,1.145f),DEEP_PAVING);
     }
   }
 }
 void pavement(){Causeway{m}.build();d.s+=pavingDice;}
 void wreck(V c,float reach,float height,int coarse,int fine){
   bool close=fabsf(c.x)<9&&c.z>-56&&c.z<19;
   Salvage pile{m,d.s};
   if(close)pile.heap(c,reach,height,coarse,fine);else pile.distant(c,reach,height,coarse,fine);
   for(int i=0;i<coarse;i++){d.s+=12;int bars=2+d.choose(4);d.s+=6*bars;}
   d.s+=13*fine;
 }
 void bridge(){
   Salvage{m,7121}.bridge();
   Salvage{m,7129}.heap(v(4.6f,ground,-35.4f),2.5f,1.8f,14,130);
   Salvage{m,7151}.heap(v(-4.6f,ground,-39.4f),1.9f,1.5f,9,90);
   Salvage{m,7159}.heap(v(4.5f,ground,-29.6f),1.7f,1.f,6,70);
   Salvage{m,7177}.heap(v(-4.7f,ground,-44.5f),1.6f,1.1f,6,70);
   Salvage{m,7187}.floorSlab();
   d.s+=bridgeDice;
 }
 void shackFront(int s,float x,float z0,float z1,float height,float slitZ=-999){
   Dice street=d;
   Frame f=facing(v(s*x,ground,.5f*(z0+z1)),X*float(-s));
   Shed{m,U(8111-97*z0),windows,roofs}.stall(f,z1-z0,height,dot(v(0,0,slitZ)-f.o,f.x));
   resume(street);
 }
 void plaza(){
   for(int a:{-1,1})for(int b:{-1,1}){
     V p=v(a*8.1f,ground-.3f,b*12.1f);
     tint(.2f,.7f);
     for(int i=0;i<(a<0?(b<0?8:3):(b<0?6:5));i++){
       float y=i*2.55f;
       m.seed=some(.1f,.9f);
       m.box(p+Y*(y+1.27f),v(2.1f+(i==0?.7f:0),2.53f,2.1f+(i==0?.7f:0)),DEEP_STONE,some(-.012f,.012f));
     }
     for(int k=0;k<3;k++){
       float r=some(.1f,.3f);
       V q=p+v(-a*(1.2f+r),0,some(-.8f,.8f));
       trunk(q+Y*7,q+Y*.3f,r,DEEP_IRON,2.8f,12);
     }
     m.box(p+Y*4,v(2.3f,.3f,2.3f),DEEP_IRON);
   }
   for(int s:{-1,1}){
     house(s,-17.5f,-10.6f,10.1f,.02f,5,s>0?1:3,s>0?6:10);
     house(s,-10.6f,-1.8f,10.3f,.0f,5,s>0?0:1,s>0?12:7);
     house(s,-1.8f,7.2f,10.2f,.03f,6,s>0?3:0,s>0?9:12);
     house(s,7.2f,13.6f,9.9f,.01f,5,2,s>0?4:6);
     {
       int side=-1;
       float z=-17.55f;
       Frame f=facing(v(s*7.6f,ground,z),Z*float(-side));
       tint(.2f,.6f);
       for(int j=0;j<8;j++){tint(.1f,.8f);block(f,v(0,2.5f*j+1.25f,-.25f),v(5,2.52f,.5f),j%3?DEEP_BRICK:DEEP_STONE);}
     }
   }
   Dice street=d;
   for(float z:{-9.4f,-3.1f,6.2f,10.7f}){
     wire(v(-10.6f,ground+26.6f,z),v(10.6f,ground+26.6f,z+(z>6&&z<7?0:some(-2,2))),1.1f,.024f,18);
     if(z!=6.2f)dangle(v(some(-7,7),ground+25.7f,z),some(2,7),.4f,.016f);
   }
   d=street;d.s+=plazaDice;
   Salvage{m,7193}.lift();
   Salvage{m,7207}.cart();
   Salvage{m,7331}.skiff();
   Salvage{m,7333}.fallen();
   Salvage{m,7211}.stairs();
   Salvage{m,7213}.heap(v(5.3f,ground,-4.6f),2.1f,1.1f,9,80);
   Salvage{m,7219}.heap(v(-5.8f,ground,5.4f),2.6f,1.3f,11,90);
   Salvage{m,7229}.heap(v(4.6f,ground,9.8f),2.1f,1.f,8,70,DEEP_SHADE);
   Salvage{m,7237}.heap(v(-4.6f,ground,17.f),2.4f,1.6f,10,130,DEEP_SHADE);
   for(int who:{0,1})Salvage{m,U(7261+who)}.foothold(folk::posts[who]);
 }
 void lodge(const Frame& f,float w,float h,float deep,bool lit){
   Dice street=d;
   Shed a{m,U(53*w*h+7*f.o.z),windows,roofs};
   a.care=1;
   constexpr Lodging camper{EMBER_ROOM,STANDING,false,.2f,.8f};
   a.hut(f,w,h,deep,lit?&camper:nullptr,LODGES);
   resume(street);
 }
 void settle(V p,float high){
   constexpr int flutes=14,stones=12;
   float front=atan2f(-p.x,-4-p.z);
   auto on=[&](float a,float y,float proud){V u=v(sinf(a),0,cosf(a));return facing(p+u*(1.75f*powf(.985f,fmaxf(0,(y-2.9f)/2.2f))+proud)+Y*y,u);};
   for(float y=2.9f;y<high-.9f;y+=1.5f){
     tint(.1f,.9f);
     for(int i=0;i<flutes;i++)if(d()>.16f)block(on(2*PI*i/flutes,y+.75f,0),rgb(0),v(.36f,some(1.1f,1.44f),.24f),DEEP_STONE);
   }
   for(float y=some(4.6f,6);y<high-1;y+=some(3.6f,5.4f)){
     tint(.2f,1);
     for(int i=0;i<stones;i++)if(d()>.2f)block(on(2*PI*(i+.5f)/stones,y,.12f),rgb(0),v(1.02f,some(.34f,.46f),.6f),DEEP_STONE);
   }
   int lights=high<5?0:d.choose(3);
   float home=high*some(.42f,.6f),turn=front+some(-.45f,.45f);
   if(high>6.5f){
     Frame f=on(turn,home,0);
     lodge(f,some(2.3f,3.1f),some(2.1f,2.5f),some(1.3f,1.9f),lights>0);
     lights--;
     V side=f.x*1.7f,low=p+f.z*3.9f+Y*.2f+side,top=f.at(0,.1f,.5f)+side;
     tint(0,.5f);
     for(int s:{-1,1})bar(low+f.x*(.24f*s),top+f.x*(.24f*s),.07f,DEEP_TIMBER);
     int rungs=int(home/.42f);
     for(int i=1;i<rungs;i++)if(d()>.12f){V c=mix(low,top,float(i)/rungs);bar(c-f.x*.26f,c+f.x*.26f,.05f,DEEP_TIMBER);}
   }
   if(high>12)lodge(on(front+some(.5f,1.1f)*(d()<.5f?-1:1),high*.78f,0),some(1.9f,2.5f),2.1f,some(1.1f,1.5f),lights-->0);
   for(float y=4.3f;y<high-1.5f;y+=2.7f)for(float t:{-.85f,0.f,.85f}){
     if(d()<.42f||(high>6.5f&&y>home-1.2f&&y<home+2.8f))continue;
     float w=some(.5f,.8f),h=some(.9f,1.5f);
     Frame f=on(front+t+some(-.14f,.14f),y,.15f);
     if(lights>0&&d()<.4f){glowing(f,rgb(0),w,h,cavern::CRACK,.7f*d());lights--;}
     else{m.seed=.5f;m.panel(f.o,f.x*(.5f*w),f.y*(.5f*h),DEEP_SHADE);}
     tint(0,.6f);
     for(int s:{-1,1}){block(f,v(0,s*(.5f*h+.09f),.05f),v(w+.4f,.18f,.34f),DEEP_STONE);block(f,v(s*(.5f*w+.07f),0,.02f),v(.14f,h,.22f),DEEP_STONE);}
   }
   for(int i=0;i<3;i++){Frame f=on(some(0,2*PI),high-.3f,.1f);dangle(f.o,some(2,.7f*high),some(.1f,.6f),some(.014f,.03f));}
 }
 void avenue(float from,int columns,int heaps,float to){
   struct Stump{V p;float high;};
   std::vector<Stump> stumps;
   for(int s:{-1,1})for(int k=0;k<columns;k++){
     V p=v(s*(15.5f+some(-.6f,.6f)),ground-.2f,from+15*k+some(-1.5f,1.5f));
     tint(.2f,.8f);
     m.box(p+Y*1.1f,v(5.4f,2.4f,5.4f),DEEP_STONE);
     m.box(p+Y*2.6f,v(4.6f,.7f,4.6f),DEEP_STONE);
     int drums=(s>0?k*3+2:7-k*2)%8+1;
     float y=2.9f,r=1.75f;
     for(int i=0;i<drums;i++){
       tint(.1f,.9f);
       float tall=some(1.9f,2.5f);
       m.drum(p+v(some(-.08f,.08f),y,some(-.08f,.08f)),tall,r,r*.985f,DEEP_STONE,20);
       y+=tall;r*=.985f;
     }
     for(int i=0;i<5;i++)rebar(p+v(some(-1,1),y-.2f,some(-1,1)),unit(v(some(-.4f,.4f),1.5f,some(-.4f,.4f))),some(.8f,2.6f));
     if(drums<6){
       Frame f=level(p+v(-s*some(3.5f,5),1.5f,some(-4,4)),some(0,3)).tilted(X,PI/2-.08f);
       tint();
       m.tube(f.at(0,-2.6f,0),f.at(0,2.4f,0),1.6f,1.55f,DEEP_STONE,20);
     }
     wreck(p+v(-s*3.f,0,some(-3,3)),3.2f,1.4f,8,60);
     stumps.push_back({p,y});
   }
   for(int i=0;i<heaps;i++){
     V p=v(some(-squareHalf,squareHalf),ground,some(from-6,to));
     if(fabsf(p.x)<5)continue;
     tint();
     wreck(p,some(.8f,2.4f),some(.3f,1.3f),3,24);
   }
   Dice street=d;float sewn=seedling,mark=m.seed;
   d=Dice{9173u+U(from)};
   for(const Stump& s:stumps)settle(s.p,s.high);
   d=street;seedling=sewn;m.seed=mark;
 }
 void yards(){
   Dice street=d;
   d=Dice{73019};
   flags(back+1.18f*int((beyond-back)/1.18f),int((squareEnds-beyond)/1.18f));
   avenue(85,3,22,squareEnds-6);
   for(int i=-6;i<6;i++)for(int j=-13;j<20;j++){
     float x=8.f*i,z=8.f*j,y=ground-.5f;
     tint();
     m.quad(v(x,y,z),v(x,y,z+8),v(x+8,y,z+8),v(x+8,y,z),d()<.5f?DEEP_STONE:DEEP_RUBBLE);
   }
   for(int s:{-1,1}){
     float z=-63;
     while(z<4){
       float w=some(9,15);
       upper(v(s*some(33,37),ground-.4f,z+.5f*w),-s,w,some(3.6f,4.2f),4+d.choose(6),d.choose(4));
       z+=w+some(.5f,5);
     }
     for(int i=0;i<22;i++)wreck(v(s*some(squareHalf+3,46),ground-.4f,some(14,148)),some(2,6),some(.6f,2.6f),7,24);
     for(int i=0;i<13;i++){
       Frame f=level(v(s*some(squareHalf+2,44),ground-.6f,some(16,140)),some(-.3f,.3f)+(i%2?PI/2:0));
       float run=some(5,14),high=some(1.5f,5.5f);
       for(int k=0;k<5;k++){tint();float h=high*some(.35f,1);block(f,v((k-2)*run/5,.5f*h,0),v(run/5,h,some(.7f,1.1f)),k%2?DEEP_BRICK:DEEP_STONE);}
     }
   }
   for(int i=0;i<16;i++)wreck(v(some(-44,44),ground-.4f,some(-102,-70)),some(2,7),some(1,4),9,30);
   d=street;
 }
 void floodlight(int id,V aim){
   V p=lampAt(id,0).p;
   Frame f=facing(p,unit(aim-p));
   tint(.1f,.5f);
   for(float x:{-1.6f,1.6f})for(float z:{-1.2f,1.2f})bar(v(p.x+1.5f*x,ground-.5f,p.z+1.5f*z),v(p.x+x,p.y-1.4f,p.z+z),.22f,DEEP_IRON);
   block(f,v(0,0,-1.3f),v(5.4f,2.8f,1.1f),DEEP_IRON);
   for(int k=0;k<4;k++){
     float x=-1.95f+1.3f*k;
     m.tube(f.at(x,0,-.8f),f.at(x,0,-.1f),.46f,.62f,DEEP_IRON,16);
     m.seed=(id+.5f)/16;
     m.tube(f.at(x,0,-.13f),f.at(x,0,-.12f),.56f,.56f,DEEP_LAMP,16);
     tint(.1f,.5f);
   }
 }
 void carried(V a,V b,float sag,float r,int n){wire(a,b,sag,r,n);if(r>.014f)Salvage{m,d.s}.insulated(a,b,sag,r);}
 void overhead(){
   struct Line{float x,y,z0,z1,r;};
   for(Line a:{Line{-3.9f,ground+17.4f,-43,-18,.72f},{3.3f,ground+16.6f,-41,-13,.55f},{4.6f,ground+13.9f,-24,-13,.34f}}){
     tint();
     float z=a.z0;
     while(z<a.z1-1){
       float end=fminf(z+some(5,9),a.z1);
       trunk(v(a.x,a.y,z),v(a.x+some(-.1f,.1f),a.y+some(-.15f,.15f),end),a.r,DEEP_IRON,3.2f,20);
       z=end;
     }
   }
   for(int k=0;k<9;k++){
     float z=-61+k*5.2f;
     if(z<-26||z>-15)continue;
     tint();
     Salvage{m,U(7321+k)}.lattice(v(-5.5f,ground+13.4f+some(-1,1),z),v(5.5f,ground+13.4f+some(-1,1),z+some(-.8f,.8f)),.7f,.16f);
   }
   for(int i=0;i<46;i++){
     float z=some(-38,-13);
     float y=ground+some(5.8f,24);
     bool low=y<ground+8;
     carried(v(-5.1f,y+some(-1.2f,1.2f),z),v(5.1f,y+some(-1.2f,1.2f),z+some(-2.6f,2.6f)),low?some(.2f,.6f):some(.3f,2.1f),some(.009f,.036f),16);
   }
   for(int i=0;i<9;i++){
     float z=some(-40,-19),y=ground+some(7.5f,15);
     V a=v(-4.8f,y,z),b=v(4.8f,y+some(-.8f,.8f),z+some(-1,1));
     wire(a,b,.5f,.012f,12);
     int n=2+d.choose(4);
     for(int k=0;k<n;k++){
       float t=some(.1f,.85f);
       rag(mix(a,b,t)-Y*(2*t*(1-t)),X,some(.4f,.9f),some(.5f,1.4f));
     }
   }
 }
 void props(){
   V t=tubeLamp();
   shackFront(1,4.0f,-54.6f,-47.4f,2.75f);
   bar(v(4.6f,ground+4.35f,t.z-.6f),v(3.55f,ground+4.32f,t.z-.6f),.05f,DEEP_IRON);
   bar(v(4.6f,ground+4.35f,t.z+.6f),v(3.55f,ground+4.32f,t.z+.6f),.05f,DEEP_IRON);
   slab(v(3.56f,ground+4.17f,t.z-.78f),v(3.84f,ground+4.26f,t.z+.78f),DEEP_PLATE);
   lamp(t+Y*.02f,v(.05f,.05f,1.34f),TUBE);
   for(int k:{-1,1})m.box(t+v(0,.03f,k*.72f),v(.08f,.09f,.1f),DEEP_IRON);
   Salvage{m,7243}.furnish();
   for(int k:{-1,1})bar(v(4.9f,ground,-41.3f+1.7f*k),v(4.85f,ground+2.6f,-41.3f+1.7f*k),.1f,DEEP_TIMBER);
   Dice street=d;
   sheet(facing(v(4.95f,ground+2.72f,-41.3f),Y+X*-.2f),3.6f,2.6f,DEEP_SHEET,.17f);
   d=street;d.s+=fireDice;

   shackFront(-1,4.72f,-27.3f,-17.9f,2.6f,slit().z);
   V q=slit();
   lamp(q+v(-.85f,.95f,.98f),v(.5f,.07f,.09f),SLIT);
   m.seed=.5f;
   slab(v(-6.36f,ground,q.z-1.3f),v(-6.3f,ground+2.6f,q.z+1.3f),DEEP_PLASTER);
   for(int k:{-1,1})slab(v(-6.3f,ground,q.z+k*1.25f-.03f),v(-4.75f,ground+2.6f,q.z+k*1.25f+.03f),DEEP_PLASTER);
   m.seed=.95f;
   auto sheeting=[&](float u,float y){return v(mix(-6.28f,-4.8f,u),ground+y,q.z+1.17f+.022f*sinf(21*u)+.012f*sinf(47*u+1.4f*y));};
   for(int i=0;i<36;i++)for(int j=0;j<4;j++)m.quad(sheeting(i/36.f,.6f*j),sheeting((i+1)/36.f,.6f*j),sheeting((i+1)/36.f,.6f*j+.6f),sheeting(i/36.f,.6f*j+.6f),DEEP_RAG);
   m.seed=.5f;
   slab(v(-6.3f,ground+2.55f,q.z-1.25f),v(-4.8f,ground+2.6f,q.z+1.25f),DEEP_TIMBER);
   for(int k=-2;k<=2;k++)if(k!=1)m.tube(v(-4.7f,ground+.96f,q.z+.17f*k),v(-4.7f,ground+1.7f,q.z+.17f*k),.011f,.011f,DEEP_IRON,6);

   shackFront(1,4.3f,-28.6f,-18.2f,3.f);
   d.s+=6*canDice;

   V sign=signLamp();
   Frame f=facing(v(-4.15f,sign.y+.3f,sign.z+.45f),Z*-1.f);
   tint();
   block(f,v(0,0,0),v(1.3f,3.1f,.16f),DEEP_PLATE);
   for(int k:{-1,1})bar(v(-5.4f,sign.y+.3f+k*1.2f,sign.z+.45f),v(-4.7f,sign.y+.3f+k*1.2f,sign.z+.45f),.07f,DEEP_IRON);
   auto glyph=[&](V a,V c,bool live){
     float saved=m.seed;m.seed=live?(SIGN+.5f)/16:.97f;
     for(int side:{-1,1})m.tube(f.at(a.x,a.y,side*.13f),f.at(c.x,c.y,side*.13f),.021f,.021f,live?DEEP_LAMP:DEEP_GLASS,7);
     m.seed=saved;
   };
   glyph(v(-.42f,1.25f,0),v(.42f,1.25f,0),false);glyph(v(.42f,1.25f,0),v(.1f,.5f,0),false);glyph(v(-.35f,.72f,0),v(.38f,.52f,0),false);
   glyph(v(-.4f,.1f,0),v(.4f,.1f,0),true);glyph(v(.4f,.1f,0),v(.4f,-.42f,0),true);glyph(v(-.4f,.1f,0),v(-.15f,-.42f,0),false);
   glyph(v(-.4f,-.7f,0),v(.05f,-1.2f,0),true);glyph(v(.05f,-1.2f,0),v(.43f,-.72f,0),false);

 }
 void doorhouse(){
   Dice street=d;
   V p=doorway();
   constexpr float middle=-30.35f;
   Mason a{m,60013,windows,roofs};
   a.gatehouse(facing(v(-5.02f,ground-.35f,middle),v(1,-.03f,0)),5.5f,middle-p.z,6,{BRICKWORK,ASHLAR,CALM,1.85f,lime},houses,household());
   tint();
   for(int s:{-1,1})slab(v(-5.2f,ground,p.z+s*.6f-.07f),v(-4.9f,ground+2.32f,p.z+s*.6f+.07f),DEEP_TIMBER);
   slab(v(-5.2f,ground+2.2f,p.z-.67f),v(-4.9f,ground+2.36f,p.z+.67f),DEEP_TIMBER);
   for(int s:{-1,1})slab(v(-8.4f,ground,p.z+s*1.25f-.05f),v(-5.3f,ground+3,p.z+s*1.25f+.05f),DEEP_PLASTER);
   slab(v(-8.5f,ground,p.z-1.3f),v(-8.4f,ground+3,p.z+1.3f),DEEP_PLASTER);
   slab(v(-8.4f,ground+2.9f,p.z-1.3f),v(-5.3f,ground+3,p.z+1.3f),DEEP_TIMBER);
   slab(v(-8.4f,ground-.02f,p.z-1.3f),v(-5.f,ground+.1f,p.z+1.3f),DEEP_TIMBER);
   lamp(p+v(-1.7f,2.34f,.2f),v(.09f,.13f,.09f),DOOR);
   m.tube(p+v(-1.7f,2.4f,.2f),p+v(-1.7f,2.9f,.2f),.008f,.008f,DEEP_CABLE,5);
   resume(street);
 }

 void deadEnd(){
   for(int i=0;i<9;i++)for(int j=0;j<8;j++){
     tint();
     block(facing(v(-6.4f+1.6f*i,ground+1.25f+2.5f*j,back-.3f),Z),rgb(0),v(1.62f,2.52f,.6f),j%3?DEEP_BRICK:DEEP_STONE);
   }
   wreck(v(1.5f,ground,back+2),3.4f,3.2f,16,150);
   wreck(v(-3.4f,ground,back+3),2.6f,2.2f,9,80);
 }
 static constexpr float empty=.74f;
 static constexpr U keepsWatchers=4132;
 void glowing(const Frame& f,V c,float w,float h,int kind,float key,float lost=empty){
   V p=f.at(c.x,c.y,c.z);
   bool out=rnd(U(int(4*(p.x+200)))*7919u+U(int(4*(p.y+900)))*104729u+U(int(4*(p.z+200)))*1299709u+keepsWatchers)<lost;
   if(out||kind==cavern::CABIN){m.seed=out?.5f:cavern::traced(kind,key);m.panel(p,f.x*(.5f*w),f.y*(.5f*h),out?DEEP_SHADE:CAVERN_LIFE);return;}
   int mood=key<.62f?EMBER_ROOM:key<.69f?SICK_ROOM:BLOOD_ROOM,across=std::min(14,std::max(3,int(w/.22f))),up=std::min(10,std::max(4,int(h/.22f)));
   float strength=(kind==cavern::CRACK?.46f:.2f)*(.5f+.5f*(key*37-floorf(key*37))),lampX=(key*19-floorf(key*19)-.5f)*.6f,reach=.32f*fminf(1.4f,h);
   for(int i=0;i<across;i++)for(int j=0;j<up;j++){
     float x=((i+.5f)/across-.5f),y=((j+.5f)/up-.5f),dx=(x-lampX)*w/reach,dy=(y-.24f)*h/reach;
     m.seed=glowSeed(mood,strength*(.06f+.9f/(1+dx*dx+dy*dy))*(i%2?.86f:1));
     m.panel(p+f.x*(x*w)+f.y*(y*h),f.x*(.5f*w/across),f.y*(.5f*h/up),CAVERN_LIFE);
   }
   if(w>1.6f)return;
   m.seed=.4f;
   m.panel(p+f.z*.06f,f.x*.025f,f.y*(.5f*h),DEEP_TIMBER);
   m.panel(p+f.z*.06f+f.y*(.12f*h),f.x*(.5f*w),f.y*.022f,DEEP_TIMBER);
 }
 void watcher(const Frame& f,float tall,float lean){
   Frame g=f.tilted(Z,lean);
   m.seed=.5f;
   auto limb=[&](V a,V b,float r,float q){m.tube(g.at(a.x,a.y,a.z),g.at(b.x,b.y,b.z),r,q,DEEP_SHADE,9);};
   limb(v(0,tall-.26f,0),v(0,tall-.15f,0),.062f,.092f);limb(v(0,tall-.15f,0),v(0,tall-.06f,0),.092f,.098f);
   limb(v(0,tall-.06f,0),v(0,tall,0),.098f,.05f);limb(v(0,tall-.36f,0),v(0,tall-.22f,0),.075f,.055f);
   for(int s:{-1,1}){limb(v(s*.03f,tall-.31f,0),v(s*.205f,tall-.4f,0),.07f,.062f);limb(v(s*.205f,tall-.4f,0),v(s*.235f,tall-.75f,.02f),.062f,.05f);}
   block(g,v(0,tall-.75f,0),v(.38f,.76f,.2f),DEEP_SHADE);
 }
 void tenants(){resume(d);}

 int perched=0;
 void perch(float wall,int s,float y,float z,float w,float h,float deep){
   Dice street=d;
   const Lodging* who=nullptr;
   for(const Tenant& t:lodgers)if(t.at.house==PERCHES+perched)who=&t.room;
   Shed{m,U(6007+389*perched),windows,roofs}.hut(facing(v(s*wall,y,z),X*float(-s)),w,h,deep,who,PERCHES+perched);
   perched++;
   resume(street);
 }
 void festoon(V a,V b,float sag,int bulbs,float alight){
   wire(a,b,sag,.011f,16);
   for(int i=1;i<bulbs;i++){
     float t=(i+some(-.2f,.2f))/bulbs;
     V p=mix(a,b,t)-Y*(4*sag*t*(1-t)+.07f);
     bool live=d()<alight;
     m.seed=live?cavern::traced(cavern::CABIN,d()):.4f;
     m.box(p,v(.055f,.09f,.055f),live?CAVERN_LIFE:DEEP_GLASS);
   }
 }
 void behind(const Roof& r){
   auto wall=[&](const Frame& f,float width){
     int bays=std::max(1,int(width/2.9f)),floors=std::max(1,int(r.high/3.4f));
     for(int i=0;i<bays;i++)for(int j=0;j<floors;j++){
       float pick=d(),wide=some(.7f,1.25f),high=some(1,1.7f);
       if(pick>.62f)continue;
       Frame g=f.moved((i+.5f)*width/bays-.5f*width+some(-.2f,.2f),(j+.5f)*r.high/floors,.03f);
       if(pick<.15f)glowing(g,rgb(0),wide,high,d()<.6f?cavern::ROOM:cavern::CRACK,d());
       else{m.seed=.5f;m.panel(g.o,g.x*(.5f*wide),g.y*(.5f*high),DEEP_SHADE);}
       tint(0,.4f);
       block(g,v(0,-.5f*high-.08f,.06f),v(wide+.3f,.14f,.22f),DEEP_STONE);block(g,v(0,.5f*high+.08f,.04f),v(wide+.3f,.14f,.16f),DEEP_STONE);
     }
   };
   wall(facing(r.f.at(0,0,r.rear),r.f.z*-1.f),r.width);
   for(int s:{-1,1})wall(facing(r.f.at(s*.5f*r.width,0,.5f*(r.front+r.rear)),r.f.x*float(s)),r.front-r.rear);
   int sheds=2+d.choose(3);
   for(int k=0;k<sheds;k++){
     V size=v(some(2,4.2f),some(2,2.7f),some(2,3.6f));
     Frame f=level(r.f.at(some(-.36f,.36f)*r.width,r.high,mix(r.rear+2.2f,r.front-2.2f,d())),some(-.3f,.3f)+PI/2*d.choose(4));
     tint();block(f,v(0,.5f*size.y,0),size,d()<.6f?DEEP_SHEET:DEEP_TIMBER);
     tint();sheet(f.moved(0,size.y+.12f,0).tilted(X,PI/2+some(.06f,.2f)),size.x+.6f,size.z+.7f,DEEP_SHEET,.3f);
     if(d()<.55f)glowing(f.moved(0,.55f*size.y,.5f*size.z+.03f),rgb(0),some(.5f,1.1f),some(.5f,.9f),cavern::CRACK,d());
     if(d()<.55f)glowing(facing(f.at(.5f*size.x+.03f,.55f*size.y,0),f.x),rgb(0),some(.5f,1.1f),some(.5f,.9f),cavern::ROOM,d());
   }
   V mast=r.f.at(some(-.4f,.4f)*r.width,r.high,mix(r.rear+1,r.front-1,d())),head=mast+Y*some(2.6f,4.4f);
   bar(mast,head,.09f,DEEP_IRON);
   m.seed=cavern::traced(d()<.7f?cavern::FLARE:cavern::SICK,d());m.box(head+Y*.1f,rgb(.17f),CAVERN_LIFE);
   V line=r.f.at(some(-.4f,.4f)*r.width,r.high+some(1.9f,2.6f),r.rear+1.4f);
   wire(head-Y*.5f,line,.4f,.012f,8);bar(line-Y*2.6f,line,.07f,DEEP_TIMBER);
   for(int k=1;k<5;k++)if(d()<.7f)rag(mix(head-Y*.5f,line,k/5.f)-Y*.3f,unit(v(line.x-head.x,0,line.z-head.z)),some(.4f,.9f),some(.6f,1.4f));
 }
 void gables(){
   constexpr float approach=-30,storey=3.6f;
   Kit g{m,Dice{88117}};
   for(const Roof& r:roofs)for(int s:{-1,1}){
     Frame f=facing(r.f.at(s*.5f*r.width,0,.5f*(r.front+r.rear)),r.f.x*float(s));
     if(f.z.z>-.9f||f.o.z<approach)continue;
     float w=r.front-r.rear,high=r.high;
     for(int k=0;k<3;k++){
       float x=(-.3f+.3f*k+g.some(-.08f,.08f))*w,tall=g.some(2.6f,6.2f),wide=g.some(2.4f,4.4f);
       g.tint(.55f,1);
       g.block(f,v(x,g.some(.12f,.8f)*high,.03f),v(wide,tall,.07f),k%2?DEEP_SHEET:DEEP_PLASTER);
     }
     for(float y=storey;y<high-1;y+=storey){g.tint(.4f,.9f);g.block(f,v(0,y,.1f),v(w+.1f,.24f,.24f),DEEP_STONE);}
     for(int k=0;k<3;k++){
       float x=(-.36f+.34f*k+g.some(-.06f,.06f))*w,wide=g.some(1.1f,2.f),deep=g.some(.45f,.8f),top=high+g.some(1.3f,3.6f);
       g.tint(.1f,.9f);
       g.block(f,v(x,.5f*top-3,.5f*deep),v(wide,top+6,deep),DEEP_BRICK);
       g.tint(.4f,.9f);
       g.block(f,v(x,top+.1f,.5f*deep),v(wide+.3f,.24f,deep+.3f),DEEP_STONE);
       int pots=2+g.d.choose(3);
       for(int i=0;i<pots;i++){g.tint();m.drum(f.at(x+((i+.5f)/pots-.5f)*wide,top+.2f,.5f*deep),g.some(.5f,1.1f),.17f,.13f,DEEP_BRICK,9);}
     }
     for(float x=-.5f*w;x<.5f*w-.6f;){
       float wide=g.some(.8f,2.2f);
       if(g.d()<.76f){g.tint();float tall=g.some(.3f,1.1f);g.block(f,v(x+.5f*wide,high+.5f*tall,-.14f),v(wide-.05f,tall,.36f),DEEP_BRICK);}
       x+=wide;
     }
     for(int k=0;k<2;k++){
       float x=(-.19f+.35f*k+g.some(-.04f,.04f))*w,round=g.some(.11f,.22f);
       g.tint();
       g.trunk(f.at(x,-4,round+.12f),f.at(x,high+g.some(.6f,1.8f),round+.12f),round,DEEP_IRON,storey,10);
     }
     Frame legs=f.moved(g.some(-.2f,.2f)*w,high,-3.2f);
     float up=g.some(1.6f,3),round=g.some(1.1f,1.5f);
     g.tint(.2f,.6f);
     for(int i:{-1,1})for(int j:{-1,1})g.bar(legs.at(i*.8f*round,0,j*.8f*round),legs.at(i*.7f*round,up,j*.7f*round),.16f,DEEP_IRON);
     for(int i:{-1,1})g.bar(legs.at(-i*.8f*round,.2f,-.8f*round),legs.at(i*.7f*round,up-.1f,-.7f*round),.09f,DEEP_IRON);
     m.drum(legs.at(0,up,0),2.3f,round,round,DEEP_PLATE,16);
     m.drum(legs.at(0,up+2.3f,0),.7f,1.08f*round,.08f,DEEP_SHEET,16);
   }
 }
 void pillars(){
   Dice street=d;
   struct Corner{float x,z;int storeys,wounded;};
   for(Corner c:{Corner{-8.1f,12.1f,3,1},{8.1f,12.1f,5,2},{8.1f,-12.1f,6,1},{-8.1f,-12.1f,8,3}})
     Shed{m,U(24007+31*c.storeys),windows,roofs}.pillar(c.x,c.z,c.storeys,c.wounded);
   guardroom(-8.1f,12.1f,3);
   d=street;
 }
 void guardroom(float x,float z,int storeys){
   Shed a{m,31337,windows,roofs};
   float top=ground-.3f+2.55f*storeys,side=x<0?1.f:-1.f;
   for(int k=0;k<9;k++)a.rebar(v(x+a.some(-.95f,.95f),top-.1f,z+a.some(-.95f,.95f)),unit(v(a.some(-.5f,.5f),1.3f,a.some(-.5f,.5f))),a.some(.5f,1.9f));
   Frame front=facing(v(x,ground-.3f,z-1.05f),Z*-1.f);
   constexpr Lodging guard{EMBER_ROOM,STANDING,true,.22f,.8f};
   a.hut(front.moved(0,2.62f,.1f),2.3f,2.15f,1.15f,&guard,GUARDROOM);
   for(int k:{-1,1})a.bar(front.at(.62f+k*.21f,.2f,1.55f),front.at(.62f+k*.21f,2.75f,1.35f),.05f,DEEP_IRON);
   for(float y=.6f;y<2.7f;y+=.34f)if(a.chance(.86f))a.bar(front.at(.41f,y,1.51f),front.at(.83f,y+a.some(-.04f,.04f),1.51f),.035f,DEEP_IRON);
   Frame shed=level(v(x-side*.12f,top,z+.1f),PI+.12f);
   constexpr Lodging loft{EMBER_ROOM,NOBODY,true,-.2f,.8f};
   a.hut(shed.moved(0,.1f,-.7f),1.9f,1.7f,1.5f,&loft,GUARDROOM+1);
   wire(v(x,top+1.85f,z),v(x-side*1.7f,top+5,z-2.4f),.3f,.012f,8);
 }
 void squatters(){
   for(int k=0;k<14;k++)d();
   Frame hut=level(v(8.6f,ground,39),PI-.16f);
   float w=3.6f,h=2.3f,deep=2.8f;
   tint();block(hut,v(0,.5f*h,-deep),v(w,h,.12f),DEEP_SHEET);
   for(int s:{-1,1}){tint();block(hut,v(s*.5f*w,.5f*h,-.5f*deep),v(.12f,h,deep),DEEP_SHEET);tint();block(hut,v(s*.36f*w,.5f*h,0),v(.3f*w,h,.1f),DEEP_TIMBER);}
   tint();sheet(hut.moved(0,h+.1f,-.5f*deep).tilted(X,PI/2-.1f),w+.7f,deep+.9f,DEEP_SHEET,.2f);
   glowing(hut,v(0,.5f*h,-deep+.1f),w-.3f,h-.1f,cavern::ROOM,.31f,0);
   watcher(hut.moved(.2f,-.42f,-1.5f),1.72f,.05f);
   festoon(hut.at(-.5f*w,h+.2f,.3f),hut.at(-.5f*w-2.2f,h+1.2f,1.6f),.2f,5,.45f);
   bar(hut.at(-.5f*w-2.2f,0,1.6f),hut.at(-.5f*w-2.2f,h+1.3f,1.6f),.09f,DEEP_TIMBER);
 }
 void residents(){
   Dice street=d;float sewn=seedling;
   d=Dice{51871};
   tenants();
   struct Nest{float wall;int s;float y,z,w,h;};
   for(Nest n:{Nest{5.25f,1,5.6f,-51.4f,2.9f,2.2f},{5.2f,1,8.2f,-50.6f,2.3f,2.1f},{4.9f,-1,7.4f,-51.2f,2.6f,2.2f},{5.2f,-1,5.9f,-42.4f,3.1f,2.2f},{5.1f,-1,8.4f,-41.8f,2.4f,2.f},
     {4.9f,-1,10.8f,-35.6f,2.7f,2.2f},{5.05f,1,6.2f,-33.4f,3.f,2.3f},{5.f,1,8.8f,-32.6f,2.2f,2.1f},{5.f,1,11.4f,-34.6f,2.5f,2.2f},{5.5f,-1,6.4f,-23.4f,3.2f,2.3f},{5.4f,-1,9.f,-22.6f,2.4f,2.1f},
     {5.2f,1,7.f,-22.6f,2.8f,2.2f},{5.15f,1,12.4f,-24.4f,2.4f,2.1f},{10.f,-1,6.6f,-6.2f,3.4f,2.4f},{9.9f,-1,9.4f,-5.4f,2.6f,2.2f},{10.f,1,8.2f,3.f,3.2f,2.3f},{9.9f,1,11.f,2.2f,2.4f,2.1f},{9.7f,-1,13.2f,9.6f,3.f,2.2f}})
     perch(n.wall,n.s,ground+n.y,n.z,n.w,n.h,some(1.2f,1.7f));
   for(int i=0;i<34;i++){
     float z=some(-52,-18),y=ground+some(6.6f,19);
     carried(v(-4.8f,y,z),v(4.8f,y+some(-2,2),z+some(-4,4)),some(.2f,1.6f),some(.008f,.024f),14);
   }
   for(int s:{-1,1})for(int i=0;i<12;i++){
     float z=some(-15,4),y=ground+some(4.5f,20);
     carried(v(s*9.7f,y,z),v(s*9.6f,y+some(-1,1),z+some(3,8)),some(.2f,.9f),some(.01f,.024f),9);
   }
   for(int i=0;i<9;i++){
     float z=mix(-51.f,-19.f,(i+d())/9),y=ground+some(6.2f,12.5f);
     V a=v(-4.7f,y,z),b=v(4.7f,y+some(-.7f,.7f),z+some(-1.2f,1.2f));
     wire(a,b,.42f,.01f,12);
     float t=some(.08f,.2f);
     while(t<.88f){float w=some(.35f,.95f);if(d()<.76f)rag(mix(a,b,t)-Y*(1.68f*t*(1-t)),X,w,some(.5f,1.5f));t+=(w+some(.06f,.5f))/9.4f;}
   }
   festoon(v(-4.8f,ground+5.4f,-45.2f),v(4.9f,ground+6.1f,-43.6f),.7f,12,.3f);
   festoon(v(-4.8f,ground+7.2f,-26.4f),v(4.9f,ground+6.4f,-24.2f),.8f,12,.25f);
   festoon(v(-9.6f,ground+7.4f,-13.f),v(-9.5f,ground+6.8f,2.4f),.9f,16,.25f);
   for(const Roof& r:roofs)behind(r);
   squatters();
   pillars();
   gables();
   d=street;seedling=sewn;
 }
 void build(){
   size_t first=m.faces.size();
   pavement();
   deadEnd();
   house(-1,-64,-55,5.7f,.045f,6,1,1);
   house(-1,-55,-46,5.1f,.065f,5,0,2);
   house(-1,-46,-38,5.5f,.03f,6,3,4);
   house(-1,-38,-33.1f,5.2f,.05f,5,1,3);
   doorhouse();
   house(-1,-27.6f,-17.5f,5.9f,.055f,5,0,7);
   house(1,-64,-55,5.6f,.04f,5,0,1);
   house(1,-55,-45,5.5f,.06f,6,1,2);
   house(1,-45,-37.4f,6.5f,.05f,5,3,3);
   house(1,-37.4f,-29,5.3f,.04f,6,0,5);
   house(1,-29,-17.5f,5.6f,.05f,5,1,9);
   plaza();
   bridge();
   Salvage{m,7247}.wheel();d.s+=wheelDice;
   Salvage{m,7253}.leftBehind();Salvage{m,7283}.sandbags();Salvage{m,7297}.causeway();
   Salvage{m,7307}.pole(v(3.5f,ground-.1f,-19.8f),.12f,.13f,7.4f);
   avenue(25,4,26,beyond);
   yards();
   floodlight(GOLD,v(greatX,ground+215,greatZ));
   floodlight(BRAZIER,v(greatX,ground+110,greatZ));
   overhead();
   props();
   residents();
   grained(m,first);
 }
};
}
