#pragma once
#include "portrait.h"

namespace departures {

constexpr float railX=44.8f,railY=1683.6f,railWidth=.09f,railDepth=.08f;
constexpr float railTop=railY+.5f*railDepth;
constexpr float railSide=railX-.5f*railWidth;
constexpr float travellerX=45.252f,travellerH=1.819f,travellerZ=-2738.81f;
constexpr U passengerId=250;

enum Cut {JACKET,OVERCOAT,PONCHO,VEST,ROBE};
enum Hat {BARE,BEANIE,FLATCAP,BRIM,HOOD};
enum Load {EMPTY,SATCHEL,RUCKSACK,PARCEL};
struct Look {
 Cut cut;Hat hat;Load load;wardrobe::Hairdo hair;
 bool woman,scarf;
 float skin,tone,coat,sleeve,trim,legs,build,age;
};
inline Look look(U id){
 using namespace wardrobe;
 switch(id){
 case passengerId:return {JACKET,BARE,EMPTY,QUIFF,false,true,.62f,.26f,.148f,.148f,.391f,.243f,1.f,.21f};
 case 311:return {OVERCOAT,BARE,SATCHEL,BOB,true,true,.71f,.66f,.714f,.714f,.167f,.061f,.93f,.12f};
 case 312:return {JACKET,BEANIE,RUCKSACK,CROP,false,false,.34f,.21f,.335f,.335f,.602f,.081f,1.05f,.3f};
 case 313:return {PONCHO,BRIM,EMPTY,PONYTAIL,true,false,.47f,.31f,.418f,.43f,.688f,.243f,1.f,.6f};
 case 237:return {VEST,FLATCAP,PARCEL,SHORN,false,false,.18f,.18f,.612f,.53f,.823f,.181f,1.16f,.72f};
 case 245:return {ROBE,BARE,EMPTY,LOOSE,true,true,.55f,.74f,.931f,.931f,.744f,.061f,.94f,.2f};
 case 243:return {OVERCOAT,HOOD,EMPTY,SHORN,false,false,.29f,.2f,.233f,.233f,.508f,.071f,1.09f,.5f};
 case 310:return {OVERCOAT,BEANIE,SATCHEL,CROP,false,true,.66f,.36f,.523f,.523f,.412f,.077f,1.04f,.4f};
 }
 Dice d{hash32(id^0x6ab8f32d)};
 bool woman=d()<.5f;
 Look a;
 a.woman=woman;
 a.cut=Cut(d.choose(4)==2?VEST:d.choose(3)?JACKET:OVERCOAT);
 a.hat=d()<.3f?Hat(1+d.choose(3)):BARE;
 a.load=EMPTY;
 constexpr Hairdo hers[]={BOB,BUN,PONYTAIL,LOOSE},his[]={CROP,SHORN,QUIFF,CROP};
 a.hair=woman?hers[d.choose(4)]:his[d.choose(4)];
 a.scarf=d()<.35f;
 a.skin=.12f+.78f*d();a.tone=.12f+.75f*d();
 a.coat=d();a.sleeve=a.cut==VEST?d():a.coat;a.trim=d();a.legs=d()<.6f?.02f+.15f*d():.21f+.07f*d();
 a.build=.93f+.2f*d();a.age=d();
 return a;
}
inline wardrobe::Features visage(const Look& a,U id){
 const float p=rnd(id+61),q=rnd(id+62),r=rnd(id+63);
 wardrobe::Features f;
 f.breadth=.94f+.08f*p;f.age=a.age;f.hair=a.hair;
 f.jaw=a.woman?.86f+.05f*q:.98f+.08f*q;
 f.chin=a.woman?.35f+.3f*r:.6f+.6f*r;
 f.nose=a.woman?.76f+.16f*r:.93f+.26f*r;
 f.lips=a.woman?1.2f+.2f*q:.82f+.2f*q;
 f.brow=a.woman?.95f:1.65f+.3f*p;
 f.lash=a.woman?1.6f:.7f;
 f.stubble=a.woman?0:id==passengerId?.62f:.2f+.7f*q;
 f.covered=a.hat==BARE?2.f:a.hat==HOOD?-1.f:.26f;
 return f;
}

struct Pose {
 bool still=false;
 float seat=0;
 V hands[2]={};
 bool holding=false;
};

struct Traveller : wardrobe::Portrait {
 Traveller(Mesh& dst,V at,float h,float yaw)
 :wardrobe::Portrait{{{dst,at,h,cosf(yaw),sinf(yaw)}}}{}

