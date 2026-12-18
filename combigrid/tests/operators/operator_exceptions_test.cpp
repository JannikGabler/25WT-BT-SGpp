// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file operator_exceptions_test.cpp
 * @brief Boost.Test cases for exceptions thrown inside the operators: a source function, a node
 * family, its quadrature rule or its interpolation method that throws makes every operator
 * (quadrature, global and linear interpolation on @c SparseGrid and @c DeltasSparseGrid, scalar
 * and vector-valued) throw that exception, unchanged, at any number of threads, instead of
 * terminating the program; the next call on the same grid gives bitwise the result of a call
 * without the failure (cross-call operator data cache on and off, cached source functions).
 *
 * Grids: large enough for the parallel paths of every operator and small enough for the serial
 * small-call paths of the deltas sparse grid interpolations; complete and multi-index grids.
 */

#define BOOST_TEST_DYN_LINK

#include <boost/test/unit_test.hpp>

#include <omp.h>

#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/base/exception/not_implemented_exception.hpp>
#include <sgpp/combigrid/functions/level_to_grid_point_count_functions/level_to_grid_point_count_functions.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/getter/equidistant_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation_options.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/tools/defines/dependencies_defines.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace cg = sgpp::combigrid;
using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::GPCntType;
using sgpp::combigrid::InterpolationMethod;
using sgpp::combigrid::LvlMI;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::QuadRule;
using sgpp::combigrid::SGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;

namespace {

constexpr size_t N_OUTPUTS = 3;
const std::vector<int> THREAD_COUNTS{1, 16};
const std::string MESSAGE = "evaluation failed";

/// Exception type of the throwing source functions (not a standard type: the type must arrive).
class EvaluationError : public std::runtime_error {
 public:
  explicit EvaluationError(const std::string& message) : std::runtime_error(message) {}
};

/// What a throwing source function throws.
enum class Throws { EvaluationError, BadAlloc };

/// Source function: smooth, with values of different magnitudes.
double testFunc(const DataVector& x) {
  double sum = 0.0;
  for (size_t i = 0; i < x.size(); i++) {
    sum += (0.7 + 0.3 * static_cast<double>(i)) * x[i];
  }
  return std::exp(sum) - 3.0 * std::cos(1.3 * x[0]);
}

/// While armed, the throwing source functions throw at the points with x[0] >= this coordinate
/// (grid points of every grid below, and corners of the cell of the query point).
constexpr double THROW_FROM = 0.7;

/// The switch of the throwing functions.
struct Trigger {
  std::atomic<bool> armed{false};
  Throws kind = Throws::EvaluationError;

