// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file shared_object_test.cpp
 * @brief Boost.Test cases for @c SharedObject: which handles share an object, equality with and
 * without a comparison of the base class, the lifetime of the objects.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <memory>
#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

using sgpp::combigrid::SharedObject;

namespace {

/// Base class without a comparison.
class Shape {
 public:
  virtual ~Shape() = default;
  virtual int nCorners() const = 0;
};

class Triangle : public Shape {
 public:
  int nCorners() const override { return 3; }
};

/// Derived from a class without data members, itself without any.
class OpenTriangle : public Triangle {
 public:
  int nCorners() const override { return 2; }
};

class Polygon : public Shape {
 public:
  explicit Polygon(const int n) : n_(n) {}
  int nCorners() const override { return n_; }

 private:
  int n_;
};

/// Holds a token, whose use count shows whether the object still exists.
class Tracked : public Shape {
 public:
  explicit Tracked(std::shared_ptr<int> token) : token_(std::move(token)) {}
  int nCorners() const override { return *token_; }

 private:
  std::shared_ptr<int> token_;
};

/// Base class with a comparison.
class Number {
 public:
  virtual ~Number() = default;
  virtual int value() const = 0;
  bool operator==(const Number& other) const { return value() == other.value(); }
};

class Seven : public Number {
 public:
  int value() const override { return 7; }
};

class Constant : public Number {
 public:
  explicit Constant(const int value) : value_(value) {}
  int value() const override { return value_; }

 private:
  int value_;
};

}  // namespace

BOOST_AUTO_TEST_SUITE(shared_object)

BOOST_AUTO_TEST_CASE(classes_without_data_members_have_one_object) {
  const SharedObject<Shape> a = Triangle();
  const SharedObject<Shape> b = Triangle();
  const SharedObject<Shape> copy = a;
  BOOST_CHECK_EQUAL(&*a, &*b);
  BOOST_CHECK_EQUAL(&*a, &*copy);
  BOOST_CHECK(a == b);
  BOOST_CHECK_EQUAL(a->nCorners(), 3);
  // One per class, not one per base class
  const SharedObject<Shape> open = OpenTriangle();
  BOOST_CHECK(typeid(*open) == typeid(OpenTriangle));
  BOOST_CHECK_EQUAL(open->nCorners(), 2);
  BOOST_CHECK(!(open == a));
}

BOOST_AUTO_TEST_CASE(classes_with_data_members_have_one_object_per_value) {
  const SharedObject<Shape> a = Polygon(5);
  const SharedObject<Shape> b = Polygon(5);
  const SharedObject<Shape> copy = a;
  BOOST_CHECK_EQUAL(&*a, &*copy);
  BOOST_CHECK(&*a != &*b);
  BOOST_CHECK(a == copy);
  BOOST_CHECK(!(a == b));  // no comparison of the base class: the same object only
  BOOST_CHECK_EQUAL(b->nCorners(), 5);
}

BOOST_AUTO_TEST_CASE(comparison_of_the_base_class) {
  const SharedObject<Number> seven = Seven();
  BOOST_CHECK(seven == SharedObject<Number>(Constant(7)));
  BOOST_CHECK(SharedObject<Number>(Constant(7)) == SharedObject<Number>(Constant(7)));
  BOOST_CHECK(!(seven == SharedObject<Number>(Constant(8))));
}

BOOST_AUTO_TEST_CASE(assignment_and_lifetime) {
  const auto token = std::make_shared<int>(4);
  SharedObject<Shape> a = Tracked(token);
  BOOST_CHECK_EQUAL(token.use_count(), 2);
  SharedObject<Shape> b = a;
  BOOST_CHECK_EQUAL(token.use_count(), 2);  // copies share the object
  a = Triangle();
  BOOST_CHECK_EQUAL(a->nCorners(), 3);
  BOOST_CHECK_EQUAL(b->nCorners(), 4);
  b = a;  // the last handle of the object
  BOOST_CHECK_EQUAL(token.use_count(), 1);
  BOOST_CHECK(a == b);
  // The one object of a class without data members outlives its handles
  const Shape* const triangle = &*a;
  a = Polygon(6);
  b = a;
  BOOST_CHECK_EQUAL(&*SharedObject<Shape>(Triangle()), triangle);
  BOOST_CHECK_EQUAL(triangle->nCorners(), 3);
}

BOOST_AUTO_TEST_CASE(concurrent_construction_gives_one_object) {
  class Local : public Triangle {};
  std::vector<const Shape*> objects(64);
#pragma omp parallel for num_threads(8)
  for (int i = 0; i < 64; i++) objects[i] = &*SharedObject<Shape>(Local());
  for (const Shape* const object : objects) BOOST_CHECK_EQUAL(object, objects[0]);
}

BOOST_AUTO_TEST_CASE(implicit_conversions) {
  static_assert(std::is_convertible_v<Triangle, SharedObject<Shape>>);
  static_assert(!std::is_convertible_v<Seven, SharedObject<Shape>>);
  static_assert(!std::is_default_constructible_v<SharedObject<Shape>>);
  static_assert(std::is_nothrow_move_constructible_v<SharedObject<Shape>>);
}

BOOST_AUTO_TEST_SUITE_END()
