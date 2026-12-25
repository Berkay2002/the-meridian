#pragma once
#include "tailoring.h"

namespace wardrobe {

enum Hairdo {QUIFF,BOB,CROP,BUN,PONYTAIL,SHORN,LOOSE};
struct Features {
 float breadth,jaw,chin,nose,lips,brow,lash,stubble,age;
 Hairdo hair;
 float covered=2;
};
struct Gaze {float yaw,pitch,blink,glance,elevation,smile;};
inline Features features(float character,int style,U identity,bool lead){
 const float a=rnd(identity+61),b=rnd(identity+62),c=rnd(identity+63);
 bool woman=style==1||style==4||(style==2&&a>.55f);
 Features f;
 f.breadth=lead?1.f:.93f+.1f*character;
 f.jaw=woman?.9f+.05f*b:.98f+.09f*b;
 f.chin=woman?.3f+.4f*c:.6f+.6f*c;
 f.nose=woman?.78f+.16f*c:.95f+.26f*c;
 f.lips=woman?1.12f+.2f*b:.78f+.2f*b;
 f.brow=woman?.95f:1.6f+.3f*a;
 f.lash=woman?1.5f:.7f;
 f.stubble=woman?0:lead?.83f:style==3?.76f:style==0?.33f:.12f;
 f.age=a*a;
 f.hair=lead?QUIFF:style==1?BUN:style==4?PONYTAIL:CROP;
 return f;
}

struct Portrait : Form {
 struct Bust {
   V eye,side,up,front;
   V point(float x,float y,float z)const{return eye+side*x+up*y+front*z;}
 };
 static float along(const float (*row)[2],int n,float y){
   int i=1;
   while(i<n-1&&y>row[i][0])++i;
   auto value=[&](int k){return row[k<0?0:k>=n?n-1:k][1];};
   auto place=[&](int k){return row[k<0?0:k>=n?n-1:k][0];};
   float a=value(i-1),b=value(i),span=place(i)-place(i-1),u=sat((y-place(i-1))/span);
   float left=i>1?(b-value(i-2))/(place(i)-place(i-2))*span:b-a;
   float right=i<n-1?(value(i+1)-a)/(place(i+1)-place(i-1))*span:b-a;
   float u2=u*u,u3=u2*u;
   return a*(2*u3-3*u2+1)+left*(u3-2*u2+u)+b*(3*u2-2*u3)+right*(u3-u2);
 }
 static float halfWidth(const Features& f,float y){
   constexpr float row[][2]={{-.061f,.0105f},{-.057f,.0165f},{-.050f,.0243f},{-.041f,.0312f},{-.031f,.0362f},
     {-.018f,.0405f},{-.006f,.0422f},{.006f,.0425f},{.018f,.0437f},{.030f,.0436f},{.041f,.0411f},{.051f,.0341f},
     {.058f,.0229f},{.062f,.0112f}};
   return along(row,14,y)*f.breadth*mix(f.jaw,1.f,ease(-.045f,-.012f,y));
 }
 static float midline(float y){
   constexpr float row[][2]={{-.061f,.0445f},{-.057f,.0523f},{-.050f,.0545f},{-.0445f,.0533f},{-.036f,.0556f},
     {-.026f,.0547f},{-.014f,.0520f},{.001f,.0507f},{.011f,.0538f},{.022f,.0536f},{.033f,.0506f},{.043f,.0446f},
     {.052f,.0341f},{.058f,.0232f},{.062f,.0094f}};
   return along(row,15,y);
 }
 static float nape(float y){
   constexpr float row[][2]={{-.061f,-.026f},{-.054f,-.006f},{-.046f,.017f},{-.036f,.036f},{-.022f,.052f},
     {-.004f,.060f},{.014f,.0615f},{.030f,.058f},{.043f,.0505f},{.053f,.040f},{.062f,.022f}};
   return along(row,11,y);
 }
 static float relief(const Features& f,float x,float y){
   float k=fabsf(x);
   auto bump=[](float a,float b,float ra,float rb){a/=ra;b/=rb;return expf(-a*a-b*b);};
   float slope=mix(.0021f,.0124f*f.nose,ease(.006f,-.0215f,y))*ease(.011f,.003f,y)*ease(-.0275f,-.0222f,y);
   float thick=mix(.0036f,.0061f,ease(-.004f,-.021f,y));
   float across=k/thick;
   float z=slope*expf(-across*across*sqrtf(across+.0001f));
   z+=.0052f*f.nose*bump(k-.0079f*sqrtf(f.nose),y+.0222f,.0033f,.0036f);
   z-=.0049f*bump(k-.0158f,y-.0012f,.0094f,.0064f)+.0026f*bump(k-.0077f,y-.0026f,.0034f,.0052f);
   z+=.0017f*f.brow*bump(k-.0145f,y-.0121f,.0125f,.0040f);
   z+=.0030f*bump(k-.0262f,y+.0125f,.0098f,.0078f)-.0025f*f.jaw*bump(k-.0290f,y+.0330f,.0085f,.0105f);
   float fold=k-mix(.0112f,.0186f,sat((-.022f-y)/.0175f));
   z-=(.0009f+.0011f*f.age)*bump(fold,y+.0305f,.0021f,.0075f);
   z+=.0021f*bump(k,y+.0350f,.0145f,.0088f)-.0011f*bump(k,y+.0291f,.0016f,.0026f);
   z-=.0028f*bump(k,y+.0459f,.0105f,.0026f);
   z+=.0026f*f.chin*bump(k,y+.0535f,.0092f,.0056f);
   z-=.0010f*f.age*(bump(k-.0145f,y+.0081f,.0088f,.0013f)+bump(k-.001f,y-.0265f,.02f,.0011f)+bump(k-.0035f,y-.0085f,.0009f,.004f));
   return z;
 }
 static float frontAt(const Features& f,float x,float y){
   float s=fminf(1,fabsf(x)/halfWidth(f,y));
   float round=mix(2.05f,2.3f,ease(-.045f,.01f,y));
   float c=powf(1-powf(s,round),1/round);
   return mix(-nape(y),midline(y),.5f+.5f*c)+.004f*c*(1-c)+relief(f,x,y);
 }

