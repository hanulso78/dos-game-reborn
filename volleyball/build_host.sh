#!/bin/sh
# PC(MSYS2 mingw)용 대조 시험판 hosttest.exe
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -g -Wall -fno-strict-aliasing -o hosttest.exe tools/hosttest.c av.c bgi.c avdata.c "$@"
# VGA 판 미리 보기용 (SHOTS=틀,... 로 BMP)
gcc -O1 -g -Wall -fno-strict-aliasing -DAVVGA -o hostvga.exe tools/hosttest.c av.c bgi.c avdata.c vga.c vgadata.c -lm "$@"
