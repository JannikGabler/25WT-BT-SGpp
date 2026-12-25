// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// Python bindings of the vector norms (WP-108): VectorNorm (type_defs.hpp; C++: a std::function)
// is an opaque proxy made by the built-in factories maxNorm, sumNorm, euclideanNorm,
// weightedMaxNorm(sequence), relativeMaxNorm(sequence) (functions/norms/default_norms.hpp); callable
// (norm([e0, e1, ...])).
// Norms from Python callables are not offered (their exceptions would need a pending-error path
// in every function that calls a norm, e.g. refine through its criteria).
//
// %include'd by combigrid.i after type_defs.hpp (which declares the alias) and before the
// refinement types that take a VectorNorm.

// SWIG sees a minimal class template (no constructor: made by the factories only) instantiated
// under the alias's name; __call__ evaluates it on a sequence of floats (std::invalid_argument ->
// RuntimeError by the global handler).
%nodefaultctor std::function;
namespace std {
template <typename Signature>
class function {};
}
%extend std::function<double(std::span<const double>)> {
  double __call__(const std::vector<double>& values) const { return (*$self)(values); }
}
%template(VectorNorm) std::function<double(std::span<const double>)>;
%include "combigrid/src/sgpp/combigrid/functions/norms/default_norms.hpp"
