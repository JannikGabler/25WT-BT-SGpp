#!/usr/bin/env python3
"""RP-8: glibc allocator experiment. Compares `perf.py run e2e` JSONs of rp-8 with the default allocator against runs with
GLIBC_TUNABLES=glibc.malloc.mmap_threshold=4294967296:glibc.malloc.trim_threshold=4294967296 (freed memory stays in
the heap instead of going back to the kernel). Medians over the processes / samples.

Usage: malloc_compare.py 'DEFAULT_GLOB' 'NOTRIM_GLOB' TITLE
"""
import glob
import json
import statistics
import sys


def load(pat):
    out = {}
    for f in sorted(glob.glob(pat)):
        for r in json.load(open(f))["records"]:
            m = r["metrics"]
            ph = m.get("refine", m.get("operator", [0]))
            out.setdefault(r["case"], []).append(
                (statistics.median(m["total"]), statistics.median(ph), statistics.median(m.get("generation", [0])),
                 r["peak_rss_kib"] / 1024))
    return out


A, B = load(sys.argv[1]), load(sys.argv[2])
print(f"{sys.argv[3]}\n")
print("| case | total default | total no-trim | ratio | refine / operator default → no-trim | generation default → "
      "no-trim | peak RSS default → no-trim |")
print("|---|---|---|---|---|---|---|")
sa = sb = 0.0
for c in A:
    med = lambda L, i: statistics.median(x[i] for x in L)
    a, b = med(A[c], 0), med(B[c], 0)
    sa += a
    sb += b
    print(f"| {c} | {a*1e3:.1f} ms | {b*1e3:.1f} ms | {a/b:.3f} | {med(A[c],1)*1e3:.1f} → {med(B[c],1)*1e3:.1f} ms "
          f"| {med(A[c],2)*1e3:.2f} → {med(B[c],2)*1e3:.2f} ms | {med(A[c],3):.1f} → {med(B[c],3):.1f} MiB |")
print(f"| **sum** | {sa:.3f} s | {sb:.3f} s | {sa/sb:.3f} | | | |")
