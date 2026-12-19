// WP-136 phase 1 prototype (not library code): the generic machinery of NodeStorage as a class
// template, with switches for the measured variants. Node-specific parts: proto_node_cache.hpp.
#pragma once

#include <omp.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace proto {

/// Variant switches (all off = the algorithm of NodeStorage today).
struct Opt {
  bool noRegion = false;   ///< no OpenMP region unless the batch is generated in parallel
  bool hitPath = false;    ///< find() first: batches with hits only take one pass
  bool sharedLock = false; ///< find() under a shared lock
  bool retainedCopy = false;  ///< copy the retained handle instead of weak_ptr::lock
  bool largeSerially = false; ///< items above policy.ownRegionCost() outside the parallel loop
};

template <class Key, class Value>
struct Item {
  static constexpr uint8_t GENERATING = 0, READY = 1, FAILED = 2;
  Key key;
  Value value;
  std::atomic<uint8_t> state{GENERATING};
};

template <class Key, class Value, class Hash, class Policy, Opt O>
class SharedCache {
 public:
  using ItemT = Item<Key, Value>;
  using Handle = std::shared_ptr<ItemT>;
  /// (key, index of the key in the batch) -> value
  using Generator = std::function<Value(const Key&, size_t)>;

  explicit SharedCache(Policy policy = {}) : policy_(policy) {}

  /// Hits only: fills @p out and returns true iff every key has a finished value (nothing created).
  bool find(const std::span<const Key> keys, const std::span<Handle> out) const {
    if constexpr (O.sharedLock) {
      std::shared_lock lock(mutex_);
      return findLocked(keys, out);
    } else {
      std::lock_guard lock(mutex_);
      return findLocked(keys, out);
    }
  }

  /// Finds or generates (no find() first; the caller does that).
  std::vector<Handle> get(const std::span<const Key> keys, const Generator& generate) {
    return acquire(keys, generate, 0);
  }

  void clear() {
    std::lock_guard lock(mutex_);
    for (auto& [key, entry] : entries_) entry.retained = nullptr;
    std::erase_if(entries_, [](const auto& kv) { return kv.second.item.expired(); });
    nEntriesAfterSweep_ = entries_.size();
  }

 private:
  struct Entry {
    std::weak_ptr<ItemT> item;
    Handle retained;
    uint64_t creatorBatch = 0;
  };

  bool findLocked(const std::span<const Key> keys, const std::span<Handle> out) const {
    for (size_t i = 0; i < keys.size(); i++) {
      const auto it = entries_.find(keys[i]);
      if (it == entries_.end()) return false;
      const Entry& entry = it->second;
      if (O.retainedCopy && entry.retained != nullptr) {
        out[i] = entry.retained;
      } else {
        out[i] = entry.item.lock();
        if (out[i] == nullptr) return false;
        if (entry.retained == nullptr && policy_.isRetained(keys[i])) return false;
      }
      if (out[i]->state.load(std::memory_order_acquire) != ItemT::READY) return false;
    }
    return true;
  }

  std::vector<Handle> acquire(const std::span<const Key> keys, const Generator& generate,
                              const size_t firstIdx) {
    std::vector<Handle> items(keys.size());
    std::vector<size_t> own, foreign;
    own.reserve(keys.size());
    foreign.reserve(keys.size());
    std::vector<std::exception_ptr> errors(keys.size());

    findOrCreate(keys, items, own, foreign);
    if (!O.noRegion || !own.empty()) generateOwn(items, own, errors, generate, firstIdx);
    for (const size_t idx : foreign) waitFor(keys, items, idx, generate, firstIdx);
    return items;
  }

  void findOrCreate(const std::span<const Key> keys, std::vector<Handle>& items,
                    std::vector<size_t>& own, std::vector<size_t>& foreign) {
    std::lock_guard lock(mutex_);
    const uint64_t batch = ++nBatches_;
    try {
      for (size_t i = 0; i < keys.size(); i++) {
        Entry& entry = entries_[keys[i]];
        items[i] = (O.retainedCopy && entry.retained != nullptr) ? entry.retained
                                                                : entry.item.lock();
        if (items[i] == nullptr) {
          items[i] = std::make_shared<ItemT>();
          items[i]->key = keys[i];
          entry = {items[i], policy_.isRetained(keys[i]) ? items[i] : nullptr, batch};
          own.push_back(i);
          continue;
        }
        if (entry.retained == nullptr && policy_.isRetained(keys[i])) entry.retained = items[i];
        if (entry.creatorBatch != batch &&
            items[i]->state.load(std::memory_order_acquire) != ItemT::READY) {
          foreign.push_back(i);
        }
      }
      maybeSweep();
    } catch (...) {
      for (const size_t i : own) eraseIfCurrent(*items[i]);
      throw;
    }
  }

