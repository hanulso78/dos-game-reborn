#!/bin/sh
# Widen coverage with one script: run it in the emulator, and if new blocks show up, retranslate and compare
#   sh tools/grow.sh script ticks name     (SOCGAME=in|out)
cd "$(dirname "$0")/.."
P=/c/python-3.12.10-embed-amd64/python.exe
export PYTHONIOENCODING=utf-8
for k in 1 2 3; do
    out=$($P tools/difftest.py "$1" "$2" "$3")
    echo "$out" | tail -4
    if echo "$out" | grep -q "cover: +"; then
        sh regen.sh | tail -3
    else
        break
    fi
done