 static V turn(V q,float a){float c=cosf(a),s=sinf(a);return v(c*q.x+s*q.z,q.y,c*q.z-s*q.x);}
 V wristOnRail(int s)const{
   return v(s*(s<0?.089f:.114f),(railTop-root.y+.022f)/height,
       (root.x-railX-.086f)/height);
 }
 void nail(V tip,V along,V back){
   oval<6>(tip-along*.0042f+back*.0030f,unit(cross(along,back))*.0026f,along*.0036f,back*.0009f,SKIN,3);
 }
 void digit(const wardrobe::Course& bones,float r,float tip,V back,bool detailed){
   limb<8>(bones,detailed?13:7,back,SKIN,[&](float u,float,float,float c){
     float joint=0;
     for(int k=1;k<bones.last;k++)joint+=wardrobe::bell((u-bones.mark(k))/.055f);
     float end=ease(1.02f,.88f,u);
     return mix(r,tip,u)*(.42f+.58f*sqrtf(end))*(1+.10f*joint+.05f*sat(-c)*(1-joint));
   });
 }
 void grip(int s,float t){
   const float y=(railTop-root.y)/height,z=(root.x-railSide)/height;
   const V base=wristOnRail(s);
   const V palm=v(base.x,y+.0091f,z-.033f);
   loft<16>(9,SKIN,[&](int j,float,float a,float c){
     float u=j/9.f,wide=mix(.0135f,.0232f,ease(0,.72f,u))*(1-.12f*ease(.8f,1,u));
     float thick=mix(.0118f,.0082f,ease(.1f,.8f,u));
     V p=mix(base-Z*.004f,v(palm.x,y+.0080f,z-.020f),u);
     float knuckle=ease(.62f,.9f,u)*sat(c)*.0019f*crestAcross(a*1.9f);
     float heel=.0026f*wardrobe::bell((u-.35f)/.2f)*sat(-c);
     return p+v(a*wide,c*thick+knuckle-heel*.2f,0);
   });
   const V thumb=palm+v(-s*.0235f,-.0015f,-.004f);
   digit({{base+v(-s*.007f,-.002f,.010f),thumb,thumb+v(-s*.005f,-.0024f,.0135f),thumb+v(-s*.006f,-.0045f,.0235f)},.005f},.0082f,.0050f,Y,true);
   for(int f=0;f<4;f++){
     const float x=palm.x+s*(f-1.49f)*.0106f;
     const float curl=ease(46.765f+.038f*f,47.104f+.031f*f,t);
     const float reach=.0028f+.0022f*sinf(.72f*f)+.003f*(1-curl);
     const float tip=.021f+.007f*sinf(1.34f*f+.51f);
     const V a=v(x,y+.0084f,z-.030f),b=v(x,y+.0052f,z+reach);
     const V c=v(x,y-tip*.61f,z+reach+.0007f),d=v(x-s*.0015f,y-tip,z+.0047f);
     digit({{a,b,c,d},.0045f},.0063f,.0044f,unit(v(0,1,.7f)),true);
     m.seed+=.05f;
     nail(d,unit(d-c),Z);
     m.seed-=.05f;
   }
 }
 static float crestAcross(float x){return .5f+.5f*cosf(x*7.2f);}
 void hand(V wrist,V along,V back,float s,float curl,bool detailed){
   along=unit(along);back=unit(back-along*dot(back,along));
   const V across=cross(along,back)*s;
   loft<12>(6,SKIN,[&](int j,float,float a,float c){
     float u=j/6.f,wide=mix(.0125f,.0222f,ease(0,.75f,u)),thick=mix(.0105f,.0078f,u);
     float knuckle=ease(.7f,1,u)*sat(c)*.0018f*crestAcross(a*1.9f);
     return wrist+along*(.050f*u-.004f)+across*(a*wide)+back*(c*thick+knuckle);
   });
   constexpr float length[]={.041f,.046f,.043f,.034f};
   for(int f=0;f<4;f++){
     V p=wrist+along*(.043f-.0016f*fabsf(f-1.2f))+across*((1.5f-f)*.0109f);
     float bend=curl*(.82f+.12f*f),turned=.42f*bend;
     V dir=unit(along+across*((1.5f-f)*.045f));
     V knots[4]={p,p,p,p};
     constexpr float part[]={.50f,.29f,.21f},flex[]={1.f,1.15f,.7f};
     for(int k=0;k<3;k++){
       knots[k+1]=knots[k]+(dir*cosf(turned)-back*sinf(turned))*(length[f]*part[k]);
       turned+=bend*flex[k];
     }
     digit({{knots[0],knots[1],knots[2],knots[3]},.0036f},.0056f,.0041f,back,detailed);
   }
   V root=wrist+along*.010f+across*.0125f;
   V mid=root+unit(along*.8f+across*.72f-back*.35f)*.0235f;
   V end=mid+unit(along+across*(.25f-.5f*curl)-back*(.25f+.5f*curl))*.021f;
   digit({{root,mid,end},.007f},.0079f,.0048f,back,detailed);
 }

