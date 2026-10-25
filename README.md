# Little Big Adventure 2

[![build](https://github.com/0intro/lba2-legacy/actions/workflows/c.yml/badge.svg)](https://github.com/0intro/lba2-legacy/actions/workflows/c.yml)

Little Big Adventure 2, or Twinsen's Odyssey in North America, is an
action-adventure game developed by Adeline Software International in
1997.

Didier Chanfray, one of Adeline's founders, acquired the rights to the
game in 2011 through his company. 2.21, the studio he co-founded, have
owned them since 2021. In October of that year, 2.21 released
[the engine's source code](https://github.com/2point21/lba2-classic)
under the GNU General Public License, to preserve a work exceptional
for its time, and to teach from it.

The engine is C, in files of C++, and 386 assembly, for DOS and
Windows 95, built by Watcom C/C++ and MASM. The release left out the
two libraries of RAD Game Tools that the game linked: the Miles Sound
System and Smacker, its videos' player.

LBA2 Legacy completes that release, builds it as Adeline built the
CD's `LBA2.DOS` and `LBA2.EXE`, and ports it to Linux and Windows. The
aim is the game as it played in 1997, on today's systems, in code
close enough to Adeline's to study. We changed the release in five
steps:

1. We completed it with the Miles Sound System 3.6B and Smacker 3.0h,
   decompiled from `LBA2.DOS` as assembly that reassembles to its bytes,
   and built the CD's two programs again with the compilers and the
   assembler of 1997, Watcom C/C++ 10.6 and 11.0 and MASM 6.11 with its
   6.11d patch, run by Wine and DOSBox: the DOS program of July 3 and
   the Windows 95 program of June 25 came out byte for byte.
2. We wrote the C++ as standard C99, and both programs kept their
   bytes. We translated into C, function by function, the 386 assembly
   that computes, such as the 3D renderer, the sound mixer and the video
   decoder. Tests run each assembly function and its translation on the
   same inputs and compare their results, down to every byte they write.
3. We backported the fixes of the game's later version, 2.21's Classic.
   For each bug, we applied the Classic's fix as it was written, where
   it fixes that bug alone. Each of these fixes carries a `FIXED:`
   comment that names the Classic, in the C and in the assembly alike.
4. We fixed more bugs ourselves: crashes, reads past arrays, divisions
   that fault, in both assembly and C. These fixes carry a `FIXED:`
   comment too.
5. We ported the game to the SDL3 library, for Linux and Windows,
   32- and 64-bit. The port's code replaces the modules that drove the
   hardware, a clock of its own makes its four builds play the same,
   screen for screen, and its saves are the 1997 game's, byte for byte.

Adeline's code keeps its style, and changes where standard C, the
port, a fix or a feature needs it. Where the released source differs
from the game that shipped, we follow the game. The game also builds
as the CD's two programs, byte for byte, and with every fix.

We also added a few features, each behind a setting:

- the camera centring itself behind Twinsen in the exteriors
- the island's cubes crossed without a jump
- the scripts raising the magic level and adding penguins
- full screen or windowed mode
- the texts' and the voices' languages, chosen apart on the option
  menu's pages
- the screen scaled smooth, as the Classic draws it, or sharp
- the display the game opens on, chosen
- the Classic's controls, a gamepad among them, set on its controls
  pages
- each save's file named after the name it is saved under
- a wide screen of the display's shape, on or off
- the screen scaled by whole multiples of itself, on or off
- Alt+F4 and the Windows keys refused, on Windows
- the frames kept to the display's refresh, on or off

The first nine come from the Classic, and the last four are the port's
own. The `lba2.cfg` that comes with the port holds the default
settings: each feature on but the whole multiples, the game on the
primary display. A key a file leaves out takes its default, so that
the 1997 game's `LBA2.CFG` plays with them too. The features are the
port's: the 1997 programs play the 1997 game, as the CD's played it or
with its fixes.

![The game's opening on the wide screen: in the storm, Twinsen and Zoe find the wounded Dino-Fly](https://github.com/0intro/lba2-legacy/raw/main/media/widescreen.gif)

## Versions

The game came out in these versions, each CD of 1997 dated by its
programs' build:

| Date | Developer | Version |
|---|---|---|
| 1997-06-16 | Adeline | Twinsen's Odyssey, the CD-ROM for DOS and Windows 95 in North America, Activision's |
| 1997-06-23 | Adeline | Twinsen's Odyssey on Activision's OEM CD-ROM, in English, Spanish and Portuguese |
| 1997-07-03 | Adeline | Little Big Adventure 2 on CD-ROM for DOS and Windows 95, in Europe, Electronic Arts' |
| 1998-02 | Adeline | the European CD pressed again, Acrobat, documents and help files added |
| 2011-10 | GOG | the CD version in DOSBox |
| 2022-05-31 | 2.21 | Twinsen's Little Big Adventure 2 Classic, the edition GOG and Steam sell |

## Playing

Download `lba2-windows-amd64-gcc.zip` from
[the latest release](https://github.com/0intro/lba2-legacy/releases),
copy its `lba2.exe` and `SDL3.dll` into the folder of GOG's or Steam's
game, beside `TLBA2C.exe`, and start `lba2.exe`. It finds the game's
files and the Classic's music and saves, and plays with the Classic's
features and a screen of the display's shape. It writes its saves and
settings into its own folder,
`%APPDATA%\Adeline\Little Big Adventure 2`, and leaves the store's
files as they are. On Linux, `lba2` from
`lba2-linux-amd64-gcc.tar.gz` does the same, with the distribution's
SDL3.

[`USAGE.md`](USAGE.md) says how to build the port, run it on each
install it knows and set it up.

## Music

The European CD holds five of the game's six tunes, its eighteen
jingles and the logo's tune as WAV files, which the Miles Sound System
streams. The sixth tune, which the menus play, is its audio track. The
music is Philippe Vachey's. GOG's and Steam's Classic holds the same
music as Ogg Vorbis files.

LBA2 Legacy plays any of these:

- the CD's files, from the CD, a copy of its files or an image of the
  CD
- the CD's tracks, from an image of the CD or from files
- the Classic's Ogg Vorbis files, in their place

[`USAGE.md`](USAGE.md) gives the files each source needs.

## Contributing

Pull requests are welcome: fixes, ports, checks, documents.

## Licence

- LBA2's engine: the GNU General Public License, version 2
  ([`LICENSE`](LICENSE)).
- The Miles Sound System 3.6B
  ([`lib386/ail/mss`](https://github.com/0intro/lba2-legacy/tree/main/lib386/ail/mss)) and
  Smacker 3.0h
  ([`lib386/smacker/sdk`](https://github.com/0intro/lba2-legacy/tree/main/lib386/smacker/sdk)):
  RAD Game Tools' code, as the CD's `LBA2.DOS` links it.
- SoftFloat 3e ([`sys/softfloat`](https://github.com/0intro/lba2-legacy/tree/main/sys/softfloat)):
  the BSD licence of the University of California, in its
  `COPYING.txt`.
- dr_mp3 ([`sys/drlibs`](https://github.com/0intro/lba2-legacy/tree/main/sys/drlibs)):
  public domain or the MIT No Attribution licence.
- stb_vorbis ([`sys/stb`](https://github.com/0intro/lba2-legacy/tree/main/sys/stb)):
  public domain or the MIT licence.
- The program's icon ([`sys/icon`](https://github.com/0intro/lba2-legacy/tree/main/sys/icon)):
  the release's `sources/win/lba2.ico`, under the engine's licence.

The licence covers the engine's source code alone. The game's assets
(art, models, textures, audio) are 2.21's and may not be redistributed.
The port reads them from a copy of the game, which GOG and Steam sell.

## Thanks

To Adeline Software International's team, who made the game:

- Direction: Frédérick Raynal
- Programmers: Sébastien Viannay, Laurent Salmeron, Cédric Bermond, Frantz Cournil, Marc Bureau du Colombier
- 3D Artists & Animations: Paul-Henri Michaud, Arnaud Lhomme
- Artists: Yaël Barroz, Sabine Morlat, Didier Quentin
- Story & Design: Frédérick Raynal, Didier Chanfray, Yaël Barroz, Laurent Salmeron, Marc Albinet
- Dialogs: Marc Albinet
- Story coding: Frantz Cournil, Lionel Chaze, Pascal Dubois
- Video Sequences: Frédéric Taquet, Benoît Boucher, Ludovic Rubin, Merlin Pardot
- Music & Sound FX: Philippe Vachey
- Testing: Bruno Marion, Thomas Ferraz, Alexis Madinier, Christopher Horwood, Bertrand Fillardet
- Quality Control: Emmanuel Oualid

To 2.21, who released the source and made the Classic, the edition the
stores sell today.

And to RAD Game Tools for the Miles Sound System and Smacker, John
Hauser for SoftFloat, David Reid for dr_mp3, Sean Barrett for
stb_vorbis, and SDL's developers.

## Links

- Official website: https://www.littlebigadventure.com/
- Discord: https://discord.gg/gfzna5SfZ5
- LBA Engine Architecture: https://lbalab.github.io/lba-engine-architecture/
- The original release: https://github.com/2point21/lba2-classic

## Buy the game

GOG and Steam sell the Classic. GOG's package holds the 1997 game for
DOS beside it.

- GOG: https://www.gog.com/game/little_big_adventure_2
- Steam: https://store.steampowered.com/app/398000/

## Copyright

The intellectual property is owned by 2.21. Copyright 2.21. The game was
developed by Adeline Software International in 1997.
