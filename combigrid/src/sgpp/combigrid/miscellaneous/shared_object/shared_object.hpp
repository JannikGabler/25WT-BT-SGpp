// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_object.hpp
 * @brief Handle of an immutable polymorphic object that is used like a value.
 */
#pragma once

#include <concepts>
#include <memory>
#include <utility>

namespace sgpp {
namespace combigrid {

/**
 * @brief An immutable object of any class derived from @p Base, used like a value: copied,
 * assigned and stored by value, without any ownership rules for the user.
 *
 * - Constructed implicitly from an object of a derived class, so it can be passed or returned
 *   directly where a handle is expected.
 * - Copies share the object (a copy costs a reference count, no allocation); it lives until its
 *   last handle is gone. The handles may be used concurrently.
 * - Never empty, except after being moved from (then only assign to it or destroy it).
 *
 * @warning The object is copied or moved from its *static* type: do not pass a reference to a base
 * class of the actual object (the derived part would be lost).
 *
 * Used for the 1D building blocks of the operators, e.g. @c QuadRule = SharedObject<QuadRuleBase>:
 * @code
 * class MyRule : public QuadRuleBase { ... };
 *
 * const QuadRule rule = MyRule();
 * rule->genWeights(nodeSet, weights);
 * @endcode
 *
 * @tparam Base Abstract base class (with a virtual destructor).
 */
template <typename Base>
class SharedObject {
 public:
  /**
   * @brief Takes over @p object (implicit conversion intended).
   * @tparam T     Class of the object.
   * @param object The object; moved into shared storage.
   */
  template <std::derived_from<Base> T>
  SharedObject(T object)  // NOLINT(runtime/explicit)
      : object_(std::make_shared<const T>(std::move(object))) {}

  /// @brief Access to the members of the object.
  const Base* operator->() const noexcept { return object_.get(); }

  /// @brief Returns the object (valid while a handle of it exists).
  const Base& operator*() const noexcept { return *object_; }

  /// @brief Whether both handles refer to the same object.
  bool operator==(const SharedObject& other) const noexcept = default;

 private:
  std::shared_ptr<const Base> object_;
};

}  // namespace combigrid
}  // namespace sgpp
