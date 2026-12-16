#!/usr/bin/env python3
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org
"""WP-44: which hot functions of libsgppcombigrid.so (>= 2 % self time in any RP-7 e2e profile at
16 threads) are local symbols, i.e. can gain / lose the entry endbr64 when LTO partitioning
changes (exported symbols always have it)? usage: hot_symbols.py SNAPSHOT..."""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
hot = {}
for p in sorted((ROOT / "results/RP-7/profiles").glob("*-t16.txt")):
    for line in p.read_text().splitlines():
        m = re.match(r"\s*([\d.]+)%\s+\S+\s+libsgppcombigrid\.so\s+\[\.\]\s+(.*)$", line)
        if m and float(m.group(1)) >= 2.0:
            name = m.group(2).strip()
            hot[name] = max(hot.get(name, 0.0), float(m.group(1)))
for snap in sys.argv[1:]:
    lib = ROOT / ".work/snapshots" / snap / "lib/libsgppcombigrid.so"
    syms = subprocess.run(["nm", "-S", "-C", "--defined-only", str(lib)], capture_output=True,
                          text=True, check=True).stdout.splitlines()
    print(f"== {snap}")
    for name, pct in sorted(hot.items(), key=lambda kv: -kv[1]):
        key = name[:90]
        cand = [s.split(maxsplit=3) for s in syms if key in s and not s.endswith(".cold")]
        cand = [c for c in cand if len(c) == 4 and c[2] in "tTWw"]
        if not cand:
            print(f"  {pct:5.1f}%  (not found)  {key[:100]}")
            continue
        addr, _, typ, full = cand[0]
        dis = subprocess.run(["objdump", "-d", "--no-show-raw-insn", f"--start-address=0x{addr}",
                              f"--stop-address={int(addr, 16) + 8:#x}", str(lib)],
                             capture_output=True, text=True).stdout
        endbr = "endbr64" in dis
        kind = "local" if typ in "tw" else "global"
        priv = " lto_priv" if "lto_priv" in full else ""
        print(f"  {pct:5.1f}%  {kind:6s}{priv:9s} endbr={'Y' if endbr else 'n'}  {key[:100]}")
