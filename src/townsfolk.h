#pragma once
#include "dye.h"
#include "portrait.h"
#include <algorithm>

namespace townsfolk {
enum Outline{COAT,ROBE,CLOAK,SKIRT,WORKER,JACKET,ELDER,CAPE,FORMAL,BRUTE,CHILD,QUILL,SHELLBACK,COURIER,OUTLINES};
enum Cover{BARE,HOOD,SEDGE,BRIM,WRAP,KERCHIEF,CAP,HELMET,TALL,CREST,COVERS};
enum Load{EMPTY,PACK,FRAME,BASKET,BOX,YOKE,TRUCK,TOTE,HEADLOAD,ROLL,RIDER,STICK,UMBRELLA,SACK,LANTERN,LOADS};
enum Locks{CROP,BUN,LONG,HALO,BRAID,SHAVEN,BOB,LOCKS};
enum Sleeve{SLIM,WIDE,BARED};

struct Build{float shoulder,chest,waist,hip,belly,skull,hipHeight;};
struct Gait{float arm,sway,bob,lean,stoop,roll,nod;};
struct Look{
 Outline outline;Cover cover;Load load;Locks locks;
 Build build;Gait gait;
 float main,second,accent,legs,leather,skin,hair,key,hem;
 bool woman,lit,apron;
 U id;
 bool person()const{return outline<QUILL;}
};

constexpr V worn[]={
 {.036f,.039f,.047f},{.068f,.074f,.045f},{.088f,.056f,.035f},{.044f,.066f,.098f},{.075f,.036f,.058f},
 {.047f,.079f,.061f},{.128f,.126f,.119f},{.148f,.112f,.078f},{.151f,.059f,.036f},{.052f,.044f,.041f},
 {.031f,.056f,.062f},{.107f,.083f,.069f}};
constexpr V pale[]={{.31f,.255f,.17f},{.43f,.4f,.335f},{.27f,.29f,.28f},{.36f,.27f,.2f}};
constexpr V vivid[]={
 {.79f,.37f,.035f},{.64f,.062f,.024f},{.035f,.36f,.37f},{.44f,.042f,.17f},{.71f,.57f,.1f},
 {.042f,.13f,.47f},{.075f,.35f,.16f},{.69f,.66f,.58f}};
inline float hueOf(const V* list,int n,Dice& d,int weave=dye::CLOTHES){
 V a=list[d.choose(n)];
 return dye::pack(a*(.78f+.44f*d()),weave);
}
inline float wornDye(Dice& d,int weave=dye::CLOTHES){return hueOf(worn,12,d,weave);}
inline float paleDye(Dice& d,int weave=dye::CLOTHES){return hueOf(pale,4,d,weave);}
inline float vividDye(int k,int weave=dye::CLOTHES){return dye::pack(vivid[k&7],weave);}

inline Gait gaitOf(Outline a){
 constexpr Gait walks[OUTLINES]={
  {.95f,1,1,.012f,0,1,0},{0,.45f,.42f,.004f,0,.2f,0},{.35f,1.25f,.92f,.034f,0,1.2f,.2f},{.62f,2.35f,.8f,.002f,0,.9f,0},
  {1.25f,1.7f,1,.024f,0,1.7f,.2f},{1.1f,1.1f,1.1f,.018f,0,1.1f,.4f},{.3f,1.2f,.5f,.01f,.5f,.8f,1.2f},
  {.4f,1.1f,.7f,.052f,.13f,.7f,1},{.42f,.6f,.72f,-.014f,0,.4f,0},{.7f,3.1f,.8f,-.008f,0,2.9f,.2f},
  {1.35f,1.5f,1.1f,.02f,0,1.5f,.8f},{.55f,1.3f,1.5f,.028f,0,.6f,2.2f},{.5f,3.4f,.62f,.06f,.2f,3.1f,.6f},{0,.12f,.5f,0,0,0,0}};
 return walks[a];
}
inline Build buildOf(Outline a,bool woman,Dice& d){
 float k=.94f+.12f*d(),heavy=d();
 Build b=woman?Build{.113f*k,.095f*k,(.074f+.021f*heavy)*k,(.098f+.017f*heavy)*k,.009f,1,.511f}
              :Build{.131f*k,.106f*k,(.087f+.026f*heavy*heavy)*k,(.091f+.012f*heavy)*k,.002f+.017f*heavy*heavy,.985f,.511f};
 if(a==WORKER){b.shoulder*=1.07f;b.chest*=1.05f;}
 if(a==BRUTE)b={.166f*k,.146f*k,.143f*k,.128f*k,.043f,.96f,.505f};
 if(a==ELDER){b.shoulder*=.93f;b.belly+=.008f;b.hipHeight=.486f;}
 if(a==FORMAL){b.shoulder*=1.04f;b.waist*=.94f;}
 if(a==CHILD)b={.121f,.106f,.104f,.108f,.012f,1.38f,.468f};
 if(a==QUILL)b={.092f,.076f,.062f,.067f,0,.9f,.542f};
 if(a==SHELLBACK)b={.169f,.158f,.151f,.144f,.025f,.92f,.452f};
 return b;
}
inline Look lookOf(Outline outline,U id){
 Dice d{hash32(id*2654435761u+911)};
 Look a{};
 a.outline=outline;a.id=id;a.key=d();
 a.woman=outline==SKIRT||(outline!=BRUTE&&d()<.47f);
 a.build=buildOf(outline,a.woman,d);
 a.gait=gaitOf(outline);
 a.skin=.02f+.96f*d();
 a.main=d()<.86f?wornDye(d):paleDye(d);
 a.second=d()<.72f?wornDye(d):paleDye(d);
 a.accent=vividDye(d.choose(8));
 if(d()<.6f)a.accent=dye::pack(mix(dye::colour(a.accent),rgb(.11f),.45f)*.52f);
 a.legs=dye::shade(wornDye(d),.72f);
 a.leather=.1f+.8f*d();
 float grey=outline==ELDER?1.f:d();
 a.hair=grey>.9f?dye::pack(rgb(.24f+.29f*d())):d()<.08f?dye::shade(vividDye(d.choose(8)),.5f):.02f+.95f*d()*d();
 a.locks=Locks(a.woman?(d()<.5f?1+d.choose(4):BOB):(d()<.62f?CROP:d()<.5f?SHAVEN:1+d.choose(4)));
 auto pick=[&](std::initializer_list<int> list){return *(list.begin()+d.choose(int(list.size())));};
 switch(outline){
 case COAT:a.cover=Cover(pick({BARE,BARE,BRIM,CAP,HOOD,KERCHIEF}));a.hem=.13f+.15f*d();break;
 case ROBE:a.cover=Cover(pick({HOOD,WRAP,KERCHIEF,BARE,TALL}));a.hem=.036f;a.main=d()<.6f?a.main:paleDye(d);break;
 case CLOAK:a.cover=Cover(pick({HOOD,HOOD,BRIM,BARE,WRAP}));a.hem=.14f+.13f*d();break;
 case SKIRT:a.cover=Cover(pick({BARE,BARE,KERCHIEF,WRAP,BRIM}));a.hem=.052f+.05f*d();break;
 case WORKER:a.cover=Cover(pick({HELMET,HELMET,CAP,BARE}));a.hem=.47f;a.accent=dye::shade(vividDye(d()<.6f?0:4),d()<.45f?.4f:.85f);break;
 case JACKET:a.cover=Cover(pick({BARE,CAP,HOOD,BARE}));a.hem=.43f+.045f*d();break;
 case ELDER:a.cover=Cover(pick({KERCHIEF,CAP,BRIM,BARE}));a.hem=a.woman?.07f:.22f;a.load=STICK;break;
 case CAPE:a.cover=SEDGE;a.hem=.27f;a.main=d()<.55f?dye::pack(v(.27f,.2f,.105f)*(.7f+.5f*d())):wornDye(d,dye::OILSKIN);break;
 case FORMAL:a.cover=Cover(pick({TALL,CREST,CREST,BARE}));a.hem=.075f+.06f*d();break;
 case BRUTE:a.cover=Cover(pick({BARE,CAP,WRAP}));a.locks=SHAVEN;a.hem=.4f;break;
 case CHILD:a.cover=Cover(pick({HOOD,CAP,BARE,KERCHIEF}));a.hem=.3f;if(d()<.6f)a.main=dye::shade(vividDye(d.choose(8)),.7f);break;
 case QUILL:a.hem=.21f;a.skin=dye::pack(d()<.5f?v(.075f,.17f,.2f):v(.25f,.13f,.036f));break;
 case SHELLBACK:a.hem=.36f;a.skin=dye::pack(d()<.5f?v(.13f,.12f,.085f):v(.17f,.085f,.062f));break;
 default:a.main=dye::pack(d()<.5f?v(.43f,.4f,.33f):v(.5f,.21f,.035f),dye::SHELL);break;
 }
 return a;
}

struct Pose{
 V hip,chest,neck,wrist[2],ankle[2],pole[2];
 float yaw,pitch,swing,load,pace,phase;
 V spine(float q)const{return q<.7f?mix(hip,chest,q/.7f):mix(chest,neck,(q-.7f)/.3f);}
};
constexpr float upperArm=.172f,foreArm=.159f,thigh=.247f,shin=.238f;
inline V shoulderOf(const Look& a,const Pose& p,int s){
 return p.chest+v(s*(a.build.shoulder-.024f),.022f-.012f*a.gait.roll*s*p.load,-.031f*s*p.swing);
}
inline Pose upright(const Look& a,float phase,float pace,float t,bool still){
 const Gait& g=a.gait;
 Pose p;
 p.phase=phase;p.pace=pace;
 p.swing=sinf(phase)*pace;p.load=cosf(phase)*pace;
 float pulse=2*PI*a.key,breath=.003f*sinf(t*1.82f+pulse);
 float shift=still?.021f*sinf(t*.83f+pulse):-.014f*g.sway*p.load;
 p.hip=v(shift,a.build.hipHeight-.011f*sat(1-g.bob)-.033f*g.bob*p.swing*p.swing,0);
 float bend=g.stoop+(g.lean+.016f*pace)/.212f;
 p.chest=p.hip+v(-.62f*shift,.212f*cosf(bend)+breath,.212f*sinf(bend));
 float nape=g.stoop*1.5f+.3f*g.lean;
 p.neck=p.chest+v(-.25f*shift,.087f*cosf(nape),.087f*sinf(nape));
 p.yaw=(rnd(a.id+61)-.5f)*.62f+.14f*sinf(t*.97f+pulse);
 p.pitch=.04f*cosf(1.37f*t+a.key*41)-.05f-.024f*g.nod*cosf(2*phase)*pace-.35f*g.stoop;
 for(int s:{-1,1}){
   int k=s>0;
   p.ankle[k]=wardrobe::ankleAt(phase,s,pace,still);
   V shoulder=shoulderOf(a,p,s);
   float spread=a.outline==BRUTE||a.outline==SHELLBACK?.046f:a.outline==WORKER?.031f:.017f;
   p.wrist[k]=shoulder+v(s*spread,-.294f,.034f-.121f*g.arm*s*p.swing);
   p.pole[k]=v(.34f*s,-.1f,-1);
 }
 return p;
}

struct Figure : wardrobe::Portrait {
 const Look& a;
 const int level;
 const bool closeUp;
 bool gripping=false;
 Figure(Mesh& dst,V at,float tall,float yaw,const Look& look,int detail,bool portrait)
  :wardrobe::Portrait{{{dst,at,tall,cosf(yaw),sinf(yaw)}}},a(look),level(detail),closeUp(portrait){}
 int by(int distant,int middle,int close)const{return level==0?distant:level==1?middle:close;}

