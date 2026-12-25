#pragma once
#include "depths_pieces.h"

namespace depths {
constexpr float waterline=.07f,seenBelow=.14f,kerbX=2.95f,kerbWide=.3f,streetMeets=-17.6f,plazaHalf=9.8f,poolX=3.6f,poolZ=9.3f;
constexpr float slabWide=1.04f,slabDeep=.76f;
struct Tread{float x0,z0,x1,z1,reach;};
constexpr Tread treads[]={
 {2.35f,-40.6f,2.35f,-40.6f,.55f},{3.3f,-44.3f,-3.4f,-40.8f,.3f},{3.15f,-41.3f,3.15f,-41.3f,.5f},
 {-3.42f,-15.72f,-2.68f,-15.5f,.5f},{2.5f,-18.3f,-5.95f,-15.8f,.4f},{-.55f,-3.1f,-6.15f,-3.66f,.4f},
 {-5.4f,-30.6f,-4.6f,-30.6f,.4f},
 {8.1f,0,8.1f,-4.05f,.4f},{9.25f,.8f,9.25f,-3.05f,.4f},{8.1f,-4.05f,4.86f,-6.9f,.45f},{4.86f,-6.9f,1.8f,-9.6f,.45f},{1.8f,-9.6f,1.8f,-15.f,.4f},{9.25f,-3.05f,6,-5.8f,.45f},{6,-5.8f,2.95f,-8.4f,.45f},{2.95f,-8.4f,2.95f,-14,.4f}};
inline float trodden(float x,float z){
 float gap=100;
 for(const Tread& a:treads){
   float ux=a.x1-a.x0,uz=a.z1-a.z0,n=ux*ux+uz*uz,t=n>0?sat(((x-a.x0)*ux+(z-a.z0)*uz)/n):0;
   gap=fminf(gap,hypotf(x-a.x0-ux*t,z-a.z0-uz*t)-a.reach);
 }
 return gap;
}
inline float kept(float x,float z,float h){float gap=fmaxf(0,trodden(x,z));return fminf(h,.078f+.16f*gap+.3f*fmaxf(0,gap-.3f));}
inline float sunk(float x,float z){return ease(.6f,.84f,field(x*.23f+3.1f,z*.17f+7.7f,41)*.8f+.2f*field(x*.9f,z*.9f,42));}
inline float bed(float x,float z){
 float a=fabsf(x),wave=field(x*.55f,z*.55f,43)-.5f;
 if(z<streetMeets)return a<kerbX?-.2f:kept(x,z,.165f+.05f*wave-.03f*ease(kerbX+1,kerbX,a)-.3f*sunk(x,z));
 if(z<squareStarts){
   float out=fmaxf(a/poolX,fabsf(z)/poolZ);
   float lane=z<-poolZ?ease(2.f,3.1f,a+2.2f*wave):1;
   return out<1?-.2f:kept(x,z,mix(-.2f,.17f+.08f*wave+.04f*ease(1.2f,2.2f,out)-.3f*sunk(x,z),lane));
 }
 return kept(x,z,.1f+.08f*wave-.3f*sunk(x*.6f,z*.6f)-.2f*ease(5.5f,3.f,a+2*wave));
}
inline float road(float x,float z){
 float a=fabsf(x),rough=field(x*.62f+9,z*.31f,44)-.5f,ripple=field(x*1.9f,z*1.6f,45)-.5f;
 float high=.045f*ease(2.05f,2.8f,a)+.03f*ease(1.f,1.7f,a)-.075f*ease(1.35f,.5f,a);
 return kept(x,z,.028f+high+.17f*rough+.06f*ripple);
}
inline float silt(float x,float z){
 float a=fabsf(x),heaped=field(x*1.1f+5,z*.9f,46)-.45f,fine=field(x*4.3f,z*4.3f,47)-.5f;
 if(z<streetMeets&&a<kerbX)return kept(x,z,road(x,z)-.035f+.09f*heaped*ease(1.2f,2.6f,a)+.03f*fine);
 float wall=z<streetMeets?ease(4.5f,5.4f,a):z<squareStarts?ease(8.7f,9.9f,a):0;
 float pool=z<squareStarts&&z>=streetMeets&&a<poolX&&fabsf(z)<poolZ?1.f:0;
 return kept(x,z,mix(fminf(bed(x,z)-.055f+.17f*heaped+.04f*fine+.12f*wall,.012f+.3f*fmaxf(0,trodden(x,z))),-.05f+.42f*(field(x*.45f,z*.45f,48)-.62f)+.05f*fine,pool));
}
struct Causeway : Ruin{
 explicit Causeway(Mesh& mesh):Ruin{mesh,60413}{}

