%module t
%{
#include "h.hpp"
%}
%include std_vector.i
%ignore cg::Shared::Shared(T);
%ignore cg::Shared::operator->;
%ignore cg::Shared::operator==;
%ignore cg::QuadRuleBase;
%ignore cg::QuadratureOptions::rule;
%include "f.hpp"
%extend cg::Shared<cg::NodeFamilyBase> {
  Shared(const cg::CCNodes& f) { return new cg::NodeFamily(f); }
  Shared(const cg::EquiNodes& f) { return new cg::NodeFamily(f); }
  bool __eq__(const cg::NodeFamily& o) const { return *$self == o; }
  double mid() const { return (*$self)->mid(); } }
%implicitconv cg::Shared<cg::NodeFamilyBase>;
%template(NodeFamily) cg::Shared<cg::NodeFamilyBase>;
%std_nodefconst_type(cg::Shared<cg::NodeFamilyBase>);
namespace std { %template(NodeFamilyVector) vector<cg::Shared<cg::NodeFamilyBase>>; }
%include "h.hpp"
