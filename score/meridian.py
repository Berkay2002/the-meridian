import os, sys
import numpy as np
from scipy import signal
from scipy.ndimage import maximum_filter1d
from engine import (SR, Orchestra, fade, freeze, hall_ir, limiter, midi, resample, rng, write_wav)
from instruments import ARTS, SEATS

DUR = 144.0
ANCH = [(1, 0), (7, 18), (8, 21.5), (9, 24.8), (10, 27.9), (11, 30.8), (12, 33.5), (13, 36.0),
        (14, 38.1), (15, 40.0), (16, 42.4), (17, 44.8), (18, 47.0), (19, 49.1), (20, 51.1),
        (21, 53.0), (22, 55.0), (23, 57.0), (24, 59.15), (25, 61.63), (26, 63.3), (27, 65.0),
        (28, 66.6), (29, 68.16), (30, 70.2), (31, 72.2), (32, 74.3), (33, 76.65), (34, 79.0),
        (35, 82.6), (36, 85.45), (37, 89.75), (38, 94.2), (39, 98.0), (45, 114.0), (47, 119.0), (53, 144.0)]
BARS, SECS = (np.array(v, float) for v in zip(*ANCH))
pp, p, mp, mf, f, ff, fff = 0.25, 0.35, 0.45, 0.58, 0.72, 0.86, 1.0
MIN = [0, 0, 7, 0, 3, 0, 7, 0, 0, 0, 7, 0, 10, 0, 7, 5]
MAJ = [0, 0, 7, 0, 4, 0, 7, 0, 0, 0, 7, 0, 9, 0, 7, 4]
DMINOR, DHARM, DMAJOR, FMAJOR = [2, 4, 5, 7, 9, 10, 0], [2, 4, 5, 7, 9, 10, 1], [2, 4, 6, 7, 9, 11, 1], [5, 7, 9, 10, 0, 2, 4]

o = Orchestra(DUR)
for name, (pan, depth, db, width) in SEATS.items():
    o.seat(name, pan=pan, depth=depth, db=db, width=width)
for key, (folder, kind, kw) in ARTS.items():
    o.art(key, folder, kind, **kw)
ALT = {"vln2": 1}


def Tb(pos):
    return float(np.interp(pos, BARS, SECS))


def T(bar, beat=1.0):
    return Tb(bar + (beat - 1) / 4)


def hp(*pts):
    ts, vs = [T(b, bt) for b, bt, _ in pts], [v for *_, v in pts]
    return lambda t: np.interp(t, ts, vs)


def hs(*pts):
    ts, vs = zip(*pts)
    return lambda t: np.interp(t, ts, vs)


def N(text):
    return [midi(x) for x in text.split()]


def scale(pcs, lo, hi):
    return [n for n in range(midi(lo), midi(hi) + 1) if n % 12 in pcs]


def line(stem, art, bar, beat, text, d=mf, shape=None, legato=True, tr=0, arch=0.25, div=1, alt=None, out=None, **kw):
    pos, evs = bar + (beat - 1) / 4, []
    for tok in text.split():
        if tok != "|":
            name, b = tok.rsplit(":", 1)
            evs.append((name, pos, float(b) / 4))
            pos += float(b) / 4
    ta, tb = T(bar, beat), Tb(pos)

    def sh(t):
        m = 1 + arch * (np.sin(np.pi * np.clip((t - ta) / (tb - ta), 0, 1)) - 0.5)
        return m * (shape(t) if shape else 1.0)

    alt = ALT.get(stem, 0) if alt is None else alt
    sus, tied = o.kind[art] == "sus", False
    for name, ps, b in evs:
        if name == "r":
            tied = False
            continue
        t0, t1 = Tb(ps), Tb(ps + b)
        if out and ps + b > pos - 1e-6:
            kw["rel"] = out
        for a in range(div):
            o.note(stem, art, midi(name) + tr, t0, (t1 - t0 + 0.07 if legato else (t1 - t0) * 0.9) if sus else None,
                   d=d, shape=sh, legato=legato and tied, alt=alt + a, **kw)
        tied = True


def sing(stem, art, notes, d, shape=None, slur=True, alt=None, **kw):
    alt = ALT.get(stem, 0) if alt is None else alt
    for i, (names, t0, t1) in enumerate(notes):
        for k, n in enumerate(N(names)):
            o.note(stem, art, n, t0, t1 - t0 + (0.07 if slur else 0), d=d, shape=shape, legato=slur and i > 0,
                   alt=alt + k, **kw)


def chord(stem, art, bar, beat, beats, names, d=mp, shape=None, **kw):
    t0, t1 = T(bar, beat), T(bar, beat + beats)
    for n in N(names):
        o.note(stem, art, n, t0, t1 - t0 if o.kind[art] == "sus" else None, d=d, shape=shape,
               alt=ALT.get(stem, 0), **kw)


def ost(who, bar, notes, d, shape=None, b0=1.0, step=0.5, acc=(1.25, 0.8)):
    for i, n in enumerate(notes):
        b = b0 + i * step
        a = acc[0] if abs((b - 1) % 1) < 1e-6 else acc[1]
        for stem, art, tr in who:
            o.note(stem, art, n + tr, T(bar, b), None, d=d * a, shape=shape, human=0.006, alt=ALT.get(stem, 0))


def gait(who, bar, notes, d, shape=None, b0=1.0, step=0.25):
    for i, n in enumerate(notes):
        k = int(round((b0 - 1) / step)) + i
        for stem, art, tr in who:
            o.note(stem, art, n + tr, T(bar, b0 + i * step), None, d=d * (1.3 if k % 8 in (0, 3, 6) else 0.72),
                   shape=shape, human=0.007, alt=ALT.get(stem, 0))


def fig(root, pat, a=0, b=16):
    return [midi(root) + x for x in pat[a:b]]


def hit(key, t, d, stem="perc", note=None, **kw):
    o.note(stem, key, midi(note) if note else None, t, kw.pop("dur", None), d=d, human=0.002, **kw)


def roll(stem, key, note, t0, t1, d0, d1, rate=13.0):
    t = t0
    while t < t1:
        o.note(stem, key, midi(note) if note else None, t, None,
               d=(d0 + (d1 - d0) * (t - t0) / (t1 - t0)) * rng.uniform(0.9, 1.05), human=0.003)
        t += rng.uniform(0.9, 1.1) / rate


