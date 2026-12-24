// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quadrature_tools.hpp
 * @brief Per-tensor-grid kernel of the quadrature on a @c SparseGrid, used by the operator
 * (@c quadrature) and the quadrature indicator of the dimension-adaptive refinement
 * (@c DimAdaptRefQuadGainIndicator), and the 1D quadrature weights.
 */
#pragma once

#include <memory>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/node_weight_table.hpp>
#include <sgpp/combigrid/miscellaneous/data_scratches/weighted_sum_scratch.hpp>
#include <sgpp/combigrid/miscellaneous/flat_nested_vector/flat_nested_vector.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace quadrature {

/**
 * @brief Computes the quadrature estimate of every tensor grid of @p sparseGrid (unit hypercube,
 * without the coefficient) in parallel and stores it at the index of the tensor grid.
 *
 * Every estimate is computed by one thread with the same operations at every thread count, so
 * the estimates do not depend on the number of threads or the schedule; combined serially in the
 * order of the tensor grids (@c tools::numerics::compensatedDotProduct), the quadrature results
 * are bitwise independent of both.
 *
 * An exception thrown inside the parallel region (by the source function, the quadrature rules or
 * an allocation) is rethrown after it (@c tools::parallel::ParallelExceptionCapture; the first
 * one; the remaining tensor grids are skipped).
 *
 * @param sparseGrid  Sparse grid.
 * @param weightTable The 1D quadrature weights of the grid; missing ones are computed.
 * @param sourceFunc  Source function.
 * @return The estimate of tensor grid i at index i (size nTG).
 */
std::vector<double> estimateTensorGrids(const SparseGrid& sparseGrid,
                                        const misc::NodeWeightTable& weightTable,
                                        const SourceFunc& sourceFunc);

/**
 * @brief @ref estimateTensorGrids for a vector-valued source function.
 *
 * @param sparseGrid  Sparse grid.
 * @param weightTable The 1D quadrature weights of the grid; missing ones are computed.
 * @param sourceFunc  Vector-valued source function (m outputs).
 * @return The m estimates of tensor grid i as sub-vector i (nTG sub-vectors of m values; the
 *         elements are index-major, i.e. the values of tensor grid i at i m, ..., i m + m - 1).
 */
misc::FlatNestedVec<double, 2> estimateTensorGrids(const SparseGrid& sparseGrid,
                                                   const misc::NodeWeightTable& weightTable,
                                                   const VectorSourceFunc& sourceFunc);

/**
 * @brief Tensor-product quadrature on a single tensor grid: the sum of the weight times the source
 * function over the grid points (@c tools::weighted_sum::sumOverRows).
 *
 * The nodes are read from the node lines of the sparse grid (in domain coordinates), the grid
 * points are visited row by row, the dimensions with one node are not iterated (constant coordinate
 * and weight factor), and a step to the next row updates only the coordinates and the partial
 * weight products of the dimensions that changed.
 *
 * @param sourceFunc  Source function (evaluated at the grid points in domain coordinates).
 * @param tg          Tensor grid with domain nodes (at least one dimension).
 * @param weightTable The 1D quadrature weights of the levels of @p tg.
 * @param scratch     Per-thread scratch space; reused across calls.
 * @return Quadrature estimate on the unit hypercube @f$[0,1]^d@f$ (the domain volume is multiplied
 *         in by the caller); 0 for a tensor grid without grid points.
 */
double processTensorGrid(const SourceFunc& sourceFunc, TensorGridView tg,
                         const misc::NodeWeightTable& weightTable,
                         misc::WeightedSumScratch& scratch);

/**
 * @brief @ref processTensorGrid for a vector-valued source function: the same row loop with m
 * values per grid point.
 *
 * @param sourceFunc  Vector-valued source function (m outputs).
 * @param tg          Tensor grid with domain nodes (at least one dimension).
 * @param weightTable The 1D quadrature weights of the levels of @p tg.
 * @param scratch     Per-thread scratch space, constructed with m outputs; reused across calls.
 * @param out         Output: the m quadrature estimates on the unit hypercube (size m).
 */
void processTensorGrid(const VectorSourceFunc& sourceFunc, TensorGridView tg,
                       const misc::NodeWeightTable& weightTable, misc::WeightedSumScratch& scratch,
                       std::span<double> out);

/**
 * @brief Writes the quadrature weights of @p set by the rule of its node family
 * (@c NodeFamilyBase::getQuadRule) to @p out.
 * @param set Node set.
 * @param out Output, @c out.size() == @c set.size().
 */
void genWeightsOfFamily(const NodeSet& set, std::span<double> out);

/**
 * @brief Returns the table of the 1D quadrature weights of @p sparseGrid by the rules of its node
 * families: from the grid's cross-call operator data cache if @p options ask for it (stored there
 * on the first call), else a new table. With rules in @p options, always a new table, with the
 * weights of these rules.
 * @throws std::invalid_argument if the list of rules does not fit the grid.
 */
std::shared_ptr<const misc::NodeWeightTable> getWeightTable(const SparseGrid& sparseGrid,
                                                            const QuadratureOptions& options);

}  // namespace quadrature
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
