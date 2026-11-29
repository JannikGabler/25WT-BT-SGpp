// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <omp.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <sgpp/combigrid/constants.hpp>
#include <sgpp/combigrid/miscellaneous/node_storage/node_line_data.hpp>
#include <sgpp/combigrid/miscellaneous/node_storage/node_storage_entry.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_storage/node_line.hpp>
#include <sgpp/combigrid/node_storage/node_line_key.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace {

using LinePtr = std::shared_ptr<misc::NodeLineData>;

/// Generates the nodes of the unit line @p line with the generators of its family, directly into
/// a buffer of its final size (no zero fill, no copy).
void generateUnitLine(misc::NodeLineData& line) {
  const NodeLineKey& key = line.key;

  if (key.nodeFamily == nullptr) {
    throw std::invalid_argument("The node family of a key must not be null.");
  }

  const size_t nNodes = key.nStoredNodes();
  auto nodes = std::make_unique_for_overwrite<double[]>(nNodes);
  const std::span<double> out(nodes.get(), nNodes);

  if (key.isDeltaLine()) {
    key.nodeFamily->genDeltaNodesWithBoundary(key.nInnerNodes, key.nInnerNodesOfCoarserSet, out);
  } else {
    key.nodeFamily->genNodesWithBoundary(key.nInnerNodes + 2, out);
  }

  line.nodes = std::move(nodes);
  line.nNodes = nNodes;
}

/// Maps the (generated) unit line @p unitLine onto the interval of the domain line @p line.
void generateDomainLine(const misc::NodeLineData& unitLine, misc::NodeLineData& line) {
  const size_t nNodes = unitLine.nNodes;
  const double lower = line.key.interval.first;
  const double width = line.key.interval.second - lower;

  auto nodes = std::make_unique_for_overwrite<double[]>(nNodes);
  for (size_t i = 0; i < nNodes; i++) {
    nodes[i] = tools::mapToDomain(unitLine.nodes[i], lower, width);
  }

  line.nodes = std::move(nodes);
  line.nNodes = nNodes;
}

/// Nodes of the line of @p key for ordering and the parallelization threshold (no exception for
/// invalid keys: their generation throws later).
size_t estimatedNodes(const NodeLineKey& key) {
  return key.nInnerNodesOfCoarserSet <= key.nInnerNodes
             ? static_cast<size_t>(key.nInnerNodes) - key.nInnerNodesOfCoarserSet + 2
             : 0;
}

bool insideParallelRegion() { return omp_in_parallel() != 0; }

std::vector<NodeLine> toHandles(std::vector<LinePtr>&& lines) {
  std::vector<NodeLine> result;
  result.reserve(lines.size());

  for (LinePtr& line : lines) result.emplace_back(std::move(line));

  return result;
}

}  // namespace

NodeStorage::NodeStorage(const size_t keepThreshold, const size_t releaseThreshold)
    : keepThreshold_(keepThreshold), releaseThreshold_(releaseThreshold) {}

NodeLine NodeStorage::getLine(const NodeLineKey& key) {
  return std::move(getLines(std::span<const NodeLineKey>(&key, 1))[0]);
}

/**
 * Phase 1 obtains the unit lines of the domain keys, phase 2 all keys: the domain lines are mapped
 * from the phase-1 handles, so that no generation needs to query the storage (or wait).
 */
std::vector<NodeLine> NodeStorage::getLines(const std::span<const NodeLineKey> keys) {
  std::vector<NodeLineKey> unitKeys;
  std::vector<size_t> domainKeyIdx;
  for (size_t i = 0; i < keys.size(); i++) {
    if (!keys[i].isUnitLine()) {
      unitKeys.push_back(keys[i].unitKey());
      domainKeyIdx.push_back(i);
    }
  }

  std::vector<LinePtr> unitLines;
  if (!unitKeys.empty()) {
    std::vector<LinePtr> unitLinesOfDomainKeys = acquire(unitKeys, {});
    unitLines.resize(keys.size());
    for (size_t j = 0; j < domainKeyIdx.size(); j++) {
      unitLines[domainKeyIdx[j]] = std::move(unitLinesOfDomainKeys[j]);
    }
  }

  return toHandles(acquire(keys, unitLines));
}

