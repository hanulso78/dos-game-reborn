#!/bin/sh
# 대조 시험용 hosttest.exe, 개선판 미리보기 preview.exe (MSYS2 mingw gcc)
# 모듈 안 변수도 읽으려고 게임 소스를 tools/hostall.c 로 한데 모아 static 을 푼다
export PATH=/c/MSYS2/mingw64/bin:$PATH
cd "$(dirname "$0")"
gcc -O1 -g -Wall -Wno-unused-function -fno-strict-aliasing -o hosttest.exe \
    tools/hostall.c tools/hosttest.c
gcc -O1 -g -Wall -Wno-unused-function -fno-strict-aliasing -DSWVGA -DSW_BENCH -o preview.exe \
    tools/hostall.c swvga.c hanfont.c tools/preview.c -lm
