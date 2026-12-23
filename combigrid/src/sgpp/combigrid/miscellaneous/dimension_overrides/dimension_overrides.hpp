// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

// TODO: Generalize documentation
/**
 * @file dimension_overrides.hpp
 * @brief Values an operator call uses instead of the ones of the node families, per dimension.
 */
#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Optional values for the dimensions of a grid, e.g. the quadrature rules given to one
 * operator call: none, one for all dimensions, or a list with one entry per dimension
 * (@c std::nullopt: no value, i.e. the one of the node family).
 *
 * @code
 * QuadratureOptions options;                     // the rules of the node families
 * options.rule = MyRule();                       // MyRule in every dimension
 * options.rule = {MyRule(), std::nullopt};       // 2 dimensions: MyRule in the first one only
 * @endcode
 *
 * @note Braces always make a list: @c {MyRule()} is a list for one dimension.
 *
 * @tparam T Type of the values, e.g. @c QuadRule.
 */
template <typename T>
class DimOverrides {
 public:
  /// @brief No values.
  DimOverrides() = default;

  /**
   * @brief One value for all dimensions (implicit conversion intended).
   * @param value The value or an object that converts to it.
   */
  template <typename U>
    requires(!std::same_as<std::remove_cvref_t<U>, DimOverrides> && std::convertible_to<U, T>)
  DimOverrides(U&& value)  // NOLINT(runtime/explicit)
      : valueOfAllDims_(std::forward<U>(value)) {}

  /**
   * @brief One entry per dimension (implicit conversion intended).
   * @param valueOfDim The entries; an empty list: no values.
   */
  DimOverrides(std::vector<std::optional<T>> valueOfDim)  // NOLINT(runtime/explicit)
      : valueOfDim_(std::move(valueOfDim)) {}

  /// @brief See the constructor from a vector.
  DimOverrides(std::initializer_list<std::optional<T>> valueOfDim) : valueOfDim_(valueOfDim) {}

  /// @brief Returns whether no dimension has a value.
  bool isEmpty() const noexcept {
    return !valueOfAllDims_ && std::ranges::none_of(valueOfDim_, &std::optional<T>::has_value);
  }

  /**
   * @brief Checks that the object fits a grid.
   * @param nDim Number of dimensions of the grid.
   * @throws std::invalid_argument if it is a (non-empty) list with another number of entries.
   */
  void checkNDim(const size_t nDim) const {
    if (!valueOfDim_.empty() && valueOfDim_.size() != nDim) {
      throw std::invalid_argument("The list has " + std::to_string(valueOfDim_.size()) +
                                  " entries, but the grid has " + std::to_string(nDim) +
                                  " dimensions.");
    }
  }

  /// @brief Returns the value of dimension @p dim, if it has one (see @ref checkNDim).
  const std::optional<T>& operator[](const size_t dim) const {
    return valueOfDim_.empty() ? valueOfAllDims_ : valueOfDim_[dim];
  }

  /**
   * @brief Returns one value per dimension: the one of the object if the dimension has one, else
   * the default.
   * @param defaults The defaults, one per dimension of the grid.
   * @throws std::invalid_argument see @ref checkNDim.
   */
  std::vector<T> valuesOr(std::vector<T> defaults) const {
    checkNDim(defaults.size());
    for (size_t dim = 0; dim < defaults.size(); dim++) {
      const std::optional<T>& value = (*this)[dim];
      if (value) defaults[dim] = *value;
    }
    return defaults;
  }

 private:
  std::optional<T> valueOfAllDims_;
  std::vector<std::optional<T>> valueOfDim_;  ///< Empty unless a list was given.
};

}  // namespace combigrid
}  // namespace sgpp
