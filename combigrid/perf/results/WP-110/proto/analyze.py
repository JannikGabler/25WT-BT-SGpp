#!/usr/bin/env python3
"""WP-110: compares indicators at equal DISTINCT points. Usage: analyze.py <campaign-dir> [max|rms] [distinct|requested] [mode-regex]
Per configuration and function: log-log interpolated error at 5 marks; reported is error(mode) / error(quad+n)
(geometric mean over marks and functions; < 1: better than the quadrature gain per new point)."""
import collections, glob, json, math, re, sys
runs = collections.defaultdict(list)
for p in glob.glob(sys.argv[1] + "/*.jsonl"):
    for line in open(p):
        r = json.loads(line); runs[(r["d"], r["nodes"], r["off"], r["f"], r["mode"])].append(r)
key = sys.argv[2] if len(sys.argv) > 2 else "max"
FLOOR = 1e-13
X = sys.argv[3] if len(sys.argv) > 3 else "distinct"
PAT = re.compile(sys.argv[4] if len(sys.argv) > 4 else "")
def interp(tr, n):
    pts = sorted({(t[X], max(t[key], FLOOR)) for t in tr})
    if n <= pts[0][0]: return pts[0][1]
    for (a, ea), (b, eb) in zip(pts, pts[1:]):
        if a <= n <= b:
            w = (math.log(n) - math.log(a)) / (math.log(b) - math.log(a)) if b > a else 1
            return math.exp((1 - w) * math.log(ea) + w * math.log(eb))
    return pts[-1][1]
cfgs = sorted({k[:3] for k in runs}); modes = sorted({k[4] for k in runs})
gm = lambda v: math.exp(sum(map(math.log, v)) / len(v)) if v else float("nan")
GEN = ("osc", "gauss", "ppeak", "cont", "corner"); CEN = ("expc", "tanh", "borehole")
for group, names in (("Genz (shifted)", GEN), ("centred / borehole", CEN)):
    print(f"\n## {key} error relative to quad+n, geometric mean over 5 marks of {X} points: {group}\n")
    print("| mode | " + " | ".join(f"d{c[0]} {c[1]} b{c[2]}" for c in cfgs) + " | all |"); print("|---" * (len(cfgs) + 2) + "|")
    for m in filter(PAT.search, modes):
        cells, allv = [], []
        for c in cfgs:
            v = []
            for f in names:
                ref, tr = runs.get((*c, f, "quad+n")), runs.get((*c, f, m))
                if not ref or not tr: continue
                hi = min(ref[-1][X], tr[-1][X]); lo = max(4 * c[0], hi / 100)
                marks = [lo * (hi / lo) ** (i / 4) for i in range(5)]
                v += [interp(tr, n) / interp(ref, n) for n in marks]
            cells.append(f"{gm(v):.2g}" if v else ""); allv += v
        print(f"| {m} | " + " | ".join(cells) + f" | {gm(allv):.2g} |")
