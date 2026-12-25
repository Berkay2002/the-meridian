#pragma once
#include "cavern_towers.h"
#include "cavern_life.h"
#include "cavern_life_rig.h"

namespace cavern {
constexpr double opens=98,closes=123;
struct Motion{
 Mesh& m;float film;
 template<class Place> void add(const Mesh& part,Place at){
   float saved=m.seed;
   for(size_t i=0;i<part.faces.size();i++){
     const V* q=&part.vertices[3*i];
     m.seed=part.faces[i].seed;
     m.tri(at(q[0]),at(q[1]),at(q[2]),part.faces[i].mat);
   }
   m.seed=saved;
 }
 void machine(){
   constexpr int hung=9,lifted=6;
   constexpr float pitch=7.8f,liftPitch=7.4f;
   static const Mesh body=borerMesh(),chain=chainMesh(hung,pitch,4.6f,1.1f,false),upper=chainMesh(lifted,liftPitch,5.6f,1.45f,true);
   float a=borerTurn(film),tilt=borerTilt(film),c=cosf(a),s=sinf(a),ct=cosf(tilt),st=sinf(tilt);
   V o=borer();
   auto turn=[&](V p){return v(p.x*c+p.z*s,p.y,p.z*c-p.x*s);};
   auto lean=[&](V p){return v(p.x*ct-p.y*st,p.x*st+p.y*ct,p.z);};
   add(body,[&](V p){return o+turn(lean(p));});
   V swivel=o+Y*swivelUp;
   for(V hook:chainHooks){
     V to=o+turn(lean(hook)),d=unit(to-swivel),x=unit(cross(d,Z)),z=cross(x,d);
     float fit=len(to-swivel)/(hung*pitch);
     add(chain,[&](V p){return swivel+x*p.x+z*p.z-d*(p.y*fit);});
   }
   add(upper,[&](V p){return swivel+Y*(lifted*liftPitch+p.y)+v(p.x*c+p.z*s,0,p.z*c-p.x*s);});
 }
 void patrols(){
   for(int i=0;i<crafts;i++){
     Craft a=craft(i,film);
     Pose at=posed(a.p,a.ahead,0);
     traffic().draw(m,traffic().hulls[PATROL],at,1,.13f+.17f*i,a.p);
     m.seed=fitting(HEADLAMP);m.tube(at.at(v(0,-1.9f,2.5f)),at.at(v(0,-2.5f,2.6f)),.6f,.7f,CAVERN_LAMP,10);
   }
 }
};

inline void raise(Mesh& m){
 float saved=m.seed;
 Vault roof(m);
 roof.build();
 Skylight{m}.build();Vent{m}.build();
 {
   Mesh kinds[4]={pillar(0,greatR,lid-bed-3,1),pillar(1,55,540,.55f),pillar(2,62,540,.55f),pillar(3,46,540,.7f)},beside=pillar(1,42,540,1);
   constexpr float size[4]={greatR,55,62,46};
   for(int i=0;i<piers;i++){
     Pier p=pier(i);
     float foot=i?floorAt(p.x+1.4f*p.r,p.z)-6:bed,grow=p.r/size[p.kind];
     if(i==1){place(m,beside,v(p.x,foot,p.z),.6f,v(1,(lid-3-foot)/540,1),.2f);continue;}
     place(m,kinds[p.kind],v(p.x,foot,p.z),i?1.9f*i:0,v(grow,i?(lid-3-foot)/540:1,grow),.37f*i);
   }
 }
 Flock{m,roof}.build();
 Ground{m}.build();
 m.seed=saved;
}
inline void build(Mesh& m){raise(m);settle(m);}
inline void scene(Mesh& m,double film){
 if(film<opens||film>=closes)return;
 Motion now{m,float(film)};
 now.machine();now.patrols();
 bustle(m,float(film));
}
}
