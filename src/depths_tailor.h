#pragma once
#include "depths_drape.h"
#include "depths_stance.h"

namespace depths {
using drape::Weave;using drape::Solid;using drape::Pattern;
struct Joints{V pelvis,chest,neck,shoulder[2],elbow[2],wrist[2],hip[2],knee[2],ankle[2];Gaze head;};
inline V bent(V a,V b,V pole,float upper,float lower){
 V line=unit(b-a);
 float length=fmaxf(.001f,len(b-a)),along=(length*length+upper*upper-lower*lower)/(2*length);
 return a+line*along+unit(pole-line*dot(pole,line))*sqrtf(fmaxf(.00012f,upper*upper-along*along));
}
inline Joints jointed(const Pose& a,float hoodTurn,float tilt=0,float size=1){
 Joints j{a.pelvis,a.chest,a.neck};
 for(int k:{0,1}){
   float s=k?1.f:-1.f;
   j.shoulder[k]=a.chest+v(s*.088f,.03f,-.002f);
   V line=a.hand[k]-j.shoulder[k];
   j.wrist[k]=j.shoulder[k]+line*fminf(1,.325f/len(line));
   j.elbow[k]=bent(j.shoulder[k],j.wrist[k],a.elbow[k],.17f,.165f);
   j.hip[k]=a.pelvis+v(s*.05f,-.01f,0);
   j.ankle[k]=a.foot[k];
   j.knee[k]=bent(j.hip[k],j.ankle[k],a.knee[k],.25f,.247f);
 }
 j.head=gazing(a.neck,hoodTurn,a.nod,tilt,size);
 return j;
}
inline Joints mustered(){
 Joints j{v(0,.489f,0),v(0,.701f,.019f),v(0,.789f,.027f)};
 for(int k:{0,1}){
   float s=k?1.f:-1.f;
   j.shoulder[k]=j.chest+v(s*.101f,.035f,0);
   j.wrist[k]=j.shoulder[k]+v(s*.051f,-.292f,.036f);
   j.elbow[k]=bent(j.shoulder[k],j.wrist[k],v(s*.35f,-.5f,-1),.182f,.176f);
   j.hip[k]=j.pelvis+v(s*.055f,0,0);
   j.ankle[k]=v(s*.06f,.049f,0);
   j.knee[k]=bent(j.hip[k],j.ankle[k],v(s*.082f,0,1),.25f,.243f);
 }
 j.head=gazing(j.neck,0,0,0,1.15f);
 return j;
}
inline drape::Bones boned(const Joints& j){
 const V crook=v(0,.7f,.7f);
 drape::Bones b{{j.pelvis,j.chest,Z,.09f},{j.chest,j.neck,Z,.07f}};
 for(int k:{0,1})b.push_back({j.shoulder[k],j.elbow[k],crook,.03f});
 for(int k:{0,1})b.push_back({j.elbow[k],j.wrist[k],crook,.025f});
 for(int k:{0,1})b.push_back({j.hip[k],j.knee[k],X,.05f});
 for(int k:{0,1})b.push_back({j.knee[k],j.ankle[k],X,.035f});
 b.push_back({j.neck,j.neck+j.head.up*.1f,j.head.front,.05f});
 return b;
}
using Tied=std::vector<int>;
inline drape::Bones chosen(const drape::Bones& all,const Tied& which){
 drape::Bones b;
 for(int k:which)b.push_back(all[k]);
 return b;
}
struct Flesh{
 std::vector<Solid> trunk,arms,legs,head;
 Flesh(const Joints& j,float bulk){
   auto pair=[&](std::vector<Solid>& to,V a,V b,V aside,float r,float q){for(int s:{-1,1})to.push_back({a+aside*float(s),b+aside*float(s),r*bulk,q*bulk});};
   V belly=mix(j.pelvis,j.chest,.5f);
   pair(trunk,j.pelvis-Y*.03f,belly,X*.036f,.072f,.068f);
   pair(trunk,belly,j.chest,X*.044f,.066f,.066f);
   for(int k:{0,1})trunk.push_back({j.chest+v(k?.03f:-.03f,.036f,0),j.shoulder[k],.058f*bulk,.046f*bulk});
   trunk.push_back({j.chest+Y*.03f,j.neck,.052f*bulk,.036f});
   for(int k:{0,1}){
     arms.push_back({j.shoulder[k],j.elbow[k],.038f*bulk,.032f*bulk});
     arms.push_back({j.elbow[k],j.wrist[k],.031f*bulk,.022f*bulk});
     legs.push_back({j.hip[k],j.knee[k],.058f*bulk,.043f*bulk});
     legs.push_back({j.knee[k],mix(j.knee[k],j.ankle[k],.9f),.042f*bulk,.034f*bulk});
   }
   const Gaze& g=j.head;
   float size=len(g.up);
   head={{g.at(0,.012f,-.026f),g.at(0,.014f,.006f),.052f*size,.05f*size},{g.at(0,-.01f,.01f),g.at(0,-.038f,.022f),.042f*size,.032f*size},{j.neck-Y*.04f,g.at(0,-.04f,-.006f),.036f,.036f}};
 }
 std::vector<Solid> all(std::initializer_list<const std::vector<Solid>*> parts)const{
   std::vector<Solid> s;
   for(auto p:parts)s.insert(s.end(),p->begin(),p->end());
   return s;
 }
};
struct Trim{float ragged=0;int teeth=13;float key=0,wind=0,thick=.0035f;bool edges=false;float fold=0;int folds=9;};
struct Piece{drape::Garment cloth;Tied tied;float dye;Trim trim;};
struct Tailor{
 Joints j;Flesh body;
 Tailor(const Joints& a,float bulk):j(a),body(a,bulk){}
 V centre(float y)const{
   V feet=(j.ankle[0]+j.ankle[1])*.5f;
   V p=y>j.chest.y?mix(j.chest,j.neck,sat((y-j.chest.y)/(j.neck.y-j.chest.y))):y>j.pelvis.y?mix(j.pelvis,j.chest,(y-j.pelvis.y)/(j.chest.y-j.pelvis.y)):mix(feet,j.pelvis,ease(0,1,y/j.pelvis.y));
   return v(p.x,y,p.z);
 }
 static V around(float s,float open){float a=.5f*open+s*(2*PI-open);return v(sinf(a),0,cosf(a));}
 static float uneven(float s,float u,float key){return 1+.03f*sinf(2*PI*(3*s+.4f*u)+key)+.025f*sinf(2*PI*(7*s-.7f*u)+2.3f*key)+.02f*sinf(2*PI*(12*s+u)+4.1f*key);}
 struct Cut{float foot=.2f,chest=.74f,waist=.72f,hem=1.2f,open=0,belt=.075f,bend=.1f,key=1;int across=112,down=48;};
 Weave coat(const Cut& c,const Weave* under)const{
   constexpr float yoke=.1f;
   Pattern g;g.across=c.across;g.down=c.down;g.ring=c.open<=0;g.bend=c.bend;g.under=under;
   float length=yoke+j.neck.y-c.foot,waist=yoke+j.neck.y-j.pelvis.y-c.belt;
   g.length=length;
   g.width=[=](float u){float d=u*length;return d<yoke?mix(.3f,c.chest,d/yoke):d<waist?mix(c.chest,c.waist,(d-yoke)/(waist-yoke)):mix(c.waist,c.hem,sat(1.35f*(d-waist)/(length-waist)));};
   auto width=g.width;
   g.start=[=](float s,float u){
     float d=u*length,y=j.neck.y-(d<yoke?.2f*d:.2f*yoke+d-yoke);
     float r=d<yoke?.046f+.95f*d:fmaxf(.125f,width(u)/(2*PI));
     return centre(y)+around(s,c.open)*(r*(d<yoke?1:uneven(s,u,c.key)));
   };
   g.body=body.all({&body.trunk,&body.legs});
   if(c.belt>=0)g.belt=waist/length;
   g.cinch=.012f;
   return drape::settle(g);
 }
 Weave skirt(float foot,float top,float hem,float key,int across=80,int down=28)const{
   Pattern g;g.across=across;g.down=down;g.bend=.1f;
   float high=j.pelvis.y+.075f;
   g.length=high-foot;
   g.width=[=](float u){return mix(top,hem,u);};
   g.start=[=](float s,float u){float y=mix(high,foot,u);return centre(y)+around(s,0)*(mix(fmaxf(.1f,top/(2*PI)),fmaxf(.12f,hem/(2*PI)),u)*uneven(s,u,key));};
   g.body=body.all({&body.trunk,&body.legs});
   return drape::settle(g);
 }
 Weave mantle(float length,float hem,float open,const Weave* under,float key,int across=112,int down=32,float bend=.12f)const{
   Pattern g;g.across=across;g.down=down;g.ring=open<=0;g.bend=bend;g.under=under;g.length=length;g.gap=.012f;
   g.width=[=](float u){return mix(.34f,hem,sat(1.2f*u));};
   auto top=[=](V p){
     float y=-1;
     if(under)for(const V& q:under->at)if(hypotf(q.x-p.x,q.z-p.z)<.022f)y=fmaxf(y,q.y);
     return y;
   };
   g.start=[=](float s,float u){
     float r=.05f+.92f*u*length;
     V p=v(j.neck.x,0,mix(j.neck.z,j.chest.z,ease(0,.5f,u)))+around(s,open)*(r*(u>0?uneven(s,u,key):1));
     p.y=u<=0?j.neck.y+.012f:fmaxf(top(p)+.014f,j.chest.y+.075f-.8f*u*length);
     return p;
   };
   g.body=body.all({&body.trunk,&body.arms});
   for(size_t k=body.trunk.size();k<g.body.size();k++){g.body[k].r+=.024f;g.body[k].q+=.022f;}
   return drape::settle(g);
 }
 Weave tube(V a,V b,V c,V lean,const std::vector<Solid>& flesh,float top,float cuff,float slack,float key,float reach,int across,int down)const{
   Pattern g;g.across=across;g.down=down;g.bend=.1f;g.gap=.004f;
   float upper=len(b-a),lower=len(c-b)*reach,whole=upper+lower;
   g.length=whole*slack;
   g.width=[=](float u){return mix(top,cuff,u)*mix(.62f,1.f,ease(0,.16f,u));};
   auto width=g.width;
   g.start=[=](float s,float u){
     float d=u*whole;V p=d<upper?mix(a,b,d/upper):mix(b,c,(d-upper)/len(c-b));
     V axis=unit(mix(unit(b-a),unit(c-b),ease(upper-.03f,upper+.03f,d))),x=unit(cross(axis,lean)),z=cross(x,axis);
     float f=2*PI*s,r=width(u)/(2*PI);
     return p+(x*sinf(f)+z*cosf(f))*(r*(u>0&&u<1?uneven(s,3*u,key):1));
   };
   g.held=[](float,float u){return u<=0||u>=1?1.f:0.f;};
   g.body=flesh;
   return drape::settle(g);
 }
 Weave sleeve(int k,float top,float cuff,float slack,float key,float reach=.97f,int across=28,int down=34)const{
   return tube(j.shoulder[k]+(j.chest-j.shoulder[k])*.12f-Y*.012f,j.elbow[k],j.wrist[k],v(0,.7f,.7f),body.arms,top,cuff,slack,key,reach,across,down);
 }
 Weave legging(int k,float top,float cuff,float slack,float key,float reach,int across=26,int down=30)const{
   return tube(j.hip[k]+Y*.02f,j.knee[k],j.ankle[k],X,body.legs,top,cuff,slack,key,reach,across,down);
 }
 Weave hood(float loose,float deep,float key,int across=72,int down=28)const{
   Pattern g;g.across=across;g.down=down;g.bend=.14f;g.gap=.004f;
   const Gaze h=j.head;
   constexpr float from=.4f*PI,to=.99f*PI;
   float size=len(h.up);
   g.length=.082f*(to-from)*loose*size;
   g.width=[=](float u){return 2*PI*.076f*loose*size*sinf(mix(from,to,u));};
   g.start=[=](float s,float u){
     float f=2*PI*s,a=mix(from,to,u),x=sinf(f),y=cosf(f),swell=mix(1.f,1.12f,ease(0,.3f,u)),rim=(1-u)*(1-u);
     float low=ease(.2f,-1,y);
     return h.at(x*(.062f-.008f*low)*sinf(a)*swell*(1+.02f*sinf(5*f+key)*ease(0,.3f,u)),y*mix(.086f,.08f,low)*sinf(a)*swell+.006f-.016f*rim*ease(-.1f,1,y),.088f*cosf(a)*swell-.004f+rim*((deep+.016f)*ease(-.3f,1,y)-.03f*low));
   };
   g.held=[](float,float u){return u<=0?1.f:0.f;};
   g.body=body.all({&body.head,&body.trunk});
   return drape::settle(g);
 }
 Weave blanket(float drop,float key,int across=128,int down=60)const{
   Pattern g;g.across=across;g.down=down;g.ring=false;g.bend=.12f;g.gap=.01f;g.steps=130;
   const Gaze h=j.head;
   V hold[2]={j.wrist[0]+v(-.012f,.012f,.012f),j.wrist[1]+v(.012f,.012f,.012f)};
   V path[9]={v(-.17f,.03f,.16f),v(-.13f,.12f,.17f),hold[0],h.at(-.05f,-.07f,.02f),h.at(0,.078f,.045f),h.at(.05f,-.07f,.02f),hold[1],v(.13f,.12f,.17f),v(.17f,.03f,.16f)};
   path[0].z=path[8].z=.5f*(j.ankle[0].z+j.ankle[1].z)-.02f;path[1].z=path[7].z=mix(path[0].z,hold[0].z,.5f);
   std::array<V,9> knot;std::copy(path,path+9,knot.begin());
   auto border=[=](float s){
     float q=s*8;int i=std::min(7,int(q));float w=q-i;
     V a=knot[std::max(0,i-1)],b=knot[i],c=knot[i+1],d=knot[std::min(8,i+2)];
     return b+(c-a)*(.5f*w)+(a*2-b*5+c*4-d)*(.5f*w*w)+((b-c)*3+d-a)*(.5f*w*w*w);
   };
   auto shorter=[](float s){float q=2*s-1;return mix(1.f,.5f,ease(.45f,1,fabsf(q)));};
   float around=0;for(int k=0;k<200;k++)around+=len(border((k+1)/200.f)-border(k/200.f));
   g.length=drop;g.width=[=](float u){return around*mix(1.f,1.12f,u);};
   g.start=[=](float s,float u){
     V p=border(s),o=v(0,p.y,p.z);
     float out=1+.5f*ease(0,.25f,u);
     return v(o.x+p.x*out*uneven(s,2*u,key),p.y+.03f*ease(0,.2f,u),p.z-u*drop*.96f*shorter(s));
   };
   g.share=shorter;
   g.held=[](float s,float u){
     if(u>0)return 0.f;
     return fabsf(s-.5f)<.14f||fabsf(s-.25f)<.012f||fabsf(s-.75f)<.012f?1.f:0.f;
   };
   g.body=body.all({&body.trunk,&body.arms,&body.legs,&body.head});
   g.floor=.006f;
   return drape::settle(g);
 }
 Piece piece(Weave w,Tied tied,float dye,Trim trim)const{
   return {drape::Garment(std::move(w),chosen(boned(j),tied)),std::move(tied),dye,trim};
 }
};
}