#pragma once
#include "carrier_layout.h"
#include "letters.h"
#include "mesh.h"
#include <array>

namespace foundry {
struct Kit {
 Mesh& m;
 Dice d;

 V beside(V axis)const{return unit(cross(axis,fabsf(axis.y)<.98f?Y:X));}
 void finish(float low,float high){m.seed=low+(high-low)*d();}

 void pipe(V a,V b,float r,float end,U mat,int n=12){
   V axis=unit(b-a),x=beside(axis),y=cross(axis,x),last=x;
   for(int k=1;k<=n;k++){
     float turn=k*(2*PI/n);
     V f=k==n?x:x*cosf(turn)+y*sinf(turn);
     V p=a+last*r,q=a+f*r,s=b+f*end,t=b+last*end;
     m.smoothTri(p,q,s,mat,last,f,f);
     m.smoothTri(s,t,p,mat,f,last,last);
     last=f;
   }
 }
 void bend(V a,V corner,V b,float r,U mat,int n=12){
   V last=a;
   for(int k=1;k<=4;k++){
     float s=k*.25f;
     V p=mix(mix(a,corner,s),mix(corner,b,s),s);
     pipe(last,p,r,r,mat,n);
     last=p;
   }
 }
 template<size_t N> void route(const V (&stops)[N],float r,U mat,int n=12){
   V last=stops[0];
   for(size_t i=1;i+1<N;i++){
     V in=unit(stops[i]-stops[i-1]),out=unit(stops[i+1]-stops[i]);
     V a=stops[i]-in*(2.3f*r),b=stops[i]+out*(2.3f*r);
     pipe(last,a,r,r,mat,n);
     bend(a,stops[i],b,r,mat,n);
     last=b;
   }
   pipe(last,stops[N-1],r,r,mat,n);
 }
 void hose(V a,V b,float sag,float r,U mat=CARRIER_RUBBER,int n=5){
   V last=a;
   for(int k=1;k<=7;k++){
     float s=k/7.f;
     V p=mix(a,b,s)-Y*(4*sag*s*(1-s));
     pipe(last,p,r,r,mat,n);
     last=p;
   }
 }
 void stud(V p,V tip,float r,U mat,int n=6){
   V axis=unit(tip-p),x=beside(axis),y=cross(axis,x),first=tip+x*r,last=x*r;
   for(int k=1;k<=n;k++){
     float turn=k*(2*PI/n);
     V f=k==n?x*r:(x*cosf(turn)+y*sinf(turn))*r;
     m.quad(p+last,p+f,tip+f,tip+last,mat);
     if(k>1&&k<n)m.tri(first,tip+last,tip+f,mat);
     last=f;
   }
 }
 void flange(V p,V axis,float r,U mat,float thick=.17f){
   float outer=1.36f*r+.13f;
   for(int s:{-1,1})stud(p+axis*(.02f*s),p+axis*(thick*s),outer,mat,12);
   if(r<.51f)return;
   V x=beside(axis),y=cross(axis,x);
   int bolts=r>.8f?10:6;
   for(int k=0;k<bolts;k++){
     float turn=(k+.5f)*2*PI/bolts;
     V c=p+(x*cosf(turn)+y*sinf(turn))*(r+.5f*(outer-r));
     for(int s:{-1,1})stud(c+axis*(thick*s),c+axis*((thick+.09f)*s),.085f,CARRIER_STEEL,4);
   }
 }
 void hanger(V p,float r,float top,U mat=CARRIER_STEEL){
   m.box(p-Y*(r+.13f),v(2*r+.86f,.22f,.42f),mat);
   for(int s:{-1,1}){
     V rod=p+X*(s*(r+.24f));
     m.beam(v(rod.x,p.y-r-.31f,rod.z),v(rod.x,top,rod.z),.13f,mat);
     stud(v(rod.x,p.y-r-.2f,rod.z),v(rod.x,p.y-r-.38f,rod.z),.15f,CARRIER_CHROME);
   }
 }
 void line(V a,float length,float r,U mat,float top,float pitch=6.4f){
   int count=int(length/pitch+.5f);
   float step=length/count,base=m.seed;
   for(int k=0;k<count;k++){
     V p=a+Z*(k*step),q=p+Z*step;
     bool lagged=d()<.31f;
     m.seed=lagged?.93f:base+.12f*(d()-.5f);
     if(lagged){
       m.tube(p+Z*.42f,q-Z*.42f,r*1.31f+.05f,r*1.31f+.05f,mat,12);
       for(int j=1;j<4;j++){
         V c=mix(p,q,.25f*j);
         m.tube(c-Z*.07f,c+Z*.07f,r*1.31f+.09f,r*1.31f+.09f,CARRIER_STEEL,12);
       }
     }
     pipe(p,q,r,r,mat,12);
     m.seed=.3f+.5f*d();
     flange(p,Z,r,CARRIER_STEEL);
     if(k%2==0)hanger(p+Z*(step*.5f),lagged?r*1.31f+.05f:r,top);
   }
   m.seed=base;
 }
 void wheel(V c,V axis,float radius,U mat){
   V x=beside(axis),y=cross(axis,x),last=c+x*radius;
   for(int k=1;k<=12;k++){
     float turn=k*PI/6;
     V p=c+(x*cosf(turn)+y*sinf(turn))*radius;
     pipe(last,p,radius*.11f,radius*.11f,mat,5);
     if(k%4==0)m.beam(c,p,radius*.13f,mat);
     last=p;
   }
   m.tube(c-axis*(radius*.17f),c+axis*(radius*.17f),radius*.2f,radius*.2f,mat,8);
 }
 void valve(V p,V axis,float r,V toward,float reach){
   m.seed=.4f+.4f*d();
   m.tube(p-axis*(1.7f*r),p,r*1.02f,r*1.52f,CARRIER_STEEL,10);
   m.tube(p,p+axis*(1.7f*r),r*1.52f,r*1.02f,CARRIER_STEEL,10);
   for(int s:{-1,1})flange(p+axis*(s*1.9f*r),axis,r,CARRIER_STEEL);
   V neck=p+toward*(r*1.55f+.12f);
   m.tube(p,neck,r*.83f,r*.71f,CARRIER_STEEL,10);
   m.tube(neck,neck+toward*.16f,r*1.12f,r*1.12f,CARRIER_STEEL,10);
   m.tube(neck,p+toward*reach,.11f+.08f*r,.09f+.05f*r,CARRIER_CHROME,8);
   m.seed=.22f;
   wheel(p+toward*(reach-.1f),toward,.42f+.63f*r,FERRIC);
 }

