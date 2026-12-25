#pragma once
#include "trade_kit.h"
#include "trading.h"

namespace trade {
constexpr float boardTop=traders::counterTop+.078f,fasciaU=2.27f,railDrop=.71f;
enum Front{BOARDS,TILES,SHEET,HANGING,SHELVED};
FN Front frontOf(Trade t){
 switch(t){
 case NOODLES:case TEA:return BOARDS;
 case STEAMER:case BAKERY:return TILES;
 case FISH:case REPAIRS:return SHEET;
 case SPICE:return HANGING;
 default:return SHELVED;
 }
}
struct Shopfitter : Kit {
 Trade t;
 float half;
 Shopfitter(Mesh& mesh,int i,int sd):Kit(mesh,i,sd,5),t(tradeOf(i,sd)),half(.5f*s.length){}

 bool weighed(float z)const{
   return traders::weighedHere(index,side,3)&&fabsf(z-3*s.length*.102f)<.53f;
 }
 bool belled(float z)const{
   return traders::teaBell(index,side)&&fabsf(z-.24f*s.length)<.29f;
 }
 template<class Put> void along(float from,float to,float pitch,Put put){
   int count=int((to-from)/pitch);
   float step=(to-from)/count;
   for(int k=0;k<count;k++){
     float z=from+(k+.5f)*step;
     if(!weighed(z))put(z,step,k);
   }
 }