 struct Rig {
   V hip,chest,neck,joint[2],knee[2],ankle[2],shoulder[2],elbow[2],wrist[2];
   float twist,swing,lag,key,t;
   bool woman;float build;
 };
 struct Drape {
   const Rig& b;Cut cut;float length,flare,roomy,gape;
   float hem()const{return b.hip.y-length;}
   float height(float h)const{return b.hip.y+h*(b.neck.y-b.hip.y);}
   V spine(float y)const{
     if(y<b.hip.y)return v(b.hip.x,y,b.hip.z-b.lag*(b.hip.y-y));
     if(y<b.chest.y){float u=(y-b.hip.y)/(b.chest.y-b.hip.y);V p=mix(b.hip,b.chest,u);p.z+=.012f*sinf(PI*u);return p;}
     return mix(b.chest,b.neck,(y-b.chest.y)/(b.neck.y-b.chest.y));
   }
   void girth(float y,float& across,float& deep)const{
     constexpr float his[][3]={{.099f,.070f,0},{.095f,.066f,.2f},{.088f,.062f,.38f},{.095f,.067f,.55f},{.107f,.072f,.72f},{.105f,.064f,.85f},{.088f,.055f,.92f},{.053f,.047f,1}};
     constexpr float hers[][3]={{.099f,.072f,0},{.089f,.062f,.2f},{.073f,.054f,.38f},{.082f,.063f,.55f},{.091f,.075f,.70f},{.090f,.060f,.85f},{.077f,.051f,.92f},{.048f,.043f,1}};
     auto table=b.woman?hers:his;
     float h=(y-b.hip.y)/(b.neck.y-b.hip.y);
     if(h<=0){across=table[0][0]*b.build;deep=table[0][1]*b.build;}
     else{
       int i=1;
       while(i<7&&h>table[i][2])++i;
       float u=ease(table[i-1][2],table[i][2],h);
       across=mix(table[i-1][0],table[i][0],u)*b.build;deep=mix(table[i-1][1],table[i][1],u)*b.build;
     }
     float down=fmaxf(0,b.hip.y+.03f-y),belly=(b.build-1)*.19f*wardrobe::bell((h-.3f)/.25f);
     across+=roomy*ease(1.02f,.8f,h)+flare*down;
     deep+=roomy*ease(1.02f,.8f,h)+.92f*flare*down+fmaxf(0,belly);
   }
   V at(float y,float a,float lift=0)const{
     float across,deep,h=(y-b.hip.y)/(b.neck.y-b.hip.y);
     girth(y,across,deep);
     const float lower=ease(.12f,-.5f,h),key=b.key*37;
     float fold=.011f*(.35f+lower*(1+2.2f*flare))*lower*(.62f*wardrobe::crest(5*a+key+.9f*sinf(2*a+key))+.38f*wardrobe::crest(8*a+2*key+3*h+1.2f*b.swing));
     fold+=.0125f*wardrobe::bell((h-.24f)/.19f)*wardrobe::crest(31*h+1.9f*sinf(2*a+key)+.8f*sinf(5*a)+key)*(.55f+.45f*sinf(3*a+key));
     fold+=.0088f*wardrobe::bell((h-.66f)/.2f)*wardrobe::crest(6*fabsf(remainderf(a,2*PI))+17*h+key)*sat(.4f+fabsf(sinf(a)));
     fold+=.0050f*ease(.5f,.9f,h)*wardrobe::crest(4*a-9*h+key);
     const float turned=a+b.twist*ease(.02f,.7f,h),s=sinf(turned),c=cosf(turned);
     V p=v(s*(across+fold+lift),0,c*(deep+fold+lift));
     V centre=spine(y);
     if(h<.1f){
       float reach=hypotf(p.x,p.z);
       V dir=p/reach;
       for(int n=0;n<4;n++){
         const int k=n/2;
         const bool thigh=n%2;
         const V top=thigh?b.joint[k]:b.knee[k],low=thigh?b.knee[k]:b.ankle[k];
         const float u=(y-low.y)/(top.y-low.y),past=(sat(u)-u)*(top.y-low.y);
         const float full=(thigh?mix(.047f,.058f,sat(u)):mix(.040f,.047f,sat(u)))*b.build+.009f+lift;
         if(fabsf(past)>=full)continue;
         V tilt=top-low,leg=mix(low,top,sat(u))-centre;
         const float upright=fmaxf(.62f,tilt.y/len(tilt));
         tilt.y=leg.y=0;
         tilt=tilt/fmaxf(len(tilt),.0001f);
         auto squeeze=[&](V q){return q-tilt*(dot(q,tilt)*(1-upright));};
         const V ray=squeeze(dir),foot=squeeze(leg);
         const float along=dot(ray,foot)/dot(ray,ray);
         const float spare=(full*full-past*past-dot(foot,foot))/dot(ray,ray)+along*along;
         if(spare<=0)continue;
         const float over=along+sqrtf(spare)-reach;
         reach+=.5f*(over+sqrtf(over*over+.00006f))*ease(.1f,-.05f,h);
       }
       p=dir*reach;
     }
     return centre+p;
   }
   float parting(float y)const{
     float h=(y-b.hip.y)/(b.neck.y-b.hip.y);
     return mix(-.09f,.62f,ease(.80f,1.02f,h))+gape*ease(.16f,-.75f,h);
   }
   V panel(float y,float w,float lift=0)const{
     float a=mix(parting(y),2*PI-parting(y),w);
     return at(y,a,lift+.0042f*ease(.10f,.02f,w)+.0016f*wardrobe::bell(w/.008f)+.0016f*wardrobe::bell((1-w)/.008f));
   }
 };
 void strip(const wardrobe::Course& path,int n,V across,float width,U mat,float thick=.0016f){
   V half=across*(.5f*width);
   sheet(n,3,mat,[&](float u,float w){
     V axis=unit(path.at(fminf(1,u+.03f))-path.at(fmaxf(0,u-.03f)));
     V out=unit(cross(axis,across));
     return path.at(u)+half*(2*w-1)+out*(thick*(w>.2f&&w<.8f));
   });
 }
 template<class On>
 void ribbon(int n,float width,U mat,On on){
   auto line=[&](float edge){
     V last=on(0,edge);
     for(int i=1;i<=n;i++){V p=on(float(i)/n,edge);cord(last,p,.0013f,mat);last=p;}
   };
   sheet(n,2,mat,[&](float u,float w){return on(u,(w-.5f)*width);});
   line(-.5f*width);line(.5f*width);
 }
 void coat(const Drape& d,const Look& a,bool close){
   const float base=d.hem(),top=d.b.neck.y+.004f;
   m.seed=a.coat;
   const int rows=(close?34:20)+(d.length>.1f?8:0),columns=close?72:44;
   auto level=[&](float u){return mix(base,top,u);};
   sheet(rows,columns,TWILL,[&](float u,float w){
     if(u<.001f)return d.panel(base+.006f,w,-.0065f);
     return d.panel(level((u*rows-1)/(rows-1)),w);
   });
   m.seed=a.coat*.5f+.02f;
   auto edging=[&](float w,float from,float to,float r,U mat){
     V last=rgb(0);
     for(int i=0;i<=18;i++){V p=d.panel(level(mix(from,to,i/18.f)),w,.0012f);if(i)cord(last,p,r,mat);last=p;}
   };
   edging(.0f,.02f,.93f,.0016f,BOOT);
   if(close){
     for(float w:{.045f,.5f})edging(w,.03f,.88f,.0009f,BOOT);
     V last=rgb(0);
     for(int i=0;i<=40;i++){V p=d.panel(base+.018f,i/40.f,.0010f);if(i)cord(last,p,.0010f,BOOT);last=p;}
   }
   const int studs=d.length>.1f?5:4;
   for(int i=0;i<studs;i++){
     V p=d.panel(d.height(mix(.10f,.76f,i/(studs-1.f))),.022f,.0030f);
     bead<8>(p,v(.0046f,.0046f,.0024f),a.cut==OVERCOAT?BOOT:BRONZE);
   }
   for(int s:{-1,1}){
     const float side=s*.92f,low=d.height(a.cut==OVERCOAT?-.10f:.05f),tall=.045f;
     m.seed=a.coat+(a.coat<.9f?.006f:-.006f);
     sheet(5,6,TWILL,[&](float u,float w){
       float inset=u>.9f?.0004f:.0062f*sinf(PI*fminf(1,.25f+u));
       return d.at(low+tall*(1-u),side+(w-.5f)*.62f,inset*(w<.05f||w>.95f?.25f:1));
     });
     V last=rgb(0);
     for(int i=0;i<=6;i++){V p=d.at(low+tall*.02f,side+(i/6.f-.5f)*.62f,.0030f);if(i)cord(last,p,.0012f,BOOT);last=p;}
   }
   m.seed=a.coat;
   const bool raised=a.cut==OVERCOAT;
   sheet(7,30,TWILL,[&](float u,float w){
     float y=d.b.neck.y-.010f,open=mix(.34f,.55f,u);
     float angle=mix(open,2*PI-open,w)+d.b.twist,back=.5f-.5f*cosf(angle);
     float stand=(raised?.040f:.030f)*(.62f+.38f*back),fall=(raised?.052f:.040f)*(1+.35f*(1-back));
     float r=.047f*(d.b.woman?.94f:1.03f)+.004f*u;
     float high=u<.45f?stand*u/.45f:stand-fall*(u-.45f)/.55f;
     float out=u<.45f?.0035f*u:.004f+.021f*powf((u-.45f)/.55f,.75f);
     out+=.0022f*wardrobe::crest(5*angle+d.b.key*20)*u;
     return d.b.neck+v(sinf(angle)*(r+out),high-.010f+y-d.b.neck.y+.008f*back,cosf(angle)*(r*.96f+out)+.003f);
   });
   if(a.cut==OVERCOAT){
     m.seed=.24f;
     const float y=d.height(.36f);
     sheet(40,2,BOOT,[&](float u,float w){return d.at(y+(w-.5f)*.021f+.0018f*sinf(7*u*PI),-.35f+2*PI*u,.0062f);});
     V buckle=d.at(y,.03f,.0100f);
     for(int k:{-1,1}){
       cord(buckle+v(k*.0125f,-.0125f,0),buckle+v(k*.0125f,.0125f,0),.0017f,BRONZE);
       cord(buckle+v(-.0125f,k*.0125f,0),buckle+v(.0125f,k*.0125f,0),.0017f,BRONZE);
     }
     sheet(7,2,BOOT,[&](float u,float w){
       return d.at(y-.006f-.088f*u,-.16f-.05f*u+(w-.5f)*.20f,.0085f+.004f*sinf(5*u+d.b.t*3)+.006f*u);
     });
     m.seed=a.coat;
     for(int s:{-1,1}){
       V p=d.b.neck+turn(v(s*.055f,-.013f,.004f),d.b.twist),q=mix(p,d.b.shoulder[(s+1)/2]+Y*.034f,.82f);
       strip({{p,q},.01f},3,turn(Z,d.b.twist),.019f,TWILL);
       bead<8>(mix(p,q,.2f)+Y*.003f,v(.0036f,.0022f,.0036f),BOOT);
     }
   }
 }
 void hoodDown(const Drape& d,const Look& a){
   auto bag=[&](float u,float w,float lift){
     float g=(w-.5f)*4.1f,angle=PI+g+d.b.twist,back=cosf(g*.72f);
     float turn=mix(-.9f,2.5f,u),plump=(.0135f+.0165f*sat(back))*(1+.12f*wardrobe::crest(4*g+3*u+d.b.key*9));
     float r=.058f+.012f*sat(back)+plump*sinf(turn)+lift,y=.012f-.020f*sat(back)+1.35f*plump*cosf(turn);
     return d.b.neck+v(sinf(angle)*r,y-.012f*(1-sat(back)),cosf(angle)*r);
   };
   m.seed=a.coat;
   sheet(10,26,TWILL,[&](float u,float w){return bag(u,w,0);});
   m.seed=.602f;
   sheet(3,26,KNIT,[&](float u,float w){return bag(-.10f+.30f*u,w,.0016f);});
 }
 void yoke(const Drape& d){
   m.seed=.074f;
   sheet(8,60,TWILL,[&](float u,float w){return d.panel(d.height(mix(.70f+.05f*sinf(2*PI*w)*sinf(2*PI*w),.99f,u)),w,.0022f);});
   V last=rgb(0);
   for(int i=0;i<=44;i++){float w=i/44.f;V p=d.panel(d.height(.70f+.05f*sinf(2*PI*w)*sinf(2*PI*w)),w,.0018f);if(i)cord(last,p,.0012f,TWILL);last=p;}
   for(int s:{-1,1}){
     m.seed=.154f;
     sheet(4,5,TWILL,[&](float u,float w){return d.at(d.height(.70f-.10f*u),s*.62f+(w-.5f)*.42f,.0050f*(w<.05f||w>.95f||u<.05f?.3f:1));});
     bead<8>(d.at(d.height(.615f),s*.62f,.0062f),v(.0034f,.0034f,.0022f),BRONZE);
   }
 }
 void poncho(const Rig& b,const Look& a){
   m.seed=a.coat;
   auto hang=[&](float u,float phi){
     float turned=phi+b.twist*(1-.5f*u),s=sinf(turned),c=cosf(turned);
     float fall=.335f+.035f*c+.02f*fabsf(s),r=.050f+.150f*powf(u,.62f)*(1-.28f*u);
     float fold=ease(.15f,1,u)*(.020f*wardrobe::crest(5*phi+b.key*9+.6f*sinf(3*phi)+.7f*b.swing)+.009f*wardrobe::crest(11*phi+4*u+b.key*31));
     float y=b.neck.y+.004f-fall*u*(.42f+.58f*u)-.012f*u;
     V p=v(b.neck.x+s*(r*1.13f+fold),y,b.neck.z+c*(r*.86f+fold)+.010f);
     p.x+=.006f*u*u*sinf(b.t*2.3f+phi);
     p.z+=-.035f*u*u*b.swing*s-.03f*u*b.lag;
     return p;
   };
   sheet(20,60,KNIT,[&](float u,float w){return hang(u,2*PI*w);});
   for(float u:{.55f,.72f,.93f}){
     m.seed=u<.7f?a.trim:u<.9f?.12f:a.trim;
     sheet(2,60,KNIT,[&](float k,float w){V p=hang(u+.045f*k,2*PI*w);V out=p-b.neck;out.y=0;return p+unit(out)*.0022f;});
   }
   m.seed=a.trim;
   for(int i=0;i<44;i++){
     V p=hang(1,2*PI*i/44.f);
     cord(p+Y*.003f,p-Y*(.020f+.004f*rnd(i+91))+X*(.004f*sinf(3*b.t+i)),.0019f,KNIT);
   }
   m.seed=a.trim;
   cowl(b.neck,b.key,.84f,1,b.t);
 }
 void cowl(V neck,float key,float size,int turns,float t){
   for(int k=0;k<turns;k++){
     sheet(48,14,KNIT,[&](float u,float w){
       float a=2*PI*u-PI,b=2*PI*w,s=sinf(a),c=cosf(a);
       float wrap=a*(k?1.f:-1.f)+key*9;
       float ply=wardrobe::crest(3*b+1.7f*wrap+.7f*sinf(3*a+key*5));
       float thick=(.0205f+.0042f*sinf(2*a+key*11+k)+.0034f*wardrobe::crest(5*a+key*3+2*b))*size;
       float r=(.0500f+.0085f*k)*size+.006f;
       float droop=-.013f*c-.015f*k*(.6f+.4f*c)+.0052f*sinf(2*a+key*13+2*k);
       float out=r+(thick+.0040f*ply)*cosf(b);
       return neck+v(s*out,.013f+droop+(1.22f*thick+.0030f*ply)*sinf(b),c*(out*1.02f)+.008f);
     });
   }
 }
 void tail(const Drape& d,float a,float length,float seed,float t){
   m.seed=seed;
   const float key=d.b.key*23;
   auto cloth=[&](float u,float w){
     float y=d.b.neck.y-.004f-length*u;
     float wide=mix(.030f,.056f,ease(0,.4f,u)),x=(w-.5f)*wide/.075f;
     float ripple=.0042f*wardrobe::crest(9*w+3*u+key)*(1-.3f*u)+.0025f*sinf(9*u+key);
     float loose=u*u*(.010f+.010f*sinf(2.9f*t+3*u+key));
     return d.at(y,a+x+.10f*sinf(2.3f*u+key)+.12f*u*u*sinf(2.1f*t+key),.0095f+.008f*ease(.35f,0,u)+ripple+loose);
   };
   sheet(16,8,KNIT,cloth);
   for(int i=0;i<9;i++){
     V p=cloth(1,(i+.5f)/9);
     cord(p+Y*.002f,p-Y*(.019f+.005f*rnd(i+317))+X*(.003f*sinf(4*t+i))+Z*.002f,.0021f,KNIT);
   }
 }
 void arm(const Rig& b,const Look& a,int s,bool close,float cuff){
   const int k=(s+1)/2;
   const V top=b.shoulder[k],elbow=b.elbow[k],wrist=b.wrist[k];
   const V inward=turn(v(-s*.046f,.012f,-.001f),b.twist);
   const wardrobe::Course path({top+inward,top+turn(v(-s*.002f,-.002f,0),b.twist),elbow,mix(elbow,wrist,cuff)},.040f);
   V pole=elbow-mix(top,wrist,.5f);
   const float r=(b.woman?.036f:.0425f)*b.build,slack=close?1.f:.8f;
   m.seed=a.sleeve;
   auto width=[&](float u,float phi,float,float c){
     float body=mix(r*.98f,r*.74f,ease(.12f,1.f,u));
     float hemmed=u>.985f?.90f:1;
     return body*hemmed*(1+wardrobe::creases(u,phi,c,path.mark(2),slack,b.key*19+s));
   };
   if(close)limb<22>(path,44,pole,TWILL,width);
   else limb<14>(path,24,pole,TWILL,width);
   const float seam=path.mark(1);
   V axis=unit(path.at(seam+.06f)-path.at(seam-.02f)),across=unit(cross(axis,pole)),out=cross(across,axis),last=rgb(0);
   m.seed=.05f;
   if(close)for(int i=0;i<=16;i++){
     float phi=2*PI*i/16;
     V p=path.at(seam+.03f)+(across*sinf(phi)+out*cosf(phi))*(width(seam+.03f,phi,sinf(phi),cosf(phi))+.0004f);
     if(i)cord(last,p,.0011f,BOOT);
     last=p;
   }
   m.seed=a.cut==VEST?a.sleeve:a.trim;
   V fore=unit(wrist-elbow);
   limb<14>({{mix(elbow,wrist,cuff)-fore*.012f,wrist+fore*.004f},.004f},6,pole,KNIT,[&](float u,float phi,float,float){
     return (b.woman?.0185f:.0212f)*(1+.10f*sinf(PI*u)-.06f*u)*(1+.035f*cosf(9*phi));
   });
 }
 void leg(const Rig& b,const Look& a,int s,bool close,bool tucked){
   const int k=(s+1)/2;
   V shin=unit(b.knee[k]-b.ankle[k]);
   V end=b.ankle[k]+shin*(tucked?.120f:.020f);
   const wardrobe::Course path({b.joint[k]+Y*.012f,b.knee[k],end},.030f);
   V pole=b.knee[k]-mix(b.joint[k],b.ankle[k],.5f)+Z*.004f;
   m.seed=a.legs;
   auto width=[&](float u,float phi,float s0,float c){
     float body=mix(.0585f,.0425f,ease(.05f,path.mark(1),u))*mix(.72f,1.f,ease(0,.13f,u));
     float calf=mix(.0425f,tucked?.034f:.0405f,ease(path.mark(1),1,u))+.0035f*sat(-c)*wardrobe::bell((u-path.mark(1)-.17f)/.12f);
     float r=(u<path.mark(1)?body:calf)*(b.woman?.94f:1.f)*b.build;
     float pleat=tucked?0:.0022f*wardrobe::bell(s0/.22f)*ease(.1f,.3f,u);
     return r*(1+(tucked?.4f:1.05f)*wardrobe::creases(u,phi,c,path.mark(1),1,b.key*29+2*s))+pleat;
   };
   if(close)limb<22>(path,46,pole,TWILL,width);
   else limb<14>(path,24,pole,TWILL,width);
   boot(b.ankle[k],b.knee[k],.43f*a.legs+.05f,b.key*7+s);
   if(tucked){
     m.seed=.31f;
     limb<16>({{b.ankle[k]+shin*.03f,b.ankle[k]+shin*.152f},.01f},12,pole,BOOT,[&](float u,float phi,float,float c){
       return mix(.0315f,.0400f,ease(.1f,.9f,u))*(1+.05f*sat(-c)*wardrobe::bell((u-.7f)/.2f)+.055f*wardrobe::crest(17*u+1.5f*sinf(phi)+b.key*9)*ease(.7f,.1f,u));
     });
     V high=b.ankle[k]+shin*.146f;
     limb<16>({{high,high+shin*.010f},.003f},3,pole,BOOT,[&](float,float,float,float){return .0425f;});
     bead<8>(high-shin*.008f+unit(pole)*.012f+X*(s*.038f),v(.003f,.006f,.005f),BRONZE);
   }
 }
 void satchel(const Drape& d,const Look& a,int s,float bounce){
   const float side=s*1.62f,h=-.06f;
   m.seed=.27f;
   auto strap=[&](float from,float to,float dir){
     ribbon(22,.017f,BOOT,[&](float u,float w){
       float high=mix(.965f,h+.12f,u),angle=mix(from,to,u),sag=.004f*sinf(PI*u);
       return d.at(d.height(high)+w*.9f,angle+dir*w*8.f,.0068f+sag);
     });
   };
   strap(-s*.80f,s*1.42f,.35f*s);
   strap(-s*2.05f,s*1.95f,-.35f*s);
   V out=turn(v(float(s),0,.06f),0),along=turn(Z,0);
   V bag=d.at(d.height(h),side,.030f)+v(0,-.052f+.004f*bounce,.010f*bounce);
   auto body=[&](float y,float phi,float grow){
     float c=cosf(phi),q=sinf(phi);
     float x=copysignf(powf(fabsf(c),.62f),c)*(.0265f+.006f*sinf(PI*y))+grow*c,z=copysignf(powf(fabsf(q),.55f),q)*(.072f+.004f*(1-y))+grow*q;
     return bag+out*(x+.003f*wardrobe::crest(3*phi+7*y))+along*z+Y*((y-.5f)*.102f);
   };
   loft<26>(9,BOOT,[&](int j,float phi,float,float){float y=j/9.f;return body(y,phi,-.010f*wardrobe::bell(y/.1f)-.010f*wardrobe::bell((1-y)/.1f));});
   m.seed=.34f;
   sheet(8,8,BOOT,[&](float u,float w){
     float drop=ease(.18f,1,u),z=(w-.5f)*.148f;
     float x=u<.18f?mix(-.018f,.030f,u/.18f):.034f+.004f*sinf(PI*drop);
     return bag+out*x+along*z+Y*(.053f+.004f*sinf(PI*w)-(.066f+.012f*sinf(PI*w))*drop);
   });
   for(int k:{-1,1}){
     V p=bag+out*.040f+along*(k*.036f)-Y*.012f;
     strip({{p+Y*.030f,p-Y*.026f},.005f},3,along,.011f,BOOT);
     box(p-Y*.010f,v(.005f,.013f,.017f),BRONZE);
   }
   for(int k:{-1,1})cord(bag+along*(k*.071f)+Y*.030f,bag+along*(k*.071f)+Y*.058f,.0045f,BRONZE);
 }
 void rucksack(const Rig& b,const Drape& d,const Look& a){
   V back=turn(-Z,b.twist),side=turn(X,b.twist);
   V o=b.chest+back*.128f-Y*.030f;
   auto lump=[&](V c,float w,float h,float depth,U mat,int rows){
     loft<28>(rows,mat,[&](int j,float phi,float s,float q){
       float u=float(j)/rows,round=powf(fmaxf(.02f,1-powf(fabsf(2*u-1),3.2f)),.4f);
       float x=copysignf(powf(fabsf(s),.6f),s)*w*round,z=copysignf(powf(fabsf(q),.6f),q)*depth*round;
       float puff=1+.05f*wardrobe::crest(4*phi+9*u+b.key*12);
       return c+side*(x*puff)+back*(z*puff)+Y*((u-.5f)*h);
     });
   };
   m.seed=.31f;lump(o,.092f,.250f,.056f,TWILL,14);
   m.seed=.62f;lump(o+Y*.128f+back*.004f,.090f,.056f,.062f,TWILL,8);
   m.seed=.31f;lump(o+back*.052f-Y*.040f,.066f,.112f,.026f,TWILL,8);
   for(int s:{-1,1}){m.seed=.29f;lump(o+side*(s*.098f)-Y*.052f,.022f,.105f,.034f,TWILL,8);}
   m.seed=.42f;
   V roll=o-Y*.152f+back*.012f;
   loft<18>(12,KNIT,[&](int j,float phi,float s,float c){
     float u=j/6.f-1,r=.037f*(1-.10f*wardrobe::bell((fabsf(u)-.55f)/.08f))*(fabsf(u)>.96f?.72f:1);
     return roll+side*(u*.122f)+back*(c*r)+Y*(s*r);
   });
   m.seed=.12f;
   for(int s:{-1,1}){
     strip({{roll+side*(s*.067f)+back*.040f-Y*.012f,o+side*(s*.067f)+back*.064f-Y*.095f,o+side*(s*.055f)+back*.072f+Y*.108f,o+side*(s*.055f)+Y*.160f},.02f},12,side,.012f,BOOT);
     box(o+side*(s*.055f)+back*.071f+Y*.070f,v(.017f,.013f,.006f),BRONZE);
     ribbon(16,.020f,BOOT,[&](float u,float w){return d.at(d.height(mix(1.0f,.28f,u)),s*mix(.55f,1.25f,u*u)+w*9,.0075f);});
   }
   m.seed=.55f;
   V flask=o+side*.121f+Y*.018f;
   m.tube(world(flask),world(flask+Y*.052f),.017f*height,.017f*height,ALLOY,14);
   m.tube(world(flask+Y*.052f),world(flask+Y*.064f),.012f*height,.011f*height,INK,12);
 }
 void headgear(V eye,float yaw,float pitch,const Look& a,const Rig& b){
   if(a.hat==BARE)return;
   V side=v(cosf(yaw),0,-sinf(yaw)),front=v(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)),up=cross(front,side);
   auto at=[&](float x,float y,float z){return eye+side*x+up*y+front*z;};
   m.seed=a.hat==BRIM?.26f:a.trim;
   if(a.hat==BEANIE){
     loft<30>(12,KNIT,[&](int j,float phi,float s,float c){
       float u=j/12.f,e=mix(.28f,1.5f,ease(.2f,1.f,u)),roll=j<3?.0058f:0;
       float rib=.0011f*cosf(15*phi)*(1-u),slouch=.010f*u*u;
       float r=cosf(j<3?.28f:e)*(1+.05f*wardrobe::crest(3*phi+7*u))+0.f;
       float y=j<3?.022f+.009f*j:.042f+.040f*sinf((e-.28f)*1.285f);
       return at(s*(.0500f*r+roll+rib),y-.010f*(1-c)*.5f,c*(.0640f*r+roll+rib)-.006f-slouch);
     });
   }else if(a.hat==FLATCAP){
     m.seed=a.trim;
     loft<30>(8,TWILL,[&](int j,float phi,float s,float c){
       float u=j/8.f,r=mix(1.02f,.10f,powf(u,2.1f))*(1+.14f*sinf(PI*fminf(1,u*1.6f)));
       return at(s*(.0505f*r+.004f*u),.026f+.040f*sinf(1.45f*u)-.008f*u*c+.0012f*wardrobe::crest(8*phi),c*(.064f*r)+.002f+.007f*u*(1-u));
     });
     sheet(5,14,TWILL,[&](float u,float w){
       float g=(w-.5f)*2.1f,out=.058f+.028f*u*sqrtf(fmaxf(.02f,cosf(g*.95f)));
       return at(sinf(g)*(.048f+.012f*u),.026f-.011f*u-.004f*g*g*u,cosf(g*.8f)*out);
     });
   }else if(a.hat==BRIM){
     sheet(9,44,BOOT,[&](float u,float w){
       float g=2*PI*w,r=mix(.052f,.106f,u);
       float dip=-.013f*u*u*(cosf(g)>0?1.25f:.8f)+.012f*u*u*fabsf(sinf(g))+.002f*sinf(3*g+1)*u;
       return at(sinf(g)*r,.030f+dip,cosf(g)*(r+.011f)-.005f);
     });
     loft<30>(9,BOOT,[&](int j,float,float s,float c){
       float u=j/9.f,r=mix(.0525f,.036f,u*u)*(j==9?.6f:1),crease=.012f*u*wardrobe::bell(s/.4f);
       return at(s*r*(1-.12f*u*sat(c)),.028f+.058f*u-crease,c*(r+.011f)-.005f);
     });
     m.seed=a.trim;
     sheet(2,36,KNIT,[&](float u,float w){float g=2*PI*w;return at(sinf(g)*.0538f,.031f+.014f*u,cosf(g)*.0652f-.005f);});
   }else{
     m.seed=a.coat;
     sheet(12,26,TWILL,[&](float u,float w){
       float g=mix(-2.15f,2.15f,w),deep=mix(.040f,-.082f,u),r=mix(.062f,.050f,u*u)+.0035f*sinf(PI*u);
       float y=.006f+cosf(g)*(r+.012f)*(1-.55f*u*u*sat(cosf(g))),x=sinf(g)*r;
       y=mix(y,-.075f,ease(1.55f,2.15f,fabsf(g))*.6f);
       return at(x+.002f*wardrobe::crest(9*g+8*u),y+.002f*wardrobe::crest(7*u+3*g),deep-.018f*sinf(PI*u)*sat(cosf(g))-.012f*(1-cosf(g)));
     });
   }
 }

