// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_cache.hpp
 * @brief Thread-safe cache of shared, immutable, lazily generated objects (internal).
 */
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
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache_entry.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache_generation.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache_item.hpp>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache_policy.hpp>
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Cache of shared, immutable objects: the value of a key is generated on its first query and
 * shared by all its users.
 *
 * Every cache is an instance of its own with typed keys and values, its own lock, retention rule
 * and @ref clear, usually wrapped by a class (e.g. @c NodeCache).
 *
 * @warning A generator must not query the cache that calls it (see "Thread safety"). What it needs
 * from that cache is obtained by an earlier query and passed to it, e.g. by capture.
 *
 * **Ownership and retention.** Users hold items through @ref Handle. Items in use stay valid and
 * findable (later queries share them) until their last handle is released, independently of the
 * cache (even after it was cleared or destroyed). In addition, the cache itself keeps (*retains*)
 * the items chosen by its policy until @ref clear. Other items die with their last user.
 *
 * **Thread safety.** All methods may be called concurrently. One mutex guards the map; values are
 * generated outside of it. A batch creates its missing items in one pass under the lock, generates
 * them (in parallel with OpenMP, most expensive first, if there are several of sufficient total
 * cost and the call is not inside a parallel region already), and only then waits for items that
 * other callers are generating. Since generation never queries the cache and never waits,
 * concurrent batches cannot deadlock.
 *
 * **Errors.** If the generation of an item throws, the item is removed again and the first
 * exception is rethrown after all items of the batch were processed; the cache stays usable. A
 * caller waiting for an item whose generation failed generates it itself.
 *
 * @code
 * const auto items = cache.getOrGenerate(keys, [&](const Key& key, const size_t idx) {
 *   return compute(key, inputs[idx]);
 * });
 * use(items[0]->value);
 * @endcode
 *
 * @tparam Key    Key type (equality comparable, copyable).
 * @tparam Value  Value type; default-constructible, movable.
 * @tparam Hash   Hash of the keys.
 * @tparam Policy Cost estimate, retention rule and memory of the items.
 */
template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
class SharedCache {
 public:
  /// Key, value and state of one object.
  using Item = SharedCacheItem<Key, Value>;
  /// Shared reference that keeps an item alive; the items handed out are @c Item::READY.
  using Handle = std::shared_ptr<const Item>;
  /// Returns the value of a key, given the key and its index in the batch; may be called
  /// concurrently for different items.
  using Generator = std::function<Value(const Key& key, size_t keyIdx)>;

  /// Creates an empty cache.
  explicit SharedCache(const Policy& policy);

  SharedCache(const SharedCache&) = delete;
  SharedCache& operator=(const SharedCache&) = delete;

  /**
   * @brief Returns the items of @p keys (in the same order), generating the missing ones.
   *
   * Duplicate keys share one item. Throws what @p generate throws; the items of the batch that were
   * generated successfully stay in the cache.
   *
   * @param keys     Keys of the items.
   * @param generate Generates the value of a missing item.
   * @return Handles of the items.
   */
  std::vector<Handle> getOrGenerate(std::span<const Key> keys, const Generator& generate);

  /**
   * @brief Releases the cache's own references (the retained items). Items in use stay valid and
   * findable until their last user releases them; they are retained again if a later query finds
   * them and they qualify.
   */
  void clear();

  /// Number of live items (retained or in use).
  size_t nItems() const;

  /// Number of retained items.
  size_t nRetainedItems() const;

  /// Memory of the live items and of the map in bytes (approximate: the allocator's overhead is not
  /// counted; items under generation count with their final size).
  size_t memoryBytes() const;

  /// Copy of the policy.
  Policy getPolicy() const;

  /// Changes the policy by @p change (under the lock) and re-classifies the live items.
  void updatePolicy(const std::function<void(Policy&)>& change);

 private:
  using Generation = SharedCacheGeneration<Item>;

  /// @ref getOrGenerate for the part @p keys of a batch that starts at index @p firstKeyIdx.
  std::vector<Handle> acquire(std::span<const Key> keys, const Generator& generate,
                              size_t firstKeyIdx);