 void worktop(){
   Ware slabKind=t==FISH||t==STEAMER?TIN:t==BAKERY?TILE:TIMBER;
   ware(slabKind,t==BAKERY?.31f:.13f+.6f*s.finish);
   float mid=.5f*(traders::innerEdge+traders::outerEdge),wide=traders::outerEdge-traders::innerEdge;
   box(at(mid,traders::counterTop-.07f,0),wide,.14f,s.length);
   ware(t==FISH?TIN:IRONWORK,.8f);
   box(at(traders::outerEdge-.017f,traders::counterTop-.023f,0),.031f,.05f,s.length-.04f);
   for(int j=-4;j<=4;j++){
     ware(t==FISH||t==STEAMER?TIN:TIMBER,d());
     box(at(1.83f,traders::counterTop+.039f,j*s.length*.102f),.932f,.078f,.0957f*s.length);
   }
 }
 void carcass(){
   ware(t==REPAIRS||t==FISH?IRONWORK:TIMBER,.31f);
   bool open=frontOf(t)==SHELVED;
   float outer=open?1.61f:fasciaU-.031f,inner=1.295f;
   box(at(.5f*(inner+outer),.71f,0),outer-inner,1.02f,s.length-.3f);
   ware(IRONWORK,.13f);
   box(at(fasciaU-.13f,.257f,0),.16f,.113f,s.length-.34f);
 }
 void flank(){
   float z=-half+.143f,mid=.5f*(1.31f+fasciaU),wide=fasciaU-1.31f;
   ware(t==FISH?TIN:PAINTWORK,t==TEA||t==FRUIT?.3f:t==REPAIRS?.55f:.06f);
   for(int k=0;k<5;k++)box(at(mid+(k-2)*.2f*wide,.73f,z+swing(.004f)),.2f*wide-.009f,.94f,.027f);
   ware(TIMBER,.37f);
   for(float y:{.31f,1.13f})box(at(mid,y,z-.019f),wide,.077f,.026f);
   for(int e:{-1,1})box(at(mid+e*.5f*(wide-.07f),.72f,z-.019f),.07f,.9f,.026f);
   ware(CARD,d());
   box(at(mid+swing(.13f),.81f+swing(.07f),z-.021f),.27f,.35f,.007f);
   ware(CARD,d());
   box(at(mid+.23f+swing(.05f),.63f,z-.024f),.17f,.21f,.007f);
 }
 void room(){
   int count=int(s.length/.37f);
   float pitch=(s.length-.05f)/count,high=.87f*s.top;
   bool painted=t!=REPAIRS&&t!=FISH;
   for(int k=0;k<count;k++){
     ware(painted&&k%5!=2?PAINTWORK:TIMBER,(t==TEA||t==GREENS?.3f:t==POTS||t==NOODLES?.8f:.55f)+swing(.05f));
     box(at(-1.957f+swing(.005f),.5f*(high+.2f),(k+.5f)*pitch-.5f*s.length+.025f),.033f,high-.2f,pitch-.013f);
   }
   ware(TIMBER,.4f);
   for(float y:{.31f,2.93f})if(y<high)box(at(-1.93f,y,0),.031f,.11f,s.length-.07f);
   for(int k=-7;k<=7;k++){
     ware(TIMBER,d());
     box(at(-.35f+.19f*k,.217f,0),.137f,.031f,s.length-.17f);
   }
 }
 void facade(){
   float span=s.length-.3f,low=.31f,high=1.17f;
   switch(frontOf(t)){
   case BOARDS:{
     int count=int(span/.173f);
     float pitch=span/count,dye=t==TEA?.9f:.07f;
     for(int k=0;k<count;k++){
       ware(t==TEA||k%7==3?TIMBER:PAINTWORK,(t==TEA?.4f+.23f*d():dye)+swing(.06f));
       box(at(fasciaU+swing(.006f),.5f*(low+high),(k+.5f)*pitch-.5f*span),.037f,high-low,pitch-.011f);
     }
     ware(TIMBER,.31f);
     for(float y:{.41f,1.07f})box(at(fasciaU+.03f,y,0),.031f,.093f,span);
     ware(BRASSWARE,.3f);
     pipe(at(fasciaU+.11f,.49f,-.47f*span),at(fasciaU+.11f,.49f,.47f*span),.021f,.021f);
     for(float q:{-.44f,-.15f,.15f,.44f})pipe(at(fasciaU,.49f,q*span),at(fasciaU+.11f,.49f,q*span),.017f,.017f,6);
     break;}
   case TILES:{
     ware(TILE,t==STEAMER?.1f:.4f);
     box(at(fasciaU,.5f*(low+high),0),.041f,high-low,span);
     ware(TILE,t==STEAMER?.4f:.9f);
     for(float y:{.36f,1.12f})box(at(fasciaU+.017f,y,0),.029f,.083f,span+.02f);
     ware(BRASSWARE,.6f);
     for(int e:{-1,1})box(at(fasciaU+.013f,.5f*(low+high),e*.5f*span),.053f,high-low,.041f);
     break;}
   case SHEET:{
     int count=int(span/1.13f);
     float pitch=span/count;
     for(int k=0;k<count;k++){
       float z=(k+.5f)*pitch-.5f*span;
       bool painted=t==REPAIRS&&k%3!=1;
       ware(painted?PAINTWORK:TIN,painted?.31f+.17f*(k%2):d());
       box(at(fasciaU,.5f*(low+high),z),.029f,high-low,pitch-.017f);
       ware(TIN,d());
       for(int j=0;j<(t==FISH?4:2);j++){
         float y=low+(j+.5f)*(high-low)/(t==FISH?4:2);
         if(t==FISH)pipe(at(fasciaU+.017f,y,z-.45f*pitch),at(fasciaU+.017f,y,z+.45f*pitch),.0191f,.0191f,6);
         else{
           ware(painted?PAINTWORK:TIN,painted?.33f+.17f*(k%2):.4f);
           box(at(fasciaU+.026f,y,z),.027f,.37f,pitch-.13f);
           ware(IRONWORK,.9f);
           box(at(fasciaU+.057f,y+.09f,z),.031f,.027f,.21f);
           ware(CARD,.1f);
           box(at(fasciaU+.043f,y-.01f,z),.009f,.079f,.17f);
         }
       }
     }
     break;}
   case HANGING:{
     int count=int(span/.137f);
     float pitch=span/count;
     auto fold=[&](int k,float y){
       float a=2.1f*k+.37f*sinf(k*.7f),flare=1.21f-y;
       return at(fasciaU+.027f+(.017f+.031f*flare)*sinf(a)+.013f*flare,y+.013f*sinf(.9f*k),k*pitch-.5f*span);
     };
     for(int k=0;k<count;k++){
       ware(LINEN,(k/3)%2?.31f:.09f);
       for(int j=0;j<3;j++){
         float a=1.21f-.29f*j,b=a-.29f;
         m.quad(fold(k,a),fold(k+1,a),fold(k+1,b),fold(k,b),TRADE_WARE);
       }
     }
     ware(TIMBER,.3f);
     pipe(at(fasciaU+.03f,1.2f,-.5f*span),at(fasciaU+.03f,1.2f,.5f*span),.019f,.019f,6);
     break;}
   case SHELVED:{
     ware(TIMBER,.6f);
     for(float y:{.33f,.77f})box(at(1.94f,y,0),.71f,.037f,span);
     int bays=int(span/1.09f);
     float pitch=span/bays;
     for(int k=0;k<=bays;k++){
       ware(TIMBER,.2f+.5f*d());
       box(at(1.95f,.73f,k*pitch-.5f*span),.7f,.89f,.047f);
     }
     for(int k=0;k<bays;k++)for(int row=0;row<2;row++)display((k+.5f)*pitch-.5f*span,row?.79f:.35f,pitch,k*2+row);
     break;}
   }
 }
 void display(float z,float y,float pitch,int k){
   if(t==POTS){
     for(int j:{-1,1}){
       V o=at(2.03f+swing(.05f),y,z+j*.23f*pitch);
       if((k+j)%3==0)jar(o,.13f+.03f*d(),.27f,CLAYWARE,d());
       else if((k+j)%3==1)pan(o+Y*.02f,.17f,.13f,ENAMELWARE,d(),false);
       else bowl(o,.15f,d(),3);
     }
     return;
   }
   float w=.89f*pitch;
   V o=at(2.05f,y,z);
   crate(o,.49f,.19f,w,d());
   if(t==FRUIT)heap(o+Y*.09f,.45f,w-.06f,.053f,1,RIND,.125f+.25f*(hash32(key(k))%4),.09f);
   else greens(o+Y*.09f,.43f,w-.07f,k);
 }
 U key(int k)const{return keyOf(index,side,k+61);}

