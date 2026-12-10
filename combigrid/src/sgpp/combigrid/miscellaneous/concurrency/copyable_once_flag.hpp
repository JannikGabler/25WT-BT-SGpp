// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file copyable_once_flag.hpp
 * @brief A once flag for lazily built members of copyable classes: runs an initialization once,
 * also under concurrent calls, and copies its state with its owner.
 */
#pragma once

#include <atomic>
#include <mutex>

namespace sgpp {
namespace combigrid {

namespace misc {

/**
 * @brief Runs an initialization at most once (double-checked locking), like @c std::call_once,
 * but copyable and movable: a copy has the state of the original (the owner copies the
 * initialized data with it).
 *
 * - @ref callOnce: the first caller runs the initialization, concurrent callers wait for it; if
 *   it throws, the flag stays unset and a later call tries again.
 * - @ref isSet: one acquire load (the fast path of lazily built data).
 * - Copying or assigning must not run concurrently with @ref callOnce on the source (the owner's
 *   data is copied unsynchronized anyway).
 */
class CopyableOnceFlag {
 public:
  /// @brief Constructs the flag set (@p set) or unset.
  explicit CopyableOnceFlag(const bool set = false) noexcept : set_(set) {}
  CopyableOnceFlag(const CopyableOnceFlag& other) noexcept : set_(other.isSet()) {}
  CopyableOnceFlag& operator=(const CopyableOnceFlag& other) noexcept {
    set_.store(other.isSet(), std::memory_order_release);
    return *this;
  }

  /// @brief Returns whether the initialization has run.
  bool isSet() const noexcept { return set_.load(std::memory_order_acquire); }

  /// @brief Runs @p init unless the flag is set, then sets it (see the class documentation).
  template <typename Init>
  void callOnce(const Init& init) {
    if (isSet()) return;
    const std::lock_guard<std::mutex> lock(mutex_);
    if (set_.load(std::memory_order_relaxed)) return;
    init();
    set_.store(true, std::memory_order_release);
  }

  /// @brief Sets (@p set) or clears the flag; needs exclusive access.
  void reset(const bool set) noexcept { set_.store(set, std::memory_order_release); }

 private:
  std::atomic<bool> set_;  ///< Whether the initialization has run.
  std::mutex mutex_;       ///< Serializes the initialization.
};

}  // namespace misc

}  // namespace combigrid
}  // namespace sgpp
