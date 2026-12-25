# Camera path notes

All times and frame numbers on this page are story time, the clock of the first 144-second film. They are also film time up to
95 s. After the underworld, from story time 102 s, add 24 s or 576 frames for the film and the command line.

Summary: `camera/path.h` is the 144 s flight as one function, `shot::camera(seconds)`. The vertical ascent is the
line x = 0, z = 0, so the crown sits at z = +1900. The film opens under the drives of the packet ship, passes below
its whole length for about nine seconds and then gives the frame back to the planet. From 48 to 81 s the camera
behaves like an operator following things in the city: it meets the eyes of a passenger on the gallery, follows a
courier, waits under the carrier, rises to its keel and looks down before it drops. It swerves round a freight lift into
a service shaft and keeps level with two police officers on their deck before it joins the crowd. The market pass runs at
y 9 to 10, and the film starts and ends over the -Z side of the planet. `camera\validate.cmd` builds and runs the checks; all 44
pass.

## Conventions

- Metres. +Y up, +Z travel, +X screen right. Planet centre (0, -6e6, 0), radius 6e6, so the road deck y = 0 touches
  the sphere at the origin.
- Degrees. Yaw + looks right, pitch + looks up, roll + lifts the camera's right edge (a bank to the left).
- `vfov` is the vertical field of view of the full 16:9 canvas.
- `shot::basis(pose)` returns the camera axes in world space. With c/s the cosine and sine of each angle:
  - forward f = (sin yaw cos pitch, sin pitch, cos yaw cos pitch)
  - r0 = (cos yaw, 0, -sin yaw), u0 = (-sin yaw sin pitch, cos pitch, -cos yaw sin pitch)
  - right r = r0 cos roll + u0 sin roll, up u = u0 cos roll - r0 sin roll, and f = r x u.
- Time is clamped to 0..144.

## How the path is built

Every channel is a polyline of keys `{time, value, half-width}`. Each corner is blended over time +- half-width
with the integral of a septic smoothstep, so every channel is C4: velocity, acceleration and jerk are continuous,
and a flat stretch between two corners is held exactly (the ascent axis).

- City leg (37 s to 115 s): `kX`, `kY`, `kZ` in plain metres.
- Orbit legs: `kHighIn` and `kBackIn` add height and distance behind in log space for the descent. `kBackOut` makes
  the distance to the crown grow as a pure exponential for the recede, and `kLift` is the tangent of the crown's
  depression, so the crown's place in the frame is set directly. All four are exactly zero from 39.6 s to 115 s.
- Closing turn: after 137.5 s `kSide` keeps growing and `kYaw` follows it, which carries the camera round the vertical
  through the crown at 1 degree a second. The end values of `kBackOut` and `kLift` hold the height and the distance to
  that vertical of the earlier ending, so only the bearing changes. Nothing before 133 s moves.
- Opening: `kHullX`, `kHullY` and `kHullZ` place the camera in the frame of the packet ship, in hull units of 143 m,
  while `kLeave` is 0. `kLeave` moves it onto the orbit legs between 11.4 and 16.5 s. From 16.5 s the opening adds
  nothing. `packet()` repeats the orbit of `src/orbit_track.h` in doubles; change both together.
- The yaw adds a lead into any sideways slip (0.7 x the heading of the city velocity), and the roll adds a bank of
  1.1 degrees per m/s^2 of sideways acceleration. Both follow from `kX`. In the skylanes `kHeld` cuts both to 35%,
  so the gaze comes from the yaw and pitch keys and the bank stays under 7 degrees.

To retune, edit the key tables and rerun the validation.

## Cue by cue

| Cue | What the camera does | Anchors for set dressing |
|---|---|---|
| 0-18 | Passes under the packet ship from drives to prow, then climbs away to the orbit legs. Banked 9 degrees easing to 2. The gaze keeps tilting down after the prow, so the dive grows out of the hold. See the next section. | Camera from (-321 km, 786 km, -2470 km) to (-45 km, 1066 km, -1267 km). The planet covers 33% of the first frame, 21% at the least and 40% at 12 s. |
| 18-40 | Pitches over to -77 and falls on the canyon, then levels out inside the clouds: pitch -77 at 33 s, -35 at the cloud base, -18 by 38 s. Cloud top at 34.4 s, cloud base at 36.3 s, corridor (y 3600) at 36.9 s. Brakes from 640 m/s at 35 s to 176 m/s at 38 s and sinks over the skyline with the horizon in the upper half of the frame. | The camera aims at the canyon entry, x = 0, z = -2875, until 33 s. By 30 s it is at y 11.9 km, z -7.1 km. Radial features should converge on z = -2875. Skyline glimpse: (0, 3561, -2873) at 37 s, (0, 3332, -2859) at 38 s, (0, 2981, -2831) at 40 s, passing y 3200 at 38.8 s; the view is along +Z with the cloud base overhead. |
| 40-53 | Drops into the canyon at up to 289 m/s looking forward (pitch -16 to -13), brakes, hovers past a balcony on the right wall, looks over the rail and falls into the lane. | Balcony pass: closest at 47.0 s at (41.0, 1685, -2748), 4 m from the rail at x = 45, speed 5 m/s, yaw +21, pitch -7. |
| 53-79 | Skylanes, y 1441 to 1461, 60 to 110 m/s, vfov 66 to 63. See the next section. | Lane travel z -2460 (53 s) to -405 (76 s). Ships hang on the camera position at 56 s (-4.0, 1451.9, -2171.9), 59 s (-7.6, 1448.8, -1911.4), 65 s (-1.5, 1444.5, -1481.0) and 73 s (6.5, 1449.6, -706.1). |
| 79-98 | Drops 1440 m at up to 281 m/s, round the freight lift and down the service shaft, holds the patrol at 4 to 5 m/s, then drifts along the street at 10 m/s, glancing left then right, and tilts up. See "Checkpoint and market". | y <= 15 from 85.5 s (z -105) to 97.4 s (z -3). Height 8.9 at the patrol, 9.5 at 89 s, 8.8 at 96 s. x is -9.5 at 86 s, +6 at 92 s and then 0. Stops on the axis at 99.5 s. |
| 98-119 | Rises on x = 0, z = 0 at up to 523 m/s looking up at 64 degrees, tilts down through the vapor, floats beside the crown. | y 1450 at 102.2 s, 3200 at 105.5 s, vapor 3800 to 4900 from 106.7 s to 109.1 s. On the axis until 115 s. At 114 s: (0, 5400, 0), pitch +2, vfov 60.6, rising 25 m/s. Tallest spires (y 6350) at 0.78 of the half height above centre, near ring edge (y 4900) at 0.72 below, cloud horizon just under centre. |
| 119-144 | Pulls straight back from the crown and climbs. As the climb eases it keeps going sideways, round the crown's vertical at 1 degree a second to the last frame: the stars slide on at 1.0 to 1.4 px a frame at 1080p instead of stopping, the lights turn about the crown at 0.2 px a frame near it and 0.8 to 1.1 at the frame edges, and the limb and the crown hold within 0.04 and 0.11 px a frame. The pull-back starts gently at 115 s. | (1, 5648, -631) at 119 s, (2.4 km, 45 km, -64 km) at 128 s, (466 km, 2355 km, -2383 km) at 144 s. Final altitude 2701 km, yaw -11.1, pitch -38.7, roll -6.5, vfov 40, limb at 70% of the frame height. The crown stays within 0.27 of the frame centre throughout. |

