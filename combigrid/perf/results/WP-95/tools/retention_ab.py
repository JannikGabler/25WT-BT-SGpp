#!/usr/bin/env python3
"""WP-95: effect of the per-run NodeStorage reset. Runs one prototype perf_e2e binary per case
with (mode "clear", default) and without (mode "keep": env WP95_NO_CLEAR=1) the reset before every
pipeline run, interleaved per round and case (order alternating), 1 warm-up + 1 sample at 16
threads (OMP binding as perf.py). Writes the raw records as JSON and prints per case the median
generation / total of both modes and their ratio keep / clear.

Usage: retention_ab.py BIN OUT.json [--filter RE] [--rounds R]
"""
import argparse
import json
import os
import re
import statistics
import subprocess


def run(binary, case, keep):
    env = dict(os.environ, OMP_NUM_THREADS="16", OMP_PROC_BIND="close", OMP_PLACES="threads")
    if keep:
        env["WP95_NO_CLEAR"] = "1"
    out = subprocess.run([binary, "--json", "--samples", "1", "--warmups", "1", "--filter",
                          "^" + re.escape(case) + "$"], env=env, capture_output=True, text=True,
                         check=True).stdout
    return json.loads(out.strip().splitlines()[-1])


def main():
    p = argparse.ArgumentParser()
    p.add_argument("binary"), p.add_argument("out")
    p.add_argument("--filter", default="")
    p.add_argument("--rounds", type=int, default=3)
    a = p.parse_args()
    cases = [c for c in subprocess.run([a.binary, "--list"], capture_output=True, text=True,
                                       check=True).stdout.split() if re.search(a.filter, c)]
    data = {}
    for rnd in range(a.rounds):
        for i, case in enumerate(cases):
            for keep in ([False, True] if (rnd + i) % 2 == 0 else [True, False]):
                data.setdefault(f"{'keep' if keep else 'clear'}|{case}", []).append(
                    run(a.binary, case, keep))
        print(f"round {rnd + 1} done", flush=True)
    with open(a.out, "w") as f:
        json.dump(data, f)
    print("| case | generation clear | generation keep | keep/clear | total clear | total keep | keep/clear |")
    print("|---|---|---|---|---|---|---|")
    for case in cases:
        med = {m: {k: statistics.median(r["metrics"][k][0] for r in data[f"{m}|{case}"])
                   for k in ("generation", "total")} for m in ("clear", "keep")}
        print(f"| {case} | {med['clear']['generation'] * 1e3:.3f} ms | "
              f"{med['keep']['generation'] * 1e3:.3f} ms | "
              f"{med['keep']['generation'] / med['clear']['generation']:.3f} | "
              f"{med['clear']['total'] * 1e3:.1f} ms | {med['keep']['total'] * 1e3:.1f} ms | "
              f"{med['keep']['total'] / med['clear']['total']:.3f} |")


if __name__ == "__main__":
    main()
