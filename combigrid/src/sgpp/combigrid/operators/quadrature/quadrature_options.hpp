// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file quadrature_options.hpp
 * @brief Defines @c QuadratureOptions, the additional options for a @c quadrature call on a
 * @c SparseGrid.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Additional options for @c quadrature calls on a @c SparseGrid (scalar and vector-valued
 * source functions). @c quadrature on a @c DeltasSparseGrid takes
 * @c DeltasSparseGridQuadratureOptions (reuse on by default).
 */
struct QuadratureOptions {
  /**
   * @brief Whether the call reuses the 1D quadrature weights of the grid from the grid's
   * cross-call operator data cache (and stores them there if they are not present), instead of
   * computing them for this call only.
   *
   * Stored data: the weights of every distinct (unit node line, boundary choice) of the
   * (dimension, level) pairs of the grid (one double per node). They depend on the grid only,
   * so scalar and vector-valued calls share them. The results are the same with and without reuse.
   *
   * Default @c false: one call computes the weights once for all of its tensor grids, which is a
   * small part of the call unless the grid is dominated by a few long 1D rules (e.g. 2 dimensions
   * with Clenshaw-Curtis nodes of level 20: computing the weights takes about a tenth of a call
   * at one thread and 32 MiB).
   */
  bool useCrossCallOperatorDataCache = false;

  /**
   * @brief The 1D quadrature rules for this call, for every level, instead of the rules of the
   * grid's node families (default: none, i.e. the families' rules): one for all dimensions
   * (@c options.rule @c = @c MyRule()) or a list with one entry per dimension
   * (@c options.rule @c = @c {MyRule(), @c std::nullopt}; @c std::nullopt: the family's rule).
   *
   * C++ only. The weights belong to the call: they are computed for it and never kept, whatever
   * @ref useCrossCallOperatorDataCache says, and the kept data of the families' rules is neither
   * used nor changed.
   *
   * A list whose length is not the number of dimensions of the grid: the call throws
   * @c std::invalid_argument.
   *
   * @warning Nothing checks whether a rule fits the nodes of its dimensions (see @c QuadRuleBase).
   */
  DimOverrides<QuadRule> rule = {};
};

}  // namespace combigrid
}  // namespace sgpp