def swell(t_peak, length, d):
    s = o.lib.arts["cym.swell"][0]
    x = o.lib.load(s)
    pk = int(np.argmax(maximum_filter1d(np.abs(x).max(1), 4801)))
    a = max(pk - int(length * SR), 0)
    y = x[a: pk + int(0.5 * SR)] / s.level
    r = int(0.5 * SR)
    y[: len(y) // 2] *= fade(len(y) // 2)
    y[-r:] *= fade(r, False)
    o.raw("perc", y * d ** 1.5, t_peak - (pk - a) / SR)


def run(stem, art, notes, t0, t1, d0, d1):
    sus, k = o.kind[art] == "sus", len(notes)
    for i, n in enumerate(notes):
        o.note(stem, art, n, t0 + (t1 - t0) * i / k, (t1 - t0) / k * 1.15 if sus else None,
               d=d0 + (d1 - d0) * i / max(k - 1, 1), legato=i > 0, human=0.004, alt=ALT.get(stem, 0))


def pad(names, t0, t1, d, key="vln", fin=3.0, fout=3.0, seed=0):
    for i, n in enumerate(N(names)):
        s = o.lib.pick(key, n, 0.3)
        x = o.lib.load(s)[: s.sus_end]
        ratio = 2 ** ((n - s.note - s.tune) / 12)
        y = freeze(resample(x, ratio, int(len(x) / ratio)), t1 - t0, seed=seed + i)
        a, r = int(fin * SR), int(fout * SR)
        y[:a] *= fade(a)
        y[-r:] *= fade(r, False)
        o.raw("pad", y * d, t0)


def sub(name, t0, t1, d):
    n = int((t1 - t0) * SR)
    y = np.sin(2 * np.pi * 440 * 2 ** ((midi(name) - 69) / 12) * np.arange(n) / SR)[:, None].repeat(2, 1)
    a = int(0.4 * SR)
    y[:a] *= fade(a)
    y[-a:] *= fade(a, False)
    o.raw("sub", y * d, t0)


VLA, VC, V2 = ("vla", "vla.spic", 0), ("vc", "vc.spic", -12), ("vln2", "vln.spic", 12)

A = hp((1, 1, 0.6), (3, 1, 0.85), (5, 1, 1.0), (6, 3, 1.1), (7, 1, 1.2))
hit("gong", 0.05, 0.3)
hit("bd", 0.0, 0.35)
pad("D5 A5 E6", 0.0, 19.5, 0.8, fin=1.5, fout=4)
pad("A4 D6", 3.0, 19.0, 0.5, key="fl", seed=10)
line("cb", "cb", 1, 1, "D2:8 D2:8 B1:4 G1:2 A1:2", d=mp, shape=A, arch=0)
line("vc", "vc", 1, 1, "D3:8 D3:4 D3:4 B2:4 G2:2 A2:2", d=p, shape=A, arch=0, out=0.5)
line("vc", "vc", 1, 1, "A3:8 A3:4 B3:2 A3:2 F#3:4 G3:2 A3:2", d=p, shape=A, arch=0, alt=1, out=2.3)
line("vla", "vla", 1, 1, "D4:4 E4:4 D4:4 E4:2 C#4:2 D4:4 D4:2 E4:2", d=p, shape=A, arch=0, out=1.7)
line("vln2", "vln", 1, 1, "E5:8 F#5:4 G#5:2 F#5:2 F#5:4 F#5:2 E5:2", d=mp, shape=A, arch=0, out=1.1)
line("vln1", "vln", 1, 3, "A5:6 A5:4 B5:2 A5:2 A5:4 B5:2 C#6:2", d=mp, shape=A, arch=0, out=0.8)
line("harp", "harp", 1, 1, "D2:.5 A2:.5 D3:.5 E3:.5 A3:.5 D4:.5 E4:.5 A4:.5 | "
     "D2:.5 B2:.5 E3:.5 G#3:.5 B3:.5 E4:.5 G#4:.5 B4:.5", d=mp, arch=0.3)
hit("glock", T(1, 4), p, "bells", "E6")
hit("glock", T(2, 4), p, "bells", "A6")
line("hn", "hn", 3, 1, "D3:1 A3:1 B3:1.5 G#3:.5 | E4:2 C#4:1 A3:1 | D3:1 A3:1 B3:1.5 G#3:.5 | F#4:2.5 E4:.5 D4:1",
     d=f, arch=0.35, out=2.7)
line("fl", "fl", 5, 1, "D5:1 A5:1 B5:1.5 G#5:.5 | F#6:2.5 E6:.5 D6:1", d=mp, arch=0.3, out=1.4)
for bar, ch in ((3, "D2 A2 F#3"), (4, "D2 E3 G#3 B3"), (5, "B1 F#2 D3 A3"), (6, "G1 D2 B2 F#3")):
    chord("harp", "harp", bar, 1, 4, ch, d=mp)

B = hp((7, 1, 0.65), (10, 1, 0.85), (12, 1, 1.0), (12, 4, 1.2), (13, 1, 1.15), (14, 1, 1.0), (15, 1, 0.5))
arps = {7: "B3 F#4 B4 F#4 D5 F#4 B4 F#4", 8: "G3 D4 G4 D4 B4 D4 G4 D4", 9: "E3 B3 E4 B3 G4 B3 D4 B3",
        10: "A3 E4 A4 E4 D5 E4 C#5 E4", 11: "F#3 C#4 F#4 C#4 A4 C#4 F#4 C#4", 12: "A3 E4 G4 E4 D5 E4 G4 E4"}
for bar, txt in arps.items():
    ost([VLA] + ([VC] if bar >= 9 else []), bar, N(txt), mp, B)
line("cb", "cb", 7, 1, "B1:4 G1:4 E2:4 A1:4 F#1:4 A1:4", d=mp, shape=B, arch=0)
for bar, n in zip(range(7, 13), N("B1 G1 E2 A1 F#1 A1")):
    for beat in (1, 3):
        o.note("cb", "cb.pizz", n, T(bar, beat), None, d=mf, shape=B)
mel = ("B4:1 F#5:1 G5:1.5 E5:.5 | D6:2 B5:1 G5:1 | E5:1 B5:1 C6:1.5 A5:.5 | E6:2 C#6:1 A5:1 | "
       "F#5:1 C#6:1 D6:1.5 B5:.5 | F#6:2 E6:1 G6:1")
line("vln1", "vln", 7, 1, mel, d=mf, shape=B, arch=0.2)
line("vln2", "vln", 7, 1, mel, d=mp, shape=B, arch=0.2, tr=-12)
line("fl", "fl", 9, 1, mel.split(" | ", 2)[2], d=mp, shape=B)
line("cl", "cl", 11, 1, mel.split(" | ", 4)[4], d=mp, shape=B, tr=-12)
for bar, ch in ((9, "E3 G3 B3"), (10, "E3 A3 C#4"), (11, "F#3 A3 C#4"), (12, "E3 G3 A3 D4")):
    chord("hn", "hn", bar, 1, 4, ch, d=p, shape=B)
chord("tbn", "tbn", 11, 1, 4, "F#2 C#3", d=p, shape=B)
chord("tbn", "tbn", 12, 1, 4, "A2 E3 G3", d=p, shape=B)
chord("tuba", "tuba", 12, 1, 4, "A1", d=p, shape=B)
roll("timp", "timp", "A2", T(12), T(13) - 0.05, 0.25, 0.7)
swell(T(13), 2.5, 0.6)
X = hs((36.0, 1.15), (36.8, 1.05), (37.4, 0.55), (38.8, 0.5), (39.4, 0.6), (40.0, 0.5))
hit("crash", T(13), 0.6, dur=1.2, rel=1.4)
hit("bd", T(13), 0.55)
hit("timp", T(13), 0.75, "timp", "F2")
for stem, art, names, d in (("hn", "hn", "F3 A3 C4", f), ("tbn", "tbn", "F2 C3 F3", mf), ("tuba", "tuba", "F1", mf),
                            ("vc", "vc", "F3 C4", mf), ("cb", "cb", "F2", mf)):
    chord(stem, art, 13, 1, 2, names, d=d, shape=X, rel=0.7)
line("tpt", "tpt", 13, 1, "F4:1 C5:1 D5:1", d=ff, shape=X, arch=0, div=2, out=0.6)
chord("vln1", "vln.trem", 13, 1, 4, "A5 C6", d=mp, shape=X)
chord("vln2", "vln.trem", 13, 1, 4, "F5", d=mp, shape=X)
chord("vla", "vla.trem", 13, 1, 2, "A4 C5", d=mf, shape=X, rel=0.6)
run("harp", "harp", scale(FMAJOR, "F2", "F6"), T(13), T(13, 3), mp, f)
line("bells", "glock", 13, 1, "F6:.5 A6:.5 C7:.5 A6:.5 F6:.5 C6:.5 A5:1", d=mp, arch=0)
line("fl", "fl", 13, 4, "B5:1 | G6:2 E6:1 C#6:1", d=mf, arch=0.3)
line("vln1", "vln", 14, 1, "Bb5:2 A5:2", d=mf, shape=X, arch=0)
line("vln2", "vln", 14, 1, "G5:2 G5:2", d=mf, shape=X, arch=0)
line("vla", "vla", 14, 3, "C#5:2", d=mp, shape=X, att=0.3)
line("vc", "vc", 14, 3, "E4:2", d=mp, shape=X, att=0.3)
line("cb", "cb", 14, 3, "A1:2", d=mp, shape=X, att=0.3)

line("harp", "harp", 15, 1, "D3:.5 A3:.5 D4:.5 F4:.5 A4:.5 F4:.5 D4:.5 A3:.5 | "
     "Bb2:.5 F3:.5 D4:.5 E4:.5 C3:.5 G3:.5 A2:.5 E3:.5 | G2:.5 D3:.5 Bb3:.5 A3:.5", d=mp, arch=0.2)
line("ob", "ob", 15, 1, "D4:1 A4:1 Bb4:1.5 G4:.5 | E5:2 C5:1 A4:1", d=mf, arch=0.4)
Q = hs((40.0, 1.0), (45.8, 1.0), (46.5, 0.6), (47.8, 0.5), (48.4, 0.6))
line("vla", "vla", 15, 1, "F4:4 F4:2 G4:1 E4:1 D4:3", d=pp + 0.04, shape=Q, arch=0, out=0.6)
line("vla", "vla", 15, 1, "A3:4 D4:2 E4:1 C4:1 Bb3:2", d=pp + 0.04, shape=Q, arch=0, out=0.6, alt=1)
line("vc", "vc", 15, 1, "D3:4 Bb2:2 C3:1 A2:1 G2:2", d=pp + 0.04, shape=Q, arch=0, out=0.6)
for bar, beat, n in ((15, 1, "D2"), (16, 1, "Bb1"), (16, 3, "C2"), (16, 4, "A1"), (17, 1, "G1")):
    o.note("cb", "cb.pizz", midi(n), T(bar, beat), None, d=mp)
line("solo", "solo", 17, 1, "D5:1 A5:1 Bb5:1.5 G5:.5 | A5:2.25 G5:.75 F5:.5 E5:.5 | D5:1.5 C5:1 A4:1.5", d=0.5, arch=0,
     shape=hs((44.8, 0.9), (45.8, 1.0), (46.4, 0.65), (47.7, 0.6), (48.3, 1.1), (49.4, 0.9), (51.0, 0.45)), out=0.5)
C = hs((48.2, 0.5), (49.3, 0.8), (51.4, 1.15), (52.3, 1.0), (53.0, 0.7))
line("cb", "cb", 18, 3.25, "D2:1.75 C2:1 Bb1:3 C2:2 A1:2", d=mp, shape=C, arch=0, att=0.3)
line("vc", "vc", 19, 1, "Bb2:4 C3:2 A2:2", d=mp, shape=C, arch=0, att=0.4)
gait([("vla", "vla.pizz", 0)], 19, N("D4 F4 Bb3 F4 D4 F4 Bb3 D4"), mp, C, step=0.5)
run("vla", "vla", scale(DMINOR, "D3", "A4"), T(19, 2.5), T(20, 1), 0.42, 0.62)
run("vln2", "vln", scale(DMINOR, "G4", "C5"), T(20, 1), T(20, 2), 0.55, 0.6)
run("vln1", "vln", scale(DMINOR, "D5", "Bb5"), T(20, 1.9), T(20, 3.4), 0.6, 0.55)
line("vln1", "vln", 20, 3.4, "A5:1.6", d=mf, shape=C, arch=0, out=0.4)
chord("hn", "hn", 19, 1, 4, "D3 F3 Bb3", d=mp, shape=C, att=0.4)
chord("hn", "hn", 20, 1, 2, "C3 E3 G3", d=mp, shape=C)
chord("hn", "hn", 20, 3, 2, "C#3 E3 A3", d=mp, shape=C)
roll("timp", "timp", "A2", T(20, 2), T(21) - 0.1, 0.1, 0.35)

G1 = hs((53.0, 0.9), (54.6, 1.05), (55.2, 0.8), (55.8, 0.35))
gait([VC], 21, fig("D3", MIN), mf, G1)
gait([VC], 22, fig("D3", MIN, 0, 7), mf, G1)
for bar, beat, n in ((21, 1, "D2"), (21, 2.5, "D2"), (21, 4, "F2"), (22, 1, "D2")):
    o.note("cb", "cb.pizz", midi(n), T(bar, beat), None, d=f)
for bar, beat in ((21, 2), (21, 3.5), (21, 4.5), (22, 2)):
    for n in N("A3 F4"):
        o.note("vla", "vla.pizz", n, T(bar, beat), None, d=mf, shape=G1)
line("hn", "hn", 21, 1, "D3:1 A3:1 Bb3:1.5 G3:.5 | E4:2.75", d=ff, arch=0,
     shape=hs((53.0, 0.8), (54.5, 1.05), (55.1, 1.0), (55.8, 0.6), (56.4, 0.3)), out=0.4)
for stem, art, tr in (("fl", "fl.stac", 0), ("cl", "cl.stac", -12)):
    ost([(stem, art, tr)], 22, N("E6 D6 A5 G5 F5 E5"), mf, b0=3.5, step=0.25)
G2 = hs((57.0, 0.42), (58.0, 0.55), (58.6, 0.85), (59.15, 1.1))
chord("vln1", "vln.trem", 23, 1, 4, "D5 F5", d=mf, shape=G2, att=0.5)
gait([VLA], 23, fig("Bb3", MAJ, 4, 16), mf, G2, b0=2)
gait([VC], 23, fig("Bb3", MAJ, 8, 16), mf, G2, b0=3)
o.note("cb", "cb.pizz", midi("Bb1"), T(23), None, d=mf)
line("cb", "cb", 23, 3, "Bb1:2", d=mf, shape=G2, att=0.3)
line("hn", "hn", 23, 3.5, "A3:.5 Bb3:.5 C4:.5", d=f, shape=G2, arch=0)
line("tbn", "tbn", 23, 3.5, "A2:.5 Bb2:.5 C3:.5", d=mf, shape=G2, arch=0)
roll("timp", "timp", "A2", T(23, 3), T(24) - 0.08, 0.15, 0.55)
swell(T(24), 1.1, 0.45)
H = hs((59.15, 0.88), (60.5, 0.9), (61.1, 0.72), (61.65, 0.35))
call = "D4:.5 A4:.5 Bb4:.75 G4:.25 E5:1.9"
line("tpt", "tpt", 24, 1, call, d=ff, shape=H, div=2, arch=0, out=0.5)
line("hn", "hn", 24, 1, call, d=ff, shape=H, tr=-12, div=2, arch=0, out=0.5)
line("tbn", "tbn", 24, 1, call, d=f, shape=H, tr=-12, arch=0, out=0.5)
line("hn", "hn.stac", 24, 1, "D3:.5 A3:.5 Bb3:.75 G3:.25 E4:1", d=mf, shape=H, arch=0)
gait([VLA, VC, V2], 24, fig("G3", MIN, 0, 8) + fig("A3", MAJ, 8, 16), f, H)
chord("vln1", "vln.trem", 24, 1, 2, "Bb5 D6", d=p, shape=H)
chord("vln1", "vln.trem", 24, 3, 2, "A5 C#6", d=p, shape=H)
line("tuba", "tuba", 24, 1, "G1:2 A1:1.9", d=mf, shape=H, arch=0)
line("cb", "cb", 24, 1, "G1:2 A1:1.9", d=f, shape=H, arch=0)
hit("bd", T(24), 0.7)
hit("crash", T(24), 0.5, dur=1.6, rel=1.0)
for beat, n, d in ((1, "G2", 0.75), (2.5, "G2", 0.5), (3, "A2", 0.65), (3.75, "A2", 0.4)):
    hit("timp", T(24, beat), d, "timp", n)
for beat, d in ((1.75, 0.35), (2, 0.45), (2.75, 0.35), (3.5, 0.3), (3.75, 0.2)):
    hit("snare", T(24, beat), d)
W = hs((61.63, 0.5), (62.4, 0.76), (63.4, 0.9), (64.6, 1.12))
climb = "D5:1.5 A5:2.5 | Bb5:1.5 G5:.5 Eb6:1.2"
line("vln1", "vln", 25, 1, climb, d=f, shape=W, div=2, arch=0, out=0.3)
line("ob", "ob", 25, 1, climb, d=mf, shape=W, arch=0, out=0.2)
line("fl", "fl", 26, 1, "Bb5:1.5 G5:.5 Eb6:1.2", d=f, shape=W, arch=0, out=0.2)
for bar, beat, beats, hn, tbn, bass, trem in ((25, 1, 4, "D3 F3 A3", "D3 A3", "D2", "A3 F4"),
                                              (26, 1, 2, "D3 G3 Bb3", "G2 D3", "G1", "Bb3 G4"),
                                              (26, 3, 1.2, "Eb3 G3 Bb3", "Eb2 Bb2", "Eb2", "Bb3 Eb4")):
    last = {"rel": 0.16} if beat == 3 else {}
    chord("hn", "hn", bar, beat, beats, hn, d=f, shape=W, **last)
    chord("tbn", "tbn", bar, beat, beats, tbn, d=mf, shape=W, **last)
    chord("tuba", "tuba", bar, beat, beats, bass, d=mf, shape=W, **last)
    chord("cb", "cb", bar, beat, beats, bass, d=mf, shape=W, **last)
    chord("vla", "vla.trem", bar, beat, beats, trem, d=mf, shape=W, **last)
roll("timp", "timp", "Eb2", T(26, 1.5), T(26, 4.1), 0.12, 0.75)
swell(T(26, 4.15), 1.5, 0.5)
K1 = hs((64.15, 0.8), (64.9, 0.85), (66.5, 0.9), (67.2, 0.8), (68.2, 0.95), (69.2, 0.7), (70.2, 0.3))
dark = "Eb3:3.5 Bb3:2 | B3:1.25 Ab3:.75 F4:5.5"
line("bn.near", "bn", 26, 3, dark, d=0.5, shape=K1, arch=0, out=0.6)
line("cl.near", "cl", 26, 3, dark, d=0.5, shape=K1, arch=0, out=0.6)
KEEL = hs((65.0, 0.6), (66.2, 0.72), (67.2, 0.95), (67.8, 0.75), (68.3, 0.35))
ost([VLA], 27, fig("Eb3", MIN, 0, 8), mp, KEEL)
ost([VLA], 28, fig("Eb3", MIN, 0, 8), mp, KEEL)
chord("vc", "vc.trem", 27, 1, 8, "Eb3 Gb3", d=0.27, shape=KEEL, att=0.8, rel=0.5)
chord("cb", "cb", 27, 1, 8, "Eb2", d=mp, shape=KEEL, att=0.5, rel=0.4)
chord("tbn", "tbn", 27, 1, 8, "Bb2", d=p, shape=KEEL, att=0.8, rel=0.4)
hit("bdrub", T(27, 2), 0.35, dur=2.4, rel=0.5)
chord("vln1", "vln", 28, 1, 4, "Bb5", d=0.25, att=0.9, rel=0.5)
L = hs((68.16, 0.4), (68.6, 0.68), (69.6, 0.88), (71.3, 1.0), (71.9, 0.88), (72.5, 0.5), (73.2, 0.25))
line("vln1", "vln", 29, 1, "F5:2 G5:2", d=mf, shape=L, arch=0, att=0.2)
line("vln2", "vln", 29, 1, "D5:4 C#5:4", d=mf, shape=L, arch=0, att=0.2)
line("vla", "vla", 29, 1, "F4:4 G4:4", d=mf, shape=L, arch=0, att=0.2)
line("vc", "vc", 29, 1, "Bb2:4 A2:4", d=mf, shape=L, arch=0, att=0.2)
line("vc", "vc", 29, 1, "F3:4 E3:4", d=mf, shape=L, arch=0, att=0.2, alt=1)
line("cb", "cb", 29, 1, "Bb1:4 A1:8", d=mf, arch=0, att=0.2,
     shape=hs((68.16, 0.5), (69.6, 1.0), (71.5, 1.0), (72.5, 0.6), (74.2, 0.4)), out=0.8)
answer = "Bb3:1 F4:1 G4:1.5 E4:.5"
line("hn", "hn", 29, 1, answer, d=ff, arch=0.15, shape=hs((68.16, 0.8), (68.7, 1.0), (70.2, 0.9)), out=0.4)
line("hn.far", "hn", 29, 3, answer, d=f, arch=0.15, out=0.6)
line("vln1", "vln", 30, 1, "A4:1 E5:1 F5:1.5 C#5:.5 | E5:1.25", d=f, shape=L, div=2, arch=0, out=0.5)
line("fl", "fl", 30, 1, "A4:1 E5:1 F5:1.5 C#5:.5 | E5:1.25", d=mf, shape=L, arch=0, out=0.5, tr=12)
gait([VLA, VC], 30, fig("A3", MAJ, 0, 15), mf, hs((70.2, 0.5), (71.4, 1.0), (72.1, 0.45)))
chord("tbn", "tbn", 30, 1, 3.6, "A2 E3 G3", d=mp, shape=L, att=0.2, rel=0.5)
roll("timp", "timp", "A2", T(30, 1.5), T(30, 4.2), 0.12, 0.4)
line("ob", "ob", 31, 2.75, "G4:.75 E5:1.5 C#5:1", d=mf, arch=0.3, out=0.4)
for stem, art, beat, beats, n, d in (("cl", "cl", 1, 2.6, "D4", mf), ("vla", "vla", 1.5, 2.1, "A4", mp),
                                     ("ob", "ob", 2, 1.5, "Bb4", mp), ("fl", "fl", 2.5, 1.1, "G5", mp)):
    ta = T(32, beat)
    o.note(stem, art, midi(n), ta, T(32, beat + beats) - ta, d=d, att=0.12, rel=0.5,
           shape=hs((ta, 0.8), (ta + 0.35, 1.0), (76.0, 0.3), (76.6, 0.15)))
o.note("solo", "solo", midi("E6"), T(32, 2.8), T(32, 4.7) - T(32, 2.8), d=0.6, att=0.12, rel=0.35,
       shape=hs((75.4, 0.9), (75.8, 0.9), (76.5, 0.4)))
D3 = hs((76.65, 0.45), (77.4, 0.7), (78.2, 0.92), (78.8, 0.94), (79.0, 0.85))
fall = "D4:.5 A4:.5 Bb4:.75 G4:.25 E5:1 C#5:.95"
line("tpt", "tpt", 33, 1, fall, d=ff, shape=D3, div=2, arch=0, out=0.4)
line("hn", "hn", 33, 1, fall, d=ff, shape=D3, tr=-12, div=2, arch=0, out=0.4)
line("hn", "hn.stac", 33, 1, "D3:.5 A3:.5 Bb3:.75 G3:.25 E4:1", d=mf, shape=D3, arch=0)
for beat, beats, tbn, bass, trem in ((1, 1, "D3 F3 A3", "D2", "D4 A4"), (2, 1, "D3 G3 Bb3", "G1", "D4 G4"),
                                     (3, 1.95, "A2 E3 G3", "A1", "C#4 G4")):
    chord("tbn", "tbn", 33, beat, beats, tbn, d=f, shape=D3)
    chord("tuba", "tuba", 33, beat, beats, bass, d=f, shape=D3)
    chord("cb", "cb", 33, beat, beats, bass, d=f, shape=D3)
    chord("vla", "vla.trem", 33, beat, beats, trem, d=mf, shape=D3)
run("vln1", "vln", scale(DMINOR, "D5", "E6")[::-1], 76.95, 77.85, 0.5, 0.75)
run("vln2", "vln", scale(DMINOR, "A4", "A5")[::-1], 77.3, 78.1, 0.6, 0.8)
run("vln1", "vln", scale(DHARM, "E5", "G6")[::-1], 77.85, 78.6, 0.72, 0.82)
run("fl", "fl", scale(DHARM, "E5", "G6")[::-1], 77.85, 78.6, 0.7, 0.85)
run("vln2", "vln", scale(DHARM, "G3", "A4")[::-1], 78.1, 78.8, 0.8, 0.95)
run("vc", "vc", scale(DHARM, "A2", "E4")[::-1], 78.1, 78.95, 0.7, 0.85)
roll("timp", "timp", "A2", 77.0, 78.92, 0.08, 0.9)
roll("perc", "snare", None, 77.6, 78.92, 0.06, 0.5, rate=17)
swell(T(34), 2.0, 0.7)
Z = hs((79.0, 0.8), (79.8, 0.5), (80.7, 0.12))
line("vln2", "vln.trem", 34, 1, "D5:.8 C5:.8 Bb4:.5", d=f, shape=Z, arch=0, out=0.5)
line("vla", "vla.trem", 34, 1, "D4:.8 C4:.8 Bb3:.5", d=f, shape=Z, arch=0, out=0.5)

hit("bd", T(34), 0.6)
STEEL = hs((79.0, 0.7), (80.7, 0.85), (81.9, 1.0), (82.45, 0.5), (82.95, 0.55), (83.6, 0.95), (84.3, 0.7), (84.95, 0.2))
sing("cb", "cb", [("Bb1", 79.0, 84.95)], mp, STEEL, att=0.3, rel=0.7, bright=-0.3)
sing("vc", "vc", [("Bb2", 79.0, 84.95)], p, STEEL, att=0.6, rel=0.7, bright=-0.3)
sing("vc", "vc", [("F3", 79.6, 83.15), ("Gb3", 83.15, 84.95)], p, STEEL, att=0.8, rel=0.7, bright=-0.3, alt=1)
under = [("Bb3", 80.75, 81.7), ("F4", 81.7, 83.15), ("Gb4", 83.15, 84.0), ("Eb4", 84.0, 84.95)]
sing("cl", "cl", under, mp, STEEL, att=0.2, rel=0.7)
sing("vla", "vla", under, p, STEEL, att=0.4, rel=0.7, bright=-0.3)

sing("cl", "cl", [("F4", 86.5, 86.92), ("D5", 86.92, 87.6)], 0.5, hs((86.5, 0.7), (87.05, 1.0), (87.65, 0.45)),
     att=0.12, rel=0.5)

OPEN = hs((87.5, 0.35), (88.8, 1.0), (90.3, 0.9), (90.9, 0.45))
sing("vla", "vla", [("D4 A4", 87.5, 90.9)], p, OPEN, att=0.9, rel=0.5)
sing("vc", "vc", [("Bb2 F3", 87.5, 90.9)], p, OPEN, att=0.9, rel=0.5)
pad("Bb4 F5 A5 E6", 87.3, T(38, 3), 0.7, seed=20)
pad("D5 A5", 87.6, T(38, 2), 0.4, key="fl", seed=30)
STEP = T(36, 4) - T(36, 3.5)
for i, (n, d) in enumerate((("Bb1", 0.5), ("F2", 0.4), ("Bb1", 0.5), ("F2", 0.4), ("D2", 0.32))):
    o.note("cb", "cb.pizz", midi(n), T(36, 3.5 + i / 2), None, d=d, human=0.004)
for i, names in enumerate(("D4 F4", "D4 A4", "C4 E4")):
    for n in N(names):
        o.note("harp", "harp", n, T(36, 3.5 + i / 2) + STEP * 2 / 3, None, d=0.3, human=0.006)
line("tpt", "tpt.harmon", 36, 3.5, "Bb3:.5 F4:.5 G4:.75 E4:.75", d=mp, arch=0.3, out=0.5,
     shape=hs((88.1, 0.9), (89.3, 1.0), (90.1, 0.9), (90.9, 0.35)))

IN = hs((90.95, 0.25), (91.9, 0.55), (92.55, 0.85), (92.8, 0.75))
for stem, art, first, second, d in (("cb", "cb", "Bb1", "A1", p), ("vc", "vc", "Bb2 G3", "A2 F3", mp),
                                    ("vla", "vla", "C4 E4", "C4 F4", mp), ("vln2", "vln", "G4", "A4", mp),
                                    ("vln1", "vln", "E5", "C6", mp), ("cl", "cl", "E4", "F4", p),
                                    ("ob", "ob", "G4", "C5", p)):
    sing(stem, art, [(first, 91.0, 91.9), (second, 91.9, 92.8)], d, IN, att=0.5, rel=0.35)
sing("fl", "fl", [("C6", 91.95, 92.8)], p, IN, att=0.25, rel=0.35)
sing("hn", "hn", [("A3", 91.9, 92.8)], pp, IN, att=0.4, rel=0.35)

settle = [("A4", 93.9, 94.95), ("F4", 94.95, 96.1)]
SET = hs((93.9, 0.6), (94.5, 1.0), (95.3, 0.8), (96.1, 0.4))
sing("cl", "cl", settle, p, SET, att=0.2, rel=0.6)
sing("vla", "vla", settle, pp, SET, att=0.35, rel=0.6)

rng.bit_generator.state = {"bit_generator": "PCG64", "has_uint32": 0, "uinteger": 0, "state": {
    "state": 339962283400654279894054400049119682650, "inc": 269495061832415119125221464476742133571}}
o.lib.rr = {"gong": 2, "bd": 7, "vln": 107, "fl": 46, "cb": 34, "vc": 28, "vla": 24, "harp": 96, "glock": 13, "hn": 89,
            "vla.spic": 268, "vc.spic": 212, "cb.pizz": 18, "cl": 14, "tbn": 44, "tuba": 17, "timp": 120, "crash": 4,
            "tpt": 31, "vln.trem": 17, "vla.trem": 2, "ob": 12, "solo": 9, "vln.spic": 140, "snare": 102,
            "tpt.stac": 51, "bn": 7, "brake": 2, "anvil": 2, "tri": 2, "tpt.harmon": 7}
hit("bdrub", T(38), 0.3)
V = hp((38, 2, 0.3), (38, 4, 0.8), (39, 1, 1.3))
chord("vla", "vla.trem", 38, 2, 3, "D4 G4", d=mp, shape=V, att=0.6, rel=0.3)
chord("vln2", "vln.trem", 38, 2, 3, "Bb4 D5", d=mp, shape=V, att=0.6, rel=0.3)
line("cb", "cb", 38, 1, "Bb1:2 A1:2", d=p, arch=0)
roll("timp", "timp", "G2", T(38, 3), T(39) - 0.05, 0.15, 0.5)
swell(T(39), 2.0, 0.5)

R = hp((39, 1, 0.8), (41, 1, 0.95), (43, 1, 1.1), (45, 1, 1.35))
rise = {39: "G2 D3 G3 Bb3 D4 Bb3 G3 D3", 40: "A2 F3 A3 C4 F4 C4 A3 F3", 41: "Bb2 F3 Bb3 D4 F4 D4 Bb3 F3",
        42: "C3 G3 C4 E4 G4 E4 C4 G3", 43: "A2 E3 A3 D4 E4 D4 A3 E3", 44: "A2 E3 A3 C#4 E4 G4 E4 C#4"}
for bar, txt in rise.items():
    who = [("vc", "vc.spic", 0)] + ([("vla", "vla.spic", 12)] if bar >= 40 else []) \
        + ([("vln2", "vln.spic", 24)] if bar >= 42 else [])
    if bar >= 43:
        ost(who, bar, N(txt) * 2, mf, R, step=0.25)
    else:
        ost(who, bar, N(txt), mf, R)
line("hn", "hn", 39, 1, "G3:1 D4:1 Eb4:1.5 C4:.5 | A3:1 E4:1 F4:1.5 D4:.5", d=mf, shape=R, div=2, arch=0.15)
line("cl", "cl", 40, 1, "A3:1 E4:1 F4:1.5 D4:.5", d=mf, shape=R, arch=0.15)
line("bn", "bn", 40, 1, "A2:1 E3:1 F3:1.5 D3:.5", d=mf, shape=R, arch=0.15)
line("tpt", "tpt", 41, 1, "Bb3:1 F4:1 G4:1.5 E4:.5 | C4:1 G4:1 A4:1.5 F#4:.5 | A4:1 D5:1 E5:2 | A4:1 E5:1 G5:1 A5:1",
     d=mf, shape=R, div=2, arch=0.1)
line("hn", "hn", 41, 1, "Bb3:1 F4:1 G4:1.5 E4:.5", d=mf, shape=R, arch=0.1)
line("vln1", "vln", 42, 1, "C5:1 G5:1 A5:1.5 F#5:.5 | A5:1 D6:1 E6:2 | A5:1 E6:1 G6:1 A6:1", d=mf, shape=R, div=2, arch=0.1)
line("fl", "fl", 42, 1, "C6:1 G6:1 A6:1.5 F#6:.5 | A5:1 D6:1 E6:2 | A5:1 E6:1 G6:1 A6:1", d=mf, shape=R, arch=0.1)
line("ob", "ob", 42, 1, "C5:1 G5:1 A5:1.5 F#5:.5 | A4:1 D5:1 E5:2 | A4:1 E5:1 G5:1 A5:1", d=mf, shape=R, arch=0.1)
for bar, ch in ((39, "D5 G5"), (40, "C5 F5"), (41, "D5 F5")):
    chord("vln1", "vln.trem", bar, 1, 4, ch, d=p, shape=R)
line("cb", "cb", 39, 1, "G1:4 A1:4 Bb1:4 C2:4 A1:8", d=mf, shape=R, arch=0)
line("tuba", "tuba", 41, 1, "Bb1:4 C2:4 A1:8", d=mp, shape=R, arch=0)
for bar, ch in ((41, "Bb2 F3 D4"), (42, "C3 G3 E4"), (43, "A2 E3 D4"), (44, "A2 E3 G3 C#4")):
    chord("tbn", "tbn", bar, 1, 4, ch, d=mp, shape=R)
chord("hn", "hn", 42, 1, 4, "E3 G3 C4", d=mp, shape=R)
chord("hn", "hn", 43, 1, 4, "A3 D4 E4", d=mf, shape=R)
chord("hn", "hn", 44, 1, 4, "A3 C#4 E4 G4", d=mf, shape=R)
for bar, n in ((39, "G2"), (40, "A2"), (41, "Bb2"), (42, "C3")):
    hit("timp", T(bar), 0.6, "timp", n)
roll("timp", "timp", "A2", T(43), T(45) - 0.05, 0.3, 1.0)
roll("perc", "snare", None, T(44), T(45) - 0.05, 0.15, 0.75, rate=17)
swell(T(45), 3.0, 0.85)
run("harp", "harp", scale(DMAJOR, "A2", "A6"), T(44, 3), T(45) - 0.03, mp, ff)
K = hp((45, 1, 1.0), (46, 3, 1.0), (47, 1, 0.8))
hit("crash", T(45), 1.0, db=4)
hit("bd", T(45), 1.0)
hit("timp", T(45), 1.0, "timp", "D2")
hit("timp", T(45, 3), 0.8, "timp", "D2")
hit("timp", T(46), 0.9, "timp", "D2")
hit("timp", T(46, 3), 0.8, "timp", "A2")
crown = "D5:1 A5:1 B5:1.5 G#5:.5 | E6:2 C#6:1 A5:1"
line("vln1", "vln", 45, 1, crown, d=fff, shape=K, div=2, arch=0.1, out=1.0)
line("vln2", "vln", 45, 1, crown, d=ff, shape=K, tr=-12, arch=0.1, out=1.6)
line("fl", "fl", 45, 1, crown, d=ff, shape=K, arch=0.1, out=1.2)
line("ob", "ob", 45, 1, crown, d=ff, shape=K, tr=-12, arch=0.1, out=1.6)
line("tpt", "tpt", 45, 1, crown, d=fff, shape=K, tr=-12, div=2, arch=0.1, out=2.6)
line("bells", "glock", 45, 1, crown, d=f, tr=12, arch=0)
chord("hn", "hn", 45, 1, 4, "D3 F#3 A3 D4", d=ff, shape=K)
chord("hn", "hn", 46, 1, 2, "E3 G#3 B3 D4", d=ff, shape=K)
for name, out in (("E3", 2.4), ("A3", 3.2), ("C#4", 1.6)):
    chord("hn", "hn", 46, 3, 2, name, d=ff, shape=K, rel=out)
chord("tbn", "tbn", 45, 1, 4, "D2 A2 F#3", d=ff, shape=K)
chord("tbn", "tbn", 46, 1, 2, "D2 B2 E3", d=ff, shape=K)
for name, out in (("C#3", 1.0), ("E3", 2.0), ("A3", 3.0)):
    chord("tbn", "tbn", 46, 3, 2, name, d=ff, shape=K, rel=out)
line("tuba", "tuba", 45, 1, "D2:6 C#2:2", d=ff, shape=K, arch=0, out=0.7)
line("cb", "cb", 45, 1, "D2:6 C#2:2", d=fff, shape=K, arch=0, out=0.6)
ost([VLA, VC], 45, fig("D3", MAJ), f, K, step=0.25)
ost([VLA, VC], 46, fig("D3", MAJ, 0, 8) + fig("A3", MAJ, 8, 16), f, K, step=0.25)
chord("harp", "harp", 45, 1, 4, "D2 A2 D3 F#3 A3 D4 F#4 A4 D5", d=f)
sub("D1", T(45), T(46, 3), 0.5)

G = hp((47, 1, 1.0), (48, 1, 0.85), (49, 1, 0.7), (51, 1, 0.55), (52, 3, 0.4))
line("vln1", "vln", 47, 1, "D5:1 A5:1 B5:1.5 G#5:.5 | F#6:2.5 E6:.5 D6:1", d=mf, shape=G, arch=0.3)
line("vla", "vla", 47, 1, "D4:1 A4:1 B4:1.5 G#4:.5 | F#5:2.5 E5:.5 D5:1", d=mp, shape=G, arch=0.3)
line("solo", "solo", 48, 1, "F#6:2.5 E6:.5 D6:1", d=mp, arch=0.3)
line("fl", "fl", 48, 1, "F#6:2.5 E6:.5 D6:1", d=pp, arch=0.3)
line("vln2", "vln", 47, 1, "A4:4 B4:4", d=mp, shape=G, arch=0)
line("vc", "vc", 47, 1, "F#3:4 D3:4", d=mp, shape=G, arch=0)
line("vc", "vc", 47, 1, "B2:4 G2:4", d=mp, shape=G, arch=0, alt=1)
line("cb", "cb", 47, 1, "B1:4 G1:4", d=mp, shape=G, arch=0)
chord("hn", "hn", 47, 1, 4, "B2 F#3 A3", d=p, shape=G, att=0.2)
chord("hn", "hn", 48, 1, 4, "B2 D3 G3", d=pp, shape=G, att=0.2)
line("harp", "harp", 47, 1, "B1:.5 F#2:.5 B2:.5 D3:.5 F#3:.5 A3:.5 D4:.5 F#4:.5 | "
     "G1:.5 D2:.5 G2:.5 B2:.5 D3:.5 F#3:.5 A3:.5 D4:.5", d=mp, arch=0.2)
line("hn", "hn", 49, 1, "D3:1 A3:1 B3:1.5 G#3:.5 | E4:3.5", d=mp, arch=0.3,
     shape=hp((49, 1, 1.0), (50, 1, 1.0), (50, 4.5, 0.35)), rel=1.2)
line("cb", "cb", 49, 1, "D2:8", d=mp, shape=G, arch=0)
line("vc", "vc", 49, 1, "D3:8", d=p, shape=G, arch=0)
line("vc", "vc", 49, 1, "A3:8", d=p, shape=G, arch=0, alt=1)
line("vla", "vla", 49, 1, "E4:5", d=p, arch=0, shape=hp((49, 1, 1.0), (50, 2, 0.3)), rel=1.0)
line("vln2", "vln", 49, 1, "G#4:4 A4:3", d=p, arch=0, shape=hp((49, 1, 1.0), (50, 4, 0.3)), rel=1.0)
line("vln1", "vln", 49, 1, "B5:4 A5:4", d=p, shape=G, arch=0)
pad("A5 E6", T(49), 142.6, 0.9, fin=5, fout=4, seed=40)
pad("D6", T(50), 142.6, 0.5, key="fl", fin=5, fout=4, seed=50)
for t, n, d in ((T(49, 3), "E6", 0.3), (T(50, 2), "A6", 0.25), (T(50, 4), "F#6", 0.28),
                (T(51, 3), "E7", 0.2), (T(52), "F#6", 0.25)):
    hit("glock", t, d, "bells", n)
hit("tri", T(50), 0.15)
END = T(52, 1.8)
fin = hp((51, 1, 1.0), (52, 1, 0.8), (52, 1.8, 0.6))
for stem, key, n, d, alt in (("cb", "cb", "D2", mp, 0), ("vc", "vc", "A2", p, 0), ("vc", "vc", "D3", pp, 1),
                             ("vln2", "vln", "A5", p, 1), ("vln1", "vln", "E6", p, 0),
                             ("solo", "solo", "F#6", 0.3, 0)):
    o.note(stem, key, midi(n), T(51), END - T(51), d=d, shape=fin, att=0.8, rel=1.6, alt=alt, legato=True,
           bright=-0.35 if midi(n) < 60 else 0.0)
line("harp", "harp", 51, 1, "D2:1 A2:1 D3:1 A3:1", d=p, arch=0)
hit("harp", T(52), 0.3, "harp", "D6")


def console():
    mix = o.mix(hall_ir())
    mix = signal.sosfilt(signal.butter(2, 22, "high", fs=SR, output="sos"), mix, axis=0)
    mix += 0.5 * signal.sosfilt(signal.butter(1, 6000, "high", fs=SR, output="sos"), mix, axis=0)
    return mix[: o.n] / 2.520309413935868


if __name__ == "__main__":
    mix = console()
    raw = 20 * np.log10(np.abs(mix).max())
    mix = limiter(mix, -3.0)
    k = int(0.4 * SR)
    mix[-k:] *= fade(k, False)
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "music.wav")
    write_wav(out, mix)
    print(f"wrote {out}: {len(mix)} frames, peak {20 * np.log10(np.abs(mix).max()):.2f} dBFS, limiting {raw + 3:.1f} dB")
    if "--stems" in sys.argv:
        wins = (("orbit", 6, 18), ("desc", 27, 36), ("cloud", 36, 38), ("city", 40, 47), ("sky", 53, 55.5),
                ("open", 59.2, 61), ("hull", 62, 64.6), ("keel", 65.2, 68), ("light", 68.5, 72), ("float", 74.3, 76), ("dive", 76.7, 79),
                ("shaft", 80.7, 84.9), ("porter", 88, 90.6), ("breath", 91, 92.8), ("settle", 93.9, 96), ("rise", 106, 114), ("crown", 114, 119),
                ("retn", 119, 127), ("final", 136, 141))
        print("stem  " + "".join(f"{w[0]:>7s}" for w in wins))
        for st in o.stems.values():
            row = [10 * np.log10((st.buf[int(a * SR): int(c * SR)] ** 2).mean() + 1e-12) for _, a, c in wins]
            print(f"{st.name:6s}" + "".join(f"{v:7.1f}" if v > -90 else "      ." for v in row))
