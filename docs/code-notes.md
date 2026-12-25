# Code notes

Constraints and reasons that the code cannot show by itself. The code carries no comments, so look here before you change
one of these areas. Keep only what a reader would otherwise get wrong, and delete a line when its subject is gone. Prefer an
assert or a check over a new line here. Camera conventions are in [camera/notes.md](../camera/notes.md), the music in
[score/README.md](../score/README.md).

## Film time and story time

- `shot::moment(frame)` counts whole frames before it divides, and `shot::story(seconds)` does not. Subtracting 24 from a
  film time in seconds moves 384 of the approved frames by one floating point step. Take both ends of a shutter
  from `shot::moment`, so that a frame never has one on each side of the clock switch.
- The noise of a frame and its film grain are seeded with `shot::storyFrame`. Approved frames after the underworld therefore
  render to the same pixels as in the 144-second film. Between 110 and 126 s the seeds repeat those of 86 to 102 s.
- Story time keeps running in the underworld: 95 to 110 s, then 86 to 102 s. Code that tests `P.time` still acts there,
  above all the shutter ramps in `shutter.h`, the sample counts in `light.cu` and the sun. Use `P.film` to leave the
  underworld out of a rule or to give it its own.
- Story time jumps back 24 s at frame 2640. Nothing of the upper world may be visible around that frame.

## Motion and scale

- OptiX interpolates vertices linearly between the two shutter keys. Every moving mesh must therefore have the same topology
  and vertex order at both keys, navigation lights and fittings included. Choose the level of detail once for a whole track.
- In the middle of an exposure the columns of an interpolated pose are slightly non-orthogonal, most of all in a bank.
- Only ground traffic wraps, at the far end of a lane. `renderer.h` matches that wrap in `world.h`. In orbit a ship
  really does travel more than a kilometre in one exposure, so it must not be treated as a wrap.
- At z = 2.7 km a float resolves a quarter of a millimetre. Build faces, fingers and their normals in local coordinates and
  transform them last.
- Give a joint an explicit axis. Choosing the most perpendicular world axis makes a limb flip as it swings through.
- The crowd starts stance at cycle 0.5. The patrol in `patrol.h` starts with a heel strike at cycle zero and rolls over
  the toe before lifting off at 0.6. The mesh and the sound export share each gait's contact calculation.
- The traffic identities that `main.cpp` exports for sound were chosen by a clearance sweep from the camera. Choose them
  again when the camera or the lanes change.
- In `satellite.h` the near side points towards the camera, so the geological basis is left handed.
- The shutter in `shutter.h` narrows during fast passes but keeps its centre, so the picture stays in step with the sound.
  Neighbouring windows must join. If the shutter opens fully between two fast passes, each pixel catches a thin lamp in only
  one or two samples, and the lamp turns into a flat grainy card.
- Moving meshes have keys only at 0 and 1/48 s, so the shutter never opens wider than that. OptiX would hold the vehicles
  still outside the keys while the camera went on. `check-film` tests the limit, the centre and how fast the width changes.
- Between frames 950 and 1100 the shutter is up to 1.7 times longer than the passes around it ask for. Rows of tower windows
  8 to 14 pixels apart move 20 to 40 pixels a frame there, and with a short shutter they seem to jump or stand still.

## Geometry and shading

- Mesh normals are stored only where they are interpolated. Their indices start at one, and zero means a flat face. They
  refer to the current OptiX instance. This keeps a city face at 20 bytes.
- The skin and hair on a gallery passenger use the head at both shutter keys as their local coordinate system. For these
  two materials the face seed is the portrait index. A hit packs the OptiX instance into the low bit, so a stationary
  passenger behind the glass and a moving passenger outside can both have portrait zero. The scale is body height in metres.
- A quarter of a millimetre is also the size of the smallest triangles of a gallery passenger. `creased` in `tailoring.h`
  opens the ones that collapse and turns corner normals that disagree back toward the face, so use it for new cloth.
- A coat is a hull around both legs in `Drape::at`. Its ellipse follows the tilt of each leg, and the tilt is limited so that
  a seated person does not stretch the hem.
- The shops behind the gallery glass (`Shop` in `station.h`) are lit by one lamp inside each room, in `light.cu`. The camera
  mostly sees the wall on the +z side of a room, so put what should be read there.
- `crowd.h` bakes fixed steps for the whole encounter, so a render can start at any frame. A heel contact belongs to the
  interval (a, b], so a contact on a tick is never emitted twice.
- A market actor keeps one mesh resolution for the whole take. Use the largest projected height along the route in
  1080p pixels to cast the part. This keeps seams, features and portrait identities stable across shutters and renders.
  A seller and the nearest shopper share an exchange time and aim at each other's eyes. The counter, cloth, cups and
  crates share a surface height. Customers stand on the street and sellers on the raised deck behind the counter.
- A person of the market is an outline, headwear and a load from `townsfolk.h`, played by a `Performer` from `gestures.h`.
  `crowd.h` dresses the walkers of the simulation, `market_people.h` casts the counters and `street_life.h` fills the paving
  that stays free. Clothes never move a walker: the simulation, the stature and the heel contacts feed the sound.
  `check-crowd` draws every footfall in the shot and finds the boot over the sounded heel.
- `Framing` measures people through `filmView` over the frames in `screening`, because the last frames of the street belong
  to the underworld camera. A pixel height of the older flight gives the wrong level of detail there.
- Outlines are dealt from a `Deck`, evenly along the street. Wide loads go first, to walkers whose measured `Room` fits
  them. A new load needs its own clearance in `burdens` of `scripts/people-check.h`. Walkers who turn on the spot get no wide
  load and no child, because either would sweep metres in one exposure.
- An elbow lies on the side its pole points to. A pole that comes close to the line from shoulder to wrist throws the elbow
  across the body between the two shutter keys, so choose it square to that line over the whole gesture. `motion` in
  `scripts/people-check.h` limits how far any vertex may move in one exposure. `restOnCounter` slides limbs diagonally out of
  the counter for the same reason: a straight lift has to jump where the arm passes the edge.
- A TWILL or KNIT face with a seed of one or more carries its colour and weave, packed by `dye.h`. A smaller seed picks a wool
  from the older table in `textiles.cuh`, which the passengers of the gallery use. The PAPER weave shines, as in a lit umbrella.
- Customers and stock in `trading.h` draw from separate random streams from the street, and the existing tower stream must
  keep its order. Inserting one draw reshuffles everything after it.
- The avenue towers and the four civic blocks take storeys and window bays from the grid in `avenue_layout.h`. Storeys sit
  at multiples of the storey height from y = 0, and bays are measured along the wall from the centre of the lot. The mesh
  places slabs and fins on that grid, and `avenue.cuh` draws the rooms on it. Place new parts with `Mason::storeys`,
  `fins` and `marks`, or the windows cut through them. The face seed of these materials packs the building type, tone and
  key, so set it with `Mason::coat`.
- An avenue tower stops at the height it is given, mast included, because the opening skyline depends on its silhouette.
- The skyline towers in `skytower.h` find their type by address. `address` inverts `hash32` on the dice a tower receives, so
  `districtLots` must draw exactly four numbers before it copies the dice. A tower without an address, as in `belt.h`, is
  built by the older code in `skyline.h` from the same random stream as before.
- `Town` plans the types so that no two neighbours match, starting from the lots named in `chosen`. A new entry there can
  change the towers around it. `check-skyline` fails when two towers of one family stand within 400 m of each other.
- Storeys of a skyline tower are 4.2 m from y = 0 and come in groups of six. The face seed packs the kind of wall, the
  palette and a key, so set it with `Mason::coat`. `skytower.cuh` averages every line over the pixel it covers.
- A sky bridge in `links` names two lots and a height. It runs from centre to centre, so both towers must reach that height.
- `market_layout.h` holds every room, pane, lamp and sign of the market walls and bridges once. The glass has no room behind
  it in the mesh: `market_walls.cuh` traces the ray through a box from `house` or `cabin`, so a pane outside its box shows
  the wrong room. `check-market-walls` tests the panes, the lamps and that every part touches the building.
- `Facade` builds a bay of the market walls and `Promenade` the walkway, railing and street stair in front of it. They draw
  from separate dice, so a change to one does not reshuffle the other. Each has its own triangle budget in
  `check-market-walls`. Leaves and flowers must start at their stem, or the check reports them as floating.
  `MARKETWALL_BOARD` darkens within half a metre of the street and the deck, so the planks of the deck are `CLADDING` and
  `WEATHERED`. Pale planks behind open rails are what makes the walkway readable at night.