Sun and moons:
- A sun at direction (-0.12, 0.03, 1) sits at (-0.12, -0.01) in the frame at 114 s: on the cloud horizon, just left
  of the spire.
- Both moon centres stay in the frame for 0 to 12 s.
- The film opens 2500 km toward -Z. With the sun fixed near +Z that is the night side, so the sun needs to be
  elsewhere for 0 to 40 s. At the end the camera is back over -Z looking toward +Z, so night comes up from the
  bottom of the frame and the terminator moves away toward the limb. The closing turn swings the view 6.5 degrees
  further toward -X between 133 and 144 s, the side the sun went down on.

## Packet ship, 0 to 16.5 s

The hull never fits in the frame. It is cropped from the first frame, and its far end stays small and almost still
while the near plating slides over the lens. That difference tells the length. The planet and the small moon are in
view all the time. The large moon stands clear beside the drives at first, slides behind the hull at about 60 and
appears again from under the round terminal at the prow at 200. Positions are aft, dorsal and starboard of the
ship's origin in hull units of 143 m. The gap is to the envelope x -286..208, y -54..62, z -64..64.

| Time | Frame | Body | Eye | Sound proposal |
|---|---|---|---|---|
| 0.0 | 0 | Below and behind the drives at (325, -100, 52), closing 5.7 km/s. Gap 18.0 km. | Yaw +20, pitch -9.5, vfov 60. Planet low in the frame, drives cropped by the top edge. | Start inside the sound: a low drive tone already running, upper left. No hit on the cut-in. |
| 2.8 | 67 | Under the stern edge. Closing speed grows to 9.3 km/s by 5 s. | Pitch rises to about -4 by 4.6 s, with the hull. | The bright drive noise goes behind and dulls over about 1 s. The sub stays. |
| 3-8 | 72-192 | Along the keel, 4.4 to 5.5 km below the envelope. | Nearly still, yaw +19 to +16. Parallax does the work. | Slow structural hum moving front to rear. Sparse, large events with long tails. |
| 8.0 | 192 | Closest stretch, gap 4.4 km. | Starts down towards the planet. | Fullest low end. |
| **8.3-8.7** | **200-208** | The large moon appears below the round terminal, first sliver at 200, free of the hull at 208. | Pitch -7.5 to -8.3, sinking. | A thin high tone or a music phrase can enter here. |
| **8.8** | **211** | The prow leaves the top of the frame. | Pitch -9, sinking. | The hum ends within 0.5 s. Leave the gap open. |
| 10.5 | 251 | Passes the prow out of sight, smallest gap 3.7 km. | Planet grows, turning back to yaw +1.5. | Near silence. |
| 12.0 | 288 | Climbing away to starboard. | Planet covers 40% of the frame, limb just below the centre line. Tilting down at an even 1.6 degrees a second. | The theme of the planet takes over. |
| 13.9-16.9 | 333-406 | Same climb, turning into the fall. | The large moon leaves through the top edge without a stop while the tilt gathers, 1.7 degrees a second at 336, 2.4 at 384 and 3.2 at 396. | |
| 16.5 | 396 | On the earlier path. | On the earlier path from 16.5 s. | |

- The moon times are read from the print `past-the-liner` (0 to 479). The gaze up to frame 223 has not changed since, and
  up to 231 it differs by less than 0.001 degrees.
- The present mesh from `src/orbitals.h` ends well inside the envelope, so a hull that fills the envelope leaves the
  frame later, at 10.44 s at the latest, and may uncover the moon later.
- The envelope moves at most 155 px a frame at 1080p, and only at the frame edge nearest to the lens.
- The orbital station is in the frame from the start until 9.3 s, 44 px high at first and 105 px at 8 s. On the way home it
  is 89 px high at frame 3844 and rests at 20 px near the centre from 3960 on. The cargo ship is a
  speck of 8 px at the start, 44 px wide at 12 s, and leaves at 17.3 s. Both overlap the packet ship in time.
- The camera stays below and to starboard of the drive plumes of `exhaust()` in `src/light.cu`.

### From the prow to the dive, 9.3 to 16.5 s

Only yaw and pitch differ from the earlier path here, from frame 224 to 395. Position, roll and lens are the same.
Before, the tilt braked from 3.9 to 0.6 degrees a second at 336 and then picked up again. The body was still climbing, so
the planet slowed, stopped at 360 and turned back, with the moon cut in half above it. Now the tilt eases to 1.6 degrees
a second and only gathers from there, and the yaw takes 2.6 s instead of 1.6 to settle on each side of 13 s.

| Measured at 1080p | Before | Now |
|---|---|---|
| Large moon cut by the top edge | 305-406, 102 frames | 333-406, 74 frames |
| Slowest movement of the surface, 264-396 | 0.08 px a frame at 360 | 0.76 px a frame at 341 |
| Fastest downward drift of the surface | 0.95 px a frame | 0.50 px a frame, while it slides sideways at 3 |
| Largest turn acceleration of the gaze, 216-420 | 2.9 deg/s^2 | 2.0 deg/s^2 |

- The surface is measured on the vertical centre line, 160 px below the centre.
- The pose at 16.5 s has the moon's lower edge 40 px inside the frame. To cut the moon for less than 40 frames, the
  gaze would have to hold, tilt faster than at 16.5 s and brake again before it. A version with a hold and a quick dip
  got 61 frames but drove the surface back at 1.6 px a frame.
- An earlier brake cuts the moon for two frames less, but the planet then covers less than 40% of the frame at 12 s,
  which the check does not allow.

## Gallery glance, 45 to 51 s

The passenger leaning on the rail at z -2738.8 looks at the lens, and for 17 frames the camera lets them. The body
brakes to 5 m/s instead of 10 and the gaze turns with the passenger, so the near rail and the walkers keep sliding by
while the face almost rests. The face is never locked: it drifts from just right of the centre towards the upper right,
faster in every frame after 1126, until the fall takes over. The lens follows its old curve, with no punch-in.

