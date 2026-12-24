// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/vector_values.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/quad_gain_tools.hpp>
#include <sgpp/combigrid/tools/multiindex/backward_box.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

double tensorGridQuadrature(const SourceFunc& sourceFunc, const TensorGridView tg,
                            const misc::NodeWeightTable& weights,
                            misc::WeightedSumScratch& scratch) {
  assert(tg.nGP() > 0);

  const LvlMIView lvls = tg.getLevels();
  const double** const weightsOfDim = scratch.weightsOfDim.data();

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    weightsOfDim[dim] = weights.weights(dim, lvls[dim]).data();
  }

  weighted_sum::setUpIterDims(tg, scratch);
  return weighted_sum::sumOverRows(misc::ScalarValues(sourceFunc), scratch);
}

void tensorGridQuadrature(const VectorSourceFunc& sourceFunc, const TensorGridView tg,
                          const misc::NodeWeightTable& weights, misc::WeightedSumScratch& scratch,
                          const std::span<double> out) {
  assert(tg.nGP() > 0 && out.size() == sourceFunc.nOutputs());

  const LvlMIView lvls = tg.getLevels();
  const double** const weightsOfDim = scratch.weightsOfDim.data();

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    weightsOfDim[dim] = weights.weights(dim, lvls[dim]).data();
  }

  weighted_sum::setUpIterDims(tg, scratch);
  const misc::VectorValues values(sourceFunc, scratch.valueBuffer);
  values.store(weighted_sum::sumOverRows(values, scratch), out.data());
}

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
