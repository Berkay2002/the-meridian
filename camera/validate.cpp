#include "path.h"
#include "../src/orbit_track.h"
#include "../src/travellers.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <vector>

namespace validate {

const double kPi = 3.14159265358979323846, kDeg = kPi / 180, kR = 6.0e6, kEnd = 144.0;
const double kAspect = 16.0 / 9.0;

const double kCityTop = 3600;
const double kHalfWidth = 43, kFloor = 4;
const double kLaneFrom = 53, kLaneTo = 76;
const double kHullUp = 39, kHullDrop = 19.1, kHullBow = 391.8, kHullStern = 408.6, kHullSpeed = 51;
const double kHullClear = 3;
const double kBridgeClear = 10;
const double kAccelCity = 220;
const double kAccelPerAlt = 0.45;
const double kFlowMax = 0.70;
const double kOmegaMax = 22;
const double kAlphaMax = 45;
const double kPass[2][2] = {{54.0, 58.5}, {70.8, 75.3}};
const double kOmegaPass = 22, kAlphaPass = 60;
bool inPass(double t) { return (t >= kPass[0][0] && t <= kPass[0][1]) || (t >= kPass[1][0] && t <= kPass[1][1]); }
const double kFovRateMax = 6;
const double kShipLo[3] = {-286, -54, -64}, kShipHi[3] = {208, 62, 64}, kUnit = linerScale;
const double kShipClear = 20;
const double kMoonRadius = 3465800, kDriftLeast = 0.5, kDriftRow = 160;
const int kDriftFrom = 264, kDriftTo = 396, kWholeTo = 330, kCropFrames = 80;
const int kGlanceFrom = 1121, kGlanceTo = 1137, kContactFrom = 1124, kContactTo = 1132, kGoneBy = 1160;
const int kHoldFrom = 2055, kHoldTo = 2100, kCloseFrom = 2072, kLookFrom = 2062, kSteadyTo = 2080, kLookTo = 2086;
const double kHoldPixels = 115, kClosePixels = 180, kPeakPixels = 300, kReach = 5;
const double kGlanceStep = 16, kContactStep = 8, kEyeOverRail = 0.2;

struct V { double x, y, z; };
V operator+(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V operator*(V a, double s) { return {a.x * s, a.y * s, a.z * s}; }
double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
double len(V a) { return std::sqrt(dot(a, a)); }
V vec(const double* a) { return {a[0], a[1], a[2]}; }

const V kCentre{0, -kR, 0};
V pos(const shot::Pose& p) { return {p.x, p.y, p.z}; }
double altitude(V p) { return len(p - kCentre) - kR; }

struct Ndc { double x, y; bool front; };
Ndc project(const shot::Pose& p, V q) {
    const shot::Basis b = shot::basis(p);
    const V d = q - pos(p);
    const double z = dot(d, vec(b.f)), th = std::tan(p.vfov * kDeg / 2);
    return {dot(d, vec(b.r)) / z / (th * kAspect), dot(d, vec(b.u)) / z / th, z > 0};
}

double limb(const shot::Pose& p) {
    const shot::Basis b = shot::basis(p);
    const V oc = kCentre - pos(p);
    auto hits = [&](double a) {
        const V d = vec(b.f) * std::cos(a) + vec(b.u) * std::sin(a);
        const double tca = dot(oc, d);
        return tca > 0 && dot(oc, oc) - tca * tca < kR * kR;
    };
    double lo = -p.vfov * kDeg / 2, hi = -lo;
    if (!hits(lo) || hits(hi)) return 9;
    for (int i = 0; i < 60; ++i) (hits((lo + hi) / 2) ? lo : hi) = (lo + hi) / 2;
    return std::tan(lo) / std::tan(p.vfov * kDeg / 2);
}

struct Peak {
    double v = 0, t = 0;
    void up(double x, double at) { if (x > v) { v = x; t = at; } }
};

struct Run {
    double dt;
    Peak speed, accel, accelOver, flow, omega, alpha, omegaPass, alphaPass, fovRate, jerkRel, alphaJump, heading;
    Peak phaseSpeed[7], phaseAccel[7], phaseOmega[7];
};
const double kPhase[8] = {0, 18, 40, 53, 79, 98, 119, 144};

Run measure(double dt) {
    Run r; r.dt = dt;
    const int n = int(kEnd / dt + 0.5);
    std::vector<shot::Pose> p(n + 1);
    for (int i = 0; i <= n; ++i) p[i] = shot::camera(i * dt);
    std::vector<V> acc(n + 1, V{0, 0, 0}), om(n + 1, V{0, 0, 0});
    for (int i = 0; i < n; ++i) {
        const shot::Basis a = shot::basis(p[i]), b = shot::basis(p[i + 1]);
        V w{0, 0, 0};
        for (auto pr : {std::pair<const double*, const double*>{a.r, b.r}, {a.u, b.u}, {a.f, b.f}})
            w = w + cross(vec(pr.first), vec(pr.second) - vec(pr.first));
        om[i] = w * (0.5 / dt / kDeg);
    }
    for (int i = 1; i < n; ++i) {
        const double t = i * dt;
        const V x = pos(p[i]), v = (pos(p[i + 1]) - pos(p[i - 1])) * (0.5 / dt);
        acc[i] = (pos(p[i + 1]) - x * 2 + pos(p[i - 1])) * (1 / (dt * dt));
        const double alt = altitude(x), sp = len(v), a = len(acc[i]), w = len(om[i]);
        int ph = 0;
        while (ph < 6 && t >= kPhase[ph + 1]) ++ph;
        r.speed.up(sp, t); r.accel.up(a, t); (inPass(t) ? r.omegaPass : r.omega).up(w, t);
        r.phaseSpeed[ph].up(sp, t); r.phaseAccel[ph].up(a, t); r.phaseOmega[ph].up(w, t);
        r.accelOver.up(a / (kAccelCity + kAccelPerAlt * alt), t);
        if (x.y > kCityTop) r.flow.up(sp / alt, t);
        r.fovRate.up(std::fabs(p[i + 1].vfov - p[i - 1].vfov) * (0.5 / dt), t);
        (inPass(t) ? r.alphaPass : r.alpha).up(len(om[i] - om[i - 1]) / dt, t);
        if (t >= kLaneFrom && t <= kLaneTo)
        {
            const Ndc q = project(p[i], x + v);
            r.heading.up(q.front ? std::max(std::fabs(q.x), std::fabs(q.y)) : 9, t);
        }
    }
    for (int i = 2; i < n; ++i) {
        const double t = i * dt, alt = std::max(100.0, altitude(pos(p[i])));
        r.jerkRel.up(len(acc[i] - acc[i - 1]) / dt / alt, t);
        r.alphaJump.up(len((om[i] - om[i - 1]) - (om[i - 1] - om[i - 2])) / (dt * dt), t);
    }
    return r;
}

V aboard(double t, V p) {
    const Cam s = outbound(linerFrame(), float(t));
    const V d = p - V{s.o.x, s.o.y, s.o.z};
    return V{dot(d, {s.r.x, s.r.y, s.r.z}), dot(d, {s.u.x, s.u.y, s.u.z}), dot(d, {s.f.x, s.f.y, s.f.z})} * (1 / kUnit);
}
double shipGap(V q) {
    const double c[3] = {q.x, q.y, q.z};
    double s = 0;
    for (int i = 0; i < 3; ++i) { const double d = std::max({0.0, kShipLo[i] - c[i], c[i] - kShipHi[i]}); s += d * d; }
    return std::sqrt(s);
}
struct Seen { int points; double fastest; };
Seen ship(double t) {
    Seen s{0, 0};
    const shot::Pose a = shot::camera(t), b = shot::camera(t + 1 / 24.0);
    for (int i = 0; i <= 38; ++i) for (int j = 0; j <= 8; ++j) for (int k = 0; k <= 8; ++k) {
        if (i % 38 && j % 8 && k % 8) continue;
        const double q[3] = {kShipLo[0] + 13.0 * i, kShipLo[1] + 14.5 * j, kShipLo[2] + 16.0 * k};
        double w0[3], w1[3];
        shot::detail::packet(t, q, w0); shot::detail::packet(t + 1 / 24.0, q, w1);
        const Ndc m = project(a, vec(w0)), n = project(b, vec(w1));
        if (!m.front || std::fabs(m.x) > 1 || std::fabs(m.y) > 1) continue;
        ++s.points;
        if (n.front) s.fastest = std::max(s.fastest, std::hypot((n.x - m.x) * 960, (n.y - m.y) * 540));
    }
    return s;
}
double planetShare(const shot::Pose& p) {
    const shot::Basis b = shot::basis(p);
    const V oc = kCentre - pos(p);
    const double th = std::tan(p.vfov * kDeg / 2);
    int hit = 0;
    for (int y = 0; y < 36; ++y) for (int x = 0; x < 64; ++x) {
        const V d = vec(b.f) + vec(b.r) * ((x - 31.5) / 32 * th * kAspect) + vec(b.u) * ((y - 17.5) / 18 * th);
        const double tca = dot(oc, d) / len(d);
        hit += tca > 0 && dot(oc, oc) - tca * tca < kR * kR;
    }
    return hit / 2304.0;
}

int failures = 0;
void check(bool ok, const char* fmt, ...) {
    char buf[512];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    std::printf("%s  %s\n", ok ? "PASS" : "FAIL", buf);
    failures += !ok;
}

double crossing(double a, double b, double level, int dir) {
    for (double t = a; t < b; t += 0.001)
        if ((shot::camera(t).y - level) * dir < 0 && (shot::camera(t + 0.001).y - level) * dir >= 0) return t;
    return -1;
}

int run() {
    using shot::camera;
    const double fps = 24;

    std::printf("ANCHORS (metres, degrees; speed m/s; accel m/s^2; alt = height above the planet sphere;\n"
                "limb = height of the planet's edge in the frame centre, -1 bottom to +1 top, 9 = not in frame)\n");
    std::printf("%6s %12s %12s %12s %7s %7s %6s %5s %10s %10s %11s %5s\n",
                "t", "x", "y", "z", "yaw", "pitch", "roll", "vfov", "speed", "accel", "alt", "limb");
    for (double t : {0., 6., 12., 18., 21., 24., 27., 30., 33., 35., 36., 37., 38., 40., 42., 44., 46., 47., 48.,
                     50., 52., 53., 55., 56., 57., 60., 65., 70., 72., 73., 74., 76., 78., 79., 80., 82., 84.,
                     86., 88., 90., 92., 94., 96., 98., 100., 102., 104., 106., 108., 110., 112., 114., 116.,
                     119., 122., 125., 128., 131., 134., 137., 140., 144.}) {
        const shot::Pose p = camera(t);
        const double h = 1e-3, t0 = std::max(0.0, t - h), t1 = std::min(kEnd, t + h);
        const double sp = len(pos(camera(t1)) - pos(camera(t0))) / (t1 - t0);
        const double ac = len(pos(camera(t1)) - pos(p) * 2 + pos(camera(t0))) / (h * h);
        std::printf("%6.1f %12.1f %12.1f %12.1f %7.2f %7.2f %6.2f %5.1f %10.1f %10.1f %11.1f %5.2f\n",
                    t, p.x, p.y, p.z, p.yaw, p.pitch, p.roll, p.vfov, sp, t0 < t && t1 > t ? ac : 0.0,
                    altitude(pos(p)), limb(p));
    }

    std::printf("\nEVENTS\n");
    const double tCloudIn = crossing(20, 40, 4900, -1), tCloudOut = crossing(20, 40, 3800, -1);
    const double tCity = crossing(20, 40, kCityTop, -1), tTops = crossing(20, 45, 3200, -1);
    std::printf("descent: cloud top 4900 at %.2f s, cloud base 3800 at %.2f s, corridor 3600 at %.2f s, 3200 at %.2f s\n",
                tCloudIn, tCloudOut, tCity, tTops);
    double tBal = 0, xBal = -1e9, tLow = 0, yLow = 1e9, tMarketIn = -1, tMarketOut = -1;
    for (double t = 40; t < 53; t += 0.001) if (camera(t).x > xBal) { xBal = camera(t).x; tBal = t; }
    for (double t = 79; t < 100; t += 0.001) {
        const double y = camera(t).y;
        if (y < yLow) { yLow = y; tLow = t; }
        if (y <= 15 && tMarketIn < 0) tMarketIn = t;
        if (y <= 15) tMarketOut = t;
    }
    const shot::Pose pb = camera(tBal);
    std::printf("balcony: closest to the right wall at %.2f s, camera (%.1f, %.1f, %.1f)\n", tBal, pb.x, pb.y, pb.z);
    std::printf("market: y <= 15 from %.2f s (z %.1f) to %.2f s (z %.1f), lowest y %.2f at %.2f s\n",
                tMarketIn, camera(tMarketIn).z, tMarketOut, camera(tMarketOut).z, yLow, tLow);
    std::printf("ascent: y 1450 at %.2f s, 3200 at %.2f s, 3800 at %.2f s, 4900 at %.2f s; y %.1f at 114 s\n",
                crossing(96, 120, 1450, 1), crossing(96, 120, 3200, 1), crossing(96, 120, 3800, 1),
                crossing(96, 120, 4900, 1), camera(114).y);
    std::printf("lane: z %.1f at 53 s to z %.1f at 76 s; carrier centred overhead near z %.1f at 65 s\n",
                camera(53).z, camera(76).z, camera(65).z);
    double tAft = -1, tProw = -1, tGone = 0, hole = 0, shipMin = 1e9, tShip = 0, fastest = 0, tFast = 0;
    for (int i = 0; i <= 45 * 48; ++i) {
        const double t = i / 48.0;
        const V q = aboard(t, pos(camera(t)));
        if (tAft < 0 && q.x <= kShipHi[0]) tAft = t;
        if (tProw < 0 && q.x <= kShipLo[0]) tProw = t;
        if (shipGap(q) < shipMin) { shipMin = shipGap(q); tShip = t; }
        const Seen s = ship(t);
        if (s.points) { hole = std::max(hole, t - tGone); tGone = t; }
        if (s.fastest > fastest) { fastest = s.fastest; tFast = t; }
    }
    std::printf("packet ship: under the drives at %.2f s, past the prow at %.2f s, envelope out of frame at %.2f s\n",
                tAft, tProw, tGone);
    std::printf("packet ship, camera in hull units (aft, dorsal, starboard), gap to the envelope, share of the planet:\n");
    for (double t : {0., 2., 4., 6., 8., 9., 10., 11., 12., 14., 16.}) {
        const V q = aboard(t, pos(camera(t)));
        std::printf("  %4.0f s  frame %3.0f  (%6.1f, %6.1f, %6.1f)  gap %5.1f = %5.1f km  planet %2.0f%%\n", t, t * fps,
                    q.x, q.y, q.z, shipGap(q), shipGap(q) * kUnit / 1000, 100 * planetShare(camera(t)));
    }
    double tBow = -1, tStern = -1, hullGap = 1e9, tHull = 0;
    for (double t = 58; t < 72; t += 0.001) {
        const shot::Pose p = camera(t), h = camera(65);
        const double ahead = p.z - (h.z - kHullSpeed * (t - 65));
        if (ahead < -kHullBow) continue;
        if (tBow < 0) tBow = t;
        if (ahead > kHullStern) break;
        tStern = t;
        const double gap = h.y + kHullUp - kHullDrop - p.y;
        if (gap < hullGap) { hullGap = gap; tHull = t; }
    }
    std::printf("carrier: bow overhead at %.2f s, lowest headroom at %.2f s, stern clears at %.2f s\n", tBow, tHull, tStern);

    const Run a = measure(1.0 / 240), b = measure(1.0 / 960);
    std::printf("\nPEAKS by cue (speed m/s, accel m/s^2, turn deg/s)\n");
    const char* names[7] = {"orbit 0-18", "descent 18-40", "city 40-53", "lanes 53-79",
                            "market 79-98", "ascent 98-119", "recede 119-144"};
    for (int i = 0; i < 7; ++i)
        std::printf("%-15s speed %11.1f @%6.1f   accel %10.1f @%6.1f   turn %5.1f @%6.1f\n", names[i],
                    a.phaseSpeed[i].v, a.phaseSpeed[i].t, a.phaseAccel[i].v, a.phaseAccel[i].t,
                    a.phaseOmega[i].v, a.phaseOmega[i].t);

    std::printf("\nCHECKS\n");
    double stepRel = 0, stepDeg = 0;
    for (int f = 0; f < int(kEnd * fps); ++f) {
        const shot::Pose p0 = camera(f / fps), p1 = camera((f + 1) / fps);
        stepRel = std::max(stepRel, len(pos(p1) - pos(p0)) / std::max(50.0, altitude(pos(p0))));
        stepDeg = std::max({stepDeg, std::fabs(p1.yaw - p0.yaw), std::fabs(p1.pitch - p0.pitch),
                            std::fabs(p1.roll - p0.roll)});
    }
    check(stepRel < 0.5 && stepDeg < 1.5,
          "continuity: largest step per frame %.3f of clearance, %.2f deg", stepRel, stepDeg);
    check(b.jerkRel.v / a.jerkRel.v < 1.3,
          "continuity: jerk bounded, %.3f /s^3 per metre of altitude at 240 Hz, %.3f at 960 Hz (ratio %.2f)",
          a.jerkRel.v, b.jerkRel.v, b.jerkRel.v / a.jerkRel.v);
    check(b.alphaJump.v / a.alphaJump.v < 1.3,
          "continuity: angular jerk bounded, %.1f deg/s^3 at 240 Hz, %.1f at 960 Hz (ratio %.2f)",
          a.alphaJump.v, b.alphaJump.v, b.alphaJump.v / a.alphaJump.v);
    {
        const shot::Pose p0 = camera(-5), p1 = camera(0), p2 = camera(kEnd), p3 = camera(kEnd + 5);
        check(p0.z == p1.z && p2.y == p3.y, "continuity: time is clamped to 0..144");
    }

    double worstX = 0, worstXt = 0, lowY = 1e9, lowYt = 0, minAlt = 1e18, maxPitch = 0;
    double axisErr = 0, marketTime = 0;
    for (int i = 0; i <= int(kEnd * 1000); ++i) {
        const double t = i / 1000.0;
        const shot::Pose p = camera(t);
        if (p.y < kCityTop) {
            if (std::fabs(p.x) > worstX) { worstX = std::fabs(p.x); worstXt = t; }
            if (p.y < lowY) { lowY = p.y; lowYt = t; }
        }
        if (t >= 100 && t <= 115) axisErr = std::max({axisErr, std::fabs(p.x), std::fabs(p.z)});
        if (t >= 79 && t <= 100 && p.y >= 6 && p.y <= 15) marketTime += 0.001;
        minAlt = std::min(minAlt, altitude(pos(p)));
        maxPitch = std::max(maxPitch, std::fabs(p.pitch));
    }
    check(worstX < kHalfWidth, "corridor: |x| <= %.2f m below %.0f m (limit %.0f), worst at %.2f s",
          worstX, kCityTop, kHalfWidth, worstXt);
    check(lowY >= kFloor, "corridor: lowest y %.2f m at %.2f s (floor %.0f)", lowY, lowYt, kFloor);
    check(minAlt > kFloor - 1, "corridor: never below the planet surface, lowest altitude %.2f m", minAlt);
    {
        double gap = 1e9, at = 0;
        auto span = [&](const shot::Pose& p, double t, double lo, double hi, double z, double half) {
            const double dy = std::max({0.0, lo - p.y, p.y - hi}), dz = std::max(0.0, std::fabs(p.z - z) - half);
            const double d = std::hypot(dy, dz);
            if (d < gap) { gap = d; at = t; }
        };
        auto bridge = [&](const shot::Pose& p, double t, double y, double z, double half) { span(p, t, y - 19, y + 14, z, half); };
        for (double t = 44; t <= 90; t += 0.002) {
            const shot::Pose p = camera(t);
            for (int i = 0; i < 9; ++i) {
                bridge(p, t, 1353, -2450 + 267 * i, 19.5);
                if (i % 3) bridge(p, t, 1598, -2333 + 267 * i, 15);
            }
            for (int i = 0; i < 8; ++i) bridge(p, t, 1255 - 131 * i, -439 + 32 * i, 13.5);
            span(p, t, 25, 52, -195, 13);
            if (t < 88) span(p, t, 31, 48, -69, 11);
        }
        check(gap >= kBridgeClear, "skylanes: at least %.1f m from every bridge for 44..90 s, at %.2f s (limit %.0f)",
              gap, at, kBridgeClear);
    }
    {
        double off = 0;
        for (double t = 0; t <= 17; t += 0.01)
            for (double x : {-286.0, 0.0, 345.0}) {
                const double q[3] = {x, -80, 50};
                double w[3];
                shot::detail::packet(t, q, w);
                off = std::max(off, len(aboard(t, vec(w)) - vec(q)) * kUnit);
            }
        check(off < 3, "packet ship: the camera's copy of its orbit matches src/orbit_track.h within %.2f m", off);
    }
    check(shipMin >= kShipClear, "packet ship: at least %.1f hull units (%.2f km) from its envelope for 0..45 s, at %.2f s (limit %.0f)",
          shipMin, shipMin * kUnit / 1000, tShip, kShipClear);
    check(hole < 0.1 && tGone > 9 && tGone < 12, "packet ship: in frame without a break from the first frame to %.2f s, not again before 45 s", tGone);
    check(fastest < 160, "packet ship: its envelope moves at most %.0f px a frame at 1080p, at %.2f s (limit 160)", fastest, tFast);
    {
        double least = 1, moon = 0;
        for (double t = 0; t <= 16; t += 0.05) least = std::min(least, planetShare(camera(t)));
        for (double t = 0; t <= 12; t += 0.05) for (int i = 0; i < 2; ++i) {
            const auto c = satelliteCentre(i);
            const Ndc q = project(camera(t), V{c.x, c.y, c.z});
            moon = std::max({moon, std::fabs(q.x), std::fabs(q.y), q.front ? 0.0 : 9.0});
        }
        check(least > 0.2 && planetShare(camera(0)) > 0.3 && planetShare(camera(12)) > 0.4,
              "framing: planet covers %.0f%% of the first frame, never under %.0f%%, %.0f%% at 12 s",
              100 * planetShare(camera(0)), 100 * least, 100 * planetShare(camera(12)));
        check(moon < 0.95, "framing: both moon centres in frame for 0..12 s, at most %.2f from centre", moon);
    }
    {
        const auto c = satelliteCentre(1);
        int cropped = 0, first = 0, last = 0;
        double slowest = 1e9, at = 0;
        for (int f = kDriftFrom; f <= 480; ++f) {
            const shot::Pose p = camera(f / fps);
            const shot::Basis b = shot::basis(p);
            const V moon = V{c.x, c.y, c.z} - pos(p);
            const double rise = dot(moon, vec(b.u)), depth = dot(moon, vec(b.f)), edge = p.vfov * kDeg / 2;
            const double middle = std::atan2(rise, depth), half = std::asin(kMoonRadius / std::hypot(rise, depth));
            if (middle + half > edge && middle - half < edge) {
                if (!cropped++) first = f;
                last = f;
            }
            if (f > kDriftTo) continue;
            const V o = pos(p) - kCentre;
            V d = vec(b.f) - vec(b.u) * (kDriftRow / 540 * std::tan(p.vfov * kDeg / 2));
            d = d * (1 / len(d));
            const double along = dot(o, d), inside = along * along - dot(o, o) + kR * kR;
            const V ground = pos(p) + d * (-along - std::sqrt(inside));
            const Ndc q = project(camera((f + 1) / fps), ground);
            const double step = inside > 0 ? std::hypot(q.x * 960, q.y * 540 + kDriftRow) : 0;
            if (step < slowest) { slowest = step; at = f; }
        }
        check(first > kWholeTo && cropped <= kCropFrames && cropped == last - first + 1,
              "hold: the large moon is whole until the top edge cuts it for frames %d..%d, %d frames (limit %d)",
              first, last, cropped, kCropFrames);
        check(slowest > kDriftLeast, "hold: the planet never stops, at least %.2f px a frame at 1080p for frames %d..%d, at %.0f (limit %.1f)",
              slowest, kDriftFrom, kDriftTo, at, kDriftLeast);
    }
    check(tBow > 0 && tStern > tBow && hullGap >= kHullClear,
          "skylanes: %.2f m under the lowest point of the carrier at %.2f s (limit %.0f)", hullGap, tHull, kHullClear);
    {
        const struct { double t, v[7]; } ref[] = {
            {16.5, {-57158.3008, 1079567.6100, -1392911.5491, 0.4636, -27.2115, 2.8125, 39.7180}},
            {18, {-45142.2845, 1065949.4936, -1267094.1616, 0.1899, -33.6629, 2.2500, 40.3342}},
            {24, {-1584.1861, 142524.9506, -113948.0289, -0.0000, -67.2219, 0.2051, 45.0000}},
            {33, {0.0000, 6079.3392, -3508.4360, -0.0000, -76.2570, 0.0000, 52.4000}},
            {40, {0.0064, 2980.8093, -2831.0000, 0.0852, -15.9474, -0.4918, 57.0859}},
            {44, {24.4048, 1885.1973, -2775.8724, 13.7241, -12.6893, 0.0000, 52.2857}},
            {45, {33.9579, 1738.0484, -2764.8724, 17.1664, -11.5035, 3.8808, 50.8571}},
            {78, {-0.7652, 1384.0227, -286.3747, 1.2587, -31.9962, -0.2142, 62.8000}},
            {79, {-1.5556, 1216.1155, -256.1075, -0.2548, -46.2497, 0.0000, 62.3785}},
            {90, {3.1538, 9.4338, -75.0000, -4.8567, -6.0000, 0.4817, 48.0067}},
            {92, {5.8084, 9.2351, -55.0000, 1.4965, -4.6667, 1.6257, 48.0000}},
            {95, {2.5455, 8.9371, -25.0000, 3.0998, 7.1127, 0.0000, 48.6380}},
            {98, {0.0203, 40.9375, -0.8971, -0.1434, 54.7610, -0.3230, 55.0000}},
            {105, {0.0000, 2935.1931, 0.0000, 0.0000, 53.1134, 0.0000, 61.5789}},
        };
        double off = 0;
        for (const auto& e : ref) {
            const shot::Pose p = camera(e.t);
            const double v[7] = {p.x, p.y, p.z, p.yaw, p.pitch, p.roll, p.vfov};
            for (int k = 0; k < 7; ++k) off = std::max(off, std::fabs(v[k] - e.v[k]));
        }
        check(off < 1.5e-3, "earlier path: poses at 16.5, 18, 24, 33, 40, 44, 45, 78, 79, 90, 92, 95, 98 and 105 s unchanged, within %.5f", off);
    }
    const double travel = camera(kLaneTo).z - camera(kLaneFrom).z;
    check(travel > 1900 && travel < 2200, "lane: %.0f m of travel along +Z in the lane", travel);
    check(marketTime >= 8, "market: %.1f s with y in 6..15 m", marketTime);
    check(axisErr < 0.01, "ascent: within %.4f m of the axis x=0, z=0 for 100..115 s", axisErr);

    check(a.accelOver.v <= 1, "acceleration: peak is %.0f%% of the budget %.0f m/s^2 + %.2f/s^2 x altitude (at %.2f s)",
          100 * a.accelOver.v, kAccelCity, kAccelPerAlt, a.accelOver.t);
    check(a.flow.v <= kFlowMax, "speed: at most %.3f of the altitude per second above %.0f m (limit %.2f, at %.2f s)",
          a.flow.v, kCityTop, kFlowMax, a.flow.t);

    check(a.omega.v <= kOmegaMax, "turn rate: peak %.2f deg/s at %.2f s (limit %.0f)", a.omega.v, a.omega.t, kOmegaMax);
    check(a.alpha.v <= kAlphaMax, "turn acceleration: peak %.2f deg/s^2 at %.2f s (limit %.0f)",
          a.alpha.v, a.alpha.t, kAlphaMax);
    check(a.omegaPass.v <= kOmegaPass && a.alphaPass.v <= kAlphaPass,
          "near passes: peak turn %.2f deg/s at %.2f s (limit %.0f), %.1f deg/s^2 at %.2f s (limit %.0f)",
          a.omegaPass.v, a.omegaPass.t, kOmegaPass, a.alphaPass.v, a.alphaPass.t, kAlphaPass);
    check(a.fovRate.v <= kFovRateMax, "lens: vfov changes at most %.2f deg/s (limit %.0f)", a.fovRate.v, kFovRateMax);
    check(maxPitch <= 85, "gimbal: |pitch| <= %.1f deg", maxPitch);

    double limbLo = 9, limbHi = -9;
    for (double t = 0; t <= 15; t += 0.05) { limbLo = std::min(limbLo, limb(camera(t))); limbHi = std::max(limbHi, limb(camera(t))); }
    check(limbLo > -0.9 && limbHi < 0.9, "framing: limb in frame for 0..15 s, height %.2f..%.2f of the half frame", limbLo, limbHi);
    double tgt = 0;
    const V entry{0, 0, camera(tCity).z};
    for (double t = 20; t <= 33; t += 0.05) { const Ndc q = project(camera(t), entry); tgt = std::max({tgt, std::fabs(q.x), std::fabs(q.y), q.front ? 0.0 : 9.0}); }
    check(tgt < 0.9, "framing: canyon entry (0,0,%.0f) in frame for 20..33 s, at most %.2f from centre", entry.z, tgt);
    {
        double hLo = 9, hHi = -9, yLo = 1e9, yHi = 0, sink = 0;
        for (double t = 37.5; t <= 39.5; t += 0.05) {
            const shot::Pose p = camera(t);
            hLo = std::min(hLo, limb(p)); hHi = std::max(hHi, limb(p));
            yLo = std::min(yLo, p.y); yHi = std::max(yHi, p.y);
            sink = std::max(sink, (p.y - camera(t + 0.01).y) / 0.01);
        }
        check(tCloudOut > 35.5 && tCloudOut < 36.5 && hLo > 0.3 && hHi < 0.9 && yLo > 3000 && yHi < 3600 && sink < 250,
              "framing: cloud base at %.2f s, then horizon at %.2f..%.2f of the half height for 37.5..39.5 s at y %.0f..%.0f, sinking at most %.0f m/s",
              tCloudOut, hLo, hHi, yLo, yHi, sink);
        const shot::Pose p = camera(47);
        check(len(pos(p) - V{41.0, 1685.0, -2748.0}) < 1 && std::fabs(tBal - 47) < 0.1,
              "framing: balcony beat unchanged, camera (%.1f, %.1f, %.1f) at 47 s, closest at %.2f s", p.x, p.y, p.z, tBal);
    }
    {
        const V eye{45.07, 1683.96, -2738.83};
        const bool subject = std::fabs(eye.x - departures::travellerX) < 0.25 && std::fabs(eye.z - departures::travellerZ) < 0.1;
        auto at = [&](int f) { const Ndc q = project(camera(f / fps), eye); return V{q.x * 960, q.y * 540, q.front ? 0.0 : 1e9}; };
        double step = 0, contact = 0, off = 0, far = 0, over = 1e9;
        for (int f = kGlanceFrom; f <= kGlanceTo; ++f) {
            const V q = at(f), o = pos(camera(f / fps));
            if (f < kGlanceTo) step = std::max(step, len(at(f + 1) - q));
            if (f >= kContactFrom && f < kContactTo) contact = std::max(contact, len(at(f + 1) - q));
            off = std::max(off, len(q));
            far = std::max(far, len(eye - o));
            for (double x : {double(departures::railSide), double(departures::railX)})
                over = std::min(over, o.y + (eye.y - o.y) * (x - o.x) / (eye.x - o.x) - departures::railTop);
        }
        check(subject && step < kGlanceStep && contact < kContactStep && off < 200 && far < 12 && over > kEyeOverRail,
              "gallery: the passenger's eyes move at most %.1f px a frame at 1080p for frames %d..%d (limit %.0f), %.1f px for %d..%d (limit %.0f)",
              step, kGlanceFrom, kGlanceTo, kGlanceStep, contact, kContactFrom, kContactTo, kContactStep);
        std::printf("      they stay within %.0f px of the centre, at most %.1f m away, seen %.2f m over the rail\n", off, far, over);
        int gone = kGlanceTo;
        double jolt = 0;
        while (gone < kGoneBy && std::fabs(at(gone).x) < 960 && std::fabs(at(gone).y) < 540) {
            const double before = len(at(gone) - at(gone - 1));
            jolt = std::max(jolt, before > 0 ? len(at(gone + 1) - at(gone)) / before : 9.0);
            ++gone;
        }
        check(gone > kGlanceTo + 8 && gone < kGoneBy && jolt < 1.25,
              "gallery: they leave the frame at %d, each step at most %.2f times the one before (limit 1.25)", gone, jolt);
    }
    {
        double wall = 1e9, lift = 1e9, deck = 1e9, tWall = 0, tLift = 0, tDeck = 0, enter = 0, leave = 0;
        for (double t = 80; t <= 90; t += 0.001) {
            const V p = pos(camera(t));
            auto box = [&](V lo, V hi) {
                return len({std::max({0.0, lo.x - p.x, p.x - hi.x}), std::max({0.0, lo.y - p.y, p.y - hi.y}),
                            std::max({0.0, lo.z - p.z, p.z - hi.z})});
            };
            if (p.y <= 345 && p.y >= 66) {
                const double d = std::min({p.x + 25, -6 - p.x, p.z + 150, -102 - p.z});
                if (!enter) enter = t;
                leave = t;
                if (d < wall) { wall = d; tWall = t; }
            }
            const double y = 402 - 48 * (t - 82.49), l = box({-4, y - 5, -139}, {4, y + 5, -131});
            const double k = box({-18.5, 5.37, -112}, {-11.3, 7.12, -86});
            if (l < lift) { lift = l; tLift = t; }
            if (k < deck) { deck = k; tDeck = t; }
        }
        check(wall > 4.5 && lift > 8 && deck > 2.5,
              "underworld: %.1f m inside the shaft frame at %.2f s (limit 4.5), in it for %.2f..%.2f s", wall, tWall, enter, leave);
        std::printf("      %.1f m from the freight lift at %.2f s (limit 8), %.2f m from the patrol deck and its rail at %.2f s (limit 2.5)\n",
                    lift, tLift, deck, tDeck);
    }
    {
        int whole = 0, first = 0, last = 0;
        double widest = 0;
        for (int f = 1896; f <= 2016; ++f) {
            const double t = f / fps;
            double lo = 1e9, hi = -1e9, edge = 0;
            for (int i = 0; i < 8; ++i) {
                const Ndc q = project(camera(t), V{i & 1 ? 4. : -4., 402 - 48 * (t - 82.49) + (i & 2 ? 5 : -5), i & 4 ? -131. : -139.});
                lo = std::min(lo, q.x); hi = std::max(hi, q.x);
                edge = std::max({edge, std::fabs(q.x), std::fabs(q.y), q.front ? 0.0 : 9.0});
            }
            if (edge > 1 || 960 * (hi - lo) < 100) continue;
            if (!whole++) first = f;
            last = f;
            widest = std::max(widest, 960 * (hi - lo));
        }
        check(whole >= 14, "lift: whole in frame and over 100 px wide at 1080p for %d frames, %d..%d (limit 14), up to %.0f px",
              whole, first, last, widest);
    }
    {
        auto officer = [&](double t, int k, double h) {
            return V{k ? -13.3 : -12.2, 6.07 + h, -91.4 - 1.25 * (t - 87) - 0.45 * k};
        };
        auto at = [&](int f, int k, double h) {
            const Ndc q = project(camera(f / fps), officer(f / fps, k, h));
            return V{q.x * 960, q.y * 540, q.front ? 0.0 : 1e9};
        };
        double edge = 0, least = 1e9, close = 1e9, peak = 0, step = 0, steady = 0, jolt = 0, reach = 1e9;
        int nearest = 0;
        for (int f = kHoldFrom; f <= kHoldTo; ++f) for (int k = 0; k < 2; ++k) {
            const V head = at(f, k, 1.85), feet = at(f, k, 0);
            const double h = len(head - feet), d = len(officer(f / fps, k, 1.7) - pos(camera(f / fps)));
            for (V q : {head, feet}) edge = std::max({edge, std::fabs(q.x) / 960, std::fabs(q.y) / 540, q.z});
            least = std::min(least, h); peak = std::max(peak, h);
            if (f >= kCloseFrom) close = std::min(close, h);
            const double s = len(at(f + 1, k, 1.7) - at(f, k, 1.7)), s0 = len(at(f, k, 1.7) - at(f - 1, k, 1.7));
            if (f >= kLookFrom && f < kLookTo) step = std::max(step, s);
            if (f >= kLookFrom && f < kSteadyTo) steady = std::max(steady, s);
            if (f > kLookFrom) jolt = std::max(jolt, s - s0);
            if (d < reach) { reach = d; nearest = f; }
        }
        check(edge < 0.98 && least > kHoldPixels && close > kClosePixels && peak > kPeakPixels && reach > kReach,
              "patrol: both officers whole in frame for frames %d..%d, over %.0f px tall at 1080p, over %.0f px from %d, peak %.0f px",
              kHoldFrom, kHoldTo, least, close, kCloseFrom, peak);
        check(step < kGlanceStep && steady < kContactStep && jolt < 12,
              "patrol: their faces move at most %.1f px a frame for %d..%d (limit %.0f), %.1f px for %d..%d (limit %.0f), each step at most %.1f px over the last (limit 12)",
              step, kLookFrom, kLookTo, kGlanceStep, steady, kLookFrom, kSteadyTo, kContactStep, jolt);
        std::printf("      nearest %.1f m at frame %d (limit %.0f), widest point at %.2f of the half frame\n", reach, nearest, kReach, edge);
    }
    check(a.heading.v < 0.95, "framing: the point we fly towards stays in frame for %.0f..%.0f s, at most %.2f from centre at %.2f s",
          kLaneFrom, kLaneTo, a.heading.v, a.heading.t);
    {
        const V tip{0, 6350, 1900}, ring[4] = {{-575, 4900, 1900}, {575, 4900, 1900}, {0, 4900, 1325}, {0, 4900, 2475}};
        double worst = 0, tipLo = 9, tipHi = -9, ringLo = 9;
        for (double t = 110; t <= 119.5; t += 0.05) {
            const shot::Pose p = camera(t);
            const Ndc q = project(p, tip);
            worst = std::max({worst, std::fabs(q.x), std::fabs(q.y)});
            tipLo = std::min(tipLo, q.y); tipHi = std::max(tipHi, q.y);
            for (V r : ring) { const Ndc e = project(p, r); worst = std::max({worst, std::fabs(e.x), std::fabs(e.y)}); ringLo = std::min(ringLo, e.y); }
        }
        check(worst < 0.9, "framing: whole crown in frame for 110..119.5 s: tip at %.2f..%.2f, lowest ring point %.2f, worst %.2f",
              tipLo, tipHi, ringLo, worst);
        const shot::Pose p = camera(114);
        const Ndc tp = project(p, tip), nr = project(p, ring[2]), sun = project(p, pos(p) + V{-0.12, 0.03, 1});
        const double horizon = std::tan(-p.pitch * kDeg) / std::tan(p.vfov * kDeg / 2);
        check(std::fabs(tp.x) < 0.05 && nr.y > -0.85 && horizon > -0.5 && horizon < 0.2,
              "framing: at 114 s camera y %.0f, tip at %.2f, near ring edge at %.2f, cloud horizon at %.2f of the half height",
              p.y, tp.y, nr.y, horizon);
        std::printf("      a sun at direction (-0.12, 0.03, 1) sits at (%.2f, %.2f) in the frame at 114 s\n", sun.x, sun.y);
    }
    double crownOff = 0, limbEndLo = 9, limbEndHi = -9;
    for (double t = 110; t <= kEnd; t += 0.05) { const Ndc q = project(camera(t), V{0, 5550, 1900}); crownOff = std::max({crownOff, std::fabs(q.x), std::fabs(q.y), q.front ? 0.0 : 9.0}); }
    check(crownOff < 0.8, "framing: crown centre (0,5550,1900) in frame for 110..144 s, at most %.2f from centre", crownOff);
    for (double t = 134; t <= kEnd; t += 0.05) { limbEndLo = std::min(limbEndLo, limb(camera(t))); limbEndHi = std::max(limbEndHi, limb(camera(t))); }
    check(limbEndLo > -0.9 && limbEndHi < 0.9 && altitude(pos(camera(kEnd))) > 1.5e6,
          "framing: limb in frame for 134..144 s, height %.2f..%.2f; final altitude %.0f km",
          limbEndLo, limbEndHi, altitude(pos(camera(kEnd))) / 1000);

    {
        const V star{-0.126, -0.4226, 0.8975};
        const auto azimuth = [](const shot::Pose& p) { return std::atan2(p.x, 1900 - p.z) / kDeg; };
        double starLo = 9e9, starHi = 0, limbStep = 0, crownStep = 0, turnLo = 9e9, turnHi = -9e9;
        bool seen = true;
        for (int f = 3360; f < 3456; f++) {
            const shot::Pose a = camera(f / 24.0), b = camera((f + 1) / 24.0);
            const Ndc s0 = project(a, pos(a) + star * 1e9), s1 = project(b, pos(b) + star * 1e9);
            const Ndc c0 = project(a, V{0, 5550, 1900}), c1 = project(b, V{0, 5550, 1900});
            const double starStep = std::hypot((s1.x - s0.x) * 960, (s1.y - s0.y) * 540);
            const double turn = (azimuth(b) - azimuth(a)) * 24;
            seen = seen && s0.front && std::fabs(s0.x) < 1 && s0.y < 1 && s0.y > limb(a);
            starLo = std::min(starLo, starStep); starHi = std::max(starHi, starStep);
            turnLo = std::min(turnLo, turn); turnHi = std::max(turnHi, turn);
            limbStep = std::max(limbStep, std::fabs(limb(b) - limb(a)) * 540);
            crownStep = std::max(crownStep, std::hypot((c1.x - c0.x) * 960, (c1.y - c0.y) * 540));
        }
        check(seen && starLo >= 0.8 && starHi <= 1.3 && turnLo >= 0.8 && turnHi <= 1.2 && limbStep <= 0.1 && crownStep <= 0.25,
              "closing drift: frames 3360..3455 orbit the crown axis at %.2f..%.2f deg/s; at 1080p a star above the limb moves %.2f..%.2f px/frame, the limb at most %.3f, the crown at most %.3f",
              turnLo, turnHi, starLo, starHi, limbStep, crownStep);
    }

    std::printf("\n%s\n", failures ? "VALIDATION FAILED" : "ALL CHECKS PASS");
    return failures ? 1 : 0;
}

}

int main() { return validate::run(); }
