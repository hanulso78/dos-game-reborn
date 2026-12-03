#!/bin/sh
# Regression test: runs test/k_*.txt on the original (emulator) and the translated C and compares.
#   The original build (hosttest.exe) with both keyboard and joystick, the remaster build (hostvga.exe) with keyboard.
cd "$(dirname "$0")/.."
export PYTHONIOENCODING=utf-8
P=/c/python-3.12.10-embed-amd64/python.exe
fail=0
for f in test/k_*.txt; do
    for run in "hosttest.exe n" "hosttest.exe y" "hostvga.exe n"; do
        set -- $run
        [ -f "$1" ] || continue
        r=$(TTHOST=$1 $P tools/difftest.py $2 "$(cat $f)" x | head -1)
        printf '%-18s %-16s %s\n' "$(basename $f)" "$1 $2" "$r"
        case "$r" in 같다*) ;; *) fail=1 ;; esac
    done
done
exit $fail
