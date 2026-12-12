# WP-126 Python checks: LvlMIVec is a plain container (the set operations and moveMI are gone),
# MIVecSGGenInstr equality is set equality of the closures, grids still expose their MIs.
import pysgpp

mis = pysgpp.LvlMIVec([[2, 0], [0, 1]])
assert len(mis) == 2 and mis.nDim() == 2 and list(mis[0]) == [2, 0]
for removed in ("downwardsClosure", "componentWiseMax", "paretoMaxima", "moveMI",
                "clearCachedValues"):
    assert not hasattr(mis, removed), removed
assert not mis.isDownwardsClosed()
assert pysgpp.LvlMIVec([[0, 0], [1, 0], [0, 1], [1, 0]]).isDownwardsClosed()  # duplicates allowed

mis.setMI(0, mis[1])  # replaces moveMI(dest, src)
assert list(mis[0]) == [0, 1]
assert mis == pysgpp.LvlMIVec([[0, 1], [0, 1]])

a = pysgpp.MIVecSGGenInstr(pysgpp.LvlMIVec([[2, 0], [0, 1]]))
b = pysgpp.MIVecSGGenInstr(pysgpp.LvlMIVec([[0, 1], [2, 0], [1, 0], [0, 1]]))
c = pysgpp.MIVecSGGenInstr(pysgpp.LvlMIVec([[2, 0], [0, 2]]))
assert a == b and a != c

grid = pysgpp.SparseGrid(a)
assert grid.getTensorGridMIs(pysgpp.TGSelection_All).nMI() == 4
assert grid.nTG() == 3  # c(2,0) = c(0,1) = 1, c(0,0) = -1, c(1,0) = 0
print("WP-126 python checks passed")
