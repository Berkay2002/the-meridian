#pragma once
#include "shared.h"
#include "../camera/film.h"
inline Cam lens(const shot::Pose& p){
 float yaw=float(p.yaw*PI/180),pitch=float(p.pitch*PI/180),roll=float(p.roll*PI/180),s=float(tan(p.vfov*PI/360));
 V f=v(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)),right=v(cosf(yaw),0,-sinf(yaw)),up=cross(f,right);
 return {v(float(p.x),float(p.y),float(p.z)),f,(right*cosf(roll)+up*sinf(roll))*(s*16/9),(up*cosf(roll)-right*sinf(roll))*s};
}
inline Cam view(double story){return lens(shot::camera(story));}
inline Cam filmView(shot::Moment at){return lens(shot::film(at));}
