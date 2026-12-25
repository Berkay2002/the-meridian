# AGENTS.md

The guide for developers and coding agents working in this repository. `CLAUDE.md` only imports this file.
[README.md](README.md) is a showcase for visitors: keep setup and commands out of it.

A 168-second, single-shot film (4032 frames at 24 fps) rendered offline by a custom OptiX path: C++17/CUDA for the
picture, Python for the sound, score and encoding. Everything is procedural. Windows, NVIDIA RTX and PowerShell 7.4+ only.

## Where to read more

Read the page for the task before you start it. The root holds only this file, the README, the licence and the code.
Name new pages in lowercase with hyphens, like `code-notes.md`.

| Page | Read it when |
| --- | --- |
| [docs/building.md](docs/building.md) | Setting up a computer, rendering, resuming, mixing sound, delivering, or using a check in detail |
| [camera/notes.md](camera/notes.md) | Changing the camera, or placing anything the camera passes. Conventions, key tables and cue timing |
| [score/README.md](score/README.md) | Changing the music or its samples. Theme, cue sheet, render and checks |
| [docs/dependencies.md](docs/dependencies.md) | Adding or upgrading a tool, library, sample or recording. Versions, licences and hashes |
| [docs/code-notes.md](docs/code-notes.md) | Changing motion, geometry, shaders, file recovery, encoding, sound or the toolchain. The constraints the code cannot show |
| [docs/vision.md](docs/vision.md) | You need the original creative brief for each part of the film. It is written for visitors. Exact cue times are in `camera/notes.md` |

## Commands

Dot-source the environment in every new shell. It sets PATH for the DLLs, `PYTHONPATH` and the caches. Without it
`meridian.exe` exits with 3221225781 (DLL not found) and the sound tests error.

```powershell
. .\scripts\env.ps1
.\scripts\bootstrap.ps1          # first time: vcpkg and pip dependencies, then build.cmd
.\scripts\build.cmd              # everything; "gpu" builds only light.ptx, "host" the rest

python -m unittest discover -s scripts                  # Python tests, CPU only
python -m unittest discover -s scripts -k test_padding  # one test
.\camera\validate.cmd                                   # camera motion and framing
.\scripts\check-traffic.cmd                             # one geometry check; each builds and runs itself
.\scripts\resume-test.ps1                               # render recovery, uses the GPU
```

Look at frames, cheapest first. Names are folders under `output/`:

```powershell
python scripts/studies.py look-a 894 919 1921 --width 1280 --samples 12   # sparse stills, output/studies/look-a/*.png
python scripts/excerpt.py market-a 1992 2399 --samples 12                 # inclusive range, with sound
python scripts/sections.py preview --samples 16                           # whole film, resumable
.\scripts\surface.cmd 1921 150 571                                        # what material is at frame, x, y (1080p)
```

After changing something, run the Python tests and the check that covers it:

| Changed | Run |
| --- | --- |
| `camera/path.h` | `camera\validate.cmd`, then check-film, check-traffic, check-canyon, check-orbit, check-lift, check-port |
| `camera/film.h`, `camera/depths.h`, `src/shutter.h`, film length | check-film |
| `camera/depths.h`, `src/depths*`, the opening in the street | check-depths, check-cavern |
| The cavern under the street (`cavern*`) | check-cavern, check-depths |
| The shaft (`depths_shaft.h`, `depths_ruin.h`, `depths_embers.h`, `depths_hanging.h`) | check-shaft, check-depths, check-cavern |
| The great opening and its well (`cavern_opening.h`, `cavern_well.*`) | check-opening, check-cavern, check-depths |
| Craft, bridges and walkers in the cavern (`cavern_life*`) | check-silhouettes, check-cavern |
| House fronts, rooms and sheds of the dead street (`depths_fronts.h`, `depths_rooms.h`, `depths_sheds.h`) | check-fronts, check-depths |
| People of the underworld (`depths_people.h`, `depths_cloth.h`) | check-people, check-depths |
| Vehicles, skylanes, district geometry | check-traffic, check-departures, check-lift |
| Walls beside the skylanes (`canyon*.h`) | check-canyon, check-traffic, check-departures, check-lift |
| Freight carrier (`carrier*`) | check-carrier, check-traffic, `camera\validate.cmd` |
| Opening ships, port, moons, air | check-orbit, check-airlight |
| Canyon bridges (`crossings.*`, `bridge_*.h`), vent houses (`vent_house.h`), ring gate | check-crossings, check-lift |
| Upper terminal, crown, the liner (`nightliner*`, `loft.h`) | check-port, check-crown |
| Avenue towers and civic blocks (`avenue*`, `civic.h`, `dock.h`) | check-avenue, check-departures, check-traffic |
| Towers of the skyline (`skyline.h`, `skytower*`, `guildhall.h`, `conservatory.h`) | check-skyline, check-departures, check-traffic |
| Market, crowd, lamps | check-crowd, check-market-walls |
| Regional city (`belt.h`, `survey.h`, `metropolis*`), night light of the station (`spur_night.h`) | check-survey, check-outskirts |
| Signs, counters, goods and lanterns of the stalls (`trade_layout.h`, `shopfront.h`, `shop_signs.h`, `paper_lamps.h`) | check-stalls, check-crowd |
| Far city around the Crown (`outskirts.*`) | check-outskirts, check-survey, check-traffic |
| Clouds (`air.*`) | check-weather |

