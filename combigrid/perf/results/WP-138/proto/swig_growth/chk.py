import g
i = g.Instr(); i.setLvl2GPCntFunc(g.linearLvl2GPCntFunction)
print("set / get / ==", i.getLvl2GPCntFuncForDim(1) == g.linearLvl2GPCntFunction, i.getLvl2GPCntFuncForDim(1) == g.doublingLvl2GPCntFunction)
i.setLvl2GPCntFuncs([g.doublingLvl2GPCntFunction, g.linearLvl2GPCntFunction]); print("list", [f == g.linearLvl2GPCntFunction for f in i.getLvl2GPCntFuncs()])
print("callable (new)", g.doublingLvl2GPCntFunction(3))
