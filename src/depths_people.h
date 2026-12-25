#pragma once
#include "../camera/depths.h"
#include "depths_cloth.h"
#include "depths_tailor.h"
#include "depths_kit.h"
#include "patrol.h"
#include <future>
#include <map>

namespace depths {
inline float clamped(float x,float reach){return fmaxf(-reach,fminf(reach,x));}
struct Look{
 float skin=.4f,hair=.6f;
 float age=.5f;
 int strands=0;
};
inline float bump(float x,float wide){float q=x/wide;return expf(-q*q);}
inline float turns(float x){return x-floorf(x);}
inline float pleat(float x){return sqrtf(fabsf(sinf(x))+.015f);}
inline float rumple(float x){return 1-sqrtf(fabsf(sinf(x))+.03f)-.24f;}
inline float torn(float phi,int teeth,float key){
 float at=phi/(2*PI)*teeth,cell=floorf(at),q=at-cell;
 auto tip=[&](float c){return rnd(U(int(c)%teeth)*7919u+U(int(key*97)));};
 float slit=tip(cell+31)>.45f?tip(cell+67)*sat(1-fabsf(q-.5f)*4.5f):0;
 return .55f*mix(tip(cell),tip(cell+1),q)+.9f*slit;
}
inline V along(V a,V b,V c,float u,float soft=.16f){
 float q=2*u-1;
 if(fabsf(q)>=soft)return q<0?mix(a,b,1+q):mix(b,c,q);
 float w=.5f+.5f*q/soft;
 V p=mix(b,a,soft),r=mix(b,c,soft);
 return mix(mix(p,b,w),mix(b,r,w),w);
}
struct Outfit{std::vector<Piece> pieces;};
inline Pose bindPose(U id){
 if(id>=folk::stranger)return posted(int(id-folk::stranger),105);
 Pose a=id==folk::hearth?hunched(105):id==folk::mother||id==folk::sibling?crouched(id,105):standing(id,105);
 if(id==folk::threshold){a.hand[0]=v(-.06f,.63f,.12f);a.hand[1]=v(.022f,.665f,.105f);}
 if(id==folk::child)for(int k:{0,1})a.hand[k]=v((k?1:-1)*.12f,.92f,.33f);
 if(id==folk::wanderer){stoop(a,1);a.hand[1]=v(.15f,a.pelvis.y+.09f,.12f);}
 return a;
}
inline const Outfit& wornBy(U id);
struct Soul : wardrobe::Form{
 U id;float t;
 Soul(Mesh& dst,V p,float tall,float yaw,U key,float seconds)
 :wardrobe::Form{{dst,p,tall,cosf(yaw),sinf(yaw)}},id(key),t(seconds){}
 float trait(int k)const{return rnd(id*97u+U(k)*31u);}
 V local(V p)const{V q=(p-root)*(1/height);return v(cs*q.x-sn*q.z,q.y,sn*q.x+cs*q.z);}

 template<int N,class Path,class Size>
 void hose(int rows,U mat,V beside,Path path,Size size,bool closed=true){
   loft<N>(rows,mat,[&](int j,float phi,float s,float c){
     float u=float(j)/rows,e=.4f/rows;
     V axis=unit(path(fminf(1,u+e))-path(fmaxf(0,u-e)));
     V back=unit(cross(beside,axis)),across=cross(axis,back);
     V r=size(u,phi);
     return path(u)+across*(s*r.x)+back*(c*r.y);
   },closed);
 }
 template<class P>
 void sheet(int across,int down,U mat,P p){
   auto normal=[&](float a,float b){
     constexpr float e=.02f;
     return rotate(unit(cross(p(fminf(1,a+e),b)-p(fmaxf(0,a-e),b),p(a,fminf(1,b+e))-p(a,fmaxf(0,b-e)))));
   };
   for(int j=0;j<down;j++)for(int i=0;i<across;i++){
     float a=float(i)/across,b=float(i+1)/across,c=float(j)/down,d=float(j+1)/down;
     V q[4]={world(p(a,c)),world(p(b,c)),world(p(b,d)),world(p(a,d))};
     V n[4]={normal(a,c),normal(b,c),normal(b,d),normal(a,d)};
     m.smoothTri(q[0],q[1],q[2],mat,n[0],n[1],n[2]);
     m.smoothTri(q[2],q[3],q[0],mat,n[2],n[3],n[0]);
   }
 }
 void strand(V a,V b,V sag,float r,float end){
   hose<3>(3,DEEP_RAG,unit(v(.3f,.2f,1)),[&](float u){return mix(a,b,u)+sag*(4*u*(1-u));},
     [&](float u,float){float w=mix(r,end,u*u);return v(w,w,0);});
 }