 template<class Sample,class Tint>
 void drape(int n,int rows,U mat,Sample sample,Tint tint,bool closed=true){
   constexpr int widest=24,tallest=22;
   V p[tallest][widest],w[tallest][widest],u[tallest][widest];
   for(int j=0;j<=rows;j++)for(int i=0;i<n;i++){
     float phi=2*PI*i/n;
     p[j][i]=sample(j,phi,sinf(phi),cosf(phi));
     w[j][i]=world(p[j][i]);
   }
   for(int j=0;j<=rows;j++)for(int i=0;i<n;i++){
     V side=p[j][(i+1)%n]-p[j][(i+n-1)%n],up=p[j<rows?j+1:j][i]-p[j?j-1:0][i];
     u[j][i]=rotate(unit(cross(side,up)));
   }
   for(int j=1;j<=rows;j++)for(int i=0;i<n;i++){
     int k=(i+1)%n;
     m.seed=tint(j-1,2*PI*(i+.5f)/n);
     m.smoothTri(w[j-1][i],w[j-1][k],w[j][k],mat,u[j-1][i],u[j-1][k],u[j][k]);
     m.smoothTri(w[j][k],w[j][i],w[j-1][i],mat,u[j][k],u[j][i],u[j-1][i]);
   }
   if(!closed)return;
   for(int j:{0,rows}){
     V mid=rgb(0);
     for(int i=0;i<n;i++)mid=mid+w[j][i];
     mid=mid/float(n);
     m.seed=tint(j?rows-1:0,0);
     for(int i=0;i<n;i++){
       int k=(i+1)%n;
       if(j)m.tri(mid,w[j][i],w[j][k],mat);else m.tri(mid,w[j][k],w[j][i],mat);
     }
   }
 }
 void limb(V from,V to,float r,float end,U mat,float seed,float creases=0,float depth=1){
   V axis=unit(to-from),back=unit(cross(X,axis)),across=cross(axis,back);
   int rows=creases>0?by(1,3,6):1;
   drape(by(5,7,10),rows,mat,[&](int j,float phi,float s,float c){
     float u=float(j)/rows;
     float fold=creases*(.16f*sinf(PI*u)+(level==2?.09f*sinf(19*u+2.1f*c+3*s+7*a.key)+.05f*sinf(4*phi+5*u):0));
     float radius=mix(r,end,u)*(1+fold);
     return mix(from,to,u)+across*(s*radius)+back*(c*radius*depth);
   },[&](int,float){return seed;});
 }
 void ball(V centre,V right,V up,V front,U mat,float seed){
   int bands=by(3,4,6);
   drape(by(6,8,11),bands,mat,[&](int j,float,float s,float c){
     float lift=1.31f*(2.f*j/bands-1);
     return centre+up*sinf(lift)+(right*s+front*c)*cosf(lift);
   },[&](int,float){return seed;});
 }
 void ball(V centre,V size,U mat,float seed){ball(centre,X*size.x,Y*size.y,Z*size.z,mat,seed);}
 void rod(V from,V to,float r,U mat,float seed=.4f){
   m.seed=seed;
   m.tube(world(from),world(to),r*height,r*height,mat,by(4,5,7));
 }
 void crate(V centre,V size,U mat,float seed){m.seed=seed;box(centre,size,mat);}