 void dented(V a,V b,float deep,float wide,float depth,U mat,int parts=7){
   V axis=unit(b-a),across=unit(cross(Y,axis));
   auto rim=[&](int k){
     V p=mix(a,b,float(k)/parts);
     float knock=(k==0||k==parts)?0:depth*d()*d();
     float push=(k==0||k==parts)?0:depth*.7f*(d()-.5f);
     std::array<V,4> c={p-across*(wide*.5f),p+across*(wide*.5f),
                        p+across*(wide*.5f+push)-Y*(deep-knock),p-across*(wide*.5f-push)-Y*(deep-knock*.6f)};
     return c;
   };
   auto last=rim(0);
   m.quad(last[0],last[1],last[2],last[3],mat);
   for(int k=1;k<=parts;k++){
     auto q=rim(k);
     for(int j=0;j<4;j++)m.quad(last[j],last[(j+1)%4],q[(j+1)%4],q[j],mat);
     last=q;
   }
   m.quad(last[3],last[2],last[1],last[0],mat);
 }
 void drilled(V c,float half,float high,float r,float thick,U mat){
   constexpr int n=12;
   auto edge=[&](int k){
     float a=(k+.5f)*2*PI/n,x=cosf(a),y=sinf(a);
     float scale=1/fmaxf(fabsf(x),fabsf(y));
     return v(x*scale*half,y*scale*high,0);
   };
   auto bore=[&](int k){float a=(k+.5f)*2*PI/n;return v(cosf(a)*r,sinf(a)*r,0);};
   V half1=Z*(thick*.5f);
   for(int k=0;k<n;k++){
     V a=c+edge(k),b=c+edge(k+1),p=c+bore(k),q=c+bore(k+1);
     m.quad(a-half1,b-half1,q-half1,p-half1,mat);
     m.quad(a+half1,p+half1,q+half1,b+half1,mat);
     m.quad(p-half1,q-half1,q+half1,p+half1,mat);
     V lip=(p-c)*1.17f,next=(q-c)*1.17f;
     m.quad(p-half1-Z*.11f,q-half1-Z*.11f,c+next-half1,c+lip-half1,mat);
   }
 }
 void rivets(V a,V b,float pitch,float r,V out){
   int count=int(len(b-a)/pitch);
   for(int k=0;k<=count;k++){
     V p=mix(a,b,(k+.5f)/(count+1));
     stud(p,p+out*(.8f*r),r,CARRIER_STEEL,4);
   }
 }
 void girder(float z,float left,float right,float top,float deep,U mat){
   int cells=int((right-left)/(deep*1.12f)+.5f);
   float half=(right-left)*.5f/cells;
   for(int k=0;k<cells;k++){
     V c=v(left+(2*k+1)*half,top-deep*.5f,z);
     bool shut=d()<.16f;
     finish(.36f,.66f);
     if(shut){
       m.box(c,v(2*half,deep,.36f),mat);
       hatch(c-Z*.19f,1.24f*half,deep*.62f,-Z,Y);
     }else drilled(c,half,deep*.5f,deep*.31f,.36f,mat);
     V post=c-X*half;
     m.box(post-Z*.38f,v(.17f,deep*.94f,.46f),mat);
   }
   m.seed=.41f;
   m.box(v((left+right)*.5f,top-.12f,z),v(right-left,.24f,1.5f),mat);
   dented(v(left,top-deep+.02f,z),v(right,top-deep+.02f,z),.26f,1.72f,.13f,mat,11);
   rivets(v(left,top-.41f,z-.18f),v(right,top-.41f,z-.18f),.62f,.085f,-Z);
   rivets(v(left,top-deep+.31f,z-.18f),v(right,top-deep+.31f,z-.18f),.62f,.085f,-Z);
 }

