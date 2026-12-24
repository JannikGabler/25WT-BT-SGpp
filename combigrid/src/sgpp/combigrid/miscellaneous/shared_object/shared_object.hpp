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
 * - Copies share the object (no allocation); it lives until its last handle is gone. The handles
 *   may be used concurrently.
 * - Objects of a class without data members are interchangeable: all handles of such a class share
 *   one object that lives forever. Constructing and copying them allocates and counts nothing.
 * - Never empty, except after being moved from (then only assign to it or destroy it).
 * - Constructing two handles from the same value gives two objects if the class has data members.
 *   Whether these are equal is up to @p Base (see @ref operator==); keep one handle and copy it if
 *   they have to be the same.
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
   * @param object The object; moved into shared storage (@ref share).
   */
  template <std::derived_from<Base> T>
  SharedObject(T object)  // NOLINT(runtime/explicit)
      : object_(share(std::move(object))) {}

  /// @brief Access to the members of the object.
  const Base* operator->() const noexcept { return object_.get(); }

  /// @brief Returns the object (valid while a handle of it exists).
  const Base& operator*() const noexcept { return *object_; }

  /**
   * @brief Whether both handles refer to the same object or, if objects of @p Base can be compared
   * with @c ==, to objects that are equal.
   *
   * @note Needs the complete class @p Base: with a forward declaration only, its @c == would not be
   * found.
   */
  bool operator==(const SharedObject& other) const {
    static_assert(sizeof(Base) > 0, "Include the header of the base class.");
    if constexpr (requires(const Base& a, const Base& b) { a == b; }) {
      return object_ == other.object_ || *object_ == *other.object_;
    } else {
      return object_ == other.object_;
    }
  }

 private:
  /**
   * @brief Moves @p object into shared storage.
   *
   * A class that is as large as the pointer to its virtual functions has no data members. Its one
   * object is held by a @c shared_ptr without a control block, whose copies touch no shared
   * reference count: threads that build grids from the same attributes copy the handles of all
   * dimensions at the same time (16 threads, 100 dimensions: twice the throughput).
   */
  template <typename T>
  static std::shared_ptr<const Base> share(T object) {
    if constexpr (sizeof(T) == sizeof(void*)) {
      static const T* const instance = new T(std::move(object));  // Never destroyed
      return std::shared_ptr<const Base>(std::shared_ptr<const Base>(), instance);
    } else {
      return std::make_shared<const T>(std::move(object));
    }
  }

  std::shared_ptr<const Base> object_;
};

}  // namespace combigrid
}  // namespace sgpp