  void generateOne(const std::span<const Handle> items, const std::span<const size_t> own,
                   const std::span<std::exception_ptr> errors, const Generator& generate,
                   const size_t firstIdx, const size_t j) const {
    ItemT& item = *items[own[j]];
    try {
      item.value = generate(item.key, firstIdx + own[j]);
    } catch (...) {
      errors[j] = std::current_exception();
    }
  }

  void generateOwn(const std::span<const Handle> items, std::vector<size_t>& own,
                   const std::span<std::exception_ptr> errors, const Generator& generate,
                   const size_t firstIdx) {
    std::sort(own.begin(), own.end(), [&](const size_t a, const size_t b) {
      return policy_.cost(items[a]->key) > policy_.cost(items[b]->key);
    });
    size_t cost = 0;
    for (const size_t i : own) cost += policy_.cost(items[i]->key);

    size_t first = 0;
    if constexpr (O.largeSerially) {
      while (first < own.size() && policy_.cost(items[own[first]]->key) >= policy_.ownRegionCost())
        generateOne(items, own, errors, generate, firstIdx, first++);
    }

    const bool parallel =
        own.size() - first > 1 && cost >= policy_.minParallelCost() && omp_in_parallel() == 0;

    if (!O.noRegion || parallel) {
#pragma omp parallel for schedule(dynamic) if (parallel)
      for (size_t j = first; j < own.size(); j++)
        generateOne(items, own, errors, generate, firstIdx, j);
    } else {
      for (size_t j = first; j < own.size(); j++)
        generateOne(items, own, errors, generate, firstIdx, j);
    }
    publish(items, own, errors.first(own.size()));
  }

  void publish(const std::span<const Handle> items, const std::span<const size_t> own,
               const std::span<const std::exception_ptr> errors) {
    std::exception_ptr firstError;
    for (const std::exception_ptr& error : errors) {
      if (error != nullptr && firstError == nullptr) firstError = error;
    }
    if (firstError != nullptr) {
      std::lock_guard lock(mutex_);
      for (size_t j = 0; j < own.size(); j++) {
        if (errors[j] != nullptr) eraseIfCurrent(*items[own[j]]);
      }
    }
    for (size_t j = 0; j < own.size(); j++) {
      std::atomic<uint8_t>& state = items[own[j]]->state;
      state.store(errors[j] == nullptr ? ItemT::READY : ItemT::FAILED, std::memory_order_release);
      state.notify_all();
    }
    if (firstError != nullptr) std::rethrow_exception(firstError);
  }

  void waitFor(const std::span<const Key> keys, std::vector<Handle>& items, const size_t idx,
               const Generator& generate, const size_t firstIdx) {
    const std::atomic<uint8_t>& state = items[idx]->state;
    uint8_t current = state.load(std::memory_order_acquire);
    while (current == ItemT::GENERATING) {
      state.wait(current, std::memory_order_acquire);
      current = state.load(std::memory_order_acquire);
    }
    if (current == ItemT::READY) return;
    items[idx] = std::move(acquire(keys.subspan(idx, 1), generate, firstIdx + idx)[0]);
  }

  void eraseIfCurrent(const ItemT& item) {
    const auto it = entries_.find(item.key);
    if (it != entries_.end() && it->second.item.lock().get() == &item) entries_.erase(it);
  }

  void maybeSweep() {
    if (entries_.size() < 2 * nEntriesAfterSweep_ + 64) return;
    std::erase_if(entries_, [](const auto& kv) { return kv.second.item.expired(); });
    nEntriesAfterSweep_ = entries_.size();
  }

  using Mutex = std::conditional_t<O.sharedLock, std::shared_mutex, std::mutex>;
  mutable Mutex mutex_;
  std::unordered_map<Key, Entry, Hash> entries_;
  Policy policy_;
  size_t nEntriesAfterSweep_ = 0;
  uint64_t nBatches_ = 0;
};

}  // namespace proto
