#pragma once
#include "carrier_crew.h"
#include "carrier_hull.h"
#include "carrier_stern.h"
#include "carrier_wells.h"

namespace foundry {
inline Mesh hull(){
 Mesh m;
 Hull{{m,{5519}}}.plating();
 Hull{{m,{5519}}}.bridge();
 Hull{{m,{5519}}}.stem();
 for(int side:{-1,1}){
   Wells works{{m,{hash32(911+side)}},side};
   for(const auto& w:wellLayout(side)){works.tanks(w,true);works.fan(w);}
   Stern{{m,{hash32(977+side)}},side}.core();
 }
 return m;
}
inline Mesh fittings(){
 Mesh m;
 Hull shell{{m,{6217}}};
 shell.cladding();
 shell.bays();
 shell.name();
 Keel keel{{m,{hash32(26433)}}};
 keel.noseBay();
 keel.backbone();
 for(int side:{-1,1}){
   keel.troughs(side);
   Wells{{m,{hash32(1201+side)}},side}.fitOut();
   Stern stern{{m,{hash32(1307+side)}},side};
   stern.nacelle();
   stern.nozzle();
   stern.skid();
 }
 return m;
}
inline void crewAndRotors(Mesh& m,float t){
 for(int side:{-1,1}){
   Wells works{{m,{1}},side};
   for(const auto& w:wellLayout(side))works.rotor(w,t);
 }
 walker(m,t);
 const Well bay=wellLayout(-1)[4];
 fitter(m,bay.pump+v(.7f,-1.98f,-9.6f),t);
}
constexpr float fittingsFrom=1209.75f/24,fittingsUntil=1659.75f/24;
}

inline void place(Mesh& m,const Mesh& part,const Cam& pose){
 auto align=[&](V a){return pose.r*a.x+pose.u*a.y+pose.f*a.z;};
 U corners=U(m.smoothing.size());
 for(V a:part.vertices)m.vertices.push_back(pose.o+align(a));
 for(auto face:part.faces){
   face.normal=align(face.normal);
   if(face.smooth)face.smooth+=corners;
   m.faces.push_back(face);
 }
 for(const auto& n:part.smoothing)m.smoothing.push_back({align(n.a),align(n.b),align(n.c)});
}
inline void freighter(Mesh& m,Cam pose,float t){
 static const Mesh hull=foundry::hull();
 place(m,hull,pose);
 if(t<foundry::fittingsFrom||t>foundry::fittingsUntil)return;
 static const Mesh fittings=foundry::fittings();
 place(m,fittings,pose);
 Mesh active;
 foundry::crewAndRotors(active,t);
 place(m,active,pose);
}
