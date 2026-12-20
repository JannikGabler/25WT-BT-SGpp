import t
print("cpp", t.cpp()); i=t.Instr(); i.setNodeFamily(t.CCNodes()); print("setNodeFamily(CCNodes()) ->", i.getNodeFamilyForDim(1).mid())
print("==", i.getNodeFamilyForDim(0)==t.NodeFamily(t.CCNodes()))
for v in ([t.CCNodes(), t.EquiNodes()], [t.NodeFamily(t.CCNodes()), t.NodeFamily(t.EquiNodes())]):
  try: i.setNodeFamilies(v); print("list ok", i.getNodeFamilyForDim(1).mid())
  except Exception as e: print("list", type(e).__name__)