- The lamps of the market walls light only the walls, the gallery and the street beside them, through `lampwork`. It picks one
  lamp and traces one shadow ray per sample. The lamps over the gallery are `arcadeLight`, which the sound uses too.
- `stall_layout.h` says what covers each market stall, in which colours, and where its cloth hangs. The mesh in
  `stall_roofs.h` and the shader in `stall_roofs.cuh` both read it. The tables hold one hex digit per stall, stall 0 last.
  Which stalls are rigid must not change, because their refrigeration units are heard and hold the ventilators.
- Cloth may sag only between two poles, where `slack` is above zero. At the poles it lies on the rafters.
- A STALL_IRON or STALL_GOODS face packs its kind in the whole part of the seed and a tone in the fraction.
- `trade_layout.h` says what each stall sells and where its signs and paper lanterns are. The mesh in `shop_signs.h`,
  `paper_lamps.h` and `shopfront.h` and the shader in `trade.cuh` both read it, so a sign is drawn where its board stands and
  the ribs follow a lantern as it sways. The seller in `market_people.h` must match the goods; `check-stalls` compares them.
- A TRADE_GLOW face packs its part and the id of its board or lantern in the whole part of the seed. A TRADE_WARE face packs
  its stuff there and a tone in the fraction.
- `typeface.h` holds the script of the market and the checkpoint: 24 letters and ten pictures of at most four arcs per piece,
  as signed distances. Fade a stroke with `inked`, which takes the size of a pixel in the units of the sign.
- `trade::spill` is the light a sign or lantern throws in the bounce. It is brighter than its face, so that the street stays
  as light as it was with the old white-hot lamps.
- `ONCE`, `SHARED`, `ROLLED` and `TABLE` in `compact.h` keep the shader small. `ONCE` is a real call and must never hold a
  function that traces rays. A table inside a function is written out as one store per number; `TABLE` puts it in constant
  memory.
- `market_paving.cuh` lays the street of the market only. The rest of the ROAD keeps the older paving in `material`.
- Puddles come from `puddle`, footsteps from `waterLevel`, and both from `waterDepth` in `paving.h`. Change the look in
  `puddle` or in the shader. A change to the other two changes which footsteps sound wet.
- A small helper called from many places costs more PTX as a call than inline: an OptiX call spells out every argument.
- Repeating detail narrower than a pixel must fade to its area average. Otherwise it flickers in motion and at UHD.
  Motion blur does not soften a line that runs along the direction of travel. `steadiness` in `light.cu` fades those. The
  share of a frame that the shutter is open comes from `shutterShare` in `exposure.cuh`; it is one call, because inline it cost
  many kilobytes of PTX.
- Fade every pattern by its own pitch, also when two share a face. One fade for the storeys and the narrower panes of the Crown
  left the panes beating against the pixels while the camera hardly moved. `ruled` and `averaged` in `crownrooms.cuh` do this.
- The letters on the canyon signs are filtered over the pixel and a part of the blur trail, `sweep` in `canyon.cuh`. Without the
  trail, 24 samples along a long blur leave grain that changes with every frame.
- Canyon walls and bridges write with the letters and trade pictures of the market (`shop_signs.h`), so the city has one alphabet.
  A sign is one plate whose seed is a `Sign` from `canyon_layout.h`: letter size, offsets, colour, look and word. The shader
  counts letters from those offsets on the side the viewer sees, so a plate must hold whole cells and be packed for that side.
  `scripts/lettering.h` tests every plate in check-canyon and check-crossings. The three tall blades keep the TRANSIT material
  and are drawn by `banner`.
- Lamp lines on the Crown narrower than 2.9 m go through `crown::lightline`, or `lamp` in `habitat.h`. Both draw 2.9 m, about 1.5
  pixels at 1080p, and store the real width in the whole part of the seed so that the light stays the same.
- The detailed region around the landing point (`survey.h`) averages to less light than the map of the planet. On the way
  home it fades into that map as a pixel grows from 620 to 1500 m, through `survey::homeward`. Without that fade it shows
  as a dimmer, bluer oval on the night side. The opening keeps the region, because there the map has less detail.
- Inside thick cloud the raygen program spreads the light behind it by up to `cloudBlur` radians, using the cloud that the
  earlier samples of the same pixel met. A preview that calls `sampleFilm` directly does not show this.
- `airlight.h` uses a continued fraction for the Gaussian tail. The small absolute error of a polynomial erfc is a large
  relative error in the light there. The scaled form also stays finite at the limb.
- The walls beside the skylanes (`canyon.h`) pack their floor height, bay width and offsets into the 24 bits of a face seed.
  `canyon_layout.h` is shared by the mesh and `canyon.cuh`, so painted rooms, lamps and stains line up with the real mullions
  and ledges. A seed for these materials must come from `pack()`. A random number is a valid code for the wrong building.
- `canyon_kit.h` measures the sharpest view of every part of the walls from the camera path and drops parts that would blur
  away. It also leaves out upright faces that never turn to the lens. Both follow `camera/path.h`, and `check-canyon` tests the
  second against the whole take. Surfaces that face back toward the camera (−z) are seen most squarely, so gables carry the
  best detail.
- A vent house (`vent_house.h`) must stay inside the gap that `taken` in `canyon_kit.h` keeps free of balconies and signs around each steam
  outlet. The kit leaves out faces that the camera never sees, so two parts can touch on paper only through a face that is
  gone. `check-crossings` follows contact back to the wall and then reports the outer part as loose.
- `loggia` in `canyon.h` hangs the ceiling of every covered garden and open hall 2 cm under the height it is given, because the block above has
  its underside there. When two faces share a plane, rounding decides for each ray which one it takes, so a ceiling shows one face, the other or a
  grain of both, and any change of the geometry can change which. `check-canyon` fails when a garden ceiling shares a plane with another face again.
  The floors are not separated from the roof below them, and some thin joints of the towers have the same flaw (frame 3040), so do not mix frames
  of two builds in one print.
- What stands on the bridges of the skylanes (y above 1300 m) is in `bridge_town.h`, made of the parts in `bridge_parts.h`. The
  camera passes them at 5 to 6 pixels per metre at best, so nothing under half a metre was built there. The Descent and Beyond
  bridges under them stay below 2.4 pixels per metre and keep their simple shapes. Everything on a deck stays within 14 m above
  it and within 19.5 m of its centre line, 15 m on the upper bridges: the box that `camera/validate.cpp` keeps clear.
- Every building on the skylanes has its own seed from its position. The old street stream still sets the towers above the
  ledge and the arcade below, and must keep its order.
- `power.h` supplies the same switch times to the visible districts, the sound export and the light they
  scatter into the air. Blend the output of nearby stations before sampling along the line of sight. Taking
  just the nearest one would print a sharp district boundary on the haze at the horizon.
- `outskirts::city` runs after the belt and builds only where `Taken` finds no older building, so the planned blocks join
  the belt parcels without overlap. Keep that order in `district`. Its districts are the cells of `survey::quarter`, and
  each cell leaves the boulevard along its border free.
- There are two regional belts. The day belt, `metropolis::blocks`, stands from film frame 396 to 2639, and the older parcels of
  `outerBelt` stand in every other frame, so the opening and the night side keep their geometry. `main.cpp` loads the other belt
  when a frame needs it. The change at 396 is hidden because `metropolis::modelled` is still 0 there: the ground is shaded as a
  flat painted map, read where the ray meets the ground (`groundBelow`) and not at the roof it hits, whatever the mesh.
  The change at 2640 happens in the underworld. Move either frame only with both facts.
- `metropolis.h` is the plan of the day city for the mesh and for the paint: provinces, wards, streets, trunk roads and
  canyons. `check-survey` fails when roofs land on painted streets. `metropolis::daylight` replaces the older ground colour by
  `arrival`, which is 0 before 10 s and after 46 s, and fades out towards the terminator.
- From orbit a block of the day city is smaller than a pixel, and paint that only averages it looks like dry land. `overview` in
  `metropolis.cuh` therefore draws the streets of a whole province: a grid of 42 by 29 km that halves up to five times. A level shows when its
  blocks are wider than about 3 pixels, so there are always blocks of 5 to 15 pixels. The lines of a level stay where they are when the next one
  appears between them, and that is why nothing swims on the way down. Move a line only for every level at once, through `uneven`.
