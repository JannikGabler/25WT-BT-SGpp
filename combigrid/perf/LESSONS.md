# Lessons — combigrid development phase (formerly optimization phase)

Ideas tried and dropped (the relevant lines go into work-session prompts as context) and
measurement notes that are not in [README.md](README.md). Maintained by the master session; current state:
[STATUS.md](STATUS.md).

## Measurement notes

- **Typical user inputs as a behavior check** (WP-144): `results/WP-144/user-inputs/run.sh` runs 29,085 refinement calls (23 functions, 6 grids, all criteria) against an old and a new library in
  ≈ 30 s, `compare.py` lists changed calls and silent failures (tolerance reported, large error) → reuse it for every change of the ranking or the stopping rule. Build and run it without an
  exported `LD_LIBRARY_PATH` (it overrides the run path: one comparison was void).
- **First calibration of a session can be an outlier** (WP-129): micro 1.39 in both runs, then 0.995 / 1.003, cause unknown → repeat `perf.py calibrate` before
  any A/B; use only A/Bs made after a good one.
- **Moving a source file is a code change for LTO** (WP-129): another directory changes the partitions, a few functions get other sizes → measure the final state
  again (`dim_adapt_ref/engine` d10 1.030 without any change of its code).
- **Large gains of refinement micro cases at d100 can be allocator state** (WP-139d): a prototype's `closure_insert` 2.06x / `engine` 1.44x were 61k vs. 13k page
  faults → repeat with a fixed mmap threshold and compare instruction counts before believing them.
- **Renamed micro cases** (WP-139d): `tg/iterate_mutable` → `tg/iterate`, `sourcefunc/eval_normalized_in_place` → `sourcefunc/evaluate` (they measure something
  else now) → no A/B of these cases against snapshots older than WP-139d.
- **Sharing without a counter** (WP-139d): a `shared_ptr` made by the aliasing constructor from an empty owner has no control block, copies count nothing
  (16 t on one shared d100 instruction 2.0–2.2x); only for objects that are never destroyed.
- **Keep slow commands short** (owner 12-24, WP-139d): parallel test processes (`JOBS=12 results/WP-139c/ptest.sh 3`), short micro filters; no check is skipped.
- **Fast test runs** (WP-139c): `bash results/WP-139c/ptest.sh` (not executable) runs the suite in parallel processes with a passive wait policy: ≈ 20 s (normal) / 50 s (debug)
  instead of ≈ 6 min.
- **A `SG_PYTHON=1` build replaces `lib/` by one without FFT** (WP-139c) → rebuild (`perf.py build normal`) before running tests or benchmarks.
- **Snapshots older than 2064fe69c lack the 7 even-count reference cases** (WP-139c; 195 cases since) → `refcheck --snapshot` needs `--filter`.
- **`LD_LIBRARY_PATH=<repo>/lib` from the shell profile overrides a binary's run path** (WP-140): a snapshot binary run by hand silently tests the
  in-tree libraries → set it to the snapshot's `lib/` (`perf.py` does).
- **Snapshots older than WP-140 lack its 20 reference cases**: `refcheck --snapshot` reports them as FAIL "case missing" → use `--filter`. The same
  holds for snapshots older than 65490c4ab and the 14 cases of WP-139b2's reference patch (188 cases since; 0 WARN expected).
- **16-t micro sums with generations of L20 node lines are noise-dominated** (WP-139b2): 0.951x in one run, 0.96–0.98x with all CIs including 1 after 14
  rounds → repeat long-line cases separately.
- **The protection hook resolves relative paths against the session's directory** (WP-139b2; false positive for a scratch copy) → use absolute
  destination paths.
- **TSan reports false races on the operators** (does not see libgomp's barriers) (WP-139b2) → test the caches without OpenMP (`results/WP-139b2/tsan.sh`).
- **Reference cases for 1D rules / methods need small levels** (WP-140): refcheck compares errors, and at high levels the CT hides a wrong coarse-level
  rule (cc b2 quadrature: 3-node rule undetected at d2 L4, FAIL from 1e-4 relative at d3 L4). The textbook operators share the library's 1D
  weights and cannot see a wrong rule → independent 60-digit oracle `results/WP-140/ct_oracle.py` (any product integrand).
- **`steady_clock` costs ≈ 1.9 µs per read on this machine (HPET)** (WP-138): ad-hoc timers around short calls must subtract it.
- **Tiny SG calls at ≥ 2 t: many small allocations vs. base's aligned `operator new`** (WP-139b1, cause corrected by WP-141; explains WP-07's "two
  modes"): `posix_memalign(64)` gets slow (`_int_memalign`) from the 9th held chunk of a size class (≤ 24 B) / 5th (40–128 B) on, presumably because
  the remainders of the aligned carving fill glibc's lists (2.43 keeps 16 chunks per size, not 7; `tcache_count=64` no longer helps, 0.85–1.14x).
  Which binary is "slow" depends on allocation count and process state → judge tiny-call differences with allocation counts (`count.so`,
  `results/WP-139b1/proto/count_aligned_allocations.c`) before blaming the code. Data: `results/WP-141/proto/tcache_knee.txt`,
  `results/WP-139b1/proto/tiny_call_split.txt`, `results/WP-07/tiny-*.txt`.
- **Tiny SG `quadrature` / fresh-table calls at 2–4 t are bimodal** (WP-141): two threads meet at a weight-table row's mutex and sleep; the time follows
  the futex sleeps, not the code (`quad cc d2 L2` 0.71x in one series, 1.02x in another) → count context switches (`results/WP-141/proto/context-switches.txt`).
- **16-t micro runs need `OPENBLAS_NUM_THREADS=1`** (WP-07): without it calls of a few µs measured ≈ 2 ms (cf. WP-123).
- `micro/sol/interp_tg/cheb1` uses cached weights since WP-07: not comparable with older snapshots.
- **`micro/gen/mivec_dsg/cc/b1/d20/S10/n300` at 16 t** (WP-139b1): 1.03 → 1.63 ms reproducible in the micro process with generation code
  untouched, e2e generation of the same set neutral (1.69 → 1.72 ms) → process mode of the micro binary; check e2e before acting on it.
- **Allocator state of `refine/sg` d100** (WP-136; again WP-139b1: `…/s10/n2M` 0.94x, +5 MiB, heaptrack peak and allocation count identical): `refine/sg/cc-gauss/*/d100/root/*` moved 0.960–0.982 with peak +5–21 %
  without a cause in the code: one unchanged binary switches between 47 and 56 MiB when only the length of its command line
  changes. Judge d100 differences below ≈ 5 % also with `GLIBC_TUNABLES=glibc.malloc.mmap_threshold=131072`. Generation
  outliers at 16 t (mivec d20 0.40 → 69 ms) = OpenBLAS window: gone with `OPENBLAS_NUM_THREADS=1` (cf. WP-123).
- **RP-8 (12-18)**: (1) micro `gen/dsg/*` values depend on node lines retained from earlier cases in the same process
  (`gen/dsg/equi/b0/d3/L16` 0.172x rp-7 → rp-8, alone both 853–863 µs) → compare such cases alone; (2) since WP-109
  the DSG b1 `generation` metric reacts ±10 ms to the allocator state (glibc trim; d15 / d20 11.3 / 20.4 ms default vs.
  2.1 / ≈ 4.5 ms with trimming off); (3) the OpenBLAS spike moves between mivec d15 / d20 with the binary (all rounds of
  one snapshot) → mivec ratios between snapshots are unreliable (±0.08 s on suite sums); (4) warm refinement e2e numbers
  include 8–16 % page-fault cost from glibc returning memory between samples (benchmark structure, not a regression);
  cold (0 warm-up) runs isolate the in-run part (2–5 %).
- **Allocation order in refinement micro cases** (WP-109): refine / engine timings move ±10–25 % with the order and
  lifetime of large buffers (closure permute 8.8 MB at d100, engine state; glibc mmap threshold) without any change of the
  work → compare variants with the same lifetimes; WP-109's `dsg_refine*` A/B (A = subclass with the engine destroyed
  before the update) is 0.90–1.15x for that reason alone, not for the DSG code.
- **Placement via libm branch aliasing** (WP-94): `micro/interp/basis_values_sg/equi` 0.990 reproducibly with fewer
  instructions (−0.3…−0.7 %) but +45 % branch misses, all in libm `__ieee754_log_fma` with identical inputs → moved code
  aliases in the branch predictor; `perf record -e branch-misses` separates this from a codegen change in the WP's loops.
