// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings of the dimension-adaptive refinement (refine of SparseGrid and DeltasSparseGrid):
// criteria, statistics, stop reason and the built-in indicators.
//
// %include'd by combigrid.i after SourceFunc.i (registries, exception handling) and before the
// grids, whose refine method takes these types.
//
// - Output norms (WP-108): DimAdaptRefCriteria.outputNorm and setOutputNorm of the gain indicators
//   take a VectorNorm (Norms.i: the built-in ones only).
// - Indicators: the built-in ones only (the gains DimAdaptRefQuadGainIndicator and
//   DimAdaptRefInterpGainIndicator, DimAdaptRefNewPointsIndicator,
//   DimAdaptRefTGPointCountIndicator, DimAdaptRefCompositeProductIndicator) and their base class
//   DimAdaptRefIndicator (no constructor; nErrorContributions, memoryBytes, clear). The hooks the
//   engine calls take the C++-only DimAdaptRefContext / DimAdaptRefBatch and are not wrapped: no
//   Python subclasses (no directors; computeBatch runs on OpenMP threads).
// - Keep-alive: a gain indicator holds its source function (a SourceFunc or a VectorSourceFunc) and
//   the composite its two parts by reference; the proxies keep them alive (_sourceFunc, _first,
//   _second).
// - Exceptions: refine re-raises the exception of a Python source function evaluated by the
//   indicator (also through composites; see the registry below and SourceFunc.i); other C++
//   exceptions become RuntimeError. After an exception the grid may only be destroyed (as in C++),
//   the indicator stays usable.

%{
namespace sgpp {
namespace combigrid {
namespace python {

// What an indicator evaluates: the source function of a gain indicator, the two parts of a
// composite (registered by the %extend constructors below, removed by the destructors).
struct IndicatorSources {
  const sgpp::combigrid::SourceFunc* sourceFunc = nullptr;
  const sgpp::combigrid::VectorSourceFunc* vectorSourceFunc = nullptr;
  const sgpp::combigrid::DimAdaptRefIndicator* first = nullptr;
  const sgpp::combigrid::DimAdaptRefIndicator* second = nullptr;
};

// The sources of a gain indicator for either constructor (arg1 of the overloaded constructor's
// %exception has the type of the overload).
IndicatorSources sourcesOf(const sgpp::combigrid::SourceFunc* sourceFunc) {
  return {sourceFunc, nullptr, nullptr, nullptr};
}
IndicatorSources sourcesOf(const sgpp::combigrid::VectorSourceFunc* sourceFunc) {
  return {nullptr, sourceFunc, nullptr, nullptr};
}

std::unordered_map<const sgpp::combigrid::DimAdaptRefIndicator*, IndicatorSources>&
indicatorRegistry() {
  static std::unordered_map<const sgpp::combigrid::DimAdaptRefIndicator*, IndicatorSources>
      registry;
  return registry;
}

void registerIndicator(const sgpp::combigrid::DimAdaptRefIndicator* indicator,
                       const IndicatorSources& sources) {
  std::lock_guard<std::mutex> lock(sourceFuncRegistryMutex());
  indicatorRegistry()[indicator] = sources;
}

void unregisterIndicator(const sgpp::combigrid::DimAdaptRefIndicator* indicator) {
  std::lock_guard<std::mutex> lock(sourceFuncRegistryMutex());
  indicatorRegistry().erase(indicator);
}

// Re-raises the recorded exception of a source function the indicator evaluates (directly or
// through its parts), if any. Must be called with the GIL held. Returns true iff a Python exception
// is now set.
bool raisePendingIndicatorError(const sgpp::combigrid::DimAdaptRefIndicator* indicator) {
  IndicatorSources sources;
  {
    std::lock_guard<std::mutex> lock(sourceFuncRegistryMutex());
    auto it = indicatorRegistry().find(indicator);
    if (it == indicatorRegistry().end()) return false;
    sources = it->second;
  }
  if ((sources.sourceFunc != nullptr) && raisePendingSourceFuncError(sources.sourceFunc)) {
    return true;
  }
  if ((sources.vectorSourceFunc != nullptr) &&
      raisePendingSourceFuncError(sources.vectorSourceFunc)) {
    return true;
  }
  return ((sources.first != nullptr) && raisePendingIndicatorError(sources.first)) ||
         ((sources.second != nullptr) && raisePendingIndicatorError(sources.second));
}

}  // namespace python
}  // namespace combigrid
}  // namespace sgpp
%}

// ---------------------------------------------------------------------------
// Criteria, stop reason, statistics
// ---------------------------------------------------------------------------

// maxLevel is read and written as a copy (a list or tuple of ints; reading gives a tuple), as is
// outputNorm (a VectorNorm).
%naturalvar sgpp::combigrid::DimAdaptRefCriteria::maxLevel;
%naturalvar sgpp::combigrid::DimAdaptRefCriteria::outputNorm;
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp"