 void hatch(V c,float w,float h,V out,V up,U leaf=PLATE){
   V side=cross(up,out);
   auto slab=[&](V p,float a,float b,float t,U mat){
     V x=side*(a*.5f),y=up*(b*.5f),z=out*(t*.5f);
     m.panel(p+z,x,y,mat);
     m.panel(p+x,y,z,mat);m.panel(p-x,z,y,mat);m.panel(p+y,z,x,mat);m.panel(p-y,x,z,mat);
   };
   float rim=.09f+.04f*fminf(w,h);
   for(int s:{-1,1}){
     slab(c+side*(s*(w+rim)*.5f)+out*.11f,rim,h+2*rim,.22f,CARRIER_STEEL);
     slab(c+up*(s*(h+rim)*.5f)+out*.11f,w,rim,.22f,CARRIER_STEEL);
     slab(c+side*(s*w*.32f)-up*(h*.5f)+out*.21f,.31f,.24f,.2f,CARRIER_CHROME);
     for(int k:{-1,1})slab(c+side*(s*w*.43f)+up*(k*h*.31f)+out*.17f,.34f,.12f,.14f,FERRIC);
   }
   slab(c+out*.05f,w,h,.1f,leaf);
   slab(c+up*(h*.24f)+out*.16f,w*.42f,.1f,.11f,CARRIER_STEEL);
 }
 void louvre(V c,float w,float h,int slats,V out,V up){
   V side=cross(up,out);
   m.panel(c-out*.24f,side*(w*.5f),up*(h*.5f),SOCKET);
   for(int s:{-1,1}){
     m.beam(c+side*(s*w*.5f)-up*(h*.5f),c+side*(s*w*.5f)+up*(h*.5f),.24f,CARRIER_STEEL);
     m.beam(c+up*(s*h*.5f)-side*(w*.5f),c+up*(s*h*.5f)+side*(w*.5f),.24f,CARRIER_STEEL);
   }
   for(int k=0;k<slats;k++){
     V p=c+up*(h*((k+.5f)/slats-.5f));
     V tilt=unit(out*.8f+up*.6f)*(h*.37f/slats),thick=unit(up*.8f-out*.6f)*.035f,x=side*(w*.48f);
     m.panel(p+thick,x,tilt,RADIATOR);m.panel(p-thick,tilt,x,RADIATOR);
     m.panel(p+tilt,thick,x,RADIATOR);
   }
 }
 void fins(V c,float w,float h,float length,int count,float hot=0){
   int banks=1+int(length/3.6f);
   float pitch=length/banks,run=pitch-.72f;
   count=1+count/banks;
   for(int b=0;b<banks;b++){
     V o=c+Z*(pitch*(b+.5f)-length*.5f);
     m.seed=hot*(.6f+.4f*float(b%2));
     for(int k=0;k<count;k++)
       m.box(o+Z*(run*((k+.5f)/count-.5f)),v(w,h*(k%4==2?1.f:.91f),.1f),RADIATOR);
     m.seed=.26f;
     for(int s:{-1,1})m.box(o+Z*(s*(run*.5f+.17f)),v(w+.34f,h+.24f,.27f),b%3==1?FERRIC:CARRIER_STEEL);
     for(int s:{-1,1})pipe(o+v(s*w*.31f,h*.21f,-pitch*.5f),o+v(s*w*.31f,h*.21f,pitch*.5f),.15f,.15f,COIL,8);
     m.box(o+Y*(h*.5f+.08f),v(w+.2f,.16f,run),CARRIER_STEEL);
     stud(o+v(0,-h*.31f,-run*.5f-.3f),o+v(0,-h*.31f,-run*.5f-.52f),.31f,CARRIER_CHROME,10);
   }
 }