- **Team size and wait policy** (WP-128): a region with `num_threads(k)` below the team size makes libgomp end the
  surplus pool threads; the next full-team region recreates them (≈ +1 ms at 16 t, charged to whatever region follows:
  `sg d10 L5` generation 1338 vs. 219 µs). Short-region timings after such a region are distorted like the OpenBLAS
  window (WP-123); WP-121's "+1.2–2 ms (OpenBLAS window)" matches the team shrink. `OMP_WAIT_POLICY=passive` makes every
  extra region pay a wake-up (`refine/…/cc-cont/b1/d5` 0.968 passive vs. 1.000 default after WP-128's added regions) →
  for gate / region-count changes report both policies.

- **Refinement A/Bs at 16 threads** (WP-108): libgomp's default spin-waiting after parallel batches slows the serial
  engine code on the SMT sibling → scalar dar pipelines 0.991x default vs. 0.998x with `OMP_WAIT_POLICY=passive`; small
  refinement differences need both, or callgrind instruction counts (`results/WP-108/scalar-overhead-analysis.md`).
  Since WP-95 the judged groups `refine/` and `refine/ expensive` sit in the e2e harness (`ab e2e --filter '^refine/'`;
  report line shows `OMP_WAIT_POLICY`): for differences below ≈ 2 % add an `OMP_WAIT_POLICY=passive` run.
  `results/WP-108/tools/ab_dar.py` is obsolete for judged A/Bs (`perf_dimension_adaptive_refinement` stays a feature
  benchmark outside the snapshots).

- **Per-run `NodeStorage` reset** (WP-95): `perf_e2e` clears the global storage before every warm-up / sample (outside
  the timed region) → generation is cold in every sample; history break +10 µs median per case, max +0.47 ms
  (`quad/sg/cc-uq/b0/d2/L20`). WP-95's `perf_e2e` edit moved the `uq` integrand: `cc-uq` quad cases 0.987–0.996 in a
  hybrid (same libraries, other binary) → cross-snapshot ratios spanning WP-95 carry ≈ ±1 % on `uq` cases.
  `mivec/sg/cc-exp/b1/d15|d20`: 60–110 ms generation spikes in the first sample of ≈ 1 in 3 processes (with and without
  the reset; bimodal, see WP-123) → single-round `mivec` d15 / d20 ratios are unreliable.

- **TG-index-based micro cases** (WP-117): `micro/dsg/sub_tries`, `dsg/process_delta_tgs`, `dsg/row_loop` pick every k-th TG
  by storage index → any change of the TG order makes them process other TGs (WP-117 A/B −15…+10 % meaningless); compare
  them across an order change only after they select TGs by MI (hygiene W). `floats.nodeChecksum` in `perf_reference` sums
  nodes in TG order (≤ 5e-15 rel. moves on order changes, not a result change).

- **Machine / noise**: a reboot re-enables boost (up to 1.6x throttling; `envcheck` fails → ask the
  owner). Full e2e A/B ≈ 25–30 min since WP-76 (`expensive/` 5 rounds ≈ 7 min). Sanitizer / heap-profiler runs: `systemd-run --user --scope -p
  MemoryMax=8G`. OpenBLAS pool +63…+130 ms on the first operator call (not in `total`). Hot loops
  shift ±3–4 % with unrelated changes (op-cache misses; check before attributing); LTO may
  recompile unchanged code; generation ±20 ms page-fault noise. Clocksource HPET (TSC marked
  unstable): `steady_clock::now()` 1.9 µs, `rdtscp` 37 ns. interplin d8 at 16 t is bimodal in an
  identical binary (1.19–1.23 / 1.30–1.37 s per round) → A/A before trusting single d8 rounds.
  Benchmark-binary placement (RP-4): edits of the protected `perf_e2e.cpp` move the integrands →
  ±2–6 % on `exp` cases across snapshots (not pinned, WP-53 dropped) → check with a hybrid snapshot
  (same libraries, other `perf_e2e`; RP-4 `rp-4-binWP45`). WP-76's `perf_e2e.cpp` edit: cross-snapshot
  ratios spanning it carry ≈ 0.30 s / ±4–8 % on dsg / sg equi b0 and mivec d5 (reference:
  `results/WP-76/e2e-aa-old.md`). A WP that renames exported symbols (WP-88) cannot be checked with a hybrid
  snapshot (the renamed symbols do not link across snapshots) → compare instruction counts and op-cache
  misses instead (`results/WP-88/placement-check.md`: dsg equi d5 L12 0.996x, same instructions, op-cache
  misses ×1.96).
- **Load-balance model** (RP-6, `results/RP-6/schedule_sim.py`): makespan with cost of a TG = its
  points reproduces `expensive/mivec/sg` c100us exactly (dynamic / guided); WP-77 confirmed it
  (largest-first predicted 1.56, measured 1.564 s). SG `interpolateLinear` has uniform per-TG cost (2^d
  corners) → no size-based order there. Since WP-77 every TG loop runs largest-first with
  `schedule(dynamic)`; SG interplin is dynamic in index order (static kept each thread's TG rows in L2:
  d2 L16 −4 %, 1-t calls of 1–90 µs −2–4 %; owner accepted for `-ramp` 1.18x). Grid generation pays the
  order: DSG d20 L6 +2.1 ms (1 t), +8 B per TG.
- **Concurrent cache misses** (WP-77): two threads missing the same key both evaluate it; with the
  largest-first order the largest, overlapping TGs run concurrently → cached SG quad d10 L4 c100us 97–98 k
  instead of 90.56 k evaluations (0.927x) → WP-87 (optional).
- **Thread-count (in)dependence of results**: since WP-48 **every operator** is bitwise thread-count
  and run-to-run independent (TG-indexed per-TG values + serial compensated combination in TG order:
  SG quad / mivec WP-61; DSG quad, SG interp / interplin WP-48; DSG interpolations WP-45 / WP-49;
  `perf_reference` 0 of 146 cases vary at 1/2/3/16 t, `results/WP-48/reference_bits.txt`) → the e2e
  "result sanity" line is evidence of a change for all operators, and a TG reordering must be
  bitwise neutral (test `thread_count_independent_operators`). Before WP-48: 53 of 146 varied.
- **Micro at 16 t**: µs-long calls measure as ms with CIs up to 5x (wake-up artifacts of the micro
  harness; WP-48 `micro-t16.md`) → judge small calls with 1-t micro + e2e only.
- **Cross-call cache in e2e**: the pipelines build a new grid per run → the cache never hits in the
  judged suite; repeated-call gains need dedicated benchmarks (WP-73 / WP-82).
- **Stale snapshots**: `WP-NN-before/after` of an earlier attempt may already exist (WP-89 found ones from
  rev 765738082) → check the snapshot's rev before reusing it; replace with `--force`.
- **Retention vs. e2e samples** (WP-90): the e2e harness re-creates the grid per sample in one process →
  with a retaining `NodeStorage` (WP-91 / 92) later samples find small lines (≤ 4096 nodes) retained →
  generation slightly optimistic (< 0.1 ms today; more for future expensive / retained families). Fix +
  refinement cases: WP-95 (owner 11-28: after the refinement); until then note it when generation matters.
  WP-92: visible in the 1-t micro `gen/*` numbers (repeated constructions in one process).
- **Bimodal row-loop micro** (WP-92): `micro/dsg/row_loop/equi/b0/d10/L7/s256` switches within a process
  between ≈ 124 and ≈ 200 ms per sample (IPC 3.3 vs. 1.8, op-cache misses 1–2 vs. ≈ 5 / kI; code placement);
  a build may land in the slow mode more often → judge it over many processes / rounds, not one run.
  WP-100: the bimodality belongs to the offset-30 placement (with `endbr64`) → judge `micro/dsg/row_loop` b0 over
  ≥ 10 processes, or by e2e.
- **Integrand-specific placement** (WP-92): `quad/sg/cc-uq/b0/d2/L20` operator 0.933 with an unchanged
  operator path (same points, weights, order, integrand code), not reproducible with `exp` → investigated
  in WP-96 → WP-100: not the LTO mechanism (`sumOverRows` identical, same offset, not `.lto_priv`); at 1 t the
  operator is identical (2720 ms), at 16 t the after build has −5 % cycles but more wall time → idle time / critical
  path, not slower code; no generic fix (follow-up if wanted: per-thread TG timelines). Treat ±4 % on this case's
  operator as layout / scheduling noise. WP-92's interplin/dsg b1 d2 +0.9 MiB = malloc arenas (`MALLOC_ARENA_MAX=1`
  equal); HEAD is lower anyway (WP-99).