  void check(const DataVector& x) const {
    if (armed.load(std::memory_order_relaxed) && x[0] >= THROW_FROM) {
      if (kind == Throws::BadAlloc) {
        throw std::bad_alloc();
      }
      throw EvaluationError(MESSAGE);
    }
  }
};

std::function<double(const DataVector&)> scalarFunc(const Trigger& trigger) {
  return [&trigger](const DataVector& x) {
    trigger.check(x);
    return testFunc(x);
  };
}

std::function<void(const DataVector&, std::span<double>)> vectorFunc(const Trigger& trigger) {
  return [&trigger](const DataVector& x, const std::span<double> out) {
    trigger.check(x);
    const double base = testFunc(x);
    out[0] = base;
    out[1] = std::sin(3.0 * x[0]) * base;
    out[2] = 1e3 * x[1] * x[1] - base;
  };
}

/// The operators and grid types.
enum class Op { QuadSG, QuadDSG, InterpSG, InterpDSG, LinSG, LinDSG };
const std::vector<Op> ALL_OPS{Op::QuadSG,    Op::QuadDSG, Op::InterpSG,
                              Op::InterpDSG, Op::LinSG,   Op::LinDSG};

std::string opName(const Op op) {
  const std::vector<std::string> names{"quad/sg",    "quad/dsg", "interp/sg",
                                       "interp/dsg", "lin/sg",   "lin/dsg"};
  return names[static_cast<size_t>(op)];
}

/// A sparse grid and the deltas sparse grid of the same generation instruction.
struct Grids {
  Grids(const SGGenInstr& genInstr, const DataVector& point)
      : sg(genInstr), dsg(genInstr), point(point) {}
  SparseGrid sg;
  DeltasSparseGrid dsg;
  DataVector point;
};

/// Runs @p op with the scalar or the vector-valued function; returns its m values.
std::vector<double> call(const Op op, const Grids& grids, const SourceFunc& f,
                         const VectorSourceFunc& vf, const bool vector, const bool useCache) {
  const DataVector& p = grids.point;
  const cg::QuadratureOptions quadSG{.useCrossCallOperatorDataCache = useCache};
  const cg::DeltasSparseGridQuadratureOptions quadDSG{.useCrossCallOperatorDataCache = useCache};
  const cg::GlobalInterpolationOptions interp{.useCrossCallOperatorDataCache = useCache};
  const cg::LinearInterpolationOptions lin{.useCrossCallOperatorDataCache = useCache};
  const auto values = [](const DataVector& v) { return std::vector<double>(v.begin(), v.end()); };

  switch (op) {
    case Op::QuadSG:
      return vector ? values(cg::quadrature(vf, grids.sg, quadSG))
                    : std::vector<double>{cg::quadrature(f, grids.sg, quadSG)};
    case Op::QuadDSG:
      return vector ? values(cg::quadrature(vf, grids.dsg, quadDSG))
                    : std::vector<double>{cg::quadrature(f, grids.dsg, quadDSG)};
    case Op::InterpSG:  // No query-independent data
      return vector ? values(cg::interpolate(vf, p, grids.sg))
                    : std::vector<double>{cg::interpolate(f, p, grids.sg)};
    case Op::InterpDSG:
      return vector ? values(cg::interpolate(vf, p, grids.dsg, interp))
                    : std::vector<double>{cg::interpolate(f, p, grids.dsg, interp)};
    case Op::LinSG:  // No query-independent data
      return vector ? values(cg::interpolateLinear(vf, p, grids.sg))
                    : std::vector<double>{cg::interpolateLinear(f, p, grids.sg)};
    case Op::LinDSG:
      return vector ? values(cg::interpolateLinear(vf, p, grids.dsg, lin))
                    : std::vector<double>{cg::interpolateLinear(f, p, grids.dsg, lin)};
  }
  return {};
}

bool bitwiseEqual(const std::vector<double>& a, const std::vector<double>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); i++) {
    if (std::bit_cast<uint64_t>(a[i]) != std::bit_cast<uint64_t>(b[i])) return false;
  }
  return true;
}

/// Runs @p body with @p nThreads OpenMP threads (restores the previous number afterwards).
template <typename Body>
void withThreads(const int nThreads, const Body& body) {
  const int before = omp_get_max_threads();
  omp_set_num_threads(nThreads);
  body();
  omp_set_num_threads(before);
}

/// Equidistant nodes (doubling: nested) on [0, 1]^d with boundary level offset @p boundary.
template <typename GenInstr>
GenInstr& configure(GenInstr& genInstr, cg::NodeFamily* const nodes, const LvlType boundary) {
  genInstr.setNodeFamily(nodes);
  genInstr.setLvl2GPCntFunc(cg::doublingLvl2GPCntFunction);
  genInstr.setBoundaryLevelOffset(boundary);
  return genInstr;
}

