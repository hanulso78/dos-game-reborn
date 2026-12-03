#!/bin/sh
# Run all comparison tests, original (emulator) vs C version (hosttest):  sh tools/regress.sh
cd "$(dirname "$0")/.."
PY=/c/python-3.12.10-embed-amd64/python.exe
T=${TMPDIR:-/tmp}
[ -f test/k1.txt ] || {
    for i in 1 2 3; do $PY tools/mkkeys.py $i kk > test/k$i.txt; done
    $PY tools/mkkeys.py 4 kc > test/k4.txt
    $PY tools/mkkeys.py 5 jc > test/k5.txt
    $PY tools/mkkeys.py 6 mc > test/k6.txt
    $PY tools/mkkeys.py 7 def > test/k7.txt
    $PY tools/mkkeys.py 8 def > test/k8.txt
}
fail=0
for t in t0:300 cc:70000 k1:20000 k2:20000 k3:20000 k4:20000 k5:20000 k6:20000 k7:12000 k8:12000; do
    n=${t%%:*}; f=${t##*:}
    $PY tools/arun.py test/$n.txt $T/re.bin $f > /dev/null
    ./hosttest.exe test/$n.txt $T/rh.bin $f
    r=$($PY tools/adiff.py $T/re.bin $T/rh.bin | tail -2 | tr '\n' ' ')
    echo "$n: $r"
    case "$r" in *" 0 differ"*) ;; *) fail=1 ;; esac
done
rm -f $T/re.bin $T/rh.bin
exit $fail