- **LTO partition placement** (WP-99): `forEachGPWithGlobalWeight` in another LTO partition than its caller →
  `….lto_priv.0` + `endbr64` (4 B) → loop padding differs → hot loops 16 B away: all `quad/dsg/` 0.964–0.977
  with identical instructions (3.414e11), cycles +4 %, op-cache misses 99.6 → 167 M. Partitioning follows the
  whole library's code size → flips with unrelated changes. Check `nm` / `objdump` (`.lto_priv`, `endbr64`,
  loop address) before attributing a `quad/dsg/` shift; fix options → WP-100.
  WP-93: second instance — row-loop body byte-identical, moved +0x3c0 (both addresses 64 B aligned), op-cache
  misses +10–30 %, micro `dsg/row_loop` b0 0.85–0.96 while e2e `quad/dsg/` stayed 1.000–1.002 → function
  alignment alone does not pin the inner loop's placement; the micro reacts more strongly than e2e.
  WP-100 (findings kept, no pin adopted): row loop byte-identical apart from the entry `endbr64`; with it the hot inner
  loop sits at offset 30 mod 64 (+0x91e), without at 14 (+0x90e); `endbr64` iff LTO promotes the function (`.lto_priv`).
  Offset 30 is 1.01–1.04x faster on all `quad/dsg/` (16 t) but makes the 1-t micro bimodal; offset 14 runs the micro
  at ≈ 129 ms in every process → no placement is fast for both; e2e ranks. Flips are rarer than 4 KiB drifts (neutral
  on e2e): three dead-code perturbations (0.4 / 3.4 / 9.8 KB) never flipped it, only the WP-99 commit pair did.
  Check tool: `results/WP-100/placement.py` (also for a new hot `noinline` local function); variant builds of a
  commit / patch / flag set: `results/WP-100/variant.py`. `sumOverRows` is exported → always `endbr64`, stable.
  RP-7: HEAD (since before WP-95) sits at offset 14 again → all 7 large `quad/dsg/` cases 0.969–0.988x vs. rp-6 (+0.42 s,
  identical instructions, op-cache misses ×1.24–1.46) → run `placement.py` before attributing any `quad/dsg/` shift;
  pin revived inside WP-44 (owner 2026-12-15). **WP-44 (accepted 2026-12-16)**: `[[gnu::used]]` adopted (pin −0.49 s);
  with Part 2 the inner loop sits at offset 39 (fast), robust vs. 0.4 / 9.8 KB dead-code perturbations; WP-100's 1-t
  micro bimodality did not occur in 20 processes. Other hot *local* functions flip their entry `endbr64` between rp-6 and
  rp-7 too (`lin_interpolation::sumOverRows<ScalarValues>`, 8.4 % of interplin profiles, Y → n;
  `ProjectedSubTrieBuilder::build` n → Y) → check them with `results/WP-44/hot_symbols.py` before attributing an
  interplin / DSG-builder shift (owner 12-16: no pin WP, note only).
- **Refinement profiles at 16 t** (RP-7): 67–81 % libgomp (spinning pool threads hide the serial engine) → profile the
  engine / bookkeeping at 1 t; the 16-t serial engine is also slower than at 1 / 4 t (spin-wait), check with
  `OMP_WAIT_POLICY=passive`.
- **`micro/dim_adapt_ref/engine/…/d100` is binary-sensitive** (RP-7): 1.21x between two `perf_micro` binaries with the
  same library (vs. `WP-127-before` 0.994x) → compare it only within one benchmark binary (same `perf_micro` build).
- **CC weights and TU moves** (WP-84): moving the FFT call into another TU changed GCC's FMA contraction
  (`-ffp-contract=fast`) → CC / Fejér-2 weights 1 ulp apart at 18 of n ≤ 300 (n − 1 with factors 3 / 5, radix-3 / 5
  butterflies; doubling sizes unaffected); the final `tools::fourier` split restored the bits. Check weights bitwise
  over n ≤ 300 + 2^k ± 1 after moving FFT / weight code. Small closed-CC micro cases (`cc_weights/n33`,
  `inner_weights/cc/n31`) shift ±2–6 % (20–60 ns) with such moves (one non-inlined call, placement).
  WP-104: even changes in **unrelated** code (grid classes) can move LTO partitions so that `forwardRealDFT` / kissfft
  get other FMA contractions (7 → 1) → CC weights n ≥ 257: 0.2 % of the values ≤ 1.9e-13 relative off, 1 reference case
  1 ulp (`quad/dsg/cc/b0/d2/L10/uq-unit`). Diagnose a lone CC reference change with `results/WP-104/tools/ccw.cpp`
  (weight hash before / after) before suspecting the WP's code. Pinning options: Numerics backlog B.
  WP-125: again — an intermediate build moved 9 CC quadrature reference values by 1–4 ulp with `genWeightsInplace` /
  `forwardRealDFT` untouched; the final build was bitwise again. A refcheck diff can come from untouched code.
- **Lambdas around hot loops** (WP-85): putting a hot loop's caller into a lambda (e.g. `ParallelExceptionCapture::run`)
  can change GCC's inlining (DSG interplin `evaluateBlock` out of line, +8 % instructions) and FMA contraction (forced
  inlining: 17 reference values 1 ulp off) → keep the body a named function, compare `perf_reference` bitwise. SG
  `interp/sg/cc` d5–d10 moved 0.980–0.987 with identical instructions (±0.02 %): `sumOverRows` %64 offset 8 → 56
  (placement; ≈ 90 % of cycles in the integrand) — the SG global-interpolation loop is placement-sensitive too.
- WP-105 (12-09): serial code right after an OpenMP region runs 1.05–1.2x slower while libgomp workers spin-wait
  (gone with `OMP_WAIT_POLICY=passive`; not placement). Micro cases that allocate tens of MB per call depend on allocator
  state: refine d = 100 46 ms alone in a process, 62–66 ms after other cases (~220 vs. ~5 400 page faults per call, memory
  glibc returned to the OS) → run such cases in their own process or report both.
- WP-118 (12-09): allocator first-touch dominates single-process timings of large vectors: production d50 refine engine
  35.9 (glibc default) vs. 23.2 ms (`GLIBC_TUNABLES` trim / mmap thresholds raised), reconstruction d100 26.3 vs. 6.4 ms;
  a d100 prototype case was bimodal (46 / 60 ms) from page faults. Report default (= what users get) **and** tuned (=
  algorithm) for allocation-heavy refinement / generation micro cases; one case per process.
- WP-119 (12-09): ad-hoc check programs over refinement results must be bounded (`maxLevel`) and run under
  `systemd-run --user --scope -p MemoryMax=…` (an unbounded one crashed the 12 GB laptop); 2-s micro A/Bs need WARN
  retries under VS Code load. Line-count estimates for general types: ≈ 50 % of their lines are docs.
- WP-120 (12-10): **OpenBLAS busy-wait window hits OpenMP regions that follow an operator call** (RP-3 effect, now in
  judged numbers): short `mivec/sg/cc-exp/b1` d15 / d20 processes 5–11x slower (19.8 → 102 ms, 2.2 → 17.4 ms) in 5 of 8
  processes when generation's regions fall into the window (barrier wake-ups once per 4-ms tick); `OMP_WAIT_POLICY=active`
  does not help, `OPENBLAS_NUM_THREADS=1` makes them neutral (`results/WP-120/e2e-mivec-openblas1.md`); `computeCTCoeffs`'
  regions escaped it (reason open → WP-123). 16-t generation timings ≤ 1.1 ms swing 0.25–15x from it → until WP-123: check such
  changes with an `OPENBLAS_NUM_THREADS=1` run before attributing them. glibc mmap-threshold bimodality at d100 refine / engine micro
  cases: even the length of the `--filter` string flips which snapshot is slow (`results/WP-120/d100-allocator-bimodality.txt`)
  → judge them tuned, report default as a side number.
- WP-121 (12-12): **placement shift without code change**: the untouched DSG quadrature operator measured 0.962–0.981x e2e
  (b0 d3–d10, b1 d15 / d20) with equal instruction count (`perf stat` d5 L12 1 t: 159.84 G ±0.01 %, cycles +1.5 %, branch /
  i-cache misses equal); a pre-review build of the same code was 0.997–1.000x → check `perf stat` instructions before
  attributing an operator change to a WP that did not touch it. Test-suite wall times after WP-121: debug ≈ 177 s, normal
  ≈ 48 s (one time-seeded draw of `Sub_Trie_Of_Delta_Tensor_Grids_High_Dimensions` varies by ≈ 8 s in debug).
- WP-126 (12-12): **false sharing of small per-partition results**: per-partition maxima (60-byte rows) side by side in one
  array made the closure's 16-thread maxima pass 3x slower (profile 17.6 % vs. 5.7 %; `gen/dsg/equi/b1/d15/L7` 0.765x) →
  private per-thread copies (array-section reduction) or pad to cache lines. An extra per-element array costs one more
  cycle walk per permutation unless it rides in the same walk (multi-array `permuteRows`).
- WP-122 (12-13): **a long-lived array changes later allocations' cost**: keeping one n-entry array per grid made the
  following large allocations of 16-t DSG generation fault in fresh pages (+2–3 ms, 0.76–0.81x); freeing it after use
  (diagnostic v7) restored 1.00x. Judge new per-grid arrays by e2e generation at 16 t, not only by 1-t micro cases.
- WP-127 (12-15): **micro A/Bs and the foreign-load WARN**: with 1-s rounds a single blip (midnight logrotate, one round
  at 2.1–2.5 %) trips the 2 % WARN → repeat the affected micro A/B (repeats were consistent within ±2 %); avoid runs
  around midnight. Tooling change (two flagged rounds / longer window) is an open owner question.
- WP-07 (12-19): **lookup cost of shared caches** (stand-alone model + one micro run, no A/B; `results/WP-07/lookup-cost.md`):
  locked map +20–60 ns per lookup at 1 t, 2.5–7.9 µs at 16 t with all threads on one entry; `call_once` ≈ +5–15 ns, atomic
  pointer ≈ 0; `NodeStorage::getLines` hit 98 (unit) – 252 ns (unit / shifted) per key.