 struct Cut{float hem,width,depth,folds,crimp;};
 float legLine(const Pose& p,int s,float y)const{
   V ankle=p.ankle[s>0];
   float kneeY=.5f*(p.hip.y+ankle.y),kneeZ=.5f*ankle.z+.028f+.05f*fabsf(p.swing);
   return y>kneeY?mix(kneeZ,p.hip.z,sat((y-kneeY)/(p.hip.y-kneeY))):mix(ankle.z,kneeZ,sat((y-ankle.y)/(kneeY-ankle.y)));
 }
 struct Girth{float wide,deep;};
 Girth girth(float q)const{
   const Build& b=a.build;
   struct Ring{float q,w,d;};
   const Ring rings[]={{0,b.hip,b.hip*.83f},{.3f,b.waist,b.waist*.79f},{.58f,b.chest,b.chest*(a.woman?.86f:.77f)},
     {.74f,b.shoulder*.96f,b.chest*.76f},{.86f,b.shoulder*.8f,b.chest*.63f},{.95f,b.shoulder*.46f,b.chest*.5f},{1,.047f,.05f}};
   int k=0;
   while(k<5&&q>rings[k+1].q)k++;
   float u=sat((q-rings[k].q)/(rings[k+1].q-rings[k].q));
   return {mix(rings[k].w,rings[k+1].w,u),mix(rings[k].d,rings[k+1].d,u)};
 }
 V bodyLine(const Pose& p,float q,float phi,float s,float c,float loose=0)const{
   const Build& b=a.build;
   Girth ring=girth(q);
   float wide=ring.wide+loose,deep=ring.deep+loose;
   float paunch=b.belly*ease(0,.27f,q)*ease(.66f,.34f,q)*sat(c+.2f);
   float hump=.05f*a.gait.stoop*sinf(PI*q);
   float crease=level==2?.0019f*sinf(9*phi+16*a.key+9*q):0;
   V middle=p.spine(q);
   return middle+v(s*(wide+crease),-.045f*a.gait.roll*p.load*s*q*wide,
                   c*(deep+crease)+paunch-hump+s*p.swing*mix(.046f,-.031f,q));
 }
 template<class Tint>
 void garment(const Pose& p,Cut cut,U mat,Tint tint,float top=1,float loose=.006f){
   const float* upper;int count;
   constexpr float fine[]={0,.12f,.24f,.36f,.48f,.58f,.67f,.74f,.81f,.87f,.93f,.97f,1};
   constexpr float medium[]={0,.3f,.58f,.74f,.86f,.95f,1};
   constexpr float rough[]={0,.3f,.62f,.8f,.93f,1};
   if(level==2){upper=fine;count=13;}else if(level==1){upper=medium;count=7;}else{upper=rough;count=6;}
   while(count>1&&upper[count-1]>top+.001f)count--;
   const int low=by(2,3,6);
   const float hem=fminf(cut.hem,p.hip.y-.03f);
   const Build& b=a.build;
   auto rowAt=[&](int j){return j<low?float(j-low)/low:upper[j-low];};
   drape(by(8,12,20),low+count-1,mat,[&](int j,float phi,float s,float c){
     float q=rowAt(j);
     if(q>=0)return bodyLine(p,q,phi,s,c,loose);
     float u=-q,y=mix(p.hip.y,hem,u);
     float leg=mix(legLine(p,-1,y),legLine(p,1,y),.5f+.5f*s);
     float fold=1+cut.crimp*u*(cosf(cut.folds*phi+9*a.key)+.4f*cosf((cut.folds+4)*phi-5*a.key));
     float flare=u*(2-u)*.55f+u*.45f;
     float wide=mix(b.hip+loose,cut.width,flare)*fold,deep=mix(b.hip*.83f+loose,cut.depth,flare)*fold;
     float flutter=.009f*u*u*sinf(2*p.phase+2*phi+9*a.key)*p.pace;
     return v(p.hip.x*(1-u)+s*wide+flutter,y+.006f*u*cosf(3*phi+5*a.key),
              mix(p.hip.z,0.f,u)+c*deep+leg*.94f*u-.019f*u*p.pace+s*p.swing*.046f*(1-u));
   },[&](int j,float phi){
     float q=.5f*(rowAt(j)+rowAt(j+1)),seed=tint(q,phi);
     return q<0?pleat(seed,cut.folds*phi+9*a.key):seed;
   });
 }
 static float pleat(float seed,float turn){
   return dye::weave(seed)==dye::CLOTHES?dye::shade(seed,.93f+.27f*cosf(turn)):seed;
 }
 template<class Tint>
 void mantle(const Pose& p,float bottom,float width,float depth,float folds,float crimp,Tint tint,float lift=0,float skew=0){
   int rows=by(3,5,8);
   float shoulder=a.build.shoulder+.017f,crest=p.neck.y-.008f+lift;
   drape(by(8,13,22),rows,TWILL,[&](int j,float phi,float s,float c){
     float u=1-float(j)/rows;
     float drop=u<.3f?ease(0,1,u/.3f)*.34f:mix(.34f,1.f,(u-.3f)/.7f);
     float hem=bottom+skew*s-.02f*c;
     float y=mix(crest,hem,fmaxf(.02f,drop*u<.02f?.02f:mix(u*.5f,1.f,u)));
     float over=ease(0,.3f,u);
     float fold=1+crimp*ease(.25f,1,u)*(cosf(folds*phi+7*a.key)+.45f*cosf((folds+3)*phi-3*a.key));
     float wide=(u<.3f?mix(.052f,shoulder,over):mix(shoulder,width,(u-.3f)/.7f))*fold;
     float deep=(u<.3f?mix(.057f,a.build.chest*.9f,over):mix(a.build.chest*.9f,depth,(u-.3f)/.7f))*fold;
     float along=sat((p.neck.y-y)/fmaxf(.05f,p.neck.y-p.hip.y));
     V middle=y>p.hip.y?p.spine(1-along):v(p.hip.x,y,p.hip.z);
     Girth body=girth(1-along);
     wide=fmaxf(wide,body.wide+(along>.2f?.034f:.012f));
     deep=fmaxf(deep,body.deep+.02f+(c>0?a.build.belly:.05f*a.gait.stoop));
     float leg=y<p.hip.y?mix(legLine(p,-1,y),legLine(p,1,y),.5f+.5f*s)*.72f:0;
     float drag=-.05f*u*u*p.pace,flutter=.012f*u*u*sinf(2*p.phase+2*phi+9*a.key)*p.pace;
     return v(middle.x+s*wide+flutter,y-.012f*a.gait.roll*p.load*s,
              middle.z+c*deep+leg+drag*sat(.6f-c)-s*p.swing*.03f*a.gait.arm);
   },[&](int j,float phi){
     float u=1-(j+.5f)/rows,seed=tint(u,phi);
     return u>.3f?pleat(seed,folds*phi+7*a.key):seed;
   },false);
 }
 void hand(V wrist,V forward,int s,bool glove){
   U mat=glove?BOOT:a.person()?SKIN:TWILL;
   float seed=glove?.6f*a.leather:a.skin;
   V palm=wrist+forward*.021f;
   if(level<2){ball(palm,v(.017f,.023f,.019f),mat,seed);return;}
   V down=forward,out=unit(cross(down,fabsf(down.y)>.8f?Z:Y)),normal=cross(out,down);
   ball(palm,out*.0185f,down*.0235f,normal*.0115f,mat,seed);
   m.seed=seed;
   for(int j=0;j<4;j++){
     V knuckle=palm+down*.018f+out*((j-1.5f)*.0088f);
     V tip=knuckle+down*(.022f-.003f*fabsf(j-1.4f))+normal*(.008f*(j+1)*.4f);
     section(knuckle,tip,.0056f,.0043f,mat,1,6);
   }
   section(palm+out*(.013f*s),palm+out*(.025f*s)+down*.017f+normal*.005f,.0064f,.0048f,mat,1,6);
 }
 V elbowOf(const Pose& p,int s)const{
   return const_cast<Figure*>(this)->hinge(shoulderOf(a,p,s),p.wrist[s>0],p.pole[s>0],upperArm,foreArm);
 }
 void arm(const Pose& p,int s,Sleeve kind,float seed,bool glove=false){
   V shoulder=shoulderOf(a,p,s),elbow=elbowOf(p,s),wrist=p.wrist[s>0];
   float k=a.build.shoulder/.13f*(a.outline==BRUTE?1.13f:1);
   U skin=a.person()?SKIN:TWILL;
   ball(shoulder,v(.043f,.044f,.043f)*k,kind==BARED?skin:TWILL,kind==BARED?a.skin:seed);
   limb(shoulder,elbow+unit(elbow-shoulder)*.014f,.04f*k,.032f*k,kind==BARED&&a.outline==BRUTE?skin:TWILL,
        kind==BARED&&a.outline==BRUTE?a.skin:seed,1);
   if(kind==WIDE){
     V along=unit(wrist-elbow);
     int rows=by(2,3,5);
     drape(by(6,8,14),rows,TWILL,[&](int j,float phi,float sn,float c){
       float u=float(j)/rows,r=mix(.037f,.053f,u);
       V side=unit(cross(along,fabsf(along.y)>.9f?Z:Y)),down=cross(side,along);
       if(down.y>0)down=-down;
       float hang=sat(c)*.069f*u*u*(1+.1f*sinf(3*phi+a.key*9));
       return mix(elbow,wrist+along*.012f,u)+side*(sn*r)+down*(c*r+hang);
     },[&](int j,float){return j==rows-1?a.second:seed;});
   }else limb(elbow-unit(wrist-elbow)*.012f,wrist,(kind==BARED?.031f:.033f)*k,(kind==BARED?.021f:.024f)*k,
              kind==BARED?skin:TWILL,kind==BARED?a.skin:seed,kind==BARED?0:1);
   if(kind==SLIM&&level)limb(mix(elbow,wrist,.84f),wrist+unit(wrist-elbow)*.004f,.028f*k,.027f*k,TWILL,dye::shade(seed,.6f));
   if(!gripping||s<0)hand(wrist,unit(unit(wrist-elbow)+v(0,-.25f,.12f)),s,glove);
 }
 void shoe(V ankle,V knee){
   if(level==2){boot(ankle,knee,.6f*a.leather,6*a.key);return;}
   m.seed=.6f*a.leather;
   box(ankle+v(0,-.0245f,.028f),v(.068f,.049f,.134f),BOOT);
   if(level)limb(ankle-Y*.02f,ankle+unit(knee-ankle)*.085f,.031f,.035f,BOOT,.6f*a.leather);
 }
 V kneeOf(const Pose& p,int s,bool reversed=false)const{
   V top=p.hip+v(s*.049f*a.build.hip/.092f,0,s*.012f*p.swing);
   return const_cast<Figure*>(this)->hinge(top,p.ankle[s>0],v(.12f*s,0,reversed?-1.f:1.f),thigh,shin);
 }
 void legs(const Pose& p,float cover,float seed,float stout=1,bool reversed=false){
   for(int s:{-1,1}){
     V top=p.hip+v(s*.049f*a.build.hip/.092f,0,s*.012f*p.swing),ankle=p.ankle[s>0],knee=kneeOf(p,s,reversed);
     if(cover>.2f)limb(top+Y*.014f,knee-Y*.012f,.056f*stout,.041f*stout,TWILL,seed,1);
     if(cover>.09f)limb(knee+Y*.016f,ankle+Y*.022f,.041f*stout,.031f*stout,TWILL,seed,1);
     shoe(ankle,knee);
   }
 }