- The province grid measures pixels as in a frame of 1080 rows, so that a UHD print shows the same city as the 1080p reviews. `fromOrbit` hands over
  to the wards and the mesh between 640 and 250 m a pixel and is 0 below 195 km, before film frame 560. `check-survey` tests both.
- The buildings of the home district take the paint of `overview` from orbit as well. Their own tones average to a flat brown disc in the
  middle of the picture. No trunk road runs there, and `trunk` must then answer with a large `across`, because 0 means the middle of a road.
- Canyons and trunk roads run almost straight between the centres of the provinces. With a sway of a few kilometres they read as dry rivers and dirt
  roads. They belong to the plan, so a change there moves buildings too.
- Blocks of the day belt leave out the walls that the camera never faces (`unseen`), which saves about a tenth of the scene. The rule
  assumes the approach from negative z. `check-survey` tests it against the camera path.
- `spur::clear` keeps the belt out of the ground around the great station hall. `outskirts::hallside` fills what the hall leaves
  of it, in the hall's own coordinates, so it must run after `survey::quarters`. `check-outskirts` measures the widest bare circle.
  The ground under the raised viaduct shows from the climb too. Its low houses stay more than 100 m below the cross beams.
- `spur_night.h` lights the great station for the climb: glass, platforms, tracks, walls and the streets that lead to it. The light
  comes on only when the sun is within four degrees of the horizon there, so the day shots of the station at 560–800 do not change.
  From the climb a pixel covers 50 to 270 m of the hall. Every pattern fades to its own average before it gets smaller than a pixel, and
  `check-survey` compares that average close by and from afar.
- Seen from the climb, a street is the bare ground between buildings. `streetGlow` in `night.cuh` finds its width and kerbs with
  four short rays instead of a drawn pattern, so the lights always follow the mesh. `facadeGlow` lights the feet of the
  buildings with the same colour. Both fade between 160 and 420 km, where the ground texture takes over.
  A lane narrower than about five pixels drops towards half its light. Fully lit, the small equal blocks beside the rail and
  freight lines print a bright mesh at the size of a pixel, and the avenues no longer stand out.
- `survey.h` computes the sagitta in rationalized form to avoid cancellation at the centre.
- On a squarer plan in `skyline.h`, a cosine close to zero must stay zero.
- The Crown is seen from 1.3 to 2 km, at about 0.6 px per metre in 1080p. Parts under 3 m disappear, so its detail stops there.
  `crownframe.h` says what each floor of a pier is used for. The mesh and the window shader both read it, so a lit floor
  always sits behind the right facade. `CROWN_PUBLIC` and `CROWN_GARDEN` faces carry the height of their floor in the seed,
  divided by 8192 m, so the galleries and planting behind the glass start at that floor.
- `paving.h` repeats CUDA's wrapped, half-texel-centred 8-bit noise lookup on the CPU, so that feet meet the rendered stone.
- `bodywork.h` builds the cars and four heavy vehicles (box van, coach, flatbed, tanker) of the skylanes, and `coachwork::haulage`
  picks one from the seed. The kind also reaches the shader as `VehiclePaint.type`, so a new kind needs its paint in the
  `haulier` part of `coachwork.cuh`. Every part stays inside 2.13 m to each side of a heavy vehicle, 2.34 m above it (2.79 m on
  a tanker) and 7.4 m fore and aft at scale 1, because the lanes were cleared for that box.
- The tug (`Tug` in `bodywork.h`) passes 1.2 m from the lens at frame 1747 and moves about 0.8 m during an exposure. Only its
  right side shows, so that side is built from bands along the hull and bays longer than a metre.
- The red courier (`Courier` in `courier.h`) is one smooth body with two engine booms. `courierDrift` in `world.h` flies it: it
  stays 5 to 10 m/s slower than the camera until 55.6 s and moves left with it, so that its side is whole and sharp for more than
  a second. Then it brakes, because the camera slows down after 57 s and it would catch up. Lines, windows and the number are
  painted in the `parcel` part of `coachwork.cuh` and not modelled. `parcelBoom` and `parcelAxle` in `shared.h` tell mesh and
  paint where the booms are. `P.courier` holds its pose at both ends of the shutter for the exhaust.
- The passenger liner at the Crown (`nightliner.h`, `nightliner.cuh`) is service 0 of `port.h`, 308 m long and modelled in metres.
  It has the free sky to the left of the Crown, about 390 m from the camera, and may not touch the arch in the picture. Decks,
  promenade and gilt line are painted along `sheer` and `belt` in `nightliner_lines.h`, and the mesh follows the same curves.
  `engine` in that file also places the glow and the sound. The ship is heard closest at 111.33 s, 324 m away, and `terminal` in
  `soundstage.py` sets its level at that distance. It speeds up from 112.2 s, because the camera backs away from 116 s and the
  ship would seem to turn round. Lamps flash for at least two frames.
  The tenders along the promenade hang where `boats`, `boatPitch` and `bore` in the same file put them. The trees and people
  behind the glass come from `garden` and are paint.
- `plume.cuh` draws the exhaust and the burning throat of both craft. The registry of the courier and the name of the liner are
  spelled with `typeface.h`, whose y runs up and x to the right as read from outside the hull.
- `loft.h` draws a smooth skin through a few ribs, with the shape of a superellipse. Both craft use it.
- `closeVehicle` in `world.h` gives the small parts to the vehicles that come within 66 m (heavy) or 40 m (cars) of the camera
  at any time in the take. It decides once for each vehicle, so nothing appears in shot. A longer distance costs moving faces.
- Paint on the skylane vehicles is filtered by `haulier::reach`: the pixel and a part of the blur trail, measured against the
  moving vehicle and not against the street. A van that keeps pace with the camera stays sharp while the street smears.
- The orbital station (`anchorage.h`) is modelled once in its own units with the mast along +Y. `stationFrame` in
  `orbit_track.h` tilts it onto the berth's path, and the mesh and `anchorage.cuh` both read it, because the shader draws the
  plating and the rows of rooms in the station's coordinates. `check-orbit` compares the two. Its width on the way home may
  not pass 72 px, so make it grander along the mast and not across the wheel.
- In space, daylight follows the shadow of the planet at the point itself (`anchorage::sunrise`). The sun at the landing
  point sets the light of the city only. It goes down some seconds before the station enters the shadow at about frame 3922.
- The ring gate (`Gate` in `lift.h`) is seen at 2 to 9 px per metre from above and 3 to 8 from below, so its parts start at
  0.3 m. Everything on it hangs from the two portals: `check-crossings` follows contact between triangles to the walls, and a
  part that only comes close counts as loose. The lamps and the walk share `lift_track.h` with the light and the sound.
- The freight carrier passes 11 m over the lens at 51 m/s. Its sharpest zone is 40 to 120 m ahead of the camera, where an
  exposure smears 0.1 to 0.4 m, so fine detail belongs on faces that point at the bow. Directly overhead only shapes longer
  than a metre along the hull survive. A thin line along the direction of travel stays sharp in that blur and looks like a
  scratch on the picture, in the mesh or in the shader. Break it up with joints.
- Any surface with a gloss above 0.2 traces one perfect mirror ray. On a flat, moving belly the reflected canyon stands
  still, so its lamps and rails print sharp streaks over the motion blur. The carrier's panels stay below that value.
- `carrier.h` draws the hull with its bow and bow lamps at every time and adds the fittings from frame 1210 to 1659. At
  1210 the ship is 2 km away, bow on and 45 pixels wide, so anything that shows from the front belongs to the hull. At
  1659 it is behind the camera.
- The lift rotors turn at the rates in the keel sound. Seven blades forward and nine aft advance about one blade a frame,
  which keeps them from seeming to stand still or run backwards.
- `powf` with a negative base gives NaN on the GPU, because the shader is built with fast maths. The CPU gives the right
  answer, so a preview does not show it. Multiply instead.

## Underworld

- `depths_layout.h` holds every lamp, cue time and shared position once. The mesh, the shader and `check-depths` read
  them there, and the sound should too.
- The underworld has its own light and air in `depths.cuh`, chosen by where a ray starts and what it hits. `sampleFilm`
  calls `openFilm`, `depths::shade` and `depths::air` once each. A second call inlines the whole renderer again: it doubled
  `light.ptx` to 15 MB and took the OptiX compile from minutes to half an hour. Look at the size after a change there; it is
  about 6 MB. Functions that trace rays must be inlined, all others in that file can be `__noinline__`.
