#pragma once
#include <cmath>

namespace shot {

struct Pose { double x, y, z, yaw, pitch, roll, vfov; };

namespace detail {

struct Key { double t, v, w; };

inline double corner(double u, double w, int d) {
    if (u <= -w) return 0.0;
    if (u >= w) return d == 0 ? u : d == 1 ? 1.0 : 0.0;
    const double p = (u + w) / (2 * w), p4 = p * p * p * p, q = p * (1 - p);
    if (d == 0) return 2 * w * p4 * p * (7 + p * (-14 + p * (10 - 2.5 * p)));
    if (d == 1) return p4 * (35 + p * (-84 + p * (70 - 20 * p)));
    return 70 * q * q * q / w;
}

template <int N>
inline double track(const Key (&k)[N], double t, int d = 0, double scale = 0) {
    auto v = [&](int i) { return scale > 0 ? std::log1p(k[i].v / scale) : k[i].v; };
    double s = (v(1) - v(0)) / (k[1].t - k[0].t);
    double f = d == 0 ? v(0) + s * (t - k[0].t) : d == 1 ? s : 0.0;
    for (int i = 1; i + 1 < N; ++i) {
        const double sn = (v(i + 1) - v(i)) / (k[i + 1].t - k[i].t);
        f += (sn - s) * corner(t - k[i].t, k[i].w, d);
        s = sn;
    }
    return scale > 0 ? scale * std::expm1(f) : f;
}

inline constexpr Key kX[] = {
    {0, 0, 0},       {41.5, 0, 2.0},  {45.7, 41, 1.6}, {48.3, 41, 1.6},
    {52.3, 3, 1.8},  {55.2, 4, 0.9},  {56.8, -12, 0.9},
    {59.2, -7, 1.3}, {63.6, -7, 1.4}, {67.4, 8, 1.5},
    {70.6, -1, 1.5}, {72.2, -1, 0.9}, {73.8, 14, 0.9},
    {77, 0, 1.6},    {80.6, -2.8, 1.0}, {82.35, -18, 1.2},
    {85.2, -10, 1.3}, {87.5, -8.5, 1.1}, {88.75, 0, 1.2},
    {91.5, 7, 2.5},  {97, 0, 2.0},
    {144, 0, 0}};
inline constexpr Key kY[] = {
    {0, 9025, 0},     {39.8, 3055, 1.5},
    {44.5, 1700, 2.5}, {45.75, 1692.5, 0.75}, {46.45, 1686.31, 0.6}, {48.8, 1680.7125, 1.5},
    {52.1, 1446, 1.6}, {54.4, 1453, 1.4},
    {58.6, 1450, 1.3}, {61.8, 1441, 1.6},
    {65, 1443, 1.3},  {67.2, 1463, 1.3}, {70.4, 1448, 1.6},
    {75.2, 1451, 1.6}, {77.97, 1456.857142857, 2.2},
    {79.95, 1004.285714286, 0.8}, {81.5, 570, 1.25}, {82.45, 428, 0.6}, {83.75, 204.016071429, 0.85},
    {85.05, 8.9, 1.4},
    {87.5, 8.9, 1.0}, {88.83, 9.55, 1.15}, {99.4, 8.5, 3.5},
    {109.5, 5287, 4.0}, {144, 6149.5, 0}};
inline constexpr Key kZ[] = {
    {0, -3391, 0},    {44.5, -2768, 2.5}, {45.8, -2757.6, 0.7},
    {46.5, -2750.4, 0.6}, {48.4, -2741.28, 0.6}, {50, -2724, 0.9}, {50.5, -2720, 2.5},
    {54.5, -2304, 1.6}, {58.6, -1943, 1.4},
    {62.5, -1631, 1.5}, {67, -1361, 1.6},
    {75.2, -466, 1.4}, {77.5, -290, 2.5},
    {80.65, -218, 1.1}, {82.9, -128, 1.3}, {85.2, -106.2, 1.2}, {88.2, -93, 1.3},
    {97.5, 0, 2.0},
    {144, 0, 0}};

inline constexpr Key kHighIn[] = {
    {0, 791242, 0}, {19.5, 1134975, 4}, {31, 4207, 2.5}, {37, 0, 2.2}, {144, 0, 0}};
inline constexpr Key kBackIn[] = {
    {0, 2.5e6, 0},  {19.5, 1.25e6, 4}, {35, 0, 2},     {144, 0, 0}};
inline constexpr Key kBackOut[] = {
    {0, 0, 0},      {118.5, 0, 3.5},   {137.5, 2.3e6, 4.5}, {144, 2.3825e6, 0}};
inline constexpr Key kLift[] = {
    {0, 0, 0},      {118.5, 0, 3},     {126, 0.52, 3}, {137.5, 0.96, 4.5}, {144, 0.98524, 0}};
inline constexpr Key kSide[] = {
    {0, -0.12, 0},  {14, -0.05, 5},    {28, 0, 4},
    {119.5, 0, 4},  {137.5, 0.08, 4.5}, {144, 0.1957, 0}};

inline constexpr Key kHullX[] = {
    {0, 325, 0},    {3, 205, 2.2},   {10.6, -290, 2}, {13.2, -335, 2}, {16, -60, 2}, {18, 0, 0}};
inline constexpr Key kHullY[] = {
    {0, -100, 0},   {4, -91, 2},     {7.4, -84, 2},   {10.6, -88, 1.4},
    {13.2, 110, 1.6}, {16, 200, 2},  {18, 214, 0}};
inline constexpr Key kHullZ[] = {
    {0, 52, 0},     {4.5, 30, 2},    {10.4, 46, 1.5}, {13.2, 385, 1.6}, {16, 585, 2}, {18, 620, 0}};
inline constexpr Key kLeave[] = {{0, 0, 0}, {12.8, 0, 1.4}, {15.1, 1, 1.4}, {144, 1, 0}};

inline constexpr Key kYaw[] = {
    {0, 20, 0},     {5, 19, 2},      {10, 14, 1.8},  {13, 1.3889, 2.6}, {18, 0, 5},
    {44.6, 0, 1.4}, {46, 14, 0.7},   {46.82, 18.75, 0.8}, {48, 29.5, 0.9}, {50.1, -2.5, 0.9},
    {51, -14, 1.2}, {53, 0, 1.2},    {54.7, 0, 0.9},  {55.7, 7, 0.8},
    {57.5, -20, 1.0}, {59, -16, 1.2},  {62, 20, 1.5},
    {64, 18, 1.4},  {67.1, -23, 1.5}, {69.8, 0, 1.4},
    {72, 0, 0.8},   {73, -13, 0.9},  {75, 11, 1.2},  {78.4, 0, 1.6},
    {80.9, 0, 1.0}, {82.2, -20.6, 0.9}, {83.59, -5.5, 1.0}, {85.65, -3.6, 1.1},
    {87.85, -33.7, 0.95}, {88.8, -9.6, 1.15}, {89.5, -12, 2},  {93.5, 10, 2},  {96.5, 0, 1.5},
    {119.5, 0, 4},  {137.5, -4.4, 4.5}, {144, -11.1, 0}};
inline constexpr Key kPitch[] = {
    {0, -9.5, 0},   {4.6, -3, 2.2},  {8.4, -7, 1.6},  {10.9, -16.64925, 1.6}, {15.5, -24.148487805, 1},
    {16.5, -24.7, 3.5}, {25, -74, 4},   {33.6, -77, 1.6},
    {37.4, -18, 1.6},
    {45, -12, 3},   {45.7, -10.6, 0.6}, {46.77, -9.55, 0.8}, {47.53, -2, 0.9}, {49.08, -16.26, 0.9},
    {50, -25, 1.2}, {52.8, 1, 1.6},
    {57, 0, 0.9},   {58.2, -9, 1.0}, {59.4, -7, 1.0},
    {62.3, 30, 1.5}, {67.5, 31, 1.2}, {69.7, 1, 1.3},
    {74.4, 1, 0.9}, {76, -13, 1.2},  {77.2, -20, 1.0},
    {80, -62, 2.5}, {80.6, -60.8, 1.0},
    {82.5, -67, 0.9}, {83.35, -56.427372263, 1.1}, {86.04, -4.1, 1.4}, {87.5, -12.5, 0.9}, {88.8, -6.8, 1.15},
    {94.5, -3, 2},  {98.5, 66, 2.5}, {104, 62, 2.5},
    {108.8, 21, 1.8}, {112.2, 2.5, 2}, {119, 1, 3},
    {126, -24.5, 3}, {137.5, -38, 4.5}, {144, -38.7, 0}};
inline constexpr Key kRoll[] = {
    {0, 9, 0},      {16, 3, 4},      {24, 0, 4},
    {119.5, 0, 4},  {137.5, -6, 4.5}, {144, -6.5, 0}};
inline constexpr Key kFov[] = {
    {0, 60, 0},     {8, 58, 3},      {13.2, 38.9333, 2.5},
    {18, 40, 4},    {30, 50, 4},    {40, 58, 3},  {47, 48, 2},
    {54, 66, 3},    {75, 64, 2.5},   {80, 62, 2},    {88, 48, 3},  {95, 48, 2},
    {101, 62, 3},   {120, 60, 4},    {139, 40, 4},   {144, 40, 0}};

inline constexpr Key kHeld[] = {{0, 0, 0}, {47.4, 0, 0.6}, {49, 1, 0.6}, {79, 1, 0.8}, {79.66, 0.45, 0.6},
    {88.4, 0.45, 0.7}, {89.2, 0, 0.7}, {144, 0, 0}};

inline void packet(double t, const double (&q)[3], double (&out)[3]) {
    const double o[3] = {-301091.375, 789161.75 + 6e6, -2422510.0}, vel[3] = {11900, 17700, 62400};
    const double axis[3][3] = {{-0.620037198, 0.0737594664, -0.781097591},
                               {-0.431737661, 0.79920274, 0.418183565},
                               {0.655100346, 0.596518636, -0.463690698}};
    const double radius = std::sqrt(o[0] * o[0] + o[1] * o[1] + o[2] * o[2]);
    const double rise = (o[0] * vel[0] + o[1] * vel[1] + o[2] * vel[2]) / radius;
    double up[3], along[3], n = 0, a = 0, b = 0, p[3];
    for (int i = 0; i < 3; ++i) { up[i] = o[i] / radius; along[i] = vel[i] - up[i] * rise; n += along[i] * along[i]; }
    n = std::sqrt(n);
    for (int i = 0; i < 3; ++i) {
        along[i] /= n;
        p[i] = 143 * (axis[0][i] * q[0] + axis[1][i] * q[1] + axis[2][i] * q[2]);
        a += p[i] * up[i]; b += p[i] * along[i];
    }
    const double angle = n * t / (radius + 0.5 * rise * t), sn = std::sin(angle), cs = std::cos(angle);
    for (int i = 0; i < 3; ++i)
        out[i] = p[i] + up[i] * ((cs - 1) * a - sn * b + cs * (radius + rise * t))
                      + along[i] * ((cs - 1) * b + sn * a + sn * (radius + rise * t));
    out[1] -= 6e6;
}

}

inline Pose camera(double seconds) {
    using namespace detail;
    const double t = seconds < 0 ? 0 : seconds > 144 ? 144 : seconds;
    const double out = track(kBackOut, t, 0, 1900.0), back = track(kBackIn, t, 0, 300.0) + out;
    const double vx = track(kX, t, 1), vz = track(kZ, t, 1), ax = track(kX, t, 2);
    Pose p;
    p.x = track(kX, t) + track(kSide, t) * back;
    p.y = track(kY, t) + track(kHighIn, t, 0, 1000.0) + track(kLift, t) * (1900.0 + out);
    p.z = track(kZ, t) - back;
    if (t < 16.5) {
        const double leave = track(kLeave, t);
        const double q[3] = {track(kHullX, t), track(kHullY, t), track(kHullZ, t)};
        double w[3];
        packet(t, q, w);
        p.x = w[0] + (p.x - w[0]) * leave;
        p.y = w[1] + (p.y - w[1]) * leave;
        p.z = w[2] + (p.z - w[2]) * leave;
    }
    const double follow = 1 - 0.65 * track(kHeld, t);
    p.yaw = track(kYaw, t) + 0.7 * follow * 57.29577951308232 * std::atan2(vx, std::hypot(vz, 25.0));
    p.pitch = track(kPitch, t);
    p.roll = track(kRoll, t) - 1.1 * follow * ax;
    p.vfov = track(kFov, t);
    return p;
}

struct Basis { double r[3], u[3], f[3]; };
inline Basis basis(const Pose& p) {
    const double d = 0.017453292519943295;
    const double cy = std::cos(p.yaw * d), sy = std::sin(p.yaw * d);
    const double cp = std::cos(p.pitch * d), sp = std::sin(p.pitch * d);
    const double cr = std::cos(p.roll * d), sr = std::sin(p.roll * d);
    const double r0[3] = {cy, 0, -sy}, u0[3] = {-sy * sp, cp, -cy * sp};
    Basis b;
    for (int i = 0; i < 3; ++i) {
        b.r[i] = r0[i] * cr + u0[i] * sr;
        b.u[i] = u0[i] * cr - r0[i] * sr;
    }
    b.f[0] = sy * cp; b.f[1] = sp; b.f[2] = cy * cp;
    return b;
}

}