- WP-110 (12-25): `textbookInterpolate` underflows for lines of ≥ 1025 nodes (owner: no issue, it is code to read) → not an oracle there; non-nested d = 3
  oracles by differences of interpolants are too slow for the test suite.

## Test reliability (resolved by WP-35, 2026-11-26)

- No known flaky test since WP-35: any failure is real. (WP-139d found and fixed one: `barycentric_formula/trivial_cases`,
  relative tolerance 1e-14 on a value that may be close to 0, 3 % of the clock seeds.) Former flakes (history): near-zero relative
  tolerances of cancelling integrals (`equidistant_nodes/sin_func_random_cube_3D`, `*/linear_func_unit_cube_1D`;
  1.0 % of seeds) → magnitude-scaled checks |Q − I| ≤ relTol · ∫|f|; FMA-dependent cache spill →
  count-based small memory; timing-dependent adaptive cold start → 1-thread first call + probes;
  FFT-backend-specific `grid_storage_pinning` hashes → golden values with tolerance.
- Replay a clock seed with the `LD_PRELOAD` shim `results/WP-35/tools/shim/fake_time.c`
  (`FAKE_TIME=<seed>`); sweep seeds with `results/WP-35/tools/fuzz.sh`.
- No test stores bit patterns (owner 2026-11-25): golden values pass changes below 1e-12 (1 + |g|)
  unnoticed → a WP claiming "bitwise unchanged" diffs the `perf_reference` output of its snapshots
  (1 and 16 t; README Pitfalls).
- A tests-only change can still move LTO inlining budgets (WP-35 follow-up: combigrid `.text` −2.8 kB,
  e2e 1.000x) → compare library hashes before skipping A/B benchmarks.

## Dropped earlier

(`WP-NN <idea> (<context>): <numbers>, <why>`; details in the summaries.) Decision context, not
prohibitions: each line holds for the code, case and measurement it came from. Sessions read the
summary before letting a line shape a design, and retry or adapt an idea when the reason does not apply.
- **Methodology** (README.md): profiles via `perf script -F ip,sym,symoff,dso -G` + `addr2line -a
  -i` (`results/RP-3/profile_split.py`), not callchains / `--sort symoff`; libgomp / OpenBLAS shares
  of ms-long processes = pool spin-up. TySan: > 12 GB, false positives → `-Wstrict-aliasing`.
- WP-01 rows always along dimension 0 (b1 47.2 vs. 27.9 ns/point); helpers reading scratch per row
  (2–9 % slower) → copy into locals.
- WP-02 plain-double projected coefficients (round-off 9x); global-width 24 B slots (RSS 36.5 → 65
  MiB); builder without hidden visibility (0.973–0.987); unaligned row loop (0.972x); linear child
  scan instead of `lower_bound` (0.948).
- WP-03 Pareto maxima as closure generators (slower d5–d20); exact sizing (count + `reserve`).
- WP-04 DSG b0 row loop blocks + single-pass block weights + `unroll 1`: quad/dsg 1.047x, rejected
  (complexity / pragmas). Blocks alone ±0, `novector` worse, i0-outer +3; `TrieNode` 16 B 0.982x.
- WP-17 batched evaluation (evaluator objects, blocks ≤ 256 points): 0.960x, NO-GAIN. Loop fission
  loses the overlap of the latency-bound integrand with the row work; removable per-point overhead
  ≈ 5–8 instr → no WP ranks on dispatch. Block caps 16 / 64, partial sums, `unroll 1`, explicit
  `std::fma` in `addScaled` also lost.
- WP-23 dropping base's `operator new` before aligning per-thread data (0.982x, interplin d8 +20–45 %
  false sharing).
- WP-24 one path scalar = m = 1 (SG 1.28–1.48x slower); compile-time m (≤ 5 %); row buffers / per-row
  batches (1.14–1.75x slower at m = 1); interp m-innermost (27 ulp) → innerk.
- WP-25 run-time policy branch in `evaluate` (0.987x); per-evaluation bypass flag (0.69–0.97x);
  per-thread tables (hit rate 0.47 vs. 0.82); quantized keys; dict in the Python callable;
  compile-time policies; arena chunks 4096 (→ 128).
- WP-26 shard counters after the index (16 t 1.12–1.30x slower); rounded keys (nondeterministic) → bitwise.
- WP-27 out-of-line adaptive hit path (+17 ns); window hit rate in the cold start → bound h = 1 then
  marginal rate after 2^16 lookups; memory hit rate in TemporaryStorage → file rule only; callable
  swap at the hook (races) → mode word; `atomic_thread_fence` in the seqlock (TSan) → release / acquire.
- WP-28 `MDB_WRITEMAP` (slower, sparse preallocation); pending lookup / spill inline (inserts 2.6–4.8 %
  slower) → out of line + `[[unlikely]]`; fsync in the destructor (cold runs 1.3–5x slower).
- WP-29b `updateCoeffSums` out-of-line (e2e 0.992x) → header-inline. WP-29c `std::vector` for the innerk
  factors per 1D interpolation call inside `OptBarycentricFormula` (hot path; malloc 10 %
  of the time, cc d2 m1 0.74x) → stack blocks (once per operator call is negligible, WP-48); pointer-based ops / non-inlined templates (0.972,
  0.992x); `aligned(64)` on both collapse templates (op-cache misses 6x).
- WP-36 hashed cache for reuse in interp / interplin: 0.41–0.94x (lookup > integrand) → index-based reuse only.
- WP-47 DSG lin. interpolation: serial path inside `omp parallel if(false)` (d2 12.1 vs. 8.8 µs) →
  bypass regions below a work gate (256 corner visits; 4096 too high); branchless lower bound →
  `std::lower_bound` + galloping; claim variant (CAS per slot; slower at 1 and 16 t); per-thread mark
  bitsets (slower); evaluating all slots (non-corner evaluations are observable).
- WP-06 SG global interpolation as nested collapse with premapped nodes (WP-36 "sol"): cc 5–10 %,
  cheb1 2x slower than basis values + quadrature row loop.
- WP-45 DSG global interpolation: per-TG gather 2.0–7.2x slower than global weights; unordered
  reduction over delta TGs (thread-count dependent) → ordered sums; gate 512 → 128; serial basis
  values (≤ 55 % of an equi call) → in-region pass.
- WP-18 storage: SG interpolation in domain coordinates without a unit table (other corners on
  shifted domains); flat node buffer (serial zero fill, d2 L20 27 → 81 ms) → per-row `DataVector`s;
  view holding `const NodeTable*` → raw row pointers; lin-interp views by value (+15 % at d2) →
  const&; DSG kernel reading all nodes from the table (row_loop b0 d7 0.75) → copy the row dim only.
- WP-62 (adaptive defaults): GG safeguard w = 0.999 (4–6x the evaluations on the interaction case);
  fixed bulk batches without threshold (up to 7.6x at small budgets); per-step rebuild of
  `SparseGrid` (73.7 ms at d100) / public-API loop (147–369 µs per index); `CachedSourceFunc` as
  the driver's value store (+170–480 ns per point vs. 9–73 ns); prediction geo-mean / max / min
  identical → one variant.
- WP-49 DSG lin. interp.: pull formulation (per-id weight lists; d10 86.8 vs. 88.2 ms push, d2 9.46 µs;
  no gain, needs per-id lists) → push; register accumulation of the two bracketing ids (d5 731 vs.
  709 µs, d10 91.9 vs. 88.2 ms; loop is instruction-bound, not chain-bound).
- WP-76 judged expensive cases: integrands `uq` (b1: reference errors 0.7–1.0, refcheck insensitive)
  and `cosProd` (≈ 0 at d7–d10 on the shifted domain, 230 ns itself) → `exp`; global-interp reference
  at d10 L2 (abs. error 4e-2 on ≈ 1e-4) → d5 L4; shared atomic evaluation counter in timed runs
  (+30 % at c1us × 16 t) → counts only in the reference suite.
- SG operators: deduplicated evaluations / caching by default (WP-76: quad/sg d10 L4 c100us 1.535 vs.
  DSG 0.571 s): owner 11-17 — SG operators keep the standard CT; use the DSG variants.
- WP-73 cache synchronization (owner 11-18: variant (a), mutex + scan + `shared_ptr`): (b)
  unsynchronized (6 vs. 25 ns per lookup, drops shared first calls), (c) raw pointers (clear / view
  only without concurrent calls), (a-snap) `atomic<shared_ptr>` snapshot (8924 ns at 16 t nonstop);
  no difference on real calls. (a-rw) `shared_mutex` only if call rates ever matter.
- RP-6 (model) plain `guided` → `dynamic` on the SG global-interpolation TG loop: predicted to lose
  (d10 L2 0.934 → 0.830, d2 0.595 → 0.706 efficiency) → largest-first order instead (WP-77).
  interp/sg per-call basis-value table: ≤ 0.07 % at d ≥ 5 (≤ 0.001 s) → no WP.
- WP-79 textbook Lagrange product with numerator / denominator formed on distances × 4: 1D CC / cheb1
  sound up to level 9 instead of 8 (level ≥ 10 NaN), dropped (owner: readability over range; plain
  product ≤ 1e-14 up to level 8, documented). `{1, 0}` weights for a degenerate linear cell → `{0.5,
  0.5}` as `interpolateLinear` (same results, also for inf values).
