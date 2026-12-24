// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings of the combination technique (combigrid) module.
//
// This file is %include'd by pysgpp/pysgpp.i after base.i, so all base types (DataVector,
// DataMatrix, IntVector, SizeVector, ...) and the global %exception handler are available.
// The C++ headers are made visible to the generated wrapper through the umbrella header
// sgpp_combigrid.hpp, which pysgpp.i includes when SG_COMBIGRID is set.
//
// Ownership conventions used throughout this file:
//  - Objects returned by value are owned by Python.
//  - Objects returned by (const) reference or pointer into another object's memory are non-owning
//    proxies. To prevent dangling references, the Python proxy of the owner is stored in the
//    attribute '_owner' of the returned proxy (%pythonappend), which keeps the owner alive.

// According to the SWIG documentation, shared pointers have to be declared before the classes
// themselves. The source-function cache (CachedSourceFunc.i) is shared between Python and the cached
// functions through std::shared_ptr; so is the strategy of the combination coefficients between
// Python and the core attributes (SGCoreAttributes::setCTCoeffStrategy; MIClosure.i). A %shared_ptr
// class hierarchy is declared as a whole.
%shared_ptr(sgpp::combigrid::SourceFuncCache)
%shared_ptr(sgpp::combigrid::CTCoeffStrategy)
%shared_ptr(sgpp::combigrid::RegularCTCoeffStrategy)

// ---------------------------------------------------------------------------
// Types
// ---------------------------------------------------------------------------

%include "MultiIndex.i"

// Only needed so that SWIG resolves LvlType, GPCntType, CTCoeffType, LvlMI, GPMI, LvlMIVec
// and HyperCubeArea in the signatures below; the aliases are not wrapped themselves.
%include "combigrid/src/sgpp/combigrid/type_defs.hpp"

// Multi-index sets and the strategies of the combination coefficients (MIDownwardsClosure,
// CTCoeffMIClosure, CTCoeffStrategy, RegularCTCoeffStrategy).
%include "MIClosure.i"

namespace std {
  // Element of HyperCubeArea; allows setDomain((0, 1)) and setDomainForDim((0, 1), dim).
  %template(DoubleDoublePair) pair<double, double>;
  // HyperCubeArea = std::vector<std::pair<double, double>>; allows setDomain([(0, 1), (-1, 1)]).
  %template(HyperCubeArea) vector<pair<double, double> >;
}

// ---------------------------------------------------------------------------
// Functions
// ---------------------------------------------------------------------------

%include "Functions.i"
%include "Norms.i"
%include "SourceFunc.i"
%include "VectorSourceFunc.i"
// Always wrapped; without Boost >= 1.81 and xxHash >= 0.8 the constructors raise RuntimeError
// (base::dependency_exception).
%include "CachedSourceFunc.i"

// ---------------------------------------------------------------------------
// Node cache
// ---------------------------------------------------------------------------

// NodeLineKey: the C++ aggregate with its four fields (nodeFamily is read as a copy of the
// NodeFamily value and set by the constructor only; interval is read and written as a tuple copy,
// %naturalvar). Python gets a constructor NodeLineKey(nodeFamily, nInnerNodes, nInnerNodesOfCoarserSet=0,
// interval=(0.0, 1.0)) with keywords, == and a hash consistent with it (NodeLineKeyHash, which is
// not wrapped itself).
%naturalvar sgpp::combigrid::NodeLineKey::interval;
%feature("kwargs") sgpp::combigrid::NodeLineKey::NodeLineKey;
%ignore sgpp::combigrid::NodeLineKey::nodeFamily;
%extend sgpp::combigrid::NodeLineKey {
  NodeLineKey(const sgpp::combigrid::NodeFamily& nodeFamily, sgpp::combigrid::GPCntType nInnerNodes,
              sgpp::combigrid::GPCntType nInnerNodesOfCoarserSet = 0,
              std::pair<double, double> interval = std::pair<double, double>(0.0, 1.0)) {
    return new sgpp::combigrid::NodeLineKey{nodeFamily, nInnerNodes, nInnerNodesOfCoarserSet,
                                            interval};
  }

  size_t __hash__() const { return sgpp::combigrid::NodeLineKeyHash()(*$self); }

  sgpp::combigrid::NodeFamily __getNodeFamily() const { return $self->nodeFamily; }
  %pythoncode %{
    @property
    def nodeFamily(self):
        return self.__getNodeFamily()
  %}
}
%include "combigrid/src/sgpp/combigrid/node_cache/node_line_key.hpp"

