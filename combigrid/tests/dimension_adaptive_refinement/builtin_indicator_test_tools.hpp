// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file builtin_indicator_test_tools.hpp
 * @brief Helpers of the tests of the built-in refinement indicators: grids of every node family /
 * boundary offset / domain, counting source functions, a recording indicator wrapper and
 * brute-force point sets of tensor grids.
 */
#pragma once

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_batch.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_context.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

#include "dim_adapt_ref_test_tools.hpp"

namespace builtin_indicator_test {

using dim_adapt_ref_test::configure;
using dim_adapt_ref_test::MI;
using dim_adapt_ref_test::Settings;
using sgpp::base::DataVector;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DimAdaptRefBatch;
using sgpp::combigrid::DimAdaptRefContext;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::LvlMIView;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;

/// Every node family, boundary offsets 0 / 1 / 2, unit and shifted domains.
inline std::vector<Settings> allSettings() {
  std::vector<Settings> settings;
  for (const sgpp::combigrid::NodeFamily& family :
       {sgpp::combigrid::NodeFamily(sgpp::combigrid::EquidistantNodes()),
        sgpp::combigrid::NodeFamily(sgpp::combigrid::ClenshawCurtisNodes()),
        sgpp::combigrid::NodeFamily(sgpp::combigrid::FirstTypeChebyshevNodes())}) {
    for (const LvlType offset : {0U, 1U, 2U}) {
      for (const bool unit : {true, false}) settings.push_back({family, offset, unit});
    }
  }
  return settings;
}

inline std::string describe(const Settings& settings, const size_t nDim) {
  const std::string family = settings.nodeFamily == sgpp::combigrid::EquidistantNodes() ? "equi"
                             : settings.nodeFamily == sgpp::combigrid::ClenshawCurtisNodes()
                                 ? "cc"
                                 : "cheb1";
  return family + " b" + std::to_string(settings.boundaryLvlOffset) +
         (settings.unitDomain ? " unit" : " shifted") + " d" + std::to_string(nDim);
}

inline bool isNested(const Settings& settings) {
  return settings.nodeFamily != sgpp::combigrid::FirstTypeChebyshevNodes();
}

/// The complete grid of level @p maxLvl (0: only the root).
inline SparseGrid completeGrid(const LvlType maxLvl, const size_t nDim, const Settings& settings) {
  CompleteSGGenInstr genInstr(maxLvl, nDim);
  configure(genInstr, settings);
  return SparseGrid(genInstr);
}

/// Smooth anisotropic test function (a product of non-polynomial factors, decaying per dimension).
inline double smoothFunc(const DataVector& x) {
  double value = 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double w = 1.0 / static_cast<double>((k + 1) * (k + 1));
    value *= 1.0 + w * (std::exp(0.7 * x[k]) - 0.3 * x[k] * x[k]);
  }
  return value;
}

/// A source function that counts its evaluations (thread-safe).
struct CountingFunc {
  std::shared_ptr<std::atomic<size_t>> count = std::make_shared<std::atomic<size_t>>(0);
  std::function<double(const DataVector&)> callable() const {
    return [count = count](const DataVector& x) {
      count->fetch_add(1, std::memory_order_relaxed);
      return smoothFunc(x);
    };
  }
  size_t take() const { return count->exchange(0); }
};

/**
 * Checks the quadrature indicator's integral against quadrature and textbookQuadrature on
 * @p grid (and the deltas sparse grid of the same set for nested nodes).
 */
inline void checkIntegral(const sgpp::combigrid::DimAdaptRefQuadGainIndicator& gain,
                          const SparseGrid& grid, const Settings& settings) {
  const SourceFunc func(smoothFunc);
  const double q = sgpp::combigrid::quadrature(func, grid);
  const double tol = 1e-13 * std::max(1.0, std::abs(q));
  BOOST_CHECK_SMALL(gain.getIntegral()[0] - q, tol);
  BOOST_CHECK_SMALL(gain.getIntegral()[0] - sgpp::combigrid::textbookQuadrature(func, grid),
                    10 * tol);

  if (isNested(settings)) {
    sgpp::combigrid::MIVecSGGenInstr genInstr(
        dim_adapt_ref_test::toMIVec(dim_adapt_ref_test::closureOf(grid), grid.nDim()));
    configure(genInstr, settings);
    const sgpp::combigrid::DeltasSparseGrid dsg(genInstr);
    BOOST_CHECK_SMALL(gain.getIntegral()[0] - sgpp::combigrid::quadrature(func, dsg), 10 * tol);
  }
}

