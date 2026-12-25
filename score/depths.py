import sys
from pathlib import Path
import numpy as np
import engine
from cues import (ADDED, BEAM_DIES, BEAM_FINDS_US, BEAM_STRIKES, DAYLIGHT, DISTRICT_WAKES, DOOR_SHUTS, FADE,
                  FIGURE_TURNS, LAMP_DIES, LEAVE, RAIL, REJOIN, STREET_OPENS, STREET_PASSED, THEME_ENTERS, VIEW_OPENS)

SEED = 95126
EARLY = 0.04
SETTLED = 4.0
PREVIEW = 88.0, 134.0


def film_clock(story):
    if story < LEAVE:
        return story
    film = story + ADDED
    return film if THEME_ENTERS - EARLY <= film < REJOIN + FADE / 2 + SETTLED else None


engine.Stem.place = staticmethod(film_clock)
import meridian as score
from meridian import SR, N, console, hit, hs, limiter, midi, o, pad, rng, roll, sing, sub, swell, write_wav

engine.Stem.place = staticmethod(float)
assert score.T(39) + ADDED == THEME_ENTERS
rng.bit_generator.state = np.random.default_rng(SEED).bit_generator.state
o.lib.rr.clear()

o.seat("above", pan=0.1, depth=1.4, db=-15, width=0.4)
o.seat("deep", pan=0.55, depth=1.4, db=-21.5, width=0.6)
o.seat("deep.near", pan=-0.18, depth=0.1, db=-18.5, width=0.3)
o.art("hn.mute", "Brass/F Horn/mute")
o.art("cb.still", "Strings/Solo Contrabass/SusNV")


def tone(stem, art, note, t0, t1, d, shape=None, sour=0.0, **kw):
    o.note(stem, art, midi(note) + sour, t0, t1 - t0, d=d, shape=shape, **kw)


HALF = (RAIL + LAMP_DIES) / 2
FALL = hs((96.0, 1.0), (RAIL, 0.95), (HALF, 0.68), (LAMP_DIES, 0.22))
sing("cb", "cb", [("Ab1", 96.1, RAIL), ("Gb1", RAIL, HALF), ("F1", HALF, LAMP_DIES)], 0.36, FALL, att=0.15, rel=0.45, bright=-0.3)
sing("vc", "vc", [("Eb3", 96.1, RAIL), ("Db3", RAIL, HALF)], 0.3, FALL, att=0.5, rel=0.7, bright=-0.2)
sing("vla", "vla", [("C4", 96.1, RAIL), ("Bb3", RAIL, HALF), ("Ab3", HALF, LAMP_DIES - 0.6)], 0.3, FALL, att=0.5, rel=0.8, bright=-0.3)
sing("cl", "cl", [("Eb4", 96.1, 97.35), ("F4", 97.35, RAIL), ("Db4", RAIL, HALF - 0.45)], 0.36, FALL, att=0.12, rel=0.8)
for t, bass, chord in ((96.1, "Ab1", "Eb4 Ab4"), (97.0, "Eb2", "C4 G4")):
    o.note("cb", "cb.pizz", midi(bass), t, None, d=0.32, human=0.004)
    for n in N(chord):
        o.note("harp", "harp", n, t + 0.5, 2.2, d=0.27, human=0.006, rel=1.6)
PORTER = hs((RAIL, 0.8), (HALF - 0.6, 1.0), (HALF + 0.9, 0.2))
sing("above", "tpt.harmon", [("Bb3", RAIL + 0.45, RAIL + 1.15), ("F4", RAIL + 1.15, HALF + 0.75)], 0.42, PORTER, att=0.12, rel=0.9)

STREET = STREET_OPENS - 0.3
BREATH = hs((STREET, 0.3), (STREET + 1.3, 1.1), (FIGURE_TURNS - 0.6, 1.0), (FIGURE_TURNS - 0.1, 0.35),
            (FIGURE_TURNS + 1.2, 0.85), (DOOR_SHUTS + 0.2, 0.25))