| Time | Frames | Body | Passenger's eyes |
|---|---|---|---|
| 45.8-46.7 | 1099-1120 | Brakes from 27 to 7 m/s. | Rise into the frame from below, under 16 px a frame from 1115. |
| **46.71-47.38** | **1121-1137** | Drifts at 5 m/s, still sinking 2.4 m/s. | Within 145 px of the centre at 1080p, 11.6 to 8.5 m away. |
| **46.83-47.17** | **1124-1132** | Same. | Eye contact, at (59, 11) to (87, 37) px right of and above the centre. |
| 47.4-48.0 | 1138-1153 | Starts to sink at 47.75. | Slide to the upper right and leave the frame at 1153, 48.04 s. |
| 48.0-49.7 | 1153-1193 | Below the deck surface from 47.95 s. Sinks 57 m/s at 49.25. | The gaze turns off to the left and down into the lane. |

Movement of the eyes in px a frame at 1080p:

| Frame | 1121 | 1124 | 1128 | 1132 | 1134 | 1136 | 1140 |
|---|---|---|---|---|---|---|---|
| Before | 17 | 22 | 30 | 42 | 50 | 62 | 98 |
| Now | 7 | 4 | 5 | 8 | 10 | 14 | 23 |

The position at 47 s and the sideways path are unchanged, and so is the bank. Height and travel along the lane differ by
at most 3.6 and 4.0 m, near 48.4 s. The nearest part of the city is 3.65 m away, against 3.26 m before. The path joins
the earlier one again at 50.95 s.

## Skylanes, 44 to 81 s

The operator has a reason for each look: the people on the gallery, the depth below the rail, the courier that
overtakes, the hull that courier dives under, the gap of light behind the hull, and the drop. The eye moves first and
the body follows about half a second later. Only 45.05 to 81.0 s differs from the earlier path.

| Time | Body | Eye | Sound proposal |
|---|---|---|---|
| 47.0-48.2 | Drifts by the gallery at 5 m/s. | Meets the passenger at the rail, yaw +21 to +24 at 47.7, easing to +21. | Room tone and voices close on the right. |
| 48.2-50.0 | Lets go of the rail. Sinking 50 m/s faster by 49.3. | Over the edge, pitch -22 at 50.0. | Voices cut behind the deck edge at 48.2. Air rises from below. |
| 50.0-53.0 | Swings out to the middle, up to 110 m/s. | Across to the far wall, yaw -12 at 51.0, level by 53.0. | Wide canyon reverb opens, wind peak at 51.5. |
| 53.0-54.8 | Settles in behind the slow courier. | Still, straight ahead. | Wind falls back. The courier's motor is alone in front. |
| 55.0-56.8 | Slips left. The courier, on the right, shows its whole side from 53.9 s and is closest at 55.9 s, 4 m. | Level. | Dry pass centre to right, peak at 55.9. |
| 56.8-59.3 | Eases from 88 to 80 m/s. | The overtaking courier is level with the lens at 57.36 s, below left. Yaw -18, pitch -8 at 58.2 to follow it. | Its own pass, rear left to front left, peak at 57.36. |
| 59.3-61.6 | Sinks 7 m, 80 m/s. | From the courier up to the bow, pitch +20, yaw +14 at 61.5. | Sub enters at 59.6, below the music. High traffic thins out from 60.5. |
| **61.63** | **Bow overhead.** | Still rising to +30. | Pressure drop, canyon reverb closes. No impact. |
| 62.5-64.0 | Slowest stretch, 70 to 60 m/s, height within 1 m. | Held on the spine, yaw +19, pitch +30. | Hull drone and slow machinery. Leave room for single foley events. |
| 64.0-67.2 | Crosses below the spine at 65.0 and climbs 18 m to the keel. | Turns back over the spine, yaw +16 to -18. | Drone pans right to left. Close detail gets louder with height. |
| **67.21** | **Closest to the hull surface, 12.8 m.** | Pitch +30. | Loudest mechanical detail, then engine roar from ahead. |
| 67.3-69.6 | Speeds up from 94 to 109 m/s, sinks away. | Waits for the stern edge, then comes down to level. | |
| **68.16** | **Stern clears.** | Pitch +22 on the way down. | Sub stops, reverb and wind open again within 0.3 s. |
| 70.0-71.7 | Lined up behind the tug. | Still. | Tug motor in front. |
| 71.8-74.3 | Slips right. Tug closest at 72.81 s, 2.0 m, on the left. | Yaw -9 at 73.0. | Dry pass centre to left, peak at 72.81. |
| 74.3-76.4 | Brakes from 109 to 71 m/s and floats up to y 1453.2 at 76.38 s. | First to the right, yaw +8 at 75.4, then down, pitch -15. | Motors and wind die away. Near silence at 76.4. |
| **76.6** | **The dive starts.** Falls 50 m/s at 77.4, 100 at 77.85, 200 at 78.9. | Pitch -20 at 77.1, -56 at 80.0. | Wind from nothing, full at 79.0. |
| 80.6 | Turns off round the freight lift, see the next section. | | |

The distances to ships come from the meshes of `src/world.h` at 48 samples a second. The gaps between the world
bounds in `scripts/check-traffic.cmd` are smaller: 3.47 m to the first courier, 1.24 m to the tug and 3.64 m to the
carrier. The carrier hangs 39 m above the camera position of 65 s, so anything more than 3.6 m below its present
lowest point fails that check near 67.4 s. Ordinary lane traffic is not part of that script. Measured on the same
meshes, the nearest ordinary craft from 53 to 81 s is 5.4 m away.

## Checkpoint and market, 79 to 90 s

Below the last traffic deck the street is blocked by a freight lift on its way down, so the camera goes round it to the
left, and the open service shaft beside the lift is the way that is left. The market shows through the front girders long
before the floor arrives. At the foot the camera levels out just above a patrol deck, lets two officers walk up to it,
turns its head after them and lets them go. Then it swings right into the crowd. Only 79.1 to 89.95 s differs from the
earlier path.

The lift has to read as the reason for the turn, so the camera falls faster through the traffic decks and is already
braking when it reaches the car: 281 m/s at 80.5 s, 163 at 82.2, then 174 down the shaft. The eye tips 7 degrees further
down to keep the car near the middle of the height. The car is whole in the frame and over 100 px wide at 1080p for 15
frames, 1963 to 1977, and leaves on the right in the next four. The lens plays no part: 3 to 6 degrees of extra focal
length added one or two frames.

