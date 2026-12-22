# WP-140: new reference cases — patches, verification, how to apply

20 new `perf_reference` cases (158 → 178). No library change, no tolerance change.

## Apply (owner)

From the repo root, in a terminal outside of Claude Code (the hook blocks protected files):

```bash
git apply --check combigrid/perf/results/WP-140/reference-cases.patch combigrid/perf/results/WP-140/reference-values.patch
git apply combigrid/perf/results/WP-140/reference-cases.patch    # perf_reference.cpp (protected), perf/README.md
git apply combigrid/perf/results/WP-140/reference-values.patch   # reference/reference.jsonl (protected): 20 appended lines
python3 combigrid/perf/scripts/perf.py verify                    # must list exactly these two files as modified:
                                                                 #   benchmarks/perf/perf_reference.cpp, perf/reference/reference.jsonl
python3 combigrid/perf/scripts/perf.py protect --authorized-by-owner
python3 combigrid/perf/scripts/perf.py verify                    # until the commit: only 'git: M .../reference.jsonl'
```

`verify` also reports uncommitted changes below `perf/reference/`: after the rehash this one line remains until the
commit, then `verify` passes.

Then, with the next normal build: `perf.py build normal` and `perf.py refcheck` → 175 OK, 3 WARN (the known
equi L5 / L6 `cos-shifted` cases), 0 FAIL at 1 and 16 threads.

`tolerances.json` stays as it is: the global policy fits, no overrides.

After applying, `refcheck --snapshot` of a snapshot made **before** the patch reports the 20 cases as FAIL "case
missing in new output" (its `perf_reference` does not know them). Use `--filter` or a fresh snapshot.

## Files

| File | Content |
|---|---|
| `reference-cases.patch` | new cases in `perf_reference.cpp`, coverage text in `perf/README.md` |
| `reference-values.patch` | the 20 recorded lines (HEAD f5bde0f8b, judged flags, 16 threads = 1 thread bitwise) |
| `refcheck-applied.txt` | `perf.py refcheck` in the main tree after the owner applied the patches (SCons build) |
| `refcheck.txt`, `refcheck-ce44ad9d9.txt` | `perf.py refcheck --reference <patched reference>` on HEAD / before the WP-139a fix |
| `oracles-new.txt`, `oracles-existing.txt` | deviations from the textbook operators and the 60-digit oracle |
| `sensitivity.txt` | smallest 1D error per inner-only node set that a case reports as WARN / FAIL |
| `variant-build.txt` | the same cases with libraries without FMA / AVX2 / FP contraction / Eigen / Armadillo |
| `new-records.jsonl` | the 20 recorded lines alone |
| `ct_oracle.py`, `compare_oracles.py`, `sensitivity.py`, `oracle.cpp`, `build.sh` | the tools |

## Reproduce

`build.sh SOURCE TREE SNAPSHOT_DIR OUTPUT` compiles the patched `perf_reference.cpp` or `oracle.cpp` against a snapshot.
Run the binaries with `LD_LIBRARY_PATH=<snapshot>/lib`: an `LD_LIBRARY_PATH` set in the shell profile overrides
the run path of the binary, which would silently test other libraries.
