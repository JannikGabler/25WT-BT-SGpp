// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <omp.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/tools/dimension_adaptive_refinement/criteria_validation.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <stdexcept>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace tools {
namespace dim_adapt_ref {

namespace {

constexpr LvlType UNLIMITED_LEVEL = std::numeric_limits<LvlType>::max();

void require(const bool condition, const char* message) {
  if (!condition) {
    throw std::invalid_argument(message);
  }
}

bool hasTolerance(const DimAdaptRefCriteria& criteria) {
  return criteria.relTolerance > 0.0 || criteria.absTolerance > 0.0;
}

/// Whether some criterion bounds the call (a tolerance alone counts: the user's choice).
bool isBounded(const DimAdaptRefCriteria& criteria, const size_t nDim) {
  const std::vector<LvlType> maxLevel = maxLevelPerDim(criteria, nDim);
  const bool levelsBounded =
      std::ranges::none_of(maxLevel, [](const LvlType lvl) { return lvl == UNLIMITED_LEVEL; });

  return hasTolerance(criteria) || criteria.maxTensorGrids != std::numeric_limits<size_t>::max() ||
         criteria.maxEvaluations != std::numeric_limits<size_t>::max() ||
         std::isfinite(criteria.maxSeconds) || levelsBounded;
}

}  // namespace

void validateCriteria(const DimAdaptRefCriteria& criteria, const size_t nDim,
                      const size_t nErrorContributions) {
  require(criteria.relTolerance >= 0.0 && criteria.absTolerance >= 0.0,
          "Tolerances must be non-negative numbers");
  require(criteria.bulkThreshold >= 0.0 && criteria.bulkThreshold <= 1.0,
          "Attribute 'bulkThreshold' must be in [0, 1]");
  require(criteria.minTensorGrids <= criteria.maxTensorGrids,
          "Attribute 'minTensorGrids' must not exceed maxTensorGrids");
  require(criteria.maxSeconds >= 0.0, "maxSeconds must be a non-negative number");
  require(criteria.maxLevel.size() <= 1 || criteria.maxLevel.size() == nDim,
          "Attribute 'maxLevel' needs 0, 1 or nDim entries");
  require(!hasTolerance(criteria) || nErrorContributions > 0,
          "A tolerance needs an indicator with error contributions");
  require(isBounded(criteria, nDim),
          "No criterion bounds the call (set a tolerance, a budget or a finite maxLevel)");
  require(static_cast<bool>(criteria.outputNorm), "outputNorm must not be empty");
  if (nErrorContributions > 0) {  // e.g. weightedMaxNorm for another number of outputs
    criteria.outputNorm(std::vector<double>(nErrorContributions, 0.0));
  }
}

std::vector<LvlType> maxLevelPerDim(const DimAdaptRefCriteria& criteria, const size_t nDim) {
  if (criteria.maxLevel.size() == nDim) return criteria.maxLevel;
  const LvlType lvl = criteria.maxLevel.empty() ? UNLIMITED_LEVEL : criteria.maxLevel.front();
  return std::vector<LvlType>(nDim, lvl);
}

size_t effectiveMaxBulk(const DimAdaptRefCriteria& criteria) {
  if (criteria.maxBulk > 0) return criteria.maxBulk;
  return 4 * static_cast<size_t>(std::max(omp_get_max_threads(), 1));
}

}  // namespace dim_adapt_ref
}  // namespace tools

}  // namespace combigrid
}  // namespace sgpp
