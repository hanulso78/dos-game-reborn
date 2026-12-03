#!/bin/sh
# Comparison test suite: compare the original (emulator) and the port (hosttest) frame by frame (emulator runs are batched)
#   sh tools/regress.sh [name...]
cd "$(dirname "$0")/.."
PY=/c/python-3.12.10-embed-amd64/python.exe
T=${TEMP:-/tmp}/dg
mkdir -p $T
args() {
    case $1 in
    r1) echo 3000 1 3000 ;;
    r2) echo 6000 2 6000 lives levels ;;
    r3) echo 6000 3 6000 lives levels 2 ;;
    r4) echo 5000 4 5000 lives lev=9 levels ;;
    r5) echo 5000 5 5000 lives lev=13 levels ;;
    r6) echo 8000 6 8000 lives levels ;;
    r7) echo 4000 7 4000 2 ;;
    r8) echo 6000 8 6000 lives lev=5 levels 2 ;;
    r9) echo 5000 9 5000 lives bonus cherry ;;
    r10) echo 5000 10 5000 bonus cherry 2 ;;
    r11) echo 6000 11 6000 initials pause ;;
    r12) echo 8000 12 8000 initials 2 ;;
    esac
}
if [ $# -eq 0 ]; then set -- r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12; fi
for s in "$@"; do
    set -- $(args $s)
    n=$1; shift
    $PY tools/mkkeys.py "$@" > test/$s.txt
    ($PY tools/grun.py test/$s.txt $T/e_$s.bin $n > $T/e_$s.log 2>&1; ./hosttest.exe test/$s.txt $T/h_$s.bin $n > /dev/null) &
done
wait
for f in test/r*.txt; do
    s=$(basename $f .txt)
    [ -f $T/e_$s.bin ] || continue
    printf '%-6s ' $s
    $PY tools/gdiff.py $T/e_$s.bin $T/h_$s.bin 12
done
