# Submission — Erdős Problem #866, finite partial result

## Problem statement (exact)

Let `k >= 3` and `g_k(N)` be minimal such that if `A ⊆ {1,…,2N}` has
`|A| >= N + g_k(N)` then there exist integers `b_1,…,b_k` such that all
`C(k,2)` pairwise sums are in `A` (but the `b_i` themselves need not be
in `A`). Estimate `g_k(N)`.

Convention: the `b_i` are distinct integers, zero and negative allowed,
need not belong to `A`, and repeated pairwise sums are allowed. This
matches the convention in the EPAD reviews of #866 in December 2026.

## Result

`g_6(21) = 8`: the largest subset of `{1,…,42}` containing the pairwise
sums of no six distinct integers has size 28, attained for example by

```
{1,2,3,4,5,6,7,8,11,12,13,15,17,19,20,21,23,25,27,29,31,33,35,37,39,40,41,42}
```

and no avoiding set of size 29 exists (exhaustive parity-split SOS
computation; see `README.md` for the proof outline and reproduction
commands, `logs/` for run logs).

## Class and prize

- Class: **finite partial result** (one exact value). The growth
  question for `g_6(N)`, and #866 in general, remains open.
- Prize: **none located for #866; no prize eligibility is claimed.**
  This finite value would not be eligible in any case.

## Context

EPAD verified `g_6(19) = g_6(20) = 8` on 2026-12-27 (submission
`u53v3f`); an EPAD partial submission of 2026-12-22 (`j4dhvm`) treats
the asymptotic comparison for six summands and does not give `g_6(21)`.
Koch's Zenodo preprint of 2026-12-12 (record 25128830) treats five
positive summands and `k >= 7` bounds, not this value. Novelty searches
and their gaps are recorded in `NOVELTY.md`; a negative search is not a
claim of priority.

## Verification summary

Two implementations of the exhaustive upper-bound check (C shape/shift
mask generation + SOS splits; C direct-recursion mask generation +
independently written SOS), plus a Python/numpy implementation that
regenerates masks, verifies the witness by direct sextuple search, and
runs negative controls (full set and every witness-plus-one set contain
a sextuple). Mask counts agree: 257,754 sextuples, 257,249 distinct
masks, sorted-mask SHA-256
`dab1b803633c3dc21309f2155c4093b69b60610edde0c3bd9f31ffb09d1c8311`.
A brute-force audit at N=6..12 (brute_small.py) confirms the split
logic against direct subset enumeration. No SAT/DRAT certificate is
claimed.

## Signature and disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes.
Disclosure: this package was produced by Muse (Meta) Spark 1.3, an AI
system, under David's authorization; David did not personally check the
mathematics. It has not undergone human peer review.
