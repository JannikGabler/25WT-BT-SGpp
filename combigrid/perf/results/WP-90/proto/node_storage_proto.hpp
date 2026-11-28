// Prototype (WP-90, not library code): the NodeStorage core of design.md — lazy lines keyed by
// (family, nInner, nInnerCoarser, interval), one allocation per line incl. the boundary nodes,
// shared ownership by the users, per-line retention, batch acquisition with parallel generation of
// the lines the caller created, waiting for lines other callers generate only afterwards.
//
// Deadlock rule (found by the first version of this prototype, which hung in the stress test):
// generation never queries the storage. The first version generated a domain line by looking up
// its unit line again; after a concurrent clear() had removed that entry, the lookup could wait
// for a line another thread had created but not generated yet, while that thread waited (inside
// its own generation) for a line of the first one. Now domain lines are mapped from the unit-line
// handles of a first phase, and clear() keeps the entries of lines in use (they stay findable).
//
// Delta lines are generated with the existing level-based family API (prototype only; the count
// form is the implementation's job): nInner = 2^(l+1) - 1, nInnerCoarser = 2^l - 1 (doubling).
#pragma once

#include <algorithm>
#include <atomic>
#include <bit>
#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <span>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/tools/data_vector/normalization.hpp>

namespace proto {

using sgpp::combigrid::GPCntType;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::NodeFamily;

struct NodeLineKey {
  const NodeFamily* family = nullptr;
  GPCntType nInner = 0;
  GPCntType nInnerCoarser = 0;  // 0: regular line, else delta line
  double lower = 0.0, upper = 1.0;

  bool isUnit() const {
    return std::bit_cast<uint64_t>(lower) == std::bit_cast<uint64_t>(0.0) &&
           std::bit_cast<uint64_t>(upper) == std::bit_cast<uint64_t>(1.0);
  }
  NodeLineKey unitKey() const { return {family, nInner, nInnerCoarser, 0.0, 1.0}; }
  bool operator==(const NodeLineKey& o) const {
    return family == o.family && nInner == o.nInner && nInnerCoarser == o.nInnerCoarser &&
           std::bit_cast<uint64_t>(lower) == std::bit_cast<uint64_t>(o.lower) &&
           std::bit_cast<uint64_t>(upper) == std::bit_cast<uint64_t>(o.upper);
  }
};

struct NodeLineKeyHash {
  size_t operator()(const NodeLineKey& k) const noexcept {
    uint64_t h = std::bit_cast<uint64_t>(k.family) * 0x9E3779B97F4A7C15ull;
    for (uint64_t v : {uint64_t{k.nInner}, uint64_t{k.nInnerCoarser},
                       std::bit_cast<uint64_t>(k.lower), std::bit_cast<uint64_t>(k.upper)}) {
      h = (h ^ v) * 0x100000001B3ull;
      h ^= h >> 29;
    }
    return static_cast<size_t>(h);
  }
};

/// One stored line: [0, inner..., 1] (inner = regular inner nodes or delta inner nodes).
struct NodeLineData {
  enum State : int { GENERATING = 0, READY = 1, FAILED = 2 };
  std::vector<double> nodes;
  std::atomic<int> state{GENERATING};
};

using LinePtr = std::shared_ptr<NodeLineData>;

/// Handle of a user (shared ownership); the views take spans from it.
class NodeLine {
 public:
  NodeLine() = default;
  explicit NodeLine(std::shared_ptr<const NodeLineData> d) : data_(std::move(d)) {}
  std::span<const double> nodes(bool includeBoundary) const {
    const std::span<const double> all(data_->nodes);
    return includeBoundary ? all : all.subspan(1, all.size() - 2);
  }
  const NodeLineData* get() const { return data_.get(); }

 private:
  std::shared_ptr<const NodeLineData> data_;
};

class NodeStorage {
 public:
  NodeStorage(size_t keep = 4096, size_t release = size_t{1} << 20)
      : keep_(keep), release_(release) {}