/// Grid points of tensor grid @p mi of @p grid.
inline size_t pointCount(const SparseGrid& grid, const MI& mi) {
  size_t product = 1;
  for (size_t k = 0; k < mi.size(); k++) product *= grid.getDomainNodes(k, mi[k]).size();
  return product;
}

/// Sum of the grid points of the multi-indices of @p mis.
inline size_t pointSum(const SparseGrid& grid, const std::set<MI>& mis) {
  size_t sum = 0;
  for (const MI& mi : mis) sum += pointCount(grid, mi);
  return sum;
}

/// The grid points (bit patterns of the domain coordinates) of tensor grid @p mi of @p grid.
inline std::set<std::vector<uint64_t>> pointsOf(const SparseGrid& grid, const MI& mi) {
  std::set<std::vector<uint64_t>> points{{}};
  for (size_t k = 0; k < mi.size(); k++) {
    std::set<std::vector<uint64_t>> next;
    for (const std::vector<uint64_t>& prefix : points) {
      for (const double node : grid.getDomainNodes(k, mi[k])) {
        std::vector<uint64_t> point = prefix;
        point.push_back(std::bit_cast<uint64_t>(node));
        next.insert(std::move(point));
      }
    }
    points = std::move(next);
  }
  return points;
}

/// Brute force: the points of tensor grid @p mi that no tensor grid of its backward cone has.
inline size_t newPointCount(const SparseGrid& grid, const MI& mi) {
  std::set<std::vector<uint64_t>> older;
  MI lower(mi.size(), 0);
  while (true) {
    if (lower != mi) {
      const std::set<std::vector<uint64_t>> points = pointsOf(grid, lower);
      older.insert(points.begin(), points.end());
    }
    size_t k = 0;
    while (k < mi.size() && lower[k] == mi[k]) lower[k++] = 0;
    if (k == mi.size()) break;
    lower[k]++;
  }
  size_t count = 0;
  for (const std::vector<uint64_t>& point : pointsOf(grid, mi)) count += older.count(point) == 0;
  return count;
}

/// The distinct grid points of all tensor grids of @p grid's closure.
inline size_t distinctPointCount(const SparseGrid& grid) {
  std::set<std::vector<uint64_t>> all;
  for (const MI& mi : dim_adapt_ref_test::closureOf(grid)) {
    const std::set<std::vector<uint64_t>> points = pointsOf(grid, mi);
    all.insert(points.begin(), points.end());
  }
  return all.size();
}

/// Wraps an indicator (as a composite does) and records its ranking values and error contributions
/// per multi-index.
class Recorder : public DimAdaptRefIndicator {
 public:
  explicit Recorder(DimAdaptRefIndicator& inner) : inner_(inner) {}

  size_t nErrorContributions() const override { return inner_.nErrorContributions(); }
  void beginRefinement(const DimAdaptRefContext& context) override {
    inner_.adoptCoreAttributes(context.coreAttributes);
    inner_.beginRefinement(context);
  }
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    inner_.computeBatch(context, batch);
    for (size_t pos = 0; pos < batch.mis.size(); pos++) {
      const LvlMIView mi = context.closure.getMI(batch.mis[pos]);
      values[MI(mi.begin(), mi.end())] = batch.rankingValues[pos];
      const size_t nErr = inner_.nErrorContributions();
      const auto contributions = batch.errorContributions.subspan(pos * nErr, nErr);
      errors[MI(mi.begin(), mi.end())].assign(contributions.begin(), contributions.end());
    }
  }
  void markedOld(const DimAdaptRefContext& context, std::span<const size_t> mis) override {
    inner_.markedOld(context, mis);
    for (const size_t idx : mis) {
      const LvlMIView mi = context.closure.getMI(idx);
      markedValues.push_back(values.at(MI(mi.begin(), mi.end())));
    }
  }
  void endRefinement(const DimAdaptRefContext& context) override { inner_.endRefinement(context); }
  void clear() override { inner_.clear(); }

  std::map<MI, double> values;  ///< Ranking value per multi-index (the last one computed).
  std::map<MI, std::vector<double>> errors;  ///< Error contributions per multi-index (the last).
  std::vector<double> markedValues;  ///< Ranking values of the refined MIs, in refinement order.

 private:
  DimAdaptRefIndicator& inner_;
};

/// Indicator with a constant ranking value (e.g. 0 or +inf) and no error contributions.
class ConstantValue : public DimAdaptRefIndicator {
 public:
  explicit ConstantValue(const double value) : value_(value) {}
  void computeBatch(const DimAdaptRefContext&, const DimAdaptRefBatch& batch) override {
    std::ranges::fill(batch.rankingValues, value_);
  }

 private:
  double value_;
};

}  // namespace builtin_indicator_test