 void rail(V a,V b,float high=1.08f){
   int posts=1+int(len(b-a)/1.7f);
   for(int k=0;k<=posts;k++){
     V p=mix(a,b,float(k)/posts);
     m.beam(p,p+Y*high,.075f,CARRIER_SAFETY);
   }
   for(float h:{1.f,.53f})pipe(a+Y*(high*h),b+Y*(high*h),.043f,.043f,CARRIER_SAFETY,6);
   m.beam(a+Y*.09f,b+Y*.09f,.13f,CARRIER_SAFETY);
 }
 void walkway(V a,V b,float width){
   V axis=unit(b-a),side=unit(cross(Y,axis));
   for(int s:{-1,1})m.beam(a+side*(s*width*.5f)-Y*.14f,b+side*(s*width*.5f)-Y*.14f,.26f,CARRIER_STEEL);
   int bars=int(len(b-a)/.31f);
   for(int k=0;k<bars;k++){
     V p=mix(a,b,(k+.5f)/bars)-Y*.04f;
     m.beam(p-side*(width*.48f),p+side*(width*.48f),.085f,CARRIER_STEEL);
   }
 }
 void ladder(V a,V b,V side,float width=.52f){
   for(int s:{-1,1})m.beam(a+side*(s*width*.5f),b+side*(s*width*.5f),.075f,CARRIER_SAFETY);
   int rungs=int(len(b-a)/.31f);
   for(int k=0;k<rungs;k++){
     V p=mix(a,b,(k+.5f)/rungs);
     pipe(p-side*(width*.5f),p+side*(width*.5f),.028f,.028f,CARRIER_STEEL,5);
   }
 }

 void word(V corner,V right,V up,float cell,int code,int letters,float proud=.03f){
   V out=cross(up,right)*proud;
   for(int j=0;j<letters;j++){
     U glyph=wayfinding::letter(int(hash32(U(code*31+j))%16u));
     for(int y=0;y<6;y++)for(int x=0;x<5;x++){
       auto lit=[&](int a){return a<5&&((glyph>>((5-y)*5+4-a))&1);};
       if(!lit(x))continue;
       int run=x;
       while(lit(run+1))run++;
       V p=corner+right*(cell*(6.2f*j+.5f*(x+run+1)))+up*(cell*(y+.5f));
       V a=right*(cell*.5f*(run-x+.94f)),b=up*(cell*.485f);
       m.panel(p+out,b,a,CARRIER_MARK);
       x=run;
     }
   }
 }
 void plaque(V c,V right,V up,float cell,int code,int letters,U back=SOCKET){
   V out=cross(up,right);
   float w=cell*(6.2f*letters+.6f),h=cell*7.6f;
   m.panel(c+out*.02f,right*(w*.5f),up*(h*.5f),back);
   m.seed=.3f;
   word(c+out*.03f-right*(w*.5f-.5f*cell)-up*(cell*3),right,up,cell,code,letters,0);
 }

