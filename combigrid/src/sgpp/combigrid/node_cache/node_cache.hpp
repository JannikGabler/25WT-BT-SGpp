// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_cache.hpp
 * @brief Lazy, thread-safe cache of shared 1D node lines.
 */
#pragma once

#include <cstddef>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_cache_policy.hpp>
#include <sgpp/combigrid/miscellaneous/node_cache/node_line_data.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_cache/node_line_key_hash.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Lazy cache of 1D node lines (@c NodeLine) keyed by @c NodeLineKey, shared by all its
 * users; @c getGlobalNodeCache() is the process-wide instance.
 *
 * **Generation.** A line is generated on its first query, by the caller that queries it first,
 * with the generators of its node family (unit lines) or as the @c tools::mapToDomain copy of its
 * unit line (domain lines; the unit-interval key [0, 1] returns the unit line itself). The values
 * are bitwise those of the generators. Lines never move once generated.
 *
 * **Ownership and retention.** Users hold their lines through @c NodeLine handles. Lines in use
 * stay valid and findable (later queries share them) until their last handle is released,
 * independently of the cache (even after it was cleared or destroyed). In addition, the cache
 * itself keeps (*retains*) a unit line until @c clear() iff its number of stored nodes @f$n@f$
 * (including the two boundary nodes) satisfies
 * @f$n \le \min\{\max\{K, S_f\}, R\}@f$, with the keep threshold @f$K@f$, the release threshold
 * @f$R@f$ and the suggestion @f$S_f@f$ = @c NodeFamilyBase::getSuggestedNodeCacheKeepThreshold() of
 * its family. Domain lines are never retained (they are cheap copies, and the set of intervals of a
 * program is unbounded). Released lines die with their last user.
 *
 * **Node families.** Lines are shared by equal families (@c NodeFamilyBase::operator==). A line
 * keeps its family alive; the cache drops a family with the last of its lines (at the latest in the
 * @c clear() after their last use).
 *
 * **Thread safety.** All methods may be called concurrently; concurrent batches cannot deadlock.
 * The nodes are generated outside of the lock, in parallel with OpenMP (largest lines first) if the
 * missing lines of a batch have at least @c constants::node_cache::MIN_NODES_FOR_CONCURRENCY
 * nodes in total and the call is not inside a parallel region already. A batch with domain keys
 * first obtains the unit lines of its keys, then the lines themselves.
 *
 * **Errors.** If the generation of a line throws (e.g. a delta key of a non-nested pair of node
 * sets), the line is removed again and the first exception is rethrown after all lines of the
 * batch were processed; the cache stays usable. A caller waiting for a line whose generation
 * failed generates it itself.
 */
class NodeCache {
 public:
  /**
   * @brief Creates an empty cache.
   * @param keepThreshold    Keep threshold @f$K@f$ (stored nodes, incl. the boundary nodes).
   * @param releaseThreshold Release threshold @f$R@f$ (upper bound of every retained line).
   * @note The Python bindings copy the default arguments verbatim (see combigrid.i).
   */
  explicit NodeCache(size_t keepThreshold = constants::node_cache::DEFAULT_KEEP_THRESHOLD,
                     size_t releaseThreshold = constants::node_cache::DEFAULT_RELEASE_THRESHOLD);

  NodeCache(const NodeCache&) = delete;
  NodeCache& operator=(const NodeCache&) = delete;

  /**
   * @brief Returns the line of @p key, generating it if no live line of the key exists.
   * @param key Key of the line.
   * @return Handle of the line.
   * @throws std::invalid_argument for an invalid key (a coarser set with more nodes than the set)
   * and whatever the node family throws (e.g. for a non-nested pair).
   */
  NodeLine getLine(const NodeLineKey& key);

  /**
   * @brief Returns the lines of @p keys (in the same order), generating the missing ones.
   *
   * Duplicate keys share one line. Exceptions: see @ref getLine; the lines of the batch that
   * were generated successfully stay in the cache.
   *
   * @param keys Keys of the lines.
   * @return Handles of the lines.
   */
  std::vector<NodeLine> getLines(std::span<const NodeLineKey> keys);

  /**
   * @brief Releases the cache's own references (the retained lines). Lines in use stay valid
   * and findable until their last user releases them; they are retained again if a later query
   * finds them and they qualify.
   */
  void clear();

  /**
   * @brief Number of live lines (retained or in use).
   * @return Number of lines.
   */
  size_t nLines() const;

  /**
   * @brief Number of retained lines.
   * @return Number of lines the cache keeps until @ref clear.
   */
  size_t nRetainedLines() const;

  /**
   * @brief Memory of the live lines (nodes and line objects) and of the map, in bytes
   * (approximate: the allocator's overhead is not counted).
   * @return Bytes.
   */
  size_t memoryBytes() const;

  /**
   * @brief Keep threshold @f$K@f$.
   * @return Stored nodes (incl. the boundary nodes).
   */
  size_t getKeepThreshold() const;

  /**
   * @brief Sets the keep threshold @f$K@f$ and re-classifies the existing lines.
   * @param keepThreshold Stored nodes (incl. the boundary nodes).
   */
  void setKeepThreshold(size_t keepThreshold);

  /**
   * @brief Release threshold @f$R@f$.
   * @return Stored nodes (incl. the boundary nodes).
   */
  size_t getReleaseThreshold() const;

  /**
   * @brief Sets the release threshold @f$R@f$ and re-classifies the existing lines.
   * @param releaseThreshold Stored nodes (incl. the boundary nodes).
   */
  void setReleaseThreshold(size_t releaseThreshold);

 private:
  using Cache = misc::SharedCache<NodeLineKey, misc::NodeLineData, NodeLineKeyHash,
                                  misc::NodeLineCachePolicy>;

  Cache cache_;
};

}  // namespace combigrid
}  // namespace sgpp
