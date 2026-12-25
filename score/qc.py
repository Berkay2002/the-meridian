import os, sys, wave
import numpy as np
from scipy import signal
import cues

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "music.wav")


def read(path):
    with wave.open(path, "rb") as w:
        ch, sw, sr, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        b = np.frombuffer(w.readframes(n), np.uint8).reshape(-1, sw).astype(np.int32)
    return (((b[:, 0] | (b[:, 1] << 8) | (b[:, 2] << 16)) << 8 >> 8) / 8388608).reshape(-1, ch), ch, sw, sr, n


x, ch, sw, sr, n = read(path)
db = lambda v: 20 * np.log10(max(float(v), 1e-9))
rms = lambda a: np.sqrt(np.mean(a ** 2))
win = lambda t0, t1: x[int(t0 * sr): int(t1 * sr)]
fails = []


def check(name, ok, detail):
    print(f"{'ok  ' if ok else 'FAIL'} {name}: {detail}")
    if not ok:
        fails.append(name)


check("format", (ch, sw, sr) == (2, 3, 48000), f"{ch} ch, {sw * 8}-bit, {sr} Hz")
check("length", n == 6912000, f"{n} frames = {n / sr:.3f} s")
peak = np.abs(x).max()
true_peak = np.abs(signal.resample_poly(x, 4, 1, axis=0)).max()
check("sample peak", peak <= 10 ** (-3 / 20) + 1e-4, f"{db(peak):.2f} dBFS at {np.argmax(np.abs(x).max(1)) / sr:.2f} s")
check("true peak (4x)", true_peak <= 10 ** (-2 / 20), f"{db(true_peak):.2f} dBTP")
check("dc offset", abs(x.mean()) < 1e-4, f"{x.mean():.2e}")
check("ends in silence", db(rms(win(143.8, 144))) < -70, f"last 0.2 s {db(rms(win(143.8, 144))):.1f} dBFS")
check("starts clean", db(np.abs(win(0, 0.002)).max()) < -40, f"first 2 ms peak {db(np.abs(win(0, 0.002)).max()):.1f} dBFS")
corr = np.corrcoef(x[:, 0], x[:, 1])[0, 1]
check("stereo", 0.2 < corr < 0.98, f"L/R correlation {corr:.2f}")

print("\nsection            rms dBFS  peak dBFS")
for name, a, c in (("orbit 0-18", 0, 18), ("descent 18-40", 18, 40), ("city 40-53", 40, 53),
                   ("skylanes 53-79", 53, 79), ("markets 79-98", 79, 98), ("rise 98-114", 98, 114),
                   ("crown 114-119", 114, 119), ("return 119-144", 119, 144)):
    print(f"{name:18s} {db(rms(win(a, c))):7.1f} {db(np.abs(win(a, c)).max()):9.1f}")

loud = db(rms(win(53, 79)))
print("\nroom for the sound effects (against the skylanes average, peak below full scale)")
for name, a, c in (("express 37.25-39.2", 37.25, 39.2), ("lift and gallery 46.4-47.7", 46.4, 47.7),
                   ("first courier 55.85", 55.5, 56.4), ("second courier 57.36", 57.0, 57.9),
                   ("under the keel 67.21", 66.0, 68.1), ("tug 72.81", 72.4, 73.4),
                   ("suspended breath 76.4", 76.1, 76.6), ("freight lift 82.6", 82.3, 82.9),
                   ("patrol and gate 85.6-86.4", 85.6, 86.4), ("scale pan 87.85", 87.7, 88.0),
                   ("steam valve 93", 93.1, 93.8)):
    r, pk = db(rms(win(a, c))), db(np.abs(win(a, c)).max())
    check(name, r < loud - 4 and pk < -9, f"rms {r:.1f} dBFS ({r - loud:+.1f} dB), peak {pk:.1f} dBFS")
fall = [db(rms(win(t, t + .25))) for t in np.arange(118.75, 121.5, .25)]
check("the Crown lets go in turn", max(b - c for b, c in zip(fall, fall[2:])) < 5 and fall[-1] < fall[0] - 5,
      " ".join(f"{v:.1f}" for v in fall) + " dBFS from 118.75 s, every quarter second")