/**
 * All buffers are allocated before the lock pass: from then on until the lines are published,
 * nothing may throw except the generation itself (whose errors are caught per line), since other
 * callers may already wait for the created lines.
 */
std::vector<NodeStorage::LinePtr> NodeStorage::acquire(const std::span<const NodeLineKey> keys,
                                                       const std::span<const LinePtr> unitLines) {
  std::vector<LinePtr> lines(keys.size());
  std::vector<size_t> own, foreign;
  own.reserve(keys.size());
  foreign.reserve(keys.size());
  std::vector<std::exception_ptr> errors(keys.size());

  findOrCreate(keys, lines, own, foreign);
  generateOwn(unitLines, lines, own, errors);

  for (const size_t idx : foreign) waitFor(keys, unitLines, lines, idx);

  return lines;
}

void NodeStorage::findOrCreate(const std::span<const NodeLineKey> keys, std::vector<LinePtr>& lines,
                               std::vector<size_t>& own, std::vector<size_t>& foreign) {
  std::lock_guard lock(mutex_);

  const uint64_t batch = ++nBatches_;

  try {
    for (size_t i = 0; i < keys.size(); i++) {
      misc::NodeStorageEntry& entry = entries_[keys[i]];
      lines[i] = entry.line.lock();
      if (lines[i] == nullptr) {
        lines[i] = std::make_shared<misc::NodeLineData>();
        lines[i]->key = keys[i];
        entry = {lines[i], isRetained(keys[i]) ? lines[i] : nullptr, batch};
        own.push_back(i);
        continue;
      }
      if (entry.retained == nullptr && isRetained(keys[i])) entry.retained = lines[i];
      if (entry.creatorBatch != batch &&
          lines[i]->state.load(std::memory_order_acquire) != misc::NodeLineData::READY) {
        foreign.push_back(i);
      }
    }
    maybeSweep();
  } catch (...) {  // Allocation failure: nobody has seen the created lines yet
    for (const size_t i : own) eraseIfCurrent(*lines[i]);
    throw;
  }
}

/**
 * The lines are generated largest first (dynamic schedule), each into its own buffer, allocated
 * by the thread that fills it. A batch inside a parallel region runs serially.
 */
void NodeStorage::generateOwn(const std::span<const LinePtr> unitLines,
                              const std::span<const LinePtr> lines, std::vector<size_t>& own,
                              const std::span<std::exception_ptr> errors) {
  std::sort(own.begin(), own.end(), [&](const size_t a, const size_t b) {
    return estimatedNodes(lines[a]->key) > estimatedNodes(lines[b]->key);
  });

  size_t nNodes = 0;
  for (const size_t i : own) nNodes += estimatedNodes(lines[i]->key);

  const bool parallel = own.size() > 1 &&
                        nNodes >= constants::node_storage::MIN_NODES_FOR_CONCURRENCY &&
                        !insideParallelRegion();

#pragma omp parallel for schedule(dynamic) if (parallel)
  for (size_t j = 0; j < own.size(); j++) {
    misc::NodeLineData& line = *lines[own[j]];
    try {
      if (unitLines.empty() || unitLines[own[j]] == nullptr) {
        generateUnitLine(line);
      } else {
        generateDomainLine(*unitLines[own[j]], line);
      }
    } catch (...) {
      errors[j] = std::current_exception();
    }
  }

  publish(lines, own, errors.first(own.size()));
}

void NodeStorage::publish(const std::span<const LinePtr> lines, const std::span<const size_t> own,
                          const std::span<const std::exception_ptr> errors) {
  std::exception_ptr firstError;

  for (const std::exception_ptr& error : errors) {
    if (error != nullptr && firstError == nullptr) firstError = error;
  }

  if (firstError != nullptr) {  // Remove the failed lines before anybody can see FAILED
    std::lock_guard lock(mutex_);
    for (size_t j = 0; j < own.size(); j++) {
      if (errors[j] != nullptr) eraseIfCurrent(*lines[own[j]]);
    }
  }

  for (size_t j = 0; j < own.size(); j++) {
    std::atomic<uint8_t>& state = lines[own[j]]->state;
    state.store(errors[j] == nullptr ? misc::NodeLineData::READY : misc::NodeLineData::FAILED,
                std::memory_order_release);
    state.notify_all();
  }

  if (firstError != nullptr) std::rethrow_exception(firstError);
}

