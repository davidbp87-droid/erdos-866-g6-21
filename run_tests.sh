#!/bin/sh
# Quick controls for the g_6(21)=8 package. Full split runs are listed
# in README.md; this script checks mask generation, the witness,
# negative controls, calibration splits, and small exhaustive splits.
set -eu
cd "$(dirname "$0")"
gcc -O3 -march=native -o gen gen.c
gcc -O3 -march=native -o sos sos.c
gcc -O3 -march=native -o sos_dual sos_dual.c
gcc -O3 -march=native -o verify2 verify2.c

echo "== mask counts =="
./gen 21
./gen 20
./gen 19
hash=$(./gen 21 -1 | sha256sum | cut -d' ' -f1)
echo "sorted mask sha256: $hash"
[ "$hash" = "dab1b803633c3dc21309f2155c4093b69b60610edde0c3bd9f31ffb09d1c8311" ]

echo "== calibration: N=20 witness size 27, no size-28 split c=1 / dual c=11 =="
./sos 20 27 1 | grep -q WITNESS
./sos 20 28 1 | grep -q NO_WITNESS
./sos_dual 20 28 11 | grep -q NO_WITNESS

echo "== N=21 witness size 28 exists (split c=1), small splits NO_WITNESS =="
./sos 21 28 1 | grep -q WITNESS
./sos 21 29 1 | grep -q NO_WITNESS
./sos 21 29 2 | grep -q NO_WITNESS
./sos_dual 21 29 12 | grep -q NO_WITNESS
./sos_dual 21 29 11 | grep -q NO_WITNESS
./verify2 21 29 p0 p1 d12 d11 | grep -c NO_WITNESS

echo "== python independent witness + negative controls =="
python3 verify_indep.py 21 p0 p1 d12

echo "== brute-force small-N audit =="
python3 brute_small.py 10

echo "PASS"