 void pan(V o,float r,float h,Ware kind,float tone,bool lid=true){
   ware(kind,tone);
   turned(o,{{.87f*r,0},{r,.13f*h},{r,h},{1.07f*r,1.03f*h},{.94f*r,h},{.91f*r,.2f*h},{0,.17f*h}},12);
   ware(IRONWORK,.4f);
   for(int e:{-1,1})box(o+v(0,.79f*h,e*1.13f*r),.09f,.023f,.27f*r);
   if(!lid)return;
   ware(TIN,tone);
   turned(o+Y*(1.03f*h),{{1.05f*r,0},{.83f*r,.043f},{.2f*r,.071f},{0,.074f}},12);
   ware(IRONWORK,.1f);
   ball(o+Y*(1.03f*h+.091f),.027f,1,6);
 }
 void cauldron(V o,float r,float h){
   ware(TIN,.13f+.3f*d());
   turned(o,{{.93f*r,0},{r,.07f*h},{r,h},{1.06f*r,1.02f*h},{.95f*r,1.01f*h},{.94f*r,.83f*h}},14);
   ware(BROTH,.1f+.2f*d());
   disc(o+Y*(.84f*h),.95f*r,14);
   ware(IRONWORK,.6f);
   for(int e:{-1,1})box(o+v(0,.76f*h,e*1.09f*r),.12f,.031f,.07f);
   ware(TIN,.7f);
   V dip=o+v(.3f*r,.81f*h,.2f*r);
   pipe(dip,dip+v(.13f,.37f,.19f),.0123f,.0123f,5);
 }
 void served(V o,float r){
   bowl(o,r,d());
   ware(BROTH,d());
   disc(o+Y*(.61f*r),.84f*r,10);
   ware(CRUST,.93f);
   ball(o+v(swing(.2f*r),.57f*r,swing(.2f*r)),.51f*r,.47f,7);
   ware(LEAFAGE,.1f+.5f*d());
   for(int k=0;k<3;k++)box(o+v(swing(.45f*r),.81f*r,swing(.45f*r)),.051f,.013f,.033f,3*d());
 }
 void steamer(V o,float r,int tiers,bool open){
   for(int k=0;k<tiers;k++){
     ware(BAMBOO,.05f+.2f*d()+.25f*(k%2));
     V p=o+Y*(.107f*k)+v(swing(.013f),0,swing(.013f));
     turned(p,{{r,0},{r,.087f},{1.04f*r,.09f},{1.04f*r,.107f},{.93f*r,.107f},{.92f*r,.06f}},14);
   }
   V p=o+Y*(.107f*tiers);
   if(open){
     ware(LINEN,.9f);
     disc(p-Y*.04f,.93f*r,14);
     for(int k=0;k<7;k++){
       float a=k*PI/3,reach=k==6?0:.57f*r;
       ware(CRUST,.93f+.04f*d());
       turned(p+v(cosf(a)*reach,-.04f,sinf(a)*reach),{{.23f*r,0},{.27f*r,.03f},{.16f*r,.07f},{0,.079f}},7);
     }
   }else{
     ware(BAMBOO,.6f);
     turned(p,{{1.05f*r,0},{1.03f*r,.041f},{.6f*r,.083f},{0,.09f}},14);
     ware(BAMBOO,.9f);
     box(p+Y*.107f,.05f,.043f,.17f);
   }
 }
 void teapot(V o,float r,float tone){
   ware(GLAZE,tone);
   turned(o,{{.55f*r,0},{.93f*r,.29f*r},{r,.67f*r},{.81f*r,1.13f*r},{.39f*r,1.33f*r},{.37f*r,1.39f*r},{0,1.44f*r}},12);
   ball(o+Y*(1.53f*r),.14f*r,1,6);
   float turn=6*d();
   V a=v(cosf(turn),0,sinf(turn));
   pipe(o+a*(.83f*r)+Y*(.53f*r),o+a*(1.47f*r)+Y*(1.21f*r),.21f*r,.1f*r,7);
   V last=o-a*(.8f*r)+Y*(1.07f*r);
   for(int k=1;k<=4;k++){
     float q=PI*k/4;
     V p=o-a*(r*(.8f+.57f*sinf(q)))+Y*(r*(.7f+.37f*cosf(q)));
     bar(last,p,.13f*r);
     last=p;
   }
 }
 void urn(V o){
   ware(BRASSWARE,.1f);
   turned(o,{{.17f,0},{.13f,.05f},{.21f,.13f},{.24f,.31f},{.21f,.47f},{.13f,.53f},{.15f,.55f},{.05f,.63f},{0,.66f}},14);
   ware(IRONWORK,.4f);
   ball(o+Y*.69f,.035f,1,6);
   V out=street();
   ware(BRASSWARE,.6f);
   pipe(o+out*.2f+Y*.17f,o+out*.33f+Y*.17f,.023f,.019f,7);
   pipe(o+out*.31f+Y*.17f,o+out*.31f+Y*.11f,.017f,.015f,6);
   for(int e:{-1,1}){
     bar(o+v(0,.37f,e*.22f),o+v(0,.41f,e*.31f),.027f);
     bar(o+v(0,.41f,e*.31f),o+v(0,.31f,e*.31f),.031f);
   }
 }
 void melon(V o,float r,float tone){
   V axis=unit(v(.5f*street().x,.71f,-.5f+swing(.2f))),x=unit(cross(axis,X)),z=cross(axis,x);
   ware(RIND,.83f);
   V c=o+Y*(.71f*r);
   turned(c,axis*-1.f,{{r,0},{.86f*r,.51f*r},{.45f*r,.89f*r},{0,r}},12);
   for(int k=0;k<12;k++){
     float a=2*PI*k/12,b=2*PI*(k+1)/12;
     auto rim=[&](float q,float e){return c+(x*cosf(q)+z*sinf(q))*(e*r);};
     ware(FLESH,.61f);
     m.quad(rim(a,.86f),rim(a,1),rim(b,1),rim(b,.86f),TRADE_WARE);
     ware(FLESH,tone);
     m.tri(c,rim(a,.86f),rim(b,.86f),TRADE_WARE);
   }
 }
 void bunch(V o,float r,float h,float tone){
   ware(LEAFAGE,tone);
   turned(o,{{.31f*r,0},{.57f*r,.41f*h},{r,.83f*h},{.61f*r,h},{0,.91f*h}},7);
 }
 void greens(V o,float du,float dz,int k){
   int sort=hash32(key(k))%5;
   if(sort==0)heap(o,du,dz,.071f,1,LEAFAGE,.13f,.09f,.87f);
   else if(sort==1)heap(o,du,dz,.043f,2,ROOTS,.12f,.09f);
   else if(sort==2)heap(o,du,dz,.047f,2,ROOTS,.4f,.09f,.83f);
   else if(sort==3)heap(o,du,dz,.043f,2,RIND,.09f,.06f);
   else{
     int nu=int(du/.15f),nz=int(dz/.14f);
     for(int i=0;i<nu;i++)for(int j=0;j<nz;j++)
       bunch(o+v((i-.5f*(nu-1))*.15f,0,(j-.5f*(nz-1))*.14f),.081f,.19f+.05f*d(),.1f+.6f*d());
   }
 }
 void loaf(V o,float length,float r,float turn){
   V a=v(cosf(turn),0,sinf(turn));
   ware(CRUST,.05f+.6f*d());
   turned(o-a*(.5f*length)+Y*(.71f*r),a,{{0,0},{.67f*r,.07f*length},{r,.29f*length},{r,.71f*length},{.67f*r,.93f*length},{0,length}},8);
 }
 void fish(V o,float length,float turn,float tone){
   V a=v(cosf(turn),0,sinf(turn)),w=v(-a.z,0,a.x);
   constexpr int rings=6,n=7;
   const float girth[rings+1]={.02f,.67f,1,.93f,.59f,.21f,.13f};
   auto point=[&](int k,int i){
     float g=girth[k]*.137f*length,q=2*PI*i/n,x=(float(k)/rings-.5f)*.83f*length;
     return o+a*x+w*(g*cosf(q))+Y*(.047f*length+.51f*g*sinf(q));
   };
   ware(SCALES,tone);
   for(int k=0;k<rings;k++)for(int i=0;i<n;i++)m.quad(point(k,i),point(k+1,i),point(k+1,i+1),point(k,i+1),TRADE_WARE);
   V tail=o+a*(.4f*length)+Y*(.051f*length),tip=o+a*(.55f*length)+Y*(.057f*length);
   m.tri(tail,tip+w*(.13f*length),tip-w*(.13f*length),TRADE_WARE);
   m.tri(tail,tip-w*(.13f*length),tip+w*(.13f*length),TRADE_WARE);
 }
 void gear(V o,V axis,float r,Ware kind,float tone){
   ware(kind,tone);
   V x=unit(cross(axis,fabsf(axis.y)<.9f?Y:X)),z=cross(axis,x);
   turned(o,axis,{{r,0},{r,.05f},{.41f*r,.05f},{.37f*r,.077f},{0,.077f}},12);
   for(int k=0;k<10;k++){
     float a=2*PI*k/10;
     V e=x*cosf(a)+z*sinf(a);
     slab(o+e*(1.07f*r)+axis*.025f,e*(.11f*r),axis*.023f,cross(axis,e)*(.13f*r));
   }
 }
 void coil(V o,float r,float tone){
   ware(PLASTIC,tone);
   for(int k=0;k<3;k++){
     constexpr int n=11;
     for(int i=0;i<n;i++){
       auto p=[&](int j){float a=2*PI*j/n;return o+v(cosf(a)*r*(1-.05f*k),.027f+.047f*k,sinf(a)*r*(1-.05f*k));};
       m.beam(p(i),p(i+1),.049f,TRADE_WARE);
     }
   }
 }
 void motor(V o){
   V a=Z;
   ware(PAINTWORK,.3f+.6f*d());
   turned(o+v(0,.13f,-.17f),a,{{.09f,0},{.127f,.03f},{.127f,.27f},{.09f,.3f},{0,.3f}},12);
   ware(TIN,.6f);
   for(int k=0;k<5;k++)turned(o+v(0,.13f,-.13f+.057f*k),a,{{.141f,0},{.141f,.019f},{.12f,.019f}},12);
   pipe(o+v(0,.13f,.12f),o+v(0,.13f,.21f),.021f,.021f,7);
   ware(IRONWORK,.4f);
   box(o+Y*.013f,.23f,.026f,.29f);
 }
 void till(float z){
   V o=at(1.71f,boardTop,z);
   ware(ENAMELWARE,.31f);
   box(o+Y*.067f,.41f,.134f,.37f);
   ware(BRASSWARE,.1f);
   box(o+Y*.06f+street()*.211f,.013f,.081f,.31f);
   V up=unit(Y-street()*.67f),out=unit(street()+Y*.67f);
   ware(ENAMELWARE,.36f);
   slab(o+Y*.21f-street()*.05f,up*.111f,Z*.17f,out*.05f);
   for(int i=0;i<4;i++)for(int j=0;j<3;j++){
     ware(i?CARD:PLASTIC,i?.1f:.1f+.25f*j);
     slab(o+Y*.21f-street()*.05f+out*.057f+Z*(.071f*(i-1.5f))+up*(.061f*(j-1)),up*.019f,Z*.023f,out*.011f);
   }
   ware(IRONWORK,.2f);
   box(o+Y*.39f-street()*.13f,.07f,.107f,.29f);
   ware(CARD,.6f);
   box(o+Y*.39f-street()*.091f,.009f,.077f,.24f);
 }
 void balance(V o){
   ware(IRONWORK,.7f);
   box(o+Y*.021f,.17f,.042f,.23f);
   ware(BRASSWARE,.1f);
   pipe(o,o+Y*.41f,.017f,.013f,7);
   bar(o+v(0,.4f,-.23f),o+v(0,.42f,.23f),.021f);
   for(int e:{-1,1}){
     V tip=o+v(0,.41f+.01f*e,.22f*e);
     for(int k=0;k<3;k++){
       float a=2*PI*k/3;
       bar(tip,tip+v(.097f*cosf(a),-.24f,.097f*sinf(a)),.0071f);
     }
     turned(tip-Y*.27f,{{.03f,0},{.097f,.019f},{.111f,.037f},{.1f,.034f},{0,.01f}},10);
   }
   ware(POWDER,.1f);
   turned(o+v(0,.17f,-.22f),{{.071f,0},{.03f,.037f},{0,.047f}},8);
 }

