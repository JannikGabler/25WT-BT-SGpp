#!/usr/bin/env python3
"""WP-128: tables of the gate_sweep outputs (one table per file: per case and OpenBLAS setting,
the median per gate value and thread count, and the ratio of each value to the first one)."""
import collections
import re
import sys

PAT = re.compile(r"blas=(\S+) (\S+) d(\d+) L(\d+) n(\d+) (\S+) (\S+) gate=(\S+) t=(\d+) size=(\d+) "
                 r"median_us=([\d.]+) min_us=([\d.]+)")


def name(v):
    return "serial" if v == "1000000000000" else v


for path in sys.argv[1:]:
    rows = collections.OrderedDict()
    gates = []
    for line in open(path):
        m = PAT.match(line.strip())
        if not m:
            continue
        blas, kind, d, L, n, cost, var, gate, t, size, med, mn = m.groups()
        key = (kind, d, L, n, cost, size, blas)
        rows.setdefault(key, {})[(gate, int(t))] = float(med)
        if gate not in gates:
            gates.append(gate)
    print(f"## {path}\n")
    ths = sorted({t for r in rows.values() for (_, t) in r})
    hdr = "| case | size | blas | " + " | ".join(
        f"{name(g)} t{t}" for t in ths for g in gates) + " |"
    print(hdr)
    print("|" + "---|" * (3 + len(ths) * len(gates)))
    for (kind, d, L, n, cost, size, blas), r in rows.items():
        case = f"{kind} d{d} L{L}" + (f" n{n}" if n != "0" else "") + (
            f" {cost}" if cost != "cheap" else "")
        cells = []
        for t in ths:
            for g in gates:
                v = r.get((g, t))
                cells.append("-" if v is None else (f"{v / 1000:.2f} ms" if v >= 1000 else
                                                    f"{v:.1f} us"))
        print(f"| {case} | {size} | {blas} | " + " | ".join(cells) + " |")
    print()