/// The test grids: parallel paths of every operator (d = 4, level 4: 69 combination tensor grids,
/// i.e. 1104 corner visits, and hundreds of distinct grid points), serial paths of the deltas
/// sparse grid interpolations (d = 2, level 1: fewer than 128 grid points and 640 corner visits),
/// a multi-index grid.
std::vector<std::pair<std::string, std::unique_ptr<Grids>>> makeGrids(cg::NodeFamily* nodes) {
  std::vector<std::pair<std::string, std::unique_ptr<Grids>>> grids;
  const auto add = [&](const std::string& name, const SGGenInstr& genInstr, DataVector point) {
    grids.emplace_back(name, std::make_unique<Grids>(genInstr, point));
  };
  CompleteSGGenInstr large(4, 4);
  add("d4/L4/b0", configure(large, nodes, 0), DataVector{0.71, 0.3, 0.55, 0.2});
  CompleteSGGenInstr small(1, 2);
  add("d2/L1/b1", configure(small, nodes, 1), DataVector{0.8, 0.4});
  static const LvlMIVec miVec(std::vector<LvlMI>{{5, 0, 1}, {1, 3, 0}, {0, 1, 4}, {2, 2, 1}});
  MIVecSGGenInstr mivec(miVec);
  add("mivec/b0", configure(mivec, nodes, 0), DataVector{0.9, 0.1, 0.45});
  return grids;
}

/// A scalar and a vector-valued source function for one grid.
struct Funcs {
  std::shared_ptr<const SourceFunc> scalar;
  std::shared_ptr<const VectorSourceFunc> vector;
};

/// Plain source functions of @p trigger.
Funcs plainFuncs(const Trigger& trigger) {
  return {std::make_shared<const SourceFunc>(scalarFunc(trigger)),
          std::make_shared<const VectorSourceFunc>(vectorFunc(trigger), N_OUTPUTS)};
}

/**
 * For every grid, operator, scalar / vector, cache option and thread count, with new functions
 * from @p makeFuncs() (an empty cache for cached ones): a call with @p trigger armed must throw an
 * @p Exception accepted by @p checkException; the next call, disarmed, must give bitwise the
 * result of plain functions that never throw.
 */
template <typename Exception, typename MakeFuncs, typename Check>
void checkThrowAndRecover(const MakeFuncs& makeFuncs, Trigger& trigger,
                          const Check& checkException) {
  const Trigger never;
  const Funcs reference = plainFuncs(never);
  for (const auto& [gridName, grids] : makeGrids(cg::getEquidistantNodes())) {
    for (const Op op : ALL_OPS) {
      for (const bool vector : {false, true}) {
        for (const bool useCache : {false, true}) {
          for (const int nThreads : THREAD_COUNTS) {
            BOOST_TEST_CONTEXT(gridName << " " << opName(op) << (vector ? " vector" : " scalar")
                                        << " cache " << useCache << " threads " << nThreads) {
              withThreads(nThreads, [&]() {
                const std::vector<double> clean =
                    call(op, *grids, *reference.scalar, *reference.vector, vector, useCache);
                const Funcs funcs = makeFuncs();
                trigger.armed = true;
                BOOST_CHECK_EXCEPTION(
                    call(op, *grids, *funcs.scalar, *funcs.vector, vector, useCache), Exception,
                    checkException);
                trigger.armed = false;
                BOOST_CHECK(bitwiseEqual(
                    call(op, *grids, *funcs.scalar, *funcs.vector, vector, useCache), clean));
              });
            }
          }
        }
      }
    }
  }
}

bool isEvaluationError(const EvaluationError& e) { return e.what() == MESSAGE; }

/// Equidistant nodes whose quadrature rules, interpolation methods and method getter throw
/// while armed (a user-defined family; otherwise as the built-in equidistant nodes).
class ArmedNodeFamily : public cg::node_families::EquidistantNodes {
 public:
  std::atomic<bool> throwInGetter{false};       ///< getInterpolationMethod throws
  std::atomic<bool> throwInBasisValues{false};  ///< InterpolationMethod::basisValues throws
  std::atomic<bool> throwInWeights{false};      ///< QuadRule::genWeights(Inplace) throws

  QuadRule* getQuadRule(const GPCntType nNodes, const bool includeBoundary) const override {
    QuadRule* const rule = EquidistantNodes::getQuadRule(nNodes, includeBoundary);
    const std::lock_guard<std::mutex> lock(mutex_);
    std::unique_ptr<ArmedRule>& armed = rules_[rule];
    if (armed == nullptr) armed = std::make_unique<ArmedRule>(*rule, throwInWeights);
    return armed.get();
  }