for t0, t1, d in ((STREET, FIGURE_TURNS - 0.2, 0.42), (FIGURE_TURNS, DOOR_SHUTS + 0.2, 0.36)):
    tone("cb", "cb.still", "E1", t0, t1, d, BREATH, att=0.9, rel=0.7, bright=-0.2)
    tone("vc", "vc", "E2", t0 + 0.3, t1, d * 0.66, BREATH, sour=-0.3, att=1.1, rel=0.7, bright=-0.35)
WOUND = FIGURE_TURNS - 1.65
for name, start, end, sour in (("D3", 0.0, 0.85, 0.0), ("A3", 0.85, 1.65, -0.12), ("Bb3", 1.65, 3.05, -0.42)):
    tone("deep", "hn.mute", name, WOUND + start, WOUND + end + 0.05, 0.5, hs((WOUND, 0.8), (WOUND + 1.5, 1.0), (WOUND + 3.1, 0.35)),
         sour=sour, legato=start > 0, att=0.12, rel=0.6, cents=0.0)
HOME = DOOR_SHUTS - 1.55
sing("deep.near", "solo", [("E4", HOME, HOME + 0.95), ("C4", HOME + 0.95, HOME + 1.5), ("A3", HOME + 1.5, HOME + 2.3)], 0.36,
     hs((HOME, 0.8), (HOME + 0.7, 1.0), (HOME + 1.6, 0.8), (HOME + 2.4, 0.3)), att=0.18, rel=0.5, bright=-0.2)

WEIGHT = hs((BEAM_STRIKES, 0.18), (BEAM_STRIKES + 0.7, 0.45), (BEAM_FINDS_US - 0.15, 1.0), (BEAM_FINDS_US + 0.2, 0.9))
for stem, art, names, d in (("tuba", "tuba", "Eb1 Bb1", 0.62), ("cb", "cb", "Eb1", 0.7), ("vc", "vc", "Eb2 Bb2", 0.52),
                            ("tbn", "tbn", "Gb2 Bb2", 0.42), ("bn", "bn", "Gb2", 0.42)):
    sing(stem, art, [(names, BEAM_STRIKES, BEAM_FINDS_US)], d, WEIGHT, slur=False, att=0.6, rel=0.28, bright=-0.25, db=-5)
roll("timp", "timp", "Eb2", BEAM_STRIKES + 0.5, BEAM_FINDS_US - 0.05, 0.04, 0.18)

PASSED = BEAM_DIES - 0.7
SIGH = hs((PASSED, 0.5), (BEAM_DIES, 1.0), (DAYLIGHT, 0.5))
sing("vc", "vc", [("Bb2", PASSED, BEAM_DIES), ("A2", BEAM_DIES, DAYLIGHT - 0.05)], 0.42, SIGH,
     att=0.35, rel=0.4, bright=-0.3, db=-4)
tone("cb", "cb", "A1", BEAM_DIES, DAYLIGHT - 0.05, 0.3, SIGH, att=0.4, rel=0.4, bright=-0.3)

BEAT = (THEME_ENTERS - DAYLIGHT) / 6
beat = lambda n: DAYLIGHT + (n - 1) * BEAT
GATHER = hs((beat(1), 0.72), (beat(3), 0.74), (beat(5), 0.8), (beat(7), 0.98))
WHOLE = (("D", 1, 2), ("A", 2, 3), ("Bb", 3, 4.5), ("G", 4.5, 5), ("Eb", 5, 6), ("D", 6, 7))


def gather(stem, art, octaves, first, d, **kw):
    sing(stem, art, [(name + octave, beat(a), beat(b)) for (name, a, b), octave in zip(WHOLE, octaves.split()) if a >= first],
         d, GATHER, rel=0.2, db=-1.5, **kw)