 void lampUnit(V a,int side){
   m.seed=.52f;
   V lens=a-Y*.12f;
   for(int s:{-1,1}){
     V x=X*(1.32f*s),z=Z*(.75f*s);
     m.quad(lens+x-Z*.75f,lens+x+Z*.75f,lens+X*(.86f*s)+Y*.94f+Z*.49f,lens+X*(.86f*s)+Y*.94f-Z*.49f,CARRIER_STEEL);
     m.quad(lens+z-X*1.32f,lens+z+X*1.32f,lens+Z*(.49f*s)+Y*.94f+X*.86f,lens+Z*(.49f*s)+Y*.94f-X*.86f,CARRIER_STEEL);
     m.box(lens+x,v(.13f,.26f,1.6f),CARRIER_STEEL);
     m.box(lens+z,v(2.74f,.26f,.12f),CARRIER_STEEL);
     m.beam(lens+X*(1.45f*s)+Y*.31f,lens+X*(1.45f*s)+Y*1.61f,.2f,CARRIER_SAFETY);
     m.tube(lens+X*(1.31f*s)+Y*.42f,lens+X*(1.63f*s)+Y*.42f,.19f,.19f,CARRIER_CHROME,8);
     for(int k:{-1,1})m.box(lens+X*(.94f*s*k)+Z*(.81f*s)+Y*.02f,v(.2f,.31f,.11f),FERRIC);
   }
   m.beam(lens-X*1.45f+Y*1.61f,lens+X*1.45f+Y*1.61f,.26f,CARRIER_SAFETY);
   m.tube(lens+Y*1.55f,lens+Y*2.41f,.31f,.42f,CARRIER_STEEL,12);
   m.box(lens+Y*.98f,v(1.52f,.13f,.86f),CARRIER_STEEL);
   for(int k=0;k<6;k++)m.box(lens+v(-.61f+.244f*k,1.17f,0),v(.05f,.29f,.77f),RADIATOR);
   m.box(lens+Y*.03f,v(2.47f,.1f,1.3f),KEEL_LAMP);
   for(int k=-2;k<=2;k++){
     V p=lens+X*(.52f*k);
     m.beam(p-Z*.74f-Y*.05f,p-Z*.52f-Y*.27f,.055f,SOCKET);
     m.beam(p-Z*.52f-Y*.27f,p+Z*.52f-Y*.27f,.055f,SOCKET);
     m.beam(p+Z*.52f-Y*.27f,p+Z*.74f-Y*.05f,.055f,SOCKET);
   }
   hose(lens+v(.3f*side,1.1f,.31f),lens+v(1.9f*side,2.53f,1.7f),.24f,.075f);
   m.box(lens+v(1.96f*side,2.51f,1.83f),v(.61f,.55f,.72f),CARRIER_STEEL);
 }
 void bulkhead(V p,V out,float r=.21f){
   m.tube(p,p+out*.16f,r*1.4f,r*1.4f,CARRIER_STEEL,10);
   m.tube(p+out*.16f,p+out*.34f,r,r*.72f,CARRIER_BULB,10);
   V x=beside(out),y=cross(out,x);
   for(V w:{x,y}){
     m.beam(p+w*(r*1.1f)+out*.1f,p+w*(r*.9f)+out*.41f,.03f,SOCKET);
     m.beam(p-w*(r*1.1f)+out*.1f,p-w*(r*.9f)+out*.41f,.03f,SOCKET);
     m.beam(p+w*(r*.9f)+out*.41f,p-w*(r*.9f)+out*.41f,.03f,SOCKET);
   }
 }