- The cavern is a closed shell. Its ceiling hides the city above and the jump of story time at frame 2640, so it has no slits:
  `check-depths` drops rays on it over 1.85 km. `cavern.h` leaves the patch round the shaft open (`patchX`, `patchLow`,
  `patchHigh`), and slabs in `depths_shaft.h` close the joint. `skylight` samples 3 m below the lit disc.
- Roof plates must stay outside the opening. One once covered the far 4.3 m of it and looked like missing wall;
  `check-depths` now drops rays through the whole opening. The factor in `mouthGain` keeps the daylight as it was then.
- Light over a kilometre comes from three cheap terms: `aura` is the glow of the haze and has no shadows, `fill` lights surfaces, all of it
  cold, and `canyonGlow` is the light that stands in the air over the streets. The red comes from below: `lowGlow` is the haze over the wards of
  `ember`, `furnaceHaze` the air round the furnaces, and `underGlow` lights undersides. It ends about 160 m over the ground, or the dark above
  turns brown. Districts without power (`alive`) have no red haze. Only the shaft, the lamps and the daylight (`daylight`) cast rays. Towers stand apart because the air behind them is brighter, so do not lift their shadows with `fill`.
- `direct` traces one shadow ray to the strongest lamp and one to a lamp drawn from the rest in proportion to its light. The indirect and mirrored
  light draws one lamp only. `glimmer` skips most rays to lamps that hardly show. The average stays the same. A ray to every lamp took the
  street to 8 s a frame at 12 samples.
- The searchlight is two lamps in one place. `SEARCH` is the narrow beam and `FLOOD` the spill round it that lights the street and the houses while the beam is in the lens.
  It reaches past ninety degrees, so `glimmer` treats it as an open lamp: `within` only knows cones that are narrower than that.
  `FLOOD` has no lamp face, so it may stand after the sixteen that `DEEP_LAMP` can name. `glareLevel` is the glare in the lens. It falls off with the
  angle between the beam and the eye, over the same .17 as `beam_on_lens` in `depths_audio.py`, so picture and hum swell together. The glare has
  almost no green or blue, or its middle prints white.
- The search craft is `Hunter` in `depths_craft.h`. The camera sees it from below, with a blur along the hull, so the detail that counts runs lengthwise.
  Its plates use materials without a pattern in world space (`DEEP_ARMOUR`, `DEEP_SUIT`, `DEEP_CABLE`): plates and rust of the street would slide over a hull that
  moves. The street's iron, sheet and stone would also print too dark there, because `chilled` darkens them. The worn marks are canvas (`DEEP_RAG`).
  The service bay is lit by strips on top of its frames, out of sight from below. They carry the face of `BRAZIER`, and only the bounce ray sees them.
  Its lamp trails it by `lampTrails` and docks in the cradle. Before, lamp and cable stayed over the street and drew a pale streak across the hull.
- The lens of an officer's torch must stay in front of the fist. Inside the glove only the rim of the glass shows, as a thin ring round a black disc.
- `farDepth` is the haze of the cavern. It grows with the fourth power of the distance at first, so that the nearest 400 m stay clear, and
  in a straight line far off. The haze belongs to the camera and moves with it.
- `inky` takes the last grey out of the blacks, and only when the camera itself is in the cavern. It works on each sample, so the market
  above keeps its picture even where it looks down the opening.
- `chilled` turns all stone, brick and iron below y -44 dark, cold and wet. Cloth, skin, lamps and signs keep their colour. It starts at y -14,
  below everything that the market camera sees before 95 s.
- `gables()` gives relief to the end walls that the camera falls towards at 105.7 to 106 s. The blur there is upright, so only flues, pipes and the roof line read.
- `yards()` in `depths_street.h` has its own dice. The street in front of the camera was approved with its random sequence, so
  add things there or in another function with its own seed.
- The ground of the dead street is `depths_paving.h` (slabs, kerbs, setts, mud, drains), what lies and hangs in it is `depths_wrecks.h`, and both are built
  from the pieces in `depths_pieces.h`. Each has its own dice. The older sheets, wheel and bridge drew from the dice of the street, so `pavingDice`,
  `plazaDice`, `bridgeDice`, `wheelDice`, `ragDice`, `fireDice` and `canDice` step over exactly as many numbers. Change one of them and every house front moves.
- `bed` is the height of the paving, `road` of the setts and `silt` of the mud. All three go through `kept`, which holds the ground down along `treads`:
  the places where people stand and walk, and the path of the animal. After moving a person, add the new path to `treads`. `footing` in `check-depths`
  compares every sole with the ground and fails when somebody stands inside it.
- Mud is `DEEP_RUBBLE` with seed 0. Slabs and setts are kept down to `seenBelow` under the water, so that they show where the water is clear.
- `heap` is for rubble the camera passes, `distant` for the rest. `wreck` chooses by place. Long pieces of a heap ask `trodden` for room at both ends.
- The slabs of the dead street keep a dark tone (`grime`). A lighter one mirrors the daylight and reads as sheets of paper on the water.
  Flat cloth on the water does the same in every colour, so `afloat` and `scrap` have none.
- The two people on the far heap stand on stones laid by `foothold` at their height in `folk::posts`, so the heap may change under them.
- `grained` turns the grain of all timber of the street at the end of `Quarter::build`, from the longest edge of each face. A seed that is already above 1 stays.
- The houses of the dead street are `Mason` in `depths_fronts.h`, the sheds, stalls and corner pillars `Shed` in `depths_sheds.h`. Each house has
  its own seed, and `plans` and `detail` in `depths_street.h` choose its walls, its shops, its extras and its level of detail (`care`).
- Those builders replaced older ones that drew from the dice of the street. `passed` lists where the older ones left the dice, and `resume` puts them
  there, so everything built after a house stays where it was. A new item in a house is safe. A new draw in `Quarter` itself is not.
- `Mason` hides `block`, `bar`, `pipe`, `wire` and `sheet` of `Kit` with versions that leave out the faces towards the wall and the ends. That is
  half of the triangles of a front. Use `whole` for a part that is seen from behind, such as an open door.
- A face that looks down gets about nine times the red light of a wall, so each ledge, block joint and sill close to the camera draws a red line.
  Houses with `CALM` in their `Plan` leave out the block work, cages and mouldings and show a few large parts that differ in tone. Use it where
  the camera passes a front at arm's length.
- `Mason::fibre` turns the grain of wood along each board after its faces are made. It repeats the test for flat faces of `laid` in the shader.
- The camera looks into a room at an angle through a thick wall, so somebody who stands in the middle of the room is hidden by the frame. `seenAhead`
  moves a standing guest along the street into view. Nothing that hangs, like a coat, belongs in a lit room: it reads as a body.
- A lit window has a real room behind it, `Room` in `depths_rooms.h`. `CAVERN_LIFE` faces shine but light nothing, so the room works out the light
  of its lamp, with the shadows of people and furniture, when it is built, and stores it in the key of many small faces (`glowSeed`). `lodgers` in
  `depths_street.h` is the list of all lit windows. Every other window stays dead.
- Above the street, the air of the city ends at the paving and `depths::air` takes over below it (`t-=fall` in `sampleFilm`).
  Counting the city's air down to the bottom as well fills the opening with blue haze that vanishes as the camera falls in.
- `depths_ruin.h` adds the galleries, cut rooms and wrecks to the shaft and has its own dice, so work there leaves `Well` as it is. The camera
  falls 0.4 m in an exposure and climbs 6 m, so only storeys, ribs and lit rooms read. The wall at +z fills the picture on the way down.
- `depths_embers.h` lists the small lamps of the shaft that are not in `lantern`, because the sixteen there are all taken. Each shines through
  the one opening named beside it and casts no other shadow. `check-shaft` wants a lamp at its place, a free way to its opening and a colour
  between ember and red. It also looks for holes in the walls: a hole shows the lit cavern beside the shaft as a pale spot.
- `TORNROOM` hangs under the torn floor, not over it: the tiles stay cold and only the broken edges, which face the lamp, turn red. `WATCHER`
  stands behind the one figure of the shaft. Seen from above at this speed the body smears by a third of its length but not across, so the
  figure needs gaps beside the arms and legs, lit floor on both sides and a black material. A closed coat reads as a blob.