void NodeStorage::waitFor(const std::span<const NodeLineKey> keys,
                          const std::span<const LinePtr> unitLines, std::vector<LinePtr>& lines,
                          const size_t idx) {
  const std::atomic<uint8_t>& state = lines[idx]->state;
  uint8_t current = state.load(std::memory_order_acquire);

  while (current == misc::NodeLineData::GENERATING) {
    state.wait(current, std::memory_order_acquire);
    current = state.load(std::memory_order_acquire);
  }

  if (current == misc::NodeLineData::READY) return;

  // The generating caller failed: generate the line here (rethrows if the error recurs)
  const std::span<const LinePtr> unitLine =
      unitLines.empty() ? std::span<const LinePtr>() : unitLines.subspan(idx, 1);
  lines[idx] = std::move(acquire(keys.subspan(idx, 1), unitLine)[0]);
}

void NodeStorage::eraseIfCurrent(const misc::NodeLineData& line) {
  const auto it = entries_.find(line.key);
  if (it != entries_.end() && it->second.line.lock().get() == &line) entries_.erase(it);
}

bool NodeStorage::isRetained(const NodeLineKey& key) const {
  if (!key.isUnitLine() || key.nodeFamily == nullptr) return false;

  const size_t nNodes = estimatedNodes(key);
  const size_t threshold =
      std::min(std::max(keepThreshold_, key.nodeFamily->getSuggestedNodeStorageKeepThreshold()),
               releaseThreshold_);

  return nNodes > 0 && nNodes <= threshold;
}

void NodeStorage::reclassify() {
  for (auto& [key, entry] : entries_) {
    LinePtr line = entry.line.lock();
    entry.retained = (line != nullptr && isRetained(key)) ? std::move(line) : nullptr;
  }
}

void NodeStorage::maybeSweep() {
  if (entries_.size() < 2 * nEntriesAfterSweep_ + 64) return;
  std::erase_if(entries_,
                [](const auto& keyAndEntry) { return keyAndEntry.second.line.expired(); });
  nEntriesAfterSweep_ = entries_.size();
}

void NodeStorage::clear() {
  std::lock_guard lock(mutex_);

  for (auto& [key, entry] : entries_) entry.retained = nullptr;
  std::erase_if(entries_,
                [](const auto& keyAndEntry) { return keyAndEntry.second.line.expired(); });
  nEntriesAfterSweep_ = entries_.size();
}

size_t NodeStorage::nLines() const {
  std::lock_guard lock(mutex_);

  return static_cast<size_t>(std::count_if(
      entries_.begin(), entries_.end(), [](const auto& kv) { return !kv.second.line.expired(); }));
}

size_t NodeStorage::nRetainedLines() const {
  std::lock_guard lock(mutex_);

  return static_cast<size_t>(std::count_if(entries_.begin(), entries_.end(), [](const auto& kv) {
    return kv.second.retained != nullptr;
  }));
}

/**
 * Per map node the key, the entry and two pointers (next, cached hash), plus the bucket array;
 * lines being generated are counted with their final size.
 */
size_t NodeStorage::memoryBytes() const {
  std::lock_guard lock(mutex_);

  size_t bytes = sizeof(*this) + entries_.bucket_count() * sizeof(void*) +
                 entries_.size() * (sizeof(decltype(entries_)::value_type) + 2 * sizeof(void*));

  for (const auto& [key, entry] : entries_) {
    // Counted from the key: the node count of a line is written by its generation (no lock)
    if (!entry.line.expired()) {
      bytes += sizeof(misc::NodeLineData) + estimatedNodes(key) * sizeof(double);
    }
  }

  return bytes;
}

size_t NodeStorage::getKeepThreshold() const {
  std::lock_guard lock(mutex_);

  return keepThreshold_;
}

void NodeStorage::setKeepThreshold(const size_t keepThreshold) {
  std::lock_guard lock(mutex_);

  keepThreshold_ = keepThreshold;
  reclassify();
}

size_t NodeStorage::getReleaseThreshold() const {
  std::lock_guard lock(mutex_);

  return releaseThreshold_;
}

void NodeStorage::setReleaseThreshold(const size_t releaseThreshold) {
  std::lock_guard lock(mutex_);

  releaseThreshold_ = releaseThreshold;
  reclassify();
}

}  // namespace combigrid
}  // namespace sgpp