slope = [db(rms(win(t, t + .25))) for t in np.arange(17.75, 20.25, .25)]
check("the orbit lets go in turn", max(b - c for b, c in zip(slope, slope[2:])) < 7 and slope[-1] < slope[0] - 12,
      " ".join(f"{v:.1f}" for v in slope) + " dBFS from 17.75 s, every quarter second")
step = db(rms(win(64.0, 64.6))) - db(rms(win(64.95, 65.6)))
check("the drop at 64.65", step > 8, f"{step:.1f} dB")
swing = db(rms(win(78.2, 78.9))) - db(rms(win(76.1, 76.6)))
check("breath to dive", swing > 12, f"{swing:.1f} dB")
inhale = db(rms(win(92.2, 92.75))) - db(rms(win(90.95, 91.4)))
check("the market breathes in", inhale > 5, f"{inhale:.1f} dB")

seg = win(137, 140.5).mean(1)
sp = np.abs(np.fft.rfft(seg * np.hanning(len(seg))))
fr = np.fft.rfftfreq(len(seg), 1 / sr)
names = "C C# D D# E F F# G G# A A# B".split()
pc = np.zeros(12)
m = (fr > 60) & (fr < 3000)
np.add.at(pc, np.round(12 * np.log2(fr[m] / 440) + 69).astype(int) % 12, sp[m] ** 2)
top = [names[i] for i in np.argsort(pc)[::-1][:4]]
check("final chord", set(top[:3]) <= {"D", "A", "E", "F#"}, f"strongest pitch classes {top}")
band = lambda lo, hi: db(np.sqrt((sp[(fr >= lo) & (fr < hi)] ** 2).sum()))
gap = band(280, 680) - max(band(60, 280), band(680, 3000))
check("room for the city", gap < -6, f"280-680 Hz sits {gap:.1f} dB under the rest of the final chord")


