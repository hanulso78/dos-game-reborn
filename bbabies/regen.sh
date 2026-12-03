#!/bin/sh
# Regenerate the translation + build the host test programs:  sh regen.sh [vga]
#   tools/asm2c.py -> bb_code.c, tools/mkimage.py -> bbimg.c, tools/mkvga.py -> bbvgatab.c
set -e
cd "$(dirname "$0")"
P=/c/python-3.12.10-embed-amd64/python.exe
export PYTHONIOENCODING=utf-8
$P tools/asm2c.py
$P tools/mkimage.py
[ "$1" = vga ] && $P tools/mkvga.py
sh build_host.sh $1 | tail -1