 struct Motion {float yaw,pitch,glance,elevation,blink,smile,twist,sway;};
 Motion bearing(U id,float t,float key,float pulse)const{
   Motion a{};
   auto turning=[&](float now){return id==237?-.10f+.62f*ease(46.56f,47.38f,now)
     :id==311?.10f+.34f*ease(45.55f,46.10f,now)-.62f*ease(46.75f,47.35f,now)
     :id==312?-.30f*ease(46.2f,46.8f,now)+.42f*ease(47.2f,47.9f,now)
     :id==313?.22f*ease(45.9f,46.5f,now)-.30f*ease(46.9f,47.6f,now)
     :.40f*(key-.5f)+.17f*sinf(.83f*now+pulse);};
   a.yaw=turning(t);
   a.twist=.34f*turning(t-.24f);
   a.pitch=.035f*sinf(1.81f*t+pulse)-.045f;
   a.glance=.7f*sat(1.5f*(turning(t+.16f)-turning(t-.02f)))-.7f*sat(1.5f*(turning(t-.02f)-turning(t+.16f)))+.12f*sinf(3.21f*t+pulse);
   a.blink=ease(.091f,.016f,fabsf(3.61f*remainderf(t/3.61f+key,1.f)));
   a.smile=.25f+.2f*key;
   a.sway=.012f*sinf(.9f*t+pulse);
   if(id==311)a.blink=ease(.09f,.014f,fminf(fabsf(t-45.72f),fabsf(t-46.98f)));
   if(id!=passengerId)return a;
   auto toward=[](float now){return -.261f-.736f*ease(46.09f,46.94f,now)+.941f*ease(47.06f,47.97f,now);};
   const float meet=ease(46.502f,46.841f,t)*ease(47.489f,47.147f,t);
   a.yaw=toward(t)+.016f*sinf(3*t)-.059f*meet;
   a.pitch=.036f+.148f*ease(46.09f,46.94f,t)-.489f*ease(46.906f,47.71f,t);
   a.glance=-.697f+.48f*ease(46.655f,46.986f,t)+.73f*ease(47.208f,47.412f,t);
   a.elevation=-.149f*meet*ease(47.184f,47.01f,t);
   a.blink=fmaxf(ease(.094f,.013f,fabsf(t-46.386f)),ease(.085f,.013f,fabsf(t-47.510f)));
   a.smile=ease(46.662f,47.13f,t)*ease(47.78f,47.26f,t);
   a.twist=.27f*(toward(t-.27f)+.12f);
   a.sway=-.011f+.026f*ease(45.72f,46.5f,t)-.030f*ease(47.16f,48.1f,t);
   return a;
 }

