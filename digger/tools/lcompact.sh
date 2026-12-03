#!/bin/sh
# Shorten a section of loader.asm: drop addresses, squeeze whitespace
sed -n "$1,$2p" loader.asm | sed -E 's/^    [0-9A-F]{4}:[0-9A-F]{4}  //; s/ +$//; s/  +;/ ;/; s/word ptr /w/g; s/byte ptr /b/g'
