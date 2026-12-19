#!/usr/bin/env python3
"""WP-136 (WP-91 with the new names + clearGlobalCaches): checks of the Python bindings of the node cache and of the count-based NodeFamily
delta generators.

Usage (from the repo root, through the repo's .venv):
  PYTHONPATH=<pysgpp> LD_LIBRARY_PATH=<repo>/lib \
      .venv/bin/python combigrid/perf/results/WP-136/python_checks.py

Checks:
- NodeFamily: genDeltaNodes / genDeltaNodesWithBoundary / genDeltaNodesWithoutBoundary take the
  counts (nInnerNodes, nInnerNodesOfCoarserSet); values equal the regular nodes at the even
  positions (doubling) bitwise; (n, 0) == regular; non-nested pairs and m > n -> RuntimeError;
  getSuggestedNodeCacheKeepThreshold() == 0 for the built-in families; the in-place std::span overloads are
  not exposed (no opaque SwigPyObject arguments).
- NodeLineKey: keyword constructor and defaults, fields (interval as a tuple copy), ==, hash
  consistent with ==, isUnitLine / isDeltaLine / unitKey / nStoredNodes, usable as a dict key.
- NodeCache(keepThreshold=..., releaseThreshold=...), defaults 4096 / 2**20, getLine / getLines
  (list and tuple of keys), nodes(includeBoundary) -> DataVector copy, bitwise equal to the family
  generators; shifted interval == mapToDomain (fma) of the unit nodes; nLines / nRetainedLines /
  memoryBytes; clear() keeps held lines valid; threshold setters re-classify; invalid keys ->
  RuntimeError and the storage stays usable; a line outlives its storage (del storage); key() keeps
  its line alive; getGlobalNodeCache() is one object (non-owning) and works.
Exit code 1 if any check fails.
"""
import gc
import math
import struct
import sys

import pysgpp

failures = []


def check(cond, msg):
    if not cond:
        failures.append(msg)
        print("FAIL:", msg)


def tolist(v):
    # DataVector has no __iter__ (list(v) reads past the end): index explicitly.
    return [v[i] for i in range(len(v))]


def bits(x):
    return struct.unpack("<Q", struct.pack("<d", x))[0]


def bitwise_equal(a, b):
    return len(a) == len(b) and all(bits(x) == bits(y) for x, y in zip(a, b))


def raises(fn, exc=RuntimeError):
    try:
        fn()
    except exc:
        return True
    return False


equi = pysgpp.getEquidistantNodes()
cc = pysgpp.getClenshawCurtisNodes()
cheb1 = pysgpp.getFirstTypeChebyshevNodes()
doubling = pysgpp.doublingLvl2GPCntFunction


def n_of(lvl):
    return 2 ** (lvl + 1) - 1


# --- NodeFamily: count-based delta generators -------------------------------------------------
for fam, name in ((equi, "equi"), (cc, "cc")):
    for lvl in range(0, 12):
        n, m = n_of(lvl), (n_of(lvl - 1) if lvl > 0 else 0)
        regular = tolist(fam.genNodesWithoutBoundary(n))
        delta = tolist(fam.genDeltaNodesWithoutBoundary(n, m))
        check(bitwise_equal(delta, regular[0::2]), f"{name} L{lvl}: delta == regular[0::2]")
        with_b = tolist(fam.genDeltaNodesWithBoundary(n, m))
        check(with_b[0] == 0.0 and with_b[-1] == 1.0 and bitwise_equal(with_b[1:-1], delta),
              f"{name} L{lvl}: delta with boundary")
        check(bitwise_equal(tolist(fam.genDeltaNodes(n, m, True)), with_b),
              f"{name} L{lvl}: genDeltaNodes(.., True)")
        check(bitwise_equal(tolist(fam.genDeltaNodes(n, m, False)), delta),
              f"{name} L{lvl}: genDeltaNodes(.., False)")
for fam, name in ((equi, "equi"), (cc, "cc"), (cheb1, "cheb1")):
    check(bitwise_equal(tolist(fam.genDeltaNodesWithoutBoundary(9, 0)),
                        tolist(fam.genNodesWithoutBoundary(9))), f"{name}: (n, 0) == regular")
    check(raises(lambda: fam.genDeltaNodesWithoutBoundary(3, 7)), f"{name}: m > n raises")
    check(fam.getSuggestedNodeCacheKeepThreshold() == 0, f"{name}: suggested keep threshold 0")
