// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings of the multi-index set types: the strategies of the combination coefficients
// (CTCoeffStrategy, RegularCTCoeffStrategy), MIDownwardsClosure and CTCoeffMIClosure.
//
// %include'd by combigrid.i after MultiIndex.i and type_defs.hpp (LvlMI, LvlMIVec), before the
// core attributes and the generation instructions (which take and return these types).
//
// Differences to C++ (no typemaps for std::span and views):
//  - Multi-index arguments are sequences of ints (list, tuple) or an LvlMI; results are copies: getMI ->
//    LvlMI, getMIs -> LvlMIVec, getLvlSums / maxLvls / getMaximalFlags / getCoefficients -> tuple.
//  - Every index (idx) and dimension (dim) argument is checked (IndexError), and insert /
//    insertNeighbour / find check their preconditions (RuntimeError, std::invalid_argument through
//    the global handler): in C++ they are assertions.
//  - Constructors: no assumeDownwardsClosed flag and no given coefficients (both are unchecked in
//    C++).
//  - Not wrapped: permute, sortLargestFirst, nNonZeroPrefix, currentCoefficients (the storage
//    order of the grids), ensureIndexed, the hash-taking find / insert.

// ---------------------------------------------------------------------------
// Strategies of the combination coefficients
// ---------------------------------------------------------------------------

// CTCoeffStrategy is a value, as in C++ (SharedObject<CTCoeffStrategyBase>), bound like NodeFamily
// (Functions.i): functions with a CTCoeffStrategy parameter (setCTCoeffStrategy, the CTCoeffMIClosure
// constructors) also take a RegularCTCoeffStrategy directly. Python sees the strategies as opaque
// values: their functions take spans / output vectors of a closure. No director: custom strategies
// are C++ only.
%ignore sgpp::combigrid::CTCoeffStrategyBase::compute;
%ignore sgpp::combigrid::CTCoeffStrategyBase::inserted;
%ignore sgpp::combigrid::CTCoeffStrategyBase::operator==;
%include "combigrid/src/sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy_base.hpp"
%include "combigrid/src/sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy.hpp"

// The declaration leaves out the overrides of the pure virtual functions (notabstract: SWIG would
// not wrap the constructor else).
%feature("notabstract") sgpp::combigrid::RegularCTCoeffStrategy;
namespace sgpp {
namespace combigrid {
class RegularCTCoeffStrategy : public CTCoeffStrategyBase {};
}  // namespace combigrid
}  // namespace sgpp

%implicitconv sgpp::combigrid::SharedObject<sgpp::combigrid::CTCoeffStrategyBase>;
%extend sgpp::combigrid::SharedObject<sgpp::combigrid::CTCoeffStrategyBase> {
  SharedObject(const sgpp::combigrid::RegularCTCoeffStrategy& strategy) {
    return new sgpp::combigrid::CTCoeffStrategy(strategy);
  }
  bool __eq__(const sgpp::combigrid::CTCoeffStrategy& other) const { return *$self == other; }
}
%template(CTCoeffStrategy) sgpp::combigrid::SharedObject<sgpp::combigrid::CTCoeffStrategyBase>;

// ---------------------------------------------------------------------------
// MIDownwardsClosure
// ---------------------------------------------------------------------------

%{
namespace sgpp {
namespace combigrid {
namespace python {

// Throws std::invalid_argument (RuntimeError in Python) unless mi has the closure's dimensionality.
void checkClosureMIDim(const sgpp::combigrid::MIDownwardsClosure& closure,
                       const std::vector<sgpp::combigrid::LvlType>& mi) {
  if (mi.size() != closure.nDim()) {
    throw std::invalid_argument("multi-index of dimensionality " + std::to_string(mi.size()) +
                                " for a closure of dimensionality " +
                                std::to_string(closure.nDim()));
  }
}

// Inserts mi after checking the preconditions the C++ insertion asserts (absent, every backward
// neighbour present); returns its index. The insertion is virtual: a CTCoeffMIClosure updates its
// coefficients.
size_t insertCheckedMI(sgpp::combigrid::MIDownwardsClosure& closure,
                       const std::vector<sgpp::combigrid::LvlType>& mi) {
  checkClosureMIDim(closure, mi);
  if (closure.find(mi) != sgpp::combigrid::MIDownwardsClosure::NOT_FOUND) {
    throw std::invalid_argument("multi-index already in the closure");
  }
  std::vector<sgpp::combigrid::LvlType> backward(mi);
  for (size_t dim = 0; dim < mi.size(); dim++) {
    if (mi[dim] == 0) continue;
    backward[dim]--;
    const bool present = closure.find(backward) != sgpp::combigrid::MIDownwardsClosure::NOT_FOUND;
    backward[dim]++;
    if (!present) {
      throw std::invalid_argument("a backward neighbour of the multi-index is not in the closure");
    }
  }
  return closure.insert(std::span<const sgpp::combigrid::LvlType>(mi));
}

}  // namespace python
}  // namespace combigrid
}  // namespace sgpp
%}

