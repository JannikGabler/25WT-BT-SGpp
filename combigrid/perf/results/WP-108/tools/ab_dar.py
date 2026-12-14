#!/usr/bin/env python3
"""WP-108: interleaved A/B of perf_dimension_adaptive_refinement pipeline cases (not in perf.py's
snapshots): binary + library directory per side, one process per (round, case, side), order
alternating per round and case. Reports per case the medians of the phase 'refine' (median over the
samples of a process, then over the rounds), speedup = geomean of the per-round ratios A/B (> 1: B
faster) with a 95 % t-interval (spread floored at 0.3 %, as perf.py), and the foreign CPU load.

Usage: ab_dar.py A_BIN A_LIB B_BIN B_LIB --filter RE [--threads N] [--rounds R] [--samples S]
                 [--out STEM]
"""
import argparse
import json
import math
import os
import re
import statistics
import subprocess
import time

T95 = {1: 12.706, 2: 4.303, 3: 3.182, 4: 2.776, 5: 2.571, 6: 2.447, 7: 2.365, 8: 2.306, 9: 2.262,
       10: 2.228, 11: 2.201, 15: 2.131, 20: 2.086}


def cpu_times():
    with open("/proc/stat") as f:
        fields = [int(v) for v in f.readline().split()[1:]]
    idle = fields[3] + fields[4]
    return sum(fields), idle


def run(binary, lib, case, threads, samples):
    env = dict(os.environ, LD_LIBRARY_PATH=lib, OMP_PROC_BIND="close", OMP_PLACES="threads",
               OPENBLAS_NUM_THREADS="1")
    if threads == 1:
        env["OMP_PLACES"] = "{4}"
    out = subprocess.run([binary, "--filter", "^" + re.escape(case) + "$", "--json", "--samples",
                          str(samples), "--warmups", "1", "--threads", str(threads)],
                         env=env, capture_output=True, text=True, check=True).stdout
    record = json.loads(out.strip().splitlines()[-1])
    return statistics.median(record["metrics"]["refine"]), record["counters"]


def main():
    p = argparse.ArgumentParser()
    p.add_argument("a_bin"), p.add_argument("a_lib"), p.add_argument("b_bin"), p.add_argument("b_lib")
    p.add_argument("--filter", required=True)
    p.add_argument("--threads", type=int, default=16)
    p.add_argument("--rounds", type=int, default=5)
    p.add_argument("--samples", type=int, default=5)
    p.add_argument("--out")
    args = p.parse_args()

    env = dict(os.environ, LD_LIBRARY_PATH=args.a_lib)
    cases = [c for c in subprocess.run([args.a_bin, "--list"], env=env, capture_output=True,
                                       text=True, check=True).stdout.split()
             if re.search(args.filter, c)]
    times = {c: {"A": [], "B": []} for c in cases}
    counters = {}
    total0, idle0 = cpu_times()
    own0 = os.times()
    start = time.time()
    for r in range(args.rounds):
        for i, case in enumerate(cases):
            order = ["A", "B"] if (r + i) % 2 == 0 else ["B", "A"]
            for side in order:
                binary, lib = (args.a_bin, args.a_lib) if side == "A" else (args.b_bin, args.b_lib)
                t, cnt = run(binary, lib, case, args.threads, args.samples)
                times[case][side].append(t)
                counters[(case, side)] = cnt
    total1, idle1 = cpu_times()
    own1 = os.times()
    busy = (total1 - total0) - (idle1 - idle0)
    own = ((own1.children_user + own1.children_system) - (own0.children_user + own0.children_system)) \
        * os.sysconf("SC_CLK_TCK")
    foreign = max(0.0, busy - own) / max(1, total1 - total0) * 100

    lines = [f"A/B dar pipelines: A={args.a_bin} B={args.b_bin}, {args.threads} thread(s), "
             f"{args.rounds} rounds x {args.samples} samples, metric refine; foreign CPU load "
             f"{foreign:.1f} %, {time.time() - start:.0f} s", "",
             "| case | A | B | speedup | 95% CI | verdict | evals A / B |", "|---|---|---|---|---|---|---|"]
    sum_a = sum_b = 0.0
    for case in cases:
        a, b = times[case]["A"], times[case]["B"]
        logs = [math.log(x / y) for x, y in zip(a, b)]
        mean = statistics.mean(logs)
        sd = max(statistics.stdev(logs) if len(logs) > 1 else 0.0, 0.003)
        half = T95.get(len(logs) - 1, 2.0) * sd / math.sqrt(len(logs))
        lo, hi = math.exp(mean - half), math.exp(mean + half)
        verdict = "faster" if lo > 1 else "SLOWER" if hi < 1 else "~ (noise)"
        ma, mb = statistics.median(a), statistics.median(b)
        sum_a += ma
        sum_b += mb
        ea = counters[(case, "A")].get("evaluations", 0)
        eb = counters[(case, "B")].get("evaluations", 0)
        lines.append(f"| {case} | {ma * 1e3:.3f} ms | {mb * 1e3:.3f} ms | {math.exp(mean):.3f} | "
                     f"[{lo:.3f}, {hi:.3f}] | {verdict} | {ea:.0f} / {eb:.0f} |")
    lines += ["", f"sum of medians: A {sum_a:.4f} s, B {sum_b:.4f} s, A/B {sum_a / sum_b:.3f}"]
    text = "\n".join(lines)
    print(text)
    if args.out:
        with open(args.out + ".md", "w") as f:
            f.write(text + "\n")
        with open(args.out + ".json", "w") as f:
            json.dump({"times": times, "counters": {f"{c}|{s}": v for (c, s), v in counters.items()},
                       "foreign_load_percent": foreign}, f)


if __name__ == "__main__":
    main()