check(raises(lambda: equi.genDeltaNodesWithoutBoundary(7, 2)), "equi (7, 2) not nested raises")
check(raises(lambda: cheb1.genDeltaNodesWithoutBoundary(7, 3)), "cheb1 (7, 3) raises")
check(len(tolist(cc.genDeltaNodesWithoutBoundary(8, 2))) == 6, "cc (8, 2): tripling-type pair nested")
# The old level-based signature is gone (lvl, Lvl2GPCntFunc): a function pointer is no count
check(raises(lambda: equi.genDeltaNodesWithoutBoundary(2, doubling), (TypeError, RuntimeError)),
      "level-based signature rejected")

# --- NodeLineKey -----------------------------------------------------------------------------
k = pysgpp.NodeLineKey(cc, 7)
check(k.nInnerNodes == 7 and k.nInnerNodesOfCoarserSet == 0, "key defaults (counts)")
check(tuple(k.interval) == (0.0, 1.0), "key default interval")
check(k.isUnitLine() and not k.isDeltaLine() and k.nStoredNodes() == 9, "key queries")
kd = pysgpp.NodeLineKey(nodeFamily=cc, nInnerNodes=7, nInnerNodesOfCoarserSet=3,
                        interval=(-0.5, 1.25))
check(kd.isDeltaLine() and not kd.isUnitLine() and kd.nStoredNodes() == 6, "keyword key")
check(tuple(kd.interval) == (-0.5, 1.25), "interval tuple")
iv = kd.interval
del kd
gc.collect()
check(tuple(iv) == (-0.5, 1.25), "interval is a copy (survives the key)")
k2 = pysgpp.NodeLineKey(cc, 7, 0, (0.0, 1.0))
check(k == k2 and hash(k) == hash(k2), "== and hash")
check(not (k == pysgpp.NodeLineKey(equi, 7)), "different family !=")
check(not (k == pysgpp.NodeLineKey(cc, 7, 0, (-0.0, 1.0))), "-0.0 bound differs bitwise")
d = {k: 1}
check(d.get(k2) == 1, "dict key")
ku = pysgpp.NodeLineKey(cc, 7, 3, (2.0, 3.0)).unitKey()
check(ku == pysgpp.NodeLineKey(cc, 7, 3), "unitKey")
check(raises(lambda: pysgpp.NodeLineKey(cc, 3, 7).nStoredNodes()), "nStoredNodes m > n raises")
k.interval = (2.0, 3.5)
check(tuple(k.interval) == (2.0, 3.5) and not k.isUnitLine(), "interval setter")

# --- NodeCache ---------------------------------------------------------------------------
s = pysgpp.NodeCache()
check(s.getKeepThreshold() == 4096 and s.getReleaseThreshold() == 2 ** 20, "default thresholds")
s2 = pysgpp.NodeCache(keepThreshold=10, releaseThreshold=100)
check(s2.getKeepThreshold() == 10 and s2.getReleaseThreshold() == 100, "keyword thresholds")
check(pysgpp.NodeCache(20).getKeepThreshold() == 20, "positional threshold")
check(s.nLines() == 0, "empty storage")

keys = [pysgpp.NodeLineKey(fam, n_of(lvl), (n_of(lvl - 1) if (delta and lvl > 0) else 0), iv)
        for fam in (equi, cc) for lvl in range(0, 13) for delta in (False, True)
        for iv in ((0.0, 1.0), (-0.5, 1.25))]
lines = s.getLines(keys)
check(len(lines) == len(keys), "getLines size")
lines_t = s.getLines(tuple(keys[:3]))
check(len(lines_t) == 3, "getLines from a tuple")
for key, line in zip(keys, lines):
    fam = key.nodeFamily
    n, m = key.nInnerNodes, key.nInnerNodesOfCoarserSet
    ref = tolist(fam.genDeltaNodesWithBoundary(n, m) if m > 0 else fam.genNodesWithBoundary(n + 2))
    lo, hi = tuple(key.interval)
    if (lo, hi) != (0.0, 1.0):
        ref = [math.fma(x, hi - lo, lo) for x in ref]
    nodes = tolist(line.nodes(True))
    check(bitwise_equal(nodes, ref), f"line nodes bitwise n={n} m={m} iv={lo},{hi}")
    check(bitwise_equal(tolist(line.nodes(False)), ref[1:-1]), f"inner view n={n} m={m}")
    check(line.nStoredNodes() == len(ref) and line.key() == key, f"line queries n={n}")