 struct Skull{V c,right,up,front;float k;
  V at(float x,float y,float z)const{return c+(right*x+up*y+front*z)*k;}};
 Skull skull(const Pose& p)const{
   Skull h;
   h.right=v(cosf(p.yaw),0,-sinf(p.yaw));
   h.front=v(sinf(p.yaw)*cosf(p.pitch),sinf(p.pitch),cosf(p.yaw)*cosf(p.pitch));
   h.up=cross(h.front,h.right);
   h.k=a.build.skull;
   h.c=p.neck+Y*(.046f+.06f*h.k)+Z*.012f+h.front*.016f;
   return h;
 }
 template<int R>
 void turned(const Skull& h,const float (&shape)[R][4],int n,float seed,U mat=TWILL,float trim=0,int band=-1,bool closed=true){
   drape(n,R-1,mat,[&](int j,float,float s,float c){
     return h.at(shape[j][1]*s,shape[j][0],shape[j][3]+shape[j][2]*c);
   },[&](int j,float){return j==band?trim:seed;},closed);
 }
 void face(const Skull& h,const Pose& p,float t){
   int style=a.woman?(a.locks==BUN?1:a.locks==BRAID?4:2):a.locks==CROP?0:3;
   if(a.cover!=BARE&&!a.woman)style=3;
   if(a.cover!=BARE&&a.woman)style=2;
   float blink=ease(.093f,.021f,fabsf(3.37f*remainderf(t/3.37f+a.key,1.f)));
   float dark=dye::packed(a.hair)?.93f:a.hair;
   Portrait::face(h.c,p.yaw,p.pitch,a.skin,dark,style,blink,.39f*sinf(t*2.15f+a.key*10),0,a.key,a.id,false,.4f);
 }
 void head(const Pose& p,float t){
   Skull h=skull(p);
   m.seed=a.skin;
   limb(p.neck-Y*.03f,h.at(0,-.038f,-.012f),.036f,.03f*h.k,SKIN,a.skin);
   if(closeUp)face(h,p,t);
   else{
     V r=h.right*h.k,u=h.up*h.k,f=h.front*h.k;
     ball(h.at(0,-.004f,0),r*.0455f,u*.061f,f*.057f,SKIN,a.skin);
     if(level){
       m.seed=a.skin;
       section(h.at(0,.004f,.051f),h.at(0,-.019f,.066f),.0055f*h.k,.0085f*h.k,SKIN,1,6);
       for(int s:{-1,1}){
         m.seed=.05f;
         box(h.at(s*.018f,.002f,.0525f),v(.0135f,.0052f,.009f)*h.k,BOOT);
         ball(h.at(s*.0435f,-.009f,-.003f),r*.006f,u*.015f,f*.009f,SKIN,a.skin*.8f);
       }
       if(!a.woman&&a.key>.52f&&a.outline!=CHILD)
         ball(h.at(0,-.043f,.022f),r*.036f,u*.024f,f*.034f,dye::packed(a.hair)?KNIT:HAIR,a.hair);
     }
     if(a.cover!=HOOD&&a.cover!=KERCHIEF)hairdo(h,p,t);
   }
   headwear(h,p,t);
 }
 void hairdo(const Skull& h,const Pose& p,float t){
   U mat=dye::packed(a.hair)?KNIT:HAIR;
   V r=h.right*h.k,u=h.up*h.k,f=h.front*h.k;
   bool covered=a.cover!=BARE;
   if(a.locks==SHAVEN){
     if(a.key<.5f)ball(h.at(0,.012f,-.021f),r*.0465f,u*.045f,f*.047f,mat,a.hair);
     return;
   }
   if(a.locks==HALO&&!covered){
     ball(h.at(0,.034f,-.018f),r*.092f,u*.08f,f*.084f,mat,a.hair);
     return;
   }
   if(!covered)ball(h.at(0,.024f,-.014f),r*.053f,u*.049f,f*.056f,mat,a.hair);
   ball(h.at(0,-.006f,-.035f),r*.047f,u*.052f,f*.036f,mat,a.hair);
   float sway=.014f*sinf(p.phase+.6f)*p.pace;
   if(a.locks==BUN&&!covered)ball(h.at(0,.062f,-.041f),r*.034f,u*.033f,f*.034f,mat,a.hair);
   if(a.locks==BOB)for(int s:{-1,1})ball(h.at(s*.042f,-.03f,-.012f),r*.019f,u*.041f,f*.04f,mat,a.hair);
   if(a.locks==LONG){
     V nape=h.at(0,-.01f,-.05f),end=p.chest+v(sway,-.035f,-a.build.chest*.86f);
     limb(nape,end,.05f*h.k,.036f,mat,a.hair,1,.42f);
   }
   if(a.locks==BRAID){
     V last=h.at(0,.02f,-.062f);
     for(int j=1;j<=by(1,3,4);j++){
       float q=float(j)/by(1,3,4);
       V next=mix(h.at(0,.02f,-.062f),p.chest+v(sway*2,-.11f,-a.build.chest-.012f),q)-Z*(.03f*sinf(PI*q));
       limb(last,next,.021f-.006f*q,.018f-.006f*q,mat,a.hair);
       last=next;
     }
     ball(last,v(.013f,.013f,.013f),TWILL,a.accent);
   }
 }
 void headwear(const Skull& h,const Pose& p,float t){
   int n=by(8,12,18);
   float k=a.key;
   switch(a.cover){
   case HOOD:{
     float peak=a.outline==CHILD||k>.6f?.022f:0;
     constexpr float rows[][3]={{-.112f,.098f,.088f},{-.083f,.081f,.079f},{-.046f,.069f,.075f},{-.008f,.067f,.077f},
                                {.028f,.064f,.075f},{.056f,.053f,.063f},{.077f,.03f,.039f},{.086f,.008f,.012f}};
     drape(by(8,12,16),7,TWILL,[&](int j,float,float s,float c){
       float y=rows[j][0],opening=ease(.35f,.86f,c)*ease(-.076f,-.036f,y)*ease(.062f,.036f,y);
       float deep=c>0?mix(rows[j][2],.03f,opening):rows[j][2]+peak*ease(-.02f,.07f,y);
       V rim=h.at(rows[j][1]*s,y,c*deep-.008f-peak*ease(.03f,.086f,y));
       if(j==0)rim=mix(rim,p.neck+v(s*a.build.shoulder*.72f,.006f,c*.072f),.75f);
       return rim;
     },[&](int j,float phi){
       bool face=fabsf(sinf(phi))<.55f&&cosf(phi)>0&&j>1&&j<5;
       return face?dye::pack(rgb(.012f)):j==0?dye::shade(a.main,.8f):a.main;
     });
     if(peak>0&&a.outline==CHILD)for(int s:{-1,1})ball(h.at(s*.038f,.083f,-.01f),v(.016f,.025f,.013f)*h.k,TWILL,a.main);
     break;}
   case SEDGE:{
     float r=.165f+.052f*k;
     const float shape[][4]={{.026f,.055f,.06f,-.004f},{.031f,r*.97f,r,-.006f},{.036f,r,r*1.03f,-.006f},
                             {.062f,r*.62f,r*.64f,-.006f},{.091f,r*.24f,r*.25f,-.006f},{.113f,.012f,.012f,-.006f}};
     float straw=k<.6f?dye::pack(v(.44f,.32f,.15f)*(.7f+.5f*k)):dye::shade(a.main,1.35f);
     turned(h,shape,by(9,14,22),straw,TWILL,dye::shade(straw,.72f),3);
     break;}
   case BRIM:{
     float r=.099f+.036f*k;
     const float shape[][4]={{.017f,.059f,.069f,-.006f},{.012f,r,r*1.1f,-.006f},{.018f,r,r*1.1f,-.006f},{.027f,.06f,.071f,-.006f},
                             {.043f,.058f,.068f,-.006f},{.083f,.049f,.06f,-.008f},{.087f,.03f,.04f,-.008f}};
     turned(h,shape,n,dye::shade(a.second,.85f),TWILL,a.accent,3);
     break;}
   case WRAP:{
     const float shape[][4]={{-.002f,.062f,.068f,-.011f},{.017f,.081f,.087f,-.013f},{.041f,.089f,.094f,-.017f},
                             {.068f,.079f,.085f,-.022f},{.089f,.052f,.057f,-.025f},{.098f,.018f,.02f,-.026f}};
     drape(n,5,TWILL,[&](int j,float phi,float s,float c){
       float twist=1+.045f*sinf(2*phi+2.4f*j)+(level==2?.02f*sinf(7*phi+3*j):0);
       return h.at(shape[j][1]*s*twist,shape[j][0]+.011f*s,shape[j][3]+shape[j][2]*c*twist);
     },[&](int j,float phi){return dye::shade(a.accent,(j+int(phi*2))%2?.82f:1.04f);});
     limb(h.at(.045f,.01f,-.07f),p.chest+v(.05f,.0f,-a.build.chest*.9f),.022f,.03f,TWILL,dye::shade(a.accent,.86f),1,.4f);
     break;}
   case KERCHIEF:{
     constexpr float rows[][3]={{-.13f,.112f,.098f},{-.086f,.078f,.074f},{-.044f,.058f,.066f},{-.005f,.057f,.069f},
                                {.035f,.057f,.069f},{.06f,.044f,.054f},{.073f,.02f,.027f}};
     drape(by(8,12,16),6,TWILL,[&](int j,float phi,float s,float c){
       float y=rows[j][0],opening=ease(.4f,.86f,c)*ease(-.075f,-.04f,y)*ease(.056f,.03f,y);
       float deep=c>0?mix(rows[j][2],.036f,opening):rows[j][2];
       V rim=h.at(rows[j][1]*s,y+(level==2?.003f*sinf(5*phi+j):0),c*deep-.006f);
       if(j==0)rim=mix(rim,p.neck+v(s*a.build.shoulder*.78f,-.014f,c*.081f),.8f);
       return rim;
     },[&](int j,float){return j==4&&k>.5f?dye::shade(a.accent,.45f):a.accent;});
     break;}
   case CAP:{
     const float shape[][4]={{-.004f,.052f,.061f,-.008f},{.012f,.057f,.067f,-.009f},{.026f,.057f,.067f,-.01f},
                             {.05f,.05f,.06f,-.012f},{.068f,.031f,.038f,-.014f},{.074f,.009f,.011f,-.015f}};
     turned(h,shape,n,k<.4f?a.accent:a.second,KNIT,dye::shade(a.second,.6f),1);
     if(k>.55f){m.seed=a.second;box(h.at(0,.016f,.071f),v(.074f,.007f,.047f)*h.k,TWILL);}
     else ball(h.at(0,.083f,-.015f),v(.014f,.014f,.014f)*h.k,KNIT,a.accent);
     break;}
   case HELMET:{
     const float shape[][4]={{.007f,.057f,.066f,-.006f},{.004f,.074f,.089f,-.002f},{.01f,.075f,.09f,-.002f},{.019f,.065f,.075f,-.006f},
                             {.05f,.057f,.066f,-.008f},{.077f,.035f,.043f,-.01f},{.085f,.01f,.013f,-.01f}};
     turned(h,shape,n,dye::pack(dye::colour(a.accent),dye::SHELL),TWILL);
     m.seed=.8f;box(h.at(0,.033f,.066f),v(.021f,.017f,.013f),WARM);
     break;}
   case TALL:{
     float up=.075f+.07f*k;
     const float shape[][4]={{.004f,.055f,.065f,-.008f},{.027f,.057f,.067f,-.009f},{.031f,.058f,.067f,-.009f},
                             {.05f+up*.5f,.059f,.066f,-.014f},{.05f+up,.063f,.068f,-.02f},{.055f+up,.03f,.035f,-.02f}};
     turned(h,shape,n,a.second,KNIT,a.accent,0);
     break;}
   case CREST:{
     const float shape[][4]={{.006f,.053f,.062f,-.008f},{.037f,.059f,.069f,-.01f},{.062f,.043f,.051f,-.012f},{.072f,.015f,.018f,-.012f}};
     turned(h,shape,n,a.second,TWILL,a.accent,0);
     int ribs=by(6,9,14);
     auto arc=[&](int j,float r,float back){
       float phi=mix(-1.95f,1.95f,float(j)/ribs);
       return h.at(r*sinf(phi),.02f+r*cosf(phi),back);
     };
     for(int j=0;j<ribs;j++){
       float r=.112f+.02f*k;
       m.seed=j%2?a.second:dye::shade(a.second,.7f);
       V i0=arc(j,.05f,-.052f),i1=arc(j+1,.05f,-.052f),o0=arc(j,r,-.071f),o1=arc(j+1,r,-.071f);
       m.quad(world(i0),world(i1),world(o1),world(o0),TWILL);
       limb(o0,o1,.0085f,.0085f,TWILL,a.accent);
     }
     break;}
   default:break;
   }
 }

