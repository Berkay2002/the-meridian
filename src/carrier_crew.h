#pragma once
#include "carrier_keel.h"

namespace foundry {
struct Hand:Kit {
 V root,right,front;
 float height;

 V at(V p)const{return root+(right*p.x+Y*p.y+front*p.z)*height;}
 void limb(V a,V b,float r,float end,float dye){
   m.seed=dye;
   pipe(at(a),at(b),r*height,end*height,CARRIER_SUIT,8);
   m.globe(at(b),end*height,CARRIER_SUIT,4);
 }
 void body(V lean){
   constexpr float trousers=.14f,jacket=.34f,tape=.63f,helmet=.86f,skin=1.06f;
   V hip=v(0,.53f,0),chest=v(0,.79f,0)+lean,neck=v(0,.86f,.005f)+lean*1.18f,head=neck+v(0,.07f,.012f);
   limb(hip-Y*.03f,hip+Y*.05f,.077f,.083f,trousers);
   limb(hip+Y*.03f,chest,.086f,.107f,jacket);
   for(float k:{.32f,.74f}){
     V c=mix(hip,chest,k);
     m.seed=tape;
     m.tube(at(c-Y*.011f),at(c+Y*.011f),(.092f+.018f*k)*height,(.092f+.018f*k)*height,CARRIER_SUIT,10);
   }
   m.seed=.09f;
   V pack=mix(hip,chest,.68f)-Z*.12f;
   m.beam(at(pack-Y*.11f),at(pack+Y*.09f),.15f*height,CARRIER_SUIT);
   limb(neck-Y*.02f,neck+Y*.02f,.035f,.033f,skin);
   m.seed=skin;m.globe(at(head),.058f*height,CARRIER_SUIT,6);
   m.seed=helmet;m.globe(at(head+v(0,.021f,-.004f)),.071f*height,CARRIER_SUIT,6);
   m.tube(at(head+Y*.012f),at(head+Y*.022f),.088f*height,.08f*height,CARRIER_SUIT,12);
   m.tube(at(head+v(0,.034f,.062f)),at(head+v(0,.034f,.081f)),.018f*height,.018f*height,CARRIER_BULB,8);
 }
 void leg(int s,V foot,float knee){
   V hip=v(.052f*s,.51f,0),mid=mix(hip,foot,.5f)+v(.008f*s,.01f,knee);
   limb(hip,mid,.058f,.046f,.14f);
   limb(mid,foot+Y*.03f,.045f,.033f,.14f);
   m.seed=.03f;
   m.beam(at(foot+v(0,.02f,-.035f)),at(foot+v(0,.014f,.09f)),.05f*height,CARRIER_SUIT);
 }
 void arm(int s,V lean,V hand,float drop){
   V shoulder=v(.121f*s,.79f,0)+lean,elbow=mix(shoulder,hand,.5f)+v(.03f*s,-drop,-.03f);
   limb(shoulder,elbow,.041f,.034f,.34f);
   limb(elbow,hand,.034f,.026f,.34f);
   m.seed=.05f;m.globe(at(hand),.031f*height,CARRIER_SUIT,4);
 }
};
inline void walker(Mesh& m,float t){
 constexpr float speed=1.07f,stride=1.42f;
 float x=-1.2f+speed*(t-65),cycle=2*PI*speed*(t-65)/stride;
 Hand crew{{m,{71}},v(x,gantryFloor,gantryZ-.31f),-Z,X,1.83f};
 V lean=v(0,0,.021f);
 crew.body(lean);
 for(int s:{-1,1}){
   float swing=sinf(cycle+(s>0?PI:0)),lift=fmaxf(0,cosf(cycle+(s>0?PI:0)));
   crew.leg(s,v(.05f*s,.008f+.052f*lift,.19f*swing),.03f+.07f*lift);
   crew.arm(s,lean,s>0?v(.17f,.61f,.09f):v(-.15f,.49f,-.15f*swing),.015f);
 }
}
inline void fitter(Mesh& m,V stand,float t){
 Hand crew{{m,{83}},stand,X,-Z,1.77f};
 float haul=sinf(2.3f*(t-65));
 V lean=v(.02f*haul,-.01f,.062f);
 crew.body(lean);
 crew.leg(-1,v(-.09f,0,-.07f),.045f);
 crew.leg(1,v(.08f,0,.08f),.06f);
 crew.arm(-1,lean,v(-.11f+.05f*haul,.72f+.03f*haul,.24f),.06f);
 crew.arm(1,lean,v(.1f+.05f*haul,.81f-.03f*haul,.22f),.05f);
}
}
