// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <bit>
#include <cstdint>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_line_key_hash.hpp>

namespace sgpp {
namespace combigrid {

/**
 * FNV-style mixing of the five fields with an extra shift per step (the keys of one storage
 * differ mostly in the counts, which are small integers).
 */
size_t NodeLineKeyHash::operator()(const NodeLineKey& key) const noexcept {
  uint64_t hash = std::bit_cast<uint64_t>(key.nodeFamily) * 0x9E3779B97F4A7C15ULL;

  for (const uint64_t value : {uint64_t{key.nInnerNodes}, uint64_t{key.nInnerNodesOfCoarserSet},
                               std::bit_cast<uint64_t>(key.interval.first),
                               std::bit_cast<uint64_t>(key.interval.second)}) {
    hash = (hash ^ value) * 0x100000001B3ULL;
    hash ^= hash >> 29;
  }

  return static_cast<size_t>(hash);
}

}  // namespace combigrid
}  // namespace sgpp