  InterpolationMethod* getInterpolationMethod(const GPCntType nNodes) const override {
    if (throwInGetter.load()) {
      throw sgpp::base::not_implemented_exception("No interpolation method");
    }
    InterpolationMethod* const method = EquidistantNodes::getInterpolationMethod(nNodes);
    const std::lock_guard<std::mutex> lock(mutex_);
    std::unique_ptr<ArmedMethod>& armed = methods_[method];
    if (armed == nullptr) armed = std::make_unique<ArmedMethod>(*method, throwInBasisValues);
    return armed.get();
  }

 private:
  class ArmedRule : public QuadRule {
   public:
    ArmedRule(const QuadRule& rule, const std::atomic<bool>& armed) : rule_(rule), armed_(armed) {}
    DataVector genWeights(const GPCntType nNodes) const override {
      check();
      return rule_.genWeights(nNodes);
    }
    void genWeightsInplace(const std::span<double> out) const override {
      check();
      rule_.genWeightsInplace(out);
    }

   private:
    void check() const {
      if (armed_.load()) throw sgpp::base::not_implemented_exception("No weights");
    }
    const QuadRule& rule_;
    const std::atomic<bool>& armed_;
  };

  class ArmedMethod : public InterpolationMethod {
   public:
    ArmedMethod(const InterpolationMethod& method, const std::atomic<bool>& armed)
        : method_(method), armed_(armed) {}
    double interpolate(const double pos, const std::span<const double> nodes,
                       const std::span<const double> values) const override {
      check();
      return method_.interpolate(pos, nodes, values);
    }
    void basisValues(const double pos, const std::span<const double> nodes,
                     const std::span<double> out) const override {
      check();
      method_.basisValues(pos, nodes, out);
    }

   private:
    void check() const {
      if (armed_.load()) throw sgpp::base::not_implemented_exception("No basis values");
    }
    const InterpolationMethod& method_;
    const std::atomic<bool>& armed_;
  };

  mutable std::mutex mutex_;
  mutable std::map<const QuadRule*, std::unique_ptr<ArmedRule>> rules_;
  mutable std::map<const InterpolationMethod*, std::unique_ptr<ArmedMethod>> methods_;
};

/// As checkThrowAndRecover, with a clean source function and @p armed of @p family thrown.
void checkFamilyThrowAndRecover(ArmedNodeFamily& family, std::atomic<bool>& armed,
                                const std::vector<Op>& ops) {
  Trigger never;
  const SourceFunc f(scalarFunc(never));
  const VectorSourceFunc vf(vectorFunc(never), N_OUTPUTS);
  for (const auto& [gridName, grids] : makeGrids(&family)) {
    for (const Op op : ops) {
      for (const bool vector : {false, true}) {
        for (const bool useCache : {false, true}) {
          for (const int nThreads : THREAD_COUNTS) {
            BOOST_TEST_CONTEXT(gridName << " " << opName(op) << (vector ? " vector" : " scalar")
                                        << " cache " << useCache << " threads " << nThreads) {
              withThreads(nThreads, [&]() {
                armed = false;
                const std::vector<double> clean = call(op, *grids, f, vf, vector, useCache);
                // Also with the operator data built in the failing call
                grids->sg.clearCrossCallOperatorDataCache();
                grids->dsg.clearCrossCallOperatorDataCache();
                armed = true;
                BOOST_CHECK_THROW(call(op, *grids, f, vf, vector, useCache),
                                  sgpp::base::not_implemented_exception);
                armed = false;
                BOOST_CHECK(bitwiseEqual(call(op, *grids, f, vf, vector, useCache), clean));
              });
            }
          }
        }
      }
    }
  }
}

}  // namespace

BOOST_AUTO_TEST_SUITE(operator_exceptions)

