# Coruscant • The Meridian

[![A golden tower above the clouds at sunset, the sun framed between its piers, with a passenger liner passing](docs/frames/crown.jpg)](https://www.youtube.com/watch?v=dfK4ZOxDFTk)

**[Watch the film in 4K on YouTube](https://www.youtube.com/watch?v=dfK4ZOxDFTk)** • [Download the film, the music and the stills](https://drive.google.com/drive/folders/18p4Ap14dbJzCGYuEhA2srcG5S7jgn5w6)

**Nobody drew this tower. Nobody painted these clouds.** A computer program worked them out from written instructions.

This is a short animated film about Coruscant, the planet from Star Wars that is one enormous city. It is a single
flight without a cut. You start in space under a passing ship, fall through the clouds, get caught in a canyon of flying
traffic and follow a freight lift down to a night market. Then the street opens, and you drop into the city underneath:
the old one, that everybody left. From there you climb all the way to the top of a tower at sunset, and pull back until
you see the curve of the planet again.

Everything you see and hear on the way comes from the code in this repository. It was created with AI models, mainly GPT-6.3
Astra and Claude Opus 5.6, and with a person who said what the film should be and sent back what wasn't good enough.

## The flight

| | |
| --- | --- |
| ![The engines of a huge ship above the planet](docs/frames/orbit.jpg) It begins in space, under a ship so long it takes a while to pass. | ![Cloud bank over towers seen from straight above](docs/frames/descent.jpg) Then straight down, through a gap in the clouds. |
| ![A commuter ferry crossing in front of the observatory](docs/frames/skyline.jpg) A ferry crosses the avenue as the city comes into view. | ![A passenger in a red scarf looking out from the gallery](docs/frames/gallery.jpg) A passenger waiting for the lift looks up as you pass. Then you tip over the railing. |
| ![A red and white courier craft close to the camera in a deep canyon](docs/frames/skylanes.jpg) Into the traffic, right behind a courier. | ![A freight lift lit by amber and white lamps beside a shaft](docs/frames/freight.jpg) A freight lift takes you down past the last of the daylight. |
| ![Two officers walking past the ticket windows above the stalls](docs/frames/checkpoint.jpg) At the checkpoint, a scanner chirps and the doors slide apart. | ![A crowded, wet market street with lanterns, stalls and a large fan](docs/frames/market.jpg) A porter steers his cart out over the market. |
| ![A vast dark cavern with hanging towers, bridges and fires, and pale daylight falling through one opening](docs/frames/underworld.jpg) Below the market lies the city that was left behind. One opening lets in the day. | ![A flooded, ruined street in red light, with two officers and two people crouching by a broken wheel](docs/frames/dead-street.jpg) Not everybody left. And somebody is looking for them. |

![The night side of the planet, covered in a web of orange and white lights](docs/frames/night.jpg)

And back out into space, as night falls and the lights come on.

Watch for two glances on the way to the market. The passenger in the red scarf catches your eye just before the dive into traffic.
Much later, an officer on the platform looks up. For a moment the orchestra falls quiet enough to hear two pairs of
boots on the deck. A clarinet picks up the tune as you leave them behind.

## How can code make a film?

Animated films are usually built by hand. Artists sculpt the buildings, paint the surfaces and move the characters on a
screen. Here, all of that is written down as rules.

A tower is a rule: this wide, this tall, a row of windows on each floor, a balcony here, a lamp above the door. Follow the
rule and you have a tower. Follow it again with small changes, and you have a street. Keep going, and you have a city that
nobody could have built by hand.

Then the program takes the picture. It follows rays of light through that city, much as light travels into a real camera:
from the sun, off the wet stones, through the glass, to your eye. That gives one still picture. Make thousands of them,
each a blink after the last, and the city moves.

## Pick any moment

This is the idea that holds the film together. You can ask the code about any moment, and it answers one question: *where is
everything right now?* What you see and what you hear both follow from that.

![Choose one moment of the film. The code works out where the camera, every ship and the sun are. From that come the picture and the sound.](docs/one-moment.svg)

## How do you fly from space to a market stall without a cut?

Think of a map on your phone. Zoomed out, you see a country. Zoomed in, you see your own street. Your phone doesn't load
every street in the world at once, and neither does this film.

Down in the city, the railings and shop signs are really there. Far away, the planet is closer to a very detailed map,
wrapped around a globe. As you rise, one slowly turns into the other. Films usually hide a trick like that behind a cut.
This one has no cuts, so it has to happen in front of you without you noticing.

## Every sound has a place

When an ambulance drives past, its siren drops in pitch, and you can hear which way it went. The ships here work the same way.

The program knows where each engine is, so it works out how long the sound takes to reach you, straight through the air and
bouncing off the buildings. That is why a ship roars up on one side and fades away on the other.

![Two blue lift wells in the belly of a ship crossing the canyon](docs/frames/keel.jpg)

Listen for two changes in pitch as the carrier passes overhead. The first pair of blue lift wells spins faster.
The second passes closer. The sound reaches you along three paths, one straight down and one off each canyon wall.

- When you fall below the street, the market shuts above you like a lid. After that you hear dripping water, creaking iron
  and steps you can't place.
- In the market, you hear each footstep as that shoe touches the ground. Wet stone sounds different from dry.
- When night falls, the city lights up district by district. The electricity they use shapes the last sound you hear from the
  city.

## The clouds have a past

Real clouds form when damp air rises and cools. These do too. The program follows the air back along the wind, finds where
it rose, and lets a cloud form there. The towers then cast shadows through it, and that is where the beams of sunlight come
from.

## The orchestra is typed

The music was written for this film, note by note, as text. The program plays it with recordings of real instruments and
places the musicians in an imaginary concert hall. The music follows the flight: it speeds up when you do, and holds
back when a ship is about to pass.

## For picture and sound enthusiasts

Watch it in a dark room, on the biggest screen you have, with good headphones or speakers.

| The picture | |
| --- | --- |
| Resolution | 3840 × 2160 at 24 frames a second. Every one of the 4,032 frames was rendered in 4K, with no upscaling |
| Light | Path traced, with 48 samples per pixel, then denoised with some of the original grain left in |
| Motion blur | Rendered, not added afterwards: the city really moves while the shutter is open |
| Render time | About 28 hours on one GeForce RTX 3090, 25 seconds for an average frame |
| Master file | ProRes 422 HQ, 10-bit, 15 GB, Rec. 709 |

| The sound | |
| --- | --- |
| Format | Stereo, 48 kHz, 24-bit in the master and 32-bit float in the separate files |
| Loudness | −20 LUFS with a range of 14 LU, so the quiet parts are really quiet. Peaks stay below −1.8 dBTP |
| Movement | Pitch, delay and echoes are worked out from where each engine is, with sound travelling at 343 metres a second |
| Separate files | The music alone, the effects alone and the full mix, all uncompressed |

YouTube compresses everything, and its version has a slightly louder mix. The untouched master and the separate sound files are
in the [download folder](https://drive.google.com/drive/folders/18p4Ap14dbJzCGYuEhA2srcG5S7jgn5w6). Drive's own player shows a small
preview, so download the files to get the full quality.

## What went wrong along the way

It began as [a page of writing](docs/vision.md) that described the flight, and a rough sketch. After that it was the same loop
again and again: make a piece, watch it, wince, fix it.

- Space was first full of busy little ships, and it looked like a box of toys. One enormous ship made it feel vast.
- The abandoned city was too brown, then too bright. It only became frightening when nearly all the lamps went out.
- A space station turned out to look like a letter of the alphabet.
- At night, the planet looked like a chessboard.
- The clouds were lovely, and hid the very street you were diving towards.

Some mistakes a computer can catch. Small programs fly the whole route and check that no ship hits the camera, that feet
stay on the ground, and that every lamp hangs from something. The rest takes a pair of eyes.

## Look inside

You don't need to read code to enjoy this, but it is all here:

| If you are curious about | Open |
| --- | --- |
| The path of the flight | [The camera](camera/path.h), and [notes](camera/notes.md) on what it looks at and why |
| How the city is put together | [The world](src/world.h) |
| The light and the surfaces | [The light](src/light.cu) |
| The ship at the beginning | [The ship](src/packet.h) |
| The city below | [The dead street](src/depths_street.h) and [the cavern around it](src/cavern.h) |
| The people in the market | [The crowd](src/crowd.h) and [their clothes](src/wardrobe.h) |
| The clouds | [The weather](src/air.cpp) |
| The sounds | [The sound of the traffic](scripts/soundstage.py) |
| The music | [Every note](score/meridian.py), and [notes](score/README.md) on the theme |

For programmers: it is C++ and CUDA on NVIDIA OptiX, with Python for the sound. There is no game engine and no 3D package, and
no models or image textures were downloaded. [AGENTS.md](AGENTS.md) is the developer guide.

## Credits and licence

Instruments come from [VSCO 2 Community Edition](https://github.com/sgossner/VSCO-2-CE), recorded by Sam Gossner and Simon
Dalzell. Joseph Sardin recorded the [market crowd](https://bigsoundbank.com/outdoor-market-2-s2729.html) and the sounds
of a steel door and falling metal. He and Axeline T. recorded a passing train. Fragments of those sounds give the
ships their weight. These recordings and the instrument samples are available under CC0.
[dependencies.md](docs/dependencies.md) lists every tool and its terms.

The source code is under the [MIT licence](LICENSE). This is an unofficial fan interpretation of the setting. It uses no
film footage, models or music, and the licence grants no rights to the setting or its names.
