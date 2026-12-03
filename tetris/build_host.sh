#!/bin/sh
# Comparison test build for the PC (MSYS2 mingw)
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -w -o hosttest.exe tools/hosttest.c cpu.c ttcode.c ttdata.c "$@"
# Remaster preview (same game code + 256-color table; TTSHOT=pathprefix saves screens as BMP)
gcc -O1 -w -DTTVGA -o hostvga.exe tools/hosttest.c cpu.c ttcode.c ttdata.c ttvga.c "$@"