// Index and dimension arguments are checked against the closure (arg1) of the wrapped method.
%typemap(check) size_t idx %{
  if ($1 >= arg1->size()) SWIG_exception(SWIG_IndexError, "multi-index index out of range");
%}
%typemap(check) size_t dim %{
  if ($1 >= arg1->nDim()) SWIG_exception(SWIG_IndexError, "dimension out of range");
%}

%ignore sgpp::combigrid::MIDownwardsClosure::MIDownwardsClosure(LvlMIVec mis,
                                                                bool assumeDownwardsClosed = false);
%ignore sgpp::combigrid::MIDownwardsClosure::MIDownwardsClosure(MIDownwardsClosure&&);
%ignore sgpp::combigrid::MIDownwardsClosure::operator=;
%ignore sgpp::combigrid::MIDownwardsClosure::operator[];
%ignore sgpp::combigrid::MIDownwardsClosure::getMI;
%ignore sgpp::combigrid::MIDownwardsClosure::getMIs;
%ignore sgpp::combigrid::MIDownwardsClosure::getLvlSums;
%ignore sgpp::combigrid::MIDownwardsClosure::maxLvls;
%ignore sgpp::combigrid::MIDownwardsClosure::getMaximalFlags;
%ignore sgpp::combigrid::MIDownwardsClosure::ensureIndexed;
%ignore sgpp::combigrid::MIDownwardsClosure::find;
%ignore sgpp::combigrid::MIDownwardsClosure::insert;
%ignore sgpp::combigrid::MIDownwardsClosure::insertNeighbour;
%ignore sgpp::combigrid::MIDownwardsClosure::permute;
%rename(getMI) sgpp::combigrid::MIDownwardsClosure::getMICopy;
%rename(getMIs) sgpp::combigrid::MIDownwardsClosure::getMIsCopy;
%rename(getLvlSums) sgpp::combigrid::MIDownwardsClosure::getLvlSumsCopy;
%rename(maxLvls) sgpp::combigrid::MIDownwardsClosure::maxLvlsCopy;
%rename(getMaximalFlags) sgpp::combigrid::MIDownwardsClosure::getMaximalFlagsCopy;
%rename(find) sgpp::combigrid::MIDownwardsClosure::findMI;
%rename(insert) sgpp::combigrid::MIDownwardsClosure::insertMI;
%rename(insertNeighbour) sgpp::combigrid::MIDownwardsClosure::insertNeighbourChecked;
%extend sgpp::combigrid::MIDownwardsClosure {
  // The downwards closure of mis (any list; duplicates are dropped).
  MIDownwardsClosure(const sgpp::combigrid::LvlMIVec& mis) {
    return new sgpp::combigrid::MIDownwardsClosure(sgpp::combigrid::LvlMIVec(mis));
  }

  sgpp::combigrid::LvlMI getMICopy(size_t idx) const {
    return sgpp::combigrid::LvlMI($self->getMI(idx));
  }

  sgpp::combigrid::LvlMIVec getMIsCopy() const {
    return sgpp::combigrid::LvlMIVec($self->getMIs());
  }

  std::vector<sgpp::combigrid::LvlType> getLvlSumsCopy() const {
    const std::span<const sgpp::combigrid::LvlType> sums = $self->getLvlSums();
    return std::vector<sgpp::combigrid::LvlType>(sums.begin(), sums.end());
  }

  std::vector<sgpp::combigrid::LvlType> maxLvlsCopy() const {
    const std::span<const sgpp::combigrid::LvlType> lvls = $self->maxLvls();
    return std::vector<sgpp::combigrid::LvlType>(lvls.begin(), lvls.end());
  }

  std::vector<bool> getMaximalFlagsCopy() const {
    const std::span<const uint8_t> flags = $self->getMaximalFlags();
    return std::vector<bool>(flags.begin(), flags.end());
  }

  // The index of mi, or NOT_FOUND.
  size_t findMI(const std::vector<sgpp::combigrid::LvlType>& mi) const {
    sgpp::combigrid::python::checkClosureMIDim(*$self, mi);
    return $self->find(mi);
  }

  // An LvlMI is no sequence for SWIG's std::vector typemap: own overloads.
  size_t findMI(const sgpp::combigrid::LvlMI& mi) const {
    const std::vector<sgpp::combigrid::LvlType> entries(mi.begin(), mi.end());
    sgpp::combigrid::python::checkClosureMIDim(*$self, entries);
    return $self->find(entries);
  }

  // Adds mi (absent, all backward neighbours present); returns its index.
  size_t insertMI(const std::vector<sgpp::combigrid::LvlType>& mi) {
    return sgpp::combigrid::python::insertCheckedMI(*$self, mi);
  }

  size_t insertMI(const sgpp::combigrid::LvlMI& mi) {
    return sgpp::combigrid::python::insertCheckedMI(
        *$self, std::vector<sgpp::combigrid::LvlType>(mi.begin(), mi.end()));
  }

  // Adds multi-index idx with component dim set to lvl (as insert); returns its index.
  size_t insertNeighbourChecked(size_t idx, size_t dim, sgpp::combigrid::LvlType lvl) {
    std::vector<sgpp::combigrid::LvlType> mi(sgpp::combigrid::LvlMI($self->getMI(idx)));
    mi[dim] = lvl;
    return sgpp::combigrid::python::insertCheckedMI(*$self, mi);
  }

  %pythoncode %{
    def __len__(self):
        return self.size()

    def __getitem__(self, idx):
        if idx < 0 or idx >= self.size():
            raise IndexError("multi-index index out of range")
        return self.getMI(idx)
  %}
}
%include "combigrid/src/sgpp/combigrid/multiindices/mi_downwards_closure.hpp"

