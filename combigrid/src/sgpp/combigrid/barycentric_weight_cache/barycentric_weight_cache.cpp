// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cstddef>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_cache.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/miscellaneous/barycentric_weight_cache/barycentric_weight_cache_policy.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/tools/operators/global_interpolation/interpolation_methods/default_methods/barycentric_formula.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

std::vector<double> generateWeights(const BarycentricWeightKey& key) {
  const base::DataVector nodes =
      key.nodeFamily->genNodes(static_cast<GPCntType>(key.nNodes()), key.includeBoundary);
  return tools::barycentricFormulaWeights(nodes);
}

}  // namespace

BarycentricWeightCache::BarycentricWeightCache(const size_t keepThreshold)
    : cache_({keepThreshold}) {}

BarycentricWeightCache::Weights BarycentricWeightCache::getWeights(
    const BarycentricWeightKey& key) {
  if (key.nodeFamily == nullptr || key.nNodes() < 2) {
    throw std::invalid_argument("Barycentric weights need a node family and at least two nodes.");
  }

  Cache::Handle item = std::move(cache_.getOrGenerate(
      std::span<const BarycentricWeightKey>(&key, 1),
      [](const BarycentricWeightKey& k, size_t) { return generateWeights(k); })[0]);
  const std::vector<double>* const weights = &(item->value);

  return Weights(std::move(item), weights);  // Shares the ownership of the item
}

void BarycentricWeightCache::clear() { cache_.clear(); }

size_t BarycentricWeightCache::nEntries() const { return cache_.nItems(); }

size_t BarycentricWeightCache::nRetainedEntries() const { return cache_.nRetainedItems(); }

size_t BarycentricWeightCache::memoryBytes() const { return cache_.memoryBytes(); }

size_t BarycentricWeightCache::getKeepThreshold() const { return cache_.getPolicy().keepThreshold; }

void BarycentricWeightCache::setKeepThreshold(const size_t keepThreshold) {
  cache_.updatePolicy(
      [&](misc::BarycentricWeightCachePolicy& p) { p.keepThreshold = keepThreshold; });
}

}  // namespace combigrid
}  // namespace sgpp
