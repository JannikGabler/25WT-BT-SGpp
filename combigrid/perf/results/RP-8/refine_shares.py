#!/usr/bin/env python3
"""RP-8: refine/ phase shares per case and thread count from `perf.py run e2e --filter '^refine/'` JSONs.

Usage: refine_shares.py T1.json [T4.json ...]  (medians over the samples; ms)
Columns: total, refine, indicator / engine / update (share of refine), operator (refine/dsg: quadrature of a second
function on the refined DSG), teardown = total - setup - generation - refine - operator (destruction of grid, indicator and cache), nMI, peak RSS.
"""
import json
import statistics
import sys

print("| case | t | total ms | refine ms | indicator | engine | update | operator ms | teardown ms | nMI | rounds | RSS MiB |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|")
rows = {}
for path in sys.argv[1:]:
    d = json.load(open(path))
    for r in d["records"]:
        m = {k: statistics.median(v) * 1e3 for k, v in r["metrics"].items()}
        rows.setdefault(r["case"], []).append((d["threads"], m, r))
for case, lst in rows.items():
    for t, m, r in sorted(lst, key=lambda x: x[0]):
        ref = m["refine"]
        op = m.get("operator", 0.0)
        td = m["total"] - m["setup"] - m["generation"] - ref - op
        short = case.replace("refine/", "").replace("/cc-", "/").replace("/root/", "/").replace("/then-quad-osc/", "/tq/")
        print(f"| {short} | {t} | {m['total']:.1f} | {ref:.1f} | {100*m['indicator']/ref:.1f} % ({m['indicator']:.1f}) "
              f"| {100*m['engine']/ref:.1f} % ({m['engine']:.1f}) | {100*m['update']/ref:.1f} % ({m['update']:.1f}) "
              f"| {op:.1f} | {td:.1f} | {r['counters']['nMI']:.0f} | {r['counters']['rounds']:.0f} | {r['peak_rss_kib']/1024:.1f} |")