// NodeLine: a shared handle (owned by Python, copies share the line). nodes(includeBoundary)
// returns a DataVector copy of the nodes (C++: a std::span into the line); key() a reference into
// the line (_owner). Null handles (C++ default constructor) cannot be created from Python.
%ignore sgpp::combigrid::NodeLine::NodeLine();
%ignore sgpp::combigrid::NodeLine::NodeLine(std::shared_ptr<const misc::NodeLineItem>);
%ignore sgpp::combigrid::NodeLine::nodes;
%ignore sgpp::combigrid::NodeLine::operator bool;
%rename(nodes) sgpp::combigrid::NodeLine::nodesCopy;
%pythonappend sgpp::combigrid::NodeLine::key %{
  val._owner = self
%}
%extend sgpp::combigrid::NodeLine {
  sgpp::base::DataVector nodesCopy(bool includeBoundary) const {
    const std::span<const double> nodes = $self->nodes(includeBoundary);
    sgpp::base::DataVector result(nodes.size());
    std::copy(nodes.begin(), nodes.end(), result.begin());
    return result;
  }
}
%include "combigrid/src/sgpp/combigrid/node_cache/node_line.hpp"

%std_nodefconst_type(sgpp::combigrid::NodeLineKey);  // no default constructor (its family)
namespace std {
  // NodeCache.getLines (keys as a list / tuple of NodeLineKey, result as a tuple of NodeLine)
  %template(NodeLineKeyVector) vector<sgpp::combigrid::NodeLineKey>;
  %template(NodeLineVector) vector<sgpp::combigrid::NodeLine>;
}

// With %feature("kwargs") SWIG copies the default arguments of the constructor verbatim into the
// wrapper (constants::node_cache::...), which is compiled at global scope: the alias makes them
// resolve there.
%{
namespace constants = sgpp::combigrid::constants;
%}
// NodeCache: NodeCache(keepThreshold=4096, releaseThreshold=2**20) with keywords; getLines
// takes a sequence of keys (C++: std::span) and returns a tuple of handles. getGlobalNodeCache()
// returns a non-owning proxy of the process-wide cache (never destroyed). Lines obtained from a
// cache stay valid after the cache was cleared or deleted.
%feature("kwargs") sgpp::combigrid::NodeCache::NodeCache;
%ignore sgpp::combigrid::NodeCache::getLines(std::span<const NodeLineKey>);
%extend sgpp::combigrid::NodeCache {
  std::vector<sgpp::combigrid::NodeLine> getLines(
      const std::vector<sgpp::combigrid::NodeLineKey>& keys) {
    return $self->getLines(keys);
  }
}
%include "combigrid/src/sgpp/combigrid/node_cache/node_cache.hpp"
%include "combigrid/src/sgpp/combigrid/node_cache/node_cache_getter.hpp"

// clearGlobalCaches(): clears the process-wide data caches (the global node cache)
%include "combigrid/src/sgpp/combigrid/global_caches/clear_global_caches.hpp"

// ---------------------------------------------------------------------------
// Sparse grid generation instructions
// ---------------------------------------------------------------------------

// MIVecSGGenInstr owns the downwards closure of the LvlMIVec or MIDownwardsClosure passed to its
// constructor (a copy; the argument is not referenced afterwards).