sub("D1", beat(1) - 0.2, beat(4), 0.16)
gather("cb", "cb", "1 1 1 1 2 2", 1, 0.62, att=0.1)
gather("vc", "vc", "2 2 2 2 3 3", 1, 0.56, att=0.1)
gather("bn", "bn", "2 2 2 2 3 3", 2, 0.5)
gather("tuba", "tuba", "1 1 1 1 2 2", 3, 0.46)
gather("tbn", "tbn", "2 2 2 2 3 3", 3, 0.44)
gather("vla", "vla", "3 3 3 3 4 4", 3, 0.5)
gather("hn", "hn", "3 3 3 3 4 4", 4.5, 0.52)
gather("cl", "cl", "3 3 3 3 4 4", 4.5, 0.46)
for names, a, b in (("G3 Bb3", 5, 6), ("F#3 A3", 6, 7)):
    sing("hn", "hn", [(names, beat(a), beat(b))], 0.42, GATHER, slur=False, rel=0.2)
for names, a, b in (("Bb4 Eb5", 5, 6), ("A4 D5", 6, 7)):
    sing("vln2", "vln.trem", [(names, beat(a), beat(b))], 0.36, GATHER, slur=False, att=0.25, rel=0.25)
for i in range(8):
    o.note("vc", "vc.spic", midi("D2" if i % 2 == 0 else "A2"), beat(3 + i / 2), None, d=0.28 + 0.03 * i, human=0.006)
roll("timp", "timp", "D2", beat(4), beat(7) - 0.05, 0.12, 0.5)
swell(THEME_ENTERS, 2.0, 0.5)
UNDER = (("G", 7, 8), ("D", 8, 9), ("Eb", 9, 10.5), ("C", 10.5, 11))
CARRY = hs((beat(7), 1.0), (beat(10), 1.0), (beat(11), 0.8))
for stem, art, octaves, d in (("vla", "vla", "3444", 0.6), ("vc", "vc", "2333", 0.56), ("bn", "bn", "2333", 0.5)):
    sing(stem, art, [(name + octave, beat(a), beat(b)) for (name, a, b), octave in zip(UNDER, octaves)], d, CARRY, rel=0.2, db=-6)
sing("tuba", "tuba", [("G1", beat(7), beat(11))], 0.5, CARRY, rel=0.2, db=-5)
sing("tbn", "tbn", [("G2 D3", beat(7), beat(11))], 0.46, CARRY, slur=False, rel=0.2, db=-6)
pad("A5 D6", DAYLIGHT - 0.4, REJOIN - 0.6, 0.5, fin=4.0, fout=2.5, seed=95)
pad("Bb4 F5 A5", STREET_PASSED - 0.7, STREET_PASSED + 0.9, 0.9, fin=0.7, fout=0.8, seed=99)

later = rng.bit_generator.state
OPENS, SECOND, GONE = VIEW_OPENS - 0.12, (VIEW_OPENS + DISTRICT_WAKES) / 2, STREET_OPENS - 0.4
VAST = hs((OPENS, 0.55), (VIEW_OPENS + 0.65, 1.0), (DISTRICT_WAKES - 0.1, 0.95), (DISTRICT_WAKES + 0.1, 1.0),
          (GONE - 0.35, 0.9), (GONE + 0.3, 0.45))
for stem, art, ground, sunk, late, db in (
        ("cb", "cb", "F1 F2", "E1 E2", 0.0, -12), ("tuba", "tuba", "F1 C2", "E1 E2", 0.0, -10),
        ("vc", "vc", "F2 C3", "E2 C#3", 0.0, -18), ("vc", "vc.trem", "F2 Ab2", "E2 G#2", 0.0, -18),
        ("bn", "bn", "F2 Ab2", "E2 G#2", 0.05, -15), ("tbn", "tbn", "F2 C3 Ab3", "E2 C#3 G#3", 0.15, -16),
        ("hn", "hn", "Ab3 C4", "G#3 E4", 0.35, -20), ("vla", "vla.trem", "Ab3 C4", "G#3 C#4", 0.5, -19)):
    sing(stem, art, [(ground, OPENS + late, DISTRICT_WAKES), (sunk, DISTRICT_WAKES, GONE)], 0.95, VAST, slur=False,
         att=0.2, rel=0.9, db=db)