| Time | Frames | Body | Eye | Sound proposal |
|---|---|---|---|---|
| 79.1-80.6 | 1899-1934 | Falls from 217 to 281 m/s. Passes the lowest traffic deck, y 830, at 80.57 and the switchhouse opening, y 796, at 80.69. | Down the street, pitch -48 to -60. | Motors close overhead at 80.6, then dull, through steel. |
| 80.6-82.3 | 1934-1976 | Swings 12 m left, x -4 to -16, and brakes from 281 to 163 m/s. Roll +7 going in and -8 coming out. | Yaw -20 at 82.1, into the turn, pitch -66. The car grows from 100 px at 1963 to 380 px at 1976. | The lift's winch from the lower right, rising. |
| **82.65** | **1984** | Level with the lift car at y 395, 12.5 m away on the right at 82.68. | Coming back, yaw -16. | The lift passes right, peak at 82.65. |
| 82.9-84.75 | 1990-2034 | In the shaft, 174 to 109 m/s down, 25 m of travel towards the market. | Yaw -12 to -2, pitch -62 to -29. The market is framed by the front girders from 83.3. | A close, hard room. A ring passes every 0.2 s. First market sound from below. |
| 84.75-85.6 | 2034-2054 | Flares out of the shaft under the lantern strings, peak 117 m/s^2 at 85.0. | Level by 86, pitch -14 at 85.6. | The shaft lets go within 0.3 s. Wind down to nothing by 85.5. |
| **85.6-87.5** | **2055-2100** | **The hold.** 4 to 5 m/s at y 8.9 to 9.1, 2.6 m outside the rail. | The officers walk up from 16 to 6 m. Yaw -4 to -24. | Boots on metal, alone, from 85.6. Gate at 86.2. |
| 86.4-87.2 | 2074-2092 | Same. | One officer looks up. | No motors, voices low. |
| 87.6 | 2102 | Starts to move right. | Nearest officer 6.2 m away. Their faces leave the frame on the left at 87.6 and 87.7. | Boots loudest at 87.6, then behind on the left. |
| 87.6-88.8 | 2102-2131 | 7 m to the right, out of the light of the deck. | Turns back to the street, yaw -24 to -8, red fan on the left. | The market opens, warm and wide. |
| 89.95 | 2159 | Back on the earlier path. | | |

The camera and the scene use the following dimensions.

| Part | Place | Why |
|---|---|---|
| Freight lift | Car 8 x 10 x 8 m centred at x 0, z -135, y = 402 - 48 (t - 82.49). Guides at x -4.6 and +4.6, y 66 to 560. | The reason for the turn. |
| Service shaft | Open frame x -25 to -6, z -150 to -102, y 66 to 400, hung on the left facade at x -33.5. The rear face is open above y 345, where the camera comes in. Rings 29.5 m apart. | At 170 m/s the camera falls 7.1 m a frame, so a ring every 6 or 12 m would strobe. |
| Patrol deck | Top at y 6.07, flush with the left gallery, x -19.12 to -11.3, z -112 to -86, at most 0.7 m deep. Open rail at x -11.4, 1.05 m high. | The stall signs below reach y 4.8. The rail crosses the shins, so a solid panel would hide the gait. |
| Officers | 1.858 and 1.732 m, z = -91.4 - 1.25 (t - 87), at x -12.2 and x -13.3, the inner one 0.45 m ahead. | The stagger keeps the two from covering each other as the camera comes past. |

The switchhouse surrounds the opening at y = 796. The patrol deck extends to x = −19.12 to meet the gallery. The camera check measures the planned volumes. The crowd check measures the built steelwork and the moving patrol.

Size of the officers at 1080p:

| Frame | 2055 | 2064 | 2072 | 2080 | 2088 | 2094 | 2100 |
|---|---|---|---|---|---|---|---|
| Height, px | 123 | 158 | 185 | 220 | 266 | 308 | 358 |
| Distance, m | 15.6 | 12.9 | 11.1 | 9.4 | 7.8 | 6.8 | 6.2 |

Nearest parts of the present city: 3.13 m to a stall canopy near (-8.2, 4.4, -109.5) at 86.16 s. Nearest ordinary
craft from 79 to 84.75 s: 8.2 m, at 79.1 s.

## Real underworld, 95 to 126 s of film time

`depths::camera(film)` in `camera/depths.h` is one take that leaves `shot::camera` at 95.0 s and is back on it at 126.0 s
(story time 102.0). It has its own key tables, mixed with the present camera over 95.0 to 96.8 and 124.6 to 126.0 by a
ninth-order fade, so position, angles and lens agree at both ends up to the fourth derivative. All times in this section are
film time. The street and the shaft are `src/depths*.h`, the cavern round them is `src/cavern*.h`. Shared positions and light
are in `src/depths_layout.h` and `src/cavern_layout.h`. `scripts\check-depths.cmd` checks the camera, the street and the seams,
and `scripts\check-cavern.cmd` the cavern.

There is one opening, |x| < 3.2 and |z| < 7.5 in the street. The camera falls through the shaft under it, drops out of the
ceiling of a cavern about 3.5 km wide, glides backwards and down past a city that hangs from the ceiling, lands in the dead
street on the floor and rises through the opening again. Street level is y 0, the ceiling of the cavern y -85 to -170, and its
floor and the dead street y -640. The one great light is a round well in the ceiling at x -170, z 520, radius 206.