// SGCoreAttributes (base class of SGGenInstr): the grid-defining attributes. Copyable from Python
// through its copy constructor (SGCoreAttributes(genInstr) copies the attributes of an
// instruction); the move constructor and the assignment operators are not wrapped.
%ignore sgpp::combigrid::SGCoreAttributes::SGCoreAttributes(SGCoreAttributes&&);
%ignore sgpp::combigrid::SGCoreAttributes::operator=;
// The strategy of the combination coefficients: setCTCoeffStrategy(strategy) shares the strategy
// object with the attributes (a std::shared_ptr; do not pass one in use elsewhere if it could
// change, as in C++); getCTCoeffStrategy returns a copy (a new strategy of the same kind, through
// getNewCTCoeffStrategyInstance; C++ returns a const reference to the prototype), as the proxy of
// its concrete built-in class.
%ignore sgpp::combigrid::SGCoreAttributes::getCTCoeffStrategy;
%ignore sgpp::combigrid::SGCoreAttributes::getNewCTCoeffStrategyInstance;
%rename(getCTCoeffStrategy) sgpp::combigrid::SGCoreAttributes::getCTCoeffStrategyCopy;
%extend sgpp::combigrid::SGCoreAttributes {
  std::shared_ptr<sgpp::combigrid::CTCoeffStrategy> getCTCoeffStrategyCopy() const {
    return std::shared_ptr<sgpp::combigrid::CTCoeffStrategy>(
        $self->getNewCTCoeffStrategyInstance());
  }
}
// getNodeFamilyForDim / getGrowthFunctionForDim return copies (C++: references into the attributes).
%ignore sgpp::combigrid::SGCoreAttributes::getNodeFamilyForDim;
%rename(getNodeFamilyForDim) sgpp::combigrid::SGCoreAttributes::getNodeFamilyForDimCopy;
%ignore sgpp::combigrid::SGCoreAttributes::getGrowthFunctionForDim;
%rename(getGrowthFunctionForDim) sgpp::combigrid::SGCoreAttributes::getGrowthFunctionForDimCopy;
%extend sgpp::combigrid::SGCoreAttributes {
  sgpp::combigrid::NodeFamily getNodeFamilyForDimCopy(size_t dim) const {
    if (dim >= $self->nDim()) throw std::out_of_range("getNodeFamilyForDim: dim out of range");
    return $self->getNodeFamilyForDim(dim);
  }
  sgpp::combigrid::GrowthFunction getGrowthFunctionForDimCopy(size_t dim) const {
    if (dim >= $self->nDim()) throw std::out_of_range("getGrowthFunctionForDim: dim out of range");
    return $self->getGrowthFunctionForDim(dim);
  }
}
%include "combigrid/src/sgpp/combigrid/grids/sparse_grid_core_attributes.hpp"
// genCTCoeffMIClosure returns the CTCoeffMIClosure a grid built from the instruction stores (owned
// by Python; before the grid's canonical sort).
%include "combigrid/src/sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp"
%include "combigrid/src/sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp"
%include "combigrid/src/sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp"

// ---------------------------------------------------------------------------
// Grids
// ---------------------------------------------------------------------------

// TensorGrid: per dimension a NodeLine (shared handle) and its boundary choice. Constructors:
// TensorGrid() and TensorGrid(lines, includeBoundary) (a NodeLineVector / sequence of NodeLine and
// a BoolVector / sequence of bool, one entry per dimension). getNodesPerDim returns an owned copy
// of the concatenated nodes; the spans of nodesInDim / getLines are replaced by copies
// (nodesInDim(dim) -> DataVector, getLines() -> tuple of NodeLine handles).
// Internal helper of the linear interpolation operator.
%ignore sgpp::combigrid::TensorGrid::getNeighborsForLinInterpolation;
%ignore sgpp::combigrid::TensorGrid::nodesInDim;
%ignore sgpp::combigrid::TensorGrid::getLines;
%rename(nodesInDim) sgpp::combigrid::TensorGrid::nodesInDimCopy;
%rename(getLines) sgpp::combigrid::TensorGrid::getLinesCopy;
%extend sgpp::combigrid::TensorGrid {
  sgpp::base::DataVector nodesInDimCopy(size_t dim) const {
    if (dim >= $self->nDim()) throw std::out_of_range("TensorGrid.nodesInDim: dim out of range");
    const std::span<const double> nodes = $self->nodesInDim(dim);
    return sgpp::base::DataVector(std::vector<double>(nodes.begin(), nodes.end()));
  }
  std::vector<sgpp::combigrid::NodeLine> getLinesCopy() const {
    const std::span<const sgpp::combigrid::NodeLine> lines = $self->getLines();
    return std::vector<sgpp::combigrid::NodeLine>(lines.begin(), lines.end());
  }
}
// Returns a const reference into the tensor grid.
%pythonappend sgpp::combigrid::TensorGrid::getGPCntPerDim %{
  val._owner = self
%}
// getGridPointAndMI(idx) returns std::pair<DataVector, GPMI>; returned as the Python tuple
// (DataVector, LvlMI) of owned copies, consistent with the pair typemap above.
%typemap(out) std::pair<sgpp::base::DataVector, sgpp::combigrid::GPMI> {
  const std::pair<sgpp::base::DataVector, sgpp::combigrid::GPMI>& pairRef = $1;
  $result = PyTuple_New(2);
  PyTuple_SET_ITEM($result, 0,
                   SWIG_NewPointerObj(new sgpp::base::DataVector(pairRef.first),
                                      $descriptor(sgpp::base::DataVector*), SWIG_POINTER_OWN));
  PyTuple_SET_ITEM($result, 1,
                   SWIG_NewPointerObj(new sgpp::combigrid::GPMI(pairRef.second),
                                      $descriptor(sgpp::combigrid::MI<unsigned int>*),
                                      SWIG_POINTER_OWN));
}
%include "combigrid/src/sgpp/combigrid/grids/tensor_grid.hpp"

