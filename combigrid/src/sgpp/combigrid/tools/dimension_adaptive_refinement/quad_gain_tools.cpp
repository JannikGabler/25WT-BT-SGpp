// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_gain_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/dimension_adaptive_refinement/quad_weights_per_level.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/quad_gain_tools.hpp>
#include <sgpp/combigrid/tools/multiindex/multiindex_utilities.hpp>
#include <sgpp/combigrid/tools/numerics/compensated_sum.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

double tensorGridQuadrature(const SourceFunc& sourceFunc, const TensorGridView tg,
                            const misc::dim_adapt_ref::QuadWeightsPerLevel& weights,
                            misc::WeightedSumScratch& scratch) {
  assert(tg.nGP() > 0);

  const LvlMIView lvls = tg.getLevels();
  const double** const weightsOfDim = scratch.weightsOfDim.data();

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    weightsOfDim[dim] = weights.weights(dim, lvls[dim]);
  }

  weighted_sum::setUpIterDims(tg, scratch);
  return weighted_sum::sumOverRows(misc::ScalarValues(sourceFunc), scratch);
}

/**
 * Gray-code walk over the subsets z of supp(l), as the incremental CT coefficients
 * (RegularCTCoeffStrategy): step g toggles bit ctz(g) (the component goes down by one when the bit
 * turns on, up when it turns off), the sign alternates, the probe's hash follows from the previous
 * one.
 */
double backwardBoxDifference(const MIDownwardsClosure& closure, const size_t idx,
                             const std::span<const double> values,
                             misc::dim_adapt_ref::QuadGainScratch& scratch) {
  const LvlMIView lvls = closure.getMI(idx);
  std::vector<LvlType>& probe = scratch.probe;
  std::vector<size_t>& support = scratch.support;

  support.clear();
  for (size_t dim = 0; dim < lvls.size(); dim++) {
    if (lvls[dim] != 0) support.push_back(dim);
  }
  if (support.size() >= 63) throw std::length_error("Multi-index with too many components");

  probe.assign(lvls.begin(), lvls.end());
  uint64_t h = closure.hash(idx);
  double sign = 1.0;
  numerics::CompensatedSum<double> sum;
  sum.add(values[idx]);

  const uint64_t nSubsets = uint64_t{1} << support.size();
  for (uint64_t g = 1; g < nSubsets; g++) {
    const auto bit = static_cast<size_t>(std::countr_zero(g));
    const bool on = (((g ^ (g >> 1)) >> bit) & 1) != 0;
    const size_t dim = support[bit];
    const LvlType newLvl = on ? probe[dim] - 1 : probe[dim] + 1;

    h = mi::changedHash(h, dim, probe[dim], newLvl);
    probe[dim] = newLvl;
    sign = -sign;
    const size_t j = closure.find(probe, h);
    assert(j != MIDownwardsClosure::NOT_FOUND);  // downwards closed
    sum.add(sign * values[j]);
  }

  return sum.value();
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
