#!/usr/bin/env python3
"""WP-93: checks of the Python bindings of TensorGrid on node lines.

Usage (from the repo root, through the repo's .venv):
  PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp LD_LIBRARY_PATH=<repo>/lib \
      .venv/bin/python combigrid/perf/results/WP-93/python_checks.py

Checks:
- getDomainTensorGrid(i) / getUnitTensorGrid(i) .tensorGrid.getNodesPerDim(): bitwise the
  concatenation of the grid's getDomainNodes / getUnitNodes(dim, mi[dim]) (the values the old
  node copies had), for SparseGrid and DeltasSparseGrid, shifted and unit domains, offsets 0 / 1 /
  2; golden values of a small equidistant grid; nGPInDim / nodesInDim / getGPCntPerDim agree.
- A TensorGrid obtained from a grid stays valid after the grid (and a custom storage) are deleted.
- TensorGrid(lines, includeBoundary): counts, nodes, getLines(), includesBoundaryInDim, ==;
  invalid arguments raise; the raw-node constructors are gone (TypeError).
- Grid-point accessors (getGridPoint, getGridPoints, getGridPointAndMI) on a copied tensor grid.
Exit code 1 if any check fails.
"""
import gc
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
    return [dv[i] for i in range(dv.getSize())]


def bitwise_equal(a, b):
    return len(a) == len(b) and all(bits(x) == bits(y) for x, y in zip(a, b))


def make_instr(max_lvl, n_dim, family, domain, boundary):
    instr = pysgpp.CompleteSGGenInstr(max_lvl, n_dim)
    instr.setNodeFamily(family)
    instr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
    instr.setDomain(domain)
    instr.setBoundaryLevelOffset(boundary)
    return instr


def check_grid(grid, label):
    for on_domain in (True, False):
        for i in range(grid.nTG()):
            tg_data = grid.getDomainTensorGrid(i) if on_domain else grid.getUnitTensorGrid(i)
            tg = tg_data.tensorGrid
            mi = tg_data.mi
            expected = []
            for dim in range(grid.nDim()):
                nodes = (grid.getDomainNodes(dim, mi[dim]) if on_domain
                         else grid.getUnitNodes(dim, mi[dim]))
                expected += as_list(nodes)
                check(tg.nGPInDim(dim) == grid.nNodes(dim, mi[dim]), f"{label} nGPInDim {i} {dim}")
                check(bitwise_equal(as_list(tg.nodesInDim(dim)), as_list(nodes)),
                      f"{label} nodesInDim {i} {dim}")
                check(tg.getGPCntPerDim()[dim] == grid.nNodes(dim, mi[dim]),
                      f"{label} getGPCntPerDim {i} {dim}")
            check(bitwise_equal(as_list(tg.getNodesPerDim()), expected),
                  f"{label} getNodesPerDim {i} domain={on_domain}")


def main():
    eq, cc = pysgpp.getEquidistantNodes(), pysgpp.getClenshawCurtisNodes()
    shifted = pysgpp.HyperCubeArea([(-1.0, 3.0), (0.0, 1.0), (2.0, 2.5)])
    unit = pysgpp.HyperCubeArea([(0.0, 1.0)] * 3)
    for family in (eq, cc):
        for domain in (shifted, unit):
            for boundary in (0, 1, 2):
                instr = make_instr(3, 3, family, domain, boundary)
                check_grid(pysgpp.SparseGrid(instr), f"SG b{boundary}")
                check_grid(pysgpp.DeltasSparseGrid(instr), f"DSG b{boundary}")

    # Golden values: d = 2, equidistant, offset 1, dimension 0 on [-1, 3]
    sg = pysgpp.SparseGrid(make_instr(1, 2, eq, pysgpp.HyperCubeArea([(-1.0, 3.0), (0.0, 1.0)]),
                                      1))
    tg = sg.getDomainTensorGrid(pysgpp.LvlMI([1, 0])).tensorGrid
    check(as_list(tg.getNodesPerDim()) == [-1.0, 0.0, 1.0, 2.0, 3.0, 0.5], "golden nodes")
    check(as_list(tg.getGridPoint(3)) == [2.0, 0.5], "golden getGridPoint")
    points = tg.getGridPoints()
    check(points.getNrows() == 5 and points.get(4, 0) == 3.0, "golden getGridPoints")
    gp, mi = tg.getGridPointAndMI(1)
    check(as_list(gp) == [0.0, 0.5] and mi[0] == 1 and mi[1] == 0, "golden getGridPointAndMI")
    check(tg.includesBoundaryInDim(0) and not tg.includesBoundaryInDim(1), "boundary choice")

    # A tensor grid outlives its grid and a custom storage
    storage = pysgpp.NodeStorage(0, 0)
    grid = pysgpp.SparseGrid(make_instr(4, 2, cc, pysgpp.HyperCubeArea([(-2.0, 2.0), (0.0, 1.0)]),
                                        1), storage)
    copies = [grid.getDomainTensorGrid(i).tensorGrid for i in range(grid.nTG())]
    expected = [as_list(t.getNodesPerDim()) for t in copies]
    del grid, storage
    gc.collect()
    check(all(bitwise_equal(as_list(t.getNodesPerDim()), e) for t, e in zip(copies, expected)),
          "copies outlive grid and storage")

    # Construction from lines
    storage = pysgpp.NodeStorage()
    lines = storage.getLines([pysgpp.NodeLineKey(eq, 3), pysgpp.NodeLineKey(cc, 1, interval=(-2.0, 2.0))])
    tg = pysgpp.TensorGrid(lines, [True, False])
    check(tg.nDim() == 2 and tg.nGP() == 5, "lines constructor counts")
    check(as_list(tg.getNodesPerDim()) == [0.0, 0.25, 0.5, 0.75, 1.0, 0.0], "lines constructor nodes")
    check(len(tg.getLines()) == 2 and tg.getLines()[0].key() == lines[0].key(), "getLines")
    check(tg == pysgpp.TensorGrid(lines, [True, False]), "==")
    check(not (tg == pysgpp.TensorGrid(lines, [False, False])), "!=")
    check(pysgpp.TensorGrid().nDim() == 0 and pysgpp.TensorGrid().nGP() == 0, "default")
    for args in ((lines, [True]), (lines, [True, True, True])):
        try:
            pysgpp.TensorGrid(*args)
            check(False, f"invalid arguments accepted: {len(args[1])} choices")
        except RuntimeError:
            pass
    try:
        pysgpp.TensorGrid(pysgpp.LvlMI([1]), pysgpp.DataVector([0.5]))
        check(False, "raw-node constructor still exists")
    except TypeError:
        pass

    print("python checks:", "FAIL" if failures else "OK", f"({len(failures)} failures)")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
