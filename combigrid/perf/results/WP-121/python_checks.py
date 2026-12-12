# WP-121 Python checks (run with the repo .venv, LD_LIBRARY_PATH=lib, PYTHONPATH=lib:lib/pysgpp)
import gc
import pysgpp

mis = pysgpp.LvlMIVec([[2, 0], [1, 1]])
g = pysgpp.MIVecSGGenInstr(mis)
del mis
gc.collect()  # the instruction owns its closure: the input may go
other = pysgpp.MIVecSGGenInstr(pysgpp.LvlMIVec([[1, 1], [2, 0], [0, 1]]))
sg = pysgpp.SparseGrid(g)
assert sg.nTG() == 3 and g == other and not hasattr(g, "_miVec")
assert not hasattr(pysgpp, "computeCTCoeffs")
assert not pysgpp.LvlMIVec([[0, 0], [1, 0], [1, 1]]).isDownwardsClosed()
assert list(pysgpp.LvlMIVec([[0, 0], [1, 0], [0, 1]]).paretoMaxima(True)) == [1, 2]
print("WP-121 python checks OK")
