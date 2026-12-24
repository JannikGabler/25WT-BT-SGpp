// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org
#include <cassert>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/scalar_values.hpp>
#include <sgpp/combigrid/miscellaneous/operators/value_types/vector_values.hpp>
#include <sgpp/combigrid/tools/operators/weighted_sum/weighted_sum_tools.hpp>
#include <sgpp/combigrid/type_defs.hpp>

using sgpp::combigrid::misc::IteratedDim;
using sgpp::combigrid::misc::WeightedSumScratch;

namespace sgpp {
namespace combigrid {

namespace tools {
namespace weighted_sum {

/**
 * Returns the row dimension: the first dimension with more than one node (or the last dimension
 * if there is none).
 */
size_t findRowDim(const TensorGridView tg) {
  size_t rowDim = 0;

  while (rowDim + 1 < tg.nDim() && tg.nGPInDim(rowDim) == 1) {
    rowDim++;
  }

  return rowDim;
}

/**
 * Recomputes the weight products of the iterated dimensions @p j, ..., 1 (see WeightedSumScratch)
 * after their node indices changed (@c weightProducts[j + 1] must be up to date).
 */
void updateWeightProducts(const IteratedDim* const iterDims, double* const weightProducts,
                          size_t j) {
  for (; j >= 1; j--) {
    weightProducts[j] = iterDims[j].weights[iterDims[j].nodeIdx] * weightProducts[j + 1];
  }
}

/**
 * Sums the weight times the source function over all grid points, row by row, starting at the
 * first grid point (set up by setUpIterDims), and returns the accumulator of
 * the sums. Written once for both value types (misc::ScalarValues, misc::VectorValues), which
 * perform the same operations per output.
 *
 * The data of the scratch is copied into locals first: the source function may write to any
 * memory as far as the compiler knows, so accessing the scratch vectors in the loop would reload
 * them for every row. For the same reason, @p values (a small view) is taken by value.
 */
template <typename ValueType>
typename ValueType::Acc sumOverRows(const ValueType values, WeightedSumScratch& scratch) {
  const size_t nIterDims = scratch.nIterDims;
  IteratedDim* const iterDims = scratch.iterDims.data();
  double* const weightProducts = scratch.weightProducts.data();
  double* const gp = scratch.gp.data();
  const base::DataVector& gpVec = scratch.gp;

  const IteratedDim row = iterDims[0];

  typename ValueType::Acc result = values.zeroAcc(WeightedSumScratch::TG_SUM_ACC);

  while (true) {
    // Row of grid points: all node indices of the row dimension, the other ones fixed. The
    // weights of the other dimensions are the same for the whole row and multiplied in once.
    typename ValueType::Acc rowSum = values.zeroAcc(WeightedSumScratch::ROW_SUM_ACC);

    for (GPCntType rowIdx = 0; rowIdx < row.nNodes; rowIdx++) {
      gp[row.dim] = row.nodes[rowIdx];
      values.addScaled(rowSum, row.weights[rowIdx], values.evaluate(gpVec));
    }

    values.addScaled(result, weightProducts[1], rowSum);

    // Advances to the next row: increments the node index of the first iterated dimension
    // (after the row dimension) that does not wrap around
    size_t j = 1;

    for (; j < nIterDims; j++) {
      IteratedDim& iterDim = iterDims[j];

      if (++iterDim.nodeIdx < iterDim.nNodes) {
        gp[iterDim.dim] = iterDim.nodes[iterDim.nodeIdx];
        break;
      }

      iterDim.nodeIdx = 0;
      gp[iterDim.dim] = iterDim.nodes[0];
    }

    if (j == nIterDims) {  // Wrapped around in every iterated dimension: all rows are done
      return result;
    }

    updateWeightProducts(iterDims, weightProducts, j);
  }
}

// The quadrature (1D quadrature weights) and the global interpolation (1D basis values at the
// query point) call these instantiations.
template misc::ScalarValues::Acc sumOverRows(misc::ScalarValues values,
                                             WeightedSumScratch& scratch);
template misc::VectorValues::Acc sumOverRows(misc::VectorValues values,
                                             WeightedSumScratch& scratch);

}  // namespace weighted_sum
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