check(s.nLines() >= len(keys) // 2, "lines live while held")

retained_before = s.nRetainedLines()
check(retained_before > 0, "small unit lines retained")
check(s.memoryBytes() > 8 * sum(l.nStoredNodes() for l in lines[:1]), "memoryBytes")
held = s.getLine(pysgpp.NodeLineKey(cc, 15))
s.clear()
check(s.nRetainedLines() == 0, "clear drops retained lines")
check(tolist(held.nodes(True))[0] == 0.0, "held line valid after clear")
del lines, lines_t, line  # (the loop variable holds the last line)
gc.collect()
check(s.nLines() == 1, f"only the held line is alive after clear (got {s.nLines()})")

s.setKeepThreshold(0)
s.getLine(pysgpp.NodeLineKey(equi, 3))
check(s.nRetainedLines() == 0, "K = 0: nothing retained")
s.setKeepThreshold(4096)
s.getLine(pysgpp.NodeLineKey(equi, 3))
check(s.nRetainedLines() >= 1, "K = 4096: small line retained")
s.setReleaseThreshold(3)
check(s.nRetainedLines() == 0, "R = 3 re-classifies")
s.setReleaseThreshold(2 ** 20)

check(raises(lambda: s.getLine(pysgpp.NodeLineKey(equi, 7, 2))), "non-nested key raises")
check(raises(lambda: s.getLines([pysgpp.NodeLineKey(cc, 2 ** 16 - 1), pysgpp.NodeLineKey(equi, 7, 2)])),
      "batch with an invalid key raises")
check(len(tolist(s.getLine(pysgpp.NodeLineKey(equi, 7, 3)).nodes(True))) == 6, "usable after errors")

# A line outlives its storage; key() keeps the line alive
tmp = pysgpp.NodeCache()
line = tmp.getLine(pysgpp.NodeLineKey(cc, 1023, 511, (2.0, 3.0)))
key_ref = line.key()
del tmp
gc.collect()
check(len(tolist(line.nodes(True))) == 514, "line outlives a deleted storage")
del line
gc.collect()
check(key_ref.nInnerNodes == 1023 and key_ref.nInnerNodesOfCoarserSet == 511, "key() keep-alive")

g1 = pysgpp.getGlobalNodeCache()
g2 = pysgpp.getGlobalNodeCache()
gl = g1.getLine(pysgpp.NodeLineKey(cc, 3))
check(bitwise_equal(tolist(gl.nodes(True)), tolist(cc.genNodesWithBoundary(5))), "global storage")
check(g2.nLines() >= 1, "global storage is one object")
del g1
gc.collect()
check(g2.getLine(pysgpp.NodeLineKey(cc, 3)).nStoredNodes() == 5, "global proxy is non-owning")

# No opaque std::span arguments exposed
check(not raises(lambda: equi.genNodes(5, True), Exception), "genNodes(n, includeBoundary)")
check(raises(lambda: pysgpp.NodeLine(), (TypeError, AttributeError, RuntimeError)),
      "no null NodeLine from Python")

# clearGlobalCaches: clears the global cache only; held lines stay valid
custom = pysgpp.NodeCache()
custom.getLine(pysgpp.NodeLineKey(cc, 3))
instr = pysgpp.CompleteSGGenInstr(3, 2)
grid = pysgpp.SparseGrid(instr)
check(pysgpp.getGlobalNodeCache().nRetainedLines() >= 1, "global cache in use")
pysgpp.clearGlobalCaches()
check(pysgpp.getGlobalNodeCache().nRetainedLines() == 0, "clearGlobalCaches")
check(custom.nRetainedLines() == 1, "clearGlobalCaches keeps custom caches")
check(bitwise_equal(tolist(gl.nodes(True)), tolist(cc.genNodesWithBoundary(5))), "held line")
check(grid.getNodeCache().nLines() >= 1, "lines of a grid stay alive")

# The old names are gone, the internals are not wrapped
for name in ("NodeStorage", "getGlobalNodeStorage", "SharedCache", "NodeLineData"):
    check(not hasattr(pysgpp, name), f"{name} is not exposed")
check(not hasattr(pysgpp.SparseGrid, "getNodeStorage"), "getNodeStorage is not exposed")

print(f"python checks: {len(failures)} failure(s)")
sys.exit(1 if failures else 0)
