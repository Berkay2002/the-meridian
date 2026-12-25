# Production dependencies and rights

The repository contains project source, scripts and notes. Installed binaries, NVIDIA headers, tool caches and intermediate renders are external to source control.

| Component | Production use | Distribution and licence |
| --- | --- | --- |
| GeForce RTX 3090, NVIDIA Windows driver 617.14 | CUDA compute capability 8.6, OptiX runtime | Proprietary NVIDIA software installed on the host |
| NVIDIA CUDA Toolkit 13.5 and OptiX SDK 9.1.0 | nvcc, cudart, driver API, OptiX tracing, acceleration and guided HDR denoising | Separate NVIDIA SDK terms. Install from NVIDIA. No SDK files included |
| Visual Studio 2022 Build Tools, MSVC x64, Windows SDK | C++17 host build | Microsoft licence. Separately installed |
| vcpkg checkout 243a487ff81cac06ae01d490bfeab12cc0593e0d | Dependency build | MIT. Found in .tools/vcpkg or a parent folder's tools/vcpkg, see [building.md](building.md) |
| OpenEXR 3.4.12 and Imath 3.2.2 | Lossless PIZ-compressed half RGB frame storage | BSD-3-Clause. See installed notices under build/deps/x64-windows/share including the transitive libraries |
| NanoVDB 12.0.1 | C++ cloud generation, sparse storage, validation and staging for the GPU | Apache-2.0. The build downloads the [OpenVDB v12.0.1 source](https://github.com/AcademySoftwareFoundation/openvdb/tree/v12.0.1/nanovdb) and extracts the headers and licence to build/deps/nanovdb. scripts/atmosphere.py verifies the same archive digest as the vcpkg port. |
| Python 3.13, NumPy 2.5.3, SciPy 1.18.1, Pillow 13.0.0 | Pipeline, audio generation and QA | PSF, BSD-3-Clause, BSD-3-Clause and HPND respectively. See package notices for bundled dependency terms |
| FFmpeg and ffprobe | File encoding, loudness measurement, decoding and media validation | Installed CLI, invoked out of process. Check ffmpeg -L for the installed build. libx264 uses GPL terms. No FFmpeg binary included |
| VSCO 2 Community Edition | Orchestral instrument samples | CC0 1.0, revision 440300901dfe9275fd84e0b7763af1f8443ae62e. Recorded by Sam Gossner and Simon Dalzell, sample cutting by Elan Hickler/Soundemote. The installed subset, licence and provenance are in output/VSCO-2-CE-Meridian.zip |

Original modelled buildings, craft, surface patterns and generated effects do not require commercial asset packs. The setting is a fan interpretation. Naming or setting rights are not granted by this project. No third-party character, movie clip or recording from a film is used.

## Market ambience

Joseph Sardin recorded [Outdoor market #2](https://bigsoundbank.com/outdoor-market-2-s2729.html) in Nogent-le-Rotrou, France. BigSoundBank sound 2729 is released under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/). The project includes six unprocessed passages of that stereo recording in `assets/field/arcade.flac`. The archive contains everything needed to render this layer offline. All edits to pitch, perspective, timing and distance occur in `scripts/soundstage.py`.

To reconstruct the asset from the [English BWF](https://bigsoundbank.com/UPLOAD/bwf-en/2729.wav), retain both channels at 48 kHz, 24 bits. Take the intervals below in order, without fades or overlaps. All boundaries are in seconds, start included and end excluded. Encode the concatenated samples as lossless FLAC.

| Start | End | Placement |
| --- | --- | --- |
| 17 | 39 | Market hall |
| 45.25 | 48.5 | West counter |
| 73.875 | 79 | West aisle |
| 98 | 101.5 | East traders |
| 107.75 | 109.75 | Group beneath the hanging lights |
| 114 | 118 | East arcade |

- Original BWF SHA-256 `6091845c2f7877f0f807d1efcb72bf2bada8b442bc25e5337a5881b44ae919ec`
- The edited file holds 1,914,000 stereo sample frames. Its decoded, interleaved, signed 24-bit little-endian PCM has SHA-256 `081324dbc99e461c6a32db178402ec7dc7c9bef8753273fbc34063f0145530d3`. The audio renderer checks this digest on every effects render.

The upper transfer station uses a separate interval from the same CC0 recording, from 2.5 through 7.75 seconds, end excluded. The 252,000 stereo frames in `assets/field/concourse.flac` have decoded PCM SHA-256 `2624abcaa11b01c859ab818fa53134f4e11e5bc674cebf9dd6b565405f56be35`. The two locations share no recorded samples.

## Patrol

The two officers use individual strikes from Joseph Sardin's [shoe steps on stone](https://bigsoundbank.com/step-shoe-on-stone-staircase-s0606.html)
and the sound of his [leather belt buckle](https://bigsoundbank.com/belt-buckle-s0575.html).
BigSoundBank publishes both under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/).

| Recording | Seconds included, end excluded | Original BWF SHA-256 |
| --- | --- | --- |
| 0606 | 16.5 to 26.5 | `0a1291ca97d6c63ea00777d20e27ff39cd48093c6a3a0da74dc47b21b9a56bf0` |
| 0575 | 0 to 6.1 | `f2cb81370e2336a27e9ae5b7c161c962c9a8135d4855f728e8124a4d18530a0e` |

`assets/field/patrol.flac` joins the two unprocessed mono intervals at 48 kHz. The 772,800 decoded signed 16-bit
little-endian samples have SHA-256 `64c56a04de1af7f6ac8c6d6e4b93bab0a117e7cda83261af57752a89d50eaae2`.

## Steel and machinery

The following BigSoundBank recordings carry the [CC0 1.0 dedication](https://creativecommons.org/publicdomain/zero/1.0/).
The film uses fragments to excite the passenger cabin and the engine housings. All three original BWFs run at 48 kHz.

| Recording | Recordist | Seconds included, end excluded | Original BWF SHA-256 |
| --- | --- | --- | --- |
| [Subway underpass #1](https://bigsoundbank.com/passage-metro-1-s3595.html) | Joseph Sardin and Axeline T. | 0 to 8.6 | `7efbc4451936d396efe339b3034d6d3b1294fca255421c7e84ee9ae5bd69f662` |
| [Fall 2 sheet steel bars #1](https://bigsoundbank.com/fall-2-sheet-steel-bars-1-s1776.html) | Joseph Sardin | 0 to 2.9 | `30cc71b0d17a362fb4aa52d45ab325c350d17b27f4fad48babbc43d138dc5f10` |
| [Creaking metallic door](https://bigsoundbank.com/creaking-metallic-door-s0616.html) | Joseph Sardin | 31.92 to 33.94 and 34.58 to 35.68 | `7095712d8a36ad71890eeac768ddc6dabcfd8894bef70dba20d430e8745c2bdd` |

`assets/field/ship-steel.flac` joins those intervals in table order. It retains the stereo pair on the first recording and duplicates the mono channel on the others at unity gain. The 16-bit hinge track uses zero padding in the low eight bits. The 701,760 stereo frames decoded as interleaved, signed 24-bit little-endian PCM have SHA-256 `9352a52ef22565ea03a6f042a5bc123b69744d1e6a6b98ef4c3663d3054631a0`.
