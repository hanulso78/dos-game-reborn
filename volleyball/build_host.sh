#!/bin/sh
# Comparison test build hosttest.exe for PC (MSYS2 mingw)
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -g -Wall -fno-strict-aliasing -o hosttest.exe tools/hosttest.c av.c bgi.c avdata.c "$@"
# For previewing the VGA version (SHOTS=frame,... for BMP)
gcc -O1 -g -Wall -fno-strict-aliasing -DAVVGA -o hostvga.exe tools/hosttest.c av.c bgi.c avdata.c vga.c vgadata.c -lm "$@"
