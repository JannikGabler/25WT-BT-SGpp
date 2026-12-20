%module t
%{
#include "swig_handle.hpp"
%}
%include std_vector.i
%implicitconv cg::NodeFamily;
%ignore cg::NodeFamily::operator->;
%include "swig_handle_family.hpp"
%extend cg::NodeFamily { %template(NodeFamily) NodeFamily<cg::CCNodes>; %template(NodeFamily) NodeFamily<cg::EquiNodes>;
  double mid() const { return (*$self)->mid(); } }
%std_nodefconst_type(cg::NodeFamily);
namespace std { %template(NodeFamilyVector) vector<cg::NodeFamily>; }
%include "swig_handle.hpp"
