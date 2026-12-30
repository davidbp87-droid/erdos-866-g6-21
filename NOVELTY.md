# Novelty searches for g_6(21) — 2026-12-30

Searches were run before computing (2026-12-30, early morning CET),
refreshed after a restart before completing the computation, and
refreshed again before packaging (2026-12-30). The refresh located
the same EPAD submissions u53v3f (g_6(19)=g_6(20)=8, VERIFIED
2026-12-27) and j4dhvm (PARTIAL 2026-12-22), Koch's Zenodo record
25128830 (2026-12-12, k>=7 / five positive summands), Davis on
k>=7, teorth wiki frozen 2026-06-30 with #866 partial (van Doorn,
4 May 2026) and no prize shown, and no g_6(21) value anywhere. A negative search is **not** a claim of
priority; gaps are declared below.

## What was found

- **EPAD (Erdős Problem a Day), #866.** Submission `u53v3f`, reviewed
  2026-12-27, verdict VERIFIED: `g_6(19) = g_6(20) = 8`, repository
  `backlands420/erdos-866-g6-n19-20`. No value at `N = 21`.
  Submission `j4dhvm`, reviewed 2026-12-22, verdict PARTIAL: asymptotic
  comparison `F(ceil(N/2)) <= M(N) <= F(ceil(N/2)) + 3` for large `N`
  (six summands) and finite tables `P_0, P_1` to 15, `F(15)=F(16)=F(17)=8`.
  No `g_6(21)`.
- **Zenodo.** Koch, 2026-12-12, record 25128830: five distinct positive
  summands and upper bounds for `k >= 7`; abstract gives no `g_6(21)`.
  Davis (December 2026, personal site) treats seven or more summands.
  Erlbacher's July 2026 release is cited by EPAD as giving `n <= 18`.
- **Web searches** for `"g_6(21)"`, `"g6(21)"`, `Erdos 866 g_6 December
  2026`, Zenodo/DataCite `"Erdos Problem 866"`, and EPAD #866 submissions
  located no value `g_6(21)`, no avoiding set of size 29 in `[1,42]`,
  and no maximality claim at `N = 21`.
- **OEIS.** No sequence for `g_6(N)` was located by phrase search, and
  erdosproblems listings show no linked OEIS sequence for #866; hence
  there was no b-file or Links section to inspect. Gap: without reliable
  initial terms of `g_6` from an opened source, no OEIS search by terms
  was performed.
- **teorth/erdosproblems.** The wiki is frozen as of 2026-06-30 and the
  progress chart as of 2026-10-06, so it cannot reflect December 2026
  work. Gap declared; December status was taken from EPAD instead.
- **DataCite.** Searched via web queries only. Gap: no exhaustive
  DataCite API audit was performed.
- **Own repositories.** `gh repo list davidbp87-droid` (537 repos,
  2026-12-30) contained no `erdos-866-*` repository before this package.

## Prize

No prize for #866 was located in the sources above; the EPAD board
lists #866 as OPEN with no prize shown. No prize eligibility is claimed
for this finite value in any case.