| Film time | Frame | Body | Eye | What happens | Sound proposal |
|---|---|---|---|---|---|
| 95.0 | 2280 | (2.6, 8.9, -25), 10 m/s along the market | Yaw 3, pitch 7, vfov 49 | Leaves the present film. The crowd thins and walks round an old railed opening. | Market still full. Cold air from below starts under it. |
| 95.8 | 2299 | (1.6, 8.9, -17) | Pitch 14, the highest | Last look up at the lanterns. | |
| 97.2 to 98.0 | 2333 to 2352 | Over the rail at z -5, starts to fall | Pitch -14 to -37 | Tips over into the opening. | Market narrows to one side, then above. |
| 98.47 | 2363 | Passes the paving, 17 m/s | Pitch -51 | Underside of the street: slab edge, roots, girders, drains, cables. | Market shuts like a lid. Water in pipes. |
| 99.16 | 2380 | y -13.4, 20 m/s | Pitch -65 | Bricked and boarded windows. | |
| 99.82 to 100.48 | 2396 to 2412 | y -26.6 to -40 | Pitch -69 | Dead shop front with figures in the window. | One loose sign, metal on metal. |
| 100.76 | 2418 | y -45.6 at (5, 5) to the right | Pitch -69, roll 5 | Stopped train hanging over the shaft, one red lamp. | Slow creak under load, right. |
| 101.06 to 102.15 | 2425 to 2452 | y -51 to -74, swings back at 25 m/s | Pitch -69 to -58 | Torn floors and cut-open rooms. | Wind through open rooms. |
| 101.95 | 2447 | y -70 | | The last work lamp, on an old siding at (3.2, -75.2, -18.6), dies as we swing over it. It stutters once at 101.55. | Relay click, hum stops. The last machine sound. |
| 102.4 to 102.75 | 2458 to 2466 | Out of the ceiling at (0, -82, -32), 47 to 99 m/s | Pitch -50 to -37 | The rim of the shaft goes by and there is no floor. | The room opens: near silence, then its size. |
| 102.75 to 106 | 2466 to 2544 | Glides backwards and down, out to (-59, -324, -146) at 104.2, up to 199 m/s | Pitch -37 to -3, yaw -10, roll 4 to -5 | The great view, open from 102.7 to 105.5: the daylight that falls through the whole opening, the hanging machine at (-112, -262, 262), the far city black against red light from its streets and furnaces, the great pillar at (62, 218), towers that hang from the ceiling, five patrol craft. | Groan of the hanging machine at 103.7. |
| 104.35 | 2504 | y -350, 172 m/s | Pitch -3 | The accent. The power returns to a district on the near side of the great pillar, stutters, and more than half of it fails from 105.02. | |
| 106 to 107.4 | 2544 to 2578 | Lands at the end of the street, 105 to 4 m/s | Pitch -8 to -2 | Roofs come up on both sides. A tube lamp at (3.7, -635.9, -50.4) tries to strike at 106.08 and 106.46 and catches at 106.92. It drops out once, 107.54 to 107.72. | Heavy stop. Starter ticks, 0.15 s of buzz each, then the buzz holds. A cough at 107.38. |
| 106.92 | 2566 | y -638.4, head height, 4 m/s | Pitch -4 | Level flight along wet paving. One fire, and one figure standing in the light at the far end. | Water under everything, close and dry. |
| 106.98 to 108.12 | 2568 to 2595 | | | A rat darts from (3.3, -44.3) to (-2.6, -41.3) past the reflection of the fire. It stops from 107.40 to 107.64. | Claws on wet stone, right to left. |
| 108.12 | 2595 | | | It knocks a loose iron sheet at (-2.5, -41). The sheet slaps back at 108.29, 108.42, 108.51 and 108.59. | One crash and four smaller ones, left, 5 m. |
| 107.95 | 2591 | (-1.3, -638, -46.7) | Yaw 16, held to 108.6 | The hunched figure at the barrel fire, (2.35, -40.6), turns his face to us. He stays in the picture until frame 2615. | Fire crackle, right, 7 m. He stops moving. |
| 108.2 | 2597 | | | The far figure walks out of the light, to the left. | Eight slow steps, 45 m away. |
| 108.6 to 113.3 | 2606 to 2719 | | | Two officers come in from the right side of the square, dark, 41 to 15 m away. | Nothing until 111, then heavy steps far off. |
| 109.9 to 111.0 | 2638 to 2664 | Under the fallen bridge, z -39 to -34 | Yaw -6 to -15 | Iron and torn cables overhead. | Drips on iron, close above. |
| 110.35 to 110.95 | 2648 to 2663 | z -37 to -35 | | Someone in a lit doorway at (-5, -30.6) steps back. The door shuts at 110.95. | Two steps, latch. Left, 8 m. |
| 112.35 | 2696 | (-0.8, -638.1, -28) | Yaw -16 | A red police searchlight strikes from a craft that hangs 27 m over the square, lowered on a cable from 111.25 to 113.9. Someone runs, 112.5 to 114.3. | Arc strike, motor and cable winch. Running steps, right to left. |
| 112.62, 112.93 | 2703, 2710 | | | The officers switch on their hand lamps, the front one first. | Two clicks, 0.3 s apart, 18 m away. |
| 112.72 | 2705 | z -27 | Yaw -12 | A child's face behind a lit slit at (-4.7, -22.6) drops. The light goes out at 113.12. | Small thud, then a switch. |
| 113.35 | 2720 | z -25 | | The beam is on the right wall, then comes back. | Beam hum swells. |
| 114.32 | 2744 | (-1.6, -638.4, -21.5) | Yaw 6, pitch 6 | The beam is in the lens, once. A red glare grows from 113.83, floods the wet street and the houses until 114.44 and is gone at 115.02. | The one hard accent. Everything else ducks. |
| 115.0 to 117.0 | 2760 to 2808 | z -19 to -8, 5.7 m/s | Yaw 13 to 16 to 7, pitch 4 | The officers come past. Best seen 115.0 to 115.6, 8 to 5 m away. Closest at 116.05, 3.1 m to the right and out of the frame. | Heavy steps in time, breath through a hose, right. |
| 117.4 to 118.7 | 2818 to 2849 | z -6 to -1 | Pitch 14 to 41, yaw 3 to -4 | The beam goes out. The camera looks up between the houses at the well of light and the great pillar, past one lit bulb that swings on a cable at (3.8, -614.5, 6.2). It dips once at 118.3. | Lamp dies. Hold the breath. An answer from the dark at 117.0. |
| 119.0 | 2856 | On x 0, z 0, starts to rise | Pitch 42 | The search craft leaves overhead with its lamp drawn up under the belly. Its underside is in the picture from 2868 to 2885, 40 to 16 m away. | Air begins to move upward. |
| 119.5 to 121 | 2868 to 2904 | y -634 to -430, 23 to 255 m/s | Pitch 40, yaw -8 | Out of the roofs. The city falls away while the light column and the hanging towers stay in view. | Pressure rises. |
| 121 to 122.23 | 2904 to 2934 | y -430 to -80, 290 m/s | Pitch 47 to 80, yaw to 0 | The well goes out below and the shaft comes in above: a gate with a rim of cold tubes, four red corner lamps and rows of bulbs that lead to it, inside a dead fan. | |
| 122.23 to 122.5 | 2934 to 2940 | Up the shaft, 290 m/s | Pitch 82 | Dead floors go by in six frames. | |
| 122.51 | 2940 | Passes the market street, 290 m/s | Pitch 83 | The market is there for a tenth of a second. | One gust of voices and light, then gone. |
| 125.3 | 3007 | y 1000, 518 m/s | Pitch 64 | The present ascent. | |
| 126.0 | 3024 | (0, 1368, 0), 519 m/s | Pitch 63.5, vfov 61.7 | Back on the present film. | |

Speeds: 25 m/s at most in the shaft, 199 m/s in the glide, 3.3 to 5.7 m/s in the street, 290 m/s through the market and 519 m/s
at the end. Greatest acceleration 191 m/s2 at 102.9 s (the present ascent has 163), greatest turn 40 degrees a second at 102.7 s.
The camera keeps 2.6 m from the set in the fall, 22 m from the cavern in the glide, 3.0 m in the landing and 1.1 m in the street.

## Validation

Run `camera\validate.cmd` (MSVC, C++17). It prints the anchor table below and one PASS or FAIL line per check, and
returns 0 only when all pass. Only MSVC 14.44 was used; no other compiler is installed here.

The budgets are in the first lines of `camera/validate.cpp`:
- Corridor: |x| < 43 and y >= 4 whenever y < 3600.
- Skylanes: 10 m from every bridge, treated as a box with its trusses and brackets, and 3 m below the lowest point of
  the carrier. The bridge check runs to 90 s and includes the two low crossings. These replace the flat lane height of y 1450, which was a creative choice. The earlier path came within
  7.5 m of a bridge box in the dive; this one keeps 12.7 m.
