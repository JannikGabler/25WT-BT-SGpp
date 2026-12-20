// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_weight_cache.hpp
 * @brief Lazy, thread-safe cache of the weights of the generic barycentric formula.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key.hpp>
#include <sgpp/combigrid/barycentric_weight_cache/barycentric_weight_key_hash.hpp>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/barycentric_weight_cache/barycentric_weight_cache_policy.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Cache of the weights of the generic barycentric formula
 * (@c tools::barycentricFormulaWeights), one entry per node set (@c BarycentricWeightKey);
 * @c getGlobalBarycentricWeightCache() is the process-wide instance.
 *
 * The weights of n nodes cost @f$O(n^2)@f$, an evaluation with them @f$O(n)@f$. The interpolation
 * methods of the node families (@c NodeFamily::getInterpolationMethod) take their weights from the
 * global instance, so users need the cache itself only to inspect or limit its memory.
 *
 * @warning A node family must outlive every use of its entries (see @c BarycentricWeightKey).
 *
 * **Generation.** The weights of a key are computed by its first query from the nodes of its family
 * (@c NodeFamily::genNodes, bitwise the nodes of the unit lines of a @c NodeCache).
 *
 * **Ownership and retention.** Weights in use stay valid and findable until their last user
 * releases them, independently of the cache. In addition, the cache itself keeps (*retains*) the
 * weights of every node set with at most @f$K@f$ nodes (keep threshold) until @ref clear. By
 * default it retains all: n weights take 8 n bytes, little compared with the time to compute them.
 *
 * **Thread safety.** All methods may be called concurrently. A query takes a lock (about 0.1 us):
 * obtain the weights once and evaluate many points with them, not once per evaluation.
 *
 * **Errors.** If the generation throws, the exception reaches the caller and the cache stays
 * usable.
 */
class BarycentricWeightCache {
 public:
  /// Shared, read-only weights of a node set, one per node in ascending order of the nodes.
  using Weights = std::shared_ptr<const std::vector<double>>;

  /**
   * @brief Creates an empty cache.
   * @param keepThreshold Keep threshold @f$K@f$ (number of nodes, incl. the boundary nodes).
   */
  explicit BarycentricWeightCache(
      size_t keepThreshold = constants::barycentric_weight_cache::DEFAULT_KEEP_THRESHOLD);

  BarycentricWeightCache(const BarycentricWeightCache&) = delete;
  BarycentricWeightCache& operator=(const BarycentricWeightCache&) = delete;

  /**
   * @brief Returns the weights of the node set of @p key, computing them if there is no live entry.
   * @param key Key of a node set with at least two nodes.
   * @return The weights (never null).
   * @throws std::invalid_argument for a null node family or fewer than two nodes, and whatever the
   * node family throws.
   */
  Weights getWeights(const BarycentricWeightKey& key);

  /**
   * @brief Releases the cache's own references (the retained weights). Weights in use stay valid
   * and findable until their last user releases them.
   */
  void clear();

  /**
   * @brief Number of live entries (retained or in use).
   * @return Number of node sets.
   */
  size_t nEntries() const;

  /**
   * @brief Number of retained entries.
   * @return Number of node sets whose weights the cache keeps until @ref clear.
   */
  size_t nRetainedEntries() const;

  /**
   * @brief Memory of the live entries and of the map, in bytes (approximate: the allocator's
   * overhead is not counted).
   * @return Bytes.
   */
  size_t memoryBytes() const;

  /**
   * @brief Keep threshold @f$K@f$.
   * @return Number of nodes (incl. the boundary nodes).
   */
  size_t getKeepThreshold() const;

  /**
   * @brief Sets the keep threshold @f$K@f$ and re-classifies the existing entries.
   * @param keepThreshold Number of nodes (incl. the boundary nodes); 0 retains nothing.
   */
  void setKeepThreshold(size_t keepThreshold);

 private:
  using Cache = misc::SharedCache<BarycentricWeightKey, std::vector<double>,
                                  BarycentricWeightKeyHash, misc::BarycentricWeightCachePolicy>;

  Cache cache_;
};

}  // namespace combigrid
}  // namespace sgpp
