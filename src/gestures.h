#pragma once
#include "townsfolk.h"

namespace townsfolk {
enum Act{WALK,TRADE,INDICATE,PAY,PICK,LEAN,WAIT,CHAT,EAT,SLATE,GAZE,PEER,SIT};
struct Cue{
 Act act;float beat,period;V aim;
 float ledge,reach;
};
inline bool freeHands(Act a){return a==WAIT||a==GAZE||a==CHAT||a==TRADE||a==INDICATE||a==WALK;}
inline float swell(float t,float beat,float period,float hold){
 float now=remainderf(t-beat,period);
 return ease(-hold-.55f,-hold,now)*ease(hold+.6f,hold,now);
}
struct Performer : Figure {
 Cue cue;
 Performer(Mesh& dst,V at,float tall,float yaw,const Look& look,int detail,bool portrait,Cue c)
  :Figure(dst,at,tall,yaw,look,detail,portrait),cue(c){}
 V inward(V p)const{return v(cs*p.x-sn*p.z,p.y,cs*p.z+sn*p.x);}
 void regard(Pose& p,float weight,float limit=1.15f)const{
   if(dot(cue.aim,cue.aim)<.0001f)return;
   V local=inward(cue.aim);
   float turn=fminf(limit,fmaxf(-limit,atan2f(local.x,local.z)));
   p.yaw=mix(p.yaw,turn,weight);
   p.pitch=mix(p.pitch,atan2f(local.y,hypotf(local.x,local.z)),weight);
 }
 void pose(Pose& p,float t)const{
   float k=a.key,pulse=2*PI*k,girthZ=a.build.chest*.8f+a.build.belly;
   float beat=swell(t,cue.beat,cue.period,.32f);
   auto put=[&](int s,V at,V pole,float weight=1){
     p.wrist[s>0]=mix(p.wrist[s>0],at,weight);p.pole[s>0]=mix(p.pole[s>0],pole,weight);
   };
   V right=shoulderOf(a,p,1),left=shoulderOf(a,p,-1);
   auto lean=[&](float z){p.chest.z+=z;p.neck.z+=1.3f*z;p.chest.y-=.8f*z*z;p.neck.y-=1.2f*z*z;};
   switch(cue.act){
   case TRADE:
     lean(.02f*beat);
     regard(p,.55f+.4f*beat);
     put(1,right+v(-.058f,-.009f,.238f),v(.51f,-1,-.28f),beat);
     break;
   case INDICATE:{
     regard(p,.75f);
     V d=unit(inward(cue.aim)+v(0,.02f,0));
     d=unit(v(d.x,fmaxf(d.y,(cue.ledge>0?.0f:-1.f)),d.z));
     V tip=right+d*.316f;
     if(cue.ledge>0)tip.y=fmaxf(tip.y,cue.ledge+.05f);
     put(1,tip,v(.9f,-.8f,-.6f),.22f+.78f*swell(t,cue.beat,cue.period,.75f));
     break;}
   case PAY:
     regard(p,.4f+.4f*beat);
     put(-1,p.chest+v(-.035f,-.075f,girthZ+.052f),v(-.7f,-1,-.2f));
     put(1,mix(p.chest+v(.02f,-.06f,girthZ+.07f),v(.03f,fmaxf(right.y+.012f,cue.ledge+.05f),right.z+.262f),beat),v(.6f,-1,-.2f));
     break;
   case PICK:{
     lean(.03f);
     p.pitch=-.42f+.12f*beat;p.yaw=.35f*sinf(t*.7f+pulse);
     float hover=sinf(t*1.9f+pulse),y=fmaxf(cue.ledge+.055f,right.y-.02f);
     put(1,v(.045f+.05f*sinf(t*.83f+pulse),y+.022f*hover*hover,fminf(right.z+.29f,cue.reach+.09f)),v(.7f,-1,-.1f));
     if(k>.6f)put(-1,p.chest+v(-.02f,-.09f,girthZ+.05f),v(-.7f,-1,-.2f));
     break;}
   case LEAN:{
     lean(.052f);
     for(int s:{-1,1})put(s,v(s*(.05f+.02f*k),cue.ledge+.034f,cue.reach+.06f),v(s,-.12f,-.1f));
     regard(p,.6f);
     break;}
   case WAIT:
     regard(p,.35f+.3f*sinf(t*.41f+pulse),.9f);
     if(k<.36f)for(int s:{-1,1})put(s,p.chest+v(-s*.052f,-.052f-.012f*s,girthZ+.046f),v(s,-.7f,.15f));
     else if(k<.6f)for(int s:{-1,1})put(s,p.hip+v(s*.026f,.035f,-a.build.hip-.046f),v(s,-.2f,-.6f));
     else if(k<.78f)for(int s:{-1,1})put(s,p.hip+v(s*(a.build.waist+.05f),.058f,.03f),v(s,.1f,-.35f));
     break;
   case CHAT:{
     regard(p,.86f+.1f*sinf(t*1.1f+pulse));
     p.pitch+=.05f*sinf(t*3.1f+pulse);
     float speak=.5f+.5f*sinf(t*1.27f+pulse);
     put(1,right+v(.012f+.02f*sinf(t*3.3f+pulse),-.175f+.115f*speak,.165f+.045f*speak),v(.6f,-1,-.3f),.35f+.65f*speak);
     if(k>.45f)put(-1,left+v(-.01f,-.19f+.09f*(1-speak),.15f),v(-.6f,-1,-.3f),.8f);
     break;}
   case EAT:{
     float lift=ease(.25f,.86f,.5f+.5f*sinf(t*2.4f+pulse));
     p.yaw*=.3f;p.pitch=-.3f+.19f*lift;
     V bowl=dish(p);
     put(-1,bowl+v(-.02f,-.024f,-.018f),v(-.7f,-1,-.1f));
     put(1,mix(bowl+v(.045f,.036f,.0f),skull(p).at(.027f,-.047f,.098f),lift),v(.9f,-.8f,-.1f));
     break;}
   case SLATE:
     p.yaw=.06f*sinf(t*.9f+pulse);p.pitch=-.4f;
     for(int s:{-1,1})put(s,tablet(p)+v(s*.05f,-.012f,-.012f),v(s*.7f,-1,-.1f));
     break;
   case GAZE:
     p.pitch=.4f+.06f*sinf(t*.6f+pulse);p.yaw=.4f*sinf(t*.37f+pulse);
     p.neck.z-=.012f;
     if(k>.5f)put(1,skull(p).at(.05f,.033f,.073f),v(1,-.6f,.2f));
     break;
   case PEER:
     lean(k<.6f?.118f:.045f);
     p.pitch=-.62f+.08f*sinf(t*.5f+pulse);p.yaw=.5f*sinf(t*.43f+pulse);
     if(k<.6f)for(int s:{-1,1})put(s,v(s*(.012f+.05f*k),cue.ledge+.034f-.012f*s,cue.reach+.105f),v(.3f*s,-1,.1f));
     else put(-1,v(-.13f,cue.ledge+.022f,cue.reach+.004f),v(-.25f,-.5f,-1));
     if(k>.8f){
       V dip=unit(v(.1f,-.35f,1));
       put(1,right+dip*.31f,v(.7f,-1,-.1f),.25f+.75f*swell(t,cue.beat,cue.period,.7f));
     }
     break;
   case SIT:{
     float drop=p.hip.y-bench();
     for(V* q:{&p.hip,&p.chest,&p.neck})q->y-=drop;
     p.hip.z-=.05f;p.chest.z+=.01f;p.neck.z+=.03f;
     for(int s:{-1,1}){
       p.ankle[s>0]=v(s*.075f,.049f,.13f+.05f*rnd(a.id+s));
       put(s,v(s*.07f,p.hip.y+.07f,.13f),v(s,-.4f,-.5f));
     }
     regard(p,.7f);
     break;}
   default:break;
   }
 }
 float bench()const{return .43f/height+.045f;}
 V dish(const Pose& p)const{return p.chest+v(-.028f,-.012f,a.build.chest*.8f+a.build.belly+.082f);}
 V tablet(const Pose& p)const{return p.chest+v(0,-.052f,a.build.chest*.8f+a.build.belly+.105f);}
 void props(const Pose& p,float t){
   if(cue.act==EAT){
     V bowl=dish(p);
     constexpr float shape[][2]={{-.018f,.015f},{-.004f,.032f},{.014f,.042f},{.011f,.036f}};
     drape(by(6,9,14),3,POTTERY,[&](int j,float,float s,float c){return bowl+v(s*shape[j][1],shape[j][0],c*shape[j][1]);},
           [&](int,float){return .1f+.85f*a.key;});
     V tip=p.wrist[1]+unit(bowl-p.wrist[1])*.05f;
     for(int s:{-1,1})rod(p.wrist[1]+X*(s*.004f),tip+X*(s*.006f),.0021f,WORKTOP);
   }else if(cue.act==SLATE){
     V c=tablet(p),up=unit(v(0,.62f,.5f)),out=cross(X,up);
     V x=X*.042f,y=up*.029f;
     m.seed=dye::pack(a.key>.5f?v(.16f,.62f,.75f):v(.75f,.5f,.2f),dye::PAPER);
     auto at=[&](float u,float w,float d){return world(c+x*u+y*w+out*d);};
     m.quad(at(-1,-1,-.003f),at(1,-1,-.003f),at(1,1,-.003f),at(-1,1,-.003f),KNIT);
     m.seed=.1f;
     m.quad(at(-1.1f,-1.1f,.003f),at(1.1f,-1.1f,.003f),at(1.1f,1.1f,.003f),at(-1.1f,1.1f,.003f),BOOT);
   }else if(cue.act==PAY){
     V c=p.wrist[1]+v(0,.004f,.045f);
     crate(c,v(.022f,.005f,.032f),KNIT,dye::pack(v(.12f,.7f,.62f),dye::PAPER));
     crate(p.wrist[0]+v(.012f,-.008f,.03f),v(.045f,.034f,.022f),BOOT,.7f);
   }else if(cue.act==SIT){
     float tall=.43f/height;
     V c=v(p.hip.x*.2f,tall*.5f,p.hip.z-.02f);
     crate(c,v(.27f,tall,.25f),TWILL,dye::pack(v(.2f,.125f,.065f)*(.6f+.7f*a.key)));
     if(level)for(float y:{.2f,.8f})crate(v(c.x,tall*y,c.z),v(.276f,.028f,.256f),BOOT,.8f);
   }
 }
 void play(Pose p,float t){
   float prior=m.seed;
   pose(p,t);
   carry(p);
   dress(p,t);
   props(p,t);
   m.seed=prior;
 }
};
}
