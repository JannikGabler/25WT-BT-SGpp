#!/usr/bin/env python3
"""WP-128: table of run_beforeafter.sh output: per case and thread count the median over the
process pairs of the per-process medians, before / after and the speedup (> 1: after faster)."""
import collections
import re
import statistics
import sys

PAT = re.compile(r"(WP-128-\w+) (\S+) d(\d+) L(\d+) n(\d+) (\S+)\s+gate= t=(\d+) size=(\d+) "
                 r"median_us=([\d.]+)")
rows = collections.OrderedDict()
for line in open(sys.argv[1]):
    m = PAT.match(line.strip())
    if not m:
        continue
    snap, kind, d, L, n, cost, t, size, med = m.groups()
    key = (kind, d, L, n, cost, size, int(t))
    rows.setdefault(key, {}).setdefault(snap, []).append(float(med))


def fmt(v):
    return f"{v / 1000:.2f} ms" if v >= 1000 else f"{v:.1f} us"


print("| case | MIs / TGs | threads | before | after | speedup |")
print("|---|---|---|---|---|---|")
for (kind, d, L, n, cost, size, t), r in rows.items():
    a = statistics.median(r["WP-128-before"])
    b = statistics.median(r["WP-128-after"])
    case = f"{kind} d{d} {'S' if kind == 'mivec' else 'L'}{L}" + (f" n{n}" if n != "0" else "") + (
        f" {cost}" if cost != "cheap" else "")
    print(f"| {case} | {size} | {t} | {fmt(a)} | {fmt(b)} | {a / b:.2f} |")
