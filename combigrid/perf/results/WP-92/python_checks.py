#!/usr/bin/env python3
"""WP-92: checks of the Python bindings of the grids on the node storage.

Usage (from the repo root, through the repo's .venv):
  PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp LD_LIBRARY_PATH=<repo>/lib \
      .venv/bin/python combigrid/perf/results/WP-92/python_checks.py

Checks:
- SparseGrid / DeltasSparseGrid(genInstr) use the global storage; (genInstr, storage) a custom one;
  getNodeStorage() returns it (nLines() > 0, global untouched by a grid on a custom storage).
- Keep-alive: a custom storage deleted in Python stays alive while a grid uses it (the grid's
  nodes and operators still work, getNodeStorage() still answers); getNodeStorage() keeps the grid
  alive.
- getUnitNodes / getDomainNodes / nNodes / maxLvl: bitwise the family nodes / their fma mapping,
  per dimension incl. mixed families, unequal intervals, boundary offsets 0 / 1 / 2.
- Operators on grids with a custom storage give the same results as with the global one.
- The removed in-place DataVector overloads of the NodeFamily generators are gone (TypeError), the
  out-of-place variants work.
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


def bits(x):
    return struct.unpack("<Q", struct.pack("<d", x))[0]


def as_list(dv):
    # DataVector has no bounds-checked iteration protocol: index explicitly
    return [dv[i] for i in range(dv.getSize())]


def bitwise_equal(a, b):
    return len(a) == len(b) and all(bits(x) == bits(y) for x, y in zip(a, b))


def make_instr(max_lvl, families, domain, boundary):
    instr = pysgpp.CompleteSGGenInstr(max_lvl, len(families))
    getters = {"e": pysgpp.getEquidistantNodes, "c": pysgpp.getClenshawCurtisNodes,
               "h": pysgpp.getFirstTypeChebyshevNodes}
    for dim, letter in enumerate(families):
        instr.setNodeFamilyForDim(getters[letter](), dim)
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setDomain(domain)
    instr.setBoundaryLevelOffset(boundary)
    return instr


def doubling(lvl):
    # doublingLvl2GPCntFunction (a function pointer, not callable from Python)
    return 2 ** (lvl + 1) - 1


def expected_unit(instr, dim, lvl, delta):
    fam = instr.getNodeFamilyForDim(dim)
    n = doubling(lvl)
    off = instr.getBoundaryLevelOffset()
    if delta:
        m = doubling(lvl - 1) if lvl > 0 else 0
        return as_list(fam.genDeltaNodes(n, m, lvl == off))
    return as_list(fam.genNodes(n + (2 if lvl >= off else 0), lvl >= off))


def check_nodes(grid, instr, delta, label):
    for dim in range(grid.nDim()):
        lo, hi = instr.getDomainForDim(dim)
        max_lvl = max(t.mi[dim] for t in grid.getDomainTensorGrids())
        check(grid.maxLvl(dim) == max_lvl, f"{label}: maxLvl({dim})")
        for lvl in range(grid.maxLvl(dim) + 1):
            unit = expected_unit(instr, dim, lvl, delta)
            domain = [math.fma(u, hi - lo, lo) for u in unit]
            check(grid.nNodes(dim, lvl) == len(unit), f"{label}: nNodes({dim}, {lvl})")
            check(bitwise_equal(as_list(grid.getUnitNodes(dim, lvl)), unit),
                  f"{label}: unit nodes ({dim}, {lvl})")
            check(bitwise_equal(as_list(grid.getDomainNodes(dim, lvl)), domain),
                  f"{label}: domain nodes ({dim}, {lvl})")


def integrand(p):
    return math.exp(sum(p))


def main():
    glob = pysgpp.getGlobalNodeStorage()

    # Accessors on several configurations, global storage
    for boundary in (0, 1, 2):
        for families in ("e", "cec", "hce"):
            for unit in (True, False):
                domain = [(0.0, 1.0)] * len(families) if unit else \
                    [(-1.0 + 0.5 * d, 2.0 + d) for d in range(len(families))]
                instr = make_instr(4, families, domain, boundary)
                label = f"{families} b{boundary} unit {unit}"
                sg = pysgpp.SparseGrid(instr)
                check(int(sg.getNodeStorage().this) == int(glob.this), f"{label}: global storage")
                check_nodes(sg, instr, False, label + " sg")
                if "h" not in families:
                    check_nodes(pysgpp.DeltasSparseGrid(instr), instr, True, label + " dsg")

    # Custom storage: used exclusively, kept alive by the grid
    instr = make_instr(5, "ec", [(-0.25, 1.5), (0.0, 1.0)], 1)
    del sg  # the last grid of the loop above holds lines of the global storage
    gc.collect()
    n_global = glob.nLines()
    storage = pysgpp.NodeStorage()
    sg = pysgpp.SparseGrid(instr, storage)
    dsg = pysgpp.DeltasSparseGrid(instr, storage)
    check(glob.nLines() == n_global, "custom storage: global storage untouched")
    check(storage.nLines() > 0, "custom storage: lines")
    check(int(sg.getNodeStorage().this) == int(storage.this), "custom storage: getNodeStorage")
    n_custom = storage.nLines()
    expected_sg = pysgpp.quadrature(pysgpp.SourceFunc(integrand), pysgpp.SparseGrid(instr))
    expected_dsg = pysgpp.quadrature(pysgpp.SourceFunc(integrand), pysgpp.DeltasSparseGrid(instr))
    del storage
    gc.collect()
    check(sg.getNodeStorage().nLines() == n_custom, "keep-alive: storage alive after del")
    check(dsg.getNodeStorage().nLines() == n_custom, "keep-alive: storage alive (dsg)")
    check(pysgpp.quadrature(pysgpp.SourceFunc(integrand), sg) == expected_sg,
          "custom storage: SG quadrature equals the global one")
    check(pysgpp.quadrature(pysgpp.SourceFunc(integrand), dsg) == expected_dsg,
          "custom storage: DSG quadrature equals the global one")
    point = pysgpp.DataVector([0.3, 0.6])
    check(pysgpp.interpolate(pysgpp.SourceFunc(integrand), point, dsg) ==
          pysgpp.interpolate(pysgpp.SourceFunc(integrand), point, pysgpp.DeltasSparseGrid(instr)),
          "custom storage: DSG interpolation (index from the storage) equals the global one")
    check_nodes(sg, instr, False, "custom sg")
    check_nodes(dsg, instr, True, "custom dsg")

    # getNodeStorage keeps the grid (and through it the storage) alive
    st = pysgpp.SparseGrid(instr, pysgpp.NodeStorage()).getNodeStorage()
    gc.collect()
    check(st.nLines() > 0, "getNodeStorage keeps the grid alive")
    del st, sg, dsg
    gc.collect()

    # Removed in-place DataVector overloads
    fam = pysgpp.getClenshawCurtisNodes()
    out = pysgpp.DataVector(5)
    for name, args in (("genNodes", (5, out, True)), ("genNodesWithBoundary", (5, out)),
                       ("genNodesWithoutBoundary", (5, out)),
                       ("genNodes", (3, out, False, 2))):
        try:
            getattr(fam, name)(*args)
            check(False, f"{name}{args[0:1]}: in-place DataVector overload still exposed")
        except TypeError:
            pass
    check(fam.genNodes(5, True).getSize() == 5 and fam.genNodesWithoutBoundary(3).getSize() == 3 and
          fam.genNodesWithBoundary(5).getSize() == 5, "out-of-place generators")

    print("python checks:", "FAILED" if failures else "OK", f"({len(failures)} failures)")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