// DimAdaptRefStopReason_Tolerance, _NoCandidates, _MaxTensorGrids, _MaxEvaluations, _MaxSeconds
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp"

// The per-output vectors are read as tuples (copies).
%naturalvar sgpp::combigrid::DimAdaptRefStatistics::errorEstimate;
%naturalvar sgpp::combigrid::DimAdaptRefStatistics::rootErrorContributions;
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp"

// ---------------------------------------------------------------------------
// Indicators
// ---------------------------------------------------------------------------

// The engine's hooks (they take the C++-only context and batch). The %ignores of the base class
// apply to the overrides of the derived classes too.
%ignore sgpp::combigrid::DimAdaptRefIndicator::beginRefinement;
%ignore sgpp::combigrid::DimAdaptRefIndicator::computeBatch;
%ignore sgpp::combigrid::DimAdaptRefIndicator::markedOld;
%ignore sgpp::combigrid::DimAdaptRefIndicator::endRefinement;
%ignore sgpp::combigrid::DimAdaptRefIndicator::adoptCoreAttributes;
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp"

// Ignoring the overrides of the pure virtual computeBatch would make SWIG treat the built-in
// indicators as abstract (no constructor).
%feature("notabstract") sgpp::combigrid::DimAdaptRefQuadGainIndicator;
%feature("notabstract") sgpp::combigrid::DimAdaptRefInterpGainIndicator;
%feature("notabstract") sgpp::combigrid::DimAdaptRefNewPointsIndicator;
%feature("notabstract") sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
%feature("notabstract") sgpp::combigrid::DimAdaptRefCompositeProductIndicator;

// Gain indicators Class(sourceFunc, ...): any SourceFunc or VectorSourceFunc (also the cached
// ones). The C++ constructors are wrapped as they are; their exception handler registers the new
// indicator (result) with its source function (arg1, of either type: sourcesOf) for refine's
// handler, the destructor removes it. (An %extend constructor would need an %ignore of the C++ one,
// which hides the %extend one too.) The proxy keeps the function alive; the proxy's __init__ is
// overloaded (*args), so the %pythonappend reads args[0].
%define COMBIGRID_GAIN_INDICATOR(Class)
%exception sgpp::combigrid::Class::Class {
  try {
    $action
  } catch (const std::exception& e) {
    SWIG_exception(SWIG_RuntimeError, e.what());
  }
  sgpp::combigrid::python::registerIndicator(result, sgpp::combigrid::python::sourcesOf(arg1));
}
%pythonappend sgpp::combigrid::Class::Class %{
  self._sourceFunc = args[0]
%}
%extend sgpp::combigrid::Class {
  ~Class() {
    sgpp::combigrid::python::unregisterIndicator($self);
    delete $self;
  }
}
%enddef

%ignore sgpp::combigrid::DimAdaptRefQuadGainIndicator::DimAdaptRefQuadGainIndicator(SourceFunc&&);
%ignore sgpp::combigrid::DimAdaptRefQuadGainIndicator::DimAdaptRefQuadGainIndicator(VectorSourceFunc&&);
COMBIGRID_GAIN_INDICATOR(DimAdaptRefQuadGainIndicator)
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp"

// The optional points: a list of DataVector.
%ignore sgpp::combigrid::DimAdaptRefInterpGainIndicator::DimAdaptRefInterpGainIndicator(SourceFunc&&, std::vector<base::DataVector>);
%ignore sgpp::combigrid::DimAdaptRefInterpGainIndicator::DimAdaptRefInterpGainIndicator(VectorSourceFunc&&, std::vector<base::DataVector>);
COMBIGRID_GAIN_INDICATOR(DimAdaptRefInterpGainIndicator)
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp"

%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp"
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp"

// DimAdaptRefCompositeProductIndicator(first, second): two different indicators (RuntimeError
// otherwise, checked before the C++ constructor runs); registered with its parts like the gain
// above, the proxy keeps both alive.
%exception sgpp::combigrid::DimAdaptRefCompositeProductIndicator::DimAdaptRefCompositeProductIndicator {
  if (arg1 == arg2) {
    SWIG_exception(SWIG_RuntimeError,
                   "DimAdaptRefCompositeProductIndicator: first and second must be different "
                   "objects");
  }
  try {
    $action
  } catch (const std::exception& e) {
    SWIG_exception(SWIG_RuntimeError, e.what());
  }
  sgpp::combigrid::python::registerIndicator(result, {nullptr, nullptr, arg1, arg2});
}
%pythonappend sgpp::combigrid::DimAdaptRefCompositeProductIndicator::DimAdaptRefCompositeProductIndicator %{
  self._first = first
  self._second = second
%}
%extend sgpp::combigrid::DimAdaptRefCompositeProductIndicator {
  ~DimAdaptRefCompositeProductIndicator() {
    sgpp::combigrid::python::unregisterIndicator($self);
    delete $self;
  }
}
%include "combigrid/src/sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp"