for stem, art, octaves, db in (("tbn", "tbn", "233", -11), ("hn", "hn", "344", -13), ("hn.far", "hn", "344", -12)):
    sing(stem, art, [("F" + octaves[0], OPENS, SECOND), ("C" + octaves[1], SECOND, DISTRICT_WAKES),
                     ("Db" + octaves[2], DISTRICT_WAKES, GONE)], 1.0, VAST, att=0.16, rel=0.9, db=db)
for stem, art in (("vln1", "vln"), ("vln2", "vln.trem")):
    sing(stem, art, [("Ab5 E6", VIEW_OPENS + 0.4, GONE)], 0.6, VAST, slur=False, att=0.6, rel=1.1, db=-14)
    sing(stem, art, [("C6", VIEW_OPENS + 0.4, DISTRICT_WAKES), ("C#6", DISTRICT_WAKES, GONE)], 0.6, VAST, att=0.5, rel=1.1, db=-14)
sub("F1", OPENS, DISTRICT_WAKES + 0.2, 0.26)
sub("E1", DISTRICT_WAKES - 0.2, STREET_OPENS, 0.26)
hit("gong", VIEW_OPENS, 0.8, dur=STREET_OPENS - VIEW_OPENS, rel=1.6, db=-6)
hit("bd", VIEW_OPENS, 0.85, db=-10)
hit("timp", VIEW_OPENS, 0.8, "timp", "F2", db=-7)
roll("timp", "timp", "F2", SECOND, DISTRICT_WAKES - 0.05, 0.1, 0.28)
swell(DISTRICT_WAKES, 1.1, 0.27)
hit("bd", DISTRICT_WAKES, 1.0, db=-10)
hit("timp", DISTRICT_WAKES, 1.0, "timp", "E2", db=-10)
roll("timp", "timp", "E2", DISTRICT_WAKES + 0.15, STREET_OPENS, 0.2, 0.04)

gather("hn.far", "hn", "3 3 3 3 4 4", 1, 0.44, att=0.15)
for stem, art, names, d in (("tuba", "tuba", "D1 A1", 0.5), ("tbn", "tbn", "D2 A2", 0.42)):
    sing(stem, art, [(names, beat(1), beat(3))], d, GATHER, slur=False, att=0.3, rel=0.3)
sing("vln1", "vln.trem", [("A5 D6", beat(1), beat(5)), ("Bb5 Eb6", beat(5), beat(6)), ("A5 D6", beat(6), beat(7))], 0.4, GATHER,
     slur=False, att=0.4, rel=0.25, db=-7)
for i, name in ((2, "A2"), (3, "D2")):
    hit("timp", beat(i), 0.2 + 0.04 * i, "timp", name)
rng.bit_generator.state = later


if __name__ == "__main__":
    present, folder = Path(sys.argv[1]).absolute(), Path(sys.argv[2]).absolute()
    sys.path.append(str(Path(__file__).absolute().parents[1] / "scripts"))
    import film
    assert (film.LEAVE, film.REJOIN, film.ADDED, film.LEAVE_FADE, film.REJOIN_FADE) == (LEAVE, REJOIN, ADDED, FADE, FADE)
    t0, t1 = LEAVE - FADE / 2, REJOIN + FADE / 2
    stem = limiter(console(), -3.0)[round(t0 * SR): round(t1 * SR)]
    path = folder / "depths-music.wav"
    write_wav(str(path), stem)
    joined = film.splice(film.readwav(present, film.STORY_SAMPLES), film.readwav(path, film.DEPTHS_SAMPLES),
                         film.equal_gain)
    write_wav(str(folder / "depths-join.wav"), joined[round(PREVIEW[0] * SR): round(PREVIEW[1] * SR)])
    print(f"wrote {path}: {len(stem)} frames, film {t0:g} to {t1:g} s, peak {20 * np.log10(np.abs(stem).max()):.2f} dBFS")
