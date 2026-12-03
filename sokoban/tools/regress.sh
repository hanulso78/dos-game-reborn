#!/bin/sh
# Regression test: runs the test/k_*.txt scenarios on the original (emulator) and the translated C and compares them.
#   Original build (hosttest.exe) with CGA and Tandy, remaster build (hostvga.exe) with CGA.
cd "$(dirname "$0")/.."
export PYTHONIOENCODING=utf-8
P=/c/python-3.12.10-embed-amd64/python.exe
fail=0
for f in test/k_*.txt; do
    for run in "hosttest.exe c" "hosttest.exe t" "hostvga.exe c"; do
        set -- $run
        r=$(SKBHOST=$1 $P tools/difftest.py $2 "$(cat $f)" x | head -1)
        printf '%-20s %-14s %s\n' "$(basename $f)" "$1 $2" "$r"
        case "$r" in 같다*) ;; *) fail=1 ;; esac
    done
done
exit $fail
