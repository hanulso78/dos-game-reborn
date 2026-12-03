#!/bin/sh
# Comparison test build hosttest.exe for PC (MSYS2 mingw)
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
GAME="gfx.c input.c draw.c monster.c bags.c digger.c scores.c field.c sound.c main.c gdata.c ld_pic.c bgi.c bgifont.c"
gcc -O1 -g -Wall -Wno-unused-function -o hosttest.exe tools/hosttest.c $GAME "$@"
