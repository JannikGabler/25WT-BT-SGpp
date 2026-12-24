// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/quad_gain_tools.hpp>
#include <sgpp/combigrid/tools/multiindex/backward_box.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

// One compensated sum per output (in the scratch: m is a runtime value); for one output the same
// additions in the same order as a walk with a single sum. (A separate scalar instantiation with
// the sum in a register was not faster in the refinement pipeline benchmarks and changed the
// inlining of the closure lookup into the engine.)
void backwardBoxDifference(const MIDownwardsClosure& closure, const size_t idx,
                           const std::span<const double> values,
                           misc::dim_adapt_ref::QuadGainScratch& scratch,
                           const std::span<double> out) {
  const size_t nOutputs = out.size();
  numerics::CompensatedSum<double>* const sums = scratch.sums.data();
  assert(scratch.sums.size() >= nOutputs);

  std::fill_n(sums, nOutputs, numerics::CompensatedSum<double>());

  mi::forEachInBackwardBox(closure, idx, scratch.probe, [&](const size_t j, const int sign) {
    const double* const v = values.data() + j * nOutputs;

    for (size_t k = 0; k < nOutputs; k++) {
      sums[k].add(static_cast<double>(sign) * v[k]);
    }
  });

  for (size_t k = 0; k < nOutputs; k++) out[k] = sums[k].value();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