- Eye line: the point the camera flies towards stays in the frame from 53 to 76 s. This replaces the limit of
  15 degrees between the view and the flight direction.
- Packet ship: 20 hull units (2.9 km) from its envelope for 0 to 45 s, in the frame without a break until it leaves
  for good, and at most 160 px of movement a frame at 1080p.
- Hold: the large moon is whole up to frame 330 at least and cut by the top edge for at most 80 frames, and the surface
  moves more than 0.5 px a frame at 1080p from 264 to 396.
- Gallery: the passenger's eyes move less than 16 px a frame at 1080p for frames 1121 to 1137 and less than 8 px during the
  eye contact, at most 12 m away, within 200 px of the centre and seen over the rail. They stay in the frame for more than
  eight frames after that, and no step is more than 1.25 times the one before.
- Checkpoint: at least 4.5 m inside the shaft frame, 8 m from the lift and 2.5 m from the patrol deck with its rail.
- Lift: the whole car in the frame and over 100 px wide at 1080p for at least 14 frames.
- Closing drift: for frames 3360 to 3455 the camera turns 0.8 to 1.2 degrees a second round the crown's vertical, a star
  above the limb moves 0.8 to 1.3 px a frame at 1080p, the limb at most 0.1 px and the crown at most 0.25 px. The
  earlier ending turned 0.01 degrees a second and moved that star 0.12 to 0.27 px.
- Patrol: both officers whole in the frame for frames 2055 to 2100, over 115 px tall, over 180 px from frame 2072 and over
  300 px at the peak, never nearer than 5 m. Their faces keep to the limits of the gallery: 16 px a frame for 2062 to 2086
  and 8 px for 2062 to 2080.
- Section edges: the poses at 16.5, 18, 24, 33, 40, 44, 45, 78, 79, 90, 92, 95, 98 and 105 s match the earlier path within 0.001.
- Acceleration: 220 m/s^2 plus 0.45 /s^2 per metre of altitude. The largest values inside the city are 184 m/s^2
  braking through the clouds, 163 m/s^2 leaving the market and 130 m/s^2 arriving at the crown. The pull-back from
  the crown is exponential in the distance to it, so its acceleration grows with that distance: 450 m/s^2 at 119 s,
  2.5 km from the crown.
- Speed above the city: at most 0.70 of the altitude per second.
- Turn rate 22 deg/s and turn acceleration 45 deg/s^2. The two near-pass windows (54 to 58.5 s and 70.8 to 75.3 s)
  allow 60 deg/s^2, down from 140, and no extra turn rate.
- Continuity: the acceleration and angular acceleration jump rates stay the same when the step shrinks from 1/240 s
  to 1/960 s, which they would not across a discontinuity.

Output of the last run:

