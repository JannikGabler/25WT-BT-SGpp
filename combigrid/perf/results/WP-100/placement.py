#!/usr/bin/env python3
# Copyright (C) 2008-today The SG++ project
# This file is part of the SG++ project. For conditions of distribution and
# use, please see the copyright notice provided with SG++ or at
# sgpp.sparsegrids.org
"""WP-100: code placement of the hot loops in a snapshot's libsgppcombigrid.so.

For each hot function (scalar DSG row loop, scalar SG weighted-sum loop, ...) prints: symbol
suffix (.lto_priv), address, endbr64 at the entry, size, the innermost loop that contains the
source-function calls (indirect `call *`) -- its head address, offset mod 32 / 64 and length --
and a hash of the instruction bytes with relative branch/call targets made function-relative
(identical hash = identical code at another address).

usage: placement.py SNAPSHOT_OR_LIB [...]
"""
import hashlib
import re
import subprocess
import sys
from pathlib import Path

SNAPS = Path(__file__).resolve().parents[2] / ".work" / "snapshots"
FUNCS = {
    "dsg_row_loop": re.compile(r"forEachGPWithGlobalWeight.*ScalarValues"),
    "sg_sumOverRows": re.compile(r"sumOverRowsINS0_4misc12ScalarValues"),
}


def lib_of(arg):
    p = Path(arg)
    if p.is_file():
        return p
    return SNAPS / arg / "lib" / "libsgppcombigrid.so"


def symbols(lib):
    out = subprocess.run(["nm", "-S", "--defined-only", str(lib)], capture_output=True,
                         text=True, check=True).stdout
    res = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) != 4 or parts[2] not in "tT" or parts[3].endswith(".cold"):
            continue
        for key, rx in FUNCS.items():
            if rx.search(parts[3]):
                addr, size = int(parts[0], 16), int(parts[1], 16)
                res.setdefault(key, (addr, size, parts[3]))
    return res


def disasm(lib, start, size):
    out = subprocess.run(["objdump", "-d", "--no-show-raw-insn", "--insn-width=16",
                          f"--start-address={start:#x}", f"--stop-address={start + size:#x}",
                          str(lib)], capture_output=True, text=True, check=True).stdout
    insns = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(\S.*)$", line)
        if m:
            insns.append((int(m.group(1), 16), m.group(2).split("<")[0].strip()))
    return insns


def raw_hash(lib, start, size, insns):
    """Hash of the mnemonics with function-relative targets (addresses outside -> 'ext')."""
    h = hashlib.sha1()
    for addr, text in insns:
        def rel(m):
            t = int(m.group(0), 16)
            return f"+{t - start:#x}" if start <= t < start + size else "ext"
        h.update(re.sub(r"\b[0-9a-f]{4,}\b", rel, text).encode())
    return h.hexdigest()[:10]


def hot_loop(insns):
    calls = [a for a, t in insns if t.startswith("call") and "*" in t]
    best = None
    for addr, text in insns:
        m = re.match(r"j\w+\s+([0-9a-f]+)$", text)
        if not m:
            continue
        tgt = int(m.group(1), 16)
        if tgt >= addr:
            continue
        n = sum(1 for c in calls if tgt <= c <= addr)
        if n == 0:
            continue
        if best is None or (addr - tgt) < (best[1] - best[0]):
            best = (tgt, addr)
    return best


def report(arg):
    lib = lib_of(arg)
    syms = symbols(lib)
    rows = []
    for key in FUNCS:
        if key not in syms:
            rows.append(f"{arg:28s} {key:15s} missing")
            continue
        addr, size, name = syms[key]
        insns = disasm(lib, addr, size)
        endbr = insns and insns[0][1].startswith("endbr64")
        loop = hot_loop(insns)
        lp = (f"loop {loop[0]:#x} (+{loop[0] - addr:#x}) %32={loop[0] % 32:2d} %64={loop[0] % 64:2d}"
              f" %4K={loop[0] % 4096:#05x} len={loop[1] - loop[0]}") if loop else "loop ?"
        priv = "lto_priv" if ".lto_priv" in name else "-"
        rows.append(f"{arg:28s} {key:15s} {addr:#x} size={size:#x} {priv:8s} "
                    f"endbr={'Y' if endbr else 'n'} {lp} hash={raw_hash(lib, addr, size, insns)}")
    return rows


if __name__ == "__main__":
    for a in sys.argv[1:]:
        print("\n".join(report(a)))
