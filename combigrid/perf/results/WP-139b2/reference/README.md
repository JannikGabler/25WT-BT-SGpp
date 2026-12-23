# WP-139b2, part A: reference-case patch — how to apply, verification

`perf_reference`: 178 → 188 cases. 4 equidistant interpolation cases replaced by L3 versions, 10 new interpolation cases.
No library change, no tolerance change.

## Apply (owner)

From the repo root, in a terminal outside of Claude Code (the hook blocks protected files):

```bash
git apply --check combigrid/perf/results/WP-139b2/reference/reference-cases.patch combigrid/perf/results/WP-139b2/reference/reference-values.patch
git apply combigrid/perf/results/WP-139b2/reference/reference-cases.patch    # perf_reference.cpp (protected), perf/README.md
git apply combigrid/perf/results/WP-139b2/reference/reference-values.patch   # reference/reference.jsonl (protected): 4 lines replaced, 10 appended
python3 combigrid/perf/scripts/perf.py verify                                # must list exactly these two files as modified:
                                                                             #   benchmarks/perf/perf_reference.cpp, perf/reference/reference.jsonl
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
python3 combigrid/perf/scripts/perf.py verify                                # until the commit: only 'git: M .../reference.jsonl'
```

Recommended: commit these four files on their own (`perf_reference.cpp`, `perf/README.md`, `reference.jsonl`, `protected.sha256`),
so that rejecting the rest of WP-139b2 does not undo them. The master session's staged edits (`STATUS.md`, `PLAN.md`,
`HISTORY.md`) would be part of a plain `git commit`; to leave them staged, name the files:

```bash
git commit -m "WP-139b2 part A: reference cases" -- combigrid/benchmarks/perf/perf_reference.cpp combigrid/perf/README.md \
  combigrid/perf/reference/reference.jsonl combigrid/perf/protected.sha256
```

Expected with the next normal build: `perf.py refcheck` → 188 OK, 0 WARN, 0 FAIL at 1 and 16 threads.
`refcheck --snapshot` of older snapshots reports the 14 new names as FAIL "case missing": use `--filter`.

## Cases

| cases | reason |
|---|---|
| `interp/{sg,dsg}/equi/b0/{d1,d2}/L3/cos-shifted` (instead of d1 L6, d2 L5) | the old values were amplified round-off, up to 0.6 / 1.0 away from the true CT value |
| `interplin/{sg,dsg}/{equi,cc}/{b2,b3}/d2/L3/cos-shifted` (8) | multilinear interpolation on levels with several inner nodes and no boundary nodes |
| `interp/sg/cheb1/{b1,b3}/d2/L4/cos-shifted` (2) | cheb1 interpolation with inner-only node sets |

## Verification

- The 174 kept cases are bitwise those of the snapshot WP-140-after; their reference lines are untouched. All 188 cases are bitwise equal at 1
  and 16 threads.
- Oracles (`oracles-new.txt`), largest deviation of the recorded values in round-off units (refcheck allows 4 + 10 % of the error):

| cases | vs. textbook operators | vs. 60-digit CT |
|---|---|---|
| multilinear (8) | 0.18 | 0.11 |
| cheb1 (2) | 0.40 | 0.21 |
| equi d1 L3 | 12.7 (1.4e-14 absolute) | 11.3 |
| equi d2 L3 | 55.7 (2.9e-13 absolute; combination error 3.3e-7) | 58.2 |

- Robustness (`variants.txt`): libraries built with `-O2 -msse3 -ffp-contract=off` and with `-O2 -march=native` (both without LTO, Eigen and
  Armadillo): all 188 cases OK, the 14 new ones move by ≤ 1.7 units. The library from before WP-139b1 (other equi / cheb1 weight formulas):
  the 14 new cases OK. Equi d1 L3 has practically no combination error (2e-19), so its margin is the 4 units alone; it moves by
  ≤ 0.5 units between builds and by 1.4 units between the weight formulas.
- Sensitivity (`sensitivity.txt`, `scan.txt`: candidate sizes; modelled errors in the oracle, not modified libraries):
  - multilinear: the interpolant equals the b0 one (outer cells end at 0 and 1 in both cases), so the cases guard the code paths of the
    outer cells. Constant value, extrapolation from the two nearest nodes, or exchanged end weights in the outer cells: FAIL in all
    8 cases. At d3 L3 extrapolation would pass for equi b3, hence d2 L3.
  - cheb1 b3: second-type weights on the inner-only sets → FAIL; an error of the 7-node set FAILs from 1e-6 relative (d3 L3: 2e-3).
    cheb1 b1 has one inner-only node on level 0 only: it guards the choice between the two weight formulas, not a further node set.

## Files

`reference-cases.patch`, `reference-values.patch`, `new-records.jsonl` (the 14 recorded lines); tools from WP-140, extended by multilinear
interpolation: `ct_oracle.py`, `compare_oracles.py`, `sensitivity.py`, `oracle.cpp`, `build.sh`; new: `scan.py`, `robust.py`, `variant_lib.sh`.