BOOST_AUTO_TEST_CASE(throwing_source_function_reaches_the_caller) {
  Trigger trigger;
  checkThrowAndRecover<EvaluationError>([&]() { return plainFuncs(trigger); }, trigger,
                                        isEvaluationError);
}

BOOST_AUTO_TEST_CASE(bad_alloc_of_a_source_function_reaches_the_caller) {
  Trigger trigger;
  trigger.kind = Throws::BadAlloc;
  checkThrowAndRecover<std::bad_alloc>([&]() { return plainFuncs(trigger); }, trigger,
                                       [](const std::bad_alloc&) { return true; });
}

BOOST_AUTO_TEST_CASE(throwing_cached_source_function_reaches_the_caller) {
#ifdef SGPP_COMBIGRID_COMPILE_BOOST_POINT_VALUE_TABLE
  // A new cache per failing call: it keeps the values of the evaluations that returned before
  // the exception; the next call takes them from the cache and evaluates the rest.
  Trigger trigger;
  checkThrowAndRecover<EvaluationError>(
      [&]() {
        return Funcs{
            std::make_shared<const cg::CachedSourceFunc>(scalarFunc(trigger)),
            std::make_shared<const cg::CachedVectorSourceFunc>(vectorFunc(trigger), N_OUTPUTS)};
      },
      trigger, isEvaluationError);
#else
  // Without the libraries of the cache, its constructors throw (cached_source_function_test.cpp)
  BOOST_TEST_MESSAGE("source-function cache not available: nothing to test");
#endif
}

BOOST_AUTO_TEST_CASE(throwing_interpolation_method_getter_reaches_the_caller) {
  // The global interpolation on a sparse grid gets the methods inside its parallel region, the
  // one on a deltas sparse grid when it builds its index.
  ArmedNodeFamily family;
  checkFamilyThrowAndRecover(family, family.throwInGetter, {Op::InterpSG, Op::InterpDSG});
}

BOOST_AUTO_TEST_CASE(throwing_basis_values_reach_the_caller) {
  ArmedNodeFamily family;
  checkFamilyThrowAndRecover(family, family.throwInBasisValues, {Op::InterpSG, Op::InterpDSG});
}

BOOST_AUTO_TEST_CASE(throwing_quadrature_weights_reach_the_caller) {
  // The quadrature on a sparse grid computes the weights inside its parallel region (weight
  // table, also cached across calls), the one on a deltas sparse grid when it builds its index.
  ArmedNodeFamily family;
  checkFamilyThrowAndRecover(family, family.throwInWeights, {Op::QuadSG, Op::QuadDSG});
}

BOOST_AUTO_TEST_CASE(failed_call_leaves_cached_operator_data_usable) {
  // A failing call on a grid whose operator data is cached already: the data stays and the next
  // call reuses it.
  Trigger trigger;
  const SourceFunc f(scalarFunc(trigger));
  const VectorSourceFunc vf(vectorFunc(trigger), N_OUTPUTS);
  for (const auto& [gridName, grids] : makeGrids(cg::getEquidistantNodes())) {
    for (const Op op : {Op::QuadSG, Op::QuadDSG, Op::InterpDSG, Op::LinDSG}) {
      BOOST_TEST_CONTEXT(gridName << " " << opName(op)) {
        const std::vector<double> clean = call(op, *grids, f, vf, false, true);
        const SparseGrid& grid = grids->sg;
        const size_t entries = grid.getCrossCallOperatorDataCacheEntries().size() +
                               grids->dsg.getCrossCallOperatorDataCacheEntries().size();
        trigger.armed = true;
        BOOST_CHECK_THROW(call(op, *grids, f, vf, false, true), EvaluationError);
        trigger.armed = false;
        BOOST_CHECK_EQUAL(grid.getCrossCallOperatorDataCacheEntries().size() +
                              grids->dsg.getCrossCallOperatorDataCacheEntries().size(),
                          entries);
        BOOST_CHECK(bitwiseEqual(call(op, *grids, f, vf, false, true), clean));
      }
    }
  }
}

BOOST_AUTO_TEST_SUITE_END()
