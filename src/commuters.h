#pragma once
#include "world.h"
#include <map>
#include <iomanip>

namespace commuters {
inline V exhaust(const LaneCar& q){
 if(abs(q.level)<2){
    V motor=skiffMotor(q.cargo);
    Cam body=rolledFrame(q.p,q.f,Y,q.tilt);
    return q.p+(body.u*motor.y+body.f*(motor.z*q.sign))*q.size;
 }
 int type=localfleet::model(q.seed);
 Cam body=rolledFrame(q.p,q.f*float(q.sign),Y,q.tilt);
 float station=localfleet::rearStation(type)-localfleet::driveLip-localfleet::exhaustInset;
 return q.p+(body.u*localfleet::motorHeight(type)+body.f*station)*q.size;
}

struct Pass {
 float distance=1e6f;
 int tick=0;
 LaneCar car{};
};

inline void exportTracks(std::ostream& out){
 constexpr int hz=120;
 std::map<int,Pass> passes;
 for(int tick=41*hz;tick<=81*hz;tick+=2){
    float t=tick/float(hz);
    V eye=view(t).o;
    for(int k=-10;k<=12;k++)if(fabsf(1450+62*k-eye.y)<86){
       for(int l=0;l<4;l++)lane(t,eye,k,l,[&](const LaneCar& q){
          if(len(q.p-eye)>60)return;
          float d=len(exhaust(q)-eye);
          if(d>(q.cargo?38.f:27.f))return;
          auto& pick=passes[((k+10)*4+l)*146+q.id];
          if(d<pick.distance)pick={d,tick,q};
       });
    }
 }
 out<<std::fixed<<std::setprecision(7);
 for(auto& row:passes){
    const Pass& hit=row.second;
    const LaneCar& car=hit.car;
    int type=abs(car.level)<2?(car.cargo?5:4):localfleet::model(car.seed);
    out<<car.level<<','<<car.lane<<','<<car.id<<','<<hit.tick<<','<<type<<','<<car.seed<<','<<car.size;
    for(int dt=-360;dt<=180;dt++){
       float t=(hit.tick+dt)/float(hz);
       lane(t,view(t).o,car.level,car.lane,[&](const LaneCar& q){
          if(q.id!=car.id)return;
          V p=exhaust(q);
          out<<','<<p.x<<','<<p.y<<','<<p.z;
       });
    }
    out<<'\n';
 }
}
}
