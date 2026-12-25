#pragma once
#include "platform_motion.h"

namespace departures {
inline void gate(Mesh& m,float time){
 for(int s:{-1,1}){
   V a=doorLeaf(s,time);
   auto part=[&](float x,float y,float z,float w,float h,float l,U mat){
     m.box(a+v(x,y,z*s),v(w,h,l),mat);
   };
   m.seed=.316f;
   part(0,0,0,.147f,3.051f,1.39f,WEATHERED);
   part(-.077f,.234f,0,.042f,1.873f,1.002f,SMOKEGLASS);
   part(-.082f,.251f,-.591f,.057f,2.44f,.083f,BRONZE);
   part(-.086f,-1.23f,0,.037f,.416f,1.309f,BASALT);
   part(-.09f,-.815f,0,.071f,.082f,1.216f,BRONZE);
   for(int k=-1;k<=1;k++)part(-.106f,1.359f,.331f*k,.068f,.048f,.264f,STRIPLIGHT);
   for(int k=-4;k<=4;k++)part(-.116f,-1.243f,.13f*k,.023f,.29f,.057f,LOUVRE);
 }
}
inline void suitcase(Mesh& m,V p,float h,float lean,U colour){
 V u=v(cosf(lean),0,-sinf(lean)),f=cross(u,Y);
 auto part=[&](float x,float y,float z,float w,float r,float l,U mat){
   m.box(p+(u*x+Y*y+f*z)*h,v(w,r,l)*h,mat,lean);
 };
 part(0,.387f,0,.409f,.628f,.558f,colour);
 part(0,.714f,0,.382f,.057f,.541f,INK);
 for(int s:{-1,1}){
   part(0,.388f,s*.17f,.428f,.671f,.061f,BRONZE);
   part(.133f,.897f,.115f*s,.021f,.396f,.023f,WEATHERED);
   part(-.213f,.314f,s*.197f,.03f,.083f,.076f,INK);
   for(int k:{-1,1}){
     V a=p+(u*(.128f*k)+Y*.063f+f*(.213f*s))*h;
     m.tube(a-f*(.036f*h),a+f*(.036f*h),.063f*h,.063f*h,INK,10);
   }
 }
 part(.133f,1.11f,0,.047f,.052f,.271f,INK);
 part(-.212f,.54f,.012f,.026f,.087f,.144f,NUMBER);
}
inline void railing(Mesh& m,float z){
 float prior=m.seed;
 auto edge=[&](float a,float b,float s){
   return v(railX+a*railWidth,railY+b*railDepth,z+s);
 };
 constexpr float roll=.108f;
 constexpr float qa=.5f-roll;
 constexpr float profile[][2]={{-.5f,-qa},{-qa,-.5f},{qa,-.5f},{.5f,-qa},
    {.5f,qa},{.473f,.469f},{qa,.5f},{-qa,.5f},{-.473f,.469f},{-.5f,qa}};
 constexpr int count=int(sizeof(profile)/sizeof(profile[0]));
 for(int j=-11;j<=11;j++){
   m.seed=rnd(j+687);
   float centre=2.f*j;
   for(int k=0;k<count;k++){
      auto& a=profile[k];
      auto& b=profile[(k+1)%count];
      auto p=[&](const float* knot,float end){
        return edge(knot[0],knot[1],centre+end);
      };
      m.quad(p(a,-1),p(b,-1),p(b,1),p(a,1),HANDRAIL);
      if(j==11)m.tri(p(a,1),p(b,1),edge(0,0,centre+1),HANDRAIL);
      if(j==-11)m.tri(p(b,-1),p(a,-1),edge(0,0,centre-1),HANDRAIL);
   }
   V anchor=edge(0,0,centre);
   m.box(anchor-Y*.061f,v(.073f,.054f,.163f),INK);
   for(int side:{-1,1}){
     float s=side;
     m.box(anchor+X*(.0453f*s)-Y*.017f,v(.0016f,.013f,1.998f),INK);
     m.box(anchor+X*(.0461f*s)-Y*.018f,v(.0011f,.004f,1.778f),BRONZE);
     m.box(anchor+X*(.049f*s)-Y*.035f,v(.012f,.056f,.112f),BRONZE);
     for(float u:{-.033f,.033f}){
       V bolt=anchor+X*(s*.054f)-Y*.021f+Z*u;
       m.tube(bolt,bolt+X*(s*.0062f),.0091f,.0072f,INK,8);
       m.tube(bolt+X*(s*.006f),bolt+X*(s*.0072f),.0041f,.0037f,ALLOY,6);
     }
   }
   for(int i=0;i<4;i++){
     V band=anchor-Y*(1.05f-.256f*i);
     m.box(band,v(.074f,.041f,.077f),LOUVRE);
     m.box(band-X*.032f,v(.025f,.033f,.047f),BRONZE);
     m.tube(band-X*.043f,band-X*.048f,.0095f,.0071f,ALLOY,8);
   }
 }
 m.seed=prior;
}

inline void passengers(Mesh& m,float t){
 float prior=m.seed;
 gate(m,t);
 for(int i=0;i<PlatformWalk::count;i++)PlatformWalk{i}.draw(m,t);
 V a=v(travellerX,deck,travellerZ);
 traveller(m,a,travellerH,-PI*.5f,passengerId,0,0,t,true);
 float step=ease(47.018f,47.77f,t)*(1-ease(49.3f,50.28f,t));
 float travel=.886f*step;
 V rider=v(50.98f-travel,deck,threshold+.14f);
 traveller(m,rider,1.73f,-PI*.5f,237,travel*wardrobe::phaseScale/1.73f,
                  ease(.01f,.26f,step*(1-step)),t);
 for(int i:{0,1,3}){
   float z=-2757+9*i;
   traveller(m,v(45.492f,deck,z),1.71f+.133f*rnd(i+44),-1.13f+.35f*rnd(i+81),
                    U(242+i),0,0,t,true);
 }
 m.seed=prior;
}
inline void waiting(Mesh& m){
 m.seed=.674f;
 suitcase(m,v(45.35f,deck,-2738.062f),1.056f,.22f,ENAMEL);
 suitcase(m,v(45.56f,deck,-2748.65f),.81f,-.43f,BASALT);
 suitcase(m,v(45.68f,deck,-2729.27f),1.13f,.61f,ENAMEL);
}
inline void entrance(Mesh& m,float z,bool working){
 m.seed=working?1.1f:.04f;
 auto part=[&](float x,float y,float dz,float w,float h,float l,U mat){
   m.box(v(x,1682+y,z+dz),v(w,h,l),mat);
 };
 if(working){
   part(51.774f,2.036f,0,.24f,3.59f,3.58f,BRONZE);
   part(51.62f,2.19f,0,.19f,2.006f,3.29f,LOUVRE);
   part(51.49f,2.726f,0,.17f,.427f,2.97f,STRIPLIGHT);
   for(int i=-3;i<=3;i++)
     part(51.372f,2.72f,.41f*i,.119f,.471f,.084f,INK);
   part(51.4f,.781f,0,.61f,.161f,2.49f,BASALT);
   part(51.53f,.515f,0,.284f,.54f,2.12f,WEATHERED);
   part(50.711f,3.348f,0,2.24f,.105f,3.11f,LOUVRE);
   part(50.71f,3.277f,0,.84f,.061f,2.43f,STRIPLIGHT);
   for(float x:{49.23f,49.39f,49.55f,49.69f,49.83f})part(x,.297f,0,.069f,.023f,3.27f,BRONZE);
   for(int k:{-1,1})part(50.71f,1.82f,k*1.498f,1.72f,3.14f,.181f,CERAMIC);
 }else{
   part(50.11f,2.01f,0,1.16f,3.47f,3.54f,INK);
   for(int k:{-1,1}){
     part(49.52f,1.84f,.69f*k,.087f,3.12f,1.33f,WEATHERED);
     part(49.46f,2.08f,.69f*k,.043f,1.85f,1.16f,WINDSCREEN);
   }
 }
 for(int k:{-1,1}){
   part(49.48f,1.86f,1.553f*k,.31f,3.13f,.298f,BASALT);
   part(49.316f,1.86f,1.47f*k,.058f,3.12f,.048f,BRONZE);
   for(int i=0;i<5;i++)part(49.295f,.723f+.557f*i,1.51f*k,.044f,.502f,.051f,STRIPLIGHT);
 }
 part(49.369f,1.45f,1.87f,.21f,.814f,.339f,BRONZE);
 part(49.258f,1.455f,1.87f,.068f,.633f,.262f,INK);
 for(int j=0;j<3;j++)part(49.216f,1.271f+.154f*j,1.871f,.04f,.084f,.15f,j==1?ICE:WEATHERED);
 part(49.38f,3.66f,0,.18f,.54f,2.96f,WAYFINDING);
 for(int k:{-1,1}){
   part(49.30f,3.66f,k*1.485f,.19f,.555f,.091f,LOUVRE);
   part(49.265f,3.66f,k*1.41f,.112f,.542f,.041f,BRONZE);
   for(int j:{-1,1}){
      V bolt=v(49.198f,1685.66f+j*.191f,z+k*1.48f);
      m.tube(bolt,bolt+X*.027f,.022f,.028f,WEATHERED,8);
      m.tube(bolt-X*.002f,bolt+X*.011f,.013f,.014f,INK,6);
   }
 }
 part(49.387f,3.955f,0,.39f,.104f,3.316f,BRONZE);
 part(49.384f,3.351f,0,.42f,.085f,3.316f,WEATHERED);
}
struct Shop {
 static constexpr float floor=deck+.032f,shopfront=49.72f,wall=51.77f,ceiling=4.29f;
 enum Goods{BOOKS,BOTTLES,CLOTH,CASES};
 Mesh& m;
 float z;
 Dice d;
 bool aside=false;
 V at(float x,float y,float dz)const{
   return aside?v(50.745f-dz,floor+y,z+2.425f+x-wall):v(x,floor+y,z+dz);
 }
 void part(float x,float y,float dz,float w,float h,float l,U mat,float seed){
   m.seed=seed;
   m.box(at(x,y,dz),aside?v(l,h,w):v(w,h,l),mat);
 }
 void rod(V a,V b,float r,float end,U mat,float seed,int sides=8){
   m.seed=seed;
   m.tube(at(a.x,a.y,a.z),at(b.x,b.y,b.z),r,end,mat,sides);
 }
 void shell(U mat,float tone,float dado){
   const float middle=.5f*(shopfront+wall),depth=wall-shopfront;
   part(middle,-.016f,0,depth,.032f,4.88f,WORKTOP,.86f);
   part(wall+.02f,.5f*ceiling,0,.04f,ceiling,4.88f,mat,tone);
   part(wall-.012f,.5f*dado,0,.024f,dado,4.84f,WORKTOP,.71f);
   part(wall-.021f,dado,0,.042f,.045f,4.84f,BRONZE,.62f);
   for(int s:{-1,1}){
     part(middle,.5f*ceiling,s*2.45f,depth,ceiling,.05f,mat,tone);
     part(middle,.5f*dado,s*2.418f,depth,dado,.014f,WORKTOP,.71f);
   }
   for(int k=-5;k<=5;k++)part(middle,ceiling-.045f,.43f*k,depth,.09f,.075f,WORKTOP,.94f);
   part(50.52f,4.09f,0,.11f,.05f,3.7f,STRIPLIGHT,.04f);
 }
 void goods(Goods kind,float x,float y,float from,float to){
   float at=from+.03f+.05f*d(),hue=d();
   while(at<to-.05f){
     if(d()<.22f)hue=d();
     if(kind==BOOKS){
       float wide=.024f+.030f*d(),high=.17f+.10f*d();
       if(d()<.09f){at+=.06f+.10f*d();continue;}
       part(x+.02f*d(),y+.5f*high,at+.5f*wide,.155f,high,wide,d()<.5f?TWILL:KNIT,hue*.88f+.12f*d());
       at+=wide+.002f;
     }else if(kind==BOTTLES){
       float r=.026f+.024f*d(),high=.15f+.13f*d();
       U mat=d()<.45f?POTTERY:d()<.5f?LACQUER:CERAMIC;
       rod(v(x,y,at+r),v(x,y+high*.72f,at+r),r,r*.92f,mat,hue);
       rod(v(x,y+high*.72f,at+r),v(x,y+high*1.12f,at+r),r*.80f,r*.34f,mat,hue);
       at+=2.25f*r+.018f*d();
     }else if(kind==CLOTH){
       float wide=.24f+.12f*d(),step=.034f+.016f*d();
       int count=2+d.choose(4);
       for(int k=0;k<count;k++)
         part(x+.01f*d(),y+step*(k+.5f),at+.5f*wide,.23f,step*.88f,wide-.03f*d(),d()<.6f?TWILL:KNIT,fabsf(remainderf(hue+.31f*k,1))*1.98f);
       at+=wide+.035f;
     }else{
       float wide=.36f+.2f*d(),high=.24f+.12f*d();
       if(at+wide>to)return;
       float centre=at+.5f*wide;
       part(x,y+.5f*high,centre,.21f,high,wide,d()<.5f?ENAMEL:LACQUER,hue);
       part(x-.108f,y+.84f*high,centre,.012f,.03f,.96f*wide,BRONZE,.8f);
       part(x-.112f,y+.60f*high,centre,.022f,.034f,.13f,INK,.2f);
       for(int s:{-1,1})part(x,y+.5f*high,centre+s*.33f*wide,.222f,high+.012f,.032f,BRONZE,.45f);
       at+=wide+.05f+.05f*d();
     }
   }
 }
 void shelves(Goods kind,float from,float to,float low,float rise,int levels,float depth){
   const float x=wall-.5f*depth-.024f,middle=.5f*(from+to),wide=to-from;
   const float top=low+rise*levels;
   for(int k=0;k<=levels;k++){
     float y=low+rise*k;
     part(x,y-.016f,middle,depth,.032f,wide,WORKTOP,.97f);
     if(k<levels){
       part(x-.5f*depth+.012f,y+rise-.045f,middle,.014f,.014f,wide-.08f,FROSTED,.12f);
       goods(kind,x-.02f,y,from+.03f,to-.03f);
     }
   }
   int bays=int(wide/1.05f+.5f);
   for(int k=0;k<=bays;k++)part(x,.5f*top,mix(from,to,float(k)/bays),depth+.01f,top,.034f,WORKTOP,.8f);
 }
 void counter(float x,float from,float to,float deep,float high,U facing,float tone){
   const float middle=.5f*(from+to),wide=to-from;
   part(x,.5f*high-.02f,middle,deep-.08f,high-.04f,wide-.06f,WORKTOP,.5f);
   part(x,high-.022f,middle,deep,.044f,wide,CERAMIC,.9f);
   int panels=int(wide/.31f);
   for(int k=0;k<panels;k++)
     part(x-.5f*deep+.03f,.5f*high-.01f,from+(k+.5f)*wide/panels,.035f,high-.16f,wide/panels-.03f,facing,tone);
 }
 float word(float x,float y,float from,int letters,float high){
   for(int k=0;k<letters;k++){
     const float wide=high*(.42f+.24f*d()),stroke=.20f*high,middle=from-.5f*wide;
     const float bar=y+high*(d.choose(3)-1)*.4f,stem=d()<.5f?from-.5f*stroke:from-wide+.5f*stroke;
     part(x,bar,middle,.010f,stroke,wide,NUMBER,.5f);
     part(x,y,stem,.010f,high,stroke,NUMBER,.5f);
     if(d()<.6f)part(x,y-.2f*high,2*middle-stem,.010f,.6f*high,stroke,NUMBER,.5f);
     from-=wide+.16f*high;
   }
   return from;
 }
 void board(float x,float y,float dz,float wide,float high,int rows,float hue){
   part(x,y,dz,.05f,high,wide,INK,.1f);
   for(int s:{-1,1}){
     part(x-.004f,y+s*.5f*high,dz,.07f,.035f,wide+.05f,BRONZE,.7f);
     part(x-.004f,y,dz+s*.5f*wide,.07f,high,.035f,BRONZE,.7f);
   }
   const float pitch=high/(rows+1.4f);
   part(x-.031f,y+.5f*high-.72f*pitch,dz+.18f*wide,.012f,.30f*pitch,.42f*wide,STRIPLIGHT,hue);
   for(int k=0;k<rows;k++){
     float row=y+.5f*high-(k+1.75f)*pitch,at=.45f*wide;
     while(at>-.20f*wide){
       at=word(x-.029f,row,dz+at,2+d.choose(5),.44f*pitch)-dz-.34f*pitch;
       if(d()<.2f)break;
     }
     word(x-.029f,row,dz-.31f*wide,3,.44f*pitch);
   }
 }
 void pendant(float x,float y,float dz,U mat,float tone){
   rod(v(x,y+.2f,dz),v(x,ceiling-.05f,dz),.006f,.006f,INK,.1f,5);
   rod(v(x,y+.02f,dz),v(x,y+.2f,dz),.155f,.035f,mat,tone,14);
   rod(v(x,y-.025f,dz),v(x,y+.018f,dz),.075f,.098f,FROSTED,.12f,12);
 }
 void stool(float x,float dz,float high,float tone){
   rod(v(x,high-.055f,dz),v(x,high,dz),.165f,.175f,TWILL,tone,14);
   rod(v(x,.03f,dz),v(x,high-.055f,dz),.022f,.022f,BRONZE,.6f);
   rod(v(x,.002f,dz),v(x,.03f,dz),.19f,.16f,BRONZE,.4f,14);
   rod(v(x,.27f,dz),v(x,.29f,dz),.14f,.14f,BRONZE,.6f,14);
 }
 void cup(float x,float y,float dz,float tone){
   rod(v(x,y,dz),v(x,y+.085f,dz),.027f,.039f,POTTERY,tone,10);
 }
 void bowl(float x,float y,float dz,float tone){
   rod(v(x,y,dz),v(x,y+.075f,dz),.042f,.088f,POTTERY,tone,14);
   rod(v(x,y+.066f,dz),v(x,y+.079f,dz),.074f,.074f,PRODUCE,.86f,12);
 }
 void plant(float x,float dz,float high){
   rod(v(x,0,dz),v(x,.36f,dz),.15f,.19f,POTTERY,.33f,12);
   for(int k=0;k<22;k++){
     float a=k*2.4f+.4f*d(),lean=.10f+.36f*d(),top=.36f+(high-.36f)*(.45f+.55f*d());
     V root=v(x,floor+.35f,z+dz),tip=v(x+lean*cosf(a),floor+top,z+dz+lean*sinf(a));
     V bend=mix(root,tip,.58f)+Y*(.13f*high),side=v(-sinf(a),0,cosf(a))*(.028f+.03f*d());
     m.seed=.45f+.22f*d();
     m.tri(root,bend+side,bend-side,PRODUCE);
     m.tri(tip,bend-side,bend+side,PRODUCE);
   }
 }
 void bench(float middle,float wide){
   part(51.44f,.42f,middle,.50f,.10f,wide,TWILL,.63f);
   part(51.69f,.76f,middle,.09f,.56f,wide,TWILL,.63f);
   for(int s:{-1,1})part(51.44f,.19f,middle+s*(.5f*wide-.12f),.42f,.37f,.06f,BRONZE,.5f);
 }
 void guest(U id,float x,float dz,float yaw,float height){
   traveller(m,v(x,floor,z+dz),height,yaw,id,0,0,47,true);
 }
 void sitter(U id,float x,float dz,float yaw,float height,float seat,V left,V right,bool holding){
   Pose pose;
   pose.still=true;
   pose.seat=.27f;
   pose.hands[0]=left;pose.hands[1]=right;pose.holding=holding;
   Traveller{m,v(x,floor+seat-.24f*height,z+dz),height,yaw}.person(id,0,0,47,pose);
 }
 void teaRoom(){
   shell(ENAMEL,.8f,1.25f);
   shelves(BOTTLES,-2.36f,2.15f,1.38f,.42f,3,.20f);
   aside=true;
   shelves(BOTTLES,-1.f,.98f,.86f,.38f,4,.24f);
   board(51.73f,3.27f,0,1.7f,1.1f,8,.06f);
   aside=false;
   board(51.24f,3.24f,-.35f,2.9f,.98f,7,.06f);
   for(int s:{-1,1})rod(v(51.24f,3.73f,-.35f+1.2f*s),v(51.24f,ceiling-.02f,-.35f+1.2f*s),.009f,.009f,BRONZE,.5f,5);
   counter(51.06f,-2.05f,1.5f,.44f,1.08f,ENAMEL,.2f);
   rod(v(51.09f,1.08f,.1f),v(51.09f,1.44f,.1f),.15f,.14f,BRONZE,.9f,16);
   rod(v(51.09f,1.44f,.1f),v(51.09f,1.54f,.1f),.14f,.03f,BRONZE,.8f,16);
   for(int k=0;k<6;k++)cup(50.98f+.09f*(k%2),1.08f,.52f-.11f*k,.15f*k);
   part(49.98f,1.055f,0,.40f,.045f,4.7f,WORKTOP,.98f);
   for(int k:{-1,1})part(49.98f,.52f,2.1f*k,.32f,1.03f,.06f,WORKTOP,.5f);
   for(float dz:{-1.70f,-.60f,.56f,1.60f})stool(50.42f,dz,.77f,.71f);
   sitter(816,50.40f,.56f,-PI*.5f+.22f,1.70f,.77f,v(-.085f,.462f,.185f),v(.075f,.470f,.170f),true);
   sitter(817,50.40f,1.60f,-PI*.5f-.35f,1.77f,.77f,v(-.075f,.452f,.180f),v(.080f,.452f,.190f),false);
   bowl(49.97f,1.078f,.52f,.62f);
   bowl(49.98f,1.078f,1.50f,.12f);
   cup(49.93f,1.078f,.20f,.85f);
   cup(49.96f,1.078f,1.86f,.3f);
   guest(818,51.45f,1.02f,-PI*.5f-.18f,1.72f);
   for(float dz:{-1.75f,-.58f,.58f,1.75f})pendant(50.12f,2.22f,dz,ENAMEL,.2f);
 }
 void draper(){
   shell(CERAMIC,.9f,.9f);
   aside=true;
   shelves(CLOTH,-1.f,.98f,.40f,.44f,7,.30f);
   aside=false;
   shelves(CLOTH,-2.36f,.10f,.40f,.44f,6,.34f);
   shelves(BOOKS,.16f,2.06f,.40f,.36f,8,.30f);
   counter(50.72f,-1.25f,.75f,.62f,.94f,ENAMEL,.8f);
   goods(CLOTH,50.70f,.94f,-1.2f,.35f);
   part(49.93f,.86f,0,.36f,.05f,4.5f,WORKTOP,.97f);
   goods(CASES,49.94f,.885f,-2.1f,-.75f);
   goods(CASES,49.94f,.885f,1.0f,2.2f);
   guest(822,51.22f,-.55f,-PI*.5f+.12f,1.69f);
   guest(823,50.55f,1.45f,PI*.5f-.45f,1.75f);
   for(float dz:{-.95f,.35f})pendant(50.70f,2.45f,dz,BRONZE,.9f);
 }
 void lounge(){
   shell(CERAMIC,.55f,1.1f);
   board(51.70f,2.72f,-.2f,3.3f,1.35f,10,.9f);
   aside=true;
   board(51.73f,2.72f,0,1.6f,1.35f,10,.9f);
   aside=false;
   bench(-1.08f,2.5f);
   aside=true;
   bench(0,1.84f);
   aside=false;
   sitter(824,50.42f,2.05f,PI+.18f,1.78f,.47f,v(-.07f,.33f,.17f),v(.07f,.33f,.18f),false);
   sitter(821,51.12f,2.05f,PI-.34f,1.66f,.47f,v(-.06f,.33f,.16f),v(.05f,.40f,.19f),true);
   part(50.70f,.60f,1.18f,.8f,.04f,.5f,CERAMIC,.9f);
   rod(v(50.70f,.02f,1.18f),v(50.70f,.58f,1.18f),.035f,.035f,BRONZE,.6f);
   cup(50.52f,.62f,1.22f,.2f);
   cup(50.93f,.62f,1.10f,.6f);
   goods(CASES,50.35f,0,.1f,.8f);
   plant(50.15f,-2.0f,1.75f);
   plant(51.52f,.62f,1.85f);
   pendant(50.70f,2.05f,1.18f,LACQUER,.95f);
   pendant(50.45f,2.5f,-1.1f,LACQUER,.95f);
 }
 void outfitter(){
   shell(WEATHERED,.85f,.9f);
   shelves(CASES,-2.36f,2.06f,.46f,.50f,5,.30f);
   aside=true;
   shelves(CASES,-1.f,.98f,.46f,.50f,5,.30f);
   aside=false;
   counter(50.80f,-.4f,1.9f,.50f,.98f,WORKTOP,.98f);
   goods(BOTTLES,50.82f,.98f,.9f,1.8f);
   part(49.93f,.86f,0,.36f,.05f,4.5f,WORKTOP,.97f);
   goods(CASES,49.94f,.885f,.2f,2.2f);
   guest(815,51.24f,.45f,-PI*.5f-.2f,1.74f);
   guest(812,50.35f,-1.05f,PI*.5f+.5f,1.68f);
   for(float dz:{-.6f,1.2f})pendant(50.62f,2.45f,dz,ENAMEL,.8f);
 }
 void booking(){
   shell(CERAMIC,.75f,1.1f);
   board(51.70f,2.9f,-.15f,3.4f,1.2f,8,.06f);
   aside=true;
   shelves(BOOKS,-1.f,.98f,.42f,.36f,7,.26f);
   aside=false;
   counter(50.70f,-2.1f,2.1f,.55f,1.1f,ENAMEL,.8f);
   goods(BOOKS,50.75f,1.1f,-1.9f,-.8f);
   guest(811,51.25f,.3f,-PI*.5f+.2f,1.73f);
   plant(50.05f,1.95f,1.6f);
   for(float dz:{-1.2f,0.f,1.2f})pendant(50.45f,2.4f,dz,BRONZE,.9f);
 }
};
inline void shop(Mesh& m,int bay,float z){
 float prior=m.seed;
 Shop room{m,z,Dice{hash32(977u*bay+41)}};
 if(bay==3)room.teaRoom();
 else if(bay==2)room.draper();
 else if(bay==5)room.lounge();
 else if(bay==6)room.outfitter();
 else room.booking();
 m.seed=prior;
}
}
