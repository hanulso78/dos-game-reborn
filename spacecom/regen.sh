#!/bin/sh
# Regenerate the translation + build the host test builds:  sh regen.sh [vga]
#   tools/asm2c.py -> sc_code.c, tools/mkimage.py -> scimg.c, tools/mkvga.py -> scvgatab.c
set -e
cd "$(dirname "$0")"
P=/c/python-3.12.10-embed-amd64/python.exe
export PYTHONIOENCODING=utf-8
$P tools/asm2c.py
$P tools/mkimage.py
[ "$1" = vga ] && $P tools/mkvga.py
sh build_host.sh $1 | tail -1