// TensorGridCTData is read-only in Python: it is only obtained from a SparseGrid.
%nodefaultctor sgpp::combigrid::TensorGridCTData;
%immutable sgpp::combigrid::TensorGridCTData::coefficient;
// SWIG wraps class-type data members as non-owning pointers into the struct. mi and tensorGrid
// are therefore re-exposed as read-only properties that keep the TensorGridCTData alive.
%ignore sgpp::combigrid::TensorGridCTData::mi;
%ignore sgpp::combigrid::TensorGridCTData::tensorGrid;
%extend sgpp::combigrid::TensorGridCTData {
  const sgpp::combigrid::LvlMI& __getMI() const { return $self->mi; }
  const sgpp::combigrid::TensorGrid& __getTensorGrid() const { return $self->tensorGrid; }

  %pythoncode %{
    @property
    def mi(self):
        val = self.__getMI()
        val._owner = self
        return val

    @property
    def tensorGrid(self):
        val = self.__getTensorGrid()
        val._owner = self
        return val
  %}
}
%include "combigrid/src/sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp"

namespace std {
  // get{Domain,Unit}TensorGrids of SparseGrid and DeltasSparseGrid; returned as a tuple of owned
  // copies.
  %template(TensorGridCTDataVector) vector<sgpp::combigrid::TensorGridCTData>;
}