def check_depths(stem_path, join_path):
    print("\nunderworld, film 95 to 126 s")
    stem, ch, sw, rate, n = read(stem_path)
    joined = read(join_path)[0]
    opening, closing = 88, 134
    at = lambda t0, t1: joined[round((t0 - opening) * sr): round((t1 - opening) * sr)]
    level = lambda t0, t1: db(rms(at(t0, t1)))
    times = [v for k, v in vars(cues).items() if k.isupper() and k not in ("ADDED", "FADE", "REJOIN")]
    check("cues in order", times == sorted(times) and times[-1] < cues.REJOIN, f"{len(times)} cues")
    check("stem format", (ch, sw, rate, n) == (2, 3, 48000, 1584000), f"{n} frames = {n / rate:.3f} s, film 94 to 127 s")
    under = db(np.abs(stem).max()) - db(peak)
    check("the stem never sets the film's gain", under < -6, f"peak {db(np.abs(stem).max()):.2f} dBFS, {under:.1f} dB from the crown's")

    check("mix runs 88 to 134 s", len(joined) == (closing - opening) * sr, f"{len(joined) / sr:.3f} s")
    before = db(np.abs(at(opening, cues.LEAVE) - win(opening, cues.LEAVE)).max())
    check("up to 95 it is the present score", before < -120, f"largest difference {before:.1f} dBFS")
    story = cues.REJOIN - cues.ADDED
    after = win(story, closing - cues.ADDED)
    gap = db(rms(at(cues.REJOIN, closing) - after)) - db(rms(after))
    check("from 126 it is the present score", gap < -45, f"difference {gap:.1f} dB against the music")
    for name, t, there in (("95", cues.LEAVE, cues.LEAVE), ("126", cues.REJOIN, story)):
        for width in (.25, 1):
            moved = level(t, t + width) - level(t - width, t)
            meant = db(rms(win(there, there + width))) - db(rms(win(there - width, there)))
            check(f"no step at {name}", abs(moved - meant) < 2, f"{moved:+.1f} dB over {width:g} s, {meant:+.1f} dB in the present score")

    half = (cues.RAIL + cues.LAMP_DIES) / 2
    leaving = [level(cues.LEAVE + 1.5, cues.RAIL), level(cues.RAIL, half), level(half + .5, cues.LAMP_DIES)]
    check("the market leaves", leaving[0] > leaving[1] > leaving[2] + 6, " > ".join(f"{v:.1f}" for v in leaving) + " dBFS")
    dark = level(cues.LAMP_DIES + .3, cues.VIEW_OPENS - .15)
    check("a hole before the view", dark < -58, f"{dark:.1f} dBFS")
    view = level(cues.VIEW_OPENS + .4, cues.STREET_OPENS - .5)
    entered = level(cues.THEME_ENTERS, cues.THEME_ENTERS + 2)
    check("the view is as large as the theme's entry", -2 < view - entered < .5, f"{view:.1f} dBFS, {view - entered:+.1f} dB")
    elsewhere = max(level(t, t + 1) for t in np.arange(100, 120.25, .25) if t + 1 <= cues.LAMP_DIES or t >= cues.STREET_OPENS)
    check("nothing from 100 to 121 s is as loud", view - elsewhere > 1.5, f"{view - elsewhere:.1f} dB over the loudest other second")
    tail = level(cues.STREET_OPENS + .1, cues.STREET_OPENS + .5)
    check("the view falls away", view - tail > 12, f"{view - tail:.1f} dB down as the street begins")
    steps = np.array([db(rms(at(t, t + .05))) for t in np.arange(cues.STREET_OPENS, cues.DAYLIGHT, .05)])
    street = steps[: round((cues.BEAM_STRIKES - cues.STREET_OPENS) / .05)].max()
    check("the street is quiet", street < -28, f"loudest 50 ms {street:.1f} dBFS")
    rise = max(b - max(a, -45) for a, b in zip(steps, steps[2:]))
    check("no jump scares", rise < 9, f"steepest rise {rise:.1f} dB in 0.1 s, counted from -45 dBFS")
    weight = level(cues.BEAM_FINDS_US - .4, cues.BEAM_FINDS_US)
    check("the searchlight has weight", weight - level(cues.BEAM_STRIKES + .2, cues.BEAM_STRIKES + .6) > 8, f"{weight:.1f} dBFS when it arrives")
    held = level(cues.BEAM_FINDS_US + 1, cues.BEAM_DIES - .8)
    check("the music holds its breath", held < weight - 22, f"{held:.1f} dBFS, {held - weight:.1f} dB")
    beat = (cues.THEME_ENTERS - cues.DAYLIGHT) / 6
    climb = [level(cues.DAYLIGHT + i * beat, cues.DAYLIGHT + (i + 1) * beat) for i in range(6)]
    climb.append(level(cues.THEME_ENTERS, cues.REJOIN))
    check("the climb gathers", all(b > a - .5 for a, b in zip(climb, climb[1:])), " ".join(f"{v:.1f}" for v in climb) + " dBFS")
    band = signal.sosfilt(signal.butter(4, (1000, 6000), "band", fs=sr, output="sos"), joined, axis=0)
    room = db(rms(band[round((cues.STREET_OPENS + .5 - opening) * sr): round((cues.DAYLIGHT - opening) * sr)]))
    check("room for drips and boots", room < -50, f"1 to 6 kHz at {room:.1f} dBFS from {cues.STREET_OPENS + .5:g} to {cues.DAYLIGHT:g} s")
    line = ""
    for a, c in ((cues.LEAVE + 1.4, cues.RAIL), (cues.RAIL + .2, half), (half + .2, cues.LAMP_DIES),
                 (cues.VIEW_OPENS + .3, cues.DISTRICT_WAKES - .1), (cues.DISTRICT_WAKES + .3, cues.STREET_OPENS - .4),
                 (cues.STREET_OPENS + .5, cues.FIGURE_TURNS - .3), (cues.BEAM_STRIKES + .8, cues.BEAM_FINDS_US),
                 (cues.DAYLIGHT + .1, cues.DAYLIGHT + beat)):
        part = at(a, c).mean(1)
        sp = np.abs(np.fft.rfft(part * np.hanning(len(part)), 1 << 19))
        f = np.fft.rfftfreq(1 << 19, 1 / sr)
        notes = range(26, 33)
        strength = [sum(np.interp(440 * 2 ** ((note - 69) / 12) * h, f, sp) for h in range(1, 9)) for note in notes]
        line += names[notes[int(np.argmax(strength))] % 12] + " "
    check("the bass falls from the market to D", line.split() == ["G#", "F#", "F", "F", "E", "E", "D#", "D"], line)


if len(sys.argv) > 2:
    check_depths(*sys.argv[2:4])
sys.exit(1 if fails else 0)
