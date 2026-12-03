#!/bin/sh
# hosttest.exe for comparison tests, preview.exe for the remaster preview (MSYS2 mingw gcc)
# gathers the game sources into tools/hostall.c and drops static, so module variables can be read too
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -g -Wall -Wno-unused-function -fno-strict-aliasing -o hosttest.exe \
    tools/hostall.c tools/hosttest.c
gcc -O1 -g -Wall -Wno-unused-function -fno-strict-aliasing -DSWVGA -DSW_BENCH -o preview.exe \
    tools/hostall.c swvga.c hanfont.c tools/preview.c -lm
