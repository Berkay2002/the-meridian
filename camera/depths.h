#pragma once
#include "path.h"

namespace depths {
namespace detail {
using shot::detail::Key;
using shot::detail::track;

inline constexpr double kEnter = 95, kLeave = 126, kAdded = 24;
inline constexpr double kLetGo = 96.8, kPickUp = 124.6;

inline constexpr Key kX[] = {
    {95, 2.6, 0},    {97.2, 0.1, 1.6}, {100.4, -0.2, 1.1}, {102.85, 0.7, 1.05},
    {104.2, -78, 1.3}, {105.75, -0.3761, 0.95}, {108.1, -1.5, 1.1}, {110.4, 0.3, 1.0}, {112.5, -0.9, 1.0},
    {114.6, -1.7, 1.0}, {116.6, -1.2, 0.9}, {118.6, 0, 1.0}, {126, 0, 0}};
inline constexpr Key kY[] = {
    {95, 8.8, 0},    {98.05, 8.9, 1.15}, {102.82, -86.9, 1.1}, {106.03, -638.9, 1.15},
    {107.7, -637.95, 0.5}, {109.2, -638.3, 1.1}, {111.6, -637.9, 1.0}, {114.2, -638.45, 1.0},
    {120.31, -638.2, 1.68}, {124.471, 568.2, 1.45}, {126, 1367.31, 0}};
inline constexpr Key kZ[] = {
    {95, -25.4, 0},  {97.45, -1.3, 1.9}, {100.5,-2.2,1.1},{102.92, -39.5, 1.0},
    {104.2, -178, 1.35}, {106.1, -53.6087, 1.0}, {107.9, -46.8, 1.0}, {109.6, -41, 0.8}, {112.5, -27.4, 1.0},
    {114.9, -19.6, 0.9}, {117.2, -6.6, 1.1}, {119.1, 0, 1.1}, {126, 0, 0}};
inline constexpr Key kYaw[] = {
    {95, 4, 0},      {97.5, 0, 1.4},   {100.5, -9, 1.4},  {102.7, 1, 0.9},
    {104.2, -13, 1.1}, {106, 3.2857, 1.0}, {108.6, 21, 1.2}, {110.4, -13, 1.1}, {112.3, -18, 0.9},
    {114.1, 6, 1.0}, {115.6, 18, 0.9},  {117.7, 0, 1.0}, {120.2, -11, 0.9}, {121.7, 0, 0.6}, {126, 0, 0}};
inline constexpr Key kPitch[] = {
    {95, -4, 0},     {96.4, 10, 0.9},  {99.1, -70, 1.4},  {101.95, -68, 0.9},
    {103.4, -11, 0.8}, {104.9, 1, 0.8}, {105.9, -10, 0.8}, {107.4, -1.5, 0.9}, {111.2, 2, 1.2}, {114.2, 6, 0.9},
    {116.95, 3, 1.0}, {118.7, 44, 0.9}, {120.6, 34, 0.95}, {122.35, 86, 0.8},  {124.5, 65, 1.4}, {126, 63.6, 0}};
inline constexpr Key kRoll[] = {
    {95, 0, 0},      {98.3, 0, 1.2},   {100.4, 7, 1.1},   {101.9, -1, 0.9}, {103.1, 6, 1.0},
    {104.6, -7, 1.1}, {106.2, 0, 1.0}, {114.0, 1.4, 1.2}, {117.4, 0, 1.2},  {126, 0, 0}};
inline constexpr Key kFov[] = {
    {95, 48, 0},     {99.5, 61, 2.2},  {103.8, 64, 1.6}, {107, 56, 1.5}, {113.5, 54, 2.0},
    {116.2, 54, 0.9}, {119.4, 68, 1.4}, {122.2, 62, 1.3}, {126, 62, 0}};

inline double held(double t, double from, double to) {
    const double u = (t - from) / (to - from);
    if (u <= 0) return 1;
    if (u >= 1) return 0;
    return 1 - u * u * u * u * u * (126 + u * (-420 + u * (540 + u * (-315 + 70 * u))));
}

inline shot::Pose mix(const shot::Pose& a, const shot::Pose& b, double w) {
    return {a.x + (b.x - a.x) * w,         a.y + (b.y - a.y) * w,
            a.z + (b.z - a.z) * w,         a.yaw + (b.yaw - a.yaw) * w,
            a.pitch + (b.pitch - a.pitch) * w, a.roll + (b.roll - a.roll) * w,
            a.vfov + (b.vfov - a.vfov) * w};
}

}

inline shot::Pose camera(double film) {
    using namespace detail;
    const double t = film < kEnter ? kEnter : film > kLeave ? kLeave : film;
    const shot::Pose own{track(kX, t),    track(kY, t),    track(kZ, t),  track(kYaw, t),
                         track(kPitch, t), track(kRoll, t), track(kFov, t)};
    const double before = held(t, kEnter, kLetGo), after = held(kEnter + kLeave - t, kEnter, kEnter + kLeave - kPickUp);
    if (before > 0) return mix(own, shot::camera(t), before);
    if (after > 0) return mix(own, shot::camera(t - kAdded), after);
    return own;
}

}