- `depths_hanging.h` gives the drop its depth: straight lines that hang from the ring all run to one point far below, and things on them get
  smaller. They are only there while the shaft needs them. Every frame of the underworld must have the same moving faces, so afterwards they all
  shrink to one point behind the wall. `hangingGoes` lies between two exposures, after frame 2448, the only one
  in which the floor of the siding hides them. Later they would stand in the great view, and in the way of the climb.
- The hood over the green lamp of the siding hides its face from above. The face is bright enough to print white; the lit floor is green.
- The market camera looks into the opening at frame 2270, over the near rail down to y -7.7 on the wall at z 11. That view was approved, so
  this part of the wall stays brick, `rim` hides its pipes under the line of sight, and `lip` starts its dice at the number it had then.
- `emberLight` and `tubeLight` are `SHARED` and `gateLight` is `ONCE`. As `FN` functions they made `light.ptx` 20 KB larger instead of 6.
- `pierce` cuts the opening out of the finished street and only touches road and city faces. It has to run after everything
  else that lays paving.
- `depths::exposureClock` holds one story time for 97.2 to 121.2 s of film. The shutter ramps of the upper city would
  otherwise act there, because the same story times are the dive and the climb.
- The seed of a `DEEP_LAMP` face is the index of its lamp, `(index + .5) / 16`, so a lamp and its glowing part dim together.
- A particle or a drop counts its cycles from the start of the frame (`Life::cycle`). Counting from the exposure instead
  lets it wrap between the two shutter ends and draws a streak across the picture.
- `soft` rounds the interpolation of the shared noise. The plain lookup has flat slopes between samples, and a broad bump made from
  it shows square facets. The plain lookup is fine for grain of a few centimetres and for broken stone.
- The materials of the street are measured in metres in the plane of each face (`laid`): a brick is 236 x 81 mm, a tile 152 mm, a
  formwork panel 1.22 x 0.61 m with boards of 135 mm, an iron plate 1.41 x 1.06 m. `carve` gives the height in metres and the masks for
  joints, holes and broken spots, and the colour uses the same masks. The normal comes from three calls of `carve`, so whatever has a depth belongs there.
- Pattern in `carve` and `surfaceAt` fades to its average with `kept(size,px)` before it is smaller than a pixel. The slope of the bumps is capped
  and gets weaker where the surface is wet. A steep bump under a gloss is what looked like wet foil and sparkled when the camera moved.
- Wetness goes by the height over `waterline`, 7 cm over `ground`: damp to 1.5 m, slime to 0.5 m and a wet lip at the water. Cloth, skin and armour
  take no part in it.
- The dirt and the rings on the water fade with the footprint along the view, `px` divided by the slant. With `px` alone the specks in the light of a
  hand lamp were two pixels wide at the far edge and glittered from frame to frame. The dirt dims the mirror through `wet` and never through `gloss`:
  below a gloss of 0.95 the mirror ray is scattered, and then the reflection of a lamp breaks into dots that change with every frame.
- `dulled` presses the light of the two hand torches together before it is added. Their glint on calm water was bright enough to clip to white, and the
  only white light down here is the ray. A plain ceiling made a flat disc of it, so the curve keeps rising slowly and the weak pool stays as it was.
- Soot hangs from the storey lines: `sooted` knows the height of the storeys and sills of `house`, `crown` and `pillar`, and which houses of the
  street have six storeys instead of five. Change it together with the table in `depths_street.h`, or the soot starts in the middle of a wall. A ray
  straight up found the ledges by itself but made the frames 7 to 9 % slower. Only the first hit of a camera ray has soot, not reflections.
- The damp runs on the high walls start 4 m over the ground, so the walls beside the camera keep their brightness.
- The bounce ray of the black water goes down through the surface (`sunk`), so slabs and rubble just under it show and the edge of the water has a
  depth. `deepest` ends it after 22 cm. It replaces the bounce ray, because a further ray with its own shading would copy the renderer again.
- The seed of `DEEP_TIMBER` from 1 up has upright grain, below 1 it runs along the horizontal.
- The fire is a volume in `burn` and has no mesh. Its light comes from the `FIRE` lamp and reflections add the volume again.
- The haze from the shaft thins when the camera stands in it or looks down. Without that it covers the pit from above and
  the square at 116 to 118 s.
- `air` splits a ray that goes down from inside the shaft at the brim (y -104): haze of the shaft above it, haze of the cavern below. With one haze for
  the whole ray, chosen by the height of the camera, the end of the shaft was an even grey-green lid. Between y -54 and -68 the camera gets the one haze
  back, so the great view keeps its picture. `drifts` draws two torn sheets of haze far below, red from the streets under them. They part between y -30
  and -58. A finer or fuller tear covers the streets, and mixed with the haze of the shaft it turns brown.
- `ferry` in `cavern_life.h` flies one barge across the view under the shaft, because no lane passes there. It leaves at 102.03 s, like the hanging things,
  and `check-cavern` asserts that the edge of the shaft covers it then.
- The crowd of the market walks round the rail (`aroundOpening` in `crowd.h`). Its bounds are `railX` and `railZ`.
- `spillLevel` lights only the fall after the last lamp dies, from 101.9 to 104.4 s and only above the ceiling. Its wet gleam is raised by `wetGleam`, because
  a point source is much smaller than the lit shaft it stands for. Left on, it would flatten the street scenes.
- The colour bands of the oil film must stay wide and fade with the footprint along the view, `px` divided by the slant. Narrow
  bands crawl like compression noise and turn small lamps green.
- People there wear cloth from `depths_drape.h`. `settle` hangs each garment once on a still body, over the garment under it, and `Garment` then
  carries it along with the bones. So a pose far from `bindPose` stretches the cloth, and `check-people` fails when an edge gets longer than 30 cm.
  `depths_tailor.h` holds the cuts, and `outfitted` in `depths_people.h` says who wears what. The garments are made on first use, in parallel.
  `drape::outside` keeps cloth out of the body. On cloth that moves it needs `yielding`: a full push flips a point to the other side of a leg.
- The sound fixes the line of the child in red, from (2.5, -18.3) to (-5.9, -15.8). Nobody may sit within a metre of it.
- A figure at the end of the street stands dark against the red glow only above the far parapet: at z 27 its feet must be 3 m up (`folk::perch`).
  Lower down it is grey on grey. `lookout` builds the cable reels and the gangway it stands on.
- One garment has one dye. Patches in other dyes, with the soot of the cloth shader on them, looked like spots of light on the man at the fire.
- `Soul::build` picks the person by id. The man at the fire aims at `depths::camera` from `figureTurns` on. The lens stands to his
  right, and a turn to the left shows only his hood. `check-people` wants his face on the lens, in the picture, for 20 frames.
- The seed of `DEEP_RAG` from 1 up is hair, linen or leather, and the seed of `DEEP_FLESH` above .92 is a part of the eye or a nail
  (`depths_cloth.h`). `fireShade` darkens cloth and skin beside the barrel. The fire is a point light there and would burn them white.

### Cavern

- `canyonGlow` takes six samples in the lowest 80 m and asks `streetAt` for the nearest street, so the glow follows every change of the street plan.
  It weakens and turns red as the camera comes down. From low down the view passes through hundreds of metres of it, and dim amber reads as brown.
  `billow` is the smoke in it. It covers the houses only when the camera is high (`choke`), so the street scenes stay clear.
- The far air has shape instead of more haze. `districts` walks eight steps along the ray, spaced in metres. `bank` makes the haze lie in flat sheets, and
  `fromShaft` makes it brighter near the opening, so towers step back in tone. The total stays close to `farDepth`, or the blacks turn grey.
- `streamer` in `cavern_air.h` lists the falls of water and the columns of smoke and steam. `vapour` draws all of them with one loop: a ray meets each where
  it passes the axis, so one that is looked at from straight below disappears. They fade out within 170 m of the camera, because soft smoke in front of a sharp
  tower looks out of focus. The falls come over the rim, and `check-cavern` keeps all of them clear of the towers. The light leans by `sunLean` and water
  does not, so a fall on the wrong side of the rim leaves the light on its way down and stands before it as a dark pole. The check refuses such a fall.
- Smoke needs a visible foot. Two columns rise from the banded and the wide stack of the factory (`fuming`). `cavern_layout.h` holds the place of the factory
  and its four stacks, and both the mesh and the smoke read them there. A column behind the viaducts is cut by their decks and seems to begin in the air.
  Its red ends 15 m above the rim: a longer one reads as a solid ribbon. The edges thin out because `core` falls with the square of the distance to the axis.