 void umbrella(V grip,float t){
   float r=.262f+.05f*a.key;
   V axis=unit(v(.05f*sinf(3*a.key),1,-.085f)),hub=grip+axis*(.587f);
   V right=unit(cross(axis,Z)),front=cross(right,axis);
   rod(grip-axis*.06f,hub,.0053f,INK);
   int n=by(8,16,16);
   int weave=a.lit?dye::PAPER:dye::OILSKIN;
   float one=dye::pack(dye::colour(a.accent)*(a.lit?.9f:.75f),weave),two=a.lit?dye::shade(one,.83f):
             dye::pack(dye::colour(a.key<.5f?a.accent:a.second)*.6f,weave);
   constexpr float shape[][2]={{1,-.118f},{.985f,-.103f},{.7f,-.04f},{.36f,.002f},{.06f,.019f}};
   drape(n,4,KNIT,[&](int j,float phi,float s,float c){
     float rib=.5f+.5f*cosf(8*phi);
     float spread=r*shape[j][0]*mix(.952f,1.f,rib);
     return hub+right*(s*spread)+front*(c*spread)+axis*(shape[j][1]*r/.28f+.012f*(1-rib)*shape[j][0]);
   },[&](int j,float phi){
     int panel=int(phi*8/(2*PI));
     float seed=panel%2?two:one;
     return j==0?dye::shade(one,.4f):a.lit?dye::shade(seed,.5f+.25f*j):seed;
   },false);
   rod(hub,hub+axis*.041f,.004f,BRONZE);
   if(a.lit)ball(hub-axis*.075f,v(.013f,.016f,.013f),WARM,.5f);
   if(level==2)for(int k=0;k<8;k++){
     float phi=k*PI/4;
     rod(hub-axis*.03f,hub+(right*sinf(phi)+front*cosf(phi))*(r*.95f)-axis*(.107f*r/.28f),.0021f,INK);
   }
 }
 void parcel(V centre,V size,int k){
   Dice d{hash32(a.id*31+k)};
   V card=d()<.7f?v(.26f,.175f,.1f)*(.7f+.6f*d()):dye::colour(a.second);
   crate(centre,size,TWILL,dye::pack(card));
   if(!level)return;
   crate(centre,v(size.x*.22f,size.y*1.015f,size.z*1.015f),TWILL,d()<.4f?a.accent:dye::pack(card*.55f));
   if(level==2)crate(centre+v(size.x*.26f,size.y*.1f,-size.z*.503f),v(size.x*.24f,size.y*.35f,.003f),TWILL,dye::pack(rgb(.52f)));
 }
 void luggage(const Pose& p,float t){
   V back=p.spine(.55f)-Z*(a.build.chest*.8f+.021f);
   float sway=.012f*p.swing;
   switch(a.load){
   case PACK:{
     float fat=.8f+.5f*a.key;
     int rows=by(2,4,6);
     drape(by(7,10,14),rows,TWILL,[&](int j,float,float s,float c){
       float u=float(j)/rows,r=.62f+.38f*sinf(PI*mix(.12f,.86f,u));
       return back+v(s*.088f*r*fat,mix(-.12f,.1f,u),c*.058f*r*fat-.018f*fat+.02f);
     },[&](int j,float){return j==rows-1?dye::shade(a.accent,.6f):a.second;});
     if(level){
       limb(back+v(-.1f,.12f,-.02f),back+v(.1f,.12f,-.02f),.031f,.031f,TWILL,a.accent);
       crate(back+v(0,-.045f,-.068f*fat),v(.1f,.075f,.03f),TWILL,dye::shade(a.second,.62f));
       for(int s:{-1,1})rod(p.chest+v(s*.066f,.057f,.01f),back+v(s*.067f,-.07f,.03f),.009f,BOOT);
     }
     break;}
   case FRAME:{
     for(int s:{-1,1})rod(back+v(s*.085f,-.16f,0),back+v(s*.098f,.4f,-.02f),.008f,WORKTOP,.6f);
     for(int j=0;j<4;j++){
       float y=-.1f+.112f*j;
       V c=back+v(sway*j*.4f,y,-.066f);
       if(j%2)limb(c-X*(.15f+.02f*j),c+X*(.15f+.02f*j),.054f,.054f,TWILL,j==1?a.accent:a.second,1);
       else parcel(c,v(.21f,.098f,.12f),j);
     }
     limb(back+v(-.19f,.36f,-.05f),back+v(.19f,.37f,-.05f),.035f,.035f,TWILL,dye::shade(a.accent,.8f),1);
     if(level){
       rod(back+v(.1f,.38f,-.03f),back+v(.17f,.42f,-.05f),.005f,INK);
       ball(back+v(.17f+sway,.375f,-.05f),v(.022f,.031f,.022f),KNIT,dye::pack(v(.86f,.5f,.16f),dye::PAPER));
       ball(back+v(-.135f+sway,-.13f,-.07f),v(.032f,.028f,.032f),BRASS,.4f);
     }
     break;}
   case BASKET:{
     constexpr float shape[][2]={{-.15f,.062f},{-.05f,.093f},{.055f,.116f},{.066f,.122f},{.058f,.106f}};
     V c=back-Z*.062f;
     drape(by(8,11,16),4,TWILL,[&](int j,float phi,float s,float co){
       float weave=level==2?1+.03f*sinf(8*phi+PI*j):1;
       return c+v(s*shape[j][1]*weave,shape[j][0],co*shape[j][1]*weave*.86f);
     },[&](int j,float){return dye::pack(v(.29f,.19f,.09f)*(j%2?.7f:1));});
     Dice d{a.id+5};
     for(int j=0;j<by(3,6,10);j++){
       float ang=2.4f*j,r=.024f*sqrtf(float(j));
       m.seed=.45f+.5f*d();
       float size=.032f+.012f*d();
       ball(c+v(sinf(ang)*r,.067f+.012f*d(),cosf(ang)*r),v(size,size*(1+.8f*(j%3==0)),size),PRODUCE,m.seed);
     }
     break;}
   case BOX:{
     V c=shoulderOf(a,p,1)+v(.03f,.128f,-.012f);
     parcel(c,v(.17f+.05f*a.key,.13f+.04f*a.key,.27f),1);
     if(a.key>.6f)parcel(c+Y*.125f,v(.15f,.08f,.2f),2);
     break;}
   case ROLL:{
     V c=shoulderOf(a,p,1)+v(.02f,.078f,-.03f),dir=unit(v(-.08f,.1f,1));
     limb(c-dir*.41f,c+dir*.41f,.046f,.046f,TWILL,a.second,1);
     if(level)for(float q:{-.41f,-.2f,.2f,.41f})limb(c+dir*(q-.012f),c+dir*(q+.012f),.05f,.05f,TWILL,a.accent);
     break;}
   case SACK:{
     V c=p.chest+v(.055f,-.035f,-a.build.chest-.082f);
     ball(c,v(.105f,.13f,.092f),TWILL,dye::pack(v(.29f,.23f,.145f)));
     limb(c+v(-.02f,.1f,.02f),p.wrist[1],.034f,.016f,TWILL,dye::pack(v(.25f,.2f,.125f)),1);
     break;}
   case YOKE:{
     V c=shoulderOf(a,p,1)+Y*.063f;
     float dip=.014f*cosf(2*p.phase)*p.pace;
     V last=c-Z*.62f+Y*(dip-.035f);
     for(int j=1;j<=4;j++){
       float z=-.62f+.31f*j;
       V next=c+v(0,(dip-.035f)*z*z/.384f,z);
       rod(last,next,.011f,WORKTOP,.8f);last=next;
     }
     for(int s:{-1,1}){
       V hook=c+v(0,dip-.035f,s*.6f),pan=hook+v(sway*1.5f,-.46f,.04f*sinf(2*p.phase+s)*p.pace);
       int n=by(7,10,16);
       constexpr float shape[][2]={{-.055f,.076f},{0,.104f},{.052f,.118f},{.06f,.118f},{.05f,.104f}};
       drape(n,4,TWILL,[&](int j,float,float sn,float co){return pan+v(sn*shape[j][1],shape[j][0],co*shape[j][1]);},
             [&](int j,float){return dye::pack(v(.31f,.21f,.1f)*(j%2?.7f:1));});
       for(int k=0;k<3;k++){
         float phi=2*PI*k/3+.5f;
         rod(pan+v(.115f*sinf(phi),.055f,.115f*cosf(phi)),hook,.0032f,INK);
       }
       for(int j=0;j<by(3,5,7);j++){
         float ang=2.4f*j,r=.029f*sqrtf(float(j));
         ball(pan+v(sinf(ang)*r,.066f,cosf(ang)*r),v(.037f,.034f,.037f),PRODUCE,rnd(a.id+j*3+s)*.9f);
       }
     }
     break;}
   case HEADLOAD:{
     Skull h=skull(p);
     V c=h.at(0,.087f,-.008f)+v(sway*.3f,0,0);
     limb(c-Y*.012f,c+Y*.008f,.045f,.05f,TWILL,a.accent);
     constexpr float shape[][2]={{0,.092f},{.026f,.138f},{.064f,.152f},{.072f,.154f},{.06f,.139f}};
     drape(by(8,12,18),4,TWILL,[&](int j,float,float s,float co){return c+v(s*shape[j][1],shape[j][0],co*shape[j][1]);},
           [&](int j,float){return dye::pack(v(.33f,.215f,.1f)*(j%2?.65f:1));});
     for(int j=0;j<by(4,8,12);j++){
       float ang=2.4f*j,r=.035f*sqrtf(float(j));
       ball(c+v(sinf(ang)*r,.077f,cosf(ang)*r),v(.036f,.033f,.036f),PRODUCE,.25f+.5f*rnd(a.id+j));
     }
     break;}
   case TRUCK:{
     float roll=p.phase;
     V axle=v(0,.062f,.36f),top=v(0,.6f,.225f);
     for(int s:{-1,1}){
       rod(axle+X*(.1f*s),top+X*(.1f*s),.009f,ALLOY,.4f);
       rod(top+X*(.1f*s),v(.1f*s,.575f,.17f),.0105f,BOOT,.2f);
       V hub=axle+X*(.139f*s);
       limb(hub-X*.018f,hub+X*.018f,.062f,.062f,BOOT,.1f);
       if(level)for(int k=0;k<2;k++){
         V spoke=v(0,cosf(roll+k*PI/2),sinf(roll+k*PI/2))*.054f;
         rod(hub+X*(.02f*s)-spoke,hub+X*(.02f*s)+spoke,.006f,BRONZE);
       }
     }
     rod(axle-X*.12f,axle+X*.12f,.008f,INK);
     crate(v(0,.05f,.445f),v(.25f,.011f,.16f),ALLOY,.5f);
     V up=unit(top-axle),out=unit(cross(X,up));
     if(out.z<0)out=-out;
     V base=axle+up*.02f+out*.087f;
     float y=0;
     for(int j=0;j<4;j++){
       float tall=.105f+.055f*rnd(a.id+j*7),wide=.25f-.045f*rnd(a.id+j*11);
       parcel(base+up*(y+tall*.5f)+X*(.02f*(rnd(a.id+j)-.5f)),v(wide,tall*.97f,.15f),j);
       y+=tall;
     }
     break;}
   case TOTE:case LANTERN:{
     V grip=p.wrist[1]-Y*.043f;
     if(a.load==LANTERN){
       V lamp=grip-Y*.075f;
       rod(grip,lamp+Y*.035f,.003f,INK);
       ball(lamp,v(.034f,.044f,.034f),KNIT,dye::pack(v(.9f,.42f,.12f),dye::PAPER));
       if(level)for(int s:{-1,1})limb(lamp+Y*(s*.041f),lamp+Y*(s*.049f),.021f,.021f,INK,.2f);
       break;
     }
     V bag=grip+v(.004f,-.142f,-.02f*p.swing);
     for(int s:{-1,1})rod(grip+Y*.01f,bag+v(0,.065f,s*.044f),.0045f,BOOT);
     int rows=by(2,3,5);
     drape(by(6,9,12),rows,TWILL,[&](int j,float phi,float s,float c){
       float u=float(j)/rows,r=1-.34f*u*u+.07f*sinf(3*phi+a.key*9);
       return bag+v(s*.037f*r,mix(-.078f,.07f,u),c*.069f*r);
     },[&](int j,float){return j==rows-1?dye::shade(a.accent,.55f):a.accent;});
     if(a.key>.55f&&level)ball(bag+v(0,.083f,.015f),v(.021f,.05f,.021f),PRODUCE,.6f);
     break;}
   case STICK:{
     V grip=p.wrist[1]+v(0,-.022f,.018f);
     V foot=p.ankle[0];
     V tip=v(grip.x+.012f,fmaxf(0.f,foot.y-.049f),foot.z+.05f);
     V shaft=unit(grip-tip);
     tip.y+=.0079f*sqrtf(1-shaft.y*shaft.y);
     rod(tip,grip+Y*.012f,.0079f,WORKTOP,.9f);
     limb(grip+v(0,.015f,-.03f),grip+v(0,.015f,.027f),.0105f,.0105f,WORKTOP,.9f);
     break;}
   case UMBRELLA:umbrella(p.wrist[1]-v(0,.02f,-.02f),t);break;
   case RIDER:rider(p,t);break;
   default:break;
   }
 }
 void rider(const Pose& p,float t){
   Look kid=lookOf(CHILD,a.id*17+3);
   kid.main=dye::shade(vividDye(int(a.key*8)),.62f);kid.cover=a.key<.5f?CAP:BARE;
   V seat=p.neck+v(0,.052f,-.052f);
   float k=.64f;
   V top=seat+v(.012f*sinf(p.phase)*p.pace,.19f,.018f);
   int rows=by(2,4,6);
   drape(by(7,9,13),rows,TWILL,[&](int j,float,float s,float c){
     float u=float(j)/rows;
     constexpr float w[]={.078f,.075f,.061f,.063f,.071f,.06f,.026f};
     float r=w[int(u*6+.5f)];
     return mix(seat-Y*.02f,top,u)+v(s*r,0,c*r*.74f);
   },[&](int j,float){return j==0?dye::shade(kid.main,.45f):kid.main;});
   constexpr float shoulderDrop=.034f,sleeve=.093f;
   auto reach=[&](V from,V to,int s){
     V bend=hinge(from,to,v(s,-.7f,-.3f),sleeve,sleeve);
     limb(from,bend,.026f,.022f,TWILL,kid.main);
     limb(bend,to,.022f,.017f,TWILL,kid.main);
     ball(to,v(.014f,.016f,.014f),SKIN,kid.skin);
   };
   for(int s:{-1,1}){
     V thigh0=seat+v(s*.045f,0,.02f),knee=p.chest+v(s*.072f,.064f,a.build.chest*.76f+.034f),foot=knee+v(-s*.006f,-.118f,-.004f);
     limb(thigh0,knee,.033f,.027f,TWILL,kid.legs);
     limb(knee,foot,.026f,.021f,TWILL,kid.legs);
     ball(foot+Z*.014f,v(.02f,.018f,.034f),BOOT,.4f);
     V socket=top+v(s*.057f,-shoulderDrop,0);
     if(s<0)reach(socket,skull(p).at(-.05f,.052f,.012f),s);
     else reach(socket,socket+unit(v(.55f,.62f+.16f*sinf(1.3f*t+a.key*9),.5f))*(1.8f*sleeve),s);
   }
   Figure child(m,world(top)-Y*(.811f*height*k),height*k,0,kid,level,false);
   child.cs=cs;child.sn=sn;
   Pose q=upright(kid,0,0,t,true);
   q.neck=v(0,.811f,0);q.pitch=-.12f;q.yaw=.5f*sinf(t*.7f+a.key*9);
   child.head(q,t);
 }

