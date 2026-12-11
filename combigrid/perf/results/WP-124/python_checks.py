"""WP-124 Python checks: generation API after the clean-up (run with the repo's .venv).

- the removed generation methods (genFullMIVec, genReducedMIVec, gen...MIVecWithCoeffs) and the
  C++-only members (genCTCoeffMIClosure, the coefficient strategy) are not bound;
- the generated multi-indices / coefficients are readable from the grids (getTensorGridMIs /
  getCoefficients, a new forwarder) and are those of the complete grid's closed form;
- instruction equality still works.
"""
import math

import pysgpp as p

removed = ["genFullMIVec", "genReducedMIVec", "genFullMIVecWithCoeffs", "genReducedMIVecWithCoeffs",
           "genCTCoeffMIClosure", "getCTCoeffStrategy", "setCTCoeffStrategy", "newCTCoeffStrategy"]
complete = p.CompleteSGGenInstr(4, 3)
for name in removed:
    assert not hasattr(complete, name), name
    assert not hasattr(p.SGGenInstr, name), name

# Generated tensor grids of a complete grid: |l|_1 in [L - d + 1, L], closed-form coefficients
L, d = 4, 3
sg = p.SparseGrid(complete)
mis, coeffs = sg.getTensorGridMIs(), sg.getCoefficients()
assert sg.nTG() == len(coeffs) == sum(math.comb(s + d - 1, d - 1) for s in range(L - d + 1, L + 1))
for i in range(sg.nTG()):
    q = L - sum(mis[i][k] for k in range(d))
    assert coeffs[i] == (-1) ** q * math.comb(d - 1, q), (i, coeffs[i])

# MIVec instruction: the same grid as the complete one from its maxima
maxima = p.LvlMIVec([[4, 0, 0], [0, 4, 0], [0, 0, 4], [2, 2, 0], [2, 0, 2], [0, 2, 2], [1, 1, 2],
                     [1, 2, 1], [2, 1, 1], [3, 1, 0], [3, 0, 1], [1, 3, 0], [0, 3, 1], [1, 0, 3],
                     [0, 1, 3]])
mivec = p.MIVecSGGenInstr(maxima)
assert p.SparseGrid(mivec).nTG() == sg.nTG()
assert p.DeltasSparseGrid(mivec).nTG() == p.DeltasSparseGrid(complete).nTG() == math.comb(L + d, d)
# getCoefficients (new forwarder): tuple of ints, also per selection
assert isinstance(coeffs, tuple)
assert len(sg.getCoefficients(p.TGSelection_All)) == math.comb(L + d, d)
assert sg.getCoefficients(p.TGSelection_NonZeroCoeff) == coeffs
for i in range(sg.nTG()):
    assert sg.getDomainTensorGrid(i).coefficient == coeffs[i]
assert complete == p.CompleteSGGenInstr(4, 3) and not (complete == p.CompleteSGGenInstr(3, 3))
print("WP-124 python checks: OK")
