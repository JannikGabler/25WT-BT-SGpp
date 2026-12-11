"""WP-125 Python checks: grids after the unified closure update (run with the repo's .venv).

- grids of complete and MIVec instructions have the closed-form / regular coefficients, readable
  through getCoefficients (now read from the closure) and the tensor-grid views, per selection;
- the removed / protected C++ members (assignTensorGrids, getClosure, updateClosureDependentData,
  getSGNodeHandler) are not bound;
- nodes and per-(dim, level) counts are unchanged accessors.
"""
import math

import pysgpp as p

L, d = 4, 3
complete = p.CompleteSGGenInstr(L, d)
for grid in (p.SparseGrid(complete), p.DeltasSparseGrid(complete)):
    for name in ["assignTensorGrids", "setTensorGrids", "tensorGridsUpdated", "getClosure",
                 "updateClosureDependentData", "getSGNodeHandler", "getSGNodesHandler"]:
        assert not hasattr(grid, name), name

sg = p.SparseGrid(complete)
mis, coeffs = sg.getTensorGridMIs(), sg.getCoefficients()
assert sg.nTG() == len(coeffs) == sum(math.comb(s + d - 1, d - 1) for s in range(L - d + 1, L + 1))
for i in range(sg.nTG()):
    q = L - sum(mis[i][k] for k in range(d))
    assert coeffs[i] == (-1) ** q * math.comb(d - 1, q), (i, coeffs[i])
    assert sg.getDomainTensorGrid(i).coefficient == coeffs[i]
allCoeffs = sg.getCoefficients(p.TGSelection_All)
assert len(allCoeffs) == math.comb(L + d, d) and allCoeffs[:sg.nTG()] == coeffs
assert all(c == 0 for c in allCoeffs[sg.nTG():])  # the c = 0 multi-indices after the others

# MIVec instruction (coefficients computed by the strategy): the same grid as the complete one
maxima = p.LvlMIVec([[4, 0, 0], [0, 4, 0], [0, 0, 4], [2, 2, 0], [2, 0, 2], [0, 2, 2], [1, 1, 2],
                     [1, 2, 1], [2, 1, 1], [3, 1, 0], [3, 0, 1], [1, 3, 0], [0, 3, 1], [1, 0, 3],
                     [0, 1, 3]])
mivec = p.SparseGrid(p.MIVecSGGenInstr(maxima))
assert mivec == sg and mivec.getCoefficients() == coeffs
dsg = p.DeltasSparseGrid(complete)
assert dsg.nTG() == math.comb(L + d, d) and len(dsg.getCoefficients()) == dsg.nTG()

# Nodes per (dimension, level): regular counts for the SG, maxima of the closure
for k in range(d):
    assert sg.maxLvl(k) == L
    assert [sg.nNodes(k, lvl) for lvl in range(L + 1)] == [2 ** (lvl + 1) - 1 + 2
                                                           for lvl in range(L + 1)]
print("WP-125 python checks: OK")