 void ram(V a,V b,float r,float stroke=.55f){
   V k=mix(a,b,stroke);
   m.tube(a,k,r,r,CARRIER_STEEL,12);
   m.tube(k-unit(b-a)*.12f,k+unit(b-a)*.1f,r*1.24f,r*1.24f,CARRIER_STEEL,12);
   pipe(k,b,r*.58f,r*.58f,CARRIER_CHROME,10);
   V side=beside(b-a);
   for(V p:{a,b})m.tube(p-side*(1.3f*r),p+side*(1.3f*r),r*.74f,r*.74f,CARRIER_STEEL,10);
   hose(a+(b-a)*.08f+side*r,k+side*(r*1.1f),.31f,.055f);
 }
 void winch(V p,float width,float drop,int falls=4){
   m.seed=.47f;
   for(int k=0;k<9;k++){
     float x=width*((k+.5f)/9-.5f)*.74f;
     m.tube(p+X*(x-.034f*width),p+X*(x+.034f*width),k%2?.74f:.78f,k%2?.78f:.74f,CARRIER_STEEL,14);
   }
   for(int s:{-1,1}){
     V q=p+X*(s*width*.4f);
     m.tube(q-X*.09f,q+X*.09f,1.17f,1.17f,CARRIER_SAFETY,18);
     m.box(p+X*(s*width*.5f)+Y*.42f,v(.24f,1.9f,1.73f),CARRIER_STEEL);
   }
   V motor=p+v(width*.5f,.31f,0);
   m.tube(motor,motor+X*1.27f,.53f,.49f,PLATE,14);
   for(int k=0;k<5;k++)m.tube(motor+X*(.21f+.21f*k),motor+X*(.27f+.21f*k),.61f,.61f,RADIATOR,14);
   m.box(p+Y*1.41f,v(width+1.1f,.21f,2.06f),CARRIER_STEEL);
   if(drop<=0)return;
   V block=p-Y*drop;
   for(int k=0;k<falls;k++){
     float x=.27f*(k-.5f*(falls-1));
     pipe(p+v(x*1.9f,-.6f,-.31f),block+v(x,.33f,0),.045f,.045f,CARRIER_CHROME,5);
   }
   m.box(block,v(1.24f,.71f,.37f),CARRIER_SAFETY);
   for(int s:{-1,1})m.tube(block+v(.29f*s,.18f,-.24f),block+v(.29f*s,.18f,.24f),.31f,.31f,CARRIER_STEEL,12);
   V last=block-Y*.34f;
   for(int k=1;k<=9;k++){
     float a=PI*(.5f-1.42f*k/9);
     V q=block+v(.34f*cosf(a),-.93f+.34f*sinf(a),0);
     pipe(last,q,.105f,k==9?.05f:.105f,CARRIER_STEEL,8);
     last=q;
   }
 }

 void container(V c,float length,float livery,int code){
   constexpr float high=2.9f,deep=3.f;
   auto skin=[&]{m.seed=livery;};
   skin();
   m.box(c,v(length-.12f,high-.16f,deep-.18f),CARRIER_BOX);
   V face=c-Z*(deep*.5f-.09f);
   int ribs=int(length/.44f);
   for(int k=0;k<ribs;k++){
     float x=length*((k+.5f)/ribs-.5f);
     bool board=x>-length*.19f&&x<length*.21f;
     if(!board)m.box(face+X*x-Z*.04f,v(.23f,high-.62f,.11f),CARRIER_BOX);
   }
   m.box(face+X*(.01f*length)-Z*.03f,v(length*.39f,high-.72f,.07f),CARRIER_BOX);
   for(int s:{-1,1}){
     for(int k:{-1,1}){
       m.box(c+v(s*(length*.5f-.1f),0,k*(deep*.5f-.09f)),v(.2f,high,.2f),CARRIER_BOX);
       m.box(c+v(0,s*(high*.5f-.12f),k*(deep*.5f-.09f)),v(length,.24f,.21f),CARRIER_BOX);
       for(int j:{-1,1})m.box(c+v(s*(length*.5f-.13f),j*(high*.5f-.08f),k*(deep*.5f-.09f)),v(.34f,.24f,.31f),CARRIER_STEEL);
     }
     m.box(c+v(s*length*.5f,0,0),v(.12f,high-.4f,deep-.5f),CARRIER_BOX);
   }
   for(int k=0;k<int(length/1.05f);k++)
     m.box(c+v(-length*.5f+1.05f*(k+.5f),-high*.5f+.05f,0),v(.2f,.19f,deep-.3f),CARRIER_BOX);
   m.seed=rnd(code*7+3)<.71f?.2f:.71f;
   word(face+v(-length*.17f,.05f,-.09f),X,Y,.145f,code,4);
   word(face+v(-length*.17f,-.83f,-.09f),X,Y,.082f,code+91,7);
   m.box(face+v(length*.31f,-.41f,-.12f),v(.51f,.36f,.05f),CARRIER_SAFETY);
   skin();
 }
};
}
