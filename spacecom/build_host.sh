#!/bin/sh
# Host (Windows, MSYS2 mingw gcc) test builds: hosttest.exe (original as is), hostvga.exe (256 colors)
#   sh build_host.sh [vga]
set -e
cd "$(dirname "$0")"
export PATH=/c/MSYS2/mingw64/bin:$PATH
CC="gcc -O1 -w"
mkdir -p obj_host
for f in sc_code scimg scfont scrt scvgatab; do
    if [ ! -f obj_host/$f.o ] || [ $f.c -nt obj_host/$f.o ] || [ cpu.h -nt obj_host/$f.o ]; then
        echo cc $f.c
        $CC -c $f.c -o obj_host/$f.o
    fi
done
$CC -o hosttest.exe tools/hosttest.c obj_host/sc_code.o obj_host/scimg.o obj_host/scfont.o obj_host/scrt.o
echo built hosttest.exe
[ "$1" = vga ] || exit 0
CV="gcc -O1 -w -DSCVGA"
for f in sc_code scrt scvga; do
    if [ ! -f obj_host/$f.vo ] || [ $f.c -nt obj_host/$f.vo ] || [ cpu.h -nt obj_host/$f.vo ] || [ scvga.h -nt obj_host/$f.vo ]; then
        echo cc -DSCVGA $f.c
        $CV -c $f.c -o obj_host/$f.vo
    fi
done
$CV -o hostvga.exe tools/hosttest.c obj_host/sc_code.vo obj_host/scimg.o obj_host/scfont.o obj_host/scrt.vo obj_host/scvga.vo obj_host/scvgatab.o
echo built hostvga.exe
