#pragma once
#include "swig_handle_family.hpp"
namespace cg {
class Instr { public: Instr() : fam_(2, EquiNodes()) {}
  void setNodeFamily(const NodeFamily& f) { fam_.assign(2, f); }
  void setNodeFamilies(const std::vector<NodeFamily>& f) { fam_ = f; }
  const NodeFamily& getNodeFamilyForDim(size_t d) const { return fam_[d]; }
 private: std::vector<NodeFamily> fam_; };
inline double cpp() { Instr i; i.setNodeFamily(CCNodes()); i.setNodeFamilies({CCNodes(), EquiNodes()}); return i.getNodeFamilyForDim(0)->mid() + i.getNodeFamilyForDim(1)->mid(); }
}
