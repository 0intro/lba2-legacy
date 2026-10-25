# Using Little Big Adventure 2

This document says how to build LBA2 Legacy for Linux and Windows,
and the 1997 programs for DOS and Windows 95, run it on the game's
files and set it up. The game's files come from the PC CD-ROM of 1997,
or from GOG's or Steam's package of the game. `README.md` describes
the project.

## Building

Each build goes into `build/OS-ARCH-CC`, the target that `OS`, `ARCH`
and `CC` name, `linux`, `amd64` and `gcc` unless given. `make` lists the
goals and the targets. `make dist` puts the target's distribution into
`dist/OS-ARCH-CC`, the program and the licences, with `lba2.cfg` and on
Windows `SDL3.dll` for the port, and its archive beside it,
`dist/lba2-OS-ARCH-CC.tar.gz` for Linux and `.zip` for Windows and DOS,
every file at the time of LBA2.DOS's build, so that the same folder
gives the same bytes with the same zlib: the latest Fedora's gives the
releases'.

### Linux

The game needs SDL 3.2 or later. Install the dependencies:

```
sudo dnf install gcc make pkgconf-pkg-config python3 SDL3-devel   # Fedora, RHEL
sudo apt install build-essential pkg-config python3 libsdl3-dev   # Debian, Ubuntu
```

Build:

```
make all
```

The game is `build/linux-amd64-gcc/lba2`, with `lba2.cfg` beside it,
its default settings (Settings, below). `make all ARCH=386` builds the
32-bit program, which needs the 32-bit libraries: on Fedora
`glibc-devel.i686`, `libatomic.i686` and `SDL3-devel.i686`, on Debian
and Ubuntu `gcc-multilib` and `libsdl3-dev:i386`, once
`sudo dpkg --add-architecture i386 && sudo apt update` has added the
32-bit packages.
`CC=clang` builds with clang. `make test` runs the tests that need the
tree alone.

### Windows

The game is `lba2.exe`, which wants `SDL3.dll` beside it. On Linux,
mingw-w64 builds it with SDL's own archive for mingw-w64, which
`make fetch` downloads into `../lba2-tmp/downloads` and unpacks into
`../lba2-tmp/tools`, at the version `mk/fetch.mk` names:

```
sudo dnf install make mingw64-gcc pkgconf-pkg-config curl tar   # Fedora
sudo apt install make gcc-mingw-w64-x86-64 pkg-config curl      # Debian, Ubuntu
make fetch OS=windows
make all OS=windows
```

The game is `build/windows-amd64-gcc/lba2.exe`, and make puts the
archive's `SDL3.dll` beside it. `ARCH=386` builds the 32-bit program,
with `mingw32-gcc` (`gcc-mingw-w64-i686` on Debian and Ubuntu).

On Windows itself, MSYS2's UCRT64 shell builds the program, which runs
in that shell:

```
pacman -S make curl mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-pkgconf
make fetch OS=windows
make all OS=windows CROSS=
```

### The 1997 programs

```
make fetch OS=dos ARCH=386 CC=watcom            # Watcom C/C++ 10.6 and 11.0, MASM 6.11 and 6.11d, OpenWatcom 2's C compiler
make all OS=dos ARCH=386 CC=watcom              # build/dos-386-watcom/lba2.dos, the CD's LBA2.DOS of July 3, 1997
make all OS=windows ARCH=386 CC=watcom          # build/windows-386-watcom/lba2.exe, the CD's LBA2.EXE of June 25, 1997
make all OS=dos ARCH=386 CC=watcom FIXES=1      # build/dos-386-watcom-fixes/lba2.dos, LBA2.DOS with the fixes
make all OS=windows ARCH=386 CC=watcom FIXES=1  # build/windows-386-watcom-fixes/lba2.exe, LBA2.EXE with the fixes
```