```
ANCHORS (metres, degrees; speed m/s; accel m/s^2; alt = height above the planet sphere;
limb = height of the planet's edge in the frame centre, -1 bottom to +1 top, 9 = not in frame)
     t            x            y            z     yaw   pitch   roll  vfov      speed      accel         alt  limb
   0.0    -318862.4     785596.8   -2468239.5   20.00   -9.50   9.00  60.0    71112.4        0.0   1227600.2 -0.15
   6.0    -221768.6     878346.6   -2054279.4   17.99   -4.48   6.75  58.5    73907.2      740.8   1181984.2 -0.40
  12.0    -107907.6     975414.4   -1641340.9    5.79  -18.44   4.50  43.4    73674.1     2026.8   1166732.1 -0.06
  18.0     -45142.3    1065949.5   -1267094.2    0.19  -33.66   2.25  40.3   146383.0   129200.4   1178802.7  0.51
  21.0     -13368.0     545060.0    -537817.4    0.00  -50.80   1.13  42.5   329703.5    80454.8    567133.1  9.00
  24.0      -1584.2     142525.0    -113948.0    0.00  -67.22   0.21  45.0    88205.2    44178.9    143582.0  9.00
  27.0        -92.1      37865.4     -24867.0    0.00  -74.52   0.00  47.5    19973.0     9812.5     37916.6  9.00
  30.0         -0.5      11913.1      -7085.0    0.00  -75.74   0.00  50.0     4550.4     2434.8     11917.3  9.00
  33.0          0.0       6079.3      -3508.4    0.00  -76.26   0.00  52.4     1092.3      349.6      6080.4  9.00
  35.0         -0.0       4508.3      -2948.5   -0.00  -55.26   0.00  54.0      635.7      183.6      4509.0  9.00
  36.0         -0.0       3950.9      -2889.6    0.00  -39.74   0.00  54.8      481.2      177.1      3951.6  9.00
  37.0         -0.0       3561.2      -2873.0   -0.00  -25.27   0.00  55.6      299.7      169.0      3561.9  0.82
  38.0          0.0       3332.1      -2859.0    0.00  -18.02   0.00  56.4      176.4       69.4      3332.8  0.54
  40.0          0.0       2980.8      -2831.0    0.09  -15.95  -0.49  57.1      239.4       95.6      2981.5  0.46
  42.0          5.8       2420.7      -2803.0   10.12  -14.37  -4.84  55.1      288.7        4.4      2421.4  0.44
  44.0         24.4       1885.2      -2775.9   13.72  -12.69   0.00  52.3      207.1      109.3      1885.8  0.41
  46.0         40.0       1692.3      -2755.5   17.97  -10.21   6.59  49.5       20.6       31.1      1692.9  0.34
  47.0         41.0       1685.0      -2748.0   20.53   -7.06   0.57  49.1        5.4        0.6      1685.6  0.22
  48.0         40.1       1682.0      -2743.2   23.10   -6.44   4.85  50.6        8.4       19.4      1682.6  0.19
  50.0         24.8       1595.4      -2710.4   -3.71  -21.92   0.00  55.7       80.7       33.8      1596.0  0.71
  52.0          7.1       1465.9      -2563.3   -7.85   -6.55  -2.12  60.8      108.3       51.6      1466.4  0.16
  53.0          3.6       1449.3      -2460.0   -1.28   -0.31  -1.41  63.2      104.0       16.6      1449.8 -0.03
  55.0          3.4       1452.5      -2260.8    1.91    0.48   4.16  65.7       91.1       13.5      1452.9 -0.05
  56.0         -4.0       1451.9      -2171.9    0.60    0.24  -0.01  65.8       88.6        0.0      1452.3 -0.04
  57.0        -11.0       1451.1      -2083.9  -12.54   -0.89  -4.86  65.7       88.1       12.6      1451.5 -0.01
  60.0         -7.0       1446.1      -1831.0   -3.99    0.69   0.16  65.4       80.0        0.4      1446.3 -0.05
  65.0         -1.5       1444.5      -1481.0    5.62   30.52  -0.00  65.0       60.3        7.1      1444.7 -0.97
  70.0          0.8       1450.3      -1033.6   -1.22    1.88  -0.47  64.5      109.2        3.2      1450.3 -0.09
  72.0         -0.6       1449.0       -815.3   -1.11    1.00  -3.77  64.3      109.2        9.8      1449.1 -0.06
  73.0          6.5       1449.6       -706.1   -8.75    1.00   0.02  64.2      109.5        0.0      1449.7 -0.06
  74.0         12.5       1450.3       -597.0   -1.09    0.90   5.53  64.1      109.1       14.4      1450.3 -0.06
  76.0          4.4       1452.7       -405.4    7.01  -12.52  -0.21  63.6       76.3       14.0      1452.7  0.32
  78.0         -0.8       1384.0       -286.4    1.26  -32.00  -0.21  62.8      122.8      116.5      1384.0  0.98
  79.0         -1.6       1216.1       -256.1   -0.25  -46.25   0.00  62.4      210.1       54.9      1216.1  9.00
  80.0         -2.4        985.8       -232.8   -0.86  -56.20   1.76  61.6      258.9       70.3       985.8  9.00
  82.0        -14.5        498.1       -164.0  -19.98  -65.30  -6.24  58.5      170.9       64.9       498.1  9.00
  84.0        -13.4        167.2       -117.6   -2.32  -43.76   0.00  55.0      154.0       31.6       167.2  9.00
  86.0         -9.5          9.1       -102.7   -8.08   -9.21   0.34  51.5        5.1       18.4         9.1  0.33
  88.0         -5.0          9.1        -93.4  -20.66  -10.27  -1.70  48.7        8.8        4.9         9.1  0.40
  90.0          3.2          9.4        -75.0   -4.86   -6.00   0.48  48.0       10.3        0.4         9.4  0.23
  92.0          5.8          9.2        -55.0    1.50   -4.67   1.63  48.0       10.0        1.5         9.2  0.18
  94.0          3.8          9.0        -35.0    5.65   -1.85   0.00  48.0       10.1        0.0         9.0  0.07
  96.0          1.3          8.8        -15.0    0.04   22.89  -0.32  50.4       10.0        0.5         8.8 -0.90
  98.0          0.0         40.9         -0.9   -0.14   54.76  -0.32  55.0       65.8       96.9        40.9  9.00
 100.0         -0.0        444.4          0.0    0.00   64.78   0.00  59.5      356.4      149.4       444.4  9.00
 102.0         -0.0       1368.0          0.0    0.00   63.45   0.00  61.7      519.0       14.7      1368.0  9.00
 104.0          0.0       2412.6         -0.0   -0.00   59.33   0.00  61.7      522.6        0.0      2412.6  9.00
 106.0          0.0       3457.8          0.0    0.00   44.91   0.00  61.5      522.4        1.8      3457.8  9.00
 108.0          0.0       4461.2         -0.0   -0.00   27.90   0.00  61.3      451.6       86.4      4461.2 -0.98
 110.0          0.0       5134.9         -0.0    0.00   14.48   0.00  61.1      206.8      129.8      5134.9 -0.51
 112.0         -0.0       5345.2         -0.0    0.00    4.55   0.00  60.8       38.3       30.8      5345.2 -0.21
 114.0         -0.0       5399.5         -0.0    0.00    2.10   0.00  60.6       25.0        0.0      5399.5 -0.14
 116.0          0.0       5449.5         -1.5   -0.00    1.66  -0.00  60.4       26.2       26.2      5449.5 -0.12
 119.0          0.9       5648.2       -630.8   -0.08   -0.40  -0.11  59.9      641.7      450.1      5648.3 -0.06
 122.0         57.2       7304.6      -5126.5   -0.61   -9.93  -0.84  57.9     2866.5     1151.7      7306.8  0.23
 125.0        480.5      15333.9     -19656.5   -1.34  -20.65  -1.83  54.7     9491.6     3735.3     15366.0  0.58
 128.0       2426.6      45191.6     -64233.3   -2.08  -26.84  -2.83  51.6    30207.2    11782.6     45533.3  0.77
 131.0      10272.9     150141.5    -200990.7   -2.81  -30.37  -3.83  48.4    97872.3    38477.4    153433.5  0.79
 134.0      39985.5     519918.2    -620355.1   -3.55  -33.89  -4.83  45.3   316536.3   119374.5    549486.4  0.68
 137.0     136959.5    1536761.1   -1648943.3   -4.59  -36.99  -5.73  42.1   557432.6    67589.4   1716251.7  0.48
 140.0     288650.5    2249335.9   -2313206.9   -6.99  -38.25  -6.19  40.2    95537.1    97855.7   2572385.2  0.41
 144.0     466255.3    2355355.8   -2382500.0  -11.10  -38.70  -6.50  40.0    51677.4        0.0   2700900.5  0.41

EVENTS
descent: cloud top 4900 at 34.41 s, cloud base 3800 at 36.33 s, corridor 3600 at 36.87 s, 3200 at 38.83 s
balcony: closest to the right wall at 47.00 s, camera (41.0, 1685.0, -2748.0)
market: y <= 15 from 85.51 s (z -105.1) to 97.35 s (z -3.5), lowest y 8.82 at 96.25 s
ascent: y 1450 at 102.16 s, 3200 at 105.51 s, 3800 at 106.66 s, 4900 at 109.12 s; y 5399.5 at 114 s
lane: z -2460.0 at 53 s to z -405.4 at 76 s; carrier centred overhead near z -1481.0 at 65 s
packet ship: under the drives at 2.81 s, past the prow at 10.85 s, envelope out of frame at 10.44 s
packet ship, camera in hull units (aft, dorsal, starboard), gap to the envelope, share of the planet:
     0 s  frame   0  ( 325.0, -100.0,   52.0)  gap 125.7 =  18.0 km  planet 33%
     2 s  frame  48  ( 244.4,  -95.5,   42.2)  gap  55.2 =   7.9 km  planet 28%
     4 s  frame  96  ( 139.2,  -91.1,   33.1)  gap  37.1 =   5.3 km  planet 22%
     6 s  frame 144  (   9.6,  -86.9,   34.1)  gap  32.9 =   4.7 km  planet 22%
     8 s  frame 192  (-120.7,  -85.0,   39.5)  gap  31.0 =   4.4 km  planet 23%
     9 s  frame 216  (-185.8,  -86.0,   42.2)  gap  32.0 =   4.6 km  planet 26%
    10 s  frame 240  (-247.7,  -85.7,   52.2)  gap  31.7 =   4.5 km  planet 32%
    11 s  frame 264  (-291.4,  -53.6,  121.8)  gap  58.0 =   8.3 km  planet 37%
    12 s  frame 288  (-313.6,   18.8,  240.0)  gap 178.1 =  25.5 km  planet 40%
    14 s  frame 336  (-244.8,  147.6,  452.2)  gap 397.5 =  56.8 km  planet 45%
    16 s  frame 384  ( -41.6,  197.8,  585.5)  gap 538.9 =  77.1 km  planet 52%
carrier: bow overhead at 61.63 s, lowest headroom at 67.39 s, stern clears at 68.16 s

PEAKS by cue (speed m/s, accel m/s^2, turn deg/s)
orbit 0-18      speed    145879.7 @  18.0   accel   128955.4 @  18.0   turn   5.2 @  18.0
descent 18-40   speed    365172.6 @  20.2   accel   146105.3 @  18.5   turn  15.5 @  35.5
city 40-53      speed       288.7 @  42.1   accel      123.5 @  44.5   turn  17.2 @  48.5
lanes 53-79     speed       209.9 @  79.0   accel      116.6 @  78.0   turn  17.6 @  56.4
market 79-98    speed       280.8 @  80.5   accel      117.4 @  85.0   turn  19.6 @  88.2
ascent 98-119   speed       639.8 @ 119.0   accel      449.3 @ 119.0   turn  12.1 @  98.0
recede 119-144  speed    572084.0 @ 136.6   accel   200531.9 @ 138.5   turn   3.7 @ 122.3

CHECKS
PASS  continuity: largest step per frame 0.074 of clearance, 0.81 deg
PASS  continuity: jerk bounded, 1.440 /s^3 per metre of altitude at 240 Hz, 1.440 at 960 Hz (ratio 1.00)
PASS  continuity: angular jerk bounded, 416.5 deg/s^3 at 240 Hz, 425.1 at 960 Hz (ratio 1.02)
PASS  continuity: time is clamped to 0..144
PASS  corridor: |x| <= 41.00 m below 3600 m (limit 43), worst at 47.00 s
PASS  corridor: lowest y 8.82 m at 96.25 s (floor 4)
PASS  corridor: never below the planet surface, lowest altitude 8.82 m
PASS  skylanes: at least 12.7 m from every bridge for 44..90 s, at 78.11 s (limit 10)
PASS  packet ship: the camera's copy of its orbit matches src/orbit_track.h within 0.37 m
PASS  packet ship: at least 25.9 hull units (3.70 km) from its envelope for 0..45 s, at 10.46 s (limit 20)
PASS  packet ship: in frame without a break from the first frame to 10.44 s, not again before 45 s
PASS  packet ship: its envelope moves at most 155 px a frame at 1080p, at 10.44 s (limit 160)
PASS  framing: planet covers 33% of the first frame, never under 21%, 40% at 12 s
PASS  framing: both moon centres in frame for 0..12 s, at most 0.86 from centre
PASS  hold: the large moon is whole until the top edge cuts it for frames 333..406, 74 frames (limit 80)
PASS  hold: the planet never stops, at least 0.76 px a frame at 1080p for frames 264..396, at 341 (limit 0.5)
PASS  skylanes: 3.64 m under the lowest point of the carrier at 67.39 s (limit 3)
PASS  earlier path: poses at 16.5, 18, 24, 33, 40, 44, 45, 78, 79, 90, 92, 95, 98 and 105 s unchanged, within 0.00005
PASS  lane: 2055 m of travel along +Z in the lane
PASS  market: 11.8 s with y in 6..15 m
PASS  ascent: within 0.0000 m of the axis x=0, z=0 for 100..115 s
PASS  acceleration: peak is 71% of the budget 220 m/s^2 + 0.45/s^2 x altitude (at 23.02 s)
PASS  speed: at most 0.664 of the altitude per second above 3600 m (limit 0.70, at 128.29 s)
PASS  turn rate: peak 19.59 deg/s at 88.24 s (limit 22)
PASS  turn acceleration: peak 40.57 deg/s^2 at 87.69 s (limit 45)
PASS  near passes: peak turn 17.62 deg/s at 56.37 s (limit 22), 47.7 deg/s^2 at 73.80 s (limit 60)
PASS  lens: vfov changes at most 3.67 deg/s (limit 6)
PASS  gimbal: |pitch| <= 76.6 deg
PASS  framing: limb in frame for 0..15 s, height -0.41..0.08 of the half frame
PASS  framing: canyon entry (0,0,-2875) in frame for 20..33 s, at most 0.70 from centre
PASS  framing: cloud base at 36.33 s, then horizon at 0.48..0.63 of the half height for 37.5..39.5 s at y 3088..3431, sinking at most 224 m/s
PASS  framing: balcony beat unchanged, camera (41.0, 1685.0, -2748.0) at 47 s, closest at 47.00 s
PASS  gallery: the passenger's eyes move at most 13.5 px a frame at 1080p for frames 1121..1137 (limit 16), 6.7 px for 1124..1132 (limit 8)
      they stay within 145 px of the centre, at most 11.6 m away, seen 0.33 m over the rail
PASS  gallery: they leave the frame at 1153, each step at most 1.16 times the one before (limit 1.25)
PASS  underworld: 5.4 m inside the shaft frame at 84.74 s (limit 4.5), in it for 82.93..84.74 s
      12.5 m from the freight lift at 82.68 s (limit 8), 2.64 m from the patrol deck and its rail at 86.13 s (limit 2.5)
PASS  lift: whole in frame and over 100 px wide at 1080p for 15 frames, 1963..1977 (limit 14), up to 469 px
PASS  patrol: both officers whole in frame for frames 2055..2100, over 123 px tall at 1080p, over 185 px from 2072, peak 358 px
PASS  patrol: their faces move at most 13.6 px a frame for 2062..2086 (limit 16), 5.4 px for 2062..2080 (limit 8), each step at most 7.4 px over the last (limit 12)
      nearest 6.2 m at frame 2100 (limit 5), widest point at 0.82 of the half frame
PASS  framing: the point we fly towards stays in frame for 53..76 s, at most 0.91 from centre at 67.45 s
PASS  framing: whole crown in frame for 110..119.5 s: tip at 0.41..0.79, lowest ring point -0.81, worst 0.81
PASS  framing: at 114 s camera y 5400, tip at 0.78, near ring edge at -0.72, cloud horizon at -0.06 of the half height
      a sun at direction (-0.12, 0.03, 1) sits at (-0.12, -0.01) in the frame at 114 s
PASS  framing: crown centre (0,5550,1900) in frame for 110..144 s, at most 0.27 from centre
PASS  framing: limb in frame for 134..144 s, height 0.41..0.68; final altitude 2701 km
PASS  closing drift: frames 3360..3455 orbit the crown axis at 0.97..1.00 deg/s; at 1080p a star above the limb moves 1.00..1.03 px/frame, the limb at most 0.037, the crown at most 0.109

ALL CHECKS PASS
```