 void carry(Pose& p)const{
   auto settle=[&](int s,V at,V pole){p.wrist[s>0]=at;p.pole[s>0]=pole;};
   V r=shoulderOf(a,p,1);
   switch(a.load){
   case BOX:settle(1,r+v(.085f,.165f,.06f),v(1,-.5f,.1f));break;
   case ROLL:settle(1,r+v(.028f,.055f,.15f),v(1,-1,.1f));break;
   case SACK:settle(1,r+v(-.012f,.034f,.052f),v(.7f,-1,.5f));break;
   case YOKE:settle(1,r+v(-.012f,.064f,.17f),v(1,-1,.1f));break;
   case HEADLOAD:settle(1,skull(p).at(.115f,.1f,.01f),v(1,-.2f,-.1f));break;
   case TRUCK:for(int s:{-1,1})settle(s,v(.1f*s,.587f,.165f),v(s*.6f,-.4f,-1));break;
   case STICK:settle(1,v(.135f,.445f,.13f+.03f*p.swing),v(.6f,-.3f,-1));break;
   case UMBRELLA:settle(1,p.chest+v(.062f,-.055f,.155f),v(.9f,-1,-.2f));break;
   case RIDER:for(int s:{-1,1})settle(s,p.chest+v(s*.082f,-.014f,a.build.chest*.76f+.052f),v(s*.45f,-1,-.1f));break;
   case PACK:if(a.key>.5f)for(int s:{-1,1})settle(s,p.chest+v(s*.07f,-.005f,a.build.chest*.8f+.026f),v(s,-1,-.2f));break;
   default:break;
   }
 }

