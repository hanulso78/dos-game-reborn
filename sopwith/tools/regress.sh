#!/bin/sh
# compares the original (emulator) and the C version (hosttest.exe) on several inputs.  All must be "same".
#   sh tools/regress.sh
cd "$(dirname "$0")/.."
P=/c/python-3.12.10-embed-amd64/python.exe
[ -f test/f1.his ] || for s in 1 2 3; do $P tools/mkhist.py $s 3000 test/f$s.his fly; done
[ -f test/w4.his ] || for s in 4 5; do $P tools/mkhist.py $s 3000 test/w$s.his wild; done
[ -f test/h6.his ] || $P tools/mkhist.py 6 3000 test/h6.his home
run() {
    printf '%-44s ' "$*"
    "$P" tools/difftest.py "$@" 2>&1 | tail -1
}
for h in f1 f2 f3 w4 w5 h6; do run test/$h.his 3000; done
run test/f1.his 3000 -s -k -i
run test/w4.his 3000 -s -k -i
run test/f2.his 3000 -c -k -i -g 2
run test/w5.his 3000 -c -k -i -g 5
SW_POKE=10 run test/f3.his 3000
run test/m1.his 1500 -q
run test/m2.his 1500 -q
SW_KEYS=test/k_ibm.txt run test/empty.his 1500 -c -k -i
SW_KEYS=test/k_bios.txt run test/empty.his 1500 -c -k