- WP-83 Bluestein FFT for the cheb1 / Fejér-1 rule with one `Eigen::FFT` object per transform + `fft.inv`
  (3 twiddle tables per row): 1.08–1.28x slower than one plan with forward transforms only (inverse
  by conjugation); cheb1 SG d2 L16 operator 161.7 vs. 157.6 ms. Enabling cheb1 quadrature in the
  cached-source-function tests: their `withQuadrature` flag also builds a DSG, which cheb1 (not nested)
  cannot have → keep cheb1 without quadrature there.
- WP-61 SG quadrature combination: plain loop in TG order (round-off up to 1.9e-8, 20x the old 16-way
  split, up to 300x the discretization error; 84 µs at nTG 54k), pairwise (9.6e-11) → Neumaier + exact
  product errors (≈ 0, 119 µs at nTG 54k; owner 11-23). Out-of-line non-template v1 (same bits / cost)
  → header-only templates. Rework review: `FlatNestedVec` capacity / `std::array` shape constructors
  hijack braced lists (`FlatNestedVec<int, 1>({5})` → size 0, `<int, 2>({{5}})` ambiguous) →
  `FlatNestedVec(n1, …, nD)` + `reserve()`; `std::span<const T>` parameters in the sum templates (no
  deduction from `std::vector` / non-const spans) → deduced contiguous ranges, `<OType>` explicit.
- RP-4 `[[gnu::aligned(64)]]` on `weighted_sum::sumOverRows`: 0.994x → the WP-52 −1 % is not
  recoverable this way.
- WP-48 thread-local per-call TG value buffer for the SG interpolations (`misc::TensorGridValueBuffer`,
  ≈ 60 lines + test): vs. a plain per-call `std::vector` micro 1.000x, e2e 0.999x (memory 0.996) → the
  few-KiB malloc is negligible next to the per-thread scratches; plain vector as SG quadrature.
- WP-48 small-call gate for SG `interpolateLinear` (serial below a corner-visit gate / thread cap):
  interplin/sg d2 L16 p16384 full team 95–107 ms, serial 194–196, cap 8 t 98–99, 4 t 129–130, 2 t
  172–173 ms. `schedule(static)` keeps each thread's TGs (2^16-node rows) in its L2 across calls;
  one thread misses cache (12 vs. 5.8 µs per call). Serial pays only for tiny grids (not in the suite);
  a corner-count gate also ignores the source-function cost → no gate (SG interp neither).
- WP-77 largest-first TG order without a floor (all TGs sorted; full suite, quad/dsg b1 d15 / d20 with
  many tiny delta TGs): suite −365 ms vs. −422 ms with the floor on the same filter; b1 d20 L6 operator
  0.981, d15 L7 0.991 (lost locality) → TGs below total/4096 points keep index order (≥ 99.8 % of the
  modelled efficiency).
- WP-77 split of TGs above the balanced share into row ranges (on top of the largest-first order;
  modelled with `results/WP-77/split_sim.py`, not built): only `expensive/mivec/sg` d15 S6 c100us (≈ −0.65 s
  each, −1.2 s) and mivec/sg d15 S10 (≈ −7 ms) stay above the bound; d2 L20 / interp d2 lose to hand-out
  granularity, not to a large TG. Cost: row-range entry into `sumOverRows`, per-call task list, partial
  buffers (scalar + vector), sub-row splitting for row dims with few rows, round-off change → dropped by
  the owner (11-25): DSG already reaches the bound there (0.552 vs. SG 1.564 s).
- WP-35 adaptive concurrent cold start with `cheapFunc` + only a `BOOST_REQUIRE` (test
  `concurrent_operator_calls_on_one_function`): hit cost under 16-t contention 110–300 ns vs. `cheapFunc`
  48–90 ns against the rule c_f < 0.8 E → still timing-dependent; replaced by a 1-thread first call + probes.
- WP-35 contraction-proof (`constexpr`) shifted domains in the pinning / cache tests: not needed (d ≤ 3
  products exact; cache tests no longer depend on point bits).
- WP-90 `NodeStorage` prototype v1 (16-t stress with concurrent `clear()`): the generation of a domain line
  re-queried the storage for its unit line → two threads waited inside their own generation for each
  other's lines (hang at 5 % CPU); fixed by the rule "generation never queries the storage or waits; wait
  only after the own lines" (domain lines from phase-1 handles) + `clear()` keeping in-use entries findable
  (v2: 50 / 50 + TSan clean). The rule is part of the design.
- WP-90 design options rejected by the owner in-session (`NodeStorage`): delta lines keyed by level (keys stay
  level-free); delta lines derived generically by set difference (2× generation for delta lines);
  `TensorGrid` unchanged or with custom nodes; `shared_ptr<NodeStorage>` per grid; domain lines under the
  retention formula (unbounded key space).
- WP-91 block-major delta-node loop (`NodeFamily` delta generators, blocks outer, r − 1 positions inner;
  `micro/gen/dsg/equi/b0/d3/L16`): 0.855, inner trip count 1 for doubling, not vectorized → offset-major loop.
- WP-91 `size_t` counters for the node values (span generators, equi / CC): `gen/sg/cc/b0/d2/L20` 0.989 → 0.999
  but the equi loops lost vectorization (AVX2: no packed 64-bit int → double) → 32-bit node numbers, 64-bit
  output index. Remaining `gen/dsg/equi/b0/d3/L16` 0.980 (−36 µs, strided stores of the offset-major loop): a
  stride-1 version would recover it but is a separate fast path (owner prefers one generic path) → not done.
- WP-99 scratch node arrays as `std::vector<std::span<const double>>` instead of raw pointers (owner's request;
  per-thread weighted-sum / interp scratch, `results/WP-99/scratch-spans/`): bitwise identical, e2e 0.997x
  (high-d b0 quadratures 0.987–0.993, DSG b1 1.011–1.015), micro `dsg/row_loop` b1 d20 0.867 (placement-
  dominated); the row-loop function retired +12 % instructions (16 B stride + 64-bit count in the per-row
  odometer) → reverted at the owner's decision, raw pointers kept with one-line notes.
- WP-101 updating the WP-62 prototypes (`results/WP-62/proto/`, scratch copy): renames + `getQuadRule(n, boundary)`
  suffice to compile (not linked / run); not kept — the prompt kept the prototypes unchanged; re-running their timings
  would include later library changes.
- WP-100 stable placement of the DSG row loop `forEachGPWithGlobalWeight` (LTO `.lto_priv` / `endbr64` flip, `quad/dsg/`
  ±3 %; e2e cross-section + `^quad/dsg/` 5 rounds, `results/WP-100/`): source pin `[[gnu::used]]` (always `endbr64`,
  offset 30) 1.012–1.037x on `quad/dsg/` (−447 ms), bitwise, robust vs. the WP-99 pair, micro row_loop b0 d10 0.729
  (bimodal) — not adopted: owner 12-02 kept the code unchanged (findings only); revivable if placement noise hampers a
  DSG WP. **Revived 2026-12-15** (RP-7: HEAD at the slow offset, +0.42 s) → folded into WP-44, **adopted** there
  (accepted 2026-12-16). `[[gnu::nocf_check]]` (never `endbr64`) pins today's code, 1.000x — not adopted (same decision).
- WP-100 alternatives (same context, vs. default): asm `.p2align 5` before the loop 1.024x (nops per row, asm in source,
  micro 0.916); `-flto-partition=one` 0.992x, full build +70 %, incremental 15 → 40 s; `--param=lto-partitions=8` does
  not pin (old commit still flips); `-flto-partition=1to1` 1.023x but 3 SG quad 0.981–0.986; `-falign-loops=32` 1.023x,
  pins mod 32 only, pads every loop (GCC does not align this loop head); `-fcf-protection=none` 1.004x, drops CET;
  `[[gnu::cf_check]]` has no effect on local functions. Flags = owner decision, none adopted.
- WP-84 equi inner-only weights as fill + per-panel `+=` accumulation + scaling pass (3 passes; micro
  `quadrule/inner_weights/equi`, 1 t): n1023 158 → 617 ns, n131071 30.9 → 100.6 µs (0.26x / 0.31x vs. the old one-pass
  rule) — replaced by one vectorizable pass of the composite integer pattern + ≤ 6 integer fix-ups (1.10x / 1.25x, same bits).
- WP-85 DSG linear-interpolation chunk body as a lambda inside `ParallelExceptionCapture::run` (v1; micro + per-call
  instruction counts, d2 L16): GCC 15 kept `evaluateBlock` out of line → 49.4k → 53.5k instructions (scalar), 94k → 99.5k
  (m4), micro `interplin/dsg_vec` d2 L16 m4 0.959 — replaced by a named `evaluateChunk` called inside `run` (≤ before).
- WP-85 value type built once per thread outside the chunk loop (v2, same context): no change (99.5k instructions).
- WP-85 `[[gnu::always_inline]]` on `evaluateBlock` (v3, same context): −2 % instructions, but 17 `interplin/dsg`
  reference values 1 ulp off (FMA contraction of `acc += w * v` in the new inlining context) — dropped for bitwise equality.