 void lids(const Bust& o,const Features& f,const Gaze& gaze,V globe,V tangent,float hand,float skin,float hair){
   const float open=.0030f+.0007f*gaze.elevation*.6f-.0004f*gaze.smile;
   auto edge=[&](float u,int lid){
     float bow=1-powf(fabsf(u),2.4f),tilt=.00075f*u;
     float upper=open*bow*(1-.18f*u),lower=-.0027f*bow*(1+.16f*u)+.0005f*gaze.smile*bow;
     return tilt+(lid>0?mix(upper,lower+.0004f,gaze.blink):lower);
   };
   auto shell=[&](float u,float h,float lift){
     float x=.0106f*u,r=fminf(.98f,x*x/(.0128f*.0128f)+h*h/(.0105f*.0105f));
     return globe+tangent*(hand*x)+o.up*h+o.front*((.0077f+lift)*sqrtf(1-r)-.0009f*u*u);
   };
   for(int lid:{-1,1}){
     float reach=lid>0?.0082f:-.0071f;
     m.seed=skin;
     sheet(14,6,SKIN,[&](float a,float b){
       float u=2*a-1,from=edge(u,lid);
       if(b<.1f)return shell(u,from,-.0011f);
       float w=(b-1/6.f)*1.2f;
       float crease=lid>0?bell((w-.36f)/.16f)*.0009f*(1-gaze.blink):bell((w-.62f)/.2f)*.0006f*f.age;
       return shell(u,mix(from,reach*(1-.34f*u*u),w),.0004f-crease-.0019f*w*w);
     });
   }
   m.seed=.22f*hair;
   sheet(12,2,HAIR,[&](float a,float b){
     float u=2*a-1,wing=ease(.55f,1.f,u)*f.lash;
     float thick=(.00088f+.00030f*f.lash)*(1-.72f*u*u*(u<0?1:.55f));
     return shell(1.03f*u,edge(u,1)+(b-.35f)*2*thick+.0004f*wing,.0006f+.0007f*f.lash*b);
   });
 }
 void mouth(const Bust& o,const Features& f,const Gaze& gaze,float skin){
   auto place=[&](float x,float y,float lift){return o.point(x,y,frontAt(f,x,y)+lift);};
   auto parting=[&](float u){return -.0364f+.0011f*u*u*gaze.smile+.0005f*u*gaze.smile-.0004f*bell(u/.16f)+.0004f*bell((fabsf(u)-.3f)/.18f);};
   const float half=.0139f+.0011f*gaze.smile;
   for(int k:{1,-1}){
     m.seed=k>0?.44f*skin:.93f*skin;
     sheet(18,3,LIP,[&](float a,float b){
       float u=2*a-1,taper=powf(1-u*u*.94f,.62f);
       float bow=k>0?1-.24f*bell(u/.13f)+.1f*bell((fabsf(u)-.27f)/.17f):1.13f;
       float high=.0040f*f.lips*bow*taper;
       float swell=(k>0?.0013f:.0019f)*sqrtf(f.lips)*sinf(PI*mix(.12f,1.f,b))*taper;
       return place(half*u,parting(u)+k*high*b,.0003f+swell-.0008f*u*u);
     });
   }
   m.seed=.006f;
   sheet(16,2,LIP,[&](float a,float b){
     float u=1.05f*(2*a-1);
     return place(half*u,parting(u)+(b-.5f)*.00125f*(1-.4f*u*u),.0008f-.0007f*u*u);
   });
 }
 void ear(const Bust& o,const Features& f,float k,float skin){
   const float x=halfWidth(f,-.006f)-.0012f;
   auto at=[&](float out,float y,float z){return o.point(k*(x+out),y,-.0055f+z);};
   m.seed=skin;
   loft<10>(5,SKIN,[&](int j,float,float s,float c){
     float a=1.2f*(.4f*j-1),r=cosf(a);
     return at(.0012f+.0021f*c*r+.0022f*sat(sinf(a)),-.0072f+.0158f*sinf(a),-.0022f+.0086f*s*r);
   });
   sheet(15,4,SKIN,[&](float a,float b){
     float turn=mix(-.75f,4.35f,a),w=2*PI*b;
     float lobe=ease(3.2f,4.2f,turn),r=.0017f+.0011f*lobe;
     float y=-.0052f+.0136f*cosf(turn)-.0032f*lobe,z=.0012f-.0101f*sinf(turn)*(1-.35f*lobe);
     return at(.0058f+r*cosf(w)+.0020f*sinf(turn),y+r*sinf(w)*cosf(turn),z-r*sinf(w)*sinf(turn));
   });
 }
 void brow(const Bust& o,const Features& f,float k,float raise,float hair){
   m.seed=.42f*hair;
   for(int n=0;n<9;n++){
     float a=n/8.f,x=mix(.0062f,.0258f,a);
     float y=.0104f+.0031f*sinf(2.35f*a)*mix(1.f,1.25f,raise)-.0012f*(1-a)+.0014f*raise;
     float lean=mix(1.15f,.12f,sqrtf(a)),length=.0062f*(1-.28f*a),wide=.00135f*f.brow*(1-.62f*a*a);
     sheet(3,2,HAIR,[&](float u,float w){
       float px=x+length*u*cosf(lean)-.0014f,py=y+length*u*sinf(lean)*.62f+(w-.5f)*2*wide*(1-.72f*u*u);
       return o.point(k*px,py,frontAt(f,px,py)+.0005f+.0007f*sinf(PI*u)*(1-fabsf(2*w-1)));
     });
   }
 }

