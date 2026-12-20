import t
i=t.Instr(); i.setNodeFamily(t.CCNodes()); print("object ok", i.getNodeFamilyForDim(1).mid(), "| ==", i.getNodeFamilyForDim(0)==t.NodeFamily(t.CCNodes()))
i.setNodeFamilies([t.NodeFamily(t.CCNodes()), t.NodeFamily(t.EquiNodes())]); print("list ok", i.getNodeFamilyForDim(1).mid())
o=t.QuadratureOptions(); o.keep=True; print("options ok", t.keeps(o), "| rule hidden", not hasattr(t.QuadratureOptions, "rule"))
