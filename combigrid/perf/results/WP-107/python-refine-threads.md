# WP-107 — refinement with a Python callable, 1 vs. 16 threads

Script: `python_refine_threads.py` (raw output: `python-refine-threads.txt`). d = 8 Gaussian of the
example, CC nodes, doubling growth, offset 1, root start, one `refine` call with `maxEvaluations =
40000`, `maxBulk = 16` (same MI set at any thread count); gain × cost composite (plain function:
`DimAdaptRefTGPointCountIndicator`; cached: `CachedSourceFunc` + `DimAdaptRefNewPointsIndicator`).
pysgpp build: `scons OPT=0 SG_PYTHON=1` (libraries unoptimized; the time is dominated by the
Python callable and the GIL). Median of 3 runs, boost off, `OMP_PROC_BIND=close OMP_PLACES=threads`.

| setup | MIs | requested points | Python calls | 1 thread | 16 threads | 16 t / 1 t |
|---|---|---|---|---|---|---|
| plain `SourceFunc` | 214 | 39 669 | 39 670 | 0.076 s (1.91 µs / call) | 0.726 s (18.3 µs / call) | 9.6x slower |
| `CachedSourceFunc` | 212 | 38 819 | 14 241 (37 %) | 0.089 s (6.26 µs / call) | 0.367 s (25.8 µs / call) | 4.1x slower |

- Python calls = requested points + 1 (the root, asked for again at the start) without a cache;
  with the cache 37 % of the requested points (WP-106: 33–57 % in C++).
- As for the operators (WP-34: 0.78 vs. 25.1 µs per call): every evaluation takes the GIL, so
  16 threads only add contention. Python users with cheap callables should run with
  `OMP_NUM_THREADS=1`; the cache halves the 16-thread penalty (fewer calls; hits take no GIL).
- No optimization in this WP (report only). Possible follow-up: a GIL-batching evaluation path for
  Python callables (one GIL acquisition per tensor grid / batch) — needs a vectorized SourceFunc
  interface (cf. R5 vector values).