  /// Finds or creates the items of @p keys under the lock; adds the created ones to @p own.
  void findOrCreate(std::span<const Key> keys, std::span<Handle> items,
                    std::vector<Generation>& own);

  /// Generates the items @p own (most expensive first); stores the exceptions.
  void generateItems(std::span<Generation> own, const Generator& generate, size_t firstKeyIdx);

  /// Marks the items @p own as ready or failed (failed ones removed first); rethrows the first
  /// exception.
  void publish(std::span<const Generation> own);

  /// Waits until @p item is generated; returns false if its generation failed.
  static bool waitUntilGenerated(const Item& item);

  /// Removes the entry of @p item if it still refers to it (lock held).
  void eraseIfCurrent(const Item& item);

  /// Removes the expired entries (lock held).
  void sweep();

  mutable std::mutex mutex_;
  std::unordered_map<Key, SharedCacheEntry<Item>, Hash> entries_;
  Policy policy_;
  size_t nEntriesAfterSweep_ = 0;
};

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
SharedCache<Key, Value, Hash, Policy>::SharedCache(const Policy& policy) : policy_(policy) {}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
auto SharedCache<Key, Value, Hash, Policy>::getOrGenerate(const std::span<const Key> keys,
                                                          const Generator& generate)
    -> std::vector<Handle> {
  return acquire(keys, generate, 0);
}

/**
 * Between the creation of the items and their publication nothing may throw except the generation
 * itself (whose exceptions are caught per item), since other callers may already wait for them.
 *
 * A duplicate key of an item created by this batch is ready when its turn to wait comes.
 */
