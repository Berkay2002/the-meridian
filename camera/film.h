#pragma once
#include "path.h"

namespace depths { inline shot::Pose camera(double T); }

namespace shot {

inline constexpr double leave = 95, turn = 110, rejoin = 126, added = 24, length = 168, fps = 24;
inline constexpr int frames = int(length * fps);

inline double story(double T) { return T < turn ? T : T - added; }

inline Pose film(double T) {
    return T <= leave ? camera(T) : T < rejoin ? depths::camera(T) : camera(T - added);
}

inline int storyFrame(int frame) { return frame < int(turn * fps) ? frame : frame - int(added * fps); }

struct Moment { double film, story; };

inline Moment moment(int frame, double open = 0) { return {frame / fps + open, storyFrame(frame) / fps + open}; }

inline Pose film(Moment at) {
    return at.film > leave && at.film < rejoin ? depths::camera(at.film) : camera(at.story);
}

}

#include "depths.h"
