#!/bin/sh
# Comparison test build hosttest.exe for the PC (MSYS2 mingw)
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O2 -w -o hosttest.exe tools/hosttest.c cpu.c skbcode.c skbdata.c "$@"
# Remaster preview (same game code + 256-color shadow; SKBSHOT=path prefix saves screens as BMP)
gcc -O2 -w -DSKBVGA -o hostvga.exe tools/hosttest.c cpu.c skbcode.c skbdata.c skbvga.c "$@"
