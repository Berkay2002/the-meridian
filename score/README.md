# The Meridian: score

Summary: an original orchestral score for the film's 144 seconds of story time, written as code and rendered offline from
CC0 instrument samples. `meridian.py` holds every note and the mix; `engine.py` is the sampler, hall and
master bus; `qc.py` checks the result. The render is `music-underworld.wav`: stereo, 48 kHz, 24-bit, 6 912 000 frames,
sample peak −3.00 dBFS. It holds the second performance of the flight (36–79 s), written to the operated camera, and
the third performance of the turn into the market (79–96 s), written to the freight shaft, the patrol and the porter.
The rest is the first performance, note for note, except that the orbit lets go in turn at 18 s and the Crown at 119 s. The WAV is ignored by git and rebuilds bit-for-bit from these sources.
The finished film is 168 seconds long. All times here are story time, and the mix adds the underworld between 95 and 102 s.

The film is now 168 seconds long. `depths.py` holds the music of the new underworld scene, film time 95 to 126 s, as a stem
of its own, and `cues.py` its cue times. See [The underworld](#the-underworld-film-time-95-to-126-s). Every other time on this page
is story time, the clock of the 144-second score. From film time 126 s, story time is film time minus 24 s.

## Render

From the project root:

```sh
python score/render.py score/music-underworld.wav   # about two and a half minutes
```

It writes three files into the folder of the given path:

| File | Length | What it is |
|---|---|---|
| the given name | 144 s | The present score, in story time |
| `depths-music.wav` | 33 s | The underworld stem, film time 94 to 127 s: 31 s of music and half a crossfade on each side |
| `depths-join.wav` | 46 s | Film time 88 to 134 s with both joins made by `scripts/film.py`, without its level rides, for listening |

The first run fetches VSCO-2 CE at a pinned commit (about 1.7 GB) and installs `requirements.txt` in a separate
environment. Later runs reuse both and work offline. The command exits 1 if a check in `qc.py` fails.
Without a path it writes `score/music.wav`, which replaces the first performance if that file is being kept there.

- The samples are taken from `SCORE_SAMPLES` if set, else from `.cache/coruscant-score/VSCO-2-CE` in the nearest
  parent folder below the drive root that has one, else from `cache/score/VSCO-2-CE` in this checkout. `samples.py` fetches them on its own.
- Each checkout builds its own Python environment in `cache/score/venv`.
  The tuning and loudness analysis in `analysis.json` moves with the samples.
- Without a network, extract the delivered `VSCO-2-CE-Meridian.zip` into `cache/score`, keeping `REVISION.txt` beside
  the `VSCO-2-CE` folder. Installing the Python packages still needs the network once.
- To run one step by hand, use the environment's Python with `-E`. It ignores the `PYTHONPATH` that `env.ps1` sets
  for the picture pipeline, which has an older NumPy.
- `depths.py music-underworld.wav <folder>` renders the underworld again without the 144-second score, which it reads for the mix.
- `meridian.py music-underworld.wav --stems` prints each instrument's level per passage, the table the balance was set from.
- The same sources and library commit give the same file: SHA-256
  `a81582897454c7fdb2b3de24f0dc36e07692d001d73f04749ee6cc1ecaaeafbe` with numpy 2.5.5 and scipy 1.18.1.
  `depths-music.wav` is `5560f68e9ef63174d0a40a6214daddf2b544122a07a5651f93de195d25b96f48`.

## The music

One theme carries the film. In D lydian it reads 1–5–6–♯4, then a leap of a sixth: `D A B G♯ | E C♯ A`.

| Seconds | Bars | Picture | Key | What the theme does |
|---|---|---|---|---|
| 0–18 | 1–6 | Orbit | D lydian, D pedal | Horn states it whole; flute doubles the second phrase |
| 18–36 | 7–12 | Descent, accelerating | Bm, G, Em, A, F♯m, A7sus | Violins take it up in sequence over a string motor |
| 36–40 | 13–14 | Cloud break | F major, then Gm6 to A7 | Trumpets, in F lydian; a flute finishes the phrase above the train |
| 40–53 | 15–20 | Vertical city, balcony | D minor | Oboe plays it in minor (1–5–♭6–4), solo violin answers |
| 53–61.6 | 21–24 | Skylanes | D minor, B♭, Gm, A | One horn states it, then trumpets, horns and trombones |
| 61.6–68.2 | 25–28 | Carrier | D minor to E♭, E♭ minor | Violins push it to E♭; bassoon and clarinet hold it under the hull |
| 68.2–76.6 | 29–32 | Open canyon, tug, float | B♭ lydian, A7, D minor | Near horn and far horn; then one note per player |
| 76.6–79 | 33 | Dive | D minor, Gm, A7 | Trumpets and horns at double speed over falling strings |
| 79–85 | 34–35 | Freight shaft | B♭ minor, B♭ pedal | Clarinet and violas, low and slow: 1–5–♭6–4 |
| 85–87.5 | 36 | Checkpoint | none, then B♭ major | Rest, then one clarinet rises a sixth |
| 87.5–94 | 36–37 | Market, porter | B♭ lydian, C over B♭, F over A | Harmon-muted trumpet plays 1–5–6–♯4; everyone takes the leap |
| 94–98 | 38 | Approach | B♭maj7 to Gm | Clarinet and violas finish the phrase downward into the rise |
| 98–114 | 39–44 | The rise | Gm, F/A, B♭, C, Asus, A7 | One bar per step, climbing; minor turns back to lydian on B♭ |
| 114–119 | 45–46 | Crown | D lydian | Full orchestra, first phrase |
| 119–144 | 47–52 | Return to orbit | Bm7, Gmaj7, then D | Strings finish it; the horn asks once more and stops on the ninth |

- Tempo map: 4/4 throughout, bar lines pinned to the cue sheet in `ANCH` (`meridian.py`). Bars 21–33 follow the
  camera between about 97 and 154 bpm, and bars 34–38 between 54 and 84 bpm; the descent accelerates from 69 to 126 bpm.
- Final chord: D add9 with no G and no C. D2, A2, D3 below (basses, cellos, harp); A5, E6, F♯6 above (violins,
  solo violin, glockenspiel). It sounds from 135.7 s, releases from 140.7 s and is silent by 144 s.
- Room for the city: nothing is written between D4 and E5 (294–660 Hz) from 135.7 s, and that register is
  thinning from 131.5 s. D, E, F♯, A and B fit; tuning is A = 440 Hz.
- Room for the sound effects is written into the parts, see below. The master bus has no level rides.

### Out of orbit, 18 s

The last chord of the orbit does not stop at the bar line. Each voice fades on its own, over the violins' new melody: the basses
at once, then the low cellos, violins I, violins II, flute, violas, the upper cellos and last the horn on D, the note the
theme ends on. They are gone by about 20.7 s and the quiet before the descent is as it was. The fades are the `out` times of bars 1 to 6.

### Out of the Crown, 119 s

The Crown's last chord, A major over C♯, ends in the same way, as the camera pulls away (143 s of film time). Before, every
held part stopped on the bar line within a quarter of a second, and the music fell 8.5 dB in half a second. No cue asked for
that. Now the basses, the tuba and the low C♯ go first, because the new bass is B, then violins and winds, then the trumpets,
and last the A of trombones and horns, which belongs to both chords. They are gone by about 122 s, under the violins' new
phrase. The fades are the `out` times of bars 45 and 46.

### The flight, cue by cue

| Seconds | Picture | Orchestra |
|---|---|---|
| 37.25–39.2 | Express crosses | Brass and drums let go; tremolo strings and one flute stay |
| 46.4–47.7 | Lift, people at the gallery | Solo violin alone, holding its A |
| 48.2–53 | Lets go of the rail | Basses sink; one scale passes from violas (right) to violins (left) |
| 53–55.5 | Behind the courier | Cello motor in 3+3+2, pizzicato, one horn |
| 55.85 | First courier, right | The horn's E fades as it goes by; the motor stops |
| 56.3–58.4 | Second courier, left | Falling flute and clarinet staccato, then strings from very soft |
| 59.15–61.1 | Opens out, looks up | Full brass theme, already thinning before the bow |
| 61.63–64.65 | Under the bow | No motor; violins and oboe climb D–A–B♭–E♭ over gathering brass |
| 64.65 | The drop | The orchestra lifts off a bassoon and clarinet that entered under it at 64.15 |
| 65–68.16 | Along the keel | The two winds, close and dry, over low E♭ strings that ease off at 67.21 |
| 68.16–72.2 | Stern clears | Long bows in B♭; a horn calls and a distant one answers |
| 72.4–74 | Tug, left | Strings die away; an oboe looks after it |
| 74.3–76.6 | Floats up, hangs | Clarinet, viola, oboe, flute and solo violin take one theme note each and fade |
| 76.65–79 | Plunge | Theme from soft to full; each string section falls after the last |

### The turn, cue by cue

The theme is spread over the whole turn, one part to each place, and percussion stays out of it so that the metal
in the sound design is not doubled.

| Seconds | Picture | Orchestra |
|---|---|---|
| 79–80.7 | Still falling, last open sky at 80.69 | Tremolo violins and violas sink and are gone with the sky; basses and cellos hold B♭ |
| 80.75–84.95 | Round the lift, down the shaft | Clarinet and violas, dark: B♭–F–G♭–E♭. They ease off for the lift at 82.6 and do not follow the rings |
| 84.95–86.5 | Flare, boots, scanner and gate | Nothing. The hall tail is gone before the first boot |
| 86.5–87.6 | An officer looks up | One clarinet, F up to D, the theme's sixth and the first major colour |
| 87.5–88.1 | Leaves the pair; scale pan at 87.85 | Violas and cellos fade in on B♭ with no attack |
| 88.1–90.9 | The porter and his cart | Five plucked bass steps with late harp offbeats; harmon trumpet B♭–F–G–E, the E fading as the cart recedes |
| 91–92.8 | The market breathes in | All strings, clarinet, oboe, then flute and horn swell from nothing; violins leap E to C and lift off |
| 93–93.9 | Steam valve answers | Rest |
| 93.9–96.1 | Drifts on, tilts up | Clarinet and violas, A then F, over the unchanged approach to the rise |

### The underworld, film time 95 to 126 s

The bass falls one line from the market to the bottom of the city: B♭, A♭, G♭, F, then E in the street, E♭ under the searchlight
and D where the climb begins. The theme is broken down there. Horns and trombones declaim its first three notes over the
great view, `F C D♭`, and stop. A muted horn in the street, far off, gets no further: `D A B♭`. The A is
12 cents flat, the B♭ 42, and the fourth note never comes. The climb plays it whole from the lowest strings and one far horn,
and only then does it take its leap of a sixth.

The great view is two chords. F minor with a major seventh stands over the F of the fall. When the district wakes, the bass sinks to E and
the C rises to C♯, which makes it C♯ minor over E, while the violins keep their A♭ (G♯) and E far above, like the light. The third note of the
theme is the root of the new chord. When everything lifts, the E is left, and the street begins on it.

| Film seconds | Picture | Orchestra |
|---|---|---|
| 95–96.1 | The market, thinning out | The present score's last notes, left to end: clarinet and violas on F, bass B♭, the halo |
| 96.1–98 | Towards the rail | Clarinet, violas and cellos on A♭; two plucked bass steps and two harp chords, the porter's, slower. Then no more plucking |
| 98–100 | Over the rail, falling | G♭. The clarinet leaves; the porter's first two notes, B♭ F, from a harmon trumpet far above |
| 100–101.95 | The lamps run out | F. Cellos, then violas go. One bass, until the last lamp dies |
| 101.95–102.55 | Out of the shaft, no floor | Nothing but the last of the hall. −63 dBFS before the view opens |
| 102.55–104.35 | The great view opens, 102.67 s | Gong, bass drum and timpani; tuba, basses and trombones on F, then horns, violas and violins above them, one register after the other, full at 103.3 s. The theme: F, and C at 103.5 s |
| 104.35–105.4 | A district wakes | Timpani and bass drum. The bass sinks to E, the theme reaches D♭ |
| 105.4–106.3 | Down to the roofs, landing in the street | The chord lets go; its tail and the gong die over the low E |
| 105.5–107.75 | The whole street ahead, 105.8 s | One bass without vibrato on its lowest string, E, and cellos an octave up and 30 cents flat, so the two beat slowly. The broken theme from 106.3 s |
| 107.95–111.15 | The figure at the fire turns, the door shuts | The same two notes again, softer, under the horn's flat B♭, which comes as he turns. A solo violin, close, on its low strings: E C A. C comes as the one in the doorway steps back, A as the door shuts |
| 112.35–114.3 | The searchlight | Tuba, basses, cellos, trombones and bassoon in E♭ minor, very low, swelling slowly from almost nothing |
| 114.32–116.7 | It finds the camera, the officers pass | Everything stops. Their boots are alone |
| 116.7–118 | The lamp dies at 117.4 s | Cellos sigh B♭ to A; the A and a low bass come as it dies |
| 118–122 | Up past the pillar and the well of light, into the ring of lamps | The theme from D, at 90 bpm. Basses, cellos and a far horn over an open fifth of tuba and trombones, tremolo violins high above; then bassoon, then tuba, trombone and violas, then horns and clarinet; the leap lands on E♭, and D major turns it into the rise |
| 122–126 | Past the market street at 122.51 s | Bars 39 and 40 of the present score, with violas, cellos, bassoon, tuba and trombones under bar 39, and one second of the lantern halo |

**Joins.** The stem is rendered on the film's clock from the present score's own notes: those that begin before 95 s, and those from
bar 39 on, 24 s later. The new notes lie between them. So both sides of a join hold the same notes, and a crossfade whose two
gains add up to one cannot be heard.

| Join | Bar and beat | Harmony | In the theme |
|---|---|---|---|
| Film 95 s, story 95 s | Bar 38, beat 1.84, at 63 bpm | B♭ major seventh | 0.05 s after clarinet and violas reach F |
| Film 126 s, story 102 s | Bar 40, beat 3, at 90 bpm | F major over A | On the F of `A E F D`, horns, clarinet and bassoon |

- Crossfades: film 94–96 and 125–127 s, the `FADE` of `cues.py`. `film.py` makes them, linear for the music (`equal_gain`). An
  equal-power one would be 3 dB louder at the join. `depths.py` stops if the two files disagree about the clock or the fades.
- Level: `film.py` divides the whole film by its loudest sample. The stem peaks 6.3 dB under the crown, in the great view, so it never sets that gain.
- Cues: `cues.py` follows the sheet in `camera/notes.md`, "Real underworld". Change a time there and render
  again. `THEME_ENTERS` is bar 39 and does not move. The six beats of the climb stretch between `DAYLIGHT` and `THEME_ENTERS`; at
  118 s they are exactly 90 bpm.
- Room for the sound: from the street to the climb the music has next to nothing above 1 kHz. Drips, boots and breath have the rest, and
  the hole before the great view and the held breath under the searchlight.
- The notes of the great view and the additions to the climb stand last in `depths.py`, and the generator is set back after them, so every
  note written before them is the same as without them.

## Instrumentation

In the 144-second score: violins I and II, violas, cellos, double bass, solo violin, harp; flute, oboe, clarinet, bassoon; horns,
trumpets (open and harmon mute), trombones, tuba; timpani, bass drum, snare drum, crash and suspended
cymbals, gong, triangle, glockenspiel. In the flight, strings also play
pizzicato and tremolo, a bassoon and clarinet sit close to the listener, and one horn sits far back. Two additions are made from the same samples: a
frozen-spectrum halo of violin and flute tone (orbit, markets, ending) and a 37 Hz sine under the crown.
The underworld adds a muted horn and a bass without vibrato from the same library. The 37 Hz sine is also the first note of its climb,
and two quieter ones, 44 and 41 Hz, lie under the great view.

## How it is rendered

- Each note picks the nearest recorded pitch and dynamic layer, is retuned from a measured pitch (not the file
  name), and is resampled. Long notes crossfade-loop the steady part of the recording.
- Dynamics are written per note (0–1) and shaped by hairpins over time. They drive loudness and brightness
  together, and phrases swell toward their middle. Slurred notes overlap and skip the bow or tongue attack.
- Starts are jittered by a few milliseconds and pitches by a few cents, from one seeded generator.
  The generator and the sample rotation are set back to their first-performance state at 94.2 s, where the approach
  to the rise begins, and the master gain is that performance's, so the rise, crown and ending do not change when
  an earlier passage does.
- Stage: each section has a pan, a width, an arrival-time difference between the ears and a depth that sets
  its dry level and hall send. The hall is a synthetic impulse response (2.5 s mid decay, shorter in the
  treble), also seeded.
- Master: 22 Hz high-pass, +3.5 dB air shelf from 6 kHz, then about 3 dB of look-ahead
  limiting to the −3 dBFS ceiling. No compression.

## Measured

| Check | Value |
|---|---|
| Format | stereo, 48 kHz, 24-bit PCM, 6 912 000 frames (144.000 s) |
| Sample peak, true peak | −3.00 dBFS, −2.95 dBTP |
| Integrated loudness, range | −19.0 LUFS, 17.4 LU |
| Loudest passages (RMS) | crown −14.9 dBFS, rise −19.8, skylanes −22.3 |
| Quietest passages (RMS) | markets −30.2 dBFS, city −28.7, return −27.3 |
| RMS at the vehicles | express −28.6 dBFS; lift −39.7; couriers −33.9 and −34.4; keel −28.5; tug −34.6 |
| The drop at 64.65 s | 11.3 dB |
| Suspended breath to dive | −37.2 dBFS at 76.1–76.6 s, then 20.9 dB up |
| RMS in the turn | lift 82.6 s: −35.6 dBFS; patrol and gate: −66.1; scale pan: −42.7; steam valve: −39.8 |
| The market breathes in | 8.1 dB from 91 to 92.5 s |
| The orbit lets go | from −22 dBFS at 18 s to −36 at 20 s, 3.3 dB at most in a quarter second; before, 8.5 |
| The Crown lets go | from −16.7 dBFS at 118.75 s to −23.2 at 120.25 s, 3.4 dB at most in half a second; before, 8.5 |
| Against the first performance | the same within rounding up to 18 s and from 24 to 35.9 s |
| Against the score before the Crown let go in turn | the same within two 24-bit steps up to 119 s and from 127 s |
| Against `music-skylanes.wav` | the same within rounding up to 78.99 s; from 98 s the difference is below −54 dBFS and falling, the tails of the earlier gong and harp, except from 119 to 126 s |
| Final chord | strongest pitch classes A, E, D, F♯; 280–680 Hz sits 6.3 dB under the rest |

Rendered melodies were also measured against the written notes. Outside the flight all are within 10 cents. In the
flight they are within 20 cents, except two notes under 0.4 s that the method cannot separate from their
neighbours (horn D3 at 59.15 s, solo violin E5 near 50 s). In the turn they are within 11 cents.

The underworld, from `depths-music.wav` and `depths-join.wav`:

| Check | Value |
|---|---|
| Format | stereo, 48 kHz, 24-bit PCM, 1 584 000 frames (33.000 s), peak −9.3 dBFS |
| Joined, up to 95 s, against the present score | −132 dBFS at most, the dither |
| Joined, from 126 s, against the present score | 65 dB under the music |
| Level across the joins | +1.4 dB at 95 s and +0.6 dB at 126 s; +1.4 and +0.7 dB at the same places in the present score |
| The market leaves (RMS) | −32.9, −33.9, −46.8 dBFS |
| The hole, 102.25–102.52 s | −62.7 dBFS |
| The great view, 103.07–105.3 s | −25.7 dBFS; 0.7 dB under 122–124 s and 1.7 dB over any other second from 100 to 121 s |
| The view falls away | 14.3 dB down at 105.9–106.3 s |
| Street and people, loudest 50 ms | −30.5 dBFS |
| Searchlight | −28.0 dBFS when it arrives, −57.5 while the breath is held |
| Steepest rise from the street to the climb | 4.0 dB in 0.1 s |
| The climb, beat by beat, then bars 39–40 | −33.5 −32.0 −28.5 −28.4 −25.7 −24.7, then −24.8 dBFS |
| 1–6 kHz, 106.3–118 s | −57.6 dBFS |

The horn, solo violin, harmon trumpet, clarinet, bass and upper cellos measure within 11 cents of the written pitch, or of the
written flat. The flat cellos measure 22 cents under, not 30. In the great view all parts are within 12 cents, except
the tuba, whose low F and E measure about 20 and 35 cents flat.

## Licence

- Samples: Versilian Studios Chamber Orchestra 2 Community Edition, CC0 1.0 (public domain), from
  `github.com/sgossner/VSCO-2-CE` at commit `440300901dfe9275fd84e0b7763af1f8443ae62e`. No samples are
  stored in this repository.
- The composition, the code and the synthetic hall are original to this project. No existing melody,
  recording or film cue is quoted.

## Known limits

- The balance was set from meters, pitch tracking and spectrograms, not by ear. That holds for the underworld too: whether the
  flat horn sounds hurt rather than mistuned, and how far away it seems, needs a listener.
- The library has one or two dynamic layers for most instruments and no choir, piccolo or bass section (the
  solo double bass stands in). Violin notes above D6 are stretched from the D6 sample.