  /// Never destroyed: no static destruction order issues.
  static NodeStorage& global() {
    static NodeStorage* const instance = new NodeStorage();
    return *instance;
  }

  NodeLine get(const NodeLineKey& key) { return std::move(acquire({&key, 1})[0]); }

  /// Batch: the unit lines of the domain keys first, then all keys (domain lines mapped from the
  /// phase-1 handles).
  std::vector<NodeLine> acquire(std::span<const NodeLineKey> keys) {
    std::vector<NodeLineKey> unitKeys;
    std::vector<size_t> unitOf(keys.size(), SIZE_MAX);
    for (size_t i = 0; i < keys.size(); i++) {
      if (!keys[i].isUnit()) {
        unitOf[i] = unitKeys.size();
        unitKeys.push_back(keys[i].unitKey());
      }
    }
    const std::vector<LinePtr> unitLines = acquireSameKind(unitKeys, {}, {});
    return toHandles(acquireSameKind(keys, unitLines, unitOf));
  }

  /// Drops the storage's own references; lines in use stay valid and findable.
  void clear() {
    std::lock_guard lock(mutex_);
    for (auto& [key, entry] : map_) entry.kept = nullptr;
    std::erase_if(map_, [](const auto& kv) { return kv.second.weak.expired(); });
    sizeAfterSweep_ = map_.size();
  }

  /// Re-classifies the existing lines.
  void setKeepThreshold(size_t keep) {
    std::lock_guard lock(mutex_);
    keep_ = keep;
    for (auto& [key, entry] : map_) {
      LinePtr line = entry.weak.lock();
      entry.kept = (line && isKept(key)) ? line : nullptr;
    }
  }

  size_t nLines() const {
    std::lock_guard lock(mutex_);
    size_t n = 0;
    for (const auto& [key, entry] : map_) n += !entry.weak.expired();
    return n;
  }

  size_t nEntries() const {
    std::lock_guard lock(mutex_);
    return map_.size();
  }

 private:
  struct Entry {
    std::weak_ptr<NodeLineData> weak;
    LinePtr kept;  // non-null iff retained
  };

  bool isKept(const NodeLineKey& key) const {
    const size_t suggested = 0;  // NodeFamily suggestion (built-ins: 0)
    const size_t threshold = std::min(std::max(keep_, suggested), release_);
    return key.isUnit() && key.nInner + 2 <= threshold;  // domain lines are never kept
  }

  static std::vector<NodeLine> toHandles(std::vector<LinePtr> lines) {
    std::vector<NodeLine> result;
    result.reserve(lines.size());
    for (auto& line : lines) result.emplace_back(std::move(line));
    return result;
  }

  /// Lock pass (find or create), generation of the own lines, then waiting for foreign ones.
  std::vector<LinePtr> acquireSameKind(std::span<const NodeLineKey> keys,
                                       std::span<const LinePtr> unitLines,
                                       std::span<const size_t> unitOf) {
    std::vector<LinePtr> lines(keys.size());
    std::vector<size_t> own, foreign;
    {
      std::lock_guard lock(mutex_);
      std::unordered_set<const NodeLineData*> created;
      for (size_t i = 0; i < keys.size(); i++) {
        Entry& entry = map_[keys[i]];
        lines[i] = entry.weak.lock();
        if (lines[i] == nullptr) {
          lines[i] = std::make_shared<NodeLineData>();
          entry.weak = lines[i];
          entry.kept = isKept(keys[i]) ? lines[i] : nullptr;
          created.insert(lines[i].get());
          own.push_back(i);
        } else if (!created.contains(lines[i].get()) &&
                   lines[i]->state.load(std::memory_order_acquire) != NodeLineData::READY) {
          foreign.push_back(i);
        }
      }
      maybeSweep();
    }
    generateOwn(keys, lines, own, unitLines, unitOf);
    for (size_t i : foreign) waitFor(keys, lines, i, unitLines, unitOf);
    return lines;
  }