- The falls are narrow, broken into strands by `dropped`, gone before they reach the ground and no brighter than the lit air around them (`pale`). A whole fall as
  bright as its light reads as a light tube, and the daylight is the only white light.
- There is no ash in the air. A flake is a hard triangle, and against the lit shaft it looks like a dead pixel.
- The great pillar gets its cold edge from the opening alone. The way to the opening is behind the pillar as the camera sees it, so the edge is thin.
- The roofs and walls of the dead street take their wet edge from `cavern::sheen`, along the wall and not along its bumps, or corrugated iron
  shows as scratches.
- The red on the far pillar is `goldWash` and its halo in `aura`. It is no lamp: one strong enough for 1300 m of haze would fill the whole cavern.
- All white light comes from one source, the sky at the top of the well (`wellDeep`, 330 m above the opening). `direct` uses it for surfaces and
  `daylight` for the air, both with shadow rays against the scene. It has a strong part that leans by `sunLean` within `sunSpread`, and a soft part from
  the whole opening (`skyPower`, `wellShine`). `throughWell` follows a direction up the well and tells whether it reaches the sky or ends on the wall, so
  the light is as wide as the opening. Everything dark in it is the shadow of the hub, the girders, the crane or a craft.
- `dust` is how fast that light dies on its way, and `soot` the part of the loss that is scattered to the eye. To make the light in the air thinner,
  lower `soot`. A lower `sunPower` takes the pool on the floor away as well. `smoke` is the only thing that varies the density.
- `even` spreads the samples of one pixel evenly along the ray and over the opening. Independent random samples left twice the grain in the light.
- `litAir` is the light that the bright air gives back to the walls around it, without shadows.
- `Well::gate` hangs round the shaft, and `gateLight` is the light of its tubes, without shadows. `wellGlow` has to stay weak: a
  stronger glow fills the shaft and turns the way out into a lamp.
- `cavern_layout.h` holds the positions of pillars, opening, machine, river, low glows and patrols. `depths_layout.h` takes the
  floor of the sky (`lid`) and the great pillar from it.
- Two foundation blocks of the city above reach y -90 inside the western half of the round opening, so the lit disc of the sky
  hangs at y -93. A taller opening needs those blocks cut first.
- The ceiling plates have gaps. Two linings close them: y -80.6 near the shaft, y -91.5 farther out, below every foundation.
- The scene has no instancing, so everything is copied into the static mesh. `care` is the level of detail: 1 beside the glide and in
  the pool of daylight, .4 up to 760 m, 0 for plain bodies. Drawing the whole city at `care` 1 would cost several million triangles.
- The houses of the floor are built block by block in the world (`Ward` in `cavern_ward.h`), and not from prototypes. `place` turns the tone of a
  prototype at random, and in the daylight every tone that turned to white was a crumb on black.
- `wet` runs last over the floor and darkens everything that stands in the pool of daylight (`sunlit`): tones stay low and soot turns into
  `HOLLOW`. Wet stone and slate must be grey there. `check-cavern` fails when more than 0.5% of the ground and roofs in the light is pale. Roofs have a dark side
  (`windward`), or they do not read as roofs through 1 km of haze and the blur of the dive. A part under 2 m is lost.
- In the light the ground, the lanes and the quay road are one dark `HOLLOW`, and a terrace has one eave, one slope and one slate (`Row`, `ordered`).
  With a tone of their own for every house, or ground as bright as the roofs, a bank of 300 houses falls apart into flecks from the dive.
- `infill` puts small houses on the ground that the blocks leave free. `Plots` is a raster of 1 m with the height of the ground, the plinths and what is
  built. The bare mesh of `land` stays out of the survey, because its coarse triangles stand above `floorAt` and block everything.
- `siteAt` places the landmarks of the floor (`Works`: gasworks, dome, factory, stadium, cooling towers) in whole blocks of the street plan, and `siteGap` keeps the
  houses out. `check-cavern` keeps them off the streets, the river, the pillars and the towers.
- `floorAt` falls straight into the water 4 m from its edge and rises slowly from there, so that the quays (`River`) can carry a road, a wall and houses. The shader uses
  the same function.
- The ruins at the end of the dead street (`hamlet`) stay under 7.5 m up to z 124.
  `check-cavern` measures it.
- A `CAVERN_WALL` or `CAVERN_MASS` face keeps its skin and its tone in the seed (`keyed`), a `CAVERN_LAMP` face its kind of lamp
  (`fitting`). Windows, their rooms and their light are drawn by `cavern::finish` and have no geometry.
- `clad` draws the plates of steel and concrete. Most of the cavern is seen from 200 to 400 m, where a pixel covers 0.3 m, so plates, soot and
  streaks carry the picture and rivets only show up close. Every detail fades to its average below a pixel. `direct` does not see the normal that `clad` tilts for each plate,
  so the change in daylight is multiplied into the colour of the surface. A gloss above .3 costs a mirror ray for every sample.
- `chamber` and `hearth` are the rooms and the furnace mouths. They work in metres, so a wide window shows more of the same room and not a stretched one.
- The ceiling gets no light from the opening, so its beams would stay black in the climb. The lamps of the hanging platform
  (`cradle`, `trolley` and `winch`; `CRADLE`, `TROLLEY` and `WINCH` in `glow`) light them. This light has no shadows, so its `fade` must stay short.
- Puddles on the floor are gloss without geometry. `surfaceAt` turns gloss above .5 into `wet`, or they reflect a third of the light.
- `raise` builds the town and `settle` puts its people into it: berths, bridges, cables, signs, washing and huts. `check-cavern` measures every
  flight against both. Each deck, bridge, pipe, sign and rope bundle of `Settlement` has dice of its own from its position (`apart`), so a change to one moves nothing else.
  The street signs, ropes and lamps still share one `Dice` and start from fixed states (`signDice`, `hangingDice`, `lampDice`, `rimDice`). Run the check after each change there.
- `freeAir` keeps ropes out of the lanes: it measures a rope against every craft, pod and patrol at every quarter of a second. `trail` and `tress` shorten a
  rope that would hang in the way, and `stay` leaves it out. A pylon or a crane is not tested, so `check-cavern` has to find those.
- Craft within `nearby` of one of the two views use the fine hull, the others the plain one with the same outline. A lane keeps free only the half size in `hullHalf`, and
  `check-silhouettes` measures the hulls against it. It loads nothing but the craft and the bridge, so it takes seconds.
- The machine has to stay inside 100 m round `borer()` and between y -70 and +90, because `check-cavern` keeps the craft out of that space and no more.
- All light of the people is one material, `CAVERN_LIFE`. The seed holds the kind (`Trace`) and a key (`traced`), and `kindled` in
  `cavern_life.cuh` draws it. Nothing of it may be white: the ray from the opening is the only white light in the cavern. The colours are blood red to
  ember (`smoulder`), then a little `sickly` green, and most keys are dead (`flareLost`, `cabinLost`, `shopLost`). A craft has one red lamp and a train of
  pods one at its end. With headlights and lit cabs the lanes looked like confetti over a rich city.
- The routes of the craft are a table, `cavern_lanes.h`. A search moved every point of a rough route to free air until the largest craft of
  the lane had room at both sides. A new wall between y -600 and -200 can close a lane, and `check-cavern` then names the craft and the wall.
  `headroom` in `cavern_floor.h` reads the same table and keeps the towers of the street blocks below the lanes.
- The craft on a lane are spaced by their lengths and all fly at one pace, so none can meet another. The ring of craft round the great pillar follows
  `spiralGap`, and the ropes of the bridges leave that ring out.
- The first twelve signs in `boards` repeat `signAt`, in the same order, because the light on the walls is tied to them. `boardsHang` wants
  a wall behind each sign. `boardStates` says which signs are dead, failing or down to a few letters. At most three magenta ones and one cyan one may burn in a frame. The light on the walls and in the haze follows it.
- `glowAt` writes the wear of a lamp into its seed (`wearAt`), from its position and not from the dice, so lamps can fail without moving anything else.
  Whole stretches of 17 m are dead, because evenly spaced lamps that all burn look like strings of beads.
- The cargo and sides of a craft are `HULL` faces with a trace of light of their own, strongest from below, where the streets burn. Craft should read as black
  shapes, but not as holes in the picture.
- `lodgers` leaves two to six lit windows in each of the frames 2700, 2744, 2830 and 2870, with the watcher at the upper right of 2830 among them. After
  moving a house or a window, look at those frames again. `glowing` draws the lit windows of the far huts and roofs. It puts most of them out by
  their place (`empty`) and not by the dice.