// SparseGridBase (the abstract base class of SparseGrid and DeltasSparseGrid) is not wrapped, as
// it is irrelevant for Python users. SWIG therefore does not see the methods both grids inherit
// from it: its public methods that are meaningful in Python are declared again on both classes by
// the macro below and forward to the inherited C++ methods. Not declared again are the ranges
// (domainTensorGrids / unitTensorGrids; as in C++, a grid has no default iteration and no
// indexing: every accessor names the coordinates of the nodes it returns; len(grid) = nTG), the
// getters internal to the operators (getCrossCallOperatorDataCache, getSGNodeHandler) and the
// protected constructors used by both grids. Indices and sequences follow the grid's canonical
// order of the tensor grids (those with a non-zero coefficient first, each part largest first,
// then sum-lex; see SparseGridBase), not the order of the generation instruction's multi-indices.
// Methods without a TGSelection cover the grid type's default (SparseGrid:
// TGSelection_NonZeroCoeff, DeltasSparseGrid: TGSelection_All); the overloads with a selection
// cover the tensor grids with a non-zero coefficient or the whole stored downwards closure. An
// index means the same tensor grid in both selections: getDomainTensorGrid(idx) /
// getUnitTensorGrid(idx) take any idx < nTG(TGSelection_All).
//  - getDomainTensorGrid(idx) / getUnitTensorGrid(idx): the C++ methods return a
//    TensorGridCTDataView into the grid's storage (not wrapped); these return an owned copy
//    (TensorGridCTData) with the nodes in domain coordinates / on the unit interval.
//  - getDomainTensorGrid(mi) / getUnitTensorGrid(mi): the C++ overloads return a const_iterator,
//    which cannot be used from Python; these return an owned copy of the matching tensor grid, or
//    None if the selection contains no tensor grid with this level multi-index.
//  - getDomainTensorGrids / getUnitTensorGrids: the tensor grids of the selection as a tuple of
//    owned copies (TensorGridCTDataVector), in place of the C++ ranges.
//  - getTensorGridMIs: a copy (LvlMIVec) of the level multi-indices of the tensor grids of the
//    selection (C++: an LvlMIVecView into the grid); getCoefficients: their combination
//    coefficients as a tuple of ints (C++: a std::span into the grid); getCTCoeffMIClosure: a copy
//    (CTCoeffMIClosure) of the whole stored downwards closure with its coefficients, in the grid's
//    canonical order (C++: a const reference; a copy, because refine changes the closure).
//  - getCoreAttributes: an owned copy of the grid's core attributes (SGCoreAttributes; C++ returns
//    a const reference). A copy, because SWIG drops the const of a returned reference: setters
//    called on it would change the attributes stored in the grid without regenerating its nodes.
//  - getDomainNodes(dim, lvl) / getUnitNodes(dim, lvl): copy of the nodes of (dim, lvl) in domain
//    coordinates / on the unit interval (C++: a std::span into the grid's node line);
//    nNodes(dim, lvl), maxLvl(dim): their number and the levels (the same in both coordinates).
//  - getNodeCache: the NodeCache the grid obtained its node lines from (a non-owning proxy).
//  - refine(indicator, criteria=DimAdaptRefCriteria()): dimension-adaptive refinement in place
//    (declared by each grid class, the override of the pure virtual SparseGridBase::refine, so
//    wrapped as declared; both grid types grow the same set); only its exception handler is part
//    of the macro. It keeps nothing alive: the indicator is used during the call only. Re-raises
//    the exception of a Python source function of the indicator (DimensionAdaptiveRefinement.i).
//  - operator== compares grids of the same class only.
// Keep-alive references: getNodeCache returns a reference owned elsewhere (_owner:
// the grid). The grid does not reference its generation instruction, so the instruction need not
// be kept alive by the grid. A custom NodeCache passed to the constructor
// (SparseGrid(genInstr, nodeCache)) must outlive the grid: the grid keeps it alive
// (_nodeCache, see below).
// (No '#' comments inside the %pythoncode of the macro: '#' is the stringification operator of
// SWIG macros.)
%define COMBIGRID_SPARSE_GRID_BASE_METHODS(Class)
// refine (each grid class's override): re-raises the exception of a Python source function of
// the indicator (arg2), else translates C++ exceptions as the global handler does.
%exception sgpp::combigrid::Class::refine {
  try {
    $action
  } catch (const std::exception& e) {
    if (sgpp::combigrid::python::raisePendingIndicatorError(arg2)) {
      SWIG_fail;
    }
    SWIG_exception(SWIG_RuntimeError, e.what());
  }
  if (sgpp::combigrid::python::raisePendingIndicatorError(arg2)) {
    SWIG_fail;
  }
}
%pythonappend sgpp::combigrid::Class::getNodeCache %{
  val._owner = self
%}
%pythonappend sgpp::combigrid::Class::Class %{
  self._nodeCache = args[1] if len(args) > 1 else None
%}
%newobject sgpp::combigrid::Class::getDomainTensorGrid(const sgpp::combigrid::LvlMI&) const;
%newobject sgpp::combigrid::Class::getUnitTensorGrid(const sgpp::combigrid::LvlMI&) const;
%warnfilter(SWIGWARN_TYPE_UNDEFINED_CLASS) sgpp::combigrid::Class;
%extend sgpp::combigrid::Class {
  size_t nDim() const { return $self->nDim(); }

  size_t nTG() const { return $self->nTG(); }

  size_t nTG(sgpp::combigrid::TGSelection selection) const { return $self->nTG(selection); }

  sgpp::combigrid::TGSelection getDefaultTGSelection() const {
    return $self->getDefaultTGSelection();
  }

  sgpp::combigrid::TensorGridCTData getDomainTensorGrid(size_t idx) const {
    return $self->getDomainTensorGrid(idx).toTensorGridCTData();
  }

  sgpp::combigrid::TensorGridCTData getUnitTensorGrid(size_t idx) const {
    return $self->getUnitTensorGrid(idx).toTensorGridCTData();
  }

  sgpp::combigrid::TensorGridCTData* getDomainTensorGrid(
      const sgpp::combigrid::LvlMI& mi,
      sgpp::combigrid::TGSelection selection) const {
    auto it = $self->getDomainTensorGrid(mi, selection);
    return (it == $self->domainTensorGrids(selection).end())
               ? nullptr
               : new sgpp::combigrid::TensorGridCTData((*it).toTensorGridCTData());
  }

  sgpp::combigrid::TensorGridCTData* getDomainTensorGrid(const sgpp::combigrid::LvlMI& mi) const {
    auto it = $self->getDomainTensorGrid(mi);
    return (it == $self->domainTensorGrids().end())
               ? nullptr
               : new sgpp::combigrid::TensorGridCTData((*it).toTensorGridCTData());
  }

  sgpp::combigrid::TensorGridCTData* getUnitTensorGrid(
      const sgpp::combigrid::LvlMI& mi,
      sgpp::combigrid::TGSelection selection) const {
    auto it = $self->getUnitTensorGrid(mi, selection);
    return (it == $self->unitTensorGrids(selection).end())
               ? nullptr
               : new sgpp::combigrid::TensorGridCTData((*it).toTensorGridCTData());
  }

  sgpp::combigrid::TensorGridCTData* getUnitTensorGrid(const sgpp::combigrid::LvlMI& mi) const {
    auto it = $self->getUnitTensorGrid(mi);
    return (it == $self->unitTensorGrids().end())
               ? nullptr
               : new sgpp::combigrid::TensorGridCTData((*it).toTensorGridCTData());
  }

  std::vector<sgpp::combigrid::TensorGridCTData> getDomainTensorGrids(
      sgpp::combigrid::TGSelection selection) const {
    std::vector<sgpp::combigrid::TensorGridCTData> result;
    result.reserve($self->nTG(selection));
    for (const auto& tg : $self->domainTensorGrids(selection)) {
      result.push_back(tg.toTensorGridCTData());
    }
    return result;
  }

  std::vector<sgpp::combigrid::TensorGridCTData> getDomainTensorGrids() const {
    std::vector<sgpp::combigrid::TensorGridCTData> result;
    result.reserve($self->nTG());
    for (const auto& tg : $self->domainTensorGrids()) result.push_back(tg.toTensorGridCTData());
    return result;
  }

  std::vector<sgpp::combigrid::TensorGridCTData> getUnitTensorGrids(
      sgpp::combigrid::TGSelection selection) const {
    std::vector<sgpp::combigrid::TensorGridCTData> result;
    result.reserve($self->nTG(selection));
    for (const auto& tg : $self->unitTensorGrids(selection)) {
      result.push_back(tg.toTensorGridCTData());
    }
    return result;
  }

  std::vector<sgpp::combigrid::TensorGridCTData> getUnitTensorGrids() const {
    std::vector<sgpp::combigrid::TensorGridCTData> result;
    result.reserve($self->nTG());
    for (const auto& tg : $self->unitTensorGrids()) result.push_back(tg.toTensorGridCTData());
    return result;
  }

  sgpp::combigrid::LvlMIVec getTensorGridMIs(sgpp::combigrid::TGSelection selection) const {
    return sgpp::combigrid::LvlMIVec($self->getTensorGridMIs(selection));
  }

  sgpp::combigrid::LvlMIVec getTensorGridMIs() const {
    return sgpp::combigrid::LvlMIVec($self->getTensorGridMIs());
  }

  std::vector<sgpp::combigrid::CTCoeffType> getCoefficients(
      sgpp::combigrid::TGSelection selection) const {
    const std::span<const sgpp::combigrid::CTCoeffType> coeffs = $self->getCoefficients(selection);
    return std::vector<sgpp::combigrid::CTCoeffType>(coeffs.begin(), coeffs.end());
  }

  std::vector<sgpp::combigrid::CTCoeffType> getCoefficients() const {
    const std::span<const sgpp::combigrid::CTCoeffType> coeffs = $self->getCoefficients();
    return std::vector<sgpp::combigrid::CTCoeffType>(coeffs.begin(), coeffs.end());
  }

  sgpp::combigrid::CTCoeffMIClosure getCTCoeffMIClosure() const {
    return $self->getCTCoeffMIClosure();
  }

  sgpp::combigrid::SGCoreAttributes getCoreAttributes() const {
    return $self->getCoreAttributes();
  }

  sgpp::base::DataVector getDomainNodes(size_t dim, sgpp::combigrid::LvlType lvl) const {
    const std::span<const double> nodes = $self->getDomainNodes(dim, lvl);
    sgpp::base::DataVector result(nodes.size());
    std::copy(nodes.begin(), nodes.end(), result.begin());
    return result;
  }

  sgpp::base::DataVector getUnitNodes(size_t dim, sgpp::combigrid::LvlType lvl) const {
    const std::span<const double> nodes = $self->getUnitNodes(dim, lvl);
    sgpp::base::DataVector result(nodes.size());
    std::copy(nodes.begin(), nodes.end(), result.begin());
    return result;
  }

  size_t nNodes(size_t dim, sgpp::combigrid::LvlType lvl) const {
    return $self->nNodes(dim, lvl);
  }

  sgpp::combigrid::LvlType maxLvl(size_t dim) const { return $self->maxLvl(dim); }

  sgpp::combigrid::NodeCache& getNodeCache() const { return $self->getNodeCache(); }

  size_t getMaxTGGPCnt() const { return $self->getMaxTGGPCnt(); }

  size_t getMaxTGSumOverGPCntsPerDim() const { return $self->getMaxTGSumOverGPCntsPerDim(); }

  bool operator==(const sgpp::combigrid::Class& other) const { return *$self == other; }

  // Cross-call operator data cache (SparseGridBase methods)
  void clearCrossCallOperatorDataCache() const { $self->clearCrossCallOperatorDataCache(); }

  std::vector<sgpp::combigrid::CrossCallOperatorDataInfo> getCrossCallOperatorDataCacheEntries()
      const {
    return $self->getCrossCallOperatorDataCacheEntries();
  }

  size_t getCrossCallOperatorDataCacheBytes() const {
    return $self->getCrossCallOperatorDataCacheBytes();
  }

  %pythoncode %{
    def __len__(self):
        return self.nTG()
  %}
}
%enddef

