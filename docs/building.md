# Building and operating the film

Setup, commands and checks for working on The Meridian. The [README](../README.md) explains what it is and how it works.

## Where things are

| Path | Contents |
| --- | --- |
| src/ | Renderer, grade and the generated world |
| camera/ | The flight path, its [notes](../camera/notes.md) and validation |
| score/ | The orchestral score as code, with its own [instructions](../score/README.md) |
| assets/field/ | Redistributable stereo market recording. See the [source and edit list](dependencies.md#market-ambience) |
| scripts/ | Setup, build, effects, rendering, checks and delivery |
| [AGENTS.md](../AGENTS.md) | Developer guide: commands, architecture and pitfalls. CLAUDE.md imports it |
| docs/ | This manual, [dependencies and rights](dependencies.md), the [vision](vision.md) and the [code notes](code-notes.md) |
| build/, cache/, output/, .tools/ | Generated or installed locally, ignored by Git |

## Set up a computer

You need 64-bit Windows, an NVIDIA RTX 30 series card or newer, and these tools in their default locations: Visual Studio 2022 Build Tools with C++ x64, CUDA 13.5, OptiX SDK 9.1, Python 3.13, Git, FFmpeg with ffprobe, and PowerShell 7.4 or newer. [dependencies.md](dependencies.md) lists exact versions. Git, python, ffmpeg and ffprobe must be on PATH.

1. Clone the repository. Offline, use a bundle made with `git bundle create coruscant.bundle --all`. Any folder works if its path has only plain letters, digits, punctuation and spaces. Avoid parentheses, & and accented letters, which break the Visual Studio tools.
2. Open PowerShell 7 in the project folder. Install vcpkg at the tested revision, unless a parent folder already has tools/vcpkg.

~~~powershell
git clone https://github.com/microsoft/vcpkg .tools/vcpkg
git -C .tools/vcpkg checkout 243a487ff81cac06ae01d490bfeab12cc0593e0d
.\.tools\vcpkg\bootstrap-vcpkg.bat -disableMetrics
~~~

3. Check that the tools are found, then build. The leading dot on env.ps1 applies the project environment to the shell. Do this in every new shell.

~~~powershell
python scripts/toolchain.py
.\scripts\bootstrap.ps1
. .\scripts\env.ps1
~~~

4. Run the checks. Only resume-test.ps1 uses the GPU.

~~~powershell
python -m unittest discover -s scripts
.\camera\validate.cmd
.\scripts\resume-test.ps1
~~~

### Settings

Everything is found automatically in a default installation. To choose another, set the variable before env.ps1. A wrong value is reported and never replaced.

| Variable | Default |
| --- | --- |
| VS_ROOT | The latest Visual Studio 2022 with C++ x64, from vswhere |
| CUDA_PATH | Set by the CUDA installer, otherwise the standard v13.5 folder |
| OPTIX_ROOT | The newest OptiX SDK 9.1 in ProgramData |
| VCPKG_ROOT | .tools/vcpkg, then tools/vcpkg in the nearest parent folder below the drive root |
| SCORE_SAMPLES | .cache/coruscant-score/VSCO-2-CE in the nearest parent folder below the drive root, otherwise cache/score/VSCO-2-CE here |
| MERIDIAN_AUDIO | output/audio. The folder with music.wav and effects.wav for mixing |

Temporary files and the CUDA, OptiX, pip and vcpkg caches stay in this checkout's cache folder. Relative paths given to the Python scripts start at the project root.

### Move existing work

Copy output/ to keep renders, mixes and the sample archive. Leave build/ and cache/ behind and run bootstrap.ps1 again. An unfinished render resumes with its original command if the source revision is the same, whichever line endings Git checked out. Finish a take on one computer where possible, since another GPU or driver can differ slightly between sections.

## Make the film

Render one job at a time. Allow 64 GB for a fresh UHD job where possible. The section renderer requires 42 GiB free to start a new UHD film or 9 GiB for HD. HD allows 3.5 GiB of compressed picture, more than twice the size of repeating the heaviest measured four seconds for the entire film. If a section exceeds that rate, the estimate rises to cover the peak for every remaining section. It counts only completed, checksum-verified sections with the expected frame ranges. On each restart it budgets the remaining encoded picture, a full copy for assembly and the temporary EXRs. Before assembly it verifies the sections again and requires space for their actual combined size plus 2 GiB for the soundtrack and container. Leave extra room for the viewing copy, stills, sample archive and other work on the drive.

On a tight drive, add `--compact-hd` to a new HD screening and repeat it on every restart. This reserves 5.94 GiB for the job and limits each four-second video section to 48 MiB. The first encode has the usual quality settings. Only an oversized section is encoded again with a bitrate ceiling. The driver reports any such retry and rejects sections still over budget. UHD never uses the ceiling.

1. Make the sound after building the renderer. [score/README.md](../score/README.md) covers the samples, including offline use of the delivered archive. Music and effects must both be 48 kHz stereo with exactly 6,912,000 samples per channel, 144 seconds of story time.

The underworld between 95 and 126 s of the film has its own two stems in the same folder, `depths-music.wav` and `depths-effects.wav`: 48 kHz stereo with exactly 1,584,000 samples per channel. They run from 94 to 127 s of film time, because each join is a two-second crossfade centred on 95 and 126 s. The music's is linear, because both sides hold the same notes there and an equal-power one would be 3 dB louder; the effects' is equal-power. The mix builds the finished 8,064,000 samples from the four files. While an underworld stem is missing, the mix uses quiet noise, prints a warning and lists it under `placeholders` in the print's audio.json. The production take and delivery refuse such a mix. Run `python scripts/depths_audio.py` after `effects.py`, with the same `MERIDIAN_AUDIO`, to render `depths-effects.wav`.

The opening uses `build/meridian.exe --passage`. It exports the range and bearing of five drives, three truss bridges, the circular terminal, the bow and a second freighter at 120 Hz. The sound is heard through the observer’s cabin. The sources and the camera use the same positions as the picture. The packet geometry and shading share the mountings in `src/packet_layout.h`.

The effects renderer calls `build/meridian.exe --acoustics` to sample the shot and the vehicle positions at 120 Hz. This export runs on the CPU. A separate CPU pass, `--weather-track`, measures the water at the camera and around its path at the same rate. After changing a path, vehicle pose or weather field, rebuild and regenerate the effects before remixing. The ferry, courier, tug, overtaking craft and carrier each use their own propagation delays. The carrier emitters move in its local frame. Both air brakes on the overtaking courier drive the pressure and transmission sound. A separate `--commuters` pass finds the local vehicles that pass within earshot and exports the midpoint between their exhausts. Each motor and its reflections use the same emission waveform and the same bank, position and heading as the mesh.

~~~powershell
python scripts/effects.py
python score/render.py output/audio/music.wav
~~~

2. Render a 1080p24 preview. Choose a new name after changing the renderer, lens path, resolution or sample count.

~~~powershell
python scripts/sections.py preview --samples 16
~~~

3. For a native 3840 × 2160 render, set the width explicitly. This example samples at camera resolution. There is no spatial enlargement.

~~~powershell
python scripts/sections.py uhd-copy --width 3840 --samples 48
~~~

Run scripts/build.cmd after changing the source. The job named master is the production take. It starts only when output/review-3 holds a complete, measured 1080p24 screening of the 168-second film and both underworld stems exist.

### Resuming and disk use

See the selected render's spec.json, timing.json and render.log under output. Re-run the same film command to continue from a restart. The section renderer uses four-second groups of 96 frames. It decodes each section, flushes the movie to disk, and saves its SHA-256 checksum before reusing those temporary EXR files as staging space for the next group. About 1.12 GiB of scratch is written at HD or 4.46 GiB at UHD. Each scratch EXR contains uncompressed half-float RGB. Standalone EXRs and studies that keep EXRs use lossless PIZ compression. It never resets the scene time, lens or audio. On restart it checks the frame range and hash, skips valid sections and preserves finished EXRs from the interrupted section. Each timing is flushed to disk. If the last log entry was torn, the renderer keeps the orphan EXR under an `.unmeasured-` suffix and measures that frame again. Each section proof records separate render and grade times. An interrupted frame is rebuilt at its .part path and renamed only after OpenEXR closes it and Windows flushes it to disk. At most one asynchronous file write is pending, alongside the current render. On resume, the renderer decodes saved EXRs, preserves unreadable ones with a .damaged- suffix and renders replacements. A resolution mismatch stops the job so it cannot silently combine formats. To re-mix the section render without re-rendering picture, append --remix to the original command. The alternative scripts/film.py all command retains the complete EXR cache and needs enough additional disk space for the uncompressed worst case.

### Prints of the 144-second film

The film grew from 3456 to 4032 frames when the underworld was added, so a frame number from 2280 on means another picture than before. A print records its film length as `count` in spec.json. The section and film drivers, `redub.py`, `budget.py` and `delivery.py` refuse a print with another count or none, which includes every older excerpt and study. Render it again under a new name. In particular an old `output/review-3` cannot stand in for the new one, and old mastered WAVs cannot be reused with `--stems`. `check-excerpt.py` still reads an old excerpt, because it compares it only with its own mix. The movies themselves are unchanged and play as before.

### Save full-resolution stills

Add `--stills` to the section render to save 16-bit RGB PNGs from the graded EXRs before video compression.
Keep the flag when resuming the job. The selection in `scripts/delivery.py` includes the first frame, the
gallery passenger, the patrol, the porter, the underworld and the night side. Each still goes into the print's `stills/` folder
with a SHA-256 record tied to its source, dimensions, frame and sample count. A damaged still can be rendered
again without replacing a verified movie section. Delivery copies the checked PNGs into `output/stills/`.
Prints made without this option use frames decoded from the finished ProRes movie.

### Check individual frames

```powershell
python scripts/studies.py station 899 909 926 937 --width 1920 --samples 40 --png-only
```

Look in `output/studies/station`. By default a study retains lossless PIZ EXRs and graded 8-bit RGB PNGs. With
`--png-only`, the renderer uses eight temporary uncompressed EXRs at a time. It checks the PNG dimensions, pixel format,
decode and SHA-256 before recycling a frame. It reserves 2 GiB plus room for one batch of EXRs and all pending PNGs.
Rerun the same command after an interruption. A study can grow by adding frame numbers. Keep the width, sample count,
source and storage mode the same. The renderer preserves unverified PNGs under a new name. Both modes retain the
per-frame timings that `budget.py` reads.

## Pipeline

- All distances use metres. The planet centre is (0, −6000000, 0). Geometry uses a tangent neighbourhood around the ascent shaft. The belts, regional stations and tower blocks use the same curved surface for the descent and departure. Lighting uses OptiX primary, occlusion, sun and reflected rays.
- src/air.cpp simulates a regional field of rising, moist air and stores the condensate in a sparse NanoVDB grid. The renderer stages it in a 3D CUDA texture. src/skyfield.cuh integrates transmission and scattering through the moving field. The initial build uses curl.exe to fetch the NanoVDB headers and verifies the archive against the pinned SHA-512. To reuse a download offline, copy cache/openvdb-12.0.1.tar.gz into the new checkout's cache directory. Unusable volumes regenerate at launch.
- src/architecture.h, src/infrastructure.h and src/fleet.h generate the district, markets and traffic. src/world.h assembles fixed geometry and evaluates the moving geometry at the shutter endpoints. camera/path.h evaluates the shot in story time and camera/film.h places it in the film.
- src/renderer.h builds the static and moving triangle acceleration structures and their OptiX instance hierarchy. Aim for at least 2 GiB free device memory at allocation. The shader starts with a 180° shutter and shortens the exposure during fast passes. The guided HDR OptiX AI denoiser processes each whole frame using albedo and normals. Skiff paint and markings use the two vehicle poses that supplied the OptiX keys. The traffic check verifies their interpolation in both directions. Each car's highest detail is selected once for its whole path, including the return flight.
- src/main.cpp saves scene-linear RGB half OpenEXR frames. src/grade.cpp and src/finish.cu apply a six-scale bloom, colour response, vignette and fine grain. Graded RGB48 is piped directly to FFmpeg.
- scripts/effects.py synthesizes four effects buses. scripts/film.py measures, rides and sums the stereo stems. The rendered music.wav and effects.wav alongside each frame sequence are the gain-adjusted mix stems. output/audio holds the premix sources. File verification checks stream dimensions, picture rate, frame count, audio duration, sample rate and stereo layout and decodes the complete movie.

## Verification and release

Run python scripts/delivery.py --audit output/preview.mp4 to decode and measure the complete film. Review the flagged frame numbers and listen through the master. For a production render named master, python scripts/delivery.py prepares the 1080p viewing copy from the original ProRes file, original-resolution stills, synchronised WAVs, source archive and checksums. The CC0 orchestra archive is separate. Run python scripts/archive-samples.py to regenerate it from the pinned sparse checkout.

## Individual tests

Run `scripts\check-film.cmd` to check the two clocks. It compares the camera with the earlier film up to 95 s and from 126 s, both shutter endpoints of every approved frame, the side of the clock switch on which each frame falls, and the position, speed and acceleration of all seven camera channels at the two joins. It also tests that the shutter keeps its centre, stays inside the two motion keys and changes its width slowly.

Run `scripts\check-survey.cmd` to check the regional map, rail clearances and mesh. Run `scripts\check-outskirts.cmd` to check that the far city repeats exactly, stays under its triangle budget, keeps its avenues and the rail lines free and does not overlap older buildings. Run `scripts\check-weather.cmd` to simulate and reload the clouds, check recovery from an empty volume and a damaged file header, and check the wrap continuity and repeatability of the smaller cloud cells. The latter runs in a fresh test directory beneath build/.

Run `scripts\check-orbit.cmd` to project the opening ships and port twice a frame at 1080p. This checks continuous visibility, the size of the liner on screen, camera clearance, at least one second of separation before the freighter enters, and limits on screen speed and acceleration. It measures movement at a fixed point on the bow. Every distinct vertex contributes to the visibility and width tests, which ignore occlusion. The physical pass lasts about 9.8 seconds. Run `camera\validate.cmd` to check the camera motion and framing.

Run `scripts\check-airlight.cmd` to compare the molecular and dust columns to numerical integration, check occlusion by nearer objects and verify that both moon meshes have outward normals and the correct material ranges.

Run `scripts\check-traffic.cmd` to check the four featured skylane craft and camera against one another twice a frame. It tests the swept bounds against the static district, including the gallery and the moving overtake. It also tests each close vehicle within 125 m of the lens from 44 to 81 seconds against the camera and the four featured craft. It does not check all distant traffic pairs.

For a screen-space note, run `scripts\surface.cmd 1921 150 571` after setup. These are frame number, x and y, with the origin at top left in a 1920 × 1080 reference frame. Supply additional triples on the same line to share the scene build. Each row gives the shutter coverage for one material, a representative world point in metres, the face normal and the surface seed. The query uses all 256 shutter samples through the production OptiX scene. It covers the first surface, before reflections, volume scattering, the lens finish and the denoiser. After the first build use `python scripts/surface.py 1921 150 571` to repeat the query. Rebuild the query with the command file when the geometry, path or shutter changes.

Run `scripts\check-canyon.cmd` to check the walls beside the skylanes. It tests the packed room codes, the alignment of rooms and windows, the faces left out of the mesh against every view in the take from within 2 km, the clear lane, the border below the towers, the wall behind each service lamp and steam outlet, and the triangle budget.

Run `scripts\check-carrier.cmd` to check the freight carrier: its triangle budget, the envelope that the flight and camera checks assume, and that no thin strip runs more than 12 m along the hull, where motion blur would turn it into a scratch. It also checks that rotors and crew keep their topology over the shutter, that the crew member on the gantry stays on the floor, that the rotors clear their housings, and that the camera keeps at least 3 m from every part.

Run `scripts\check-lift.cmd` to check the four commuter designs, lift guides and swept camera clearance through the transfer walk. The cabin motors, two bridges and six flybys during the ascent use the same positions as the rendered shot.

Run `scripts\check-crossings.cmd` to check the 34 bridges and the ring gate. It shoots rays at the street walls to prove that both ends of every bridge reach the masonry, follows contact between triangles from the wall to find loose parts, and takes each long walkway away in turn to measure the distance between the members that carry it. It also measures the clearance to the camera and, for the bridges at the height of the skylanes, to the traffic. The list of bridges in the check must match `relief()` in `src/infrastructure.h`, and their outer box must match the one in `camera/validate.cpp`.

Run `scripts\check-port.cmd` to validate all four classes of ship at the upper terminal. The test encloses the 17 services in spheres, sweeps them over the full take and checks their clearances from the terminal cylinder, the camera and one another. It measures the size and apparent speed of the main ferry and checks the observatory for degenerate faces, misaligned glass and misplaced windows. The upper piers and their window coordinates share the same swept axes in `src/crownframe.h`. The engine offsets in `src/main.cpp` drive the higher-altitude sound pass in `scripts/soundstage.py`.

Run `scripts\check-crown.cmd` after changing the Crown. It reads the programme of each pier in `src/crownframe.h` (offices, homes, sky gardens, transfer floors with a sky lobby above, lift cores) and fails if a garden cuts a main column or a lift core, if two neighbouring landings or ring sectors are of the same kind, if a pier grows past the outline it had in Review 2 or loses the columns on its left and right edge, or if a landing or spire outgrows its own.

At sunset `src/power.h` controls the station and residential switchovers on both sides of the transition from towers to the orbital map. `build/meridian.exe --circuits` exports the projected demand in five parts of the frame at 24 Hz, beginning at second 119. The effects render uses these measurements to excite the resonance of earlier market and gallery sounds. Run `python -m unittest discover -s scripts` after building to exercise the audio and recovery checks.

Once the review-3 screening is measured, compare it against a sample of the locked UHD build. The following selects the median and 95th-percentile render time in each four-second interval. Choose the production sample count for the study. Keep the budget file with the exact source revision and reserve separate time for grading, encoding, inspection and PC downtime.

~~~powershell
$frames = (python scripts/budget.py output/review-3 | Select-Object -Last 1) -split ' '
python scripts/studies.py final-cost @frames --width 3840 --samples 48
python scripts/budget.py output/review-3 --study output/studies/final-cost
~~~

The two pumps, the two tea stands and the condenser use the same positions and timing in sound and picture. The renderer exports the camera and vehicle axes, crank angles and blade counts at 120 Hz with `--acoustics`. It also exports the condenser contacts with `--impacts`. The effects pass solves for the emission time of each source and its wall reflection. The recorded crowd resolves into five groups along the arcade. The `--footfalls` export gives the exact contact times, heel positions and surface moisture under the boots. From these events the effects pass computes arrival times and the sound of each nearby step. Run `scripts\check-crowd.cmd` to check the contacts against the mesh.

The same check covers the checkpoint approach, the officers’ planted feet and the time their faces are in view. It checks clearance for the porter’s cart against the stalls and platform at 96 Hz and measures the scale pan and awnings separately. The `--underworld` export gives the positions and timing of the shaft rings, the gate and the patrol. The lift, wrist scanner, cart motor and counter scale are in `--acoustics`.

The passenger lift in the high gallery exports its door position along with the other acoustic paths. The room sound and servo tones follow its opening. Run `scripts\check-departures.cmd` to check both moving doors, the passengers, the rooftop structures and lateral clearance from the two outer traffic streams.

Run `scripts\check-crowd.cmd` to test pedestrian clearances, planted feet on straight walks, wardrobe stability and deterministic restart on the market floor. The crowd uses a fixed 12 Hz integration step with contact corrections and interpolates positions during each exposure. Street sellers, customers at the counters and the groups on the paving stay in place. The check measures how far walkers pass from the groups and from hand trucks and carried loads, finds the drawn boot at every footfall in the shot, counts the kinds of outline, headwear and load in view, and limits how far any part of a person moves while the shutter is open. This test also checks the height and topology of the cloth, then checks the solid supports between each lamp and its cable and counts the wall anchors.

Run `scripts\check-stalls.cmd` to test the signs, counters, goods and lanterns of the stalls. It matches the goods with the seller, keeps the signs held up and clear of the camera, the barrow and the heads of the crowd, checks that each lantern hangs from its hook while it sways, and keeps room for sellers and customers, the tea bells and the scales.

Run `scripts\check-fronts.cmd` to test the house fronts of the dead street in the underworld. It finds a window for every lodger, keeps lit windows few and no larger than the dead ones of the same house, and looks through the open doorway and the slit in the shed from the street.

Run `scripts\check-market-walls.cmd` to test the homes, workshops, tea rooms and bridges along the market. It joins every face that touches another and fails on any part that does not reach the wall or the ground, so no balcony, lamp or sign can float. It keeps two metres of headroom along the gallery, under it, on the stairs, in front of the doors and at the freight lift, checks that each light has a lamp around it and each pane lies inside its own room, and measures the clearance to the camera and the lanterns. It also holds the triangle budget.

To render a shorter screening with sound, choose a new output name and inclusive frame numbers. Use a matching 48 kHz score and effects directory. For example, from a shell with the project environment loaded, the following commands generate a 17-second excerpt.

~~~powershell
$env:MERIDIAN_AUDIO = 'output/audio-studies'
python scripts/effects.py
Copy-Item output/audio/music.wav "$env:MERIDIAN_AUDIO/music.wav"
python scripts/excerpt.py market-study 1992 2399 --samples 12
~~~

The selected audio directory also applies to the full film. To return to the default directory use `Remove-Item Env:MERIDIAN_AUDIO` in this shell. The excerpt driver keeps its source frames and trims the full mix at exact sample boundaries. A retry uses the same mix unless you include `--remix`.

To compare sound changes against an existing HD screening or excerpt, run `python scripts/redub.py existing-picture fresh-print` with the desired `MERIDIAN_AUDIO` directory selected. Supply the two print names without extensions. The command keeps the original print and checks the compressed video stream against it after muxing. For excerpts, run `python scripts/check-excerpt.py fresh-print` to check sync and picture. Full-length prints are checked automatically. To keep the exact mastered WAVs through later changes to the mixer, pass `--stems output/mix-name` with the folder containing `mix.wav`, `effects.wav` and `music.wav`. The three copies are independently hashed, then the audio sum and the decoded movie are tested. For an isolated snapshot, `scripts/screen-print.ps1 -Name print-name -PythonPackages <path>` can use the Python packages in another checkout.

~~~powershell
. .\scripts\env.ps1
.\build\meridian.exe output/scratch-tests 1920 1128 1128 1 16
.\build\grade.exe output/scratch-tests 1920 1128 1128 | ffmpeg -y -v error -f rawvideo -pix_fmt rgb48le -s 1920x1080 -i pipe:0 -frames:v 1 output/gallery.png
~~~

The renderer arguments are the frame directory, width, first and last frame inclusive, frame stride and samples per pixel. Valid frame numbers run from 0 to 4031. Frames are keyed by time, with deterministic seeds for distributed recovery. The grading executable accepts the same range and optional stride. Use PowerShell 7.4 or newer for binary piping, or the Python driver.