- WP-103 refinement-state reconstruction by d forward lookups per MI (400-byte copy each) + re-run coefficient walk (prototype,
  synthetic GG set d = 100 / 22k MIs, DSG): 100 ms → replaced by "mark every backward neighbour" (O(nnz) lookups) 11.3 ms.
- WP-104 design v1 = WP-103 §4.1 (non-virtual protected base `assignTensorGrids(mis, bool deltaNodes)` shared with the base
  constructor, strong exception guarantee; judged `mivec/` + `quad/` e2e): 146 / 146 bitwise, e2e 1.000x, micro `gen/`
  0.999x, memory 1.005 — replaced by the owner: the base must not know the node kind; grid types extend by overriding.
- WP-104 v2 (v3 + static `computeMetaValues(levels, handler, out maxima)` into locals before the swap → strong guarantee
  for SG / DSG; same context): e2e 1.001x, micro 0.999x — owner chose the simpler member form (simple code over guarantees).
- WP-104 v3 (v4 + protected `clearTensorGrids()` called by subtypes before rethrowing when their own state failed; same
  context): e2e 1.002x, micro 1.003x — removed by the owner for simpler code (the exception propagates, grid may only be
  destroyed / reassigned).
- WP-104 alternatives discussed with the owner, not built: virtual hooks `usesDeltaNodes` / `selectMIs` in the base (leak
  grid-type details into the base), tag type `EmptyGrid` for the protected constructors (the `SGCoreAttributes` overload
  suffices), member `computeMetaValues(newLevels, newHandler)` writing only at its end (strong guarantee at no cost, owner
  preferred the original form).
- WP-116 largest first with the provided order as tie-break (`lf`; TG-order prototype, 22 e2e-like cases, 16 t): neutral
  (≤ 0.3 %; SG interplin d2 L16 1.026 in one run) but history-dependent (order / DSG `interpolate` bits depend on the
  source) — replaced by the canonical order `exfs` (owner O1b).
- WP-116 canonical colex / sum-colex tails (same context): DSG b1 d20 L6 +3.3–4.1 %, d15 L7 +1.4 % (locality of the
  many tiny delta TGs) — sum-lex tail neutral. Unfloored exact sort by size (`exs`): DSG b1 d20 +1.8 %, d15 +1.0 % for
  ≤ 8 ms saved per build → the WP-77 floor (total/4096) stays.
- WP-116 pure lex tail (same context): 0.2–0.4 % faster on DSG b1 d15 / d20 (≈ −4.5 ms per call at d20 L6), neutral
  elsewhere, but complete grids (generated sum-lex) need a full radix sort (+83 ms serial at d20 L6, break-even ≈ 20 calls)
  → owner kept sum-lex (idea not planned: generators emit lex).
- WP-116 naive comparator sort for the canonical order (serial prototype): 79 ms at DSG d20 L6 → sortedness check +
  radix + head sort 11.6 ms (sorted input) / 90 ms (shuffled worst case).
- WP-117 first canonical-sort variant (DSG / SG generation, 1 t): head via `std::sort` with a comparator recomputing |ℓ|₁ per
  comparison + second sort of the positions, radix passes gathering level rows: `gen/sg/equi/b0/d5/L10` 610 µs (kept: 266,
  before 102), shuffled DSG d20 L6 86.7 ms (kept: 48.1) → sums carried through the permutation, stable size sort + tie
  fix-up, precomputed radix keys.
- WP-105 tolerance variant (ii) "largest ranking value ≤ tol" (refinement stop criterion, synthetic GG runs d = 10 / 50 / 100):
  η / max ranking = 644 / 2 845 / 3 683x (gain rankings), 1.6–2.1e5x (gain / cost) → no usable relation to the error
  estimate; implemented + tested, removed by the owner (12-08: tolerance (i) only, (ii) addable later without API break).
- WP-118 draft designs for the closure type (refinement internals, prototype in `results/WP-118/proto/`): refinement state
  kept in the grid beside its own `LvlMIVec`; a single hash set with free coefficient functions; non-virtual insert +
  post-insert hook (session's recommendation) → superseded at the owner's checkpoint by `MIDownwardsClosure` + coefficient
  subclass with strategies and a **virtual** insertion primitive, grids storing the closure (owner's design vision, D1–D3).
- WP-105 assumption "d = 100 bookkeeping dominated by forward lookups" (sparse keys): with dense keys forward lookups are
  10–15 % at d ≥ 10 and redundant (an active MI never has a forward neighbour) → dropped in WP-119 (S3), not optimized.
- WP-119 O(d) point-count product per MI (S4 literally; refinement state construction, d = 100): `reconstruct` 28.7 ms
  (0.47x of the kept 19.3 ms), `nodeCount` 24 % → kept: level-0 product with O(nnz) corrections; hoisting its exactness
  test changed nothing (kept for readability).
- WP-119 aliasing-safe `append` for views into the closure's own storage: unnecessary (such an MI is always present → no
  insert happens) → plain insert.
- WP-120 serial batch CT-coefficient sweep in `MIVecSGGenInstr` generation (16 t, `e2e-v1.md`): MIVec generation +0.4 … +6 ms
  and the OpenBLAS window then hit the operator (mivec d15 17 → 35 ms) → parallel sweep (above `MIN_MIS_FOR_CONCURRENCY`) kept.
- WP-120 sweep structured exactly like `computeCTCoeffs` (`parallel` + inner `omp for`): same OpenBLAS stalls as the kept
  `parallel for` → structure is not why `computeCTCoeffs` escaped the window.
- WP-120 `permuteRows` variants (closure sort, grid generation): element-wise row copies instead of `copy_n` no change
  (0.98–1.01); gather with run detection into a temporary + copy back SG d10 L7 1.17x tuned but SG d5 L10 0.77x default,
  DSG unchanged, + n·d temporary → cycle-walk permute kept.
- WP-124 `CTCoeffStrategy::computesRegularCoefficients()` (virtual property deciding whether complete grids hand their closed-form
  coefficients to the strategy): replaced by the owner's `typeid(strategy) == RegularCTCoeffStrategy` check (in-session, before
  measuring) — a subclass of the regular strategy must not inherit the closed forms silently.
- WP-124 strategy prototype in `SGCoreAttributes` copied with `clone()`: a prototype that has computed coefficients would pass its
  state on (stale coefficients break an empty grid closure's first insert) → `cloneWithoutState()` (owner).
- WP-125 `grid.addTensorGrids(mis)` per refinement batch instead of the engine working on the grid's closure (owner's first
  idea; d10 / 50 / 100 refine calls): re-sort + update per round, 45–58 rounds per call → estimated +12 / 150 / 420 ms on
  7.8 / 38 / 68 ms calls (2.5–7x; quadratic for maxBulk = 1) → not implemented (owner agreed); closure passed to the engine.
- WP-125 closure from a set computing its coefficients lazily at the first read (`gen/mivec_{sg,dsg}` d10): bitwise, tuned
  1.011x, but default allocator 0.893x (the sweep's temporary freed at the heap top → trimmed every call: 35 k vs 1.2 k page
  faults) → eager computation in the ctor kept.