- `steamed` works in the coordinates of each plume. Noise in world coordinates, divided by a radius that grows upwards, draws streaks across the steam.
  Steam only adds light and hides nothing, so a plume between the camera and a person makes the person look pink and see-through. Stand it behind
  them, over a grate (`drains`, `build` in `depths_paving.h`).
- `residents` lights the shutters and roofs of the dead street with its own dice and puts back those of the street. It runs last, so the
  street round the camera keeps its approved sequence. Inside it `behind` and `squatters` come after the perches: anything drawn before them moves
  the huts and people of the square.
- `shoreWall` closes the cavern at 2.4 km. A view that leaves the cavern is given a depth of 6 km and takes its haze from there,
  which drew a dark band along the horizon.
- The ceiling plates take their skin and tone from slow fields (`ward`, `shade`), not from the dice. With a random tone each they
  look like paving seen from below.
- `viewGap` is the fan that the camera looks into during the dive (film 103.1–105.3 s). Its first 330 m stay empty under the ceiling,
  or the near towers fill the picture and the cavern looks like a hole. The towers that hang against the light stand just behind it.
- The floor is a town on rings and spokes round the opening. `streetAt` gives the nearest street for the paving, the walls beside it, the lamps
  and the haze, so a street has one place and one brightness everywhere. `room` keeps the houses out of the streets, the river and the pillars.
  The east bank road (`quayLevel`) is the main avenue: it leads from the landing to the light under the opening, so no other street may be as bright.
- Each block of the floor starts its dice from its ring and its place in it, so a change in one block leaves the others alone.
- `promenade` puts four ring decks on the great pillar and `Collars` puts rings round the seven towers nearest to the dive. Their lamps have no
  light of their own. `flooded` lights the walls from the same tables (`beltLow`, `beacon`, `floodLevel`), so a ring that moves takes its light
  along. It asks only the nearest ring, because one light for each ring made the shader 47 KB larger.
- `bold` makes the ribs of a tower deeper and sinks some of its bays. Thinner parts are lost in the blur of the dive.
- On the great pillar the windows count along the arc (`ringed`), so that the rows run on from wall to wall. Elsewhere they count along each wall.
- The great pillar is `Colossus`. `tiers` is its outline and `programme` says what fills each bay of each storey: P plates, G galleries, W windows,
  M machines, L slats, A an arcade, T the torn side, o the foot and `.` a promenade. The rows with `.` must keep the heights of `beltLow` and
  `beltHigh`. Only the side that the camera sees has bays; the back is a plain drum.
- The camera sees the side that looks away from the opening, so the daylight reaches only the left edge and the left flanks of the ribs. The ribs stand
  proud and have pale edges for that reason. A flat wall there stays black however much detail it has.
- The promenades are built from `CAVERN_MASS` and not `CAVERN_WALL`. On walls between those heights the shader paints rows of furnace mouths itself, and they would
  lie flat on top of the real ones.
- `Vent` is the hub of a dead fan round the shaft, so that the last second of the climb has large shapes: at 11 m a frame the
  small parts of the ceiling are only blur. It is open towards -z, where the camera comes down.
  Radial strips of lamps keep their edge in the blur of the climb. Its glow (`FAN`) starts with `powerReturns`, so the ceiling stays dark in the dive.
- Windows fade to their average light when a bay is smaller than a pixel. Without that the far towers sparkle.
  No lit window is larger than its neighbours and none is lit alone: `settled` lights lines, stacks and panels. Single bright dots read as falling snow.
- A street of the cavern is a dark, sooty road with rows of small lamps on it (`streetLight`), and never a glowing surface: an even glow reads as
  lava from above, and so does a strong `roadGlow` in the air over it. `roadsides` in `cavern_floor.h` puts vehicles, roofs, stalls and low
  bridges on the same roads. `alive` in `cavern_layout.h` holds the districts without power: lamps, windows, streets and their haze go out there.
- `streetAt` is compiled once for the shader (`ONCE`). It is 26 KB of `light.ptx` each time it is inlined.
- The ray from the opening is the only white light in the cavern. Lamps, windows and streets are ember, blood red or a weak green, and the light comes
  from below. `lampless` is the share of lamps that are dead.
- The lowest promenade and the foot of the great pillar are furnaces, behind real arches in `furnaceHouse` and `undercroft`. `heat` in `promenade` is
  the heat of each arch and 0 is a dead one: the band must stay broken. The fire stands only 4 m behind the arch, because from the dive a deeper one is hidden
  by the head of the arch. `coals` picks the reddest of the colours that `aglow` picks from at random. `furnaceLight` lights the stone outside from `furnaceR`
  and `furnaceY`.
- `paws` are the stepped feet at both sides of the great pillar as the dive sees it. They are nearly black on purpose: they show the outline of the foot
  against the red haze, and lit stone there has the colour of the haze and disappears in it.
- The district that wakes at 104.35 s is `wokenShare` and `current`: walls between y -464 and -242 round the great pillar.
  More than half of its homes go dark again within a second.

## Renderer and files

- The denoiser hides a pixel that is not a number: the EXR holds a finite black dot. A single bad sample is enough, even
  one that is mixed in with weight zero. With fast math a unit vector can be slightly longer than one, so clamp before `asinf`.
  `sound` in `light.cu` drops a sample that is not a number or is above 1e8, without a word: look at the emission first when a spot stays dark.
- Each OptiX launch covers a bounded tile because the GPU also drives the display. The denoiser gets full-frame guides,
  which removes seams between tiles. The two cloud crossings get a smaller sample budget per dispatch.
  Splitting the work leaves each pixel's shutter sequence and sample count intact.
- The fixed city uses visibility bit 0 and the moving geometry uses bit 1. The shutter probes trace only the second
  instance and index its face table directly. Keep the instance masks and the probe mask together.
- The light scattered by a cloud includes the solar disc and a wider patch of sky. The renderer samples one
  direction per step in proportion to its contribution. A blocked ray removes the combined weight. The airlight
  check compares the result with explicit integration for every combination of visible and hidden directions.
- The orbit and the volume draw the same cloud field on the way down. Water depth alone decides how much ground a cloud
  hides, so never fade the layer by altitude or by the distance from the landing point. `upperAir` and `urbanColumn` in `airlight.h` overlap between 125 and 11 km.
  Change them together, or the ground darkens and then fogs up again within a second.
- The noise volumes are periodic. The weather grid is finite and its texture returns zero outside. `bulkWater` in `cloud.h`
  takes over near its edge with `airMass` from `air.h`, the same map that fills the outer part of the grid. Change
  the map in one place only, or the cover ends in a ring around the landing point. `check-weather` compares both sides.
- The older weather remains around the landing point and the rail terminal, so the canyon, the terminal and the main line stay in
  view during the dive. `home` in `air.cpp` sets that area and fades it into `airMass`.
- Where a pixel covers more than about 265 m, `distantSheet` takes over from the ray march. It reads the map once for cover and
  once toward the sun for shape. The handoff follows the size of a pixel on the ground, so a preview must use the framing of the film.
- `airMass` does not know the older weather around the landing point, so the far map reads that from `landingWeather` as a
  texture, and `opening` gives it the same gap over the terminal as the volume. Without them a cloud dissolved in half a
  second at frame 530 and uncovered the terminal. Any new local cloud or gap in `density` must also reach the far map.
- From orbit the far map leaves the older weather out. It is not filtered for the size of a pixel, so its clear middle and sharp
  rim looked like a hole torn in the clouds until frame 490. `settling` in `air.h` brings it in while a pixel shrinks from 1300 to
  440 m, which takes about three seconds before frame 516, and `airColumn` blurs it until then. A shorter window lets a cloud
  vanish at the landing point. `check-airlight` holds the window to the flight.
- The billows come from spheres of uneven size, and their strength varies between and within clouds. Equal cells at equal
  strength look like popcorn. `lobeMean` must match the average of the texture, or the cover grows with distance.
- `calm` in `airMass` splits the cover into regions: smooth, thin decks with streaks along the wind, and rows or fields of
  cells. It also travels in `Column`, because a calm deck thickens slowly at its edge and shows the city through it. The
  smallest octave fades to its average before a cell is only three or four pixels wide, and so do the crumpled edges, the
  spheres and the unfiltered grid (`remoteView` in `cloud.h`). Otherwise every bank looks like crumpled paper at frames 528
  to 560. `check-weather` compares the texture between regions, the share of thin cover and the average after the fade.
