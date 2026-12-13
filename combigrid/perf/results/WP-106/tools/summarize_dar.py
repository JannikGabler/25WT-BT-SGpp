"""Table of perf_dimension_adaptive_refinement --json output (pipeline cases): median refine time
and the counters of the last sample. Usage: summarize_dar.py FILE.jsonl [...]"""
import json
import statistics
import sys

COLS = [("evaluations", "%8d"), ("requested", "%8d"), ("mis", "%6d"), ("rounds", "%4d"),
        ("indicator_share", "%5.2f"), ("begin_share", "%5.3f"), ("preparation_share", "%5.3f"), ("update_share", "%5.3f"),
        ("load_balance", "%5.2f"), ("par_batches", "%4d"), ("small_batches", "%4d"),
        ("duplicates", "%6d"), ("indicator_mib", "%6.2f")]

print("| case | refine ms | rel. error | " + " | ".join(c for c, _ in COLS) + " |")
print("|---" * (3 + len(COLS)) + "|")
for path in sys.argv[1:]:
    for line in open(path):
        if not line.startswith("{"):
            continue
        r = json.loads(line)
        c = r["counters"]
        cells = [(fmt % c[k]) if k in c else "-" for k, fmt in COLS]
        err = abs(r["result"] - r["exact"]) / abs(r["exact"])
        print("| %s | %.2f | %.1e | %s |" % (r["case"][4:], statistics.median(r["metrics"]["refine"]) * 1e3,
                                         err, " | ".join(cells)))
