// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings for the growth functions and the node families of the combigrid module.

// SharedObject: only what Python needs is declared (the C++ constructor is a constrained template).
namespace sgpp {
namespace combigrid {
template <typename Base>
class SharedObject {
 public:
  const Base* operator->() const;
};
}  // namespace combigrid
}  // namespace sgpp

// ---------------------------------------------------------------------------
// GrowthFunction
// ---------------------------------------------------------------------------

// GrowthFunction is a value, as in C++ (SharedObject<GrowthFunctionBase>), bound like NodeFamily
// below: functions with a GrowthFunction parameter also take an object of a built-in growth directly
// (genInstr.setGrowthFunction(pysgpp.DoublingGrowth())), the elements of a sequence need the handle
// (setGrowthFunctions([GrowthFunction(LinearGrowth(1, 2)), ...])). nInnerNodes(lvl) can be called on
// both. No director: custom growths are C++ only.
%ignore sgpp::combigrid::GrowthFunctionBase::operator==;
%include "combigrid/src/sgpp/combigrid/functions/growth_functions/growth_function_base.hpp"
%include "combigrid/src/sgpp/combigrid/functions/growth_functions/growth_function.hpp"

// The declarations leave out the overrides of the pure virtual functions (notabstract: SWIG would
// not wrap the constructors else).
%feature("notabstract") sgpp::combigrid::DoublingGrowth;
%feature("notabstract") sgpp::combigrid::LinearGrowth;
namespace sgpp {
namespace combigrid {
class DoublingGrowth : public GrowthFunctionBase {};
class LinearGrowth : public GrowthFunctionBase {
 public:
  explicit LinearGrowth(GPCntType first = 1, GPCntType step = 1);
};
}  // namespace combigrid
}  // namespace sgpp

%implicitconv sgpp::combigrid::SharedObject<sgpp::combigrid::GrowthFunctionBase>;
%extend sgpp::combigrid::SharedObject<sgpp::combigrid::GrowthFunctionBase> {
  SharedObject(const sgpp::combigrid::DoublingGrowth& growth) {
    return new sgpp::combigrid::GrowthFunction(growth);
  }
  SharedObject(const sgpp::combigrid::LinearGrowth& growth) {
    return new sgpp::combigrid::GrowthFunction(growth);
  }
  bool __eq__(const sgpp::combigrid::GrowthFunction& other) const { return *$self == other; }
}
%template(GrowthFunction) sgpp::combigrid::SharedObject<sgpp::combigrid::GrowthFunctionBase>;

// SGGenInstr::getGrowthFunctions / setGrowthFunctions (elements: copies). A GrowthFunction has no
// default constructor.
%std_nodefconst_type(sgpp::combigrid::SharedObject<sgpp::combigrid::GrowthFunctionBase>);
namespace std {
  %template(GrowthFunctionVector) vector<sgpp::combigrid::SharedObject<sgpp::combigrid::GrowthFunctionBase>>;
}

// ---------------------------------------------------------------------------
// NodeFamily
// ---------------------------------------------------------------------------

