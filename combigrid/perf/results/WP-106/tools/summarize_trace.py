"""N(eps) table of perf_dimension_adaptive_refinement trace output: per variant the real
evaluations and the cumulative wall time of the first step with |error| <= eps.
Usage: summarize_trace.py FILE.jsonl [...]"""
import json
import sys

EPS = [1e-3, 1e-4, 1e-5, 1e-6, 1e-8, 1e-10]

print("| trace | variant | " + " | ".join("eps %.0e: evals / s" % e for e in EPS) + " |")
print("|---" * (2 + len(EPS)) + "|")
for path in sys.argv[1:]:
    rows = [json.loads(l) for l in open(path) if l.startswith("{")]
    variants = []
    for r in rows:
        if r["variant"] not in variants:
            variants.append(r["variant"])
    name = path.rsplit("/", 1)[-1].replace("trace-", "").replace(".jsonl", "")
    for v in variants:
        steps = [r for r in rows if r["variant"] == v]
        cells = []
        for e in EPS:
            hit = next((r for r in steps if r["error"] <= e), None)
            cells.append("%d / %.3g" % (hit["evaluations"], hit["seconds"]) if hit else "-")
        print("| %s | %s | %s |" % (name, v, " | ".join(cells)))
