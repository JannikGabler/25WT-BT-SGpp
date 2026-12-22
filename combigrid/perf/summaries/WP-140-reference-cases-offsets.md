# WP-140 — Protected reference cases: cc `interpolate` without boundary nodes, cheb1 quadrature, offsets b2 / b3

Status: PROPOSED · Type: refactoring / clean-up (test coverage) · Date: 2026-12-22 · Base commit: f5bde0f8b
Recommendation: accept (patches applied and rehashed by the owner) — 20 verified cases close a gap that no existing case covers.
Machine: `perf.py calibrate` ratios e2e 1.009 / 1.000, micro 1.000 / 1.005 (burst / sustained)

## Change
- No library change. 20 new `perf_reference` cases (158 → 178), appended; `tolerances.json` unchanged (no overrides):
  - `quad/{sg,dsg}/{equi,cc}/{b2,b3}/d3/L4/exp-shifted` (8)
  - `interp/{sg,dsg}/{equi,cc}/{b2,b3}/d3/L3/cos-shifted` (8)
  - `interp/{sg,dsg}/cc/bnone/d2/L5/cos-shifted` (2; node sets with up to 63 nodes, all without boundary nodes)
  - `quad/sg/cheb1/{b0,b3}/d3/L4/exp-shifted` (2; b3: Fejér 1 on levels 0–2, the rule with boundary nodes on 3–4)
- Small sizes on purpose: refcheck compares errors, and at high levels the combination hides a wrong coarse-level rule
  (cc b2 quadrature: at d2 L4 an error of the 3-node rule stays undetected, at d3 L4 it FAILs from 1e-4 relative).
- `perf_reference.cpp`: `boundaryName()` (`b<k>` / `bnone`), shared with the `refine/` names (names unchanged).
- Files: `results/WP-140/reference-cases.patch` (`perf_reference.cpp`, coverage text in `perf/README.md`),
  `reference-values.patch` (20 lines of `reference.jsonl`). `perf_problems.hpp` and e2e untouched.
- **Applied by the owner** 2026-12-22 (commands: `results/WP-140/README.md`): `git apply` both patches, `perf.py verify` (must list exactly
  `perf_reference.cpp` and `reference.jsonl`), `perf.py protect --authorized-by-owner`. `verify` shows `git: M …/reference.jsonl`
  until the commit (it also reports uncommitted changes below `perf/reference/`); all hashes match.

## Gain vs. cost
- Gain: coverage. On ce44ad9d9 (before the WP-139a fix) 4 new cases FAIL; none of the 158 old ones does.
- Performance: library unchanged, not measured. The new cases add ≈ 60 ms to a `perf_reference` run.
- Memory: not measured (no library change). API / functionality: none.
- Maintainability: ≈ 50 more lines in `perf_reference.cpp`.

## Tests
- Boost suite once on HEAD (normal build): ✓. No library or test change, so no debug / ASan runs and no new tests.
- Oracles (`oracles-new.txt`), largest deviation of the recorded values:

| cases | vs. textbook operators (DSG cases: on the SG) | vs. 60-digit CT |
|---|---|---|
| 16 cases without equi interpolation | 3.6e-14 (≤ 0.22 round-off units) | 1.2e-14 (≤ 0.18 units) |
| 4 equi interpolation cases | 3.3e-14 (≤ 4.03 units) | 4.0e-14 (≤ 4.88 units) |

- The textbook operators use the library's 1D weights, so they cannot see a wrong rule. `ct_oracle.py` is independent:
  nodes, Lagrange interpolation and rules from their definitions in 60 digits. The exact values agree to ≤ 2.6e-16.
- Sensitivity (`sensitivity.txt`, computed with the 60-digit oracle, not with modified library builds): the weights for
  sets with boundary used on inner-only sets → FAIL in all 9 quadrature cases with b ≥ 2. In the b2 / b3 cases an error of
  the 3- or 7-node inner-only set FAILs from 3e-3 relative or less. `bnone` d2 L5 does not see its 3-node set.

## Reference check
- `perf.py refcheck` with the patch (HEAD, 1 and 16 threads): 175 OK, 3 WARN, 0 FAIL. The WARNs are the known equi L5 / L6
  `cos-shifted` cases; all 20 new cases OK. The 158 old records are bitwise equal to WP-140-before; 1 = 16 threads bitwise.
- After the owner applied the patches: same result in the main tree (SCons build, `refcheck-applied.txt`).
- ce44ad9d9 with the same cases: FAIL for `interp/{sg,dsg}/cc/bnone/d2/L5` (error 1.3e-12 → 1.8e-5) and
  `interp/{sg,dsg}/cc/b3/d3/L3` (2.2e-5 → 2.9e-4). Library: snapshot WP-139a-before (built from ce44ad9d9's library sources).
- Tolerances: libraries without FMA / AVX2 / FP contraction / LTO / Eigen / Armadillo (`variant-build.txt`) give 176 OK,
  2 known WARNs, 0 FAIL; the new cases move by ≤ 0.89 units (allowed: 4 units + 10 % of the error).

## Benchmarks
None (no library change). Snapshots: `WP-140-before` = HEAD; `WP-140-after` = main tree with the patches applied
(`perf.py build normal`; all 178 records bitwise as recorded). `WP-140-ce44` = WP-139a-before + patched `perf_reference`.

## Attempts not kept
- Interpolation offsets at d3 L4: the 31 / 33-node equi sets amplify round-off to 2.7e-9 (1.6e5 units), and the cases
  detect errors of the 1D method later than at d3 L3.
- d2 L4 for the offset quadrature: blind to the 3-node set for cc b2 (above).

## Profile shift / follow-ups
- After applying, `refcheck --snapshot` of older snapshots reports the 20 cases as FAIL "case missing" (use `--filter`).
- Still not covered by refcheck: multilinear interpolation with b ≥ 2, cheb1 interpolation with b ≥ 1. The trapezoidal rule
  (even counts) is never reached, as the doubling growth gives odd counts; relevant for WP-139c (any growth).
- The old equi interpolation cases d1 L6 and d2 L5 record amplified round-off, up to 0.6 / 1.0 away from the true CT value
  (`oracles-existing.txt`). They guard only the structure and cause the known WARNs; L3 would make them useful (owner).
- `ct_oracle.py` handles any product integrand (reuse in WP-139b2 / c). The other existing cases it covers (≤ L6) agree
  within 1 unit, except equi interpolation at d3 L4 (2e-9) and d5 L3 (6 units): again amplified round-off.
- Tooling pitfall: `LD_LIBRARY_PATH=<repo>/lib` from the shell profile overrides a binary's run path, so a hand-run snapshot
  binary silently tests the in-tree libraries. Set it to the snapshot's `lib/` (`perf.py` does).
- Docs: the CT hides errors of coarse 1D rules at high levels → test custom rules / methods in 1D or at low levels.
- The perf README says 155 cases (158 since WP-109); the patch corrects it.

## Revert
`git apply -R` both patches, then rehash (owner).