- WP-125 grid getters (`getDomainTensorGrid(i)` etc.) through the checked `coefficients()` (atomic load + branch + call per
  access): e2e SG equi quadrature operator 0.981–0.993x (`b1/d20/L5` [0.976, 0.987]), suite 0.998x → unchecked
  `currentCoefficients()` (asserted; the grid's update guarantees current coefficients).
- WP-121 closure sort with one composed permutation (partition order ∘ part orders; parts ordered on gathered copies of
  levels / counts / sums; `refine_steps10`, MI-vector generation): tuned 1.03–1.08x vs. the kept per-part permutes, but
  default allocator `refine_steps10` d50 0.915x, d100 0.858x (8 rounds; a fresh n·d buffer per step) → reverted; a reused
  scratch (owner's option (b), not chosen 12-12) would remove the reason (`results/WP-121/variant-composed/`).
- WP-121 trie depth columns read strided instead of one column-major copy (`dsg/prepare` b1 d20 L6): tuned 0.703x → copy kept.
- WP-121 closure ctor maxima in parallel from 10 000 entries: +1.2–2 ms generation of small grids (OpenBLAS window) →
  parallel only from `MIN_TG_FOR_CONCURRENCY` MIs. (WP-128: the cost matches the team-shrink mechanism of
  `populateMIVec`, fixed there; `MIN_TG_FOR_CONCURRENCY` is now 1000, measured.)
- WP-121 closure sort always building an order vector: +0.37 G instructions → empty order when already canonical.
- WP-126 closure level sums permuted in a separate walk + array-section max reduction also on the serial path
  (`dsg_assign_shuffled` d15 / d20, small-grid generation): tuned 0.861 / 0.875x, small grids 0.95–0.97x → one
  multi-array `permuteRows` walk + serial path below `MIN_TG_FOR_CONCURRENCY` (`results/WP-126/micro-summary-v1.txt`).
- WP-126 per-partition maxima side by side in one shared array (16 t generation, b1 d15 / d20): `gen/dsg/equi/b1/d15/L7`
  0.765x, e2e generation 0.79–0.97x = false sharing of 60-byte rows → private per-thread copies (`*-v2` reports).
- WP-122 v6: grid keeps the tensor grids' point counts (meta pass keeps them, sort moves them, engine copies them;
  `refine_steps10`, e2e generation 16 t): refinement 1.07–1.10x tuned (`refine_adds_nothing` d100 1.51x), but DSG
  generation 0.76 / 0.81x (+2–3 ms; the kept array makes later allocations touch fresh pages), small-SG generation micro
  0.95x, 4 MEM+ (+1–3 MiB) → owner chose v8 (engine counts per call). Would pay only if refinement became a judged hot
  path (WP-95) and with a `SparseGrid`-only hand-over (`results/WP-122/e2e-gen-v6.md`).
- WP-122 overflow handling of grid-kept counts (meta pass; SG d20, DSG d15 / d20, `dsg_assign_generated`): saturating
  multiply 0.86–0.90x (e2e suite 0.995x), overflow flag per factor 0.79x (blocks vectorization), per-slot log-bound gather
  0.955x; bound from level sums outside the pass neutral; engine-side check against a product of maxima far too
  conservative (`refine_adds_nothing` 0.46x). Moot with v8 (`sat-study-*`, `e2e-sat.md`).
- WP-122 zeroed `std::vector` instead of `make_unique_for_overwrite` for the kept counts: 0.65 / 0.77x (zero-fill).
- WP-127 v1 heads ordered by a full comparison sort (size, then sum-lex) from storage order + separate member / order
  vectors (complete SG generation micro `sg/equi/b1/d10/L7`, `b0/d5/L10`, 1 t): 0.47–0.51x (many equal sizes →
  lexicographic comparisons; extra n-sized allocations → page faults) → sum-lex first, then a stable sort by size (as
  before), order computed in place on the index list.
- WP-127 radix gather fused into the last counting pass (needs a copy of the input instead; refinement / generation
  micro): 1.00x vs. the simple gather → simple gather kept.
- WP-127 contiguous radix path when a part is contiguous (to recover shuffled DSG assignment d15 / d20 0.91–0.96x, the
  index-list radix reads levels indirectly, +5 % instructions in `radixKeys`): not done — a dispatch, and realistic
  inputs (complete, MI-vector, refinement) do not hit it.
- WP-127 `largestFirstOrder` on contiguous sub-views instead of an index list (owner question 12-15): needs a partition
  permute first (the remembered ranges would have to be remapped: per-MI range ids, + n bytes permuted along) or
  gathered n·d copies (WP-121 option (b)'s default-allocator 0.86–0.92x) → index list kept. WP-121 option (a)
  (instruction keeps its closure sorted) skipped (owner 12-15): after WP-127 ≤ 0.8 ms per grid at d10 (radix + order
  ≈ 9 %, permutes ≈ 7 % of `gen/mivec_sg` d10), pays only when one instruction builds several grids.
- WP-122 engine point counts in O(d) per MI (dropping the level-0 product, as WP-119's lesson): `refine_steps10` d100
  0.80x, `refine_adds_nothing` 0.46x → the O(nnz) path stays.
- WP-106 first-round cost indicators ranking by raw cost + `DimAdaptRefRatio` (gain / cost) (R3, SG refine): the cost
  indicators ranked the most expensive MI first → unusable alone (owner's review) → option A (1 / cost, composite = product
  of ranking values); refined sets, evaluations and results identical in all 74 root-start cases (`feature/v1-ratio/`).
- WP-106 batch gate override via `SGPP_DAR_GATE` (refinement feature benchmarks, 16 t): measurement only, reverted; gate 1
  best or within 5 % everywhere, 2048 costs 1.10–1.33x (cheap / 1 µs) and 3.3–5.5x (100 µs) → input for WP-128
  (`results/WP-106/feature/gate.md`).
- WP-107 `%extend` constructors for the built-in indicators (Python bindings, indicator registry): the name-based
  `%ignore` of the C++ constructors also hid the `%extend` ones → registration moved into the constructors' `%exception`.
- WP-108 v2 separate scalar Gray-code walk (compensated sum in a register; scalar refinement pipelines, cheap d50 /
  d100, 16 t): 0.975 vs. v1's 0.980 (noise); LTO stopped inlining `find` into `isAdmissible` (+0.9 M instructions) →
  one walk for scalar and vector kept.
- WP-108 tuned glibc allocator as the explanation of the scalar slowdown (refinement engine micro d100): gap stays
  (0.976) → not allocator state (rather serial engine code next to spinning SMT siblings, see measurement notes).
- WP-95 refinement suite candidates not chosen (prototype, 16 t; `results/WP-95/proposal.md` §2 / §9): d10 cheap (12 ms,
  CV 13 %: too noisy), d100 cheap-cached (580 ms, 731 MiB; caching a cheap f is not a recommended use), m16 cheap-cached,
  d100 c1us-cached, d50 c100us-cached (no new information vs. the chosen set), other node families (cc / equi / cheb1
  within ±4 %), b2 (≈ no boundary), ppeak / isotropic exp, b0 at d ≥ 8 (3^d root, degenerate), gauss at low d (converges
  to round-off, then refines noise into level-19 lines: fragile reference) → owner in-session D2 / D8 / D9.
- WP-128 `NodeStorage` gate 0 (parallel whenever ≥ 2 lines), buffers allocated by the worker threads (small grids,
  16 t, 30 paired processes): small lines land in the workers' malloc arenas → `quad/sg/equi-exp/b1/d10/L7` operator
  237.7 → 241.8 ms median (p90 239 → 248), d7 L7 +0.4…1 % → gate 4096 instead (D4b).
- WP-128 `NodeStorage` gate 0 with all buffers allocated on the calling thread, filled in parallel: small lines fine
  (paired 1.000), but huge lines lose (`interplin/dsg/equi/b1/d2/L16` generation 1.21 → 1.43 ms,
  `quad/sg/cc-uq/b0/d2/L20` operator −1…−3 %, 1-t micro `refine` d50 0.94x) → gate 4096 with the original allocation.
- WP-109 first `CTCoeffTrie` rebuild (LSD radix per dimension on a column copy, one `appendSubVec` per depth; refined DSG
  index, 1 t): d50 2.7x but d100 only 1.06x — 56 ms of reallocations → one `reserve` / one allocation for all nodes.
- WP-109 sparse (dim, level) comparator sort for the trie order: refined d100 4.5 vs. 10.5 ms, but complete equi b1 d20 L6
  127 vs. 33 ms → mixed-radix digits of consecutive dimensions (≤ 4096 buckets) instead (7.2 / 18 ms). Depth-major node
  writing: no clear gain.
- WP-109 v3 public virtual `SparseGridBase::refine` with a default implementation branching on the node kind (no
  overrides): performance equal to the kept pure virtual (21 micro cases 0.98–1.01x, `refine/` 0.997x) → replaced by the
  owner (base independent of the grid structure, no refinability promise); a shared helper for the ~10 duplicated
  override lines was declined by the owner.
- WP-109 v2: engine + call-local regular nodes released *before* the grid's update (DSG refine): DSG ±2 %, but SG `refine`
  d50 0.765x, `refine_steps10` d100 0.860x (glibc mmap threshold / allocation order of the update's large buffers) →
  keep the engine alive through the update (as SG).
- WP-94 v1: span signature for `basisValues` only (SG / DSG global interpolation): suite 1.008x, bitwise — superseded
  by the owner's in-session extension to all `InterpolationMethod` parameters (same numbers, `results/WP-94/*-v1`).
- WP-94 forcing `hasTrivialResult` back inline into the scalar `interpolate` (attribute / header-inline;
  `micro/interp/barycentric_1d/opt_cc/n9` 0.984, +0.5 ns, ≈ +3 % instructions): not tried — no operator calls the scalar
  `interpolate` since WP-06; revisit if an operator (e.g. WP-110 indicators) starts calling it per point.
- WP-07 barycentric weights on the node line, `NodeLine::barycentricWeights(includeBoundary)` (design only): lookup ≈ 0–2 ns,
  but the node layer would know an operator's formula, one member per future operator → owner: no.
- WP-07 `NodeLine::derivedData<T>(includeBoundary)` (type-keyed data on the line; design only): neutral, the owner prefers
  separate caches and an unchanged `NodeLine`.
- WP-07 weights as a per-grid cross-call entry (design only): recomputed per grid and after every `refine` step → weakest
  fit for WP-110.
- WP-07 map inside the interpolation method keyed by the nodes' address (design only): no API change, but compares nodes per
  lookup (+20–60 ns at 1 t), needs its own eviction, contended lock (2.5–7.9 µs per call at 16 t in a tight loop).
- WP-07 one storage for all caches (design only): type erasure, shared lock and retention, weakens the rule that generation
  never queries its own storage.
- WP-136 `NodeLineData` as `std::vector<double>` (cold generation of large node lines, 16 t): zero fill costs up to +100 %
  for large equi lines (levels 0–20: 3.6 → 6.5 ms unit, 7.5 → 14.4 ms unit + domain), cc 44.2 → 47.0 / 49.3 → 54.9 ms; small
  lines equal or faster → kept the uninitialized array + count.
- WP-136 one-thread OpenMP region kept for serial cache batches (tested as the cause of the `refine` d100 state): same
  allocator state, so not the cause; costs ≈ 1.2 µs per batch → dropped.
- WP-07 caching through the `InterpolationMethod` interface (`prepareFor` virtual, opaque data + overloads, weights vector;
  prototypes): same speed as the kept design; owner: caching stays inside `BarycentricFormula`, no general concept of
  interpolation methods (`results/WP-07/interface-options.md`).
- WP-07 weight lookup inside every 1D call (prototype, hidden in the formula): locked 6.5 µs at 16 t; with a thread-local table +8 ns
  (1 t) / +28 ns (16 t), but weights stay alive after `clear()` → methods fetched once per call instead.
- WP-07 batch query of all node sets of a call: not faster than one query per set (a hit costs ≈ 75 ns since WP-136).
- WP-07 no cache entry for n ≤ 3 / 5 / 9 (small node sets): never faster than caching every n ≥ 3.
- WP-138 weights as functions of the node family (design draft 1; fewest classes): not modular, one subclass per rule × nodes
  combination → rules / methods stay own concepts with weights as an argument.
- WP-138 nestedness by a divisibility rule with default "not nested" (design): rejects valid combinations (e.g. cheb1 1, 3, 9, 27) →
  default compares the nodes.
- WP-138 closed-form barycentric weights for equidistant nodes (prototype, accuracy; `results/WP-138/proto/closed_form_end_to_end.txt`):
  better up to level 4, but the (already useless) results from level 5 on up to ≈ 370x worse → equi keeps the generic weights.
- WP-139a compensated O(n²) log sums for the generic barycentric weights (prototype, cc without boundary nodes; `results/WP-139a/proto/`):
  error 2.0e-8 → 9.0e-11 at n = 32767, but still O(n²) and worse than the closed form (≤ 3.2e-14, ≈ 1 ms) → closed form in WP-139b1.
- WP-139b1 weight-table rows allocated by the computing threads (as `QuadWeightTable`) and a per-call `std::vector` of methods (SG `interpolate`,
  tiny grids): neither removed the tiny-grid slowdown at ≥ 2 t (cause: tcache overflow, WP-141) → one block by the constructing thread, methods
  inside the cached object (simpler, kept for design reasons).
- WP-139b1 barycentric weights of cheb1 with boundary nodes from the nodes (prototype, `results/WP-139b1/proto/closed_form_accuracy.txt`):
  2.2e-11 at 1025, 1.5e-5 at 2^20 nodes vs. ≤ 7.9e-13 from the sines → sines; cc without boundary from the nodes is as accurate as sines (kept).
- WP-140 offset interpolation reference cases at d3 L4: the 31 / 33-node equi sets amplify round-off to 2.7e-9 (1.6e5 units) and errors of the 1D
  method are detected later than at d3 L3 → d3 L3.
- WP-140 offset quadrature reference cases at d2 L4: blind to an error of the 3-node set for cc b2 → d3 L4.
- WP-139b2 weights of new levels computed lazily by the gain indicator's parallel loop (`refine/sg/cc-cont/b0/d2`): 0.965x and +30 % memory (38.5 → 50.2 MiB;
  presumably buffers of long rules in the thread arenas) → serially before the loop (0.996x, 38.5 MiB).
- WP-139b2 one cache key object with its own family handle per (dimension, level) (16 threads building d100 L1 grids from one shared instruction): 0.26x
  (reference counts) → one key reused (0.72x). Copy-on-write attributes would remove the rest; not worth the complexity (not tried;
  solved by WP-139d: objects without data members are not counted).
- WP-139b2 `boost::container::small_vector` for the function list of `NodeWeightFuncs` (bare construct + destroy, under load: 20 vs. 43 ns `std::vector`): Boost
  is only an optional dependency (owner 12-23: stays so), ≈ 11 ns per call do not matter → plain `std::vector`.
- WP-141 v2: `weightsOfDim` dropped, callers write `iterDims[dim].weights`, compacted in place (SG `interpolate`, tiny grids;
  `results/WP-141/proto/variant-v2.patch`): mostly another 0.1–0.35 µs (16 t d2 L1 5.64 → 5.32; 2 t d3 L1 not), but an input overwritten in place is a new
  rule for three callers and `quad cc d3 L1` hit 16 µs (mutex) → not kept; WP-139d dropped `weightsOfDim`
  another way (the weights reach `setUpIterDims` through a callable, nothing is overwritten).
- WP-141 v3: no temporary buffer in the weight table's sort (`results/WP-141/proto/variant-v3.patch`): ≤ 0.3 µs on calls with a new table, default calls
  unchanged → not worth a longer sort key.
- WP-139c nestedness check left to the generation of the delta nodes (DSG generation, long 1D node sets): no cost, but unsafe for custom delta generators that do
  not check → positions check up front (equi d2 L20 1.36 → 1.80 ms). An O(1) virtual next to the positions would remove the cost safely, but adds public API.
- WP-139c delta orders per dimension without sharing (`dsg/index_build` d100): +2.5 % → shared by consecutive dimensions with equal nodes.
- WP-139d coefficient strategy as a value with a new scratch vector per insertion (refinement, `dim_adapt_ref/closure_insert`): 0.93–0.96x, engine 0.96–0.98x → one
  `thread_local` vector (0.99–1.01x).
- WP-139d `virtual hash()` of `NodeFamilyBase` (lookups with many different custom families of equal counts; analysis, not implemented): gain only from hundreds of
  families on (100 in one d100 grid +0.35 ms), a hash inconsistent with `==` silently stops sharing → `clearGlobalCaches()` between sweeps. Look again for a second
  cache keyed by node sets (`results/WP-139d/family-hash.md`).
- WP-139d simplifications recommended against (one class for both DSG indices, `SharedCache` → plain node cache, `MI<T>` without template, `omp parallel if` in DSG
  `interpolateLinear`, one options struct for both quadratures, …): reasons in `results/WP-139d/simplifications.md`, section "Recommended against".
- WP-110 interpolation indicator from the hierarchical surplus at the new points × 1/new (prototype, Genz errors 0.64 vs. 0.65): equally accurate, but nested
  nodes only, needs all values of ℓ and is not faster → one generic indicator (largest |Δ_ℓ f| over fixed points).
- WP-110 RMS instead of the maximum over the points: equal errors, estimate less cautious (estimate / true error median 1.0 instead of 3–5) → maximum. 16 / 32 /
  64 points: 1.11 / 1.05 / 1.00x the error of 128 → 64.
- WP-110 exact increments of non-nested levels (cheb1) by a walk over the backward box: errors within ≈ 5 % → U_{ℓ−1} applied to the interpolant on ℓ.
- WP-110 row buffer with block sums in the interpolation gain's kernel: 3x slower (GCC does not vectorize it).
- WP-110 level-sized temporaries for the 1D difference weights (d2, 1M points, 16 t): refine 126 instead of 54 ms (serial page faults).
- WP-129 output scale from the root's contribution (vector refinement, prototype outside the library): an output ≈ 1e-17 at the center uses up the budget, the other
  one gets worse than with the default norm (interpolation d6 3e-3 vs. 5e-5, quadrature d30 4e-3 vs. 7e-7); no floor separates "small" from "small at the center".
- WP-129 output scale from the current |Q_k|: integral ≈ 0 → 40k evaluations or budget exhausted instead of 13k; depends on the call history.
- WP-129 scaling in one place only: only the stop 39k instead of 23k evaluations (example), only the ranking may stop too early (moments 4e-6 instead of 2e-7) → the
  same norm in both places.
- WP-129 16 points for the output magnitudes: down to 0.05x of the true maximum (64: 0.46x, 256: 0.69x) → 64.
- WP-129 options not chosen (owner): scaling built into indicators + engine (B; ≈ 200–300 lines, second stop rule, same accuracy), norm with a context argument (C;
  changes `VectorNorm` for one use): `results/WP-129/options.md`.
- WP-144 only delaying the tolerance until the root is refined, or a default `minTensorGrids` = 1 (refinement, f = 0 at the root, prototype outside the library): the relative threshold stays 0 →
  budget used up, 48k instead of 4k evaluations (quadrature d6), endless without a budget; the default also lets every later call on a finished grid refine again → new reference needed.
- WP-144 reference from the largest instead of the summed neighbours of the root: 4.0k instead of 3.2k evaluations (interpolation d30), not simpler → sum.
- WP-144 reference always the larger of root and neighbours: stops far too early if f is small at the center (error 40 %, off-center peak, interpolation d6).
- WP-144 reference from the first refinement of the call (not measured): stricter with every call on a larger start grid, depends on the call history.
- WP-144 `bulkThreshold` = 0 as a default against missed interactions: silent failures 127 → 3 of 162 (sin·exp, interpolation), but other functions need a median of 1.4–2.1x (d ≤ 10) and 9x (d30)
  the evaluations → a check, not a default (→ WP-145).
