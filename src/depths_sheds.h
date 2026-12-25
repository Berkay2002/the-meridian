#pragma once
#include "depths_fronts.h"

namespace depths {
struct Shed : Mason{
 using Mason::Mason;
 enum Infill{TIN,BOARDS,OLD_DOOR,PLATE,MESH,TARPAULIN,INFILLS,HATCH};
 struct Part{float wide;int kind;};
 static constexpr Part counter[]={{1.38f,OLD_DOOR},{1.35f,BOARDS},{1.35f,TIN},{1.24f,HATCH},{1.15f,TIN},{.98f,OLD_DOOR},{1.95f,TARPAULIN}};

 void tin(const Frame& f,float w,float h,float eaten,float pitch=.13f,U mat=DEEP_SHEET){
   int n=std::max(3,int(w/pitch+.5f));
   U key=U(65536*d());
   float curl=some(-.06f,.08f);
   auto at=[&](int i,float y){float u=float(i)/n-.5f;return f.at(u*w,y,(i%2?.024f:-.024f)+curl*4*u*u*(1-y/h));};
   auto foot=[&](float i){float bite=grain(.55f*i,3.7f,key)*.7f+grain(1.9f*i,8.1f,key)*.3f;return eaten*fmaxf(0,bite-.25f);};
   for(int i=0;i<n;i++)m.quad(at(i,foot(float(i))),at(i+1,foot(i+1.f)),at(i+1,h-.05f*foot(i+31.f)),at(i,h-.05f*foot(i+30.f)),mat);
 }
 void battens(const Frame& f,float w,float h){
   for(float y:{.22f*h,.8f*h}){
     tint();
     Frame g=f.moved(0,y,.05f).tilted(Z,some(-.03f,.03f));
     lath(g,rgb(0),v(w+.06f,.085f,.045f),DEEP_TIMBER);
     for(int s:{-1,1})bolt(g,s*.42f*w,0,.03f,.03f);
   }
 }
 void upright(const Frame& f,float w,float h,float ragged){
   int n=std::max(2,int(w/.17f+.5f));
   for(int i=0;i<n;i++){
     tint();
     float low=chance(.3f)?some(0,ragged):0,top=h-(chance(.4f)?some(0,ragged):0);
     block(f.moved(((i+.5f)/n-.5f)*w,.5f*(low+top),some(-.012f,.018f)).tilted(Z,some(-.018f,.018f)),rgb(0),v(w/n-some(.006f,.022f),top-low,.03f),DEEP_TIMBER);
   }
 }
 void oldDoor(const Frame& f,float w,float h){
   U mat=chance(.5f)?DEEP_TIMBER:DEEP_PLATE;
   tint();
   block(f,v(0,.5f*h,0),v(w-.03f,h,.03f),mat);
   for(int s:{-1,1})block(f,v(s*(.5f*w-.08f),.5f*h,.025f),v(.11f,h,.03f),mat);
   for(float y:{.09f,.46f*h,h-.08f})block(f,v(0,y,.025f),v(w-.26f,.15f,.03f),mat);
   for(int j:{0,1})for(int i:{-1,1}){tint(.2f,.7f);block(f,v(i*.21f*w,j?.73f*h:.28f*h,.02f),v(.26f*w,.27f*h,.02f),mat);}
   block(f,v(.36f*w,.5f*h,.05f),v(.05f,.2f,.03f),DEEP_IRON);
   bar(f.at(.36f*w,.52f*h,.09f),f.at(.24f*w,.52f*h,.1f),.03f,DEEP_IRON);
   for(float y:{.14f*h,.86f*h}){block(f,v(-.3f*w,y,.05f),v(.38f*w,.055f,.016f),DEEP_IRON);bolt(f,-.42f*w,y,.065f,.03f);bolt(f,-.2f*w,y,.065f,.03f);}
 }
 void riveted(const Frame& f,float w,float h){
   U key=U(65536*d());
   tint();
   plate(f,w,h,.16f,.02f,DEEP_PLATE,[&](float x,float y){return .5f*grain(2.2f*x+9,2.2f*y,key)+.5f*grain(5.3f*x,5.3f*y+3,key)-.2f-.34f*sat(1-y/(.35f*h));});
   for(int s:{-1,1}){tint(0,.5f);block(f,v(s*(.5f*w-.03f),.5f*h,.03f),v(.06f,h,.02f),DEEP_IRON);for(int k=0;k<6;k++)bolt(f,s*(.5f*w-.03f),h*(k+.5f)/6,.045f,.03f);}
   block(f,v(0,.6f*h,.03f),v(w-.12f,.07f,.02f),DEEP_IRON);
 }
 void mesh(const Frame& f,float w,float h){
   tint(0,.4f);
   for(int s:{-1,1}){bar(f.at(s*.5f*w,0,0),f.at(s*.5f*w,h,0),.05f,DEEP_IRON);bar(f.at(-.5f*w,s>0?h:.06f,0),f.at(.5f*w,s>0?h:.06f,0),.05f,DEEP_IRON);}
   constexpr float cell=.13f;
   int n=int((w+h)/cell);
   for(int i=1;i<n;i++)for(int s:{-1,1}){
     if(chance(.07f))continue;
     float c=i*cell,x0=fmaxf(0,c-h),y0=fminf(c,h),x1=fminf(c,w),y1=fmaxf(0,c-w);
     V a=v(x0-.5f*w,y0,0),b=v(x1-.5f*w,y1,0);
     if(s<0){a.x=-a.x;b.x=-b.x;}
     bar(f.at(a.x,a.y,.004f*s),f.at(b.x,b.y,.004f*s),.012f,DEEP_IRON);
   }
   if(chance(.6f))cloth(f.at(some(-.4f,-.1f)*w,h*some(.7f,1),-.12f),f.x,w*some(.5f,.7f),h*some(.4f,.8f));
 }
 void tarpaulin(const Frame& f,float w,float h){
   cloth(f.at(-.5f*w-.05f,h,.03f),f.x,w+.12f,h*some(.8f,1),calm);
   for(float t:{.0f,.5f,1.f})bar(f.at((t-.5f)*w,h+.05f,-.02f),f.at((t-.5f)*w+some(-.05f,.05f),h-.1f,.05f),.02f,DEEP_CABLE);
   tint();lath(f,v(0,h-.02f,.06f),v(w+.1f,.07f,.03f),DEEP_TIMBER);
 }
 void infill(const Frame& f,float w,float h,int kind){
   if(calm&&kind==TIN)tint(0,.14f);else tint();
   switch(kind){
   case TIN:tin(f,w+.08f,h,some(.1f,.7f));battens(f,w,h);break;
   case BOARDS:upright(f,w,h,.35f);battens(f,w,h);break;
   case OLD_DOOR:{float tall=fminf(h,2.05f);oldDoor(f,w,tall);if(h-tall>.12f)tin(f.moved(0,tall,.01f),w+.06f,h-tall,0);break;}
   case PLATE:riveted(f,w,h);break;
   case MESH:mesh(f,w,h);break;
   default:tarpaulin(f,w,h);
   }
 }
 void roofing(const Frame& eave,float w,float deep,float slope,int weights){
   V back=eave.y*sinf(slope)-eave.z*cosf(slope),up=eave.y*cosf(slope)+eave.z*sinf(slope);
   Frame f{eave.o,eave.x,back,up};
   for(int i=0,n=std::max(2,int(w/.75f));i<=n;i++){tint();block(eave.moved((float(i)/n-.5f)*(w-.1f),-.06f,0).tilted(X,slope),v(0,0,-.5f*deep+some(.02f,.16f)),v(.06f,.1f,deep+.1f),DEEP_TIMBER);}
   float x=-.5f*w-.15f;
   int k=0;
   while(x<.5f*w){
     float span=fminf(some(.8f,1.3f),.5f*w+.2f-x);
     tint();
     tin(f.moved(x+.5f*span,-some(.02f,.26f),.012f*(k%2)).tilted(Z,some(-.05f,.05f)),span+.12f,deep+some(.1f,.3f),chance(.4f)?.55f:.18f,care>1?.12f:.2f);
     x+=span;k++;
   }
   for(int i=0;i<weights;i++)shard(f.at(some(-.45f,.45f)*w,some(.05f,.6f)*deep,.08f),some(.14f,.32f),i%3==0?DEEP_TIMBER:DEEP_BRICK,.3f);
 }
 void stovePipe(V foot,V out,float high){
   constexpr float r=.065f;
   tint(0,.6f);
   V bend=foot+out*.28f,top=bend+Y*high;
   pipe(foot,bend,r,DEEP_IRON,7);pipe(bend-Y*.06f,top,r,DEEP_IRON,7);
   collar(mix(bend,top,.45f),Y,r,.01f,DEEP_IRON,7);
   for(int k=0;k<3;k++){float a=2.1f*k;bar(top+v(r*cosf(a),-.02f,r*sinf(a)),top+v(r*cosf(a),.12f,r*sinf(a)),.014f,DEEP_IRON);}
   pipe(top+Y*.1f,top+Y*.2f,.15f,DEEP_IRON,8,.012f);
 }
 void stall(const Frame& f,float w,float height,float slitAt){
   bool slotted=fabsf(slitAt)<.5f*w;
   float at=-.5f*w;
   int last=-1;
   std::vector<float> posts{at+.05f};
   calm=slotted;
   for(int i=0;at<.5f*w-.05f;i++){
     float span=slotted?counter[i].wide:fminf(some(.75f,1.25f),.5f*w-at);
     if(.5f*w-at-span<.45f)span=.5f*w-at;
     Frame g=f.moved(at+.5f*span,.04f,some(-.03f,.05f));
     if(slotted&&counter[i].kind==HATCH){
       tint();tin(g,span+.1f,.89f,.05f);tint();tin(g.moved(0,1.64f,0),span+.1f,height-1.56f,0);
       for(float y:{.84f,1.63f}){tint();lath(g,v(0,y+(y>1?.05f:0),.05f),v(span+.2f,.09f,.05f),DEEP_TIMBER);}
     }else{
       int kind=slotted?counter[i].kind:d.choose(INFILLS);
       if(!slotted&&kind==last)kind=(kind+1+d.choose(INFILLS-1))%INFILLS;
       last=kind;
       infill(g.tilted(Z,some(-.02f,.02f)),span,height*some(.93f,1.02f),kind);
     }
     at+=span;
     posts.push_back(fminf(at,.5f*w-.05f));
   }
   U frame=chance(.5f)?DEEP_IRON:DEEP_TIMBER;
   for(size_t i=0;i<posts.size();i++){
     float x=posts[i];
     if(i&&i+1<posts.size()&&chance(.4f))continue;
     tint();
     bar(f.at(x,-.05f,.1f),f.at(x+some(-.05f,.05f),height+.12f,.1f),.11f,frame);
     if(slotted?i==0||i+1==posts.size():i%2==0){tint();bar(f.at(x,height-.55f,.1f),f.at(x+(i+1<posts.size()?.45f:-.45f),height+.08f,.1f),.07f,DEEP_TIMBER);}
     tint();block(f.moved(x,.06f,.1f).tilted(Y,some(-.3f,.3f)),rgb(0),v(.24f,.16f,.24f),DEEP_STONE);
   }
   for(int k=0;k<2;k++){tint();bar(f.at(-.5f*w-.12f,height+.06f+some(-.03f,.03f),.1f),f.at(.5f*w+.12f,height+.06f+some(-.03f,.03f),.1f),.1f,frame);}
   roofing(f.moved(0,height+.2f,.62f),w+.2f,1.9f,.13f,7);
   stovePipe(f.at(some(-.35f,.35f)*w,height-.25f,.05f),f.z,some(1.2f,2.2f));
   for(int k=0;k<5;k++)dangle(f.at(some(-.46f,.46f)*w,height+.1f,some(.3f,.6f)),some(.3f,1.2f),some(.02f,.15f),some(.01f,.02f));
   for(int k=0;k<2;k++)cloth(f.at(some(-.45f,.3f)*w,height+.02f,.56f),f.x,some(.35f,.7f),some(.3f,.7f));
   for(int k=0;k<(slotted?2:5);k++){
     float x=some(-.47f,.47f)*w,high=some(1.2f,2.3f);
     if(slotted&&fabsf(x-slitAt)<1.3f)continue;
     tint();bar(f.at(x,.02f,some(.4f,.7f)),f.at(x+some(-.35f,.35f),high,.14f),some(.04f,.09f),k%2?DEEP_TIMBER:DEEP_IRON);
   }
 }
 void hut(const Frame& f,float w,float h,float deep,const Lodging* who,int number){
   constexpr float clear=.5f;
   deep+=.35f;
   float hole=fminf(1.15f,.42f*w),off=some(-.1f,.1f)*w,sill=.36f*h,high=.42f*h,edge=deep-.03f;
   for(int i=0,n=care>1?4:3;i<n;i++){tint();block(f,v((float(i)/(n-1)-.5f)*(w-.12f),-.13f,.5f*deep+some(0,.1f)),v(.09f,.14f,deep+.3f),DEEP_TIMBER);}
   for(int i=0,n=std::max(3,int(deep/.24f));i<n;i++)if(!chance(.06f)){tint();block(f,v(some(-.08f,.08f),-.04f,(i+.5f)*(deep+.16f)/n),v(w+some(.1f,.34f),.04f,(deep+.16f)/n-.02f),DEEP_TIMBER);}
   for(int k:{-1,1}){
     tint(0,.6f);
     bar(f.at(k*.4f*w,-1.35f,.04f),f.at(k*.4f*w,-.2f,.9f*deep),.09f,DEEP_IRON);bar(f.at(k*.4f*w,-1.5f,.04f),f.at(k*.4f*w,-.1f,.04f),.08f,DEEP_IRON);
     tint();bar(f.at(k*(.5f*w-.02f),-.1f,deep),f.at(k*(.5f*w-.02f),h+.05f,deep),.09f,DEEP_TIMBER);
     Frame side=facing(f.at(k*.5f*w,0,.5f*deep),f.x*float(k));
     tint();
     if(chance(.6f))tin(side,deep,h,some(0,.4f),care>1?.13f:.22f);else upright(side,deep,h,.25f);
     tint();lath(side,v(0,.62f*h,.04f),v(deep,.08f,.04f),DEEP_TIMBER);
     float lo=k<0?-.5f*w:off+.5f*hole,hi=k<0?off-.5f*hole:.5f*w,span=hi-lo;
     Frame g=f.moved(.5f*(lo+hi),0,deep);
     tint();
     float pick=d();
     if(pick<.45f)tin(g,span,h,.12f,care>1?.12f:.22f);else if(pick<.8f)upright(g,span,h,.16f);else riveted(g,span,h);
   }
   Frame g=f.moved(off,0,deep);
   tint();upright(g,hole+.02f,sill,.0f);tint();tin(g.moved(0,sill+high,0),hole+.08f,h-sill-high,0,care>1?.12f:.22f);
   Opening o{hole,high,sill,CURTAINED};
   Frame pane=g.moved(0,sill,0);
   casing(pane,hole,high,DEEP_TIMBER,.03f,false);
   leafless(pane.moved(0,0,.16f),hole,high,!who||who->guest==NOBODY);
   Address at{number,0,0};
   windows.push_back({pane,o,at,who!=nullptr});
   if(who){
     float wide=w-2*fabsf(off)-.1f;
     Room room{m,Dice{U(7919*(number+3)+31*int(w*100))},f.moved(off,.02f,edge),wide,h-.03f,deep-clear,*who};
     room.coarse=care>1?1:2.4f;
     room.build(o,.06f);
   }else m.panel(pane.at(0,.5f*high,-.4f),f.x*(.5f*hole+.2f),f.y*(.5f*high+.2f),DEEP_SHADE);
   if(chance(.6f)){
     Frame flap=pane.moved(0,high+.06f,.05f).tilted(X,-some(.7f,1.25f));
     tint();sheet(flap.moved(0,-.36f*high,0),hole+.16f,.72f*high,DEEP_SHEET,.13f);
     bar(flap.at(.4f*hole,-.7f*high,.0f),pane.at(.45f*hole,.05f,.05f),.03f,DEEP_TIMBER);
   }
   roofing(f.moved(0,h+.16f,deep+.32f),w+.24f,deep+.5f,some(.1f,.2f),care>1?4:2);
   if(chance(.7f))stovePipe(f.at(.5f*w,some(.6f,.8f)*h,some(.3f,.7f)*deep),f.x,some(.9f,1.8f));
   if(chance(.65f))cloth(f.at(some(-.45f,-.1f)*w,.02f,deep+.12f),f.x,some(.5f,.9f),some(.5f,1.f));
   for(int k=0;k<3;k++)dangle(f.at(some(-.5f,.5f)*w,-.15f,some(.6f,1)*deep),some(.6f,2.6f),some(.05f,.3f),some(.01f,.022f));
 }
 void pillarFace(const Frame& f,int storeys,int wounded){
   constexpr float tall=2.55f;
   for(int j=0;j<storeys;j++){
     float wide=j?2.12f:2.82f;
     Frame g=f.moved(0,j*tall,j?0:.35f);
     bool torn=j==wounded||(j>1&&chance(.2f));
     std::vector<Hole> holes;
     if(torn){
       Hole a{some(-.3f,.3f)*wide,some(.45f,.6f)*tall,wide*some(.4f,.7f),tall*some(.3f,.5f)};
       holes.push_back(a);
       for(int k=0;k<4;k++){tint(0,.5f);float x=a.x+((k+.5f)/4-.5f)*a.w;bar(g.at(x,a.y-.55f*a.h,.03f),g.at(x+some(-.06f,.06f),a.y+.55f*a.h,some(.03f,.12f)),.03f,DEEP_IRON);}
       for(int k:{-1,1})bar(g.at(a.x-.5f*a.w,a.y+k*.22f*a.h,.045f),g.at(a.x+.5f*a.w,a.y+k*.22f*a.h,.045f),.024f,DEEP_IRON);
       for(int k=0;k<7;k++){tint();block(g.moved(a.x+some(-.45f,.45f)*a.w,a.y+some(-.5f,.4f)*a.h,.02f).tilted(Z,some(-.2f,.2f)),rgb(0),v(.24f,.09f,some(.04f,.12f)),DEEP_BRICK);}
     }
     rusticated(g.moved(0,.12f,0),wide,tall-.36f,holes);
     if(j%3!=1)plaster(g.moved(0,.1f,.09f),wide,tall-.34f,holes,3);
     tint(.2f,.8f);
     if(j%2==0)strip(g.moved(0,tall-.24f,0),-.5f*wide-.14f,.5f*wide+.14f,{{-.02f,0},{.1f,.01f},{.14f,.08f},{.24f,.1f},{.25f,.19f},{-.02f,.25f}},DEEP_STONE);
     else strip(g.moved(0,tall-.18f,0),-.5f*wide-.06f,.5f*wide+.06f,{{-.02f,0},{.1f,.01f},{.1f,.14f},{-.02f,.16f}},DEEP_IRON);
     if(!j)strip(g,-.5f*wide-.1f,.5f*wide+.1f,{{.2f,-.1f},{.2f,.16f},{.12f,.24f},{-.02f,.26f}},DEEP_STONE);
   }
 }
 void pillar(float x,float z,int storeys,int wounded){
   float side=x<0?1.f:-1.f,face=1.05f;
   pillarFace(facing(v(x,ground-.3f,z-face),Z*-1.f),storeys,wounded);
   pillarFace(facing(v(x+side*face,ground-.3f,z),X*side),storeys,wounded+1);
   Frame f=facing(v(x,ground-.3f,z-face),Z*-1.f);
   bundle(f.moved(0,2.55f*some(1.3f,1.7f),.12f),-1.f,1.f,0);
   downpipe(f.moved(0,0,.08f),some(.55f,.8f)*side,2.55f*storeys-.6f,.6f,.07f);
   if(storeys>4)cage(f.moved(-.2f*side,2.55f*2.2f,.1f),1.1f,1.2f,.5f);
 }
};
}
