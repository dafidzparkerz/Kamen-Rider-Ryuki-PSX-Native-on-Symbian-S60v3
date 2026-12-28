# Kamen Rider Ryuki: static recompilation for Symbian S60v3

Kamen Rider Ryuki (PlayStation, Japan) running **natively on Symbian S60 3rd Edition phones** such as the Nokia E72, **with English text**. This is not an emulator, and there is no decompilation of this game either: a tool translates the game's MIPS program into C on your computer, the C is compiled for the phone's ARM11 processor, and the PlayStation's graphics, geometry, sound, film, disc and memory card parts are replaced by code written for the phone.

**No game data is included**, no translated game code and no ready-made .sisx. You need your own disc: Japanese version, SLPS-03495, as one `.bin` of 2352 byte sectors.

## Features
- Software renderer in whole-number and ARM assembler code: no graphics chip or float unit needed
- Music, speech, sound effects and films
- English menus, options, memory card, Challenge story, fight messages, names and the 64 cards of the gallery; Japanese can be chosen in the launcher
- Save states, 3 slots, and the game's own memory card
- Vibration
- Launcher: language, 3D resolution, frame skip, dithering, volume, vibration, key settings

Speech, the title logo, the copyright line and some staff names stay Japanese.

## State
Version 0.3. Version 0.2 ran stable with sound on a Nokia E72. The English text is new in 0.3: tested on a PC, but not yet on a phone.

Not there or not tested: the two player mode (it needs a second pad), the endings, and the Nokia E6 build.

## Install
1. Make the folder `Data\ryuki` on the memory card (`E:\Data\ryuki`) and copy the disc's `.bin` into it; its name does not matter
2. Install the .sisx, open "Kamen Rider Ryuki" and choose PLAY GAME

A save state only fits the program version that made it. The game's own saves lie in `Data\ryuki\card` and stay valid. If something goes wrong, `log.txt` and `crash.txt` in `Data\ryuki` tell where.

Instructions in Indonesian: [PETUNJUK.md](PETUNJUK.md).

## Keys (all can be changed in the launcher)
| Key | Action |
|---|---|
| D-pad | move, menus |
| D or 7 | Circle: punch, **choose** in menus |
| OK, S or 5 | X: kick, **back** in menus |
| E or 9 | Triangle: grab, throw |
| A or 0 | Square: use a card (Advent) |
| R or 3 | R1: change card |
| W / Q / T | L1 / L2 / R2 |
| Left soft key, P or Enter | Start |
| Right soft key or C | Select |
| Space, # or F | save / load state |
| Call or H | FPS display |
| Backspace | leave the game |

On the E63 and E71 use Dithering OFF and Frame Skip AUTO.

## Build
1. `tools/prepare.sh <the .bin file or its folder>` takes the game's files from your disc and translates the program into `build/gen`
2. `bash pc/mk.sh` builds the PC test program, `bash pc/run.sh art pc/art.txt` takes a picture of the title with it, and `python3 tools/art.py` makes the icon and launcher pictures from it
3. Put `SIGNKEY=<path of your .cer/.key without extension>` in `local.env`
4. `./build_symbian.sh` makes the English pictures and `dist/KamenRiderRyuki_S60v3.sisx`; `./build_symbian.sh e6` a build for the Nokia E6 (untested)

Icon, launcher pictures and `symbian/data/eng.bin` hold the game's art: do not publish them.

Tools: Linux, GnuPoc with GCCE and the S60 3.2 SDK (`~/symbian/env.sh` sets the paths, or `SYMBIAN_ENV` in `local.env`), clang of the Android NDK 28 in `~/Android/Sdk/ndk`, Python 3 with Pillow, and the Unicorn library for the emulator (its path is in `pc/arm.sh`).

## How it fits together
| Path | Contents |
|---|---|
| `tools/rec.py`, `tools/funcs.txt` | the translator, MIPS program and overlays to C, and the list of the program's functions |
| `tools/eng/` | the English text: every text of the game is a picture, `english.py` draws the words into copies of them |
| `src/rt.c` | the console around the program: clock, disc, pads, memory card, frame skip. `H(name)` or `HA(address)` stands in for a function |
| `src/gpu.c`, `src/gte.c`, `src/spu.c`, `src/film.c` | graphics, geometry unit, sound, films |
| `src/state.c`, `src/popup.c`, `src/rumble.c` | save states, their window, vibration |
| `symbian/src/main.cpp` | launcher, screen, sound output, keys, log |
| `pc/` | test program for Linux and an ARM11 emulator with a time estimate |

`pc/run.sh NAME SCRIPT` plays a key script on the PC and collects pictures. `pc/arn.sh NAME SCRIPT BLANK PICTURES` runs the phone's code in the emulator.

## License
GPL-3.0, see `LICENSE`; other people's parts are listed in `THIRD_PARTY_NOTICES.md`. Kamen Rider Ryuki belongs to its owners; this is an unofficial project without any game files.