 void dress(const Pose& p,float t){
   const Build& b=a.build;
   float hemMud=dye::shade(a.main,.58f);
   auto collar=[&](float seed,float width,float rise){
     constexpr float shape[][2]={{-.034f,1},{-.012f,.94f},{.012f,.82f},{.03f,.78f},{.024f,.62f}};
     drape(by(8,11,16),4,KNIT,[&](int j,float phi,float s,float c){
       float r=width*shape[j][1]*(1+(level==2?.05f*sinf(4*phi+j+a.key*9):0));
       return p.neck+v(s*r,shape[j][0]*rise-.012f*c+.004f*s,c*r*1.05f+.006f);
     },[&](int,float){return seed;},false);
   };
   auto sash=[&](float q,float seed,float wide){
     drape(by(8,12,20),1,TWILL,[&](int j,float phi,float s,float c){
       return bodyLine(p,q+j*wide,phi,s,c,.0105f);
     },[&](int,float){return seed;},false);
   };
   auto lapels=[&](float q,float phi){
     float side=fabsf(remainderf(phi,2*PI));
     if(side<.19f)return dye::shade(a.main,.42f);
     if(q<-.86f)return hemMud;
     return a.main;
   };
   switch(a.outline){
   case COAT:{
     legs(p,a.hem,a.legs);
     garment(p,{a.hem,b.hip*1.42f,b.hip*1.24f,5,.052f},TWILL,lapels);
     if(a.key<.62f)sash(.24f,dye::shade(a.main,.42f),.07f);
     collar(a.key>.35f?a.accent:a.second,.077f,a.cover==BARE?1.15f:.9f);
     for(int s:{-1,1})arm(p,s,SLIM,a.main,a.key>.7f);
     break;}
   case ROBE:{
     for(int s:{-1,1})shoe(p.ankle[s>0],p.ankle[s>0]+Y*.2f);
     garment(p,{a.hem,b.hip*1.72f,b.hip*1.62f,6,.066f},TWILL,[&](float q,float phi){
       float side=fabsf(remainderf(phi,2*PI));
       return q<-.83f?dye::shade(a.second,.5f):side<.24f&&a.key>.4f?a.second:a.main;},1,.013f);
     sash(.21f,a.accent,.13f);
     collar(a.second,.08f,.9f);
     if(level)limb(p.spine(.2f)+v(.03f,0,b.waist),p.spine(.2f)+v(.045f,-.21f,b.waist+.045f+.03f*p.swing),.014f,.02f,TWILL,a.accent,0,.5f);
     for(int s:{-1,1})arm(p,s,a.apron?SLIM:WIDE,a.main);
     break;}
   case CLOAK:{
     legs(p,a.hem,a.legs);
     float tilt=(a.key>.5f?1:-1)*.055f;
     mantle(p,a.hem,.185f+.02f*a.key,.167f,7,.08f,[&](float u,float phi){
       float side=fabsf(remainderf(phi,2*PI));
       return side<.2f&&u>.22f?dye::shade(a.main,.3f):u>.87f?dye::shade(a.accent,.7f):a.main;},0,tilt);
     collar(a.main,.083f,1);
     if(level)ball(p.neck+v(0,-.026f,.075f),v(.014f,.014f,.007f),BRONZE,.5f);
     if(a.load==STICK||a.load==UMBRELLA||a.load==LANTERN)arm(p,1,SLIM,a.second);
     break;}
   case SKIRT:{
     for(int s:{-1,1})shoe(p.ankle[s>0],p.ankle[s>0]+Y*.2f);
     float wide=b.hip*(1.62f+.42f*a.key);
     garment(p,{a.hem,wide,wide*.94f,8,.056f},TWILL,[&](float q,float){
       return q>.27f?a.main:q<-.9f?dye::shade(a.accent,.8f):q<-.52f&&a.key>.45f?dye::shade(a.second,.72f):a.second;});
     sash(.24f,a.accent,.09f);
     for(int s:{-1,1})arm(p,s,SLIM,a.main);
     if(a.key>.38f)mantle(p,p.hip.y+.085f,b.shoulder*1.2f,b.chest*1.32f,9,.035f,[&](float u,float){
       return u>.8f?dye::shade(a.accent,.6f):a.accent;});
     else collar(a.accent,.071f,.8f);
     break;}
   case WORKER:{
     float tape=dye::pack(v(.6f,.62f,.55f),dye::REFLEX),overall=a.key>.74f?dye::shade(a.accent,.4f):a.legs;
     legs(p,.4f,overall,1.08f);
     garment(p,{p.hip.y-.045f,b.hip*1.12f,b.hip*.98f,4,.02f},TWILL,[&](float q,float phi){
       float side=fabsf(remainderf(phi,PI));
       if(q>.12f&&q<.24f)return tape;
       if(q>.5f&&q<.58f)return tape;
       return q<.02f?overall:q>.24f&&side<1&&side>.72f&&level?tape:a.accent;},1,.012f);
     for(int s:{-1,1}){
       V knee=kneeOf(p,s),ankle=p.ankle[s>0];
       limb(mix(knee,ankle,.3f),mix(knee,ankle,.46f),.0425f,.041f,TWILL,tape);
       arm(p,s,SLIM,overall,true);
     }
     sash(.03f,dye::pack(v(.05f,.03f,.018f)),.07f);
     if(level)for(int s:{-1,1})crate(p.hip+v(s*(b.hip+.021f),-.012f,.02f),v(.035f,.075f,.06f),BOOT,.5f);
     collar(overall,.069f,.8f);
     break;}
   case JACKET:{
     legs(p,.4f,a.legs);
     garment(p,{a.hem,b.hip*1.19f,b.hip*1.05f,5,.03f},TWILL,[&](float q,float phi){
       float side=fabsf(remainderf(phi,2*PI));
       return side<.16f?dye::shade(a.main,.35f):q>.62f&&a.key>.5f?a.second:q<-.5f?dye::shade(a.main,.7f):a.main;},1,.014f);
     collar(a.accent,.08f,1.05f);
     for(int s:{-1,1})arm(p,s,SLIM,a.key>.5f?a.second:a.main);
     break;}
   case ELDER:{
     legs(p,a.hem,a.legs);
     float wide=b.hip*(a.woman?1.68f:1.34f);
     garment(p,{a.hem,wide,wide*.9f,6,.05f},TWILL,lapels);
     for(int s:{-1,1})arm(p,s,SLIM,a.main);
     mantle(p,p.hip.y+.045f,b.shoulder*1.26f,b.chest*1.42f,8,.042f,[&](float u,float){
       return u>.84f?dye::shade(a.second,.55f):u>.5f&&u<.62f?a.accent:a.second;});
     break;}
   case CAPE:{
     legs(p,a.hem,a.legs);
     for(int j=0;j<3;j++){
       float low=mix(a.hem,p.neck.y-.17f,j*.5f),wide=mix(.182f,b.shoulder*1.26f,j*.5f);
       mantle(p,low,wide,wide*.93f,11,.05f,[&](float u,float phi){
         return dye::shade(a.main,(u>.86f?.55f:.92f)*(.86f+.28f*rnd(U(phi*7)+j*31+a.id)));},.006f*j);
     }
     if(a.load==LANTERN||a.load==UMBRELLA||a.load==STICK)arm(p,1,SLIM,a.second);
     break;}
   case FORMAL:{
     for(int s:{-1,1})shoe(p.ankle[s>0],p.ankle[s>0]+Y*.2f);
     garment(p,{a.hem,b.hip*1.55f,b.hip*1.5f,4,.03f},TWILL,[&](float q,float phi){
       float side=fabsf(remainderf(phi,2*PI));
       return side<.33f?a.second:side<.5f?a.accent:q<-.92f?a.accent:a.main;},1,.008f);
     sash(.25f,a.accent,.06f);
     for(int s:{-1,1}){
       arm(p,s,SLIM,a.main,true);
       ball(shoulderOf(a,p,s)+v(s*.016f,.024f,0),X*.062f-Y*(s*.012f),Y*.026f,Z*.063f,TWILL,dye::shade(a.accent,.62f));
     }
     drape(by(8,12,18),2,TWILL,[&](int j,float,float s,float c){
       float r=j==0?.07f:j==1?.088f:.108f,tall=j*.045f*(.75f-.75f*c);
       return p.neck+v(s*r,-.018f+tall,c*r*.92f-.004f);
     },[&](int j,float){return j?a.accent:a.main;},false);
     break;}
   case BRUTE:{
     legs(p,.4f,a.legs,1.27f);
     garment(p,{a.hem,b.hip*1.16f,b.hip*1.1f,4,.02f},TWILL,[&](float q,float){return q<.02f?a.legs:a.main;});
     for(int s:{-1,1})arm(p,s,BARED,a.main);
     sash(.05f,dye::pack(v(.06f,.035f,.018f)),.12f);
     if(!a.apron&&level)drape(by(4,6,8),1,BOOT,[&](int j,float,float s,float c){
       V q=mix(p.chest+v(-.09f,.075f,.02f),p.hip+v(.12f,.06f,.02f),float(j));
       return q+v(s*.021f,0,(c>0?1:-1)*(b.chest*.85f+(j?b.belly*.4f:0)));
     },[&](int,float){return .35f;},false);
     break;}
   case CHILD:{
     legs(p,.35f,a.legs);
     garment(p,{a.hem,b.hip*1.42f,b.hip*1.34f,5,.045f},TWILL,[&](float q,float phi){
       float side=fabsf(remainderf(phi,2*PI));
       return side<.2f?dye::shade(a.main,.4f):q<-.75f?dye::shade(a.main,.6f):a.main;},1,.012f);
     collar(a.second,.083f,1.1f);
     for(int s:{-1,1})arm(p,s,SLIM,a.main);
     break;}
   case QUILL:quill(p,t);return;
   case SHELLBACK:shellback(p,t);return;
   default:courier(p,t);return;
   }
   if(a.apron)bib(p);
   head(p,t);
   luggage(p,t);
 }
 void bib(const Pose& p){
   const Build& b=a.build;
   float cloth=a.key<.4f?dye::pack(v(.42f,.39f,.32f)):a.key<.7f?dye::shade(a.accent,.55f):dye::pack(v(.09f,.05f,.028f));
   auto panel=[&](int i,int j){
     float u=j*.25f-1,q=i*.2f;
     float phi=mix(.95f,.62f,q)*u;
     V at=bodyLine(p,mix(-.02f,.72f,q),phi,sinf(phi),cosf(phi),.019f);
     return i?at:v(at.x*1.03f,p.hip.y-.155f,at.z+.012f);
   };
   m.seed=cloth;
   for(int i=0;i<5;i++)for(int j=0;j<8;j++)
     m.quad(world(panel(i,j)),world(panel(i,j+1)),world(panel(i+1,j+1)),world(panel(i+1,j)),TWILL);
   for(int s:{-1,1})rod(panel(5,s>0?8:0),p.neck+v(.05f*s,.004f,0),.006f,BOOT);
 }

