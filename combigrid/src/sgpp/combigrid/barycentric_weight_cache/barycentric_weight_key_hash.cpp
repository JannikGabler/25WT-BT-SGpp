// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <bit>
#include <cstdint>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key_hash.hpp>

namespace sgpp {
namespace combigrid {

size_t BarycentricWeightKeyHash::operator()(const BarycentricWeightKey& key) const noexcept {
  const uint64_t nodeSet = (uint64_t{key.nInnerNodes} << 1) | uint64_t{key.includeBoundary};
  const uint64_t hash = (std::bit_cast<uint64_t>(key.nodeFamily) ^ nodeSet) * 0x9E3779B97F4A7C15ULL;

  return static_cast<size_t>(hash ^ (hash >> 32));
}

}  // namespace combigrid
}  // namespace sgpp