// ---------------------------------------------------------------------------
// CTCoeffMIClosure
// ---------------------------------------------------------------------------

%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(
    size_t nDim, CTCoeffStrategy strategy = RegularCTCoeffStrategy());
%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(
    LvlMIVec mis, bool assumeDownwardsClosed = false,
    CTCoeffStrategy strategy = RegularCTCoeffStrategy());
%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(
    LvlMIVec closedMIs, std::vector<CTCoeffType> coefficients,
    CTCoeffStrategy strategy = RegularCTCoeffStrategy());
%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(
    MIDownwardsClosure closure, CTCoeffStrategy strategy = RegularCTCoeffStrategy());
%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(
    MIDownwardsClosure closure, std::vector<CTCoeffType> coefficients,
    CTCoeffStrategy strategy = RegularCTCoeffStrategy());
%ignore sgpp::combigrid::CTCoeffMIClosure::CTCoeffMIClosure(CTCoeffMIClosure&&);
%ignore sgpp::combigrid::CTCoeffMIClosure::operator=;
%ignore sgpp::combigrid::CTCoeffMIClosure::operator[];
%ignore sgpp::combigrid::CTCoeffMIClosure::getCoefficients;
%ignore sgpp::combigrid::CTCoeffMIClosure::currentCoefficients;
%ignore sgpp::combigrid::CTCoeffMIClosure::sortLargestFirst;
%ignore sgpp::combigrid::CTCoeffMIClosure::nNonZeroPrefix;
%ignore sgpp::combigrid::CTCoeffMIClosure::insert;
%ignore sgpp::combigrid::CTCoeffMIClosure::permute;
%rename(getCoefficients) sgpp::combigrid::CTCoeffMIClosure::getCoefficientsCopy;
%extend sgpp::combigrid::CTCoeffMIClosure {
  // An empty closure of dimensionality nDim (regular coefficients / those of strategy).
  CTCoeffMIClosure(size_t nDim) { return new sgpp::combigrid::CTCoeffMIClosure(nDim); }
  CTCoeffMIClosure(size_t nDim, const sgpp::combigrid::CTCoeffStrategy& strategy) {
    return new sgpp::combigrid::CTCoeffMIClosure(nDim, strategy);
  }

  // The downwards closure of mis (any list; duplicates are dropped) with its coefficients.
  CTCoeffMIClosure(const sgpp::combigrid::LvlMIVec& mis) {
    return new sgpp::combigrid::CTCoeffMIClosure(sgpp::combigrid::LvlMIVec(mis));
  }
  CTCoeffMIClosure(const sgpp::combigrid::LvlMIVec& mis,
                   const sgpp::combigrid::CTCoeffStrategy& strategy) {
    return new sgpp::combigrid::CTCoeffMIClosure(sgpp::combigrid::LvlMIVec(mis), false, strategy);
  }

  // The set of closure (copied, same order) with its coefficients.
  CTCoeffMIClosure(const sgpp::combigrid::MIDownwardsClosure& closure) {
    return new sgpp::combigrid::CTCoeffMIClosure(sgpp::combigrid::MIDownwardsClosure(closure));
  }
  CTCoeffMIClosure(const sgpp::combigrid::MIDownwardsClosure& closure,
                   const sgpp::combigrid::CTCoeffStrategy& strategy) {
    return new sgpp::combigrid::CTCoeffMIClosure(sgpp::combigrid::MIDownwardsClosure(closure),
                                                 strategy);
  }

  std::vector<sgpp::combigrid::CTCoeffType> getCoefficientsCopy() const {
    const std::span<const sgpp::combigrid::CTCoeffType> coeffs = $self->getCoefficients();
    return std::vector<sgpp::combigrid::CTCoeffType>(coeffs.begin(), coeffs.end());
  }

  %pythoncode %{
    def __getitem__(self, idx):
        if idx < 0 or idx >= self.size():
            raise IndexError("multi-index index out of range")
        return (self.getMI(idx), self.getCoefficient(idx))
  %}
}
%include "combigrid/src/sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp"

%clear size_t idx;
%clear size_t dim;
