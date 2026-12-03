#!/bin/sh
# Host (Windows, MSYS2 mingw gcc) test builds: hosttest.exe (as the original), hostvga.exe (256 colors)
#   sh build_host.sh [vga]
set -e
cd "$(dirname "$0")"
export PATH=/c/MSYS2/mingw64/bin:$PATH
CC="gcc -O1 -w"
mkdir -p obj_host
for f in bb_code bbimg bbfont bbrt; do
    if [ ! -f obj_host/$f.o ] || [ $f.c -nt obj_host/$f.o ] || [ cpu.h -nt obj_host/$f.o ] || [ plat.h -nt obj_host/$f.o ]; then
        echo cc $f.c
        $CC -c $f.c -o obj_host/$f.o
    fi
done
$CC -o hosttest.exe tools/hosttest.c obj_host/bb_code.o obj_host/bbimg.o obj_host/bbfont.o obj_host/bbrt.o
echo built hosttest.exe
[ "$1" = vga ] || exit 0
if [ ! -f obj_host/bbvgatab.o ] || [ bbvgatab.c -nt obj_host/bbvgatab.o ]; then
    echo cc bbvgatab.c
    gcc -O0 -c bbvgatab.c -o obj_host/bbvgatab.o
fi
CV="gcc -O1 -w -DBBVGA"
for f in bb_code bbrt bbvga; do
    if [ ! -f obj_host/$f.vo ] || [ $f.c -nt obj_host/$f.vo ] || [ cpu.h -nt obj_host/$f.vo ] || [ bbvga.h -nt obj_host/$f.vo ]; then
        echo cc -DBBVGA $f.c
        $CV -c $f.c -o obj_host/$f.vo
    fi
done
$CV -o hostvga.exe tools/hosttest.c obj_host/bb_code.vo obj_host/bbimg.o obj_host/bbfont.o obj_host/bbrt.vo obj_host/bbvga.vo obj_host/bbvgatab.o
echo built hostvga.exe
