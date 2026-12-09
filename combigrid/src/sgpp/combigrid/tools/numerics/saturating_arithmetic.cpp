// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <limits>
#include <sgpp/combigrid/tools/numerics/saturating_arithmetic.hpp>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace numerics {

namespace {
constexpr size_t SATURATED = std::numeric_limits<size_t>::max();
constexpr size_t HALF_WORD = size_t{1} << (std::numeric_limits<size_t>::digits / 2);
}  // namespace

/// Two factors below 2^(digits / 2) cannot overflow: no division on the common path.
size_t saturatingMultiply(const size_t a, const size_t b) noexcept {
  if ((a < HALF_WORD && b < HALF_WORD) || a == 0) return a * b;
  return b > SATURATED / a ? SATURATED : a * b;
}

size_t saturatingAdd(const size_t a, const size_t b) noexcept {
  return (b > SATURATED - a) ? SATURATED : a + b;
}

}  // namespace numerics
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