## No comments in code

Do not write comments or docstrings, in any language here. They go stale, nothing enforces them, and they get used to
excuse a workaround. This overrides any general advice to explain the why in a comment. Instead:

- Say it in the code: a better name, a named constant, a smaller function.
- Turn a claim into an assert or a check that fails when it stops being true.
- Put a reason the code cannot hold in the commit message, or in the page listed above that covers the subject.

`scripts/test_comments.py` enforces this and allows none. When you merge an older branch that still has comments, move what
is still true to the right page and delete them.

## Architecture

**Everything is a function of time.** `camera/path.h` is the flight and `src/world.h`
assembles the scene around it: `district()` builds static geometry once, `animate(mesh, moment)` rebuilds the moving mesh at
both shutter endpoints of each frame. Randomness is seeded, so any frame renders alone and identically. Do not add
state that depends on earlier frames; the crowd, the one simulation, uses a fixed 12 Hz step and restarts deterministically.

**There are two clocks.** Film time runs from 0 to 168 s and numbers the frames. Story time is the clock of the city: the
world, traffic, weather, light, score, effects and `shot::camera(seconds)` use it. `camera/film.h` joins them. The two are
equal until 110 s, and from there story time is 24 s behind. Between 95 and 126 s of the film the camera is in the
underworld, `depths::camera` in `camera/depths.h`, and whatever moves there uses film time (`depths::scene`, `P.film`). The
rest is the earlier 144-second film, frame for frame. The night market is an ordinary street and not the underworld, although
some older code names (`underworld.cuh`, `--underworld`) say so.

**The code is header-only, and headers are shared three ways.** Most of `src/*.h` is geometry included through `world.h`
into `main.cpp`, and the check programs include the same headers. Files with `FN` (host and device) functions, such as
`shared.h`, `lift_track.h` and `packet_layout.h`, hold poses and layouts that the mesh, the shader and the sound export
must agree on. Put a shared position there instead of copying a number. `*.cuh` is shader code included by `light.cu`.

**Picture pipeline:** `main.cpp` → `renderer.h` (OptiX, loads `build/light.ptx`) → half-float EXR per frame →
`grade.exe` (`grade.cpp`, `finish.cu`) → raw RGB48 piped to FFmpeg by the Python drivers.

**Sound follows the picture.** `meridian.exe --acoustics | --passage | --commuters | --circuits | --footfalls | --impacts`
exports positions and event times as CSV on the CPU. `scripts/effects.py`, `soundstage.py` and `orbital_sound.py` turn
them into `effects.wav`. After moving the camera or a vehicle, rebuild and rerun `effects.py` before remixing. The music in
`score/` is separate, with its own Python environment in `cache/score/venv` and its own [README](score/README.md).
Both are 144 seconds of story time. `film.py` mixes them from `MERIDIAN_AUDIO` (default `output/audio`), with level rides
keyed to story time, and splices in `depths-music.wav` and `depths-effects.wav` from the same folder for the underworld.

**Drivers:** `film.py` and `sections.py` hold the shared encode, verify and resume code; `excerpt.py`, `studies.py`,
`redub.py`, `delivery.py` and `budget.py` build on them.

## Things that bite

- `shared.h` `Material` is an enum tested by range (`f.mat>=PORT_TILE&&f.mat<=PORT_NAV`). Add a material inside its
  group and check every range test: `light.cu`, `packet_layout.h` and the checks.
- A job's `spec.json` hashes all of `src/` and the three camera headers. Any edit there, comments included, means a rebuild and a
  new job name; the drivers refuse stale builds and mismatched folders.
- Never edit `src/` or rebuild under a running render. Long prints run from a snapshot of the source in
  `build/cut-<name>` with its own build. Check for a running `meridian.exe` first, and run one GPU job at a time.
- The name `master` is the production take. It needs a complete, measured `output/review-3` and the
  finished underworld sound.
- Times are in seconds of story time in the code and the score but film frames on the command line, 0–4031. The frame is
  story seconds × 24 up to 95 s, and story seconds × 24 + 576 from 102 s on.
- Audio must be 48 kHz stereo with exactly 8,064,000 samples per channel in a print, 6,912,000 in the music and effects
  before the mix and 1,584,000 in the underworld stems.
- Prints of the 144-second film are refused by every driver, because their frame numbers mean other pictures.
- Units are metres, +Y up, planet centre (0, −6000000, 0). Float precision matters at orbital distances.
- `camera/path.h` repeats the packet ship's orbit from `src/orbit_track.h` in doubles. Change both together.
- `build/`, `cache/` and `output/` are ignored by Git, but `output/` holds prints and mixes that are kept on purpose. Use
  new names and do not clean it up.
- `.cmd` files need CRLF and `.sh` files LF (`.gitattributes`). The checkout path may contain spaces but not parentheses,
  `&` or accented letters.