 void wear(const Weave& w,float dye,const Trim& trim){
   const int n=w.columns(),rows=w.down;
   std::vector<V> p(w.at.size()),facing(p.size());
   V core=rgb(0);
   for(V q:w.at)core=core+q/float(w.at.size());
   for(int i=0;i<n;i++){
     float s=float(i)/w.across,cut=trim.ragged*torn(2*PI*s,trim.teeth,trim.key);
     for(int j=0;j<=rows;j++){
       float u=float(j)/rows,fall=u*u;
       V q=cut>0?w.sample(s,u*(1-cut*ease(.2f,1,u))):w.at[w.id(j,i)];
       V out=unit(v(q.x-core.x,0,q.z-core.z));
       float swirl=sinf(2*PI*s*2+trim.key+3*u)+.6f*sinf(2*PI*s*3-5*u+2*trim.key);
       float crease=rumple(PI*trim.folds*s+1.1f*swirl+2.6f*u)+.6f*rumple(PI*(trim.folds-4)*s-1.7f*swirl-6.5f*u+trim.key);
       p[w.id(j,i)]=q+out*(trim.fold*ease(0,.35f,u)*crease+trim.wind*fall*(sinf(1.9f*t+7*s+trim.key)+.4f*sinf(4.3f*t+15*s+4*u)));
     }
   }
   auto at=[&](int j,int i){return p[w.id(std::clamp(j,0,rows),i)];};
   for(int j=0;j<=rows;j++)for(int i=0;i<n;i++)facing[w.id(j,i)]=rotate(unit(cross(at(j+1,i)-at(j-1,i),at(j,i+1)-at(j,i-1))));
   for(V& q:p)q=world(q);
   m.seed=dye;
   auto quad=[&](int a,int b,int c,int d){
     creased(p[a],p[b],p[c],DEEP_RAG,facing[a],facing[b],facing[c]);
     creased(p[c],p[d],p[a],DEEP_RAG,facing[c],facing[d],facing[a]);
   };
   for(int j=0;j<rows;j++)for(int i=0;i<w.across;i++)quad(w.id(j,i),w.id(j,i+1),w.id(j+1,i+1),w.id(j+1,i));
   auto lip=[&](int a,int b,int c,int d){
     float th=trim.thick*height;
     V a1=p[a]-facing[a]*th,b1=p[b]-facing[b]*th,c1=p[c]-facing[c]*th,d1=p[d]-facing[d]*th;
     m.quad(p[a],p[b],b1,a1,DEEP_RAG);m.quad(a1,b1,c1,d1,DEEP_RAG);
   };
   if(trim.thick<=0)return;
   for(int i=0;i<w.across;i++)lip(w.id(rows,i),w.id(rows,i+1),w.id(rows-1,i+1),w.id(rows-1,i));
   if(trim.edges&&!w.ring)for(int j=0;j<rows;j++){
     lip(w.id(j,0),w.id(j+1,0),w.id(j+1,1),w.id(j,1));
     lip(w.id(j,w.across),w.id(j+1,w.across),w.id(j+1,w.across-1),w.id(j,w.across-1));
   }
 }
 void satchel(const Gaze& f,float w,float h,float deep,float dye,int rows=7,U mat=DEEP_RAG){
   m.seed=dye;
   auto bag=[&](float low,float high,float swell){
     loft<12>(rows,mat,[&](int j,float phi,float s,float c){
       float u=float(j)/rows,q=2*u-1,edge=sqrtf(sat(1-.55f*q*q*q*q)),pinch=fmaxf(fabsf(s),fabsf(c)),square=mix(1.f,1/pinch,.72f);
       return f.at(s*square*w*edge*swell,mix(low,high,u)*h,c*square*deep*edge*swell*(1+.16f*(1-u))+.004f*sinf(3*phi+5*u+dye*7));
     });
   };
   bag(-1,.8f,1);
   m.seed=dye+.12f;bag(.1f,1.02f,1.1f);
   m.box(world(f.at(0,.12f*h,deep*1.16f)),v(.016f,.022f,.01f)*height,DEEP_IRON);
 }
 void curved(const Gaze& f,float w,float h,float bulge,float taper,float dye,U mat=DEEP_ARMOUR,int across=8,int down=5){
   constexpr float thick=.007f;
   auto at=[&](float a,float b,float lift){
     float x=2*a-1,y=2*b-1,trim=1-.1f*x*x*x*x,narrow=mix(taper,1.f,b);
     return f.at(w*x*narrow*(1-.06f*y*y*y*y),h*y*trim,lift-bulge*x*x-.22f*bulge*y*y);
   };
   m.seed=dye;
   sheet(across,down,mat,[&](float a,float b){return at(a,b,thick);});
   auto rim=[&](V a,V b,V c,V d){m.quad(world(a),world(b),world(c),world(d),mat);};
   for(int i=0;i<across;i++)for(float b:{0.f,1.f}){float x=float(i)/across,y=float(i+1)/across;rim(at(x,b,thick),at(y,b,thick),at(y,b,0),at(x,b,0));}
   for(int j=0;j<down;j++)for(float a:{0.f,1.f}){float x=float(j)/down,y=float(j+1)/down;rim(at(a,x,thick),at(a,y,thick),at(a,y,0),at(a,x,0));}
 }
 void pipe(V a,V b,float r,float q,U mat,int n=12){m.tube(world(a),world(b),r*height,q*height,mat,n);}
 template<class Path> void ribbed(Path path,float r,int rings){
   V last=path(0);
   for(int k=1;k<=2*rings;k++){V p=path(k/(2.f*rings));float w=k%2?r:.78f*r;pipe(last,p,w,w,DEEP_SUIT,8);last=p;}
 }
 void muzzle(const Gaze& g,float dye,bool lenses){
   m.seed=dye;
   loft<18>(6,DEEP_SUIT,[&](int j,float,float s,float c){
     constexpr float out[]={.03f,.052f,.064f,.071f,.078f,.082f,.083f},wide[]={.043f,.04f,.035f,.029f,.025f,.021f,.012f};
     return g.at(s*wide[j],-.031f-.05f*(out[j]-.05f)+c*wide[j]*.86f,out[j]);
   });
   m.seed=.5f;
   for(int s:{-1,1}){
     V from=g.at(s*.024f,-.036f,.056f),way=unit(g.right*(s*.8f)+g.front*.62f-g.up*.22f);
     pipe(from,from+way*.02f,.017f,.019f,DEEP_ARMOUR,14);
     pipe(from+way*.02f,from+way*.044f,.0225f,.0225f,DEEP_IRON,16);
     pipe(from+way*.044f,from+way*.05f,.0225f,.016f,DEEP_ARMOUR,16);
     m.seed=leatherSeed+.2f;
     hose<5>(8,DEEP_RAG,g.up,[&](float u){float a=mix(.75f,2.6f,u);return g.at(s*.053f*sinf(a),mix(-.026f,.012f,u),.058f*cosf(a)-.004f);},[&](float,float){return v(.0062f,.0022f,0);});
     m.seed=.5f;
     if(!lenses)continue;
     V o=g.at(s*.0195f,.002f,.052f),out=unit(g.front+g.right*(s*.34f)-g.up*.05f);
     pipe(o-out*.014f,o+out*.005f,.0185f,.0175f,DEEP_ARMOUR,16);
     pipe(o+out*.004f,o+out*.006f,.0145f,.0145f,DEEP_VISOR,16);
   }
 }
 static Gaze mount(V o,V up,V front){front=unit(front);V right=unit(cross(up,front));return {o,right,cross(front,right),front};}
 template<class Bend> std::vector<Weave> dress(const Joints& j,const Flesh& flesh,Bend bend){
   std::vector<Weave> worn;
   const auto now=boned(j);
   for(const Piece& p:wornBy(id).pieces){
     Weave w=p.cloth.worn(chosen(now,p.tied));
     const bool hood=p.tied[0]==10,lap=p.tied.size()==6;
     for(int r=0;r<=w.down;r++)for(int i=0;i<w.columns();i++){
       V& q=w.at[w.id(r,i)];
       if(lap)bend(q,float(r)/w.down);
       if(hood)drape::outside(q,flesh.head,.004f);
       if(lap)drape::outside(q,flesh.legs,.008f,drape::yielding);
     }
     wear(w,p.dye,p.trim);
     worn.push_back(std::move(w));
   }
   return worn;
 }
 std::vector<Weave> dress(const Joints& j,const Flesh& flesh){return dress(j,flesh,[](V&,float){});}
 void sash(const Weave& w,float row,float r,float dye,int turns=2){
   V core=rgb(0);
   for(int i=0;i<w.columns();i++)core=core+w.sample(float(i)/w.across,row)/float(w.columns());
   auto on=[&](float s,float u,float lift){V p=w.sample(s,u);return p+unit(v(p.x-core.x,0,p.z-core.z))*lift;};
   m.seed=dye;
   for(int k=0;k<turns;k++){
     auto path=[&](float u){return on(u,row+(k-.5f*turns)*.024f+.01f*sinf(2*PI*u+2.1f*k+dye*9),.5f*r);};
     hose<6>(34,DEEP_RAG,Y,path,[&](float,float){return v(r,1.35f*r,0);});
     if(!w.ring)hose<6>(4,DEEP_RAG,Y,[&](float u){return mix(path(1),path(0),u)-Y*(.006f*sinf(PI*u));},[&](float,float){return v(r,1.35f*r,0);});
   }
   V knot=w.ring?on(.04f,row,r):mix(w.sample(0,row),w.sample(1,row),.35f);
   oval<8>(knot,X*(1.9f*r),Y*(2.1f*r),Z*(1.7f*r),DEEP_RAG,5);
   for(int k:{0,1})hose<6>(6,DEEP_RAG,Z,[&](float u){return knot+v((k?.02f:-.012f)*u+.004f*sinf(1.3f*t+k+3*u),-(.075f+.03f*k)*u,.012f*sqrtf(u));},[&](float u,float){return v(r*(1+.5f*(u>.9f)),r,0);});
 }
 void strap(const Flesh& flesh,V low,V high,V front,float gap,float dye,float wide=.011f){
   m.seed=dye;
   const V mid=mix(low,high,.5f),half=(high-low)*.5f;
   hose<6>(32,DEEP_RAG,Y,[&](float u){
     float a=2*PI*u;V p=mid+half*cosf(a)+front*(.07f*sinf(a));
     drape::outside(p,flesh.trunk,gap);return p;
   },[&](float,float){return v(.0028f,wide,0);});
 }
 void goggles(const Gaze& g,const Weave& hood){
   m.seed=.5f;
   for(int s:{-1,1}){
     V o=g.at(s*.0235f,.064f,.056f),way=unit(g.front*.78f+g.up*.6f+g.right*(.18f*s));
     pipe(o-way*.012f,o+way*.012f,.0215f,.0225f,DEEP_ARMOUR,16);
     pipe(o+way*.012f,o+way*.0145f,.0225f,.019f,DEEP_IRON,16);
     pipe(o+way*.0125f,o+way*.0135f,.0175f,.0175f,DEEP_VISOR,16);
   }
   V bridge=g.at(0,.066f,.064f);
   pipe(bridge-g.right*.006f,bridge+g.right*.006f,.005f,.005f,DEEP_IRON,8);
   m.seed=leatherSeed+.2f;
   hose<5>(24,DEEP_RAG,g.up,[&](float u){
     float q=2*u-1;V p=hood.sample(q<0?.14f:.86f,.04f+.96f*(1-fabsf(q)));
     return p+unit(p-g.o)*.003f;
   },[&](float,float){return v(.003f,.009f,0);});
 }
 void veil(const Gaze& g,float dye){
   m.seed=dye;
   sheet(22,9,DEEP_RAG,[&](float a,float b){
     float q=mix(1.75f,-1.75f,a),y=mix(-.078f,-.006f,b),mid=expf(-q*q*2.2f);
     float fold=.0022f*(pleat(7*b+2.2f*fabsf(q)+dye*9)-.7f)*(1-.5f*mid);
     float fore=mix(.05f,.0635f,ease(0,.5f,b))+.0105f*mid*ease(.25f,.85f,b);
     return g.at(sinf(q)*(.047f+fold+.004f*(1-b)),y+.012f*(1-mid)*ease(.5f,1,b),cosf(q)*(fore+fold)-.002f);
   });
 }
 template<int N=32,int rows=26> void face(const Gaze& g,const Look& k,float blink,V eyes){
   struct Row{float h,x,fore,rear;};
   constexpr Row skull[]={{-.066f,.010f,.043f,-.030f},{-.060f,.021f,.052f,-.012f},{-.050f,.029f,.053f,.010f},{-.037f,.0345f,.0525f,.032f},
     {-.024f,.0385f,.053f,.047f},{-.012f,.0415f,.051f,.057f},{0,.043f,.047f,.063f},{.012f,.0435f,.0525f,.066f},
     {.028f,.0445f,.0525f,.066f},{.045f,.041f,.045f,.058f},{.058f,.030f,.030f,.042f},{.066f,.010f,.007f,.018f}};
   constexpr int last=sizeof(skull)/sizeof(skull[0])-1;
   float old=k.age;
   m.seed=k.skin;
   loft<N>(rows,DEEP_FLESH,[&](int j,float phi,float,float){
     phi-=.52f*sinf(phi);
     float s=sinf(phi),c=cosf(phi),q=mix(0.f,float(last),float(j)/rows);
     int i=std::min(last-1,int(q));float w=q-i;
     auto spline=[&](float Row::*f){
       float a=skull[std::max(0,i-1)].*f,b=skull[i].*f,d=skull[i+1].*f,e=skull[std::min(last,i+2)].*f;
       return b+.5f*w*(d-a+w*(2*a-5*b+4*d-e+w*(3*(b-d)+e-a)));
     };
     float y=spline(&Row::h),wide=spline(&Row::x),fore=spline(&Row::fore),rear=spline(&Row::rear);
     float x=wide*s,ax=fabsf(x),front=ease(.05f,.5f,c);
     float z=mix(-rear,fore,.5f+.5f*c)+.01f*sat(c)*(1-c);
     float ridge=y>.004f?ease(.013f,.004f,y)*.004f:y>-.019f?mix(.018f,.004f,ease(-.019f,.004f,y))+.0022f*bump(y+.007f,.005f):.018f*ease(-.0285f,-.0205f,y);
     float nose=ridge*bump(x,mix(.0082f,.0056f,ease(-.02f,.002f,y)))+.0055f*bump(ax-.0082f,.0042f)*bump(y+.0225f,.0048f);
     float socket=bump(ax-.0178f,.0098f)*bump(y+.0005f,.0085f);
     float brow=bump(y-.0125f,.0052f)*bump(ax-.0165f,.0145f);
     float cheek=bump(ax-.0305f,.0095f)*bump(y+.0145f,.0078f);
     float hollow=bump(ax-.0305f,.0105f)*bump(y+.0365f,.0125f);
     float smile=bump(ax-(.0105f+.42f*(-.022f-y)),.0036f)*ease(-.049f,-.043f,y)*ease(-.019f,-.025f,y);
     float mouth=bump(y+.0382f+.10f*ax,.0028f)*ease(.018f,.012f,ax);
     float lips=bump(ax,.0105f)*(bump(y+.0335f,.0034f)*mix(1.f,-.5f,old)+bump(y+.0435f,.0036f));
     float chin=bump(ax,.0125f)*bump(y+.0575f,.0078f);
     float bag=bump(ax-.0175f,.0085f)*bump(y+.0118f,.0036f);
     float temple=bump(ax-.041f,.009f)*bump(y-.016f,.013f);
     float lines=old*.0011f*sinf(820*y+30*ax)*ease(.02f,.026f,y)*ease(.05f,.04f,y);
     float push=front*(nose-mix(.0065f,.0115f,old)*socket+mix(.0025f,.0062f,old)*brow+mix(.002f,.0058f,old)*cheek-mix(.0005f,.0088f,old)*hollow
       -mix(.0008f,.0036f,old)*smile-.0046f*mouth+.0022f*lips+mix(.002f,.0058f,old)*chin+old*.0026f*bag+lines)-old*.004f*temple;
     return g.at(x+.35f*s*(push-nose*front),y,z+push);
   });
   for(int side:{-1,1}){
     V o=g.at(side*.0178f,.0002f,.0394f);
     V look=unit(eyes-o),across=unit(cross(g.up,look)),lift=cross(look,across);
     float size=len(g.up);
     m.seed=eyeWhite;
     oval<14>(o,across*(.0082f*size),lift*(.0082f*size),look*(.0082f*size),DEEP_FLESH,9);
     m.seed=irisSeed;
     loft<12>(2,DEEP_FLESH,[&](int j,float,float s,float c){
       float r=(j==0?.0041f:j==1?.0022f:.0001f)*size,h=(j==0?.0073f:j==1?.0081f:.0084f)*size;
       return o+look*h+across*(s*r)+lift*(c*r);
     });
     m.seed=k.skin*.8f;
     for(int lid:{-1,1}){
       float shut=lid>0?mix(.0053f,.001f,blink)-.0009f*old:-.0056f;
       oval<14>(o+g.up*(shut+lid*.0034f)+g.front*.0016f,g.right*.0122f,g.up*.0062f,g.front*.0092f,DEEP_FLESH,7);
     }
     m.seed=k.skin;
     oval<12>(g.at(side*.0435f,-.006f,-.008f),g.right*.0055f,g.up*.0185f,g.front*.0105f,DEEP_FLESH,6);
   }
 }
 void whiskers(const Gaze& g,const Look& k){
   m.seed=hairSeed+.24f;
   hose<16>(7,DEEP_RAG,g.right,[&](float u){return g.at(0,-.045f-.026f*u,.034f+.012f*u);},
     [&](float u,float phi){float w=sqrtf(sat(1-u*u))*(1+.3f*(pleat(4*phi+5*u)-.7f));return v(.032f*w,.0175f*w+.0008f,0);});
   for(int i=0;i<k.strands;i++){
     float a=2*rnd(i+3100)-1,b=rnd(i+3300),c=rnd(i+3500);
     m.seed=hairSeed+.12f+.5f*c*c*c;
     bool lip=i%5==0;
     float jaw=sqrtf(1-.75f*a*a);
     V from=lip?g.at(.015f*a,-.030f,.0545f-.006f*a*a):g.at(.036f*a,-.034f-.032f*b*jaw+.014f*a*a,mix(.02f,.052f,jaw));
     float length=lip?.012f+.012f*b:(.01f+.036f*c*c*b+.016f*b)*(.6f+.4f*jaw);
     V down=unit(g.up*-.5f-Y*.5f+g.front*(.1f+.4f*b)+g.right*(.3f*a+.8f*(rnd(i+3700)-.5f)));
     strand(from,from+down*length+v(.002f*sinf(1.9f*t+i),0,.002f*sinf(1.4f*t+2*i)),g.front*(.004f+.006f*b)+g.right*(.006f*a+.01f*(c-.5f)),.0014f,.0002f);
   }
 }
 void brows(const Gaze& g,float dye){
   for(int side:{-1,1}){
     m.seed=dye;
     hose<6>(6,DEEP_RAG,g.up,[&](float u){return g.at(side*mix(.0065f,.031f,u),.0128f+.0042f*sinf(PI*u)-.004f*u*u,mix(.0565f,.0445f,u*u));},
       [&](float u,float phi){float w=.0024f*(1-.7f*u*u)*(1+.4f*sinf(3*phi+19*u));return v(w,w*.7f,0);});
   }
 }
 void locks(const Gaze& g,const Look& k,int many,float length,float fit=1){
   m.seed=hairSeed+k.hair;
   loft<28>(10,DEEP_RAG,[&](int j,float phi,float s,float c){
     float e=mix(-.45f+.8f*ease(.1f,.75f,c),1.48f,j/10.f),w=cosf(e);
     float rough=1.02f*fit+.07f*(pleat(8*phi+2*sinf(3*e)+id)-.7f)+.03f*sinf(5*phi-6*e);
     return g.at(s*w*.0505f*rough,sinf(e)*.0725f*rough+.002f,(c*(c>0?.0595f:.073f)*w-.004f)*rough);
   },false);
   for(int i=0;i<many;i++){
     float phi=2*PI*(i+.8f*rnd(i+700))/many,e=mix(.1f,1.35f,rnd(i+800)),q=rnd(i+900),swirl=rnd(i+950)-.5f;
     V n=v(sinf(phi)*cosf(e),sinf(e),cosf(phi)*cosf(e));
     V from=g.at(n.x*.0505f,n.y*.0725f,n.z*(n.z>0?.054f:.072f)-.004f);
     V over=unit(g.right*n.x+g.up*n.y+g.front*n.z),down=unit(g.up*-1+g.right*(1.3f*swirl+.5f*n.x)+g.front*(.5f*n.z));
     m.seed=hairSeed+sat(k.hair+.2f*(q-.5f));
     strand(from,from+(over*(.22f+.35f*q*q)+down*.8f)*(length*(.5f+.8f*q)),over*(length*.16f),.0031f,.0005f);
   }
 }
 template<int N=32,int rows=8> void scarf(V o,V up,float r,float thick,float dye,float key){
   m.seed=dye;
   V right=unit(cross(up,Z)),front=cross(right,up);
   for(int k=0;k<2;k++)loft<N>(rows,DEEP_RAG,[&](int j,float phi,float s,float c){
     float roll=2*PI*j/rows,twist=3*phi+k*2.1f+key;
     float fat=thick*(1+.2f*sinf(2*phi+key+k))*(1+.5f*(pleat(1.5f*roll+twist+.9f*sinf(3*phi+key))-.7f)+(rows>8?.34f:0)*(pleat(3.5f*roll-2*phi+1.3f*sinf(4*phi+key))-.7f));
     float ring=r+(k?.004f:0)+fat*cosf(roll);
     return o+right*(s*ring)+front*(c*ring*1.05f)+up*(fat*1.25f*sinf(roll)+(k?.021f:-.006f)+.008f*sinf(phi+k*2.6f+key));
   },false);
 }