// Read-only descriptions of the entries of a grid's cross-call operator data cache (returned by
// getCrossCallOperatorDataCacheEntries; the cache itself and its data are internal).
%include "combigrid/src/sgpp/combigrid/grids/cross_call_operator_data_info.hpp"
namespace std {
  %template(CrossCallOperatorDataInfoVector) vector<sgpp::combigrid::CrossCallOperatorDataInfo>;
}

// TGSelection: which tensor grids an accessor of a grid covers (TGSelection_NonZeroCoeff,
// TGSelection_All).
%include "combigrid/src/sgpp/combigrid/grids/tensor_grid_selection.hpp"

// Dimension-adaptive refinement: criteria, statistics, the built-in indicators and the indicator
// registry used by the grids' refine (its exception handler is part of the macro above).
%include "DimensionAdaptiveRefinement.i"

COMBIGRID_SPARSE_GRID_BASE_METHODS(SparseGrid)
%include "combigrid/src/sgpp/combigrid/grids/sparse_grid.hpp"

// DeltasSparseGrid: the same methods as SparseGrid. The constructor raises RuntimeError for
// non-nested nodes (std::invalid_argument).
COMBIGRID_SPARSE_GRID_BASE_METHODS(DeltasSparseGrid)
%include "combigrid/src/sgpp/combigrid/grids/deltas_sparse_grid.hpp"