// NodeFamily is a value, as in C++ (SharedObject<NodeFamilyBase>): NodeFamily(EquidistantNodes())
// etc. Functions with a NodeFamily parameter also take an object of a built-in family directly
// (%implicitconv): genInstr.setNodeFamily(pysgpp.ClenshawCurtisNodes()). The elements of a sequence
// are not converted: setNodeFamilies([NodeFamily(ClenshawCurtisNodes()), ...]).
//
// SWIG forwards the methods of NodeFamilyBase through operator->, so a NodeFamily offers genNodes,
// ... itself. NodeFamilyBase has no director: custom families are C++ only. Its quadrature
// rule / interpolation method accessors are extension machinery (their return types are not
// wrapped); its operator== is replaced by == of NodeFamily.
%ignore sgpp::combigrid::NodeFamilyBase::getQuadRule;
%ignore sgpp::combigrid::NodeFamilyBase::getInterpolationMethod;
%ignore sgpp::combigrid::NodeFamilyBase::operator==;
// The in-place overloads writing to a std::span (no typemap) are hidden; Python uses the
// overloads returning a DataVector (there are no in-place DataVector overloads). The delta
// generators take the node counts of the pair of node sets:
// genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet[, includeBoundary]).
%ignore sgpp::combigrid::NodeFamilyBase::genNodes(GPCntType, std::span<double>, bool) const;
%ignore sgpp::combigrid::NodeFamilyBase::genNodesWithBoundary(GPCntType, std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genInnerNodes(std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodes(GPCntType, GPCntType, std::span<double>, bool) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodesWithBoundary(GPCntType, GPCntType, std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodes(GPCntType, GPCntType, std::span<double>) const;

// positionsInFinerSet: a tuple of positions, or None if the node sets are not nested.
%typemap(out) std::optional<std::vector<sgpp::combigrid::GPCntType>> {
  const std::optional<std::vector<sgpp::combigrid::GPCntType>>& positions = $1;
  if (positions.has_value()) {
    $result = PyTuple_New(static_cast<Py_ssize_t>(positions->size()));
    for (size_t i = 0; i < positions->size(); i++) {
      PyTuple_SET_ITEM($result, static_cast<Py_ssize_t>(i),
                       PyLong_FromUnsignedLong((*positions)[i]));
    }
  } else {
    $result = SWIG_Py_Void();
  }
}
%include "combigrid/src/sgpp/combigrid/node_families/node_family_base.hpp"
%include "combigrid/src/sgpp/combigrid/node_families/node_family.hpp"

// The built-in families: a default constructor each, the methods come from NodeFamilyBase. The
// declarations leave out the overrides of its pure virtual functions (notabstract: SWIG would not
// wrap the constructors else).
%feature("notabstract") sgpp::combigrid::EquidistantNodes;
%feature("notabstract") sgpp::combigrid::FirstTypeChebyshevNodes;
%feature("notabstract") sgpp::combigrid::SecondTypeChebyshevNodes;
namespace sgpp {
namespace combigrid {
class EquidistantNodes : public NodeFamilyBase {};
class FirstTypeChebyshevNodes : public NodeFamilyBase {};
class SecondTypeChebyshevNodes : public NodeFamilyBase {};
}  // namespace combigrid
}  // namespace sgpp
%pythoncode %{
ClenshawCurtisNodes = SecondTypeChebyshevNodes  # another name of the same nodes, as in C++
%}

%implicitconv sgpp::combigrid::SharedObject<sgpp::combigrid::NodeFamilyBase>;
%extend sgpp::combigrid::SharedObject<sgpp::combigrid::NodeFamilyBase> {
  SharedObject(const sgpp::combigrid::EquidistantNodes& nodes) {
    return new sgpp::combigrid::NodeFamily(nodes);
  }
  SharedObject(const sgpp::combigrid::FirstTypeChebyshevNodes& nodes) {
    return new sgpp::combigrid::NodeFamily(nodes);
  }
  SharedObject(const sgpp::combigrid::SecondTypeChebyshevNodes& nodes) {
    return new sgpp::combigrid::NodeFamily(nodes);
  }
  bool __eq__(const sgpp::combigrid::NodeFamily& other) const { return *$self == other; }
}
%template(NodeFamily) sgpp::combigrid::SharedObject<sgpp::combigrid::NodeFamilyBase>;

// SGGenInstr::getNodeFamilies / setNodeFamilies / getUniqueNodeFamilies (elements: copies). A
// NodeFamily has no default constructor.
%std_nodefconst_type(sgpp::combigrid::SharedObject<sgpp::combigrid::NodeFamilyBase>);
namespace std {
  %template(NodeFamilyVector) vector<sgpp::combigrid::SharedObject<sgpp::combigrid::NodeFamilyBase>>;
}
