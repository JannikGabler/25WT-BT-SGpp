#!/usr/bin/env python3
"""WP-110: Markdown table of run_traces.sh: max / rms error at three evaluation counts (log-log interpolated) per variant."""
import collections, json, math, sys
runs = collections.OrderedDict()
for line in open(sys.argv[1]):
    r = json.loads(line); runs.setdefault((r["func"], r["d"]), collections.OrderedDict()).setdefault(r["variant"], []).append(r)
def at(tr, n, key):
    p = sorted({(t["evaluations"], max(t[key], 1e-16)) for t in tr})
    if n <= p[0][0]: return p[0][1]
    for (a, x), (b, y) in zip(p, p[1:]):
        if a <= n <= b and b > a:
            w = math.log(n / a) / math.log(b / a); return math.exp((1 - w) * math.log(x) + w * math.log(y))
    return p[-1][1]
V = ["gain", "product", "interp", "interpnew"]
print("Max error (rms error) of `interpolate` at 200 random points; cached functions, cc nodes, boundary offset 1.\n")
print("| function | d | evaluations | quad gain | quad gain x 1/new | **interp gain** | interp gain x 1/new | estimate / max error (interp) |"); print("|---" * 8 + "|")
ratio = collections.defaultdict(list)
for (f, d), tr in runs.items():
    hi = min(t[-1]["evaluations"] for t in tr.values())
    for n in (hi / 25, hi / 5, hi):
        c = {v: (at(tr[v], n, "max"), at(tr[v], n, "rms")) for v in V}
        if max(c[v][0] for v in V) > 1e-12:
            for v in V: ratio[("centred" if f in ("expc", "borehole") else "Genz", v)].append(c[v][0] / c["product"][0])
        print(f"| {f} | {d} | {n:.0f} | " + " | ".join(f"{c[v][0]:.1e} ({c[v][1]:.1e})" for v in V) + f" | {at(tr['interp'], n, 'estimate') / c['interp'][0]:.2g} |")
print("\nMax error relative to quad gain x 1/new (geometric mean of the rows above round-off):\n")
print("| group | " + " | ".join(V) + " |"); print("|---" * 5 + "|")
for g in ("Genz", "centred"): print(f"| {g} | " + " | ".join(f"{math.exp(sum(map(math.log, ratio[(g, v)])) / len(ratio[(g, v)])):.2g}" for v in V) + " |")
