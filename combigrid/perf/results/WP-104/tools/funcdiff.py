#!/usr/bin/env python3
"""Compares all functions of two libsgppcombigrid.so by a normalized instruction hash.

Prints functions whose code differs and that contain floating-point arithmetic (FMA / mul / add /
sub / div on xmm/ymm), with the counts of FMA and plain mul/add instructions in A and B.
usage: funcdiff.py LIB_A LIB_B
"""
import re
import subprocess
import sys
from collections import Counter

SUFFIX = re.compile(r"\.(lto_priv|isra|constprop|part|cold|localalias)\.?\d*")
FP = re.compile(r"^v?(fn?m(add|sub)\d*[sp]d|mul[sp]d|add[sp]d|sub[sp]d|div[sp]d)")


def functions(lib):
    out = subprocess.run(["objdump", "-d", "--no-show-raw-insn", "-C", "--insn-width=16", lib],
                         capture_output=True, text=True, check=True).stdout
    funcs, name, insns = {}, None, []
    for line in out.splitlines():
        m = re.match(r"^([0-9a-f]+) <(.*)>:$", line)
        if m:
            if name is not None:
                funcs.setdefault(name, []).append(insns)
            name, insns = SUFFIX.sub("", m.group(2)), []
            continue
        m = re.match(r"\s*[0-9a-f]+:\s+(\S.*)$", line)
        if m and name is not None:
            insns.append(m.group(1).split("<")[0].strip())
    if name is not None:
        funcs.setdefault(name, []).append(insns)
    return funcs


def norm(insns):
    return tuple(re.sub(r"\b(0x)?[0-9a-f]{4,}\b", "A", t) for t in insns)


def fp_counts(insns):
    c = Counter()
    for t in insns:
        mnem = t.split()[0]
        if FP.match(mnem):
            c["fma" if "fm" in mnem or "fnm" in mnem else "plain"] += 1
    return c


a, b = functions(sys.argv[1]), functions(sys.argv[2])
for name in sorted(set(a) & set(b)):
    ka = sorted(norm(i) for i in a[name])
    kb = sorted(norm(i) for i in b[name])
    if ka == kb:
        continue
    ca = sum((fp_counts(i) for i in a[name]), Counter())
    cb = sum((fp_counts(i) for i in b[name]), Counter())
    if not ca and not cb:
        continue
    print(f"A fma={ca['fma']:3d} plain={ca['plain']:3d} | B fma={cb['fma']:3d} "
          f"plain={cb['plain']:3d} | {len(a[name])}/{len(b[name])} copies | {name[:170]}")
only = [n for n in set(a) ^ set(b) if "quad" in n.lower() or "weight" in n.lower()]
print("quadrature-related functions only in one library:", len(only))
for n in sorted(only)[:20]:
    print("  ", "A" if n in a else "B", n[:170])
