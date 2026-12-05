"""WP-116: interleaved A/B of tensor-grid storage orders with order_proto (16 threads).

Per round and case, every order runs in its own process (1 warm-up + N samples); the order of
the orders rotates between rounds. Reports per case and order the median operator time over the
rounds (per-process median of the samples), the ratio to 'given' (geometric mean of the per-round
ratios, > 1 = slower than given) with a 95 % t-interval, and the generation cost of the
permutation + assignment.

Usage: .venv/bin/python order_ab.py <out.md> [--rounds R] [--samples N] [--filter RE] [--orders a,b]
"""
import argparse
import math
import os
import re
import statistics
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, *[".."] * 5))
SNAP = os.path.join(ROOT, "combigrid/perf/.work/snapshots/WP-116-base")
BIN = os.path.join(HERE, "order_proto")
T975 = {1: 12.71, 2: 4.30, 3: 3.18, 4: 2.78, 5: 2.57, 6: 2.45, 7: 2.36, 8: 2.31, 9: 2.26}


def run(case, order, samples):
    env = dict(os.environ, LD_LIBRARY_PATH=os.path.join(SNAP, "lib"), OMP_PROC_BIND="close",
               OMP_PLACES="threads", OMP_NUM_THREADS="16")
    out = subprocess.run([BIN, "time", case, order, str(samples)], env=env, check=True,
                         capture_output=True, text=True).stdout
    rows = [dict(kv.split("=") for kv in line.split("\t")[2:]) for line in out.splitlines()]
    return {k: statistics.median(float(r[k]) for r in rows)
            for k in ("order_ms", "permute_ms", "assign_ms", "operator_ms")}, {r["result"] for r in rows}


def cpu_busy():
    with open("/proc/stat") as f:
        v = [int(x) for x in f.readline().split()[1:]]
    return v[3] + v[4], sum(v)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--rounds", type=int, default=5)
    ap.add_argument("--samples", type=int, default=3)
    ap.add_argument("--filter", default="")
    ap.add_argument("--orders", default="given,lf,lfc,colex,rand")
    a = ap.parse_args()
    orders = a.orders.split(",")
    env = dict(os.environ, LD_LIBRARY_PATH=os.path.join(SNAP, "lib"))
    cases = [c for c in subprocess.run([BIN, "list"], env=env, capture_output=True, text=True,
                                       check=True).stdout.split() if re.search(a.filter, c)]
    data = {c: {o: [] for o in orders} for c in cases}
    results = {c: {o: set() for o in orders} for c in cases}
    t0 = time.time()
    for r in range(a.rounds):
        for ci, c in enumerate(cases):
            k = (r + ci) % len(orders)
            for o in orders[k:] + orders[:k]:
                m, res = run(c, o, a.samples)
                data[c][o].append(m)
                results[c][o] |= res
        print(f"round {r + 1}/{a.rounds} done after {time.time() - t0:.0f} s", file=sys.stderr)

    lines = [f"# WP-116 storage-order A/B (order_proto, 16 t, {a.rounds} rounds x "
             f"(1 warm-up + {a.samples} samples), snapshot WP-116-base)", "",
             "ratio = time(order) / time(given), geometric mean of per-round ratios "
             "(> 1: slower than today's order); CI 95 % t over rounds.", "",
             "| case | order | operator median | ratio | 95% CI | assign median | permute | order (sort, serial) | result bits = given |",
             "|---|---|---|---|---|---|---|---|---|"]
    for c in cases:
        g = [x["operator_ms"] for x in data[c]["given"]]
        for o in orders:
            v = [x["operator_ms"] for x in data[c][o]]
            logs = [math.log(b / a_) for a_, b in zip(g, v)]
            mean = statistics.mean(logs)
            sd = statistics.stdev(logs) if len(logs) > 1 else 0.0
            h = T975.get(len(logs) - 1, 2.0) * sd / math.sqrt(len(logs))
            ratio, lo, hi = math.exp(mean), math.exp(mean - h), math.exp(mean + h)
            asg = statistics.median(x["assign_ms"] for x in data[c][o])
            per = statistics.median(x["permute_ms"] for x in data[c][o])
            srt = statistics.median(x["order_ms"] for x in data[c][o])
            same = "yes" if results[c][o] == results[c]["given"] else "NO"
            flag = " **" if (lo > 1 or hi < 1) and o != "given" else ""
            lines.append(f"| {c} | {o} | {statistics.median(v):.3f} ms | {ratio:.3f}{flag} | "
                         f"[{lo:.3f}, {hi:.3f}] | {asg:.3f} ms | {per:.3f} ms | {srt:.3f} ms | {same} |")
    with open(a.out, "w") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines))


if __name__ == "__main__":
    main()
