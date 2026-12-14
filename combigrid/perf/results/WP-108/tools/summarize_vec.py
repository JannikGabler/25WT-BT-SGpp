#!/usr/bin/env python3
"""WP-108: table of the vector-valued refinement cases of perf_dimension_adaptive_refinement
(--json output, one record per line): per configuration one vector run (dar/vec/...) vs. m scalar
runs (dar/scalar_x_m/...): median refine time, evaluations, requested points, MIs, largest relative
error of the m integrals.

Usage: summarize_vec.py RUN.jsonl [> table.md]
"""
import json
import statistics
import sys


def main():
    records = {}
    for line in open(sys.argv[1]):
        line = line.strip()
        if not line.startswith("{"):
            continue
        r = json.loads(line)
        records[r["case"]] = r
    print("| config | m | vec time | m scalar time | ratio | vec evals | scalar evals | "
          "vec MIs | scalar MIs (sum) | max rel. error vec / scalar |")
    print("|---|---|---|---|---|---|---|---|---|---|")
    for name, vec in records.items():
        if not name.startswith("dar/vec/"):
            continue
        scalar = records.get(name.replace("dar/vec/", "dar/scalar_x_m/"))
        if scalar is None:
            continue
        parts = name.split("/")  # dar vec gauss cost cache dD mM nB
        config = "/".join(parts[3:6] + parts[7:])
        tv = statistics.median(vec["metrics"]["refine"])
        ts = statistics.median(scalar["metrics"]["refine"])
        cv, cs = vec["counters"], scalar["counters"]
        print(f"| {config} | {parts[6][1:]} | {tv * 1e3:.2f} ms | {ts * 1e3:.2f} ms | "
              f"{ts / tv:.2f}x | {cv['evaluations']:.0f} | {cs['evaluations']:.0f} | "
              f"{cv['mis']:.0f} | {cs['mis']:.0f} | "
              f"{cv['max_rel_error']:.1e} / {cs['max_rel_error']:.1e} |")


if __name__ == "__main__":
    main()
