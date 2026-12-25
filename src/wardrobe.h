#pragma once
#include "mesh.h"

namespace wardrobe {
constexpr float phaseScale=7.84f;
inline float cycleAt(float phase,int s){return phase/(2*PI)+(s<0?.75f:.25f);}
inline V ankleAt(float phase,int s,float speed,bool still=false){
 float cycle=cycleAt(phase,s);
 float a=2*(cycle-floorf(cycle));
 float f=a<1?-1.f+a*(-2.f+a*(12.f-8.f*a)):3.f-2.f*a;
 float lift=a<1?sinf(PI*a)*sinf(PI*a):0;
 return v(.055f*s,.049f+.078f*lift*speed,still?s*.047f:f*(PI/(phaseScale*2))*speed);
}
struct Wardrobe {
 Mesh& m;V root;float height,cs,sn;
 V world(V a)const{
   return root+v(cs*a.x+sn*a.z,a.y,cs*a.z-sn*a.x)*height;
 }
 void box(V a,V size,U mat){m.box(world(a),size*height,mat,atan2f(sn,cs));}
 void section(V a,V b,float r,float end,U mat,float d=1.f,int n=8){
   V direction=unit(b-a),back=unit(cross(direction,X)),across=cross(back,direction);
   V aa=world(a),bb=world(b),last=across;
   for(int k=1;k<=n;k++){
     float ang=k*2*PI/n;
     V f=k==n?across:across*cosf(ang)+back*(d*sinf(ang));
     V l0=world(a+last*r),l1=world(a+f*r),u0=world(b+last*end),u1=world(b+f*end);
     m.quad(l0,l1,u1,u0,mat);
     m.tri(aa,l1,l0,mat);m.tri(bb,u0,u1,mat);
     last=f;
   }
 }
 void figure(U id,float phase,float speed,bool still,bool dealer,float t,bool rail=false){
   Dice rng{hash32(id^0x7d21032b)};
   const float skin=.024f+.962f*rng(),coat=rng(),cloth=rng(),hair=rng();
   int cut=rng.choose(6),style=rng.choose(7),carry=rng.choose(6);
   bool cloak=cut==0||cut==3,apron=dealer||cut==2;
   if(dealer||rail)carry=0;
   float build=.859f+.243f*rng(),width=.107f*build;
   float pulse=2*PI*rng(),breath=.003f*sinf(t*1.82f+pulse);
   float swing=sinf(phase)*speed,load=cosf(phase)*speed;
   float lean=.004f+.024f*rng()+.014f*speed+(dealer?.038f:0);
   if(rail)lean=.058f+.008f*sinf(t*1.7f+pulse);
   V hip=v(-.014f*load,.515f-.038f*swing*swing,0);
   V chest=hip+v(.01f*load,.211f+breath,lean);
   V neck=chest+v(.002f*load,.085f,lean*.41f);
   float look=(rng()-.5f)*.74f+.27f*sinf(.83f*t+pulse);
   if(rail)look=-.61f+.98f*ease(46.32f,47.26f,t)+.076f*sinf(t*2.7f);
   float liftHead=rail?.147f-.247f*ease(46.71f,47.45f,t):0;
   V gaze=v(sinf(look)*cosf(liftHead),sinf(liftHead),cosf(look)*cosf(liftHead));
   V jaw=neck+Y*.046f+gaze*.022f,head=jaw+Y*.071f-gaze*.005f;
   m.seed=skin;
   section(neck-Y*.035f,jaw+Y*.027f,.035f,.043f,SKIN);
   section(jaw,head,.039f,.055f,SKIN,1.14f,10);
   section(head,head+Y*.041f,.055f,.041f,SKIN,1.16f,10);
   box(head+gaze*.061f-Y*.023f,v(.014f,.021f,.02f),SKIN);
   V temple=cross(Y,gaze);
   for(int sign:{-1,1}){
     box(head+temple*(.053f*sign)-Y*.017f,v(.012f,.026f,.018f),SKIN);
     box(head+gaze*.056f+temple*(sign*.023f)-Y*.007f,v(.017f,.006f,.009f),BOOT);
   }
   m.seed=hair;
   section(head-Y*.004f,head+Y*.042f,.057f,.055f,HAIR,1.16f);
   section(head+Y*.041f,head+Y*.065f,.055f,.024f,HAIR,1.16f);
   if(style!=5)section(head-gaze*.031f-Y*.056f,head-gaze*.024f+Y*.025f,.042f,.054f,HAIR,.83f);
   if(style==1){
     section(head-gaze*.069f-Y*.024f,head-gaze*.084f+Y*.027f,.034f,.036f,HAIR);
     section(head-gaze*.084f+Y*.027f,head-gaze*.077f+Y*.043f,.036f,.013f,HAIR);
   }else if(style==4){
     section(head-gaze*.033f,neck-gaze*.051f,.064f,.079f,HAIR,.77f);
   }else if(style==2||style==6){
     m.seed=cloth;
     section(head+Y*.013f,head+Y*.029f,style==6?.103f:.071f,.073f,CLOTH,1.07f,12);
     section(head+Y*.028f,head+Y*.078f,.066f,.045f,CLOTH,1.13f,12);
     if(style==2)box(head+gaze*.069f+Y*.018f,v(.027f,.011f,.013f),BRONZE);
   }else if(style==3){
     m.seed=coat;
     section(head-gaze*.032f-Y*.12f,head-gaze*.025f+Y*.014f,.102f,.079f,CLOTH,.882f);
     section(head-gaze*.025f+Y*.014f,head+Y*.075f,.079f,.039f,CLOTH,1.15f);
   }
   V waist=hip+Y*.08f+Z*(.35f*lean);
   V hem=hip-Y*(cloak?.177f:cut==5?.077f:.024f)-Z*(.012f*speed);
   m.seed=coat;
   section(hem,waist,width*(cloak?1.32f:1.04f),width*.87f,CLOTH,cloak?.94f:.79f,10);
   section(waist,chest,width*.87f,width*1.13f,CLOTH,.759f,10);
   section(chest,neck,width*1.13f,.051f,CLOTH,.742f,10);
   if(cloak){
     for(int s:{-1,1}){
       V edge=hem+v(s*width*.59f,-.036f-.018f*s*load,-.114f+.032f*s*swing);
       V seam=waist+v(s*width*.63f,0,-.045f);
       m.quad(world(hem-Z*.12f),world(edge),world(seam),world(waist-Z*.068f),CLOTH);
     }
   }
   m.seed=cloth;
   if(apron){
     m.quad(world(chest+v(-.072f,.016f,.092f)),world(chest+v(.072f,.016f,.092f)),
            world(hem+v(.101f,-.102f,.119f)),world(hem+v(-.101f,-.102f,.119f)),CLOTH);
     box(hip+Z*.107f,v(.126f,.068f,.013f),BOOT);
   }
   if(cut!=1)section(neck-Y*.036f,neck+Y*.021f,.079f,.064f,CLOTH,1.08f);
   if(cut==5||cut==0){
     section(neck-Y*.032f,neck+Y*.024f,.093f,.081f,CLOTH,1.08f);
     box(chest+v(.034f,-.025f,.083f),v(.048f,.211f,.019f),CLOTH);
   }
   section(waist-Y*.008f,waist+Y*.013f,width*.907f,width*.916f,BOOT,.845f);
   box(waist+Z*(width*.753f),v(.036f,.024f,.014f),BRONZE);
   if(carry==1||carry==4){
     V pack=chest+v(0,-.054f,-.111f);
     section(pack-Y*.109f,pack+Y*.081f,.097f,.089f,BOOT,.582f);
     box(pack+v(0,.038f,-.052f),v(.145f,.108f,.026f),CLOTH);
     box(pack-Z*.063f,v(.026f,.029f,.015f),BRONZE);
     for(int s:{-1,1}){
       V top=chest+v(s*.069f,.057f,0);
       section(top,pack+v(.067f*s,-.022f,0),.014f,.011f,BOOT);
       section(top,waist+v(.077f*s,0,.074f),.014f,.009f,BOOT);
     }
   }else if(carry==5){
     section(chest+v(.083f,.043f,.081f),hip+v(-.113f,.021f,.105f),.014f,.013f,BOOT);
     box(hip+v(-.081f,0,.112f),v(.127f,.103f,.061f),BOOT);
     box(hip+v(-.081f,.028f,.144f),v(.132f,.052f,.015f),CLOTH);
   }
   for(int s:{-1,1}){
     V joint=hip+v(s*.049f,0,s*.014f*swing);
     V ankle=ankleAt(phase,s,speed,still);
     V axis=ankle-joint;
     float bend=sqrtf(fmaxf(.0004f,.244f*.244f-dot(axis,axis)*.25f));
     V knee=(ankle+joint)*.5f+unit(cross(X,-axis))*bend;
     m.seed=cut==1?cloth:.142f*cloth;
     section(joint+Y*.017f,knee-Y*.019f,.051f,.036f,CLOTH);
     section(knee+Y*.014f,ankle,.038f,.025f,CLOTH);
     m.seed=hair;
     section(ankle-Y*.022f,ankle+Y*(cut==4?.114f:.067f),.032f,.037f,BOOT);
     box(ankle+v(0,-.026f,.028f),v(.068f,.046f,.134f),BOOT);
     box(ankle+v(0,-.037f,.028f),v(.072f,.018f,.14f),INK);
     bool handBag=carry==3&&s<0;
     float reach=dealer?.137f:(still&&s==1?.058f:0);
     V shoulder=chest+v(s*width*.913f,.017f,-s*.032f*swing);
     V elbow=shoulder+v(s*.027f,-.145f+.47f*reach,
         -.036f-(handBag?.024f:.066f)*s*swing+.45f*reach);
     V wrist=elbow+v(-s*(.014f+.39f*reach),-.138f+.87f*reach,
         .071f-(handBag?.016f:.057f)*s*swing+.667f*reach);
     if(rail){
       elbow=v(.144f*s,.678f,.098f);
       wrist=v(.083f*s,.752f,.212f);
     }
     m.seed=coat;
     section(shoulder+Y*.021f,elbow-Y*.017f,.046f,.038f,CLOTH);
     section(elbow+Y*.014f,wrist,.037f,.026f,CLOTH);
     m.seed=cloth;
     section(mix(elbow,wrist,.779f),wrist,.031f,.029f,CLOTH);
     m.seed=skin;
     section(wrist,wrist+v(0,-.048f,.027f),.022f,.015f,SKIN,1.17f);
     if(handBag){
       V bag=wrist+v(0,-.152f,.035f+.02f*swing);
       m.seed=cloth;
       for(int j:{-1,1})section(wrist-Y*.025f,bag+v(0,.068f,j*.048f),.006f,.005f,BOOT);
       box(bag,v(.086f,.145f,.14f),CLOTH);
       box(bag+Y*.06f,v(.089f,.018f,.143f),BOOT);
     }
   }
 }
};
inline void person(Mesh& m,V p,float h,float yaw,U id,float phase,float speed,float t,bool still=false){
 float prior=m.seed;
 Wardrobe{m,p,h,cosf(yaw),sinf(yaw)}.figure(id,phase,speed,still,still&&p.y>.1f&&p.y<.34f,t);
 m.seed=prior;
}
}