 void person(U id,float phase,float speed,float t,const Pose& pose={}){
   const float old=m.seed;
   const bool rail=id==passengerId,close=rail||id==311,seated=pose.seat>0;
   const Look a=look(id);
   const float key=rnd(id+97),pulse=2*PI*key;
   const Motion motion=bearing(id,t,key,pulse);
   const bool tucked=id==311||a.cut==ROBE||(a.woman&&key>.4f);
   Rig b;
   b.key=key;b.t=t;b.woman=a.woman;b.build=a.build;
   b.swing=sinf(phase)*speed;b.lag=.05f*speed;
   const float load=cosf(phase)*speed,breath=.0032f*sinf(t*1.82f+pulse);
   const float sway=speed>0||seated?0:motion.sway;
   b.hip=v(sway-.013f*load,seated?pose.seat:(speed>0?.508f:.523f)-.031f*b.swing*b.swing-6*sway*sway,seated?0:-.004f*speed);
   const float lean=rail?.056f+.009f*ease(46.43f,47.38f,t):seated?.030f+.02f*key:.010f+.010f*key+.021f*speed+(a.age>.5f?.022f:0);
   b.chest=b.hip+v(-.62f*sway+.009f*load,(speed>0||seated?.213f:.198f)+breath,lean);
   b.neck=b.chest+v(-.12f*sway+.003f*load,.090f,.30f*lean+(a.age>.5f?.010f:0));
   b.twist=motion.twist-.15f*b.swing;
   const float width=(a.woman?.082f:.0955f)*(.5f+.5f*a.build);
   for(int s:{-1,1}){
     const int k=(s+1)/2;
     b.ankle[k]=seated?v(.050f*s,.049f,.185f+.03f*s*(key-.5f)):wardrobe::ankleAt(phase,s,speed,pose.still);
     b.joint[k]=b.hip+turn(v(s*.047f,seated?.004f:-.55f*s*sway,seated?.01f:0),.10f*b.swing);
     b.knee[k]=hinge(b.joint[k],b.ankle[k],seated?v(.05f*s,1,1):v(.085f*s,0,1),.247f,.238f);
     const float drop=rail?.0f:-.004f;
     b.shoulder[k]=b.chest+turn(v(s*width,.050f+drop+.35f*s*sway+.5f*breath,rail?.010f:.002f),b.twist);
     const float ahead=-s*b.swing;
     V wrist=b.shoulder[k]+v(s*.030f,-.300f+.050f*sat(ahead),.045f+.150f*ahead);
     if(pose.still&&!seated)wrist=b.shoulder[k]+v(s*(.022f+.010f*key),-.303f,.040f+.012f*sinf(.8f*t+s+pulse));
     if(rail)wrist=wristOnRail(s);
     else if(dot(pose.hands[k],pose.hands[k])>0)wrist=pose.hands[k];
     else if(id==311&&s<0)wrist=b.chest+v(-.054f,-.035f+.004f*b.swing,.118f);
     else if(a.load==PARCEL&&s<0)wrist=b.hip+v(-.098f,.108f,.098f);
     else if(id==312)wrist=mix(wrist,b.chest+v(s*.072f,-.015f,.098f),s>0?1.f:0.f);
     b.wrist[k]=wrist;
     b.elbow[k]=hinge(b.shoulder[k],wrist,rail?v(.52f*s,-1,.1f):v(.42f*s,-.25f,-1),.172f,.150f);
   }
   const bool layered=a.cut!=PONCHO;
   Drape under{b,JACKET,.045f,.0f,-.003f,0};
   m.seed=a.trim*.6f+.3f;
   loft<24>(12,TWILL,[&](int j,float phi,float,float){return under.at(mix(b.hip.y+.01f,b.neck.y+.006f,j/12.f),phi,-.014f);});
   m.seed=a.legs;
   loft<20>(4,TWILL,[&](int j,float phi,float,float){return under.at(mix(b.hip.y-.045f,b.hip.y+.03f,j/4.f),phi,-.017f-(j?0:.02f));});
   const float length=a.cut==OVERCOAT?.215f:a.cut==ROBE?.40f:a.cut==VEST?.028f:rail?.092f:.062f;
   Drape shell{b,a.cut,seated?fminf(length,.02f):length,a.cut==ROBE?.17f:a.cut==OVERCOAT?.29f:.07f,a.cut==JACKET?.0095f:.0085f,
               a.cut==OVERCOAT?.30f+.12f*fabsf(b.swing):a.cut==ROBE?.05f:.04f};
   if(layered)coat(shell,a,close);
   else poncho(b,a);
   if(rail){yoke(shell);hoodDown(shell,a);}
   if(a.cut==ROBE){
     m.seed=a.trim;
     sheet(10,44,KNIT,[&](float u,float w){
       float g=2*PI*w,fold=.006f*wardrobe::crest(6*g+9*u+key*7);
       V p=shell.at(mix(b.neck.y+.006f,b.chest.y-.075f,u),g,.014f+.018f*u+fold);
       p.x+=.020f*sinf(g)*ease(0,.5f,u);
       return p-Y*(.018f*cosf(2*g)*u);
     });
   }
   for(int s:{-1,1}){
     const int k=(s+1)/2;
     leg(b,a,s,close,tucked);
     arm(b,a,s,close,.90f);
     m.seed=a.skin;
     V fore=unit(b.wrist[k]-b.elbow[k]);
     if(rail)grip(s,t);
     else{
       V back=unit(v(s*1.f,.1f,.35f));
       float curl=.34f+.10f*key-.10f*s*b.swing;
       if(dot(pose.hands[k],pose.hands[k])>0){back=v(s*.35f,1,0);curl=pose.holding&&s>0?.95f:.28f;}
       if((id==311&&s<0)||(id==312&&s>0)){back=v(0,.25f,1);curl=1.05f;fore=unit(v(-s*.75f,.55f,.1f));}
       if(a.load==PARCEL&&s<0){back=v(-1,-.3f,.4f);curl=.55f;fore=unit(v(.2f,-.25f,1));}
       hand(b.wrist[k],fore,back,float(s),curl,close);
     }
   }
   if(a.scarf&&a.cut!=PONCHO){
     m.seed=a.trim;
     cowl(b.neck,key,a.woman?.90f:.98f,rail?2:1,t);
     tail(shell,rail?.33f:-.36f,rail?.085f:.205f,a.trim,t);
   }
   if(a.load==SATCHEL)satchel(shell,a,-1,sinf(2*phase-.6f)*speed);
   if(a.load==RUCKSACK)rucksack(b,shell,a);
   if(a.load==PARCEL){
     V p=b.hip+v(-.142f,.118f,.045f);
     m.seed=.60f;box(p,v(.082f,.172f,.235f),CLOTH);
     m.seed=.2f;
     for(float z:{-.055f,.055f})box(p+Z*z,v(.085f,.175f,.006f),BOOT);
     box(p,v(.085f,.006f,.238f),BOOT);
     box(p+v(-.0425f,.03f,.02f),v(.002f,.045f,.06f),CERAMIC);
   }
   m.seed=a.skin;
   const V skull=b.neck+Y*(rail?.062f:.061f)+Z*(rail?.024f:.018f);
   loft<20>(8,SKIN,[&](int j,float phi,float s,float c){
     float u=j/8.f,r=mix(.0355f,.0315f,ease(0,.6f,u))*(a.woman?.86f:1.f)+.010f*sat(1-3*u);
     float cords=.0016f*wardrobe::bell((fabsf(remainderf(phi,2*PI))-.45f-.25f*u)/.12f)+(a.woman?0:.0026f*wardrobe::bell(phi>PI?(phi-2*PI)/.3f:phi/.3f)*wardrobe::bell((u-.45f)/.14f));
     return mix(b.neck-Y*.030f,skull+Y*.026f,u)+v(s*(r+cords),0,(r+cords)*(c-.12f));
   });
   const V eye=skull+Y*.048f+v(sinf(motion.yaw)*.014f,0,.012f*cosf(motion.yaw));
   const V drift=v(.05f*sinf(2.2f*t+pulse)-.10f*b.swing,.02f*sinf(2*phase)*speed,-.10f-.22f*speed);
   bust(eye,{motion.yaw,motion.pitch,motion.blink,motion.glance,motion.elevation,motion.smile},visage(a,id),a.skin,a.tone,id,close,drift);
   headgear(eye,motion.yaw,motion.pitch,a,b);
   m.seed=old;
 }
};
inline void traveller(Mesh& m,V p,float h,float yaw,U id,float phase,float speed,float t,bool still=false){
 Pose pose;
 pose.still=still;
 Traveller{m,p,h,yaw}.person(id,phase,speed,t,pose);
}
}
