// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file global_interpolation_options.hpp
 * @brief Defines @c GlobalInterpolationOptions, the additional options for an @c interpolate call.
 */
#pragma once

#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Additional options for @c interpolate calls on a @c SparseGrid or a @c DeltasSparseGrid
 * (scalar and vector-valued source functions).
 */
struct GlobalInterpolationOptions {
  /**
   * @brief Whether the call reuses the query-independent data of the grid from the grid's
   * cross-call operator data cache (and stores it there if it is not present), instead of building
   * it for this call only.
   *
   * Stored data: the weights of the 1D interpolation methods of every distinct node set of the
   * (dimension, level) pairs (one double per node; e.g. the barycentric weights). On a
   * @c DeltasSparseGrid in addition the index of the operator: the trie of the combination
   * coefficients, the regular 1D nodes and delta orders of every (dimension, level), the grid's
   * tensor grids by size (about two doubles per 1D node plus a few words per tensor grid; e.g.
   * 0.75 MiB in 2 dimensions with Clenshaw-Curtis nodes of level 12). The data depends on the grid
   * only, so scalar and vector-valued calls share it. The results are the same with and without
   * reuse.
   *
   * Default @c true: computing the weights (@f$O(n^2)@f$ per node set for nodes without
   * closed-form weights) or building the index costs up to the time of a call on small grids.
   */
  bool useCrossCallOperatorDataCache = true;

  /**
   * @brief The 1D interpolation methods for this call, for every level, instead of the methods of
   * the grid's node families (default: none, i.e. the families' methods): one for all dimensions
   * (@c options.method @c = @c MyMethod()) or a list with one entry per dimension
   * (@c options.method @c = @c {MyMethod(), @c std::nullopt}; @c std::nullopt: the family's
   * method).
   *
   * C++ only. Its weights (on a @c DeltasSparseGrid the whole index) belong to the call: they are
   * computed for it and never kept, whatever @ref useCrossCallOperatorDataCache says, and the kept
   * data of the families' methods is neither used nor changed. So a method with expensive weights
   * (e.g. @f$O(n^2)@f$) pays for them in every call; to interpolate at many points, let a node
   * family return the method.
   *
   * A list whose length is not the number of dimensions of the grid: the call throws
   * @c std::invalid_argument.
   *
   * @warning Nothing checks whether a method fits the nodes of its dimensions (see @c
   * InterpolationMethodBase).
   */
  DimOverrides<InterpolationMethod> method = {};
};

}  // namespace combigrid
}  // namespace sgpp
