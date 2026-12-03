#!/bin/sh
# hosttest.exe for comparison tests (MSYS2 mingw gcc)
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -g -Wall -Wno-unused-function -fno-strict-aliasing -o hosttest.exe \
    main.c clothes.c cat.c alley.c dog.c screen.c score.c draw.c broom.c fishbowl.c \
    spider.c cheese.c birdcage.c dogs.c love.c win.c sound.c title.c gfx.c bios.c data.c \
    tools/hosttest.c

# Enhanced-build screen preview (preview256.exe script ALLEY256.SPR font.bin folder)
gcc -O2 -Wall -Wno-unused-function -fno-strict-aliasing -DCATVGA -o preview256.exe \
    main.c clothes.c cat.c alley.c dog.c screen.c score.c draw.c broom.c fishbowl.c \
    spider.c cheese.c birdcage.c dogs.c love.c win.c sound.c title.c gfx.c bios.c data.c \
    col256.c actor.c tools/hosttest.c
