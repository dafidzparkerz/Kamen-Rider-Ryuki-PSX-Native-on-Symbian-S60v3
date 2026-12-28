#!/bin/bash
# prepare.sh <the .bin file, or the folder it is in>: takes what the build needs out of your own disc (Kamen Rider Ryuki, Japan, SLPS-03495, one .bin of 2352 byte sectors) and translates the program into C.
# Everything goes to build/, which is never committed.
set -e; S=$(readlink -f "$1"); cd "$(dirname "$(readlink -f "$0")")/.."; [ -e "$S" ] || { echo "usage: tools/prepare.sh <.bin file or its folder>"; exit 1; }
[ -d "$S" ] && S=$(ls -S "$S"/*.bin | head -1); [ -f "$S" ] || { echo "no .bin file there"; exit 1; }
mkdir -p build/disc build/game build/gen; ln -sfn "$S" build/disc/track1.bin
python3 -I tools/isox.py build/disc/track1.bin build/game > build/disc.txt; [ -f build/game/SLPS_034.95 ] || { echo "this is not the disc SLPS-03495"; exit 1; }
python3 -I tools/ovl.py build/game
python3 -I tools/rec.py build/game tools/funcs.txt src build/gen > build/rec.log; echo "$(grep -c functions build/rec.log) programs translated into build/gen"
