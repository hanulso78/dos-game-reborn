#!/bin/sh
# loader.asm 의 한 구간을 짧게: 주소 빼고, 공백 줄이고
sed -n "$1,$2p" loader.asm | sed -E 's/^    [0-9A-F]{4}:[0-9A-F]{4}  //; s/ +$//; s/  +;/ ;/; s/word ptr /w/g; s/byte ptr /b/g'
