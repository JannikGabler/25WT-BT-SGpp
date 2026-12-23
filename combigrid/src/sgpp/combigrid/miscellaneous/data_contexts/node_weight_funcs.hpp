// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_weight_funcs.hpp
 * @brief The functions that compute the weights of a @c misc::NodeWeightTable.
 */
#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief The weight function of every dimension: one for all, or others for some dimensions.
 *
 * The functions are numbered; two dimensions with the same number have the same weights for the
 * same node set.
 */
class NodeWeightFuncs {
 public:
  /// Writes the weights of a node set (one per node) to a span of its size; may be called
  /// concurrently.
  using Func = std::function<void(const NodeSet&, std::span<double>)>;

  /**
   * @brief One function for all dimensions (implicit conversion intended).
   * @param func The function.
   */
  template <typename F>
    requires(!std::same_as<std::remove_cvref_t<F>, NodeWeightFuncs> &&
             std::constructible_from<Func, F>)
  NodeWeightFuncs(F&& func) {  // NOLINT(runtime/explicit)
    funcs_.emplace_back(std::forward<F>(func));
  }

  /**
   * @brief The function @c genWeights of the given rule / method in the dimensions that have one,
   * else @p defaultFunc. Dimensions with equal handles share a function.
   * @param defaultFunc Function of the other dimensions.
   * @param given       Rules / methods given for the dimensions; has to fit @p nDim.
   * @param nDim        Number of dimensions.
   * @tparam Handle     @c QuadRule or @c InterpolationMethod.
   */
  template <typename Handle>
  NodeWeightFuncs(Func defaultFunc, const DimOverrides<Handle>& given, const size_t nDim)
      : NodeWeightFuncs(std::move(defaultFunc)) {
    if (given.isEmpty()) return;

    std::vector<Handle> handles;  // of the functions 1, 2, ...
    numberOfDim_.assign(nDim, 0);
    for (size_t dim = 0; dim < nDim; dim++) {
      const std::optional<Handle>& handle = given[dim];
      if (!handle) continue;
      const auto idx = static_cast<size_t>(std::ranges::find(handles, *handle) - handles.begin());
      if (idx == handles.size()) {
        handles.push_back(*handle);
        funcs_.push_back([rule = *handle](const NodeSet& set, const std::span<double> out) {
          rule->genWeights(set, out);
        });
      }
      numberOfDim_[dim] = static_cast<uint32_t>(idx + 1);
    }
  }

  /// @brief Returns whether all dimensions have function 0.
  bool sameForAllDims() const noexcept { return numberOfDim_.empty(); }

  /// @brief Returns the number of the function of dimension @p dim.
  uint32_t numberOfDim(const size_t dim) const noexcept {
    return sameForAllDims() ? 0 : numberOfDim_[dim];
  }

  /// @brief Returns function @p number.
  const Func& operator[](const uint32_t number) const noexcept { return funcs_[number]; }

 private:
  std::vector<Func> funcs_;            ///< The functions; the first one is the default.
  std::vector<uint32_t> numberOfDim_;  ///< Per dimension its function; empty: 0 for all.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