 void noodles(){
   along(-half+.9f,half-.4f,.61f,[&](float z,float,int k){
     switch(k%5){
     case 0:cauldron(at(1.67f,boardTop,z),.23f,.37f);break;
     case 1:for(int j=0;j<3;j++)bowl(at(1.55f+.27f*j,boardTop,z+swing(.05f)),.127f,j*.3f,4+d.choose(4));break;
     case 2:
       tray(at(1.63f,boardTop,z),.45f,.51f,.06f,BAMBOO,.3f);
       for(int j=0;j<8;j++){ware(CRUST,.83f+.1f*d());ball(at(1.53f+.2f*(j%2),boardTop+.03f,z-.17f+.115f*(j/2)),.071f,.71f,7);}
       break;
     case 3:cauldron(at(1.63f,boardTop,z),.2f,.27f);bottle(at(2.03f,boardTop,z-.17f),.047f,.27f,.6f);bottle(at(2.06f,boardTop,z+.11f),.047f,.25f,.3f);break;
     default:
       jar(at(1.6f,boardTop,z-.11f),.09f,.23f,GLAZE,.3f);
       jar(at(1.59f,boardTop,z+.15f),.09f,.19f,GLAZE,.6f);
     }
     if(k%5!=3)served(at(2.13f+swing(.04f),boardTop,z+swing(.09f)),.129f);
     if(k%2){
       V o=at(2.17f,boardTop,z+.31f);
       ware(CLAYWARE,.4f);
       turned(o,{{.041f,0},{.047f,.12f},{.039f,.12f},{.037f,.04f}},8);
       ware(BAMBOO,.4f);
       for(int j=0;j<4;j++)bar(o+Y*.03f,o+v(swing(.05f),.23f,swing(.05f)),.011f);
     }
   });
 }
 void steaming(){
   along(-half+.9f,half-.4f,.57f,[&](float z,float,int k){
     steamer(at(1.65f,boardTop,z),.219f,2+int(hash32(key(k))%3),k%3==1);
     if(k%2)steamer(at(2.11f,boardTop,z+.09f),.143f,1+k%3,k%4==1);
     else{
       bowl(at(2.1f,boardTop,z-.1f),.1f,.1f,3+k%3);
       bottle(at(2.13f,boardTop,z+.15f),.041f,.21f,.6f);
     }
   });
 }
 void teas(){
   along(-half+.9f,half-.35f,.47f,[&](float z,float,int k){
     if(k%6==1){urn(at(1.67f,boardTop,z));}
     else if(k%6==4)for(int j=0;j<4;j++)jar(at(1.5f+.24f*(j/2),boardTop,z-.11f+.23f*(j%2)),.097f,.21f+.05f*d(),j%2?ENAMELWARE:TIN,d());
     else teapot(at(1.63f,boardTop,z),.137f+.03f*d(),d());
     if(belled(z))return;
     tray(at(2.1f,boardTop,z),.29f,.37f,.031f,TIMBER,.4f);
     float tone=d();
     for(int j=0;j<6;j++)cup(at(2.03f+.13f*(j%2),boardTop+.023f,z-.12f+.12f*(j/2)),.045f,tone);
   });
 }
 void fruits(bool sweet){
   along(-half+.85f,half-.17f,.77f,[&](float z,float step,int k){
     U pick=hash32(key(k+17));
     for(int row=0;row<2;row++){
       float lift=row?0:.14f;
       V o=at(row?2.07f:1.6f,boardTop+lift,z);
       if(!row){ware(TIMBER,.4f);box(o-Y*(.5f*lift),.4f,lift,step-.13f);}
       crate(o,.43f,.13f,step-.07f,d());
       if(sweet&&row&&k%3==1){
         for(int j:{-1,1})melon(o+v(0,.05f,j*.17f),.147f,j<0?.1f:.35f);
         ware(RIND,.87f);
         continue;
       }
       if(sweet)heap(o+Y*.04f,.39f,step-.13f,(pick>>(2*row))%3==0?.067f:.052f,2,RIND,.125f+.25f*((pick>>(3*row))%4),.08f);
       else greens(o+Y*.04f,.39f,step-.13f,k*2+row+40);
     }
     price(at(2.29f,boardTop+.09f,z+.27f*step),.21f);
   });
 }
 void breads(){
   along(-half+.9f,half-.17f,.71f,[&](float z,float step,int k){
     V back=at(1.6f,boardTop,z),front=at(2.07f,boardTop,z);
     tray(back,.43f,step-.07f,.05f,k%2?TIMBER:TIN,.4f);
     if(k%3==0)for(int j=0;j<5;j++)loaf(back+v(0,.03f+.07f*(j/3),-.23f+.21f*(j%3)+.1f*(j/3)),.37f,.079f,swing(.2f));
     else if(k%3==1)heap(back+Y*.02f,.39f,step-.13f,.071f,2,CRUST,.6f,.17f,.71f);
     else for(int j=0;j<4;j++)loaf(back+v(-.09f+.19f*(j%2),.03f,-.15f+.3f*(j/2)),.21f,.097f,1.57f+swing(.3f));
     if(k%2){
       ware(BAMBOO,.6f);
       turned(front,{{.13f,0},{.19f,.17f},{.201f,.18f},{.18f,.17f},{.12f,.05f},{0,.04f}},12);
       for(int j=0;j<6;j++){
         ware(CRUST,.1f+.5f*d());
         float a=j*1.05f;
         pipe(front+v(.05f*cosf(a),.05f,.05f*sinf(a)),front+v(.13f*cosf(a),.47f+.07f*d(),.13f*sinf(a)),.034f,.023f,6);
       }
     }else{
       tray(front,.37f,step-.11f,.04f,ENAMELWARE,.05f);
       heap(front+Y*.02f,.33f,step-.17f,.053f,1,k%4?FLESH:CRUST,k%4?.31f:.4f,.17f,.61f);
     }
     price(at(2.3f,boardTop,z+.31f*step),.19f);
   });
 }
 void spices(){
   along(-half+.9f,half-.17f,.43f,[&](float z,float,int k){
     V o=at(2.03f,boardTop,z);
     float r=.171f,tone=.125f+.25f*(hash32(key(k+7))%4)+swing(.08f);
     sack(o,r,.17f,d());
     ware(POWDER,tone);
     turned(o+Y*.15f,{{.9f*r,0},{.51f*r,.09f},{.13f*r,.147f},{0,.151f}},11);
     if(k%3==0){
       ware(BRASSWARE,.6f);
       pipe(o+v(.05f,.23f,.03f),o+v(.12f,.35f,.13f),.013f,.011f,5);
     }
     if(k%5==2&&!weighed(z)){balance(at(1.6f,boardTop,z));return;}
     for(int j=0;j<2;j++)jar(at(1.5f+.21f*j,boardTop,z+swing(.05f)),.083f,.19f+.13f*d(),d()<.6f?GLAZE:CLAYWARE,d());
   });
 }
 void catches(){
   ware(TIN,.6f);
   V a=at(1.4f,boardTop+.19f,0);
   along(-half+.9f,half-.17f,1.01f,[&](float z,float step,int k){
     V o=at(1.84f,boardTop,z);
     ware(TIN,.1f+.2f*d());
     box(o+Y*.05f,.93f,.1f,step-.05f);
     V tilt=unit(street()*.95f-Y*.17f),up=unit(cross(Z,tilt));
     if(up.y<0)up=-up;
     ware(CRUSHED,d());
     constexpr int nu=5,nz=7;
     auto ice=[&](int i,int j){
       U h=hash32(key(k)+U(i*17+j*131));
       bool rim=!i||!j||i==nu||j==nz;
       return o+Y*.12f+tilt*((float(i)/nu-.5f)*.87f)+Z*((float(j)/nz-.5f)*(step-.11f))+up*(rim?0:.017f+.047f*rnd(h));
     };
     for(int i=0;i<nu;i++)for(int j=0;j<nz;j++){
       V p=ice(i,j),q=ice(i+1,j),r=ice(i+1,j+1),w=ice(i,j+1);
       if(cross(q-p,r-p).y>0){m.tri(p,q,r,TRADE_WARE);m.tri(r,w,p,TRADE_WARE);}
       else{m.tri(p,r,q,TRADE_WARE);m.tri(r,p,w,TRADE_WARE);}
     }
     int sort=hash32(key(k+3))%4;
     float face=side<0?0:PI;
     if(sort==0)for(int j=0;j<2;j++)fish(o+Y*.17f+Z*((j-.5f)*.41f),.79f,face+PI+swing(.13f),.1f);
     else if(sort==1)for(int j=0;j<8;j++)fish(o+Y*.17f+Z*((j%4-1.5f)*.21f)+tilt*((j/4-.5f)*.41f),.39f,face+PI+swing(.21f),.55f+.1f*d());
     else if(sort==2)for(int j=0;j<10;j++)fish(o+Y*.16f+Z*((j%5-2)*.17f)+tilt*((j/5-.5f)*.41f),.35f,face+PI+swing(.3f),.27f+.2f*d());
     else{
       heap(o+Y*.13f+tilt*.21f,.37f,step-.23f,.043f,2,CLAYWARE,.1f,.2f,.61f);
       for(int j=0;j<3;j++)fish(o+Y*.18f+Z*((j-1)*.27f)-tilt*.21f,.43f,face+PI+swing(.21f),.8f);
     }
     price(at(2.21f,boardTop+.09f,z+.37f*step),.23f);
   });
 }
 void repairs(){
   along(-half+.9f,half-.3f,.63f,[&](float z,float,int k){
     V back=at(1.6f,boardTop,z),front=at(2.07f,boardTop,z);
     switch(k%5){
     case 0:motor(back);break;
     case 1:for(int j=0;j<3;j++)gear(back+v(swing(.03f),.08f*j,swing(.03f)),Y,.17f-.03f*j,j%2?BRASSWARE:TIN,d());break;
     case 2:coil(back,.19f,.1f+.8f*d());break;
     case 3:
       ware(PAINTWORK,.4f);box(back+Y*.13f,.31f,.26f,.41f);
       ware(TIN,.7f);box(back+Y*.27f,.27f,.02f,.37f);
       ware(IRONWORK,.4f);bar(back+v(0,.28f,-.13f),back+v(0,.33f,-.13f),.02f);bar(back+v(0,.28f,.13f),back+v(0,.33f,.13f),.02f);bar(back+v(0,.33f,-.14f),back+v(0,.33f,.14f),.027f);break;
     default:gear(back+Y*.19f,unit(street()+Y*.3f),.19f,COPPER,.1f);
     }
     if(k%2){
       tray(front,.37f,.47f,.061f,TIN,.3f);
       for(int j=0;j<21;j++){
         ware(j%4==0?BRASSWARE:j%4==1?COPPER:j%4==2?TIN:PLASTIC,d());
         V p=front+v(swing(.15f),.034f,swing(.2f));
         if(j%3)turned(p,{{.031f,0},{.031f,.031f},{0,.031f}},6);
         else box(p+Y*.02f,.083f,.029f,.031f,3*d());
       }
     }else for(int j=0;j<4;j++){
       float turn=.17f+.2f*j+swing(.1f);
       V a=front+v(-.13f*cosf(turn),.017f,-.21f+.13f*j-.13f*sinf(turn)),b=front+v(.09f*cosf(turn),.017f,-.21f+.13f*j+.09f*sinf(turn));
       ware(TIN,d());bar(a,b,.027f);
       ware(j%2?PLASTIC:TIMBER,d());bar(b,b+unit(b-a)*.131f,.047f);
     }
   });
 }
 void pots(){
   along(-half+.9f,half-.17f,.57f,[&](float z,float,int k){
     V back=at(1.61f,boardTop,z),front=at(2.09f,boardTop,z);
     switch(k%4){
     case 0:for(int j=0;j<3;j++)pan(back+Y*(.16f*j),.21f-.03f*j,.15f,k%8?ENAMELWARE:COPPER,.1f+.25f*j,j==2);break;
     case 1:jar(back,.17f,.43f,CLAYWARE,d());break;
     case 2:pan(back,.23f,.27f,TIN,d());break;
     default:for(int j:{-1,1})jar(back+Z*(j*.14f),.119f,.31f,GLAZE,d());
     }
     if(k%2)for(int j:{-1,1})bowl(front+Z*(j*.14f),.123f,d(),2+d.choose(4));
     else{pan(front,.15f,.11f,COPPER,d(),false);price(at(2.29f,boardTop,z+.22f),.19f);}
   });
 }
 void shelves(){
   for(int j=0;j<2;j++){
     float y=1.23f+.49f*j;
     ware(TIMBER,.31f);
     box(at(-1.62f,y,0),.49f,.041f,s.length-.71f);
     ware(IRONWORK,.4f);
     for(float q:{-.4f,0.f,.4f})bar(at(-1.83f,y-.21f,q*s.length),at(-1.43f,y-.02f,q*s.length),.029f);
     along(-half+.5f,half-.5f,.47f,[&](float z,float,int k){
       V o=at(-1.59f,y+.02f,z);
       if(d()<.13f)return;
       switch(t){
       case NOODLES:case STEAMER:if(k%2)bowl(o,.13f,.1f+.3f*(k%3),3+d.choose(3));else jar(o,.12f,.31f,TIN,d());break;
       case TEA:jar(o,.11f+.03f*d(),.27f,k%3?ENAMELWARE:TIN,d());break;
       case FRUIT:case GREENS:crate(o,.37f,.17f,.41f,d());heap(o+Y*.09f,.33f,.37f,.057f,1,t==FRUIT?RIND:ROOTS,d(),.1f);break;
       case BAKERY:for(int i=0;i<2;i++)loaf(o+v(0,.013f,-.1f+.2f*i),.33f,.083f,swing(.2f));break;
       case SPICE:for(int i:{-1,1})jar(o+Z*(i*.11f),.083f,.21f+.09f*d(),GLAZE,d());break;
       case FISH:ware(PLASTIC,.35f);box(o+Y*.09f,.35f,.18f,.39f);break;
       case REPAIRS:if(k%2)gear(o+Y*.16f,street(),.147f,TIN,d());else{ware(CARD,.4f);box(o+Y*.09f,.31f,.18f,.37f,swing(.2f));}break;
       default:if(k%2)pan(o,.15f,.17f,ENAMELWARE,d());else jar(o,.13f,.29f,CLAYWARE,d());
       }
     });
   }
 }
 void hangings(){
   float y=s.top-railDrop,span=s.length-.51f;
   ware(IRONWORK,.6f);
   pipe(at(2.15f,y,-.5f*span),at(2.15f,y,.5f*span),.017f,.017f,6);
   along(-.5f*span+.17f,.5f*span-.17f,.33f,[&](float z,float,int k){
     V o=at(2.15f,y,z);
     if(d()<.21f)return;
     ware(IRONWORK,.4f);
     m.tube(o+Y*.02f,o-Y*.07f,.0091f,.0091f,TRADE_WARE,4);
     V p=o-Y*.07f;
     switch(t){
     case NOODLES:case STEAMER:
       if(k%3==0){ware(BAMBOO,.4f);turned(p-Y*.24f,{{.03f,0},{.09f,.06f},{.103f,.09f},{.08f,.09f}},9);pipe(p-Y*.16f,p,.011f,.011f,5);}
       else{ware(TIN,d());pipe(p-Y*.29f,p,.0113f,.0113f,5);turned(p-Y*.35f,{{.021f,0},{.057f,.03f},{.061f,.06f},{.05f,.06f},{0,.02f}},8);}
       break;
     case TEA:if(k%2){ware(SILK,d());box(p-Y*.17f,.013f,.31f,.21f);}else teapot(p-Y*.21f,.09f,d());break;
     case FRUIT:
       for(int j=0;j<7;j++){ware(RIND,.6f+.07f*d());float a=j*.9f;V q=p+v(.05f*cosf(a),-.09f-.03f*(j%3),.05f*sinf(a));pipe(q+Y*.06f,q-Y*.09f+v(.05f*cosf(a),0,.05f*sinf(a)),.027f,.019f,6);}
       break;
     case GREENS:
       for(int j=0;j<7;j++){ware(ROOTS,k%2?.4f:.6f);ball(p+v(swing(.03f),-.06f*j-.03f,swing(.03f)),.041f,1,6);}
       break;
     case BAKERY:if(k%2){ware(CRUST,.1f+.3f*d());constexpr int n=10;for(int j=0;j<n;j++){auto q=[&](int i){float a=2*PI*i/n;return p-Y*.12f+v(0,.09f*cosf(a),.09f*sinf(a));};m.beam(q(j),q(j+1),.047f,TRADE_WARE);}}break;
     case SPICE:ware(k%2?RIND:LEAFAGE,k%2?.05f:.5f);turned(p-Y*.31f,{{0,0},{.05f,.07f},{.071f,.21f},{.03f,.31f}},7);break;
     case FISH:if(k%2==0){ware(SCALES,.6f);turned(p-Y*.37f,{{.05f,0},{.017f,.07f},{.053f,.2f},{.041f,.33f},{0,.38f}},7);}break;
     case REPAIRS:if(k%3==0)gear(p-Y*.14f,street(),.107f,TIN,d());else if(k%3==1){ware(TIN,d());bar(p,p-Y*.27f,.031f);box(p-Y*.29f,.027f,.05f,.081f);}else{ware(PLASTIC,d());for(int j=0;j<8;j++){auto q=[&](int i){float a=2*PI*i/8;return p-Y*.13f+v(0,.11f*cosf(a),.08f*sinf(a));};m.beam(q(j),q(j+1),.037f,TRADE_WARE);}}break;
     default:{
       float r=.11f+.06f*d();
       ware(k%2?COPPER:IRONWORK,d());
       V axis=street();
       turned(p-Y*(.19f+r),axis,{{0,0},{.89f*r,0},{r,.05f},{.95f*r,.05f},{.84f*r,.013f},{0,.013f}},12);
       bar(p-Y*.2f,p,.026f);}
     }
   });
 }
 void deck(){
   float z=-half+.17f;
   ware(TIMBER,.4f);
   bool food=t==NOODLES||t==STEAMER||t==TEA;
   for(int k=0;k<2;k++){
     V o=at(2.61f+swing(.04f),.02f,z-.09f+.37f*k);
     if(t==SPICE||t==BAKERY){
       sack(o,.19f,.47f-.1f*k,d());
       ware(t==SPICE?POWDER:CRUST,t==SPICE?.1f+.5f*d():.9f);
       turned(o+Y*(.43f-.1f*k),{{.17f,0},{.1f,.05f},{0,.081f}},10);
     }else if(t==FISH){
       ware(PLASTIC,.35f+.3f*k);
       turned(o,{{.13f,0},{.17f,.31f},{.184f,.32f},{.16f,.31f},{.15f,.23f},{0,.23f}},12);
     }else{
       crate(o,.37f,.27f,.34f,d(),swing(.15f));
       if(k==0)crate(o+Y*.28f,.37f,.27f,.34f,d(),swing(.2f));
       if(t==FRUIT)heap(o+Y*(k?.17f:.44f),.31f,.29f,.057f,1,RIND,d(),.05f);
       if(t==GREENS)heap(o+Y*(k?.17f:.44f),.31f,.29f,.071f,1,LEAFAGE,.3f,.2f);
     }
   }
   if(!food)return;
   for(int k=0;k<4;k++){
     V o=at(2.67f,.02f,(k-1.f)*s.length*.15f+.075f*s.length);
     ware(k%2?PLASTIC:TIMBER,.1f+.3f*d());
     turned(o+Y*.51f,{{.13f,0},{.143f,.02f},{.14f,.047f},{0,.053f}},11);
     ware(IRONWORK,.4f);
     for(int j=0;j<4;j++){
       float a=PI*(.25f+.5f*j);
       bar(o+v(.147f*cosf(a),0,.147f*sinf(a)),o+v(.09f*cosf(a),.52f,.09f*sinf(a)),.021f);
     }
   }
 }
 void build(){
   worktop();
   carcass();
   flank();
   room();
   facade();
   switch(t){
   case NOODLES:noodles();break;
   case STEAMER:steaming();break;
   case TEA:teas();break;
   case FRUIT:fruits(true);break;
   case GREENS:fruits(false);break;
   case BAKERY:breads();break;
   case SPICE:spices();break;
   case FISH:catches();break;
   case REPAIRS:repairs();break;
   default:pots();
   }
   till(-half+.53f);
   shelves();
   hangings();
   deck();
 }
};
}