  /// Own lines in parallel; exceptions are collected and rethrown after the loop.
  void generateOwn(std::span<const NodeLineKey> keys, std::vector<LinePtr>& lines,
                   const std::vector<size_t>& own, std::span<const LinePtr> unitLines,
                   std::span<const size_t> unitOf) {
    size_t nNodes = 0;
    for (size_t i : own) nNodes += keys[i].nInner;
    std::vector<std::exception_ptr> errors(own.size());
#pragma omp parallel for schedule(dynamic) if (nNodes >= 100000)
    for (size_t j = 0; j < own.size(); j++) {
      const size_t i = own[j];
      try {
        const NodeLineData* unit = keys[i].isUnit() ? nullptr : unitLines[unitOf[i]].get();
        generate(keys[i], unit, *lines[i]);
      } catch (...) {
        errors[j] = std::current_exception();
      }
    }
    std::exception_ptr first;
    for (size_t j = 0; j < own.size(); j++) {
      NodeLineData& line = *lines[own[j]];
      if (errors[j]) {
        if (!first) first = errors[j];
        eraseIfCurrent(keys[own[j]], &line);
        line.state.store(NodeLineData::FAILED, std::memory_order_release);
      } else {
        line.state.store(NodeLineData::READY, std::memory_order_release);
      }
      line.state.notify_all();
    }
    if (first) std::rethrow_exception(first);
  }

  void waitFor(std::span<const NodeLineKey> keys, std::vector<LinePtr>& lines, const size_t i,
               std::span<const LinePtr> unitLines, std::span<const size_t> unitOf) {
    int s = lines[i]->state.load(std::memory_order_acquire);
    while (s == NodeLineData::GENERATING) {
      lines[i]->state.wait(s, std::memory_order_acquire);
      s = lines[i]->state.load(std::memory_order_acquire);
    }
    if (s == NodeLineData::READY) return;
    // The generating caller failed: try once more ourselves (rethrows if the error recurs)
    const size_t zero = 0;
    lines[i] = keys[i].isUnit()
                   ? std::move(acquireSameKind(keys.subspan(i, 1), {}, {})[0])
                   : std::move(acquireSameKind(keys.subspan(i, 1),
                                               unitLines.subspan(unitOf[i], 1), {&zero, 1})[0]);
  }

  void eraseIfCurrent(const NodeLineKey& key, const NodeLineData* line) {
    std::lock_guard lock(mutex_);
    auto it = map_.find(key);
    if (it != map_.end() && it->second.weak.lock().get() == line) map_.erase(it);
  }

  /// Amortized removal of expired entries (under the lock).
  void maybeSweep() {
    if (map_.size() < 2 * sizeAfterSweep_ + 64) return;
    std::erase_if(map_, [](const auto& kv) { return kv.second.weak.expired(); });
    sizeAfterSweep_ = map_.size();
  }

  /// Fills @p line; never queries the storage (see the deadlock rule above).
  static void generate(const NodeLineKey& key, const NodeLineData* unit, NodeLineData& line) {
    if (unit != nullptr) {
      const double width = key.upper - key.lower;
      line.nodes.resize(unit->nodes.size());
      for (size_t i = 0; i < unit->nodes.size(); i++)
        line.nodes[i] = sgpp::combigrid::tools::mapToDomain(unit->nodes[i], key.lower, width);
      return;
    }
    sgpp::base::DataVector out;
    if (key.nInnerCoarser == 0) {
      out = key.family->genNodes(key.nInner + 2, true);
    } else {
      const LvlType lvl = static_cast<LvlType>(std::bit_width(key.nInner) - 1);  // doubling
      if (key.nInnerCoarser != (key.nInner - 1) / 2) throw std::invalid_argument("not nested");
      out = key.family->genDeltaNodes(lvl, sgpp::combigrid::doublingLvl2GPCntFunction, true);
    }
    line.nodes.assign(out.begin(), out.end());
  }

  mutable std::mutex mutex_;
  std::unordered_map<NodeLineKey, Entry, NodeLineKeyHash> map_;
  size_t keep_, release_;
  size_t sizeAfterSweep_ = 0;
};

}  // namespace proto
