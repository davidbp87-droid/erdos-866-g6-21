# Erdős Problem #866 — exact value g_6(21) = 8

Finite partial result on Erdős Problem #866. This is **not** a complete
solution of #866, claims no prize eligibility, and does not determine the
growth of `g_k(N)` for any `k`.

## Problem statement

Let `k >= 3` and `g_k(N)` be minimal such that if `A ⊆ {1,…,2N}` has
`|A| >= N + g_k(N)` then there exist integers `b_1,…,b_k` such that all
`C(k,2)` pairwise sums are in `A` (but the `b_i` themselves need not be in
`A`). Estimate `g_k(N)`.

Convention used here, matching the December 2026 EPAD reviews of #866: the
`b_i` are **distinct** integers (zero and negative allowed, at most one
non-positive if all pair sums lie in `[1,2N]`), they need not belong to
`A`, and repeated pairwise sums are allowed — what matters is that every
distinct pairwise sum lies in `A`.

## Result

**`g_6(21) = 8`.** Equivalently, the largest subset of `{1,…,42}`
containing the pairwise sums of no six distinct integers has size 28.

Lower bound witness (size 28, no six distinct integers have all 15
pairwise sums in it):

```
A = {1,2,3,4,5,6,7,8,11,12,13,15,17,19,20,21,23,25,27,29,31,33,35,37,39,40,41,42}
```

Upper bound: no avoiding set of size 29 exists, by the exhaustive
parity-split SOS computation described below. This extends the values
`g_6(19) = g_6(20) = 8` verified by EPAD on 2026-12-27
(submission `u53v3f`, repository `backlands420/erdos-866-g6-n19-20`).

## Method

For each sextuple of distinct integers `b_1<…<b_6` whose 15 pairwise sums
all lie in `[1,42]`, let `S_b` be the set of distinct pairwise sums.
There are 257,754 such sextuples and 257,249 distinct masks `S_b`.
A set `A` is avoiding iff no mask satisfies `S_b ⊆ A`.

Split a hypothetical avoiding set `A` of size 29 by parity. There are 21
odds and 21 evens in `[1,42]`. Let `c` be the number of missing odds;
then `A` contains `8+c` evens and misses `d = 13-c` evens, with
`0 <= c <= 13`. Project each mask to its odd part `o_b` and even part
`e_b` (subsets of 21-element index sets).

- **Primal splits `c = 1,…,6`.** Fix `Cprev`, a set of `c-1` missing
  odds, and let `a` be the remaining missing odd. For every mask with
  `e_b ⊆ E` (the evens of `A`) and `o_b` disjoint from `Cprev`, avoiding
  forces `a ∈ o_b`. Hence `a` lies in the intersection
  `I_{Cprev}[E] = ⋂ { o_b : e_b ⊆ E, o_b ∩ Cprev = ∅ }`.
  The program computes `I_{Cprev}[E]` for all `E` by a subset (SOS) DP
  over the 21 evens and checks every `Cprev` and every `E` with
  `|E| = 8+c`: the intersection never contains an element outside
  `Cprev`. Contradiction, so no avoiding set has these `c`.
- **Dual splits `c = 7,…,12`.** Symmetrically, fix `Dprev`, a set of
  `d-1` missing evens, and let `a` be the remaining missing even. For
  every mask with `o_b ⊆ O` (the odds of `A`) and `e_b` disjoint from
  `Dprev`, avoiding forces `a ∈ e_b`. The program computes
  `J_{Dprev}[O] = ⋂ { e_b : o_b ⊆ O, e_b ∩ Dprev = ∅ }` by SOS DP over
  the 21 odds and checks every `Dprev` and every `O` with `|O| = 21-c`:
  the intersection never contains an element outside `Dprev`.
- **`c = 0`.** `A` contains all odds and 8 evens; avoiding iff the evens
  contain no even projection `e_b`. Checked exhaustively (SOS hit DP in
  `verify2.c`, submask enumeration in `verify_indep.py`).
- **`c = 13`.** `A` contains all 21 evens; `b = (2,4,6,8,10,12)` has all
  pairwise sums even between 6 and 22, hence in `A`. Contradiction.

Note the parity asymmetry: reflection `a ↦ 43-a` does **not** preserve
the problem (it would send integer `b_i` to half-integers), which is why
both primal and dual splits are needed.

## Verification

- `gen.c` generates masks by shape/shift enumeration; `verify2.c`
  regenerates them by direct recursion over `b_1<…<b_6` and reruns every
  split with independently written SOS loops. Both give 257,754 tuples
  and 257,249 unique masks; the sorted mask list has SHA-256
  `dab1b803633c3dc21309f2155c4093b69b60610edde0c3bd9f31ffb09d1c8311`.
- `verify_indep.py` (Python/numpy) regenerates masks by recursion,
  checks the size-28 witness by direct sextuple search (none found),
  checks the full set `{1,…,42}` (sextuple found), checks every
  one-element addition to the witness (sextuple found in each), and
  reruns a subset of splits (p0, p1, d12 in `run_tests.sh`) with a
  numpy SOS implementation.
- `brute_small.py` audits the split logic adversarially at small N:
  for N=6..12 the largest avoiding set by brute-force subset
  enumeration agrees with the split decision at T=best+1 (all c
  NO_WITNESS) and T=best (some c WITNESS).
- Negative controls: the full set and all witness-plus-one sets are
  rejected as avoiding (sextuples exhibited); calibration at `N=20`
  finds a size-27 witness and no size-28 witness in the tested splits,
  consistent with `g_6(20)=8`.
- No DRAT/SAT certificate is claimed; the upper bound rests on the
  justified encoding above plus two implementations of the exhaustive
  split check.

## Reproduce

Quick controls (seconds to a minute):

```sh
./run_tests.sh
```

Full upper-bound check (each split is a separate exhaustive run; the
largest splits take minutes of CPU each):

```sh
gcc -O3 -march=native -o gen gen.c
gcc -O3 -march=native -o sos sos.c
gcc -O3 -march=native -o sos_dual sos_dual.c
gcc -O3 -march=native -o verify2 verify2.c
./sos 21 29 1; ./sos 21 29 2; ./sos 21 29 3
./sos 21 29 4; ./sos 21 29 5; ./sos 21 29 6
./sos_dual 21 29 12; ./sos_dual 21 29 11; ./sos_dual 21 29 10
./sos_dual 21 29 9;  ./sos_dual 21 29 8;  ./sos_dual 21 29 7
./verify2 21 29 p0 p1 p2 p3 p4 p5 p6 d7 d8 d9 d10 d11 d12 d13
```

Every run must print `NO_WITNESS`. Logs of the runs used for this
package are in `logs/`. Checkpoint files are written atomically
(tmp + rename) during long runs.

## Signature and disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes.
Disclosure: this package was produced by Muse (Meta) Spark 1.3, an AI
system, under David's authorization; David did not personally check the
mathematics. It has not undergone human peer review.
