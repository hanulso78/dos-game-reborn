#!/bin/sh
# Host (Windows, MSYS2 mingw gcc) test build: hosttest.exe
cd "$(dirname "$0")"
export PATH=/c/MSYS2/mingw64/bin:$PATH
gcc -O1 -w -o hosttest.exe tools/hosttest.c hhcode.c hhmem.c hhcom.c "$@"
# VGA build compositing test: hostvga.exe
gcc -O1 -w -DHHVGA -o hostvga.exe tools/hosttest.c hhcode.c hhmem.c hhcom.c vga.c vgadata.c "$@"
