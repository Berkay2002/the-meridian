#pragma once
#include "mesh.h"
#include "depths_cloth.h"

namespace depths {
struct Pose{
 V pelvis=v(0,.5f,0),chest=v(0,.711f,.02f),neck=v(0,.797f,.03f);
 V hand[2]={v(-.15f,.44f,.05f),v(.15f,.44f,.05f)},foot[2]={v(-.055f,.049f,0),v(.055f,.049f,0)};
 V palm[2]={v(1,-.35f,-.15f),v(-1,-.35f,-.15f)};
 V elbow[2]={v(-.5f,-.45f,-1),v(.5f,-.45f,-1)},knee[2]={v(-.18f,0,1),v(.18f,0,1)};
 float turn=0,nod=0,grip=1.05f;
};
inline V between(V a,V b,float u){return mix(a,b,u);}
inline Pose blend(Pose a,const Pose& b,float u){
 a.pelvis=between(a.pelvis,b.pelvis,u);a.chest=between(a.chest,b.chest,u);a.neck=between(a.neck,b.neck,u);
 for(int s:{0,1}){a.hand[s]=between(a.hand[s],b.hand[s],u);a.foot[s]=between(a.foot[s],b.foot[s],u);}
 a.turn=mix(a.turn,b.turn,u);a.nod=mix(a.nod,b.nod,u);a.grip=mix(a.grip,b.grip,u);
 return a;
}
namespace folk {
constexpr U hearth=7,threshold=19,child=23,runner=31,mother=41,sibling=42,wanderer=53,officer=61,stranger=71;
constexpr int strangers=7;
struct Post{float x,z,above,tall;};
constexpr float perch=3,planking=.06f;
constexpr Post posts[strangers]={{-3.55f,16.7f,1.36f,1.7f},{-2.75f,16.85f,.55f,1.12f},{3.3f,20.5f,.07f,1.58f},{2.1f,27.f,perch,1.92f},{6.6f,24.f,.11f,1.75f},{7.4f,24.8f,.1f,1.66f},{-.1f,27.1f,perch+planking,1.8f}};
}
struct Gaze{
 V o,right,up,front;
 V at(float x,float y,float z)const{return o+right*x+up*y+front*z;}
};
inline Gaze gazing(V neck,float turn,float nod,float tilt=0,float size=1){
 V front=v(sinf(turn)*cosf(nod),sinf(nod),cosf(turn)*cosf(nod));
 V side=unit(cross(Y,front)),top=cross(front,side);
 V right=side*cosf(tilt)+top*sinf(tilt),up=top*cosf(tilt)-side*sinf(tilt);
 return {neck+(up*.079f+front*.012f)*size,right*size,up*size,front*size};
}
inline Pose standing(U id,float t){
 Pose a;
 float breath=.0035f*sinf(1.7f*t+id);
 a.chest.y+=breath;a.neck.y+=breath;a.pelvis.x=.008f*sinf(.41f*t+id);
 a.foot[1].z=.045f;
 return a;
}
inline Pose hunched(float t){
 Pose a=standing(3,t);
 float busy=1-ease(figureTurns-.03f,figureTurns+.07f,t),breath=.0028f*sinf(1.7f*t),lean=.006f*sinf(.7f*t);
 a.pelvis=v(lean,.494f,-.04f);
 a.chest=v(1.3f*lean,.655f+breath,.052f);
 a.neck=v(1.6f*lean,.712f+1.4f*breath,.122f);
 a.nod=-.36f+.03f*sinf(.9f*t);
 a.foot[0].z=.062f;a.foot[1].z=-.012f;a.foot[0].x=-.062f;a.foot[1].x=.064f;
 for(int k:{0,1}){
   float rub=busy*sinf(4.6f*t+k*PI);
   a.hand[k]=v((k?1:-1)*(.057f-.008f*busy),.545f+(k?.016f:-.004f)+.003f*sinf(1.3f*t+k)+.004f*rub,.268f+.017f*rub);
 }
 return a;
}
inline Pose crouched(U id,float t){
 Pose a;
 float shiver=.0015f*sinf(31*t+id)*(.6f+.4f*sinf(2.1f*t+id));
 a.pelvis=v(shiver,.125f,-.1f);
 a.chest=v(shiver,.295f+.004f*sinf(2.9f*t+id),.018f);
 a.neck=v(shiver,.347f,.088f);
 a.nod=-.1f;a.grip=1.25f;
 for(int k:{0,1}){a.foot[k]=v((k?1:-1)*.062f,.049f,.115f+.018f*k);a.hand[k]=v((k?1:-1)*.03f+shiver,.185f+.018f*k,.185f);}
 return a;
}
struct Gait{float pace,tall,duty,lift,lands;};
constexpr Gait flight{2.05f,1.42f,1.6f,.15f,1.093f},trudge{4.4f,1.84f,3.45f,.05f,0};
inline float fled(float t){float dt=t-flees;return fminf(5.1f*fmaxf(0,dt)*ease(-.2f,.5f,dt),8.8f);}
inline float stepPhase(const Gait& g,float span,int k){return g.pace*(span-g.lands)+(k?PI:0);}
inline V tread(const Gait& g,float span,int k){
 float q=stepPhase(g,span,k),reach=.5f*g.duty/(g.pace*g.tall),wide=k?.047f:-.047f;
 q-=2*PI*floorf(q/(2*PI));
 if(q<g.duty)return v(wide,.049f,reach*(1-2*q/g.duty));
 float u=(q-g.duty)/(2*PI-g.duty);
 return v(wide,.049f+g.lift*sinf(PI*u),reach*(2*ease(0,1,u)-1));
}
inline Pose running(float span){
 Pose a;
 float phase=stepPhase(flight,span,0),s=sinf(phase),bob=.018f*cosf(2*phase-flight.duty-PI);
 a.pelvis=v(0,.47f+bob,0);
 a.chest=v(.012f*s,.66f+bob,.088f);
 a.neck=v(.009f*s,.73f+bob,.142f);
 a.nod=-.12f;a.grip=1.5f;
 for(int k:{0,1}){
   float ahead=cosf(stepPhase(flight,span,k));
   a.foot[k]=tread(flight,span,k);
   a.hand[k]=v((k?1:-1)*(.135f+.035f*ahead),.575f-.075f*ahead,.13f-.175f*ahead);
 }
 return a;
}

inline void stoop(Pose& a,float load){
 float carried=(a.foot[0].y-a.foot[1].y)/trudge.lift,drop=.014f*(1-fabsf(carried));
 for(V* p:{&a.pelvis,&a.chest,&a.neck,&a.hand[0],&a.hand[1]})*p=*p+v(.016f*carried,-drop,0);
 a.chest=a.chest+v(-.004f*carried,-.02f,.05f)*load;
 a.neck=a.neck+v(-.006f*carried,-.042f,.105f)*load;
 a.nod=-.34f*load;
}
inline Pose posted(int who,float t){
 Pose a=standing(folk::stranger+who,t);
 const float slow=sinf(.37f*t+1.9f*who);
 a.turn=.35f*slow;
 auto bow=[&](float down){
   a.pelvis=a.pelvis+v(0,-.03f*down,-.05f*down);a.chest=a.chest+v(0,-.075f*down,.075f*down);a.neck=a.neck+v(0,-.12f*down,.15f*down);a.nod=-.3f*down;
 };
 switch(who){
 case 0:a.hand[1]=v(.2f,.43f+.004f*slow,.03f);a.hand[0]=v(-.05f,.62f,.13f);bow(.25f);break;
 case 1:a.hand[0]=v(-.17f,.78f,.02f);a.hand[1]=v(.03f,.55f,.15f);a.chest.x=.02f*slow;break;
 case 2:bow(1.1f);a.hand[1]=v(.2f,.63f+.03f*sinf(.6f*t),.33f);a.hand[0]=v(-.16f,.5f,.24f);break;
 case 3:a.neck=a.neck+v(.012f*slow,-.012f,.025f);a.nod=-.16f;a.turn=.12f*slow;a.hand[0]=v(-.15f,.37f,.03f);a.hand[1]=v(.215f,.64f,.09f);break;
 case 4:
   a.pelvis=v(0,.27f,-.12f);a.chest=v(.01f*slow,.455f,-.005f);a.neck=v(.014f*slow,.525f,.055f);a.nod=-.42f+.16f*slow;
   for(int k:{0,1}){float s=k?1.f:-1.f;a.foot[k]=v(s*.075f,.049f,.13f+.03f*k);a.hand[k]=v(s*.05f,.29f,.17f);a.elbow[k]=v(s,-.2f,0);}
   break;
 case 5:bow(.75f);a.hand[0]=v(-.075f,.66f,.03f);a.hand[1]=v(.09f,.67f,.02f);a.foot[0].z=-.05f;a.foot[1].z=.08f;break;
 default:for(int k:{0,1})a.hand[k]=v((k?1:-1)*.23f,.8f,.05f);a.nod=-.1f;break;
 }
 return a;
}
}