// ---------------------------------------------------------------------------
// Operators
// ---------------------------------------------------------------------------

// The operator headers declare only the public functions; their per-tensor-grid internals live in
// tools/operators/ (not %include'd), so no internal helper needs an %ignore here.

// Every operator has overloads for SparseGrid and DeltasSparseGrid; SWIG merges them into one
// Python function per name and selects the overload by the types of the arguments: the first one
// (SourceFunc -> float, VectorSourceFunc -> DataVector) and the grid (unrelated proxy classes, as
// SparseGridBase is not wrapped).
// Vector-valued source functions: the overloads writing the m results to a std::span (no typemap)
// are hidden; Python gets the overloads returning a DataVector. The %ignores spell out the default
// argument of the options, so that the overloads SWIG generates for it are ignored too.
%ignore sgpp::combigrid::quadrature(const VectorSourceFunc&, const SparseGrid&, std::span<double>,
                                    const QuadratureOptions& options = QuadratureOptions());
%ignore sgpp::combigrid::interpolate(const VectorSourceFunc&, const base::DataVector&,
                                     const SparseGrid&, std::span<double>,
                                     const GlobalInterpolationOptions& options = GlobalInterpolationOptions());
%ignore sgpp::combigrid::interpolateLinear(const VectorSourceFunc&, const base::DataVector&,
                                           const SparseGrid&, std::span<double>);