 template<int joints=6> void fist(V wrist,V reach,V palm,int side,float curl,float splay,float skin,bool bound){
   reach=unit(reach);V across=unit(cross(palm,reach))*float(side);palm=unit(cross(reach,across))*float(side);
   float wide=.0205f;
   m.seed=skin;
   loft<16>(8,DEEP_FLESH,[&](int j,float,float s,float c){
     float u=j/8.f,w=mix(.0135f,wide,ease(0,.7f,u))*(j==8?.82f:1),h=mix(.0115f,.0088f,u)*(j==8?.6f:1);
     float knuckle=c<0?.0018f*ease(.7f,1,u)*(pleat(2*PI*s)-.3f):0;
     return wrist+reach*(.052f*u)+across*(s*w)+palm*(c*h-knuckle);
   });
   constexpr float size[]={.043f,.049f,.046f,.036f},order[]={-1.5f,-.5f,.5f,1.5f};
   for(int f=0;f<5;f++){
     bool thumb=f==4;
     float spread=thumb?0:order[f]*splay,bend=curl*(thumb?.6f:1+.12f*sinf(2.1f*f+side))+(thumb?0:.05f*sinf(1.7f*t+f*1.3f+side));
     V root=thumb?wrist+reach*.014f-across*.0145f+palm*.003f:wrist+reach*(.050f-.0016f*fabsf(order[f]+.5f))+across*(order[f]*.0104f);
     V aim=thumb?unit(reach*.72f-across*.62f+palm*.3f):unit(reach+across*(.17f*spread));
     float length=thumb?.040f:size[f];
     auto turned=[&](float a){return aim*cosf(a)+palm*sinf(a);};
     V a=root+turned(.35f*bend)*(length*.45f),b=a+turned(1.15f*bend)*(length*.32f),c=b+turned(1.75f*bend)*(length*.27f);
     auto path=[&](float u){return u<.45f?mix(root,a,u/.45f):u<.76f?mix(a,b,(u-.45f)/.31f):mix(b,c,(u-.76f)/.24f);};
     float thick=thumb?.0062f:f==3?.0046f:.0053f;
     m.seed=skin;
     hose<joints>(joints,DEEP_FLESH,across,path,[&](float u,float){
       float joint=1+.17f*bump(u-.45f,.07f)+.12f*bump(u-.76f,.05f);
       float w=thick*mix(1.08f,.8f,u)*joint*(u>.93f?.66f:1);
       return v(w,w*.94f,0);
     });
     m.seed=nailSeed;
     V tip=mix(b,c,.86f),nail=turned(1.75f*bend+1.57f);
     oval<6>(tip-nail*(thick*.66f),across*(thick*.6f),unit(c-b)*(thick*.95f),nail*(thick*.32f),DEEP_FLESH,3);
     if(!bound)continue;
     m.seed=linenSeed+.25f+.1f*f;
     hose<joints>(joints,DEEP_RAG,across,[&](float u){return path(mix(-.02f,thumb?.4f:.47f+.05f*sinf(3.f*f),u));},
       [&](float u,float phi){float w=thick*(1.27f+.1f*turns(2.6f*u+phi/(2*PI)))*(u>.99f?.98f:1);return v(w,w,0);},false);
   }
   if(!bound)return;
   m.seed=linenSeed+.4f+.3f*trait(20);
   loft<16>(2*joints,DEEP_RAG,[&](int j,float phi,float s,float c){
     float u=j/(2.f*joints),w=mix(.0165f,wide+.0022f,ease(0,.7f,u)),h=mix(.0142f,.0112f,u);
     float turn=1+.13f*turns(4.5f*u+phi/(2*PI)+.2f*s);
     return wrist+reach*(mix(-.012f,.045f,u)+.003f*s)+across*(s*w*turn)+palm*(c*h*turn);
   },false);
 }
 void leg(V hip,V ankle,int s,float dye,bool bound,V pole){
   V knee=bent(hip,ankle,pole,.25f,.247f);
   if(dye>=0){
     m.seed=dye;
     hose<14>(10,DEEP_RAG,X,[&](float u){return along(hip,knee,ankle,u*.94f);},[&](float u,float phi){
       float r=mix(.056f,.037f,ease(0,.75f,u))+.004f*(pleat(19*u+1.6f*sinf(phi+s)+3*s)-.7f)+.003f*(pleat(2.5f*phi+s)-.7f);
       return v(r,r,0);
     });
   }
   if(bound){
     m.seed=linenSeed+.1f+.3f*trait(24+s);
     V from=mix(knee,ankle,.28f),to=mix(knee,ankle,.86f);
     hose<14>(16,DEEP_RAG,X,[&](float u){return mix(from,to,u);},[&](float u,float phi){
       float r=mix(.043f,.036f,u)*(1+.12f*turns(4*u+s*phi/(2*PI)+.1f*sinf(phi)));
       return v(r,r,0);
     });
   }
   boot(ankle,knee,s);
 }
 static float toeDrop(V ankle){return 7.5f*fmaxf(0,ankle.y-.049f)*ease(.2f,-.12f,ankle.z);}
 void boot(V ankle,V knee,int s){
   float drop=toeDrop(ankle),level=cosf(drop),dip=sinf(drop);
   struct Last{float y,width,heel,nose;};
   constexpr Last shape[]={{-.037f,.0275f,-.04f,.089f},{-.031f,.0285f,-.0415f,.091f},{-.022f,.028f,-.041f,.085f},{-.011f,.0265f,-.039f,.066f},{.004f,.0255f,-.036f,.044f},{.026f,.0265f,-.034f,.032f},{.062f,.03f,-.035f,.034f},{.098f,.034f,-.038f,.039f}};
   V shin=unit(knee-ankle);
   auto turned=[&](V p){return v(p.x,p.y*level-p.z*dip,p.z*level+p.y*dip);};
   m.seed=leatherSeed;
   loft<20>(2,DEEP_RAG,[&](int j,float,float sn,float c){return ankle+turned(v(sn*.0298f*(1+.16f*c),-.049f+.006f*j,mix(-.042f,.092f,.5f+.5f*c)));});
   m.seed=leatherSeed+.02f+.2f*trait(26+s);
   loft<20>(7,DEEP_RAG,[&](int j,float phi,float sn,float c){
     const auto& a=shape[j];
     float crumple=j>2?.0022f*sinf(4*phi+2.6f*j+id)*(1+.5f*(j>4)):0;
     V p=turned(v(sn*(a.width+crumple)*(1+.14f*c),a.y,mix(a.heel,a.nose,.5f+.5f*c)+crumple));
     return ankle+(j>4?shin*(a.y+.002f)+v(p.x,0,p.z):p);
   });
   m.seed=linenSeed+.05f;
   for(int k=0;k<3;k++){float y=.012f+.026f*k;V o=ankle+(k?shin*y:v(0,y,0));hose<4>(12,DEEP_RAG,Y,[&](float u){float q=2*PI*u;return o+v(.0325f*sinf(q),.01f*cosf(q+k)*(k%2?1.f:-1.f),.036f*cosf(q));},[&](float,float){return v(.0032f,.0016f,0);});}
 }
 void roll(V o,V along1,V up,float half,float r,float dye){
   V side=unit(along1),front=cross(side,up);
   m.seed=dye;
   loft<30>(18,DEEP_RAG,[&](int j,float phi,float s,float c){
     float u=2*j/18.f-1,end=fabsf(u)>.96f?.72f:1;
     float tie=1-.2f*bump(fabsf(u)-.55f,.07f);
     float w=r*end*tie*(1+.05f*(pleat(4*phi+5*u)-.7f)+.05f*(turns(phi/(2*PI)+.2f)-.5f));
     return o+side*(half*u)-Y*(.018f*(1-u*u))+up*(c*w)+front*(s*w);
   });
   for(int e:{-1,1}){
     m.seed=dye;
     hose<5>(34,DEEP_RAG,side,[&](float u){
       float a=.6f+5.2f*PI*u,w=r*mix(.86f,.1f,u)*(1+.05f*sinf(2.3f*a));
       return o+side*(half*e*(1.01f+.03f*u))+up*(cosf(a)*w)+front*(sinf(a)*w);
     },[&](float,float){return v(.007f,.0033f,0);});
     m.seed=leatherSeed+.7f;
     V p=o+side*(half*.55f*e)-Y*.012f;
     V q=p;
     for(int k=0;k<=18;k++){
       float a=2*PI*k/18;V n=p+up*(cosf(a)*r*.86f)+front*(sinf(a)*r*.86f);
       if(k)cord(q,n,.0036f,DEEP_RAG);
       q=n;
     }
   }
 }
 void pack(const Pose& a,V tilt,float dye=.14f,float cloth=.75f){
   V front=cross(X,tilt),o=a.chest-front*.112f-tilt*.045f;
   roll(o+tilt*.07f,X+Y*.07f,tilt,.15f,.032f,cloth);
   m.seed=dye;
   V sack=o-tilt*.045f-front*.012f;
   loft<34>(16,DEEP_RAG,[&](int j,float phi,float s,float c){
     float u=j/16.f,e=mix(-1.45f,1.4f,u);
     float lump=1+.12f*sinf(2*phi+3*u)+.1f*sinf(3*phi-5*u+1)+.06f*sinf(5*phi+9*u)+.12f*(pleat(4.5f*phi+3*u)-.7f)*ease(.3f,1,u)-.1f*bump(fabsf(sinf(phi))-.55f,.09f);
     return sack+X*(s*cosf(e)*.07f*lump)+tilt*(sinf(e)*.086f-.018f*(1-u))+front*(c*cosf(e)*.047f*lump);
   });
   m.seed=leatherSeed+.1f;
   for(int s:{-1,1})hose<5>(18,DEEP_RAG,X,[&](float u){float a=2*PI*u;return sack+X*(.04f*s)-tilt*.008f+tilt*(sinf(a)*.083f)+front*(cosf(a)*.0445f);},[](float,float){return v(.007f,.0025f,0);});
   float swing=.05f*sinf(1.9f*t)+.03f*sinf(3.1f*t+1);
   V hook=sack+X*.086f+tilt*.01f,pot=hook+v(.022f,-.075f,swing*.075f);
   m.seed=.6f;
   cord(hook,pot+Y*.032f,.0028f,DEEP_CABLE);
   V axis=unit(v(.32f,1,.2f+swing));
   auto rim=[&](float h){return world(pot+axis*h);};
   m.tube(rim(-.03f),rim(-.024f),.026f*height,.034f*height,DEEP_IRON,20);
   m.tube(rim(-.024f),rim(.026f),.034f*height,.036f*height,DEEP_IRON,20);
   m.tube(rim(.026f),rim(.031f),.0395f*height,.0395f*height,DEEP_IRON,20);
 }
 void neck(const Pose& a,const Gaze& g,float skin,float r=.031f){
   m.seed=skin;
   hose<16>(6,DEEP_FLESH,X,[&](float u){return mix(a.neck-Y*.035f,g.at(0,-.05f,-.004f),u);},[&](float,float phi){float w=r*len(g.up)+.0026f*bump(fabsf(sinf(phi))-.5f,.2f);return v(w,w,0);});
 }
 void hands(const Joints& j,const Pose& a,float skin,bool bound){
   for(int s:{0,1})fist(j.wrist[s],j.wrist[s]-j.elbow[s],unit(a.palm[s]),s?1:-1,a.grip,.4f,skin,bound);
 }
 void feet(const Joints& j,const Pose& a,float dye,bool bound){
   for(int s:{0,1})leg(j.hip[s],a.foot[s],s?1:-1,dye,bound,a.knee[s]);
 }
 void old(const Pose& a,V watching,float hoodTurn,float tilt,float blink);
 void housekeeper(Pose a,V eye);
 void prisoner(Pose a,V eye);
 void fugitive(Pose a,V eye,float haste,float sway);
 void porter(Pose a,V eye);
 void beggar(const Pose& a,V eye);
 void stranger(const Pose& a);
 void build(const Pose& given);
};
inline Outfit outfitted(U id){
 const Tied whole{0,1,6,7,8,9},cape{0,1,2,3},head{10,1};
 Pose a=bindPose(id);
 Tailor w(id>=folk::officer&&id<folk::stranger?mustered():jointed(a,0,0,id==folk::child?1.27f:id==folk::runner?1.16f:id==folk::sibling?1.2f:1.f),id==folk::child?.74f:id==folk::runner?.8f:id==folk::hearth?.9f:id>=folk::officer&&id<folk::stranger?1.14f:.95f);
 Outfit o;
 auto add=[&](Weave c,const Tied& t,float dye,Trim trim){o.pieces.push_back(w.piece(std::move(c),t,dye,trim));};
 const bool lead=id==folk::hearth||id==folk::runner;
 auto sleeves=[&](float top,float cuff,float slack,float dye,float reach=.97f){for(int k:{0,1})add(w.sleeve(k,top,cuff,slack,1.7f*k+id,reach,lead?28:18,lead?34:22),Tied{2+k,4+k},dye,{0,13,1.3f*k+id,0,.0035f,false,.005f,5});};
 auto leggings=[&](float top,float cuff,float slack,float dye,float reach){for(int k:{0,1})add(w.legging(k,top,cuff,slack,2.3f*k+id,reach,lead?26:20,lead?30:22),Tied{6+k,8+k},dye,{0,1,0,0,0});};
 Tailor::Cut c;
 if(id==folk::hearth){
   leggings(.42f,.25f,1.16f,.16f,.6f);
   c.foot=.3f;c.hem=1.5f;c.open=.8f;c.key=1.1f;c.chest=.86f;c.waist=.92f;c.across=104;c.down=40;
   Weave coat=w.coat(c,nullptr),shawl=w.mantle(.2f,1.25f,0,&coat,.7f,96,22);
   add(coat,whole,.1f,{.2f,15,1.1f,.003f,.0045f,true,.0075f,11});
   add(shawl,cape,.5f,{.3f,17,.3f,.002f,.0045f,false,.008f,13});
   sleeves(.33f,.2f,1.34f,.1f,.9f);
   add(w.hood(1.2f,.012f,1.7f,64,24),head,.12f,{0,1,0,0,0});
 }else if(id==folk::threshold){
   Weave dress=w.skirt(.07f,.62f,1.15f,1.3f,48,16);
   c.foot=.34f;c.hem=1.25f;c.open=.4f;c.key=2.6f;c.chest=.8f;c.waist=.84f;c.across=68;c.down=26;
   Weave coat=w.coat(c,&dress),shawl=w.mantle(.22f,1.2f,.5f,&coat,2.9f,64,16);
   add(dress,Tied{0,6,7,8,9},.1f,{.06f,9,1.2f,.003f});add(coat,whole,.75f,{.05f,9,.4f,.002f,.004f,true,.007f,9});
   add(shawl,cape,.5f,{.1f,17,2.3f,.002f,.004f,true,.007f,11});
   sleeves(.27f,.19f,1.2f,.75f);
   add(w.hood(1.12f,.004f,.6f,44,16),head,.5f,{0,1,0,0,0});
 }else if(id==folk::runner){
   leggings(.36f,.24f,1.18f,.05f,.62f);
   c.foot=.39f;c.hem=1.2f;c.open=.35f;c.key=.4f;c.chest=.74f;c.waist=.8f;c.across=88;c.down=34;
   Weave coat=w.coat(c,nullptr);
   add(coat,whole,.66f,{.22f,13,3.1f,.006f,.004f,true,.0085f,9});
   sleeves(.29f,.16f,1.34f,.66f);
   add(w.hood(1.2f,.014f,2.4f,64,24),head,.66f,{0,1,0,.002f,0});
 }else if(id==folk::wanderer){
   leggings(.42f,.26f,1.14f,.18f,.6f);
   c.foot=.31f;c.hem=1.6f;c.open=.6f;c.key=4.4f;c.chest=.86f;c.waist=.92f;c.across=76;c.down=30;
   Weave coat=w.coat(c,nullptr),shawl=w.mantle(.22f,1.3f,0,&coat,5.2f,68,18);
   add(coat,whole,.1f,{.2f,13,.9f,.004f,.0045f,true,.0075f,10});add(shawl,cape,.8f,{.26f,15,2.6f,.003f,.0045f,false,.009f,12});
   sleeves(.33f,.22f,1.3f,.1f);
   add(w.hood(1.2f,.018f,3.2f,48,18),head,.8f,{0,1,0,0,0});
 }else if(id>=folk::stranger){
   constexpr float foot[]={.08f,.33f,.13f,.2f,.12f,.27f,.31f},hem[]={1.15f,.8f,1.25f,1.05f,1.1f,1.2f,1.1f},dye[]={.1f,.62f,.12f,leatherSeed+.02f,.5f,.1f,leatherSeed+.02f};
   const int k=int(id-folk::stranger);
   c.foot=foot[k];c.hem=hem[k];c.key=1.3f*k;c.chest=.8f;c.waist=.82f;c.across=32;c.down=14;
   Weave coat=w.coat(c,nullptr);
   if(k!=1&&k!=6)add(w.mantle(.24f,1.2f,0,&coat,2.1f*k,32,8),cape,dye[(k+3)%7],{.25f,11,1.7f*k,.004f,0});
   add(std::move(coat),whole,dye[k],{.25f,11,.6f*k,.004f,0,false,.008f,7});
   add(w.hood(k==3?1.05f:1.25f,.02f,k*.9f,20,8),head,dye[(k+3)%7],{0,1,0,0,0});
 }else if(id>=folk::officer){
   const float key=1.9f*(id-folk::officer);
   c.foot=.235f;c.hem=1.5f;c.open=.4f;c.key=.8f+key;c.chest=.98f;c.waist=.96f;c.belt=.05f;c.across=68;c.down=26;
   Weave coat=w.coat(c,nullptr);
   if(id==folk::officer)add(w.mantle(.17f,1.05f,1.7f,&coat,3.1f,56,14),cape,leatherSeed+.09f,{.1f,13,1.3f,.002f,.005f,true,.007f,8});
   add(std::move(coat),whole,leatherSeed+.02f,{.07f,11,.7f+key,.003f,.006f,true,.008f,8});
   for(int k:{0,1})add(w.sleeve(k,.37f,.27f,1.16f,1.7f*k+key,.93f,20,20),Tied{2+k,4+k},leatherSeed+.05f,{0,1,key+k,0,0,false,.005f,5});
 }else if(id==folk::child){
   c.foot=.4f;c.hem=.66f;c.key=1.9f;c.chest=.56f;c.waist=.55f;c.belt=-1;c.across=52;c.down=20;
   add(w.coat(c,nullptr),whole,.62f,{.06f,9,.4f,0,.0035f,false,.006f,8});
   sleeves(.2f,.14f,1.2f,.62f);
 }else{
   const bool grown=id==folk::mother;
   sleeves(.27f,.18f,1.18f,.3f);
   add(w.blanket(grown?.56f:.5f,id*1.3f,grown?84:60,grown?36:28),Tied{0,1,2,3,4,5,10},grown?.75f:.5f,{.1f,21,id*.4f,.001f,.005f,true,.008f,14});
 }
 return o;
}
inline const Outfit& wornBy(U id){
 static const std::map<U,Outfit> closet=[]{
   std::map<U,std::future<Outfit>> bench;
   for(U k:{folk::hearth,folk::threshold,folk::child,folk::runner,folk::mother,folk::sibling,folk::wanderer,folk::officer,folk::officer+1})bench[k]=std::async(std::launch::async,outfitted,k);
   for(U k=0;k<U(folk::strangers);k++)bench[folk::stranger+k]=std::async(std::launch::async,outfitted,folk::stranger+k);
   std::map<U,Outfit> done;
   for(auto& b:bench)done[b.first]=b.second.get();
   return done;
 }();
 return closet.at(id);
}
inline void Soul::old(const Pose& a,V watching,float hoodTurn,float tilt,float blink){
 Look k;k.skin=.34f;k.age=1;k.strands=130;
 Joints j=jointed(a,hoodTurn,tilt);
 Gaze g=gazing(a.neck,a.turn,a.nod,tilt);
 Flesh flesh(j,.9f);
 flesh.head=Flesh(jointed(a,a.turn,tilt),1).head;
 feet(j,a,-1,true);
 auto worn=dress(j,flesh);
 const Weave &coat=worn[2],&cowl=worn.back();
 const V lean=unit(a.neck-a.pelvis),ahead=cross(X,lean);
 sash(coat,.44f,.0072f,linenSeed+.4f);
 V hip=coat.sample(.2f,.56f),other=coat.sample(.8f,.5f);
 satchel(mount(hip+unit(v(hip.x-a.pelvis.x,0,hip.z-a.pelvis.z))*.02f,v(.1f,1,0),v(1,0,.35f)),.058f,.056f,.026f,leatherSeed+.08f);
 strap(flesh,hip+Y*.05f,a.chest+v(-.06f,.125f,-.01f),ahead,.03f,leatherSeed+.2f);
 V haft=other+unit(v(other.x-a.pelvis.x,0,other.z-a.pelvis.z))*.012f;
 cord(haft+v(0,.07f,.012f),haft+v(-.012f,-.15f,-.012f),.0062f,DEEP_IRON);
 cord(haft+v(0,.07f,.012f),haft+v(.004f,.082f,.045f),.0062f,DEEP_IRON);
 cord(haft+v(.004f,.05f,-.03f),haft+v(-.004f,-.09f,-.03f),.009f,DEEP_TIMBER);
 pack(a,lean);
 neck(a,g,k.skin);face<48,36>(g,k,blink,watching);whiskers(g,k);brows(g,hairSeed+.3f);
 goggles(j.head,cowl);
 scarf<44,12>(a.neck+v(0,-.004f,-.002f),unit(Y+Z*.35f),.046f,.0112f,.05f,.9f);
 for(int s:{0,1}){
   V aim=unit(unit(j.wrist[s]-j.elbow[s])+v(s?-.1f:.1f,-.1f,.35f));
   fist<8>(j.wrist[s],aim,unit(v(s?-.28f:.28f,-1,.25f)),s?1:-1,.42f,.9f,.36f,true);
 }
}
inline void Soul::housekeeper(Pose a,V eye){
 Look k;k.skin=.5f;k.hair=.2f;k.age=.55f;
 Joints j=jointed(a,a.turn*.8f);
 Flesh flesh(j,.95f);
 flesh.head=Flesh(jointed(a,a.turn),1).head;
 dress(j,flesh);
 for(int s:{0,1})boot(j.ankle[s],j.knee[s],s?1:-1);
 Gaze g=gazing(a.neck,a.turn,a.nod);
 neck(a,g,k.skin);face(g,k,0,eye);locks(g,k,0,0,.96f);brows(g,hairSeed+.1f);hands(j,a,k.skin,false);
}
inline void Soul::prisoner(Pose a,V eye){
 Look k;k.age=.05f;k.skin=.72f;k.hair=.08f;
 constexpr float headSize=1.27f;
 float tilt=.08f*sinf(.7f*t);
 Joints j=jointed(a,a.turn,tilt,headSize);
 for(int s:{0,1})leg(j.hip[s],a.foot[s],s?1:-1,.1f,false,a.knee[s]);
 dress(j,Flesh(j,.74f));
 Gaze g=gazing(a.neck,a.turn,a.nod,tilt,headSize);
 neck(a,g,k.skin,.021f);
 face(g,k,sat(bump(t-111.9f,.06f)),eye);locks(g,k,60,.035f);brows(g,hairSeed+.05f);hands(j,a,k.skin,true);
}
inline void Soul::fugitive(Pose a,V eye,float haste,float sway){
 Look k;k.skin=.55f;k.hair=.3f;k.age=.05f;
 constexpr float headSize=1.16f;
 Joints j=jointed(a,a.turn*.8f,0,headSize);
 Flesh flesh(j,.8f);
 flesh.head=Flesh(jointed(a,a.turn,0,headSize),1).head;
 feet(j,a,-1,true);
 auto worn=dress(j,flesh,[&](V& q,float fall){
   float w=ease(.45f,1,fall);
   q=q+(v(0,.05f,-.16f)*haste+v(.03f*sway,0,0))*(w*w);
 });
 const V lean=unit(a.neck-a.pelvis),ahead=cross(X,lean);
 V hip=worn[2].sample(.24f,.62f);
 float swing=.5f*sway;
 satchel(mount(hip+v(.018f,-.01f,-.01f+.02f*swing),v(.12f,1,-.2f*haste+.2f*swing),v(1,0,-.2f)),.056f,.05f,.024f,leatherSeed+.1f);
 strap(flesh,hip+Y*.035f,a.chest+v(-.055f,.115f,-.01f),ahead,.024f,leatherSeed+.25f);
 Gaze g=gazing(a.neck,a.turn,a.nod,0,headSize);
 neck(a,g,k.skin,.027f);face(g,k,0,eye);locks(g,k,0,0,.91f);brows(g,hairSeed+.05f);veil(g,.08f);hands(j,a,k.skin,true);
 scarf(a.neck+v(0,.002f,-.004f),unit(Y+Z*.3f),.046f,.011f,.08f,2);
}
inline void Soul::porter(Pose a,V eye){
 Look k;k.skin=.4f;k.age=.8f;
 Joints j=jointed(a,a.turn);
 Flesh flesh(j,.95f);
 feet(j,a,-1,true);
 auto worn=dress(j,flesh);
 sash(worn[2],.44f,.0075f,linenSeed+.5f,1);
 Gaze g=gazing(a.neck,a.turn,a.nod);
 neck(a,g,k.skin);face(g,k,0,eye);veil(g,.1f);hands(j,a,k.skin,true);
 m.seed=.4f;
 V grip=a.hand[1],tip=v(.165f,a.foot[0].y-.049f,.15f+a.foot[0].z);
 cord(tip,grip+(grip-tip)*.42f,.0085f,DEEP_TIMBER);
 pack(a,unit(a.neck-a.pelvis),.1f,.5f);
 V o=a.chest-Z*.1f+Y*.1f;
 m.seed=.5f;
 for(int k=0;k<5;k++)pipe(o+v(-.05f+.028f*k,-.17f,-.03f+.012f*(k%3)),o+v(-.09f+.045f*k,.2f+.05f*rnd(U(k)+811),.02f*(k%2)),.0065f+.003f*(k%3),.0065f+.003f*(k%3),k%2?DEEP_IRON:DEEP_TIMBER,7);
}
inline void Soul::beggar(const Pose& a,V eye){
 Look k;k.skin=.45f;k.hair=.2f;k.age=id==folk::mother?.5f:.05f;
 const float headSize=id==folk::mother?1:1.2f;
 Joints j=jointed(a,a.turn*.7f,0,headSize);
 Flesh flesh(j,.95f);
 flesh.head=Flesh(jointed(a,a.turn,0,headSize),1).head;
 feet(j,a,.1f,false);
 m.seed=.3f;
 hose<20>(8,DEEP_RAG,X,[&](float u){return mix(a.pelvis-Y*.03f,a.chest+Y*.05f,u);},[&](float u,float phi){float r=.088f+.008f*sinf(PI*u)+.004f*sinf(5*phi+9*u);return v(1.15f*r,r,0);});
 dress(j,flesh);
 Gaze g=gazing(a.neck,a.turn,a.nod,0,headSize);
 neck(a,g,k.skin);face<24,20>(g,k,0,eye);
 locks(g,k,0,0,.96f);
 if(id==folk::mother)veil(g,.12f);
 for(int s:{0,1})fist(j.wrist[s],unit(v(s?-.75f:.75f,.25f,.55f)),unit(v(s?-.2f:.2f,-.2f,-1)),s?1:-1,1.25f,.3f,k.skin,true);
}
inline void Soul::build(const Pose& given){
 Pose a=given;
 auto lens=camera(t);
 V eye=local(v(float(lens.x),float(lens.y),float(lens.z)));
 auto bearing=[&](V from){V q=unit(eye-from);float side=atan2f(q.x,q.z);return v(side*ease(PI-.1f,1.9f,fabsf(side)),asinf(q.y),0);};
 if(id==folk::hearth){
   a=hunched(t);
   float eyes=ease(figureTurns-.02f,figureTurns+.08f,t),head=ease(figureTurns,figureTurns+.25f,t),cloth=ease(figureTurns+.05f,figureTurns+.36f,t);
   V aim=bearing(a.neck+Y*.08f);
   a.turn=mix(.05f*sinf(.6f*t),.82f*aim.x,head);a.nod=mix(a.nod,.6f*aim.y-.03f,head);
   a.neck=a.neck+v(.008f,.008f,-.014f)*head;
   float blink=bump(t-107.6f,.07f)+bump(t-105.9f,.07f);
   return old(a,mix(local(barrel()+Y*.25f),eye,eyes),mix(.03f*sinf(.6f*t),.74f*aim.x,cloth),-.15f*head,sat(blink));
 }
 if(id==folk::threshold){
   float back=ease(stepBack,stepBack+.42f,t),let=ease(.12f,.55f,back),seen=ease(stepBack-.42f,stepBack-.16f,t);
   V aim=bearing(a.neck+Y*.08f);
   a.turn=mix(-.45f,clamped(aim.x,1.05f),seen);a.nod=.1f*seen*aim.y;
   a.hand[0]=mix(v(-.255f,.70f,.05f+1.15f*back/height),v(-.06f,.63f,.12f),let);
   a.hand[1]=v(.022f,.665f,.105f);
   a.palm[0]=mix(v(.3f,.1f,-1),v(.4f,-.1f,-1),let);a.palm[1]=v(-.35f,-.1f,-1);
   a.chest=a.chest+v(-.012f,0,.02f*(1-back)-.03f*sinf(PI*back));
   a.neck=a.neck+v(-.02f,-.006f,.045f*(1-back)-.035f*sinf(PI*back));
   return housekeeper(a,eye);
 }
 if(id==folk::child){
   a.palm[0]=v(.15f,0,1);a.palm[1]=v(-.15f,0,1);a.grip=1.55f;
   V aim=bearing(a.neck+Y*.09f);
   a.turn=a.turn+clamped(.7f*aim.x,.6f);a.nod=clamped(.7f*aim.y,.3f);
   return prisoner(a,eye);
 }
 if(id==folk::runner){
   float dt=t-flees,haste=ease(.02f,.4f,dt)*(1-ease(1.5f,1.85f,dt));
   V aim=bearing(a.neck+Y*.08f);
   a.turn=clamped(aim.x,1.1f)*(1-ease(-.12f,.1f,dt))+.75f*bump(dt-.62f,.34f);
   return fugitive(a,eye,haste,.8f*haste*sinf(stepPhase(flight,fled(t),0)));
 }
 if(id==folk::wanderer){
   stoop(a,1);
   a.hand[1]=v(.15f,a.pelvis.y+.09f,.12f+.35f*a.foot[0].z);a.palm[1]=v(-1,0,.1f);
   return porter(a,eye);
 }
 beggar(a,eye);
}
inline void Soul::stranger(const Pose& a){
 const int who=int(id-folk::stranger);
 const Joints j=jointed(a,a.turn);
 for(int s:{0,1}){
   m.seed=.1f;
   hose<8>(5,DEEP_RAG,X,[&](float u){return along(j.hip[s],j.knee[s],j.ankle[s],u);},[](float u,float){float r=mix(.056f,.036f,u);return v(r,r,0);});
   m.seed=leatherSeed;
   oval<8>(j.ankle[s]+v(0,-.022f,.026f),X*.031f,Y*.027f,Z*.068f,DEEP_RAG,5);
   m.seed=folk::posts[who].above<folk::perch?.1f+.13f*who:leatherSeed+.05f;
   hose<8>(6,DEEP_RAG,Y,[&](float u){return along(j.shoulder[s],j.elbow[s],j.wrist[s],u);},[](float u,float){float r=.04f+.006f*sinf(9*u);return v(r,r,0);});
   m.seed=.3f;
   oval<6>(j.wrist[s]+unit(j.wrist[s]-j.elbow[s])*.03f,X*.017f,Y*.026f,Z*.022f,DEEP_FLESH,4);
 }
 oval<10>(j.head.at(0,0,0),j.head.right*.045f,j.head.up*.064f,j.head.front*.058f,DEEP_FLESH,7);
 dress(j,Flesh(j,.95f));
 const V back=j.chest-Z*.1f;
 auto pail=[&](V o,float r){m.seed=.4f;pipe(o-Y*.135f,o-Y*.015f,.75f*r,r,DEEP_IRON,10);pipe(o+Y*.09f,o-Y*.015f,.004f,.004f,DEEP_CABLE,5);};
 auto bundle=[&](V o,float r,float dye){m.seed=dye;loft<14>(8,DEEP_RAG,[&](int k,float phi,float s,float c){float e=mix(-1.5f,1.5f,k/8.f),w=r*cosf(e)*(1+.12f*sinf(2*phi+3*e+who)+.08f*sinf(5*phi));return o+v(s*w,1.15f*r*sinf(e),c*w);});};
 if(who==1)bundle(j.wrist[1]+v(-.01f,.03f,.02f),.055f,.9f);
 if(who==2){
   V hook=j.wrist[1]+v(.01f,.02f,.05f),lamp=hook+v(.03f*sinf(1.1f*t),-.1f,.02f*sinf(.8f*t));
   pipe(hook,lamp+Y*.05f,.003f,.003f,DEEP_CABLE,5);
   m.seed=cavern::traced(cavern::CABIN,.93f);m.box(world(lamp),v(.06f,.09f,.06f),CAVERN_LIFE);
   m.seed=.4f;m.box(world(lamp+Y*.036f),v(.09f,.02f,.09f),DEEP_IRON);m.box(world(lamp-Y*.036f),v(.09f,.02f,.09f),DEEP_IRON);
   bundle(back+Y*.03f,.13f,.3f);
   V stick=j.wrist[0];pipe(v(stick.x-.01f,0,stick.z+.05f),stick+v(0,.1f,-.02f),.009f,.009f,DEEP_TIMBER,6);
 }
 if(who==3){
   const V tip=v(.2f,1.72f,.05f),bend=v(.29f,1.67f,.05f);
   m.seed=.4f;
   pipe(v(.24f,0,.08f),tip,.013f,.011f,DEEP_IRON,6);pipe(tip,bend,.011f,.01f,DEEP_IRON,6);pipe(bend,v(.3f,1.58f,.05f),.01f,.005f,DEEP_IRON,6);
 }
 if(who==4){m.seed=.4f;m.box(world(v(0,.11f,-.14f)),v(.62f,.38f,.5f),DEEP_TIMBER);}
 if(who==5){bundle(back+v(0,.06f,-.09f),.19f,.12f);bundle(back+v(.06f,.24f,-.05f),.1f,.6f);m.seed=.4f;pipe(back+v(-.3f,.17f,-.02f),back+v(.34f,.23f,-.04f),.012f,.01f,DEEP_TIMBER,6);}
 if(who==6){
   V o=j.neck+v(0,.022f,-.035f);
   pipe(o-X*.46f-Y*.02f,o,.015f,.02f,DEEP_TIMBER,8);pipe(o,o+X*.46f-Y*.02f,.02f,.015f,DEEP_TIMBER,8);
   for(int s:{-1,1})pail(o+v(s*.44f,-.36f,.02f*sinf(1.7f*t+s)),.082f),pipe(o+v(s*.44f,-.02f,0),o+v(s*.44f,-.27f,.02f*sinf(1.7f*t+s)),.003f,.003f,DEEP_CABLE,5);
 }
}
inline void lookout(Mesh& m){
 constexpr float wet=.07f,storey=.5f*(folk::perch-wet),flange=.08f,z=27.1f;
 auto at=[](float x,float y,float z){return v(x,ground+y,z);};
 for(int k:{0,1}){
   const V drum=at(folk::posts[3].x-.06f*k,wet+storey*k,folk::posts[3].z+.05f*k);
   m.seed=.4f;
   for(float y:{0.f,storey-flange})m.tube(drum+Y*y,drum+Y*(y+flange),.8f,.8f,DEEP_TIMBER,20);
   m.seed=.15f;m.tube(drum+Y*flange,drum+Y*(storey-flange),.5f,.5f,DEEP_CABLE,20);
 }
 m.seed=.4f;
 for(int k:{0,1})m.box(at(-.35f-.3f*k,folk::perch+.5f*folk::planking,z-.17f+.35f*k),v(4.1f,folk::planking,.3f),DEEP_TIMBER,k?-.014f:.011f);
 for(float x:{-2.1f,-.3f}){
   for(int s:{-1,1})m.tube(at(x+.46f*s,wet,z),at(x+.1f*s,folk::perch,z),.055f,.045f,DEEP_TIMBER,6);
   m.tube(at(x-.34f,1.1f,z-.06f),at(x+.24f,1.9f,z-.06f),.035f,.035f,DEEP_TIMBER,6);
 }
 auto rail=[&](float side,float u){return at(-2.75f+.42f*side,mix(wet,3.95f,u),mix(26.f,26.85f,u));};
 for(int s:{0,1})m.tube(rail(float(s),0),rail(float(s),1),.035f,.03f,DEEP_TIMBER,5);
 for(int k=1;k<11;k++)m.tube(rail(0,k/11.f),rail(1,k/11.f),.02f,.02f,DEEP_TIMBER,4);
}
struct Warden : Soul{
 const underworld::Beat beat;
 const int rank;
 underworld::Stance pose;
 Joints j{};
 V hold{},aim{};
 static underworld::Beat rounds(int k){
   return {walkMark(k),PI,k?1.94f:1.87f,walkPace(k),k?1.13f:1.09f,k?.41f:.19f,patrolEpoch};
 }
 V ownFrame(V a)const{return v(cs*a.x-sn*a.z,a.y,cs*a.z+sn*a.x)*(1/height);}
 Warden(Mesh& dst,int which,float seconds)
 :Soul(dst,walkAt(which,seconds),rounds(which).height,walkHeading(which,seconds),folk::officer+U(which),seconds),
  beat(rounds(which)),rank(which),pose(beat,which,seconds){
   pose.turn=rank?.24f*sinf(.8f*(t-patrolEpoch)+.3f):-.2f+.32f*sinf(.62f*(t-patrolEpoch)+1.9f);
   pose.tilt=-.05f;
   hold=ownFrame(handLamp(rank,t)-root);aim=ownFrame(handAim(rank,t))*height;
   j.pelvis=pose.pelvis;j.chest=pose.chest;j.neck=pose.neck;
   for(int k:{0,1}){
     int s=k?1:-1;
     j.shoulder[k]=pose.shoulder(s);
     j.wrist[k]=k?hold-aim*.092f:pose.wrist(s,0);
     j.elbow[k]=bent(j.shoulder[k],j.wrist[k],v(s*.35f,-.5f,-1),.182f,.176f);
     j.hip[k]=pose.hip(s);
     j.ankle[k]=underworld::bootAt(beat,s,t).ankle();
     j.knee[k]=bent(j.hip[k],j.ankle[k],v(s*.082f,0,1),.25f,.243f);
   }
   j.head=gazing(pose.neck,pose.turn,pose.tilt,.05f*sinf(.7f*(t-patrolEpoch)+rank),1.15f);
 }
 void glass(V a,V way,float r,int lamp){
   float saved=m.seed;m.seed=(lamp+.5f)/16;
   pipe(a,a+way*.002f,r,r,DEEP_LAMP,14);m.seed=saved;
 }
 void helm(){
   const Gaze& g=j.head;
   m.seed=.35f;
   loft<24>(4,DEEP_ARMOUR,[&](int k,float,float s,float c){
     constexpr float up[]={-.085f,-.06f,-.03f,-.012f,.004f},wide[]={.098f,.094f,.079f,.07f,.062f};
     return pose.neck+pose.right*(s*wide[k])+pose.front*(c*wide[k]*.96f)+Y*(up[k]+.02f-.016f*c*(k>1));
   });
   m.seed=.2f;
   oval<16>(g.at(0,-.004f,-.004f),g.right*.056f,g.up*.066f,g.front*.061f,DEEP_VISOR,9);
   m.seed=.62f+.2f*rank;
   loft<32>(9,DEEP_ARMOUR,[&](int k,float,float s,float c){
     float e=mix(-.05f,1.5f,k/9.f),w=cosf(e),rear=sat(-c+.35f),brim=k<2?1-.5f*k:0;
     float x=s*w*.0685f*(1+.17f*brim*rear),z=c*w*(c>0?.0725f+.009f*brim:.079f+.016f*brim);
     float comb=.007f*bump(x,.009f)*ease(.1f,.6f,sinf(e)+.4f);
     return g.at(x,.011f+sinf(e)*.068f+comb-brim*(.046f*rear*rear+.006f*sat(c)),z);
   },false);
   for(int s:{-1,1})curved(mount(g.at(s*.049f,-.031f,.021f),g.up,g.front*.42f+g.right*float(s)-g.up*.12f),.034f,.033f,.012f,.72f,.5f,DEEP_ARMOUR,5,4);
   curved(mount(g.at(0,-.0105f,.0655f),g.up,g.front),.03f,.0085f,.012f,1,.4f,DEEP_ARMOUR,6,2);
   muzzle({g.o,g.right*1.1f,g.up*1.1f,g.front*1.08f},.7f,false);
   V lamp=g.at(rank?-.074f:.074f,.034f,.018f);
   m.seed=.5f;
   pipe(lamp-g.front*.024f,lamp+g.front*.026f,.0145f,.0185f,DEEP_ARMOUR,14);
   pipe(lamp+g.front*.026f,lamp+g.front*.036f,.0195f,.0195f,DEEP_IRON,14);
   glass(lamp+g.front*.0365f,g.front,.0165f,DOOR);
 }
 void breather(const Gaze& back){
   m.seed=.4f;
   for(int s:{-1,1}){
     V o=back.at(s*.047f,-.01f,.052f);
     loft<16>(8,DEEP_ARMOUR,[&](int k,float,float sn,float c){
       constexpr float up[]={-.115f,-.108f,-.095f,.055f,.06f,.066f,.088f,.1f,.104f},wide[]={.016f,.03f,.037f,.037f,.0395f,.037f,.029f,.014f,.012f};
       return o+back.right*(sn*wide[k])+back.front*(c*wide[k])+back.up*up[k];
     });
     pipe(o+back.up*.1f,o+back.up*.125f,.009f,.009f,DEEP_IRON,8);
     pipe(o+back.up*.118f-back.right*.014f,o+back.up*.118f+back.right*.014f,.005f,.005f,DEEP_IRON,6);
     const Gaze& g=j.head;
     V from=g.at(s*.058f,-.056f,.066f),to=o+back.up*.09f+back.right*(s*.02f);
     V bow=j.shoulder[s>0]+Y*.055f-pose.right*(s*.028f);
     ribbed([&](float u){return from*((1-u)*(1-u)*(1-u))+(from+v(0,-.035f,.02f)+pose.right*(s*.045f))*(3*u*(1-u)*(1-u))+(bow+pose.front*.03f)*(3*u*u*(1-u))+to*(u*u*u);},.0125f,9);
   }
   m.seed=.55f;
   for(float y:{-.07f,.035f})for(int s:{-1,1})pipe(back.at(s*.088f,y,.05f),back.at(0,y,.095f),.006f,.006f,DEEP_IRON,6);
   curved(mount(back.at(0,-.02f,.088f),back.up,back.front),.028f,.06f,.006f,.9f,.45f,DEEP_ARMOUR,4,4);
 }
 void harness(const Weave& coat,const Flesh& flesh){
   const V lean=unit(pose.neck-pose.pelvis),ahead=unit(cross(pose.right,lean));
   auto on=[&](float x,float y,float z){return pose.chest+pose.right*x+lean*y+ahead*z;};
   curved(mount(on(0,.002f,.128f),lean+ahead*.1f,ahead),.1f,.07f,.052f,.8f,.42f,DEEP_ARMOUR,10,5);
   curved(mount(on(0,.03f,.137f),lean,ahead),.012f,.052f,.004f,.7f,.8f,DEEP_ARMOUR,3,4);
   for(int k:{0,1,2})curved(mount(on(0,-.082f-.03f*k,.119f-.004f*k),lean-ahead*.12f,ahead),.083f+.003f*k,.021f,.04f,.94f,.35f+.1f*k,DEEP_ARMOUR,9,3);
   breather(mount(on(0,-.01f,-.088f),lean,ahead*-1.f));
   sash(coat,.43f,.011f,leatherSeed,2);
   strap(flesh,j.hip[0]+Y*.06f-pose.right*.02f,pose.chest+pose.right*.05f+Y*.142f,ahead,.036f,leatherSeed+.05f,.015f);
   for(float s:{.09f,.19f,.86f}){
     V p=coat.sample(s,.47f),out=unit(v(p.x-pose.pelvis.x,0,p.z-pose.pelvis.z));
     satchel(mount(p+out*.018f,Y,out),.025f,.033f,.015f,leatherSeed+.04f,4);
   }
   V p=coat.sample(.27f,.5f),out=unit(v(p.x-pose.pelvis.x,0,p.z-pose.pelvis.z));
   pipe(p+out*.018f+Y*.075f,p+out*.026f-Y*.19f+v(0,0,.012f*sinf(2*PI*beat.cycle(t,1))),.0095f,.012f,DEEP_IRON,10);
   V lamp=on(rank?.058f:-.058f,.034f,.133f);
   pipe(lamp-ahead*.02f,lamp+ahead*.012f,.02f,.0225f,DEEP_ARMOUR,14);
   glass(lamp+ahead*.0125f,ahead,.0185f,DOOR);
 }
 void limb(int k){
   const int s=k?1:-1;
   const V a=j.shoulder[k],elbow=j.elbow[k],w=j.wrist[k],out=pose.right*float(s);
   for(int i=0;i<4;i++){
     V o=a+out*(.012f+.0105f*i)+Y*(.03f-.03f*i);
     m.seed=.3f+.13f*i;
     loft<18>(4,DEEP_ARMOUR,[&](int r,float,float sn,float c){
       float e=r/4.f*1.35f,big=i?1:1.12f;
       return o+pose.front*(sn*cosf(e)*(.074f-.005f*i)*big)+out*(c*cosf(e)*.055f*big+.002f)+Y*(sinf(e)*.043f*big);
     });
   }
   m.seed=.5f;
   bead<12>(elbow,v(.05f,.05f,.05f),DEEP_ARMOUR);
   const V d=unit(w-elbow),lift=unit(cross(d,X)),side=cross(lift,d);
   loft<16>(5,DEEP_ARMOUR,[&](int r,float,float sn,float c){
     constexpr float reach[]={.34f,.36f,.6f,.9f,.94f,.95f},wide[]={.05f,.053f,.047f,.043f,.05f,.047f};
     return mix(elbow,w,reach[r])+side*(sn*wide[r])+lift*(c*wide[r]);
   });
   m.seed=.25f;
   oval<12>(w+d*.025f,side*.026f,lift*.03f,d*.037f,DEEP_SUIT,6);
   if(!k)return;
   m.seed=.5f;
   pipe(hold-aim*.15f,hold-aim*.02f,.021f,.025f,DEEP_ARMOUR,16);
   for(int i:{0,1,2})pipe(hold-aim*(.147f-.012f*i),hold-aim*(.142f-.012f*i),.0265f,.0265f,DEEP_IRON,12);
   ring(hold-aim*.02f,hold+aim*.012f,.03f,.037f);
   glass(hold-aim*.001f,aim,.031f,DOOR);
   glass(hold+aim*.002f,aim,.019f,rank?SECOND:HAND);
 }
 void ring(V a,V b,float r,float q){
   V axis=unit(b-a),x=unit(cross(axis,Y)),y=cross(axis,x);
   loft<18>(3,DEEP_ARMOUR,[&](int k,float,float s,float c){
     float w=k==0?r:k==1?q:k==2?q-.004f:r-.004f;
     return (k==1||k==2?b:a)+x*(s*w)+y*(c*w);
   },false);
 }
 void stride(){
   for(int k:{0,1}){
     const int s=k?1:-1;
     const underworld::Boot b=underworld::bootAt(beat,s,t);
     const V ankle=j.ankle[k],knee=j.knee[k];
     m.seed=.3f;
     sleeve<14>(j.hip[k],knee,.07f,.05f,DEEP_SUIT,.7f,float(s));
     sleeve<14>(knee,ankle,.049f,.043f,DEEP_SUIT,.6f,2.f*s);
     const V shin=unit(knee-ankle),fwd=cross(X,shin);
     m.seed=.45f;
     curved(mount(mix(ankle,knee,.46f)+fwd*.058f,shin,fwd),.045f,.07f,.04f,.8f,.5f,DEEP_ARMOUR,7,4);
     for(float u:{.3f}){V o=mix(ankle,knee,u);m.seed=leatherSeed;hose<5>(14,DEEP_RAG,shin,[&](float q){float f=2*PI*q;return o+X*(.052f*sinf(f))+fwd*(.053f*cosf(f));},[&](float,float){return v(.004f,.008f,0);});}
     struct Last{float y,width,heel,nose;};
     constexpr Last shape[]={{0,.04f,-.052f,.113f},{.014f,.043f,-.056f,.119f},{.022f,.04f,-.052f,.115f},
       {.04f,.039f,-.048f,.106f},{.058f,.036f,-.044f,.076f},{.078f,.035f,-.042f,.045f},{.11f,.041f,-.043f,.041f}};
     m.seed=.2f;
     loft<20>(6,DEEP_SUIT,[&](int r,float,float sn,float c){
       const auto& a=shape[r];
       return b.at(sn*a.width*(1+.2f*c*c),a.y,mix(a.heel,a.nose,.5f+.5f*c));
     });
   }
 }
 void build(){
   const Flesh flesh(j,1.14f);
   stride();
   auto worn=dress(j,flesh);
   harness(worn[rank?0:1],flesh);
   for(int k:{0,1})limb(k);
   helm();
 }
};
}