template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
auto SharedCache<Key, Value, Hash, Policy>::acquire(const std::span<const Key> keys,
                                                    const Generator& generate,
                                                    const size_t firstKeyIdx)
    -> std::vector<Handle> {
  std::vector<Handle> items(keys.size());
  std::vector<Generation> own;

  findOrCreate(keys, items, own);
  if (!own.empty()) {
    generateItems(own, generate, firstKeyIdx);
    publish(own);
  }

  for (size_t i = 0; i < keys.size(); i++) {
    if (!waitUntilGenerated(*items[i])) {  // The other caller failed: generate the item here
      items[i] = std::move(acquire(keys.subspan(i, 1), generate, firstKeyIdx + i)[0]);
    }
  }

  return items;
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::findOrCreate(const std::span<const Key> keys,
                                                         const std::span<Handle> items,
                                                         std::vector<Generation>& own) {
  std::lock_guard lock(mutex_);

  try {
    for (size_t i = 0; i < keys.size(); i++) {
      SharedCacheEntry<Item>& entry = entries_[keys[i]];
      items[i] = entry.item.lock();
      if (items[i] == nullptr) {
        auto item = std::make_shared<Item>(keys[i]);
        own.push_back({item.get(), i, nullptr});  // Before the entry refers to the item
        entry.item = item;
        items[i] = std::move(item);
      }
      if (entry.retained == nullptr && policy_.isRetained(keys[i])) {
        entry.retained = items[i];
      }
    }
  } catch (...) {  // Nobody has seen the created items yet
    for (const Generation& generation : own) {
      eraseIfCurrent(*generation.item);
    }
    throw;
  }

  if (entries_.size() >= 2 * nEntriesAfterSweep_ + 64) sweep();  // Amortized: the map has doubled
}

/**
 * Dynamic schedule; every value is allocated by the thread that generates it. No parallel region
 * for serial work: even a region of one thread (if clause) costs about 1 us, more than looking up
 * a batch of 20 keys.
 */
template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::generateItems(const std::span<Generation> own,
                                                          const Generator& generate,
                                                          const size_t firstKeyIdx) {
  std::ranges::sort(own, std::ranges::greater(),
                    [](const Generation& g) { return Policy::cost(g.item->key); });

  size_t totalCost = 0;
  for (const Generation& g : own) totalCost += Policy::cost(g.item->key);

  const auto generateItem = [&](Generation& g) noexcept {
    try {
      g.item->value = generate(g.item->key, firstKeyIdx + g.keyIdx);
    } catch (...) {
      g.error = std::current_exception();
    }
  };

  if (own.size() > 1 && totalCost >= Policy::MIN_COST_FOR_CONCURRENCY && !omp_in_parallel()) {
#pragma omp parallel for schedule(dynamic)
    for (size_t j = 0; j < own.size(); j++) generateItem(own[j]);
  } else {
    for (Generation& g : own) generateItem(g);
  }
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::publish(const std::span<const Generation> own) {
  const auto firstFailed =
      std::ranges::find_if(own, [](const Generation& g) { return g.error != nullptr; });

  if (firstFailed != own.end()) {  // Remove the failed items before anybody can see FAILED
    std::lock_guard lock(mutex_);
    for (const Generation& g : own) {
      if (g.error != nullptr) {
        eraseIfCurrent(*g.item);
      }
    }
  }

  for (const Generation& g : own) {
    g.item->state.store(g.error == nullptr ? Item::READY : Item::FAILED, std::memory_order_release);
    g.item->state.notify_all();
  }

  if (firstFailed != own.end()) {
    std::rethrow_exception(firstFailed->error);
  }
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
bool SharedCache<Key, Value, Hash, Policy>::waitUntilGenerated(const Item& item) {
  uint8_t state = item.state.load(std::memory_order_acquire);

  while (state == Item::GENERATING) {
    item.state.wait(state, std::memory_order_acquire);
    state = item.state.load(std::memory_order_acquire);
  }

  return state == Item::READY;
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::eraseIfCurrent(const Item& item) {
  const auto it = entries_.find(item.key);

  if (it != entries_.end() && it->second.item.lock().get() == &item) {
    entries_.erase(it);
  }
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::sweep() {
  std::erase_if(entries_, [](const auto& kv) { return kv.second.item.expired(); });
  nEntriesAfterSweep_ = entries_.size();
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::clear() {
  std::lock_guard lock(mutex_);

  for (auto& [key, entry] : entries_) {
    entry.retained = nullptr;
  }

  sweep();
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
size_t SharedCache<Key, Value, Hash, Policy>::nItems() const {
  std::lock_guard lock(mutex_);

  return static_cast<size_t>(
      std::ranges::count_if(entries_, [](const auto& kv) { return !kv.second.item.expired(); }));
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
size_t SharedCache<Key, Value, Hash, Policy>::nRetainedItems() const {
  std::lock_guard lock(mutex_);

  return static_cast<size_t>(std::ranges::count_if(
      entries_, [](const auto& kv) { return kv.second.retained != nullptr; }));
}

/**
 * Per map node the key, the entry and two pointers (next, cached hash), plus the bucket array. The
 * memory of a value comes from its key: the value itself may be under generation (no lock).
 */
template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
size_t SharedCache<Key, Value, Hash, Policy>::memoryBytes() const {
  std::lock_guard lock(mutex_);

  size_t bytes =
      sizeof(*this) + entries_.bucket_count() * sizeof(void*) +
      entries_.size() * (sizeof(typename decltype(entries_)::value_type) + 2 * sizeof(void*));

  for (const auto& [key, entry] : entries_) {
    if (!entry.item.expired()) {
      bytes += sizeof(Item) + Policy::valueBytes(key);
    }
  }

  return bytes;
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
Policy SharedCache<Key, Value, Hash, Policy>::getPolicy() const {
  std::lock_guard lock(mutex_);

  return policy_;
}

template <typename Key, typename Value, typename Hash, SharedCachePolicy<Key> Policy>
void SharedCache<Key, Value, Hash, Policy>::updatePolicy(
    const std::function<void(Policy&)>& change) {
  std::lock_guard lock(mutex_);

  change(policy_);
  for (auto& [key, entry] : entries_) {
    Handle item = entry.item.lock();
    entry.retained = (item != nullptr && policy_.isRetained(key)) ? std::move(item) : nullptr;
  }
}

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