- From 210 to 640 km out, `airMass` changes from the weather of the dive to `jetStream`, the weather of the whole planet.
  Belts, bands and streaks lie along one wind on the sphere, and `whirl` turns the space around four storm centres before the
  noise is read, so the arms of a storm are the same bands wound up. A storm centre beside its band gives a comma. One in
  the middle of the band gives a symmetrical spiral that looks like a logo.
- The octaves of 27 and 10 km fade between 0.5 and 1.5 km per pixel, and farther out on the planet later. `spread` adds the
  cover that the fade would remove. Without them, the view from orbit is a crust of equal lumps. `check-weather` measures the
  share of clear city, the driest and wettest regions, and how much of the pattern is wider than 22 km.
- From high altitude, clouds and their shadows take their light from the height of the sun above their own ground, not above
  the landing point. Otherwise the night side in the pull-back fills with pink patches that hide the city lights.
  `orbitalView` narrows the band of evening colour, because from orbit only the terminator is warm. `upperView` lets clouds
  there glow and lets the city shine through them at night. Both are zero at the height of the approved sunset.
- `gloaming` in `daylightAlong` is the evening seen from above during the pull-back: it starts at 24 km, is full from 110 to
  430 km and is gone at 970 km, where the view of the whole planet takes over. It needs a low sun and story time past 100 s,
  so the sea of clouds, the opening and the dive have none. It takes the red out of the sun and the shade, and thins the cloud
  so that the city shines through. In the far map the edge then follows two octaves of noise, and the light follows the depth
  of water and not the height of the top. With the height, a flat cloud got a bright raised rim and looked like clay. This
  part fades by pixel size, 400 to 960 m, because farther out it dissolves the storm at the terminator.
- `featherBody` replaces the edge and the light of the far map from 131 to 706 km in the pull-back, film frames 3712 to 3810.
  The edge of the moisture is steep, and light that follows it draws a rim, so from there the clouds looked like clay. The
  mass is now an average over four places 3 to 4 km apart, and three octaves of noise decide how thick it is inside and how it
  frays. Pixels wider than 1150 m keep the old edge, so the storm at the terminator stays.
- The air in front of a moon is added to it and never replaces it. A blend made the dark side darker than the sky around it, a
  paper disc.
- Cloud tops approach the height limit in `settle` gradually. A hard limit cuts tall clouds into flat plates.
- The distant cloud grid averages only the two horizontal axes. A centred 12-tap binomial filter on each axis
  produces one value per four by four source cells. Both grids have the same world bounds, with Z stored fastest.
  The vertical span of the view governs the blend. The output pixel size only controls the finer turbulence so a
  review and its master show the same banks. The spray track samples the unfiltered local volume.
- `air.cpp` checks the whole container before NanoVDB parses it. A short read inside the parser can leave an undefined grid index.
- Closing a file on Windows does not put it on the disk. EXR frames and finished sections are flushed before they are published
  or before their EXR frames are reused. A successful decode may have read only the write cache.
- Some volumes take time to report freed space. After verification, the section driver can rename each EXR to the next
  section's staging name. Open it for update so it keeps its allocation. These temporary files have a fixed size.
  A staging file never counts as a completed frame. The final rename follows a complete write and flush.
- After a crash, a timing log can hold NUL bytes or half a line, and an EXR with a complete offset table can still end in a
  torn block. Recovery measures such a frame again and never completes a partial line.
- A retry changes the timing used for the budget, but the peak memory of the earlier attempt still counts.
- `budget.py` keeps typical and expensive frames apart, so the expensive ones do not bias the estimate.

## Encoding

- `grade.exe` must end the OpenEXR reader threads itself (`setGlobalThreadCount(0)`). Left to the library, about one process
  in a thousand writes every pixel and then never exits. `graded` in `film.py` also stops a grading process that hangs.
- AAC may pad its last packet. A missing sample or an extra frame is still an error.
- H.264 stores B frames in decode order, so sort presentation times before comparing them.
- The abrupt-change screen leaves the tested frame out of its own baseline.

## Tools

- Compilers get a relative `TEMP`. nvcc fails without a message when that path has spaces, and `vcvars64.bat` fails on
  parentheses. The compiler's debug records fail on letters from other alphabets.
- CUDA 13.5 is tested with the 2022 compilers, so `toolchain.py` ignores later ones. It never replaces a folder that was
  set by hand.
- Searches through parent folders stop below the drive root. Any local user may create folders there, and these folders
  hold programs that we run.
- cmd and PowerShell decode a pipe with the console code page and Python does not, so `toolchain.py` sets the encoding itself.
- `score/render.py` runs Python with `-E` because `env.ps1` points `PYTHONPATH` at an older NumPy. It refreshes its launcher
  in place and never clears a folder, because an external sample library may be beside it.
- `screen-print.ps1` resolves its package folder before it runs `env.ps1`, which changes the current folder.

## Sound

- The level rides in `film.py` are applied in story time before the splice, so the sound outside the two crossfades stays
  sample for sample the same as long as the underworld is not the loudest part of the film. The peak of the whole print
  sets its final gain. In the underworld the gain of each stem moves in a straight line from the ride at 95 s to
  the ride at 102 s, so a sound that continues over a join keeps its level.
- The underworld's sound copies its camera keys and cue times from `camera/depths.h` and `src/depths_layout.h`.
  `test_depths_audio.py` fails when they differ.
- All effects fade out together over the last four seconds, in `assemble`. The music is gone by 142.3 s and the hum of the city
  carries the end alone, so a shorter fade sounds cut off while the picture is still fully lit.
- Positions are exported at 120 Hz, five times the frame rate. `soundstage.py` solves the travel time of the sound on those paths.
- The Newton step for travel time converges only for subsonic sources. When the camera outruns the sound, emission time can
  run backwards, so those passes fade out before they reach that point.
- The listener begins inside a small sealed cabin. The hull conducts the vibrations in the opening. The rotunda
  first moves across the field of view, then passes closest to the cabin. Use the view direction to time the swell
  and the distance minimum to time the release. A single cue at closest approach will sound late.
- Keep the bass of the five drives separate from the metal flex. The field layer supplies details that survive
  playback above 200 Hz. The short response of a steel plate shapes both the fastener rattle and the longer strain.
- The carrier rolls during the flyby. `--keel` supplies its lift wells and lock centres in hull coordinates.
  Transform them at emission time for the direct and reflected paths. The blue arcs leave the frame before
  the camera reaches the wells, so the first rush depends on viewing angle and the pressure follows distance.
- The camera samples the cloud layer locally, so the sound of spray has no travel delay. The CPU and GPU share
  the density function in `cloud.h`. `cloud_track.h` reproduces the wrapped noise and the zero border of the weather grid.
  Regenerate the effects after changing the weather.
- Market voices and the crown are kept the same when traffic is revised.
- `--underworld` exports the two officers' planted heels, shaft collars, upper opening and gate drive. The moving cage,
  gate leaf and wrist scanner travel with the other 120 Hz acoustic paths. Local wind depends on the lens crossing
  each collar. Footsteps, the gate, the lift and wall reflections have travel time. Only the audible walk goes through
  the arrival solver. The camera is already climbing away at the far end of the patrol.
- The score leaves a rest between the freight lift and the patrol's glance. The boots and scanner carry the pause.
  Keep the music gain steady through the market so the clarinet can answer the scanner and the strings can rise under
  the turn. The score also leaves an opening for the steam valve.
- Keep the market cart in the same frame of reference as its load. The steering bar and both hands use the same
  grip points. The porter and produce turn with the deck, and the shader samples the painted parts in deck coordinates.
  Build the mesh in deck coordinates. Transform points, normals and the portrait basis together after dressing it.
  The cart banks into the turn. The rider absorbs the remaining lateral acceleration through the knees and torso.
  Its wheels turn. Build their spokes from the axle and not with `beam`, which picks another cross-section when a spoke
  passes the vertical, so that the corners jump between the shutter keys.
  The crowd check compares that pose with the acceleration measured from the track and checks both soles against
  the tilted platform. The motor is behind the driver, which matters for stereo placement.
  The three loadbed channels give the world vertical in deck coordinates. Measure the tension and release of the
  lashings on that track before computing the arrival times of the direct sound and its reflection.
- The scale pan is part of the foreground market sound. Its lowest point sets the time of the recorded clink at the
  counter. The direct sound and wall return have different arrival times. Rebuild the effects after moving the stand.
