#!/usr/bin/env python3
"""WP-128: e2e cases of the temporary sweep snapshot at several values of one gate.

Usage: e2e_gate_sweep.py GATEVAR v1,v2,... FILTER ROUNDS OUT.json [--threads 16] [--env K=V ...]
Per round and case, one process per gate value (order alternating), 1 warm-up + 1 sample, as
perf.py ab. Prints per case the median per gate value (total and refine/generation/operator) and
the ratio to the first value.
"""
import json
import os
import re
import statistics
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 5))
SNAP = os.path.join(ROOT, "combigrid/perf/.work/snapshots/WP-128-sweep")


def main():
    var, vals, filt, rounds, out = sys.argv[1], sys.argv[2].split(","), sys.argv[3], int(
        sys.argv[4]), sys.argv[5]
    threads = "16"
    extra = {}
    args = sys.argv[6:]
    i = 0
    while i < len(args):
        if args[i] == "--threads":
            threads = args[i + 1]
            i += 2
        elif args[i] == "--env":
            k, v = args[i + 1].split("=", 1)
            extra[k] = v
            i += 2
        else:
            raise SystemExit("bad arg " + args[i])
    exe = os.path.join(SNAP, "bin/perf_e2e")
    env = dict(os.environ, LD_LIBRARY_PATH=os.path.join(SNAP, "lib"), OMP_PROC_BIND="close",
               OMP_PLACES="threads", **extra)
    cases = [c for c in subprocess.run([exe, "--list"], env=env, capture_output=True,
                                       text=True).stdout.split() if re.search(filt, c)]
    res = {c: {v: [] for v in vals} for c in cases}
    for r in range(rounds):
        for ci, c in enumerate(cases):
            order = vals if (r + ci) % 2 == 0 else vals[::-1]
            for v in order:
                e = dict(env)
                e[var] = v
                p = subprocess.run([exe, "--json", "--filter", "^" + re.escape(c) + "$",
                                    "--threads", threads, "--samples", "1", "--warmups", "1"],
                                   env=e, capture_output=True, text=True)
                line = [l for l in p.stdout.splitlines() if l.startswith("{") and '"case"' in l][0]
                rec = json.loads(line)
                res[c][v].append({k: statistics.median(x) for k, x in rec["metrics"].items()})
        print(f"round {r + 1}/{rounds} done", file=sys.stderr)
    json.dump(res, open(out, "w"), indent=1)
    for c in cases:
        print(c)
        base = None
        for v in vals:
            runs = res[c][v]
            line = f"  {var}={v:>14}:"
            for m in ("total", "refine", "generation", "operator", "indicator", "engine", "update"):
                if m in runs[0]:
                    med = statistics.median(x[m] for x in runs) * 1e3
                    line += f" {m} {med:9.3f} ms"
            tot = statistics.median(x["total"] for x in runs)
            if base is None:
                base = tot
            line += f"  first/this {base / tot:.3f}x"
            print(line)


if __name__ == "__main__":
    main()