 struct Comb {
   int locks,joints;
   float part,length,crown,lift,weight,curl,width,volume,back,sweep;
 };
 static Comb comb(Hairdo hair){
   switch(hair){
   case QUIFF:return {460,7,-.014f,.019f,.044f,.30f,.30f,.34f,.0076f,.115f,.85f,.52f};
   case BOB:return {560,12,.013f,.100f,.122f,.30f,.42f,.26f,.0088f,.150f,.34f,1.f};
   case CROP:return {330,4,.012f,.016f,.021f,.22f,.10f,.10f,.0044f,.030f,.7f,.6f};
   case BUN:return {330,8,.010f,.062f,.075f,.10f,-.02f,.05f,.0052f,.055f,1.f,.12f};
   case PONYTAIL:return {330,8,.0f,.068f,.082f,.10f,-.06f,.05f,.0052f,.055f,1.f,.10f};
   case LOOSE:return {560,14,.004f,.168f,.186f,.28f,.48f,.32f,.0090f,.140f,.55f,.9f};
   default:return {190,3,.0f,.008f,.010f,.12f,.08f,.06f,.0043f,.018f,.7f,.4f};
   }
 }
 static float hairline(float azimuth){
   float a=fabsf(azimuth);
   return .665f+.05f*bell((a-.23f)/.2f)-.035f*bell((a-.62f)/.2f)-.86f*ease(.86f,1.22f,a)
             +.33f*ease(1.27f,1.47f,a)-.90f*ease(1.86f,2.2f,a);
 }
 void tresses(const Bust& o,const Features& f,U identity,float hair,V drift){
   const Comb h=comb(f.hair);
   const V centre=v(0,.008f,-.0055f),radii=v(.0447f*f.breadth,.0556f,.0612f),shrink=v(1/radii.x,1/radii.y,1/radii.z);
   auto span=[](V q){return powf(powf(fabsf(q.x),2.6f)+powf(fabsf(q.y),2.6f)+powf(fabsf(q.z),2.6f),1/2.6f);};
   auto scalp=[&](float azimuth,float elevation,float raise){
     V d=v(sinf(azimuth)*cosf(elevation),sinf(elevation),cosf(azimuth)*cosf(elevation));
     return centre+d*radii*((1+raise)/span(d));
   };
   auto place=[&](V p){return o.point(p.x,p.y,p.z);};
   m.seed=hair;
   loft<30>(9,HAIR,[&](int j,float phi,float,float){
     float a=phi>PI?phi-2*PI:phi;
     return place(scalp(a,mix(hairline(a)+.02f,1.5f,j/9.f),.008f+.022f*ease(0,2,float(j))));
   },false);
   for(int n=0;n<h.locks;n++){
     const U key=hash32(identity*131+U(n));
     const float dice=rnd(key),tone=rnd(key+1),odd=rnd(key+2)-.5f;
     float azimuth,elevation;
     if(n%5==0){
       azimuth=mix(-2.9f,2.9f,(n+.5f)/h.locks);
       elevation=hairline(azimuth)+.05f*dice;
     }else{
       azimuth=remainderf(n*2.399963f,2*PI);
       elevation=asinf(1-1.62f*(n+.5f)/h.locks);
       if(elevation<hairline(azimuth))elevation=mix(hairline(azimuth),1.25f,dice*dice);
     }
     if(elevation>f.covered)continue;
     const float high=ease(.1f,.95f,elevation)*ease(1.75f,.8f,fabsf(azimuth));
     const float side=azimuth*radii.x*cosf(elevation)<h.part&&fabsf(azimuth)<PI?-1.f:1.f;
     const float fringe=ease(1.f,.35f,fabsf(azimuth))*ease(1.05f,.62f,elevation);
     const float length=mix(h.length,h.crown,high)*(.76f+.38f*dice);
     const float layer=h.volume*(.35f+.65f*tone)*mix(.42f,1.f,high)*(h.length>.05f?1:ease(-.5f,.3f,elevation));
     V at=scalp(azimuth,elevation,.004f);
     V outward=unit((at-centre)*shrink*shrink);
     const bool hanging=f.hair==BOB||f.hair==LOOSE;
     V flow=hanging?v(side*h.sweep*(.25f+.75f*high)+.25f*odd,.1f*odd-1.5f*(1-high),-h.back*(.3f+.7f*high)):v(side*h.sweep,.1f*odd,-h.back);
     if(f.hair==BUN||f.hair==PONYTAIL)flow=unit(v(0,f.hair==PONYTAIL?.012f:-.014f,-.066f)-at);
     if(f.hair==QUIFF)flow=v(mix(.35f*side,.85f+.4f*odd,high),-.8f*(1-high),-.75f+1.05f*fringe*dice);
     if(f.hair==CROP||f.hair==SHORN)flow=v(.4f*side+.5f*odd,-.8f*(1-high),mix(-.8f,.55f,fringe));
     flow=unit(flow-outward*dot(flow,outward))+outward*(h.lift*(hanging?.08f+1.2f*high:.4f+.9f*high)*(.7f+.6f*dice));
     std::array<V,16> path;
     path[0]=at;
     V heading=unit(flow);
     const float stride=length/h.joints;
     for(int i=1;i<=h.joints;i++){
       float u=float(i)/h.joints;
       V bent=heading+v(0,-h.weight*(.5f+u),0)*(stride/.012f)
             +v(cosf(2.6f*azimuth+11*u+6*dice),.3f*odd,sinf(2.1f*azimuth+9*u+5*tone))*(h.curl*.55f*u);
       heading=unit(bent);
       V next=path[i-1]+heading*stride;
       V q=(next-centre)*shrink;
       float reach=span(q),keep=1+layer*(h.length>.05f?ease(0,.3f,u):sinf(PI*fminf(1,u*1.2f)*.5f));
       if(reach<keep)next=centre+q*(keep/reach)*radii;
       if(h.length>.09f){
         float curtain=(.0455f+.010f*tone)*ease(.036f,.004f,next.y)*ease(-.020f,.012f,next.z);
         if(fabsf(next.x)<curtain)next.x=copysignf(curtain,next.x);
       }
       heading=unit(next-path[i-1]);
       path[i]=next;
     }
     for(int i=1;i<=h.joints;i++){
       float u=float(i)/h.joints;
       path[i]=path[i]+drift*(u*u*length);
     }
     const float wide=h.width*(.62f+.72f*tone)*(high>.5f?1:.86f);
     m.seed=hair;
     sheet(h.joints,2,HAIR,[&](float u,float w){
       int i=int(u*h.joints+.5f);
       V axis=unit(path[i<h.joints?i+1:i]-path[i?i-1:0]);
       V normal=unit((path[i]-centre)*shrink*shrink);
       V across=unit(cross(axis,normal)+v(0,.0001f,0));
       float body=(.48f+.52f*sinf(PI*fminf(1,.18f+.85f*u)))*(1-(h.length>.09f?.55f:.8f)*u*u*u);
       return place(path[i]+across*((w-.5f)*wide*body)+normal*(.0011f*(1-fabsf(2*w-1))+.0004f*odd*(2*w-1)));
     });
   }
   if(f.hair==BUN||f.hair==PONYTAIL){
     V knot=f.hair==PONYTAIL?v(0,.014f,-.079f):v(0,-.016f,-.076f);
     if(f.hair==BUN)for(int n=0;n<5;n++){
       float turn=1.257f*n+.4f;
       sheet(12,5,HAIR,[&](float u,float w){
         float a=turn+4.4f*u,b=2*PI*w,r=.0135f*(1-.25f*u),thick=.0088f*sinf(PI*(.12f+.8f*u));
         return place(knot+v((r+thick*cosf(b))*cosf(a),(r+thick*cosf(b))*sinf(a),thick*sinf(b)-.004f-.009f*u));
       });
     }else{
       m.seed=.103f;
       oval<14>(place(knot),o.side*.0118f,o.up*.0125f,o.front*.0085f,BOOT,4);
       m.seed=hair;
       for(int n=0;n<18;n++){
         float a=2.4f*n,r=.0095f*sqrtf((n+.5f)/18),l=.094f+.026f*rnd(identity+n);
         sheet(9,2,HAIR,[&](float u,float w){
           float spread=1+1.5f*sinf(PI*u)*(1-.45f*u);
           V p=knot+v(r*spread*cosf(a),r*spread*sinf(a)-l*u*u*.55f-l*.45f*u,-.0045f-.031f*sinf(1.9f*u)+.004f*sinf(a+5*u));
           return place(p+drift*(u*u*l)+v((w-.5f)*.0135f*(1-.75f*u*u),0,-.0012f*(1-fabsf(2*w-1))));
         });
       }
     }
   }
 }