%ignore sgpp::combigrid::quadrature(const VectorSourceFunc&, const DeltasSparseGrid&,
                                    std::span<double>,
                                    const DeltasSparseGridQuadratureOptions& options = DeltasSparseGridQuadratureOptions());
%ignore sgpp::combigrid::interpolate(const VectorSourceFunc&, const base::DataVector&,
                                     const DeltasSparseGrid&, std::span<double>,
                                     const GlobalInterpolationOptions& options = GlobalInterpolationOptions());
%ignore sgpp::combigrid::interpolateLinear(const VectorSourceFunc&, const base::DataVector&,
                                           const DeltasSparseGrid&, std::span<double>,
                                           const LinearInterpolationOptions& options = LinearInterpolationOptions());

// Options of the operators (whether they keep data in the grid's cross-call operator data cache;
// the last, defaulted argument, as in C++). A quadrature rule / interpolation method per call is C++
// only (their classes are not wrapped).
%ignore sgpp::combigrid::QuadratureOptions::rule;
%ignore sgpp::combigrid::DeltasSparseGridQuadratureOptions::rule;
%ignore sgpp::combigrid::GlobalInterpolationOptions::method;
%include "combigrid/src/sgpp/combigrid/operators/quadrature/quadrature_options.hpp"
%include "combigrid/src/sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp"
%include "combigrid/src/sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp"
%include "combigrid/src/sgpp/combigrid/operators/linear_interpolation/linear_interpolation_options.hpp"

// Re-raise exceptions of Python source functions after the operator returns (see SourceFunc.i);
// applies to the scalar and the vector overloads.
COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::interpolate)
COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::interpolateLinear)
COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::quadrature)

%include "combigrid/src/sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp"
%include "combigrid/src/sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp"
%include "combigrid/src/sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp"
%include "combigrid/src/sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp"
%include "combigrid/src/sgpp/combigrid/operators/quadrature/quadrature.hpp"
%include "combigrid/src/sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp"

// Textbook operators (SparseGrid only; plain per-tensor-grid reference implementations). Same
// pattern as above: the std::span overloads are hidden, the DataVector overloads cover them; their
// internals live in anonymous namespaces of their .cpp files.
%ignore sgpp::combigrid::textbookQuadrature(const VectorSourceFunc&, const SparseGrid&,
                                            std::span<double>);
%ignore sgpp::combigrid::textbookInterpolate(const VectorSourceFunc&, const base::DataVector&,
                                             const SparseGrid&, std::span<double>);
%ignore sgpp::combigrid::textbookInterpolateLinear(const VectorSourceFunc&, const base::DataVector&,
                                                   const SparseGrid&, std::span<double>);

COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::textbookQuadrature)
COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::textbookInterpolate)
COMBIGRID_SOURCE_FUNC_EXCEPTION(sgpp::combigrid::textbookInterpolateLinear)

%include "combigrid/src/sgpp/combigrid/operators/textbook/textbook_quadrature.hpp"
%include "combigrid/src/sgpp/combigrid/operators/textbook/textbook_global_interpolation.hpp"
%include "combigrid/src/sgpp/combigrid/operators/textbook/textbook_linear_interpolation.hpp"
