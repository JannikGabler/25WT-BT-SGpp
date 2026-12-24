# WP-139c, part A: reference cases with even node counts — how to apply, verification

`perf_reference`: 188 → 195 cases (7 new). No library change, no tolerance change, the 188 existing records are untouched.

## Apply (owner)

From the repo root, in a terminal outside of Claude Code (the hook blocks protected files):

```bash
git apply --check combigrid/perf/results/WP-139c/reference/reference-cases.patch combigrid/perf/results/WP-139c/reference/reference-values.patch
git apply combigrid/perf/results/WP-139c/reference/reference-cases.patch   # perf_reference.cpp, perf_problems.hpp (protected), perf/README.md
git apply combigrid/perf/results/WP-139c/reference/reference-values.patch  # reference/reference.jsonl (protected): 7 lines appended
python3 combigrid/perf/scripts/perf.py verify                              # must list exactly these three files as modified:
                                                                           #   perf_reference.cpp, perf_problems.hpp, reference.jsonl
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
```

Recommended: commit these five files on their own, so that rejecting the rest does not undo them (naming the files leaves the
staged edits of the master session staged):

```bash
git commit -m "WP-139c part A: reference cases with even node counts" -- combigrid/benchmarks/perf/perf_reference.cpp \
  combigrid/benchmarks/perf/perf_problems.hpp combigrid/perf/README.md combigrid/perf/reference/reference.jsonl \
  combigrid/perf/protected.sha256
```

Expected with the next normal build: `perf.py refcheck` → 195 OK, 0 WARN, 0 FAIL at 1 and 16 threads. `refcheck --snapshot` of older
snapshots reports the 7 names as FAIL "case missing": use `--filter`.

## Cases

Linear growth = l + 1 inner nodes on level l; `-linear` follows the node family in the name. The doubling growth has odd counts only.

| case | reaches for the first time |
|---|---|
| `quad/sg/equi-linear/b0/d2/L4` | trapezoidal rule with boundary nodes (4 and 6 nodes) |
| `quad/sg/equi-linear/b3/d2/L4` | trapezoidal rule without boundary nodes (2) and with them (6) in one grid |
| `quad/sg/equi-linear/bnone/d2/L3` | trapezoidal rule without boundary nodes (2 and 4 nodes) |
| `quad/sg/cc-linear/{b0,bnone}/d2/L4` | Clenshaw-Curtis with an odd number of intervals (own branch), Fejér 2 with an even count |
| `quad/sg/cheb1-linear/{b0,bnone}/d2/L4` | the first-type rules with even counts |

More than the equidistant cases asked for: the Clenshaw-Curtis weights have their own branches for this parity, which no reference case
reached either. All 7 cases together: 0.12 s including the process start.

`setLinearGrowth` is in `perf_problems.hpp`, so that the second protected patch (growth functions as objects) has to change only that
file, not `perf_reference.cpp` again.

## Verification

- The 188 existing cases are bitwise those of the snapshot WP-139c-head (unchanged HEAD); all 195 are bitwise equal at 1 and 16 threads.
- `oracles-new.txt`: largest deviation 0.07 round-off units from the 60-digit combination technique (independent of the library), 0.23 units
  from the textbook operators. The check allows 4 units + 10 % of the error.
- `variants.txt`: libraries built with `-O2 -msse3 -ffp-contract=off` and with `-O2 -march=native` (no LTO, Eigen, Armadillo): all OK,
  the values move by ≤ 0.1 units.
- `sensitivity.txt` (chosen cases), `scan.txt` (75 candidates): modelled errors in the oracle. Equal end weights, a missing end correction
  of the inner-only rule and weights of the closed set on an open one: FAIL wherever the case has such a set. A halved last cosine in
  the Clenshaw-Curtis sum: FAIL in b0. Smallest detected relative error of one 1D rule: equi 3e-4 (WARN) / 6e-3 (FAIL),
  cc 6e-9 / 1e-7, cheb1 1e-8 / 2e-7.
- Small levels on purpose: at d2 L5 the equidistant cases no longer see the 2-node rule at all.

## Files

Tools from WP-139b2, extended by the linear growth and the trapezoidal rule: `ct_oracle.py`, `compare_oracles.py`, `oracle.cpp`, `build.sh`,
`variant_lib.sh`, `robust.py`; `sensitivity.py` is new. `new-records.jsonl`: the 7 recorded lines.
