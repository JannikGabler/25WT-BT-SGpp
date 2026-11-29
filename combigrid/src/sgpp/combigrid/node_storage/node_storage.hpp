// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file node_storage.hpp
 * @brief Lazy, thread-safe storage of shared 1D node lines.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/node_storage/node_line_data.hpp>
#include <sgpp/combigrid/miscellaneous/node_storage/node_storage_entry.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_line_key_hash.hpp>
#include <span>
#include <unordered_map>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Lazy storage of 1D node lines (@c NodeLine) keyed by @c NodeLineKey, shared by all its
 * users; @c getGlobalNodeStorage() is the process-wide instance.
 *
 * **Generation.** A line is generated on its first query, by the caller that queries it first,
 * with the generators of its node family (unit lines) or as the @c tools::mapToDomain copy of its
 * unit line (domain lines; the unit-interval key [0, 1] returns the unit line itself). The values
 * are bitwise those of the generators. Lines never move once generated.
 *
 * **Ownership and retention.** Users hold their lines through @c NodeLine handles. Lines in use
 * stay valid and findable (later queries share them) until their last handle is released,
 * independently of the storage (even after it was cleared or destroyed). In addition, the storage
 * itself keeps (*retains*) a unit line until @c clear() iff its number of stored nodes @f$n@f$
 * (including the two boundary nodes) satisfies
 * @f$n \le \min\{\max\{K, S_f\}, R\}@f$, with the keep threshold @f$K@f$, the release threshold
 * @f$R@f$ and the suggestion @f$S_f@f$ = @c NodeFamily::getSuggestedNodeStorageKeepThreshold() of
 * its family. Domain lines are never retained (they are cheap copies, and the set of intervals of a
 * program is unbounded). Released lines die with their last user.
 *
 * **Thread safety.** All methods may be called concurrently. One mutex guards the map; nodes are
 * generated outside of it. A batch (@c getLines) first obtains the unit lines of its domain keys,
 * then all its keys: it creates the missing lines in one pass under the lock, generates them
 * (in parallel with OpenMP, largest first, if they have at least
 * @c constants::node_storage::MIN_NODES_FOR_CONCURRENCY nodes in total and the call is
 * not inside a parallel region already), and only then waits for lines that other callers are
 * generating. Generation never queries the storage and never waits, so concurrent batches
 * cannot deadlock.
 *
 * **Errors.** If the generation of a line throws (e.g. a delta key of a non-nested pair of node
 * sets), the line is removed again and the first exception is rethrown after all lines of the
 * batch were processed; the storage stays usable. A caller waiting for a line whose generation
 * failed generates it itself.
 */
class NodeStorage {
 public:
  /**
   * @brief Creates an empty storage.
   * @param keepThreshold    Keep threshold @f$K@f$ (stored nodes, incl. the boundary nodes).
   * @param releaseThreshold Release threshold @f$R@f$ (upper bound of every retained line).
   * @note The Python bindings copy the default arguments verbatim (see combigrid.i).
   */
  explicit NodeStorage(
      size_t keepThreshold = constants::node_storage::DEFAULT_KEEP_THRESHOLD,
      size_t releaseThreshold = constants::node_storage::DEFAULT_RELEASE_THRESHOLD);

  NodeStorage(const NodeStorage&) = delete;
  NodeStorage& operator=(const NodeStorage&) = delete;

  /**
   * @brief Returns the line of @p key, generating it if no live line of the key exists.
   * @param key Key of the line.
   * @return Handle of the line.
   * @throws std::invalid_argument for an invalid key (null node family, a coarser set with more
   * nodes than the set) and whatever the node family throws (e.g. for a non-nested pair).
   */
  NodeLine getLine(const NodeLineKey& key);

  /**
   * @brief Returns the lines of @p keys (in the same order), generating the missing ones.
   *
   * Duplicate keys share one line. Exceptions: see @ref getLine; the lines of the batch that
   * were generated successfully stay in the storage.
   *
   * @param keys Keys of the lines.
   * @return Handles of the lines.
   */
  std::vector<NodeLine> getLines(std::span<const NodeLineKey> keys);

  /**
   * @brief Releases the storage's own references (the retained lines). Lines in use stay valid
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
   * @return Number of lines the storage keeps until @ref clear.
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
  using LinePtr = std::shared_ptr<misc::NodeLineData>;

  /// The lines of @p keys of one kind (unit keys, or keys with their unit lines in @p unitLines).
  std::vector<LinePtr> acquire(std::span<const NodeLineKey> keys,
                               std::span<const LinePtr> unitLines);

  /// Finds or creates the lines of @p keys under the lock; sorts the indices into @p own (created
  /// here) and @p foreign (being generated by another caller).
  void findOrCreate(std::span<const NodeLineKey> keys, std::vector<LinePtr>& lines,
                    std::vector<size_t>& own, std::vector<size_t>& foreign);

  /// Generates the lines @p own (largest first) and publishes them; rethrows the first error.
  void generateOwn(std::span<const LinePtr> unitLines, std::span<const LinePtr> lines,
                   std::vector<size_t>& own, std::span<std::exception_ptr> errors);

  /// Marks the lines @p own as ready or failed (failed ones removed first); rethrows.
  void publish(std::span<const LinePtr> lines, std::span<const size_t> own,
               std::span<const std::exception_ptr> errors);

  /// Waits for line @p idx of another caller; generates it itself if that caller failed.
  void waitFor(std::span<const NodeLineKey> keys, std::span<const LinePtr> unitLines,
               std::vector<LinePtr>& lines, size_t idx);

  /// Removes the entry of @p line if it still refers to it (lock held).
  void eraseIfCurrent(const misc::NodeLineData& line);

  /// Whether the unit line of @p key is retained under the current thresholds (lock held).
  bool isRetained(const NodeLineKey& key) const;

  /// Applies the retention rule to all live lines (lock held).
  void reclassify();

  /// Removes expired entries once the map has doubled since the last sweep (lock held).
  void maybeSweep();

  mutable std::mutex mutex_;
  std::unordered_map<NodeLineKey, misc::NodeStorageEntry, NodeLineKeyHash> entries_;
  size_t keepThreshold_;
  size_t releaseThreshold_;
  size_t nEntriesAfterSweep_ = 0;
  uint64_t nBatches_ = 0;
};

}  // namespace combigrid
}  // namespace sgpp