 void bust(V eye,const Gaze& gaze,const Features& f,float skin,float hair,U identity,bool close,V drift=v(0,0,0)){
   V side=v(cosf(gaze.yaw),0,-sinf(gaze.yaw));
   V front=v(sinf(gaze.yaw)*cosf(gaze.pitch),sinf(gaze.pitch),cosf(gaze.yaw)*cosf(gaze.pitch));
   const Bust o{eye,side,cross(front,side),front};
   const size_t start=m.faces.size();
   const float slot=float(m.portraits.size());
   m.portraits.push_back({{world(eye),rotate(front),rotate(side),rotate(o.up)},height,skin,hair,f.stubble,identity});
   m.seed=skin;
   auto sculpt=[&](float y,float phi){
     float a=phi>PI?phi-2*PI:phi;
     a-=.53f*sinf(a);
     float s=sinf(a),c=cosf(a),across=copysignf(powf(fabsf(s),.9f),s);
     float x=halfWidth(f,y)*across;
     if(c<0)return o.point(x,y,mix(-nape(y),midline(y),.5f+.5f*c));
     return o.point(x,y,frontAt(f,x,y));
   };
   auto level=[](float u){return mix(-.061f,.062f,u)-.0062f*sinf(2*PI*u)*(1-.3f*u);};
   if(close)loft<64>(58,SKIN,[&](int j,float phi,float,float){return sculpt(level(j/58.f),phi);});
   else loft<40>(36,SKIN,[&](int j,float phi,float,float){return sculpt(level(j/36.f),phi);});
   for(int hand:{-1,1}){
     const float k=float(hand);
     m.seed=.012f;
     oval<8>(o.point(k*.0043f,-.0263f,frontAt(f,k*.0043f,-.0236f)-.0024f),side*.0021f,o.up*.0012f,front*.0027f,BOOT,4);
     ear(o,f,k,skin);
     const V globe=o.point(k*.0171f,.0005f,.042f),tangent=side-front*(k*.215f);
     m.seed=.73f;
     oval<14>(globe,tangent*.0102f,o.up*.0074f,front*.0072f,SCLERA,8);
     const V look=tangent*gaze.glance+o.up*gaze.elevation;
     m.seed=hair;
     oval<12>(globe+front*(.0061f-.0020f*gaze.blink)+look*.0027f,tangent*.0042f,o.up*.0043f,front*.0018f,IRIS,5);
     lids(o,f,gaze,globe,tangent,k,.92f*skin,hair);
     brow(o,f,k,sat(gaze.smile*(.75f+.25f*k)),hair);
     if(f.hair==BUN||f.hair==PONYTAIL)
       oval<8>(o.point(k*(halfWidth(f,-.006f)+.0035f),-.0275f,-.004f),side*.0022f,o.up*.0046f,front*.0022f,BRONZE,4);
   }
   mouth(o,f,gaze,skin);
   if(hair<2)tresses(o,f,identity,hair,v(dot(drift,side),dot(drift,o.up),dot(drift,front)));
   for(size_t i=start;i<m.faces.size();i++){
     Face& face=m.faces[i];
     if(face.mat==SKIN||face.mat==HAIR){
       face.mat=face.mat==SKIN?COMPLEXION:TRESS;
       face.seed=slot;
     }
   }
 }
 void face(V eye,float yaw,float incline,float skin,float hair,int style,float blink,
           float glance,float elevation,float character,U identity,bool lead,float reaction){
   bust(eye,{yaw,incline,blink,glance,elevation,reaction},features(character,style,identity,lead),skin,hair,identity,lead);
 }
};
}
