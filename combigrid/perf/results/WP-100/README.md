# WP-100 results

- `placement.py SNAPSHOT...`: endbr64 / `.lto_priv` / hot-loop offset (mod 32 / 64 / 4 KiB) / code hash of the
  scalar DSG row loop and SG `sumOverRows`; `placement-matrix.md` = all snapshots of this WP.
- `variant.py NAME --base REV|worktree [--flags=...] [--patch ...]`: build a commit / patch / flag variant in a
  worktree and snapshot it (perf.py layout); `build_queue.sh` + `queue1.txt` / `queue2.txt` = the builds made.
- `patches/`: source pins (`used`, `nocf`, `p2align`) and dead-code perturbations (`perturb-*`).
- `ab_chain.sh` + `chain1.txt`: `^quad/dsg/` A/Bs per option (`e2e-*.md/json`); `e2e-def-vs-used` = the
  first test of the mechanism; `e2e-used-old-vs-new` / `e2e-nocf-old-vs-new` = robustness on the WP-99 pair.
- Final: `micro.md`, `e2e.md` (WP-100-before vs -after), `e2e-xsec-def-vs-1to1.md`, `refcheck.txt`;
  `micro-def-vs-{used,p2align}.md` (10 rounds, bimodality).
- Build times: `incr-build-time.txt` (+ `build_seconds` in each `v-*` snapshot's meta.json).
- Part B: `pstat.sh` → `partB-perfstat.txt` (16 t) / `partB-perfstat-t1.txt` (1 t); `peak_rss.sh` →
  `partB-peak-rss.txt` (default vs MALLOC_ARENA_MAX=1).