 void quill(const Pose& p,float t){
   const Build& b=a.build;
   for(int s:{-1,1}){
     V top=p.hip+v(s*.04f,.02f,0),ankle=p.ankle[s>0],heel=ankle+v(0,.115f,-.075f);
     V knee=hinge(top,heel,v(.1f*s,0,1),.235f,.22f);
     limb(top,knee,.041f,.027f,TWILL,a.skin);
     limb(knee,heel,.027f,.019f,TWILL,a.skin);
     limb(heel,ankle,.019f,.017f,TWILL,dye::shade(a.skin,.7f));
     m.seed=.3f;
     box(ankle+v(0,-.0245f,.028f),v(.068f,.049f,.134f),BOOT);
   }
   garment(p,{a.hem,b.hip*1.5f,b.hip*1.25f,3,.05f},TWILL,[&](float q,float phi){
     float side=fabsf(remainderf(phi,PI));
     return q<0&&side>1.05f?dye::shade(a.main,.3f):q<-.85f?a.accent:q>.8f?a.accent:a.main;});
   for(int s:{-1,1}){
     arm(p,s,SLIM,a.skin);
     V low=p.spine(.42f)+v(s*b.waist,0,.01f),palm=p.spine(.36f)+v(s*.012f,.004f+.006f*sinf(t*2+s),b.waist+.07f);
     V bend=hinge(low,palm,v(s,-1,-.2f),.12f,.115f);
     limb(low,bend,.026f,.02f,TWILL,a.skin);limb(bend,palm,.02f,.015f,TWILL,a.skin);
     ball(palm,v(.015f,.013f,.017f),TWILL,a.skin);
   }
   Skull h=skull(p);
   h.c=h.c+Y*.052f+Z*.012f;
   limb(p.neck-Y*.02f,h.at(0,-.03f,-.02f),.034f,.026f,TWILL,a.skin);
   ball(h.at(0,0,.008f),h.right*.041f,h.up*.047f,h.front*.066f,TWILL,a.skin);
   ball(h.at(0,-.02f,.062f),h.right*.018f,h.up*.016f,h.front*.032f,TWILL,dye::shade(a.skin,.6f));
   for(int s:{-1,1})ball(h.at(s*.034f,.013f,.033f),v(.0105f,.0125f,.0115f),BOOT,0);
   int quills=by(7,11,15);
   for(int j=0;j<quills;j++){
     float phi=mix(-2.05f,2.05f,float(j)/(quills-1)),stir=.05f*sinf(t*1.7f+j*.5f+a.key*9);
     V dir=h.right*sinf(phi)+h.up*cosf(phi)-h.front*(.35f+stir);
     float reach=.15f+.035f*cosf(phi);
     V root0=h.at(.033f*sinf(phi),.024f*cosf(phi)+.008f,-.012f),mid=root0+unit(dir)*(reach*.6f),tip=root0+unit(dir)*reach;
     limb(root0,mid,.0105f,.0145f,TWILL,j%2?dye::shade(a.accent,.62f):dye::shade(a.skin,1.35f),0,.5f);
     limb(mid,tip,.0145f,.004f,TWILL,a.accent,0,.5f);
   }
   luggage(p,t);
 }
 void shellback(const Pose& p,float t){
   const Build& b=a.build;
   legs(p,.36f,a.skin,1.5f);
   garment(p,{a.hem,b.hip*1.12f,b.hip*1.05f,3,.03f},TWILL,[&](float q,float){return q<.1f?a.second:a.skin;},.95f);
   int plates=by(3,5,6);
   for(int j=0;j<plates;j++){
     float u=float(j)/(plates-1),roll=mix(-1.02f,1.12f,u);
     V centre=p.spine(.52f)+v(0,.205f*sinf(roll),-.035f-.128f*cosf(roll));
     V up=v(0,cosf(roll),sinf(roll)),out=v(0,sinf(roll),-cosf(roll));
     float span=.198f*(1-.42f*fabsf(u-.47f));
     int n=by(5,7,10);
     for(int i=0;i<n;i++){
       float s0=2.f*i/n-1,s1=2.f*(i+1)/n-1;
       auto edge=[&](float s,float h){
         return centre+X*(span*sinf(s*1.35f))+up*(h*.062f)+out*(.021f-.11f*s*s-(h>0?.02f:0));
       };
       m.seed=dye::shade(j%2?a.main:dye::pack(dye::colour(a.main)*1.3f),.78f+.3f*rnd(a.id+i*7+j));
       m.quad(world(edge(s1,-1)),world(edge(s0,-1)),world(edge(s0,1)),world(edge(s1,1)),TWILL);
       m.quad(world(edge(s0,-1)),world(edge(s1,-1)),world(edge(s1,-1)-out*.05f),world(edge(s0,-1)-out*.05f),TWILL);
     }
   }
   for(int s:{-1,1}){
     V shoulder=shoulderOf(a,p,s),wrist=shoulder+v(s*.05f,-.345f,.08f-.09f*s*p.swing);
     V elbow=hinge(shoulder,wrist,v(s,-.2f,-.6f),.19f,.18f);
     ball(shoulder,v(.071f,.068f,.066f),TWILL,a.skin);
     limb(shoulder,elbow,.062f,.053f,TWILL,a.skin,1);
     limb(elbow,wrist,.053f,.059f,TWILL,a.skin,1);
     limb(mix(elbow,wrist,.55f),mix(elbow,wrist,.86f),.061f,.063f,BRONZE,.4f);
     ball(wrist-Y*.03f,v(.045f,.045f,.05f),TWILL,dye::shade(a.skin,.75f));
   }
   Skull h=skull(p);
   h.c=p.chest+v(0,.076f,b.chest*.76f+.062f);
   limb(p.chest+Y*.045f,h.at(0,0,-.02f),.066f,.051f,TWILL,a.skin);
   ball(h.at(0,.004f,.004f),h.right*.056f,h.up*.045f,h.front*.066f,TWILL,a.skin);
   ball(h.at(0,-.021f,.045f),h.right*.044f,h.up*.021f,h.front*.032f,TWILL,dye::shade(a.skin,.72f));
   for(int s:{-1,1}){
     ball(h.at(s*.04f,.02f,.045f),v(.009f,.009f,.009f),BOOT,0);
     limb(h.at(s*.034f,.035f,.02f),h.at(s*.052f,.074f,-.02f),.012f,.004f,TWILL,dye::pack(v(.36f,.32f,.24f)));
   }
   V hook=p.spine(.95f)+v(-.13f,.045f,-.05f);
   rod(hook,hook+v(-.07f,.05f,0),.007f,INK);
   ball(hook+v(-.07f+.01f*p.swing,-.005f,0),v(.024f,.034f,.024f),KNIT,dye::pack(v(.25f,.75f,.8f),dye::PAPER));
 }
 void courier(const Pose& p,float t){
   float sink=.018f*p.swing*p.swing;
   V hull=v(0,.55f-sink,0);
   float dark=dye::pack(v(.05f,.055f,.06f),dye::SHELL);
   for(int s:{-1,1}){
     V top=hull+v(s*.096f,-.15f,-.012f),ankle=p.ankle[s>0],knee=hinge(top,ankle,v(.1f*s,0,-1),.205f,.215f);
     ball(top,v(.034f,.038f,.038f),TWILL,dark);
     limb(top,knee,.03f,.022f,TWILL,a.main);
     limb(knee,ankle+Y*.01f,.018f,.014f,ALLOY,.5f);
     if(level)rod(mix(top,knee,.4f)-Z*.035f,mix(knee,ankle,.4f)-Z*.018f,.008f,BRONZE);
     ball(knee,v(.027f,.027f,.027f),TWILL,dark);
     m.seed=.1f;
     box(ankle+v(0,-.0245f,.028f),v(.068f,.049f,.134f),BOOT);
   }
   crate(hull,v(.262f,.27f,.24f),TWILL,a.main);
   crate(hull-Y*.128f,v(.275f,.045f,.25f),TWILL,dark);
   crate(hull+Y*.128f,v(.275f,.024f,.25f),TWILL,dark);
   for(int s:{-1,1})crate(hull+v(s*.133f,.0f,0),v(.012f,.16f,.15f),TWILL,a.accent);
   crate(hull+v(0,.01f,-.122f),v(.19f,.17f,.01f),TWILL,dark);
   m.seed=.4f;
   box(hull+v(0,.065f,.123f),v(.2f,.055f,.012f),SMOKEGLASS);
   float gaze=.05f*sinf(t*1.1f+a.key*9);
   for(int s:{-1,1})crate(hull+v(gaze+s*.026f,.065f,.131f),v(.02f,.02f,.006f),ICE,.5f);
   crate(hull+v(0,-.045f,.123f),v(.13f,.07f,.008f),TWILL,dye::pack(rgb(.5f)));
   for(int s:{-1,1})crate(hull+v(s*.09f,-.09f,-.129f),v(.034f,.016f,.008f),RED,.5f);
   float y=.14f;
   for(int j=0;j<3;j++){
     float tall=.075f+.05f*rnd(a.id+j*3),wide=.23f-.05f*j;
     parcel(hull+v(.015f*(j-1),y+tall*.5f,.01f*j),v(wide,tall,wide*.85f),j);
     y+=tall;
   }
   for(int s:{-1,1})rod(hull+v(s*.1f,.14f,0),hull+v(0,y+.004f,0),.0045f,BOOT);
   V mast=hull+v(-.112f,.14f,-.1f);
   rod(mast,mast+Y*.33f,.004f,INK);
   crate(mast+Y*.34f,v(.018f,.026f,.018f),WARM,.5f);
   crate(mast+v(0,.29f,-.03f),v(.004f,.05f,.06f),TWILL,a.accent);
 }
};

inline void brighten(Look& a,int k){
 if(a.outline==WORKER||!a.person())return;
 a.accent=vividDye(k);
 float cloth=dye::shade(vividDye(k),k%3?.4f:.7f);
 if(a.outline==CLOAK||a.outline==ROBE||a.outline==COAT){a.main=cloth;a.second=dye::shade(cloth,.35f);}
 if(a.outline==SKIRT){a.second=cloth;a.main=dye::shade(cloth,.3f);}
}
struct Deck{
 std::array<float,OUTLINES> share{},dealt{};
 float total=0;
 int n=0;
 Dice d;
 Deck(std::initializer_list<std::pair<Outline,float>> cards,U seed):d{seed}{
   for(auto& a:cards){share[a.first]=a.second;total+=a.second;}
 }
 Outline deal(){
   ++n;
   int best=0;float most=-1e9f;
   for(int k=0;k<OUTLINES;k++){
     if(share[k]<=0)continue;
     float due=share[k]*n/total-dealt[k]+.55f*d();
     if(due>most){most=due;best=k;}
   }
   dealt[best]+=1;
   return Outline(best);
 }
};
}
