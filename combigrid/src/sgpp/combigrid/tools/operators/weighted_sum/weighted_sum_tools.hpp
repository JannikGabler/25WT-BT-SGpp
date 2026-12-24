// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file weighted_sum_tools.hpp
 * @brief Weighted sum over the grid points of a tensor grid: the per-tensor-grid kernel shared by
 * the quadrature and the global interpolation on a @c SparseGrid.
 *
 * On a tensor grid, both operators compute @f$\sum_p \prod_k w_{k,p_k} f(p)@f$: the quadrature
 * with the 1D quadrature weights as @f$w_{k,i}@f$ (@c tools::quadrature::processTensorGrid), the
 * global interpolation with the 1D basis values at the query point
 * (@c tools::global_interpolation::processTensorGrid). The caller prepares the row loop with the 1D
 * weights (@ref setUpIterDims) and runs it (@ref sumOverRows). The nodes are read from the domain
 * nodes of the sparse grid (through the view of the tensor grid).
 */
#pragma once

#include <cassert>
#include <cstddef>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/iterated_dimension.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace weighted_sum {

/**
 * @brief Returns the row dimension of the row loop: the first dimension with more than one node
 * (or the last dimension if there is none).
 *
 * @param tg Tensor grid (at least one dimension).
 */
size_t findRowDim(TensorGridView tg);

/**
 * @brief Recomputes the weight products of the iterated dimensions @p j, ..., 1 (see
 * @c misc::WeightedSumScratch::weightProducts) after their node indices changed
 * (@c weightProducts[j + 1] must be up to date).
 *
 * @param iterDims       The iterated dimensions with the node indices of the current grid point.
 * @param weightProducts Weight products; the entries @p j, ..., 1 are overwritten.
 * @param j              Highest iterated dimension to update.
 */
void updateWeightProducts(const misc::IteratedDim* const iterDims, double* const weightProducts,
                          size_t j);

/**
 * @brief Sets up the row loop (@ref sumOverRows) over @p tg: the iterated dimensions (see
 * @c misc::WeightedSumScratch) with their nodes and 1D weights, all at node index 0, the first
 * grid point and its weight products.
 *
 * @param tg           Tensor grid with domain nodes (at least one dimension and one grid point).
 * @param weightsOfDim Callable @c (size_t dim) that returns the start of the 1D weights of a
 *                     dimension (one per node, in the order of the nodes); called once per
 *                     dimension, in ascending order. The weights must stay valid during the loop.
 * @param scratch      Scratch space.
 */
template <typename WeightsOfDim>
void setUpIterDims(const TensorGridView tg, WeightsOfDim&& weightsOfDim,
                   misc::WeightedSumScratch& scratch) {
  const size_t rowDim = findRowDim(tg);
  size_t nIterDims = 1;
  double constWeight = 1.0;  // Product of the weights of the dimensions that are not iterated

  assert(tg.nDim() >= 1);

  for (size_t dim = 0; dim < tg.nDim(); dim++) {
    const std::span<const double> nodes = tg.nodesInDim(dim);
    const double* const weights = weightsOfDim(dim);
    scratch.gp[dim] = nodes[0];

    if (dim != rowDim && nodes.size() == 1) {
      constWeight *= weights[0];
      continue;
    }

    const size_t j = (dim == rowDim) ? 0 : nIterDims++;
    scratch.iterDims[j] = {.dim = dim,
                           .nodes = nodes.data(),
                           .weights = weights,
                           .nNodes = static_cast<GPCntType>(nodes.size()),
                           .nodeIdx = 0};
  }

  scratch.nIterDims = nIterDims;
  scratch.weightProducts[nIterDims] = constWeight;
  updateWeightProducts(scratch.iterDims.data(), scratch.weightProducts.data(), nIterDims - 1);
}

/**
 * @brief Sums the weight times the source function over all grid points of a tensor grid
 * prepared by @ref setUpIterDims; the weight of a grid point is the
 * product of the 1D weights of its nodes.
 *
 * Instantiated for @c misc::ScalarValues and @c misc::VectorValues (in the @c .cpp).
 *
 * @tparam ValueType @c misc::ScalarValues or @c misc::VectorValues.
 * @param values  View of the source function.
 * @param scratch Prepared scratch space.
 * @return Accumulator of the sums (slot @c misc::WeightedSumScratch::TG_SUM_ACC).
 */
template <typename ValueType>
typename ValueType::Acc sumOverRows(const ValueType values, misc::WeightedSumScratch& scratch);

}  // namespace weighted_sum
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
