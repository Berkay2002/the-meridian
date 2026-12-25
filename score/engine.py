import json, math, os, re, wave
import numpy as np
from scipy import signal
from scipy.ndimage import maximum_filter1d
import samples

SR = 48000
ROOT = str(samples.locate())
CACHE = os.path.join(os.path.dirname(ROOT), "analysis.json")
rng = np.random.default_rng(1144)


def cache_key(path):
    return path.replace("\\", "/").split("/VSCO-2-CE/")[-1]


NOTE = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}
DYN = {"ppp": 0, "pp": 1, "p": 2, "mp": 3, "mf": 4, "f": 5, "ff": 6, "fff": 7}


def midi(name):
    m = re.fullmatch(r"([A-G])([#b]?)(-?\d)", name)
    return NOTE[m[1]] + {"#": 1, "b": -1, "": 0}[m[2]] + 12 * (int(m[3]) + 1)


def read_wav(path):
    with wave.open(path, "rb") as w:
        ch, sw, sr, n = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        raw = w.readframes(n)
    if sw == 2:
        x = np.frombuffer(raw, "<i2").astype(np.float32) / 32768
    elif sw == 3:
        b = np.frombuffer(raw, np.uint8).reshape(-1, 3).astype(np.int32)
        x = ((b[:, 0] | (b[:, 1] << 8) | (b[:, 2] << 16)) << 8 >> 8).astype(np.float32) / 8388608
    else:
        raise ValueError(f"{path}: {sw * 8}-bit not handled")
    x = x.reshape(-1, ch)
    if ch == 1:
        x = np.repeat(x, 2, axis=1)
    if sr != SR:
        g = math.gcd(SR, sr)
        x = signal.resample_poly(x, SR // g, sr // g, axis=0).astype(np.float32)
    return x[:, :2]


def detect_f0(mono):
    n = len(mono)
    seg = mono[n // 4: n // 4 + min(n // 2, SR)]
    if len(seg) < 2048:
        seg = mono
    seg = (seg - seg.mean()) * np.hanning(len(seg))
    ac = np.fft.irfft(np.abs(np.fft.rfft(seg, 2 * len(seg))) ** 2)[: len(seg)]
    if ac[0] <= 0:
        return None
    ac = ac / ac[0]
    lo, hi = SR // 4500, min(SR // 25, len(ac) - 2)
    r = ac[lo:hi]
    thr = 0.85 * r.max()
    pk = np.flatnonzero((r[1:-1] > r[:-2]) & (r[1:-1] >= r[2:]) & (r[1:-1] > thr))
    if not len(pk):
        return None
    i = pk[0] + 1 + lo
    a, b, c = ac[i - 1], ac[i], ac[i + 1]
    return SR / (i + 0.5 * (a - c) / (a - 2 * b + c + 1e-12))


class Sample:
    __slots__ = ("path", "key", "note", "dyn", "rr", "data", "tune", "level", "sus_end")


class Library:

    def __init__(self):
        self.arts = {}
        self.rr = {}
        saved = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
        self.ana = {cache_key(k): v for k, v in saved.items()}
        self.dirty = False

    def save(self):
        if self.dirty:
            json.dump(self.ana, open(CACHE, "w"))
            self.dirty = False

    def register(self, key, folder, prefix="", pitched=True, sustain=True, tune=True, fixed=None):
        out = []
        d = os.path.join(ROOT, folder)
        for f in sorted(os.listdir(d)):
            if not f.lower().endswith(".wav") or not f.startswith(prefix):
                continue
            s = Sample()
            s.path, s.note, s.dyn, s.rr, s.data, s.tune = os.path.join(d, f), None, 0, 0, None, 0.0
            for tok in f[:-4].split("_"):
                if re.fullmatch(r"[A-G]#?-?\d", tok) and s.note is None:
                    s.note = midi(tok)
                elif re.fullmatch(r"v\d", tok):
                    s.dyn = int(tok[1])
                elif tok.lower() in DYN:
                    s.dyn = DYN[tok.lower()]
                elif re.fullmatch(r"(rr)?\d", tok.lower()):
                    s.rr = int(tok[-1])
            s.key = cache_key(os.path.relpath(s.path, ROOT))
            out.append(s)
        if not out:
            raise FileNotFoundError(f"no samples for {key} in {d}")
        for s in out:
            a = self.ana.get(s.key)
            if a is None:
                x = self.load(s)
                mono = x.mean(1)
                env = np.sqrt(signal.resample_poly(mono ** 2, 1, 480).clip(0))
                held = np.flatnonzero(env > 0.3 * np.percentile(env, 90) + 1e-9)
                a = {"f0": detect_f0(mono) if pitched else None,
                     "rms": float(np.sqrt(np.mean(mono[held[0] * 480: held[-1] * 480 + 480] ** 2)) + 1e-9),
                     "peak": float(np.abs(x).max() + 1e-9),
                     "sus_end": int(held[-1] * 480)}
                self.ana[s.key] = a
                self.dirty = True
            s.level = a["rms"] if sustain else a["peak"]
            s.sus_end = a["sus_end"]
        if pitched and all(s.note is None for s in out):
            drums = {}
            drum = lambda s: os.path.basename(s.path).split("_")[0]
            for s in out:
                m = self.load(s).mean(1)[4800: 4800 + SR]
                sp = np.abs(np.fft.rfft(m * np.hanning(len(m)), 4 * SR))
                pitch = 12 * math.log2((np.argmax(sp[240:1200]) + 240) / 4 / 440) + 69
                drums[drum(s)] = min(drums.get(drum(s), 999), pitch)
            for s in out:
                s.note, s.tune = round(drums[drum(s)]), drums[drum(s)] - round(drums[drum(s)])
        elif pitched:
            dev = [12 * math.log2(self.ana[s.key]["f0"] / 440) + 69 - s.note
                   for s in out if self.ana[s.key]["f0"] and s.note is not None]
            off = fixed if fixed is not None else 12 * round(float(np.median(dev)) / 12)
            for s in out:
                f0 = self.ana[s.key]["f0"]
                s.note += off
                s.tune = 0.0
                if tune and f0:
                    e = 12 * math.log2(f0 / 440) + 69 - s.note
                    e -= 12 * round(e / 12)
                    s.tune = e if abs(e) < 0.45 else 0.0
        self.arts[key] = out
        self.save()
        return out

    def load(self, s):
        if s.data is None:
            x = read_wav(s.path)
            thr = np.abs(x).max() * 0.01
            start = max(int(np.argmax(np.abs(x).max(1) > thr)) - 144, 0)
            s.data = x[start:]
        return s.data

    def pick(self, key, note, d, alt=0):
        pool = self.arts[key]
        layers = sorted({s.dyn for s in pool})
        want = layers[min(int(d * len(layers)), len(layers) - 1)]
        if note is None:
            cand = [s for s in pool if s.dyn == want]
        else:
            cost = lambda s: abs(s.note - note) + 2.5 * abs(layers.index(s.dyn) - layers.index(want))
            notes = sorted({s.note for s in pool}, key=lambda n: abs(n - note))
            near = notes[min(alt, len(notes) - 1)]
            cand = [s for s in pool if s.note == near]
            best = min(cost(s) for s in cand)
            cand = [s for s in cand if cost(s) == best]
        i = self.rr.get(key, 0)
        self.rr[key] = i + 1
        return cand[i % len(cand)]


def sustain(x, need, end):
    if need <= end:
        return x
    a, b = int(end * 0.35), int(end * 0.9)
    xf = min((b - a) // 3, SR // 2)
    t = np.linspace(0, 1, xf, dtype=np.float32)[:, None]
    up, down = np.sin(t * np.pi / 2), np.cos(t * np.pi / 2)
    out = [x[:b - xf]]
    have = b - xf
    tail = x[b - xf: b]
    while have < need:
        out.append(tail * down + x[a: a + xf] * up)
        out.append(x[a + xf: b - xf])
        have += b - a - xf
        tail = x[b - xf: b]
    out.append(tail * down[: len(tail)])
    return np.concatenate(out)


def resample(x, ratio, n):
    pos = np.arange(n) * ratio
    pos = pos[pos < len(x) - 1]
    i = pos.astype(np.int64)
    f = (pos - i).astype(np.float32)[:, None]
    return x[i] * (1 - f) + x[i + 1] * f


def fade(n, up=True):
    c = 0.5 - 0.5 * np.cos(np.linspace(0, np.pi, max(n, 2), dtype=np.float32))
    return (c if up else c[::-1])[:, None]


class Stem:
    place = staticmethod(float)

    def __init__(self, name, pan=0.0, depth=0.5, db=-12.0, width=0.5, n=0):
        self.name, self.pan, self.depth, self.width = name, pan, depth, width
        self.gain = 10 ** (db / 20)
        self.buf = np.zeros((n, 2), np.float32)

    def add(self, y, t0):
        t0 = self.place(t0)
        if t0 is None:
            return
        i = int(round(t0 * SR))
        if i < 0:
            y, i = y[-i:], 0
        y = y[: len(self.buf) - i]
        if len(y):
            self.buf[i: i + len(y)] += y

    def placed(self):
        m, s = self.buf.mean(1), (self.buf[:, 0] - self.buf[:, 1]) * 0.5 * self.width
        th = (self.pan + 1) * np.pi / 4
        out = np.stack([m * np.cos(th) * 1.414 + s, m * np.sin(th) * 1.414 - s], 1)
        lag = int(abs(self.pan) * 0.0004 * SR)
        if lag:
            far = 0 if self.pan > 0 else 1
            out[lag:, far] = out[:-lag, far].copy()
            out[:lag, far] = 0
        return out


class Orchestra:
    def __init__(self, seconds, tail=6.0):
        self.lib = Library()
        self.n = int(seconds * SR)
        self.len = self.n + int(tail * SR)
        self.stems = {}
        self.kind = {}
        self.trim = {}

    def seat(self, name, **kw):
        self.stems[name] = Stem(name, n=self.len, **kw)
        return self.stems[name]

    def art(self, key, folder, kind="sus", db=0.0, **kw):
        self.kind[key] = kind
        self.trim[key] = db
        self.lib.register(key, folder, sustain=(kind == "sus"), **kw)

    def note(self, stem, key, note, t0, dur=None, d=0.6, shape=None, legato=False, alt=0,
             att=None, rel=None, db=0.0, human=0.008, cents=4.0, bright=0.0):
        st = self.stems[stem]
        kind = self.kind[key]
        t0 = max(t0 + rng.normal(0, human), 0.0)
        d0 = d * (float(shape(np.array([t0]))[0]) if shape else 1.0)
        s = self.lib.pick(key, note, min(max(d0, 0), 0.999), alt)
        ratio = 1.0
        if note is not None:
            ratio = 2 ** ((note - s.note - s.tune + rng.normal(0, cents) / 100) / 12)
        if st.place(t0) is None:
            return
        x = self.lib.load(s)
        if kind == "sus":
            rel = 0.22 if rel is None else rel
            att = (0.09 if legato else 0.02) if att is None else att
            skip = int(0.07 * SR * ratio) if legato else 0
            n = int((dur + rel) * SR)
            src = sustain(x, int(n * ratio) + skip + 8, s.sus_end)[skip:]
            y = resample(src, ratio, n)
            n = len(y)
            y = y / s.level
            t = t0 + np.arange(n) / SR
            dyn = np.clip(d * (shape(t) if shape else np.ones(n)), 0, 1.2).astype(np.float32)
            f0 = 440 * 2 ** ((note - 69) / 12)
            lp = signal.sosfilt(signal.butter(1, min(max(f0 * 2.5, 500), 4000), fs=SR, output="sos"), y, axis=0)
            b = np.clip(0.35 + 0.9 * dyn + bright, 0, 1)[:, None]
            y = (lp + b * (y - lp)) * (dyn[:, None] ** 1.4)
            a, r = min(int(att * SR), n // 2), min(int(rel * SR), n)
            y[:a] *= fade(a)
            y[n - r:] *= fade(r, False)
        else:
            y = resample(x, ratio, int(len(x) / ratio)) / s.level
            if dur is not None:
                rel = 0.08 if rel is None else rel
                n = min(len(y), int((dur + rel) * SR))
                y = y[:n].copy()
                r = min(int(rel * SR), n)
                y[n - r:] *= fade(r, False)
            y = y * (max(d0, 0.02) ** 1.3)
            if d0 < 0.6:
                fc = 1500 + 12000 * d0 / 0.6
                y = signal.sosfilt(signal.butter(1, fc, fs=SR, output="sos"), y, axis=0)
        st.add((y * (st.gain * 10 ** ((db + self.trim[key]) / 20))).astype(np.float32), t0)

    def raw(self, stem, y, t0, db=0.0):
        st = self.stems[stem]
        st.add((y * st.gain * 10 ** (db / 20)).astype(np.float32), t0)

    def mix(self, ir):
        dry = np.zeros((self.len, 2), np.float32)
        send = np.zeros((self.len, 2), np.float32)
        for st in self.stems.values():
            p = st.placed()
            dry += p * (1.0 - 0.55 * st.depth)
            send += p * (0.22 + 0.5 * st.depth)
        wet = np.stack([signal.fftconvolve(send[:, c], ir[:, c])[: self.len] for c in (0, 1)], 1)
        return dry + wet.astype(np.float32)


def hall_ir(rt=(3.0, 2.5, 1.7), predelay=0.022, length=4.5, seed=7):
    g = np.random.default_rng(seed)
    n = int(length * SR)
    t = np.arange(n) / SR
    ir = np.zeros((n, 2))
    lp = lambda x, fc: signal.sosfilt(signal.butter(2, fc, fs=SR, output="sos"), x)
    for c in (0, 1):
        noise = g.standard_normal(n)
        low = lp(noise, 250)
        mid = lp(noise - low, 2800)
        for band, r in zip((low, mid, noise - low - mid), rt):
            ir[:, c] += band * np.exp(-6.91 * t / r)
        ir[:, c] *= np.clip(t / 0.06, 0, 1) ** 1.5
    ir /= np.sqrt((ir ** 2).sum(0)).mean()
    for k in range(14):
        tt = 0.007 + 0.075 * (k + g.random()) / 14
        amp = 0.28 * (1 - 0.6 * k / 14) * g.choice([-1, 1])
        side = g.random()
        ir[int(tt * SR), 0] += amp * math.cos(side * math.pi / 2)
        ir[int(tt * SR), 1] += amp * math.sin(side * math.pi / 2)
    pre = int(predelay * SR)
    ir = np.concatenate([np.zeros((pre, 2)), ir])[:n]
    return (ir * 0.5).astype(np.float32)


def freeze(x, seconds, window=0.35, seed=3):
    g = np.random.default_rng(seed)
    w = int(window * SR) // 2 * 2
    win = np.hanning(w).astype(np.float32)
    hop = w // 4
    n = int(seconds * SR)
    out = np.zeros((n + w, 2), np.float32)
    mid, span = len(x) // 2, max(len(x) // 4 - w, 1)
    for i in range(0, n, hop):
        p = mid + int(g.integers(-span, span)) if span > 1 else 0
        p = min(max(p, 0), len(x) - w)
        for c in (0, 1):
            sp = np.abs(np.fft.rfft(x[p: p + w, c] * win))
            ph = np.exp(2j * np.pi * g.random(len(sp)))
            out[i: i + w, c] += np.fft.irfft(sp * ph).astype(np.float32) * win
    return out[:n] / (np.abs(out).max() + 1e-9)


def limiter(x, ceiling_db=-3.0, look=0.005, release=0.25):
    c = 10 ** (ceiling_db / 20)
    peak = maximum_filter1d(np.abs(x).max(1), int(look * SR) * 2 + 1)
    g = np.minimum(1.0, c / np.maximum(peak, 1e-9))
    g = -maximum_filter1d(-g, int(release * SR) | 1)
    g = signal.filtfilt(*signal.butter(1, 12, fs=SR), g)
    return x * np.minimum(g, c / np.maximum(np.abs(x).max(1), 1e-9))[:, None]


def write_wav(path, x):
    d = (rng.random(x.shape) - rng.random(x.shape)) / 8388608
    q = np.clip(np.round((x + d) * 8388607), -8388608, 8388607).astype("<i4")
    b = q.view(np.uint8).reshape(-1, 4)[:, :3]
    with wave.open(path, "wb") as w:
        w.setnchannels(2); w.setsampwidth(3); w.setframerate(SR)
        w.writeframes(b.tobytes())
