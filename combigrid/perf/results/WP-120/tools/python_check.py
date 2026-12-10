import pysgpp as p
g = p.CompleteSGGenInstr(4, 2)
sg, dsg = p.SparseGrid(g), p.DeltasSparseGrid(g)
A, N = p.TGSelection_All, p.TGSelection_NonZeroCoeff
print("SG nTG", sg.nTG(), sg.nTG(N), sg.nTG(A), "len", len(sg), "default", sg.getDefaultTGSelection() == N)
print("DSG nTG", dsg.nTG(), dsg.nTG(N), dsg.nTG(A), dsg.getDefaultTGSelection() == A)
mis = sg.getTensorGridMIs(); allMis = sg.getTensorGridMIs(A)
print("MIs", mis.nMI(), allMis.nMI(), type(mis).__name__)
del sg  # copies outlive the grid
print("copy alive", allMis[allMis.nMI() - 1])
sg = p.SparseGrid(g)
zero = sg.getTensorGridMIs(A)[sg.nTG(A) - 1]
print("c=0 MI default lookup:", sg.getDomainTensorGrid(zero), "| All:", sg.getDomainTensorGrid(zero, A).coefficient)
print("tuples", len(sg.getDomainTensorGrids()), len(sg.getUnitTensorGrids(A)), "idx beyond prefix coeff", sg.getUnitTensorGrid(sg.nTG(A) - 1).coefficient)
print("eq", sg == p.SparseGrid(g))