Both build with the tools of 1997, Watcom C/C++ 10.6 and 11.0 and MASM
6.11, run by Wine and DOSBox. `make fetch` puts them in
`../lba2-tmp/tools`, or in `tools` of the directory `LBA2TMP` names,
each from its archive in `downloads` beside it, which it downloads when
it is missing and holds to the SHA-256 that `mk/fetch.mk` names with its
version and URL: the two Watcoms copied from their CDs, MASM 6.11
expanded from its first floppy by its own `DECOMP.EXE` and patched to
6.11d by the 6.14 update's `ML611D.EXE`, in DOSBox Staging, and
OpenWatcom 2's C compiler, which `make c99` runs. `make test` on each
compares the program's SHA-256 with `dos/lba2.sums` and `win/lba2.sums`,
the CD's programs byte for byte. With `FIXES=1` it compares it with
`dos/lba2-fixes.sums` and `win/lba2-fixes.sums`, the CD's programs with
this tree's fixes, and for DOS runs the oracle, a 32-bit program which
holds the assembly's translations into C to the assembly. The program of
`make dist` takes the place of the CD's `LBA2.DOS` or `LBA2.EXE` in an
install. The builds need these packages, and DOSBox Staging's
`dosbox` on the PATH, which Debian and Ubuntu take from
[its own release](https://www.dosbox-staging.org/releases/linux/):

```
sudo dnf install gcc make python3 curl tar xz 7zip wine dosbox-staging glibc-devel.i686 libatomic.i686   # Fedora
sudo dpkg --add-architecture i386 && sudo apt update                                                     # Debian, Ubuntu
sudo apt install build-essential gcc-multilib python3 curl xz-utils 7zip wine wine32:i386                # Debian, Ubuntu
```

## Running

Start the port in the folder of an install, or beside it: it finds the
install from the current folder, else from its own, binds its
directories and its CD, and lists its own saves. On Windows, copy
`lba2.exe` and `SDL3.dll` into the install's folder and start it there,
but leave `lba2.exe` out of a folder that holds an `LBA2.EXE`, as GOG's
DOS copy does, and `lba2.cfg` out of one that holds an `LBA2.CFG`:
Windows takes the two names for one file. The program holds the text of
`lba2.cfg`. Each install, where it is found, and the `-g` and `-c` that
name it, from the store's folder for GOG's and Steam's, `lba2` standing
for the program's path:

| Install | Found in | Named by |
|---|---|---|
| The CD, or a copy of its files | its root, or a drive's from any folder | `lba2 -c D:\` |
| A DOS install | its folder, its CD its parent, an image beside it or the one in a drive | `lba2 -g C:\LBA2 -c D:\` |
| GOG's or Steam's Classic | its folder | |
| GOG's DOS copy | `Speedrun\Windows`, its CD `LBA2.DAT` | `lba2 -g Speedrun\Windows -c Speedrun\Windows\LBA2.DAT` |
| An image of the CD, a cue sheet and its files or an ISO | its folder | `lba2 -c LBA2.DAT` |

In the Classic's folder its `Common` stands for the game's directory and
for the CD's, its `Music\track6.ogg` for the CD's audio track, and its
saves list read only (Saves, below).

Its own files, the saves, the settings it writes, the voices it keeps
and its log, go into its preferences: `~/.local/share/lba2` on Linux
(`$XDG_DATA_HOME/lba2` where it is set) and
`%APPDATA%\Adeline\Little Big Adventure 2` on Windows. It leaves the
install's files as they are. On Windows, a folder whose name holds
letters outside ASCII works from Windows 10 version 1903 on.

The options name the directories and the display:

```
lba2 [-g gamedir]... [-c cd]... [-p prefdir] [-D WxH] [-R hz] [param...]
```

- `-g` names a game directory, `LBA2` on the European CD and `TWINSEN`
  on the North American ones, its files copied or the disc mounted, up
  to eight read in turn, in place of the search, the install's saves
  left out.
- `-c` names a CD: its root, or an image of the CD, a cue sheet with
  its BIN, WAVE, MP3 or Ogg Vorbis files, or an ISO, up to eight read
  in turn, each file from the first that holds it. `-c` alone keeps the
  search, its CDs in place of the CD the search finds, and where the
  search finds no install, plays the first of them that holds the CD's
  `LBA2` or `TWINSEN` directory, an image or a directory, whole.
- `-p` names the preferences' folder.
- `-D` takes the display as W by H pixels, which the wide screen
  takes its shape from, and `-R` its refresh as `hz` times a second,
  1 to 1000 or 0 for unknown, which `DisplaySync` paces the game and
  its presents by (below), where the system gives them wrong.
- The parameters after the options are the game's own. `/CpuMMX=0`
  gives the game its forms for the 387, as on a Pentium, and
  `/CpuFPU=0` its forms for integers: the port runs as a Pentium MMX
  otherwise.

With `-g` the CD defaults to the first game directory's parent. On
Linux, write the paths with slashes, and the CD's mount point for
`D:\`.

## Settings

The game reads its settings as the 1997 game read `LBA2.CFG`, a
`Key: value` a line, from one file: the first of the preferences' copy,
the game's directories' `LBA2.CFG` and the `lba2.cfg` beside the
program. That `lba2.cfg` holds the default settings, a comment giving
the values of each key the port adds, and the program holds its text,
read when the file is missing. To change a setting, edit the
preferences' copy, or copy `lba2.cfg` into the preferences before the
game writes one. The game writes into that copy, as it ends, the
window's mode (`WinMode`), the volumes, Display text, the shadows, the
cameras, the stereo, the detail, the videos' size and the last save's
name, and with `AdvancedOptions` the camera's centring and Fullscreen
display. It writes the languages and Widescreen display as the option
menu changes them, and the bindings as its Controls pages close:
`Input0_1` to `Input35_2`, two keys for each of the 36 inputs of 1997,
and with `GamePad` the Classic's three more, `Input36_1` to `Input38_2`,
and a pad's two buttons for each input, `GInput0_1` to `GInput38_2`.

The keys of 1997 keep their meaning (`Language`, `LanguageCD`,
`FlagDisplayText`, the volumes, `CompressSave`, `Shadow`, `AllCameras`,
`ReverseStereo`, `DetailLevel`, the inputs' keys). As in the Classic,
`FullScreen` puts the game on the whole display, and `VideoFullScreen`
takes 1997's `FullScreen`, the videos' size, 1 (full) by default: the
`FullScreen: 1` that the US CDs' `LBA2.CFG` and GOG's DOS copy's hold
puts the game on the whole display. The EU CD's own leaves `Language`
and `LanguageCD` empty for its installer to fill, which the game reads
as texts in French and no voices: started without `-g` on the EU CD, a
copy of its files or its image, the port reads the installer's, English
for both, and with `-g` the CD's own: set `Language` and `LanguageCD`
in the preferences' copy. An install's own `LBA2.CFG`, the CD's or a
DOS install's, comes before `lba2.cfg`. LBA2 Legacy adds
fifteen keys to the European CD's:

| Key | Default | |
|---|---|---|
| `DisableAltF4` | `1` | `1` Alt+F4 refused: the window stays on Windows, and F4 pressed while Alt is down is kept from the game |
| `DisableWindowsKeys` | `1` | `1` the Windows keys refused on Windows while the game fills the display |
| `FullScreen` | `1` | `1` the whole display, `0` a window |
| `WideScreen` | `1` | `1` the screen 480 lines high and as wide as the display's shape, `0` 640x480 (below) |
| `SmoothScaling` | `1` | `1` the screen scaled smooth through the linear filter, as the Classic draws it, `0` sharp, each of the game's pixels the same size from SDL 3.4 on, the nearest pixel before it |
| `IntegerScaling` | `0` | `1` the screen scaled by whole multiples of itself, black around it, `0` as large as the window takes it |
| `DisplaySync` | `1` | `1` the frames kept to the display's refresh (below), each shown on its vertical sync, `0` at VGA's 59.94 Hz, shown as they come, the game's clock in steps of 5 ms, as on DOS |
| `DesiredDisplayNum` | `0` | the display the game opens on, numbered from `0` as the Classic numbers them, `0` the primary, which a number below `0` or past the last takes |
| `GamePad` | `1` | `1` the Classic's controls: 39 inputs, the specials' keys (J, N, C, F), the behaviours' previous and next (9, 0), a save's deletion (Delete, D), and a gamepad, its buttons mapped by `GInputN_1` and `GInputN_2`, all set on the option menu's Controls or F1's, `0` the 1997 game's keys alone |
| `AutoCameraCenter` | `1` | the camera centring itself behind Twinsen in the exteriors |
| `SeamlessCubeChange` | `1` | the island's cubes crossed without a jump |
| `RaiseMagicAddPenguins` | `1` | the scripts raising the magic's level alone, and adding penguins |
| `AdvancedOptions` | `1` | the option menu in the Classic's pages: the languages, the advanced options |
| `VideoFullScreen` | `1` | `1` the videos doubled to fill the screen, as 1997's `FullScreen` doubled them, `0` at their own size |
| `LongSaveNames` | `1` | `1` a save's file named after the name it is saved under, `SAVE\<name>.LBA`, which a save under a new name renames, `0` `S` and a number |

A key the file leaves out takes its default, in an install's own
`LBA2.CFG` too.

The wide screen's width is a multiple of 8 from 640 to 1704: 848 on
16:9, 768 on 16:10, 1136 and 1144 on 21:9 (2560x1080 and 3440x1440),
1704 on 32:9. The scene spans it, and the menus, the dialogues, the
inventory, the holomap, the pictures and the movies keep their 640x480
in its middle. The option menu's Advanced options switch it in play
(Widescreen display), on a display wider than 4:3.

With `DisplaySync` the frames keep to the display's refresh, each
present waiting for it. On a display of about 60 Hz, or of a multiple
of it (120, 180, 240, 360 Hz), each frame shows for the same number of
refreshes, about 60 frames a second. On others (75, 144, 165 Hz) the
frames stay at VGA's 59.94 Hz. The game's logic so keeps the pace of a
1997 display, and its clock moves a millisecond at a time, as on
Windows. A window moved to another display keeps the pace it started
with.

On Linux the window manager keeps its own Alt+F4 and Super keys.

## Music

The game plays the WAV files of `MUSIC`, in the game's directory or on
the CD (`LBA2\MUSIC`, `TWINSEN\MUSIC` on the North American CDs), and
the CD's audio tracks. The European CD holds five of the six tunes and
the jingles as files and the sixth tune as its track 2, the North
American CDs the jingles as files and the tunes as their tracks 2 to 7.
A track comes from an image of the CD, or from `track02.wav` and on at
the CD's root, WAV files of 16-bit stereo at 44100 Hz, their names in
any case, which `tools/cdtracks.py` writes from an image of the whole
CD:

```
python3 -I tools/cdtracks.py image.cue /path/to/cd
```

In the Classic's folder it plays the Classic's Ogg Vorbis files of
`Common/Music` in their place, `track6.ogg` as the audio track,
decoded as they play.

## Saves

The saves are the 1997 game's, the same bytes from the port on every
system as from `LBA2.DOS`: a save of the CD's game loads in the port,
and the port's in `LBA2.DOS`, which reads the names `S` and a number
the port gives them without `LongSaveNames`. They lie in the
preferences' `SAVE` folder, whose lists show every save whatever its
file's name, spaces and long names among them, as the Classic names
each save's file after the name it is saved under. In the Classic's
folder the port lists the Classic's saves too, its `Save` and, on
Windows, its folder in Saved Games, read only: a save made
there, or over one of them, goes into the preferences under the name
its file has there, and a save whose file lies in the Classic's folder
keeps that name when saved under a new one. On Windows a save's folder
and name together fit in 259 characters.
