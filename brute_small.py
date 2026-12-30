"""Adversarial audit: brute-force max avoiding set for small N vs split logic.

For each N, enumerate all subsets of {1..2N}, find the largest avoiding
size `best` directly from the mask definition, then check that the
parity-split decision (verify_indep.decide_primal) returns NO_WITNESS
for every missing-odds count c at T = best+1, and WITNESS for some c
at T = best.  Default N=6..11 (seconds); pass 12 for the slower case.
"""
import sys
from verify_indep import gen_masks, projections, decide_primal

def main():
    nmax = int(sys.argv[1]) if len(sys.argv) > 1 else 11
    for N in range(6, nmax + 1):
        tuples, masks = gen_masks(N)
        o, e = projections(N, sorted(masks))
        best = -1
        for bits in range(1 << (2 * N)):
            pc = bin(bits).count("1")
            if pc <= best:
                continue
            if any(m & ~bits == 0 for m in masks):
                continue
            best = pc
        T = best + 1
        for c in range(0, 2 * N - T + 1):
            r = decide_primal(N, T, c, o, e)
            assert r[0] == "NO_WITNESS", (N, T, c, r)
        wit = any(decide_primal(N, best, c, o, e)[0] == "WITNESS"
                  for c in range(0, 2 * N - best + 1))
        assert wit, (N, best)
        print(f"N={N} tuples={tuples} masks={len(masks)} best={best} "
              f"g={T-N} split-audit PASS", flush=True)
    print("PASS")

if __name__ == "__main__":
    main()