 Frame bedded(V c,float yaw,float loose,float steepest=.12f){
   constexpr float e=.3f;
   Frame f=level(c,yaw);
   float gx=(bed(c.x+f.x.x*e,c.z+f.x.z*e)-bed(c.x-f.x.x*e,c.z-f.x.z*e))/(2*e),gz=(bed(c.x+f.z.x*e,c.z+f.z.z*e)-bed(c.x-f.z.x*e,c.z-f.z.z*e))/(2*e);
   gx=fminf(steepest,fmaxf(-steepest,gx))+some(-loose,loose);gz=fminf(steepest,fmaxf(-steepest,gz))+some(-loose,loose);
   return f.tilted(v(-gz,0,gx+1e-6f),hypotf(gx,gz));
 }
 float grime(float x,float z){return sat(.26f*field(x*.4f,z*.4f,49)+some(-.08f,.14f));}
 Outline laid(float w,float l){
   Outline s=oblong(w-.026f,l-.026f);
   for(int a:{-1,1})for(int b:{-1,1})if(d()<.45f){
     V n=unit(v(-a*some(.5f,1.6f),0,-b));
     s=cut(s,v(a*.5f*w,0,b*.5f*l)+n*some(.03f,.12f),n);
   }
   return s;
 }
 void shards(float x,float z,float w,float l){
   int n=2+d.choose(3);
   for(int k=0;k<n;k++){
     float size=some(.12f,.32f),px=x+some(-.4f,.4f)*w,pz=z+some(-.4f,.4f)*l,low=bed(px,pz);
     if(trodden(px,pz)<.6f*size+.35f||low<-.1f)continue;
     m.seed=grime(px,pz);
     float lean=some(.08f,.5f);
     fragment(strewn(v(px,ground+fmaxf(low,waterline-.05f)+.2f*size*lean,pz),lean),size,size*some(.6f,1),some(.09f,.13f),DEEP_PAVING,.16f*size);
   }
 }
 void flag(float x,float z,float w,float l,bool turned){
   float edge=trodden(x,z)-.4f;
   for(float a:{-.5f,.5f})for(float b:{-.5f,.5f})edge=fminf(edge,trodden(x+a*w,z+b*l));
   bool walked=edge<.1f;
   float top=walked?fminf(bed(x,z),.082f)+some(-.012f,.008f):bed(x,z)+some(-.03f,.022f),fate=d();
   if(top<waterline-seenBelow){if(fate<.2f)shards(x,z,w,l);return;}
   if(fate<.05f&&!walked){shards(x,z,w,l);return;}
   m.seed=grime(x,z);
   bool close=fabsf(x)<5.6f&&z<6;
   Outline whole=laid(w,l);
   float yaw=(turned?PI/2:0)+some(-.014f,.014f);
   V c=v(x,ground+top,z);
   float undercut=.075f*ease(.8f,1.3f,trodden(x,z))*ease(.075f,.01f,fabsf(top-waterline-.02f));
   auto lay=[&](const Outline& s,V shift,float loose,float chip){
     Frame f=bedded(c+shift,yaw,loose+undercut,walked?0:.12f);
     float hue=m.seed;m.seed=sat(hue+some(-.04f,.04f));
     stone(f,chipped(s,close?.15f:.3f,chip),some(.12f,.16f),DEEP_PAVING,some(.014f,.026f));
     m.seed=hue;
   };
   if(fate<.72f||walked){lay(whole,rgb(0),walked?.01f:.026f,.042f);return;}
   float a=some(0,PI);
   V n=v(cosf(a),0,sinf(a)),p=v(some(-.16f,.16f)*w,0,some(-.16f,.16f)*l);
   float heave=fate>.95f?.13f:.028f;
   Outline first=cut(whole,p,n),second=cut(whole,p,-n);
   lay(first,n*some(.002f,.01f)-Y*some(0,.02f),heave,.05f);
   if(fate>.91f){
     float b=a+some(1.1f,2.f);
     V q=v(cosf(b),0,sinf(b)),r=p-n*(.2f*w);
     lay(cut(second,r,q),q*some(.005f,.04f)-Y*some(0,.05f),heave,.05f);
     if(fate<.97f)lay(cut(second,r,-q),-q*some(.005f,.04f)-Y*some(.01f,.06f),heave,.05f);
   }else lay(second,-n*some(.002f,.012f)-Y*some(.01f,.06f),heave,.05f);
 }
 void footways(){
   for(int s:{-1,1}){
     float x=kerbX+kerbWide+.012f;
     for(int column=0;column<4&&x<5.7f;column++){
       float w=column==0?.62f:slabDeep,z=back+.4f+(column%2?.5f*slabWide:0);
       while(z<streetMeets){float l=slabWide+some(-.012f,.012f);flag(s*(x+.5f*w),z+.5f*l,w,l,false);z+=l;}
       x+=w;
     }
   }
 }
 void plazaFlags(){
   float z=streetMeets;
   for(int row=0;z<squareStarts+1;row++){
     float l=slabDeep+some(-.01f,.01f),x=-plazaHalf-(row%2?.5f*slabWide:0);
     while(x<plazaHalf){
       float w=slabWide+some(-.01f,.01f),c=x+.5f*w;
       x+=w;
       if(fabsf(c)<poolX+.45f*w&&fabsf(z+.5f*l)<poolZ+.3f)continue;
       flag(c,z+.5f*l,w,l,false);
     }
     z+=l;
   }
 }
 void squareFlags(){
   for(float z=squareStarts+1;z<beyond;z+=1.32f){
     bool close=z<30;
     float x=-squareHalf-some(0,1.f);
     while(x<squareHalf){
       float w=some(.9f,1.9f),c=x+.5f*w;
       x+=w;
       float top=bed(c,z)+some(-.03f,.03f);
       if(d()<.13f||top<waterline-.03f)continue;
       m.seed=grime(c,z);
       Outline s=oblong(w-.05f,1.27f);
       if(d()<.42f){float a=some(0,2*PI);V n=v(cosf(a),0,sinf(a));s=cut(s,-n*some(.1f,.5f),n);}
       Frame f=bedded(v(c,ground+top,z),some(-.03f,.03f),d()<.14f?.12f:.025f);
       if(close)stone(f,chipped(s,.5f,.06f),.17f,DEEP_PAVING,.025f);else tablet(f,s,.17f,DEEP_PAVING);
     }
   }
 }
 void kerbStone(V a,V b,float side,bool street){
   float n=len(b-a),fate=d();
   V c=(a+b)*.5f;
   float top=fminf(.215f,bed(c.x+(street?side*.4f:0),c.z)+.028f);
   for(V p:{a,c,b})top=kept(p.x,p.z,top);
   if(fate<.06f||top<waterline-.12f)return;
   m.seed=some(.3f,.75f);
   Frame f=level(v(c.x,ground+top,c.z),atan2f(b.x-a.x,b.z-a.z)+some(-.012f,.012f)).tilted(X,some(-.014f,.014f));
   if(fate>.86f&&trodden(c.x,c.z)>.7f)f=f.moved(-side*some(.06f,.24f),-some(.0f,.05f),0).tilted(Z,side*some(.12f,.5f)).tilted(Y,some(-.13f,.13f));
   Outline s=oblong(kerbWide,n-.02f);
   if(fate<.26f)s=cut(s,v(0,0,some(.18f,.42f)*n),unit(v(some(-.5f,.5f),0,-1)));
   stone(f,chipped(s,.19f,.032f),.3f,DEEP_STONE,.026f);
 }
 void kerbs(){
   for(int s:{-1,1})for(float z=back+.4f;z<streetMeets;){
     float n=some(.95f,1.45f);
     float x=s*(kerbX+.5f*kerbWide);
     kerbStone(v(x,0,z),v(x,0,fminf(z+n,streetMeets)),float(s),true);
     z+=n;
   }
   for(int s:{-1,1}){
     for(float z=-poolZ;z<poolZ-.4f;){float n=some(.9f,1.4f);kerbStone(v(s*poolX,0,z),v(s*poolX,0,z+n),float(s),false);z+=n;}
     for(float x=-poolX;x<poolX-.4f;){float n=some(.9f,1.4f);kerbStone(v(x,0,s*poolZ),v(x+n,0,s*poolZ),float(-s),false);x+=n;}
   }
 }
 void setts(){
   constexpr float pitchX=.152f,pitchZ=.228f;
   for(float z=back+4;z<streetMeets-.1f;z+=pitchX)for(int i=0;i<int(2*(kerbX-.02f)/pitchZ);i++){
     float x=-kerbX+.03f+pitchZ*(i+.5f+(int(z*40)&1?.5f:0));
     if(x>kerbX-.1f)continue;
     x+=some(-.008f,.008f);
     float top=road(x,z)+some(-.013f,.013f);
     if(top<waterline-.5f*seenBelow||d()<.09f)continue;
     m.seed=some(.05f,.6f);
     Frame f=level(v(x,ground+top,z),some(-.05f,.05f)).tilted(v(some(-1,1),0,some(-1,1.01f)),some(0,.07f));
     float w=pitchZ*some(.4f,.47f),l=pitchX*some(.4f,.47f);
     auto p=[&](float k,float y,int c){return f.at((c==0||c==3?-1:1)*w*k,y,(c<2?1:-1)*l*k);};
     bool drowned=top<waterline-.02f;
     m.quad(p(.72f,0,0),p(.72f,0,1),p(.72f,0,2),p(.72f,0,3),DEEP_STONE);
     for(int c=0;c<4;c++){int e=(c+1)%4;m.quad(p(1,-.022f,c),p(1,-.022f,e),p(.72f,0,e),p(.72f,0,c),DEEP_STONE);if(!drowned)m.quad(p(1.04f,-.08f,c),p(1.04f,-.08f,e),p(1,-.022f,e),p(1,-.022f,c),DEEP_STONE);}
   }
 }
 void mud(){
   constexpr float low=waterline-seenBelow;
   auto lay=[&](float x0,float x1,float z0,float z1,float step){
     int n=int((x1-x0)/step+.5f),k=int((z1-z0)/step+.5f);
     auto x=[&](int i){return mix(x0,x1,float(i)/n);};
     auto z=[&](int j){return mix(z0,z1,float(j)/k);};
     auto drowned=[&](int i,int j){return silt(x(i),z(j))<low;};
     skin(n,k,DEEP_RUBBLE,[&](int i,int j){return v(x(i),ground+silt(x(i),z(j)),z(j));},
       [&](int i,int j){return !(drowned(i,j)&&drowned(i+1,j)&&drowned(i,j+1)&&drowned(i+1,j+1));});
   };
   m.seed=0;
   lay(-5.8f,5.8f,back+2,streetMeets,.21f);
   lay(-plazaHalf-.3f,plazaHalf+.3f,streetMeets,squareStarts+1,.18f);
   lay(-squareHalf,squareHalf,squareStarts+1,44,.75f);
 }
 void grate(V p,float yaw,float w,float l){
   Frame f=level(p,yaw);
   m.seed=.2f;
   block(f,v(0,-.02f,0),v(w,.01f,l),DEEP_SHADE);
   for(int s:{-1,1}){block(f,v(s*.5f*w,.0f,0),v(.05f,.05f,l+.05f),DEEP_IRON);block(f,v(0,.0f,s*.5f*l),v(w,.05f,.05f),DEEP_IRON);}
   int n=int(l/.062f);
   for(int i=1;i<n;i++)if(d()>.07f)block(f.moved(0,.008f,(float(i)/n-.5f)*l).tilted(X,.12f),rgb(0),v(w,.022f,.021f),DEEP_IRON);
   block(f,v(0,.004f,0),v(.03f,.03f,l),DEEP_IRON);
 }
 void manhole(V p,V lid,float lean){
   Frame f=level(p,0);
   m.seed=.3f;
   lathe(f,{{0,.016f},{.3f,.016f}},20,DEEP_SHADE);
   lathe(f,{{.3f,-.04f},{.3f,.03f},{.33f,.036f},{.42f,.03f},{.44f,-.06f}},20,DEEP_IRON);
   Frame g=level(lid,.7f).tilted(X,lean);
   lathe(g,{{0,.045f},{.27f,.045f},{.275f,.052f},{.31f,.052f},{.32f,.04f},{.32f,0},{0,0}},22,DEEP_IRON);
   for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++)if(i*i+j*j<11)stud(g.at(i*.075f,.045f,j*.075f),g.y,.021f);
 }
 void drains(){
   for(float z:{-52.4f,-37.2f,-32.3f,-24.7f})for(int s:{-1,1}){
     float x=s*(kerbX-.27f),at=z+(s>0?2.3f:0);
     if(trodden(x,at)<.5f)continue;
     grate(v(x,ground+.085f,at),0,.46f,.62f);
     m.seed=.25f;
     stone(level(v(s*(kerbX+.12f),ground+.25f,at),0),chipped(oblong(.44f,.95f),.3f,.004f),.09f,DEEP_IRON,.01f);
   }
   manhole(v(-3.72f,ground+.17f,-26.6f),v(-3.35f,ground+.2f,-26.05f),.16f);
   manhole(v(5.4f,ground+.13f,-1.2f),v(5.05f,ground+.13f,-1.85f),-.2f);
   for(float z:{-13.2f,-1.4f,7.4f})grate(v(-poolX-.62f,ground+bed(-poolX-.62f,z)+.035f,z),0,.5f,.74f);
 }
 void afloat(V p){
   float pick=d();
   if(pick<.26f){Frame f=level(p,some(0,2*PI)).tilted(Z,some(-.03f,.03f));spar(f.at(-some(.15f,.7f),0,0),f.at(some(.15f,.7f),0,0),some(.05f,.17f),some(.018f,.035f));}
   else if(pick<.42f)can(level(p-Y*.012f,some(0,6)).tilted(X,PI/2+some(-.2f,.2f)),some(.032f,.045f),some(.1f,.13f));
   else if(pick<.55f)bottle(level(p-Y*.006f,some(0,6)).tilted(X,PI/2+some(-.12f,.25f)),some(.2f,.28f));
   else for(int k=0;k<5;k++){tint();grit(p+v(some(-.16f,.16f),0,some(-.16f,.16f)),some(.03f,.09f),DEEP_TIMBER);}
 }
 void litter(){
   for(int i=0;i<1900;i++){
     bool street=i<900;
     float x=street?some(-5.2f,5.2f):some(-9.4f,9.4f),z=street?some(back+4,streetMeets):some(streetMeets,squareStarts+4);
     float low=street&&fabsf(x)<kerbX?fmaxf(road(x,z),silt(x,z)):fmaxf(bed(x,z),silt(x,z));
     float size=.022f+.1f*powf(d(),3.2f);
     if(low<waterline-.35f*size||trodden(x,z)<.02f)continue;
     tint(0,.7f);
     U kinds[]={DEEP_RUBBLE,DEEP_BRICK,DEEP_STONE,DEEP_RUBBLE,DEEP_TIMBER,DEEP_BRICK};
     grit(v(x,ground+low+.15f*size,z),size,kinds[d.choose(6)]);
   }
   for(int i=0;i<330;i++){
     bool street=i<190;
     float side=d()<.5f?-1.f:1.f,x=street?side*(kerbX-.12f-1.9f*powf(d(),2.2f)):some(-9,9),z=street?some(-54,streetMeets):some(streetMeets,squareStarts+6);
     float low=street?road(x,z):bed(x,z);
     if(low>waterline-.02f||trodden(x,z)<.02f)continue;
     afloat(v(x,ground+waterline,z));
   }
 }
 void gravel(){
   for(int i=0;i<46;i++){
     float s=d()<.5f?-1.f:1.f,x=s*some(3.4f,5.1f),z=some(-54,-18.5f);
     if(trodden(x,z)<.3f||bed(x,z)<.06f)continue;
     Frame f=strewn(v(x,ground+bed(x,z)+.035f,z),some(0,.25f));
     if(d()<.6f)brick(f,d()<.4f);else pantile(f);
   }
 }
 void rails(){
   for(int s:{-1,1})for(float z=-53;z<-19.5f;z+=2.4f){
     if(z>-37.6f&&z<-33.4f)continue;
     auto lie=[&](float at){return v(s*.52f+.05f*sinf(.31f*at),ground+.052f+.045f*(field(at*.3f,s*3.f,51)-.5f),at);};
     V a=lie(z),b=lie(z+2.38f);
     Frame f=along(a,b);
     m.seed=.3f;
     float n=len(b-a);
     block(f,v(0,0,0),v(n,.03f,.062f),DEEP_IRON);block(f,v(0,-.05f,0),v(n,.07f,.02f),DEEP_IRON);
     if(d()<.4f)for(int k:{-1,1}){block(f,v(.5f*n-.05f,-.03f,k*.03f),v(.42f,.05f,.016f),DEEP_IRON);for(int e=0;e<4;e++)bolt(f.at(.5f*n-.2f+.1f*e,-.02f,k*.038f),f.z*float(k),.016f,.014f);}
   }
   m.seed=.3f;
   for(int s:{-1,1}){
     V p=v(s*.52f,ground+.05f,-38);
     for(int k=0;k<7;k++){V q=p+v(-s*.02f*k*k*.3f,.035f*k*k*(s>0?.5f:.24f)*.28f,.36f);Frame f=along(p,q);block(f,rgb(0),v(len(q-p)+.02f,.03f,.062f),DEEP_IRON);block(f,v(0,-.05f,0),v(len(q-p)+.02f,.07f,.02f),DEEP_IRON);p=q;}
   }
 }
 void build(){
   m.seed=.5f;
   m.quad(v(-10,ground+waterline,back),v(-10,ground+waterline,squareStarts),v(10,ground+waterline,squareStarts),v(10,ground+waterline,back),DEEP_WATER);
   m.quad(v(-squareHalf,ground+waterline,squareStarts),v(-squareHalf,ground+waterline,squareEnds),v(squareHalf,ground+waterline,squareEnds),v(squareHalf,ground+waterline,squareStarts),DEEP_WATER);
   slab(v(-10.5f,ground-1.2f,back-1),v(10.5f,ground-.42f,squareStarts),DEEP_SHADE);
   slab(v(-squareHalf-.5f,ground-1.2f,squareStarts-.5f),v(squareHalf+.5f,ground-.42f,squareEnds),DEEP_SHADE);
   mud();kerbs();footways();plazaFlags();squareFlags();setts();drains();rails();litter();gravel();
   grate(v(-7.9f,ground+.215f,-.2f),.4f,.62f,.62f);
 }
};
}
