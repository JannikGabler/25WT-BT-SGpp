#!/usr/bin/env python3
"""WP-128: N alternating process pairs of one e2e case for two snapshots (1 warm-up + 1 sample,
16 threads); prints median / mean / p90 of the operator metric and the paired median ratio.
Usage: pairs.py SNAP_A SNAP_B CASE N [METRIC]"""
import json, os, statistics, subprocess, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 5))
a, b, case, n = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
metric = sys.argv[5] if len(sys.argv) > 5 else "operator"
def run(s):
    snap = os.path.join(ROOT, "combigrid/perf/.work/snapshots", s)
    env = dict(os.environ, LD_LIBRARY_PATH=os.path.join(snap, "lib"), OMP_PROC_BIND="close",
               OMP_PLACES="threads")
    out = subprocess.run([os.path.join(snap, "bin/perf_e2e"), "--json", "--filter", "^" + case + "$",
                          "--threads", "16", "--samples", "1", "--warmups", "1"], env=env,
                         capture_output=True, text=True).stdout
    rec = json.loads([l for l in out.splitlines() if l.startswith("{") and '"case"' in l][0])
    return rec["metrics"][metric][0] * 1e3
res = {a: [], b: []}
for i in range(n):
    for s in ((a, b) if i % 2 == 0 else (b, a)):
        res[s].append(run(s))
for s in (a, b):
    v = sorted(res[s])
    print(f"{s:22s} median {statistics.median(v):8.2f} mean {statistics.mean(v):8.2f} "
          f"p90 {v[int(0.9 * len(v))]:8.2f} min {v[0]:8.2f} ms")
r = statistics.median(x / y for x, y in zip(res[a], res[b]))
print(f"paired median ratio {a}/{b} = {r:.4f}")
