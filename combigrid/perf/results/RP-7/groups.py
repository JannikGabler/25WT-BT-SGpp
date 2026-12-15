#!/usr/bin/env python3
"""Per-group progress for RP-7 (adapted from RP-6/groups.py).

Usage: groups.py CUM.json DIRECT.json [REFINE.json]
  CUM.json    = `ab e2e baseline rp-7` (A = baseline, B = rp-7; full suite incl. expensive/, refine/)
  DIRECT.json = `ab e2e rp-6 rp-7`     (A = rp-6,     B = rp-7; same session)
  REFINE.json = optional `ab e2e WP-95-after rp-7 --filter '^refine/'`
Groups: quad/sg, quad/dsg, interp/sg, interp/dsg, interplin/sg, interplin/dsg, mivec, expensive
(judged), expensive cached, refine (cheap), refine expensive (c1us / c100us). Groups without
baseline values are reported absolute. The suite share and the "all" line cover the 48 cheap
operator cases only (as at RP-6).
"""
import json
import math
import re
import statistics
import sys


def table(path):
    out = {}
    for key, recs in json.load(open(path))["data"].items():
        side, case = key.split("|", 1)
        out.setdefault(case, {})[side] = recs
    return out


def med(recs, metric="total"):
    vals = [r["metrics"][metric][0] for r in recs if metric in r["metrics"]]
    return statistics.median(vals) if vals else float("nan")


def rss(recs):
    return statistics.median(r["peak_rss_kib"] for r in recs) / 1024


def group(case):
    p = case.split("/")
    if p[0] == "expensive":
        return "expensive cached" if case.endswith("-cached") else "expensive"
    if p[0] == "refine":
        return "refine" if case.endswith("/cheap") else "refine expensive"
    return "mivec" if p[0] == "mivec" else f"{p[0]}/{p[1]}"


def dim(case):
    return int(re.search(r"/d(\d+)/", case).group(1))


C, D = table(sys.argv[1]), table(sys.argv[2])
R = table(sys.argv[3]) if len(sys.argv) > 3 else {}
groups = ["quad/sg", "quad/dsg", "interp/sg", "interp/dsg", "interplin/sg", "interplin/dsg",
          "mivec"]
own = ["expensive", "expensive cached", "refine", "refine expensive"]
keys = groups + ["common", "all"] + own
agg = {g: dict(a=0, b=0, r6=0, b6=0, a7=0, b7=0, n=0, lr=[], lr6=[]) for g in keys}
for case, s in C.items():
    g = group(case)
    b = med(s["B"])
    a = med(s["A"]) if "A" in s else None
    d = D.get(case)
    if d is None or "A" not in d:
        d = R.get(case)
    sep = g in own
    for key in (g,) + (() if sep else ("all",)) + (("common",) if a is not None else ()):
        x = agg[key]
        x["n"] += 1
        x["b"] += b
        if a is not None:
            x["a"] += a
            x["lr"].append(math.log(rss(s["B"]) / rss(s["A"])))
            if dim(case) >= 7:
                x["a7"] += a
                x["b7"] += b
        if d is not None and "A" in d:
            x["r6"] += med(d["A"])
            x["b6"] += med(d["B"])
            x["lr6"].append(math.log(rss(d["B"]) / rss(d["A"])))
total = agg["all"]["b"]
print("| group | cases | baseline | rp-6 / WP-95-after (direct A) | rp-7 (direct B) | rp-7 (cum. B) "
      "| baseline → rp-7 | direct A → rp-7 | d ≥ 7: baseline → rp-7 | peak RSS geomean "
      "baseline → rp-7 | direct A → rp-7 | share of rp-7 suite |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|")
for g in keys:
    x = agg[g]
    sp = f"{x['a'] / x['b']:.3f}x" if x["a"] else "–"
    s6 = f"{x['r6'] / x['b6']:.3f}x" if x["b6"] else "–"
    d7 = f"{x['a7']:.2f} → {x['b7']:.2f} s ({x['a7'] / x['b7']:.2f}x)" if x["a7"] else "–"
    gm = f"{math.exp(statistics.mean(x['lr'])):.3f}" if x["lr"] else "–"
    gm6 = f"{math.exp(statistics.mean(x['lr6'])):.3f}" if x["lr6"] else "–"
    sh = "–" if g in own else f"{100 * x['b'] / total:.1f} %"
    print(f"| {g} | {x['n']} | {x['a']:.3f} s | {x['r6']:.3f} s | {x['b6']:.3f} s | {x['b']:.3f} s "
          f"| {sp} | {s6} | {d7} | {gm} | {gm6} | {sh} |")
b0 = sum(med(s["B"]) for c, s in C.items() if c.startswith("quad/dsg") and "/b0/" in c)
b1 = sum(med(s["B"]) for c, s in C.items() if c.startswith("quad/dsg") and "/b1/" in c)
print(f"\nquad/dsg b0 {b0:.3f} s ({100*b0/total:.1f} %), b1 {b1:.3f} s ({100*b1/total:.1f} %)")
print("\n| case | direct A | rp-7 | direct A → rp-7 (ratio of medians) | gen rp-7 | op / refine rp-7 "
      "| peak RSS baseline → direct A → rp-7 |")
print("|---|---|---|---|---|---|---|")
for case, s in sorted(C.items(), key=lambda kv: -med(kv[1]["B"])):
    d = D.get(case)
    if d is None or "A" not in d:
        d = R.get(case)
    has = d is not None and "A" in d
    b = med(s["B"])
    r6 = med(d["A"]) if has else None
    b6 = med(d["B"]) if has else None
    ra = f"{rss(s['A']):.1f} → " if "A" in s else ""
    rr = f"{rss(d['A']):.1f} → " if has else ""
    op = med(s["B"], "refine" if case.startswith("refine/") else "operator")
    print(f"| {case} | {f'{r6:.3f}' if r6 else '–'} | {b:.3f} | {f'{r6 / b6:.3f}x' if has else '–'} "
          f"| {med(s['B'], 'generation') * 1e3:.2f} ms | {op:.3f} "
          f"| {ra}{rr}{rss(s['B']):.1f} MiB |")
