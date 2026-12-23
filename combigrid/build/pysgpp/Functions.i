// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings for the level-to-grid-point-count (growth) functions and the node families
// of the combigrid module.

// ---------------------------------------------------------------------------
// Lvl2GPCntFunc = GPCntType (*)(LvlType)
// ---------------------------------------------------------------------------

// Lvl2GPCntFunc is a plain C function pointer. %callback("%s") exposes the two predefined growth
// functions as function pointer constants under their C++ names, so that
//     genInstr.setLvl2GPCntFunc(pysgpp.doublingLvl2GPCntFunction)
// reads exactly like the C++ code. Pointers returned by the getters compare equal (==) to these
// constants.
// Limitations (inherent to a context-free C function pointer):
//  - The constants are not callable from Python.
//  - Custom growth functions written in Python cannot be passed.
%callback("%s") sgpp::combigrid::linearLvl2GPCntFunction;
%callback("%s") sgpp::combigrid::doublingLvl2GPCntFunction;
%include "combigrid/src/sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp"
%nocallback;

// std_vector.i cannot instantiate std::vector for function pointer element types (the generated
// traits do not compile), so SGGenInstr::setLvl2GPCntFuncs / getLvl2GPCntFuncs get hand-written
// typemaps: a Python sequence of function pointer constants in, a tuple of them out.
%typemap(in) const std::vector<sgpp::combigrid::Lvl2GPCntFunc>& (std::vector<sgpp::combigrid::Lvl2GPCntFunc> temp) {
  if (!PySequence_Check($input)) {
    SWIG_exception_fail(SWIG_TypeError, "expected a sequence of Lvl2GPCntFunc function pointers");
  }
  const Py_ssize_t n = PySequence_Size($input);
  for (Py_ssize_t i = 0; i < n; i++) {
    PyObject* item = PySequence_GetItem($input, i);
    void* ptr = nullptr;
    const int res = SWIG_ConvertFunctionPtr(item, &ptr, $descriptor(sgpp::combigrid::Lvl2GPCntFunc));
    Py_XDECREF(item);
    if (!SWIG_IsOK(res)) {
      SWIG_exception_fail(SWIG_TypeError, "sequence element is not a Lvl2GPCntFunc function pointer");
    }
    temp.push_back(reinterpret_cast<sgpp::combigrid::Lvl2GPCntFunc>(ptr));
  }
  $1 = &temp;
}

%typemap(out) const std::vector<sgpp::combigrid::Lvl2GPCntFunc>& {
  $result = PyTuple_New(static_cast<Py_ssize_t>($1->size()));
  for (size_t i = 0; i < $1->size(); i++) {
    PyTuple_SET_ITEM($result, static_cast<Py_ssize_t>(i),
                     SWIG_NewFunctionPtrObj(reinterpret_cast<void*>((*$1)[i]),
                                            $descriptor(sgpp::combigrid::Lvl2GPCntFunc)));
  }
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
// isNested, ... itself. NodeFamilyBase has no director: custom families are C++ only. Its quadrature
// rule / interpolation method accessors are extension machinery (their return types are not
// wrapped); its operator== is replaced by == of NodeFamily.
%ignore sgpp::combigrid::NodeFamilyBase::getQuadRule;
%ignore sgpp::combigrid::NodeFamilyBase::getInterpolationMethod;
%ignore sgpp::combigrid::NodeFamilyBase::operator==;
// The in-place overloads writing to a std::span (no typemap) are hidden; Python uses the
// overloads returning a DataVector (there are no in-place DataVector overloads). The delta
// generators take the node counts of the pair of node sets:
// genDeltaNodes(nInnerNodes, nInnerNodesOfCoarserSet, ...).
%ignore sgpp::combigrid::NodeFamilyBase::genNodes(GPCntType, std::span<double>, bool) const;
%ignore sgpp::combigrid::NodeFamilyBase::genNodesWithBoundary(GPCntType, std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genNodesWithoutBoundary(GPCntType, std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodes(GPCntType, GPCntType, std::span<double>, bool) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodesWithBoundary(GPCntType, GPCntType, std::span<double>) const;
%ignore sgpp::combigrid::NodeFamilyBase::genDeltaNodesWithoutBoundary(GPCntType, GPCntType, std::span<double>) const;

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
