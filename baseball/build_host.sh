#!/bin/sh
# Host (Windows, MSYS2 mingw gcc) test builds: hosttest.exe (original as is), hostvga.exe (256 colors)
#   sh build_host.sh [vga]
set -e
cd "$(dirname "$0")"
export PATH=/c/MSYS2/mingw64/bin:$PATH
CC="gcc -O1 -w"
mkdir -p obj_host
for f in bb_ball bb_sel bbimg_ball bbimg_sel bbfont bbrt; do
    if [ ! -f obj_host/$f.o ] || [ $f.c -nt obj_host/$f.o ] || [ cpu.h -nt obj_host/$f.o ]; then
        echo cc $f.c
        $CC -c $f.c -o obj_host/$f.o
    fi
done
$CC -o hosttest.exe tools/hosttest.c obj_host/bb_ball.o obj_host/bb_sel.o obj_host/bbimg_ball.o obj_host/bbimg_sel.o obj_host/bbfont.o obj_host/bbrt.o
echo built hosttest.exe
[ "$1" = vga ] || exit 0
CV="gcc -O1 -w -DBBVGA"
for f in bb_ball bb_sel bbrt bbvga; do
    if [ ! -f obj_host/$f.vo ] || [ $f.c -nt obj_host/$f.vo ] || [ cpu.h -nt obj_host/$f.vo ] || [ bbvga.h -nt obj_host/$f.vo ]; then
        echo cc -DBBVGA $f.c
        $CV -c $f.c -o obj_host/$f.vo
    fi
done
$CV -o hostvga.exe tools/hosttest.c obj_host/bb_ball.vo obj_host/bb_sel.vo obj_host/bbimg_ball.o obj_host/bbimg_sel.o obj_host/bbfont.o obj_host/bbrt.vo obj_host/bbvga.vo
echo built hostvga.exe
