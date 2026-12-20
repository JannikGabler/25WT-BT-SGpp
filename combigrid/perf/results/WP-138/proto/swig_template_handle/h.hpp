#pragma once
#include "f.hpp"
namespace cg {
class Instr { public: Instr() : fam_(2, EquiNodes()) {}
  void setNodeFamily(const NodeFamily& f) { fam_.assign(2, f); }
  void setNodeFamilies(const std::vector<NodeFamily>& f) { fam_ = f; }
  const NodeFamily& getNodeFamilyForDim(size_t d) const { return fam_[d]; }
 private: std::vector<NodeFamily> fam_; };
inline bool keeps(const QuadratureOptions& o = {}) { return o.keep && !o.rule; }
}
