# WP-89: Python checks of SGCoreAttributes and of grids that no longer store the instruction.
# Run: LD_LIBRARY_PATH=<repo>/lib PYTHONPATH=<repo>/lib:<repo>/lib/pysgpp .venv/bin/python <this>
import gc
import math

import pysgpp as sg

failures = []


def check(cond, msg):
    if not cond:
        failures.append(msg)
    print(("ok   " if cond else "FAIL ") + msg)


def attrs(a):
    return (a.nDim(), a.getBoundaryLevelOffset(), [tuple(p) for p in a.getDomain()],
            list(a.getNodeFamilies()))


f = sg.SourceFunc(lambda x: math.exp(x[0]) * (1.0 + x[1] * x[1]))

# 1. SGCoreAttributes on its own
a = sg.SGCoreAttributes(3)
check(a.nDim() == 3 and a.getBoundaryLevelOffset() == 0, "default nDim / offset")
check([tuple(p) for p in a.getDomain()] == [(0.0, 1.0)] * 3, "default domain")
check(all(n == sg.getEquidistantNodes() for n in a.getNodeFamilies()), "default equidistant")
check(a.areNodesOfAllDimsNested(), "equidistant + doubling nested")
a.setDomain((-1.0, 2.0))
a.setNodeFamilyForDim(sg.getClenshawCurtisNodes(), 1)
check(abs(a.getVolumeOfDomain() - 27.0) < 1e-14, "volume after setDomain")
check(len(a.getUniqueNodeFamilies()) == 2, "unique node families")

# 2. Instructions are core attributes; copy constructor slices off the attributes
gi = sg.CompleteSGGenInstr(4, 2)
check(isinstance(gi, sg.SGCoreAttributes), "CompleteSGGenInstr is an SGCoreAttributes")
gi.setDomain([(0.0, 1.0), (-1.0, 1.0)])
gi.setNodeFamily(sg.getClenshawCurtisNodes())
gi.setBoundaryLevelOffset(1)
copy = sg.SGCoreAttributes(gi)
check(type(copy) is sg.SGCoreAttributes and attrs(copy) == attrs(gi), "SGCoreAttributes(genInstr)")
gi.setBoundaryLevelOffset(0)
check(copy.getBoundaryLevelOffset() == 1, "copy independent of instruction")
gi.setBoundaryLevelOffset(1)
check(not hasattr(gi, "clone"), "SGGenInstr has no clone")

# 3. Grids expose a copy of the core attributes
for Grid in (sg.SparseGrid, sg.DeltasSparseGrid):
    grid = Grid(gi)
    name = Grid.__name__
    check(not hasattr(grid, "getGenInstr"), name + " has no getGenInstr")
    ca = grid.getCoreAttributes()
    check(type(ca) is sg.SGCoreAttributes and attrs(ca) == attrs(gi), name + ".getCoreAttributes")
    ca.setDomain((5.0, 6.0))
    check(attrs(grid.getCoreAttributes()) == attrs(gi), name + ": setters on the copy do not change the grid")
    check(not hasattr(grid, "_genInstr"), name + " keeps no _genInstr")
    gi.setDomain((-3.0, 3.0))
    check(attrs(grid.getCoreAttributes())[2] == [(0.0, 1.0), (-1.0, 1.0)], name + ": later instruction changes ignored")
    gi.setDomain([(0.0, 1.0), (-1.0, 1.0)])


# 4. A grid outlives its MIVecSGGenInstr and the LvlMIVec
def build(Grid):
    mis = sg.LvlMIVec([[3, 0], [1, 2], [0, 3]])
    instr = sg.MIVecSGGenInstr(mis)
    instr.setNodeFamily(sg.getClenshawCurtisNodes())
    instr.setBoundaryLevelOffset(1)
    instr.setDomain([(-1.0, 2.0), (0.5, 1.5)])
    return Grid(instr)


for Grid in (sg.SparseGrid, sg.DeltasSparseGrid):
    grid = build(Grid)
    gc.collect()
    # Overwrite freed memory with new objects of the same kind
    junk = [sg.LvlMIVec([[7, 7], [7, 7]]) for _ in range(100)]
    reference = build(Grid)
    q, qr = sg.quadrature(f, grid), sg.quadrature(f, reference)
    p = sg.DataVector([0.3, 0.9])
    i, ir = sg.interpolate(f, p, grid), sg.interpolate(f, p, reference)
    l, lr = sg.interpolateLinear(f, p, grid), sg.interpolateLinear(f, p, reference)
    check(q == qr and i == ir and l == lr, Grid.__name__ + " outlives instruction and LvlMIVec")
    check([tuple(x) for x in grid.getCoreAttributes().getDomain()] == [(-1.0, 2.0), (0.5, 1.5)],
          Grid.__name__ + " keeps the domain")

# 5. Equality (SGCoreAttributes::operator==, pure virtual SGGenInstr::operator==)
c1, c2 = sg.SGCoreAttributes(2), sg.SGCoreAttributes(2)
check(c1 == c2 and not (c1 != c2), "SGCoreAttributes ==")
c2.setBoundaryLevelOffset(3)
check(c1 != c2, "SGCoreAttributes != after a change")
c2 = sg.SGCoreAttributes(2)
c1.setNodeFamily(sg.getClenshawCurtisNodes())
c2.setNodeFamily(sg.getSecondTypeChebyshevNodes())
check(c1 == c2, "CC and Cheb2 singletons compare equal")
check(sg.CompleteSGGenInstr(4, 2) == sg.CompleteSGGenInstr(4, 2), "CompleteSGGenInstr ==")
check(sg.CompleteSGGenInstr(4, 2) != sg.CompleteSGGenInstr(5, 2), "CompleteSGGenInstr maxLvl differs")
m1 = sg.LvlMIVec([[1, 0], [0, 1]])
m2 = sg.LvlMIVec([[1, 0], [0, 1]])
m3 = sg.LvlMIVec([[0, 1], [1, 0], [0, 0]])  # other order + dominated MI: same closure
m4 = sg.LvlMIVec([[2, 0], [0, 1]])
check(m1 == m2 and m1 != m3 and not (m1 != m2), "LvlMIVec sequence equality")
check(sg.MIVecSGGenInstr(m1) == sg.MIVecSGGenInstr(m2), "MIVecSGGenInstr equal content")
check(sg.MIVecSGGenInstr(m1) == sg.MIVecSGGenInstr(m3), "MIVecSGGenInstr same closure (order, dominated MI)")
check(sg.MIVecSGGenInstr(m1) != sg.MIVecSGGenInstr(m4), "MIVecSGGenInstr other closure")
check(sg.CompleteSGGenInstr(1, 2) != sg.MIVecSGGenInstr(m1), "different instruction classes unequal")
check(sg.SparseGrid(gi).getCoreAttributes() == sg.SGCoreAttributes(gi), "grid attributes == instruction attributes")
check(sg.SparseGrid(gi).getCoreAttributes() == gi and gi == sg.SparseGrid(gi).getCoreAttributes(),
      "mixed attributes / instruction compares the attributes (as in C++)")

print("FAILURES:", len(failures))
raise SystemExit(1 if failures else 0)
