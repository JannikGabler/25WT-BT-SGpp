// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_e2e.cpp
 * @brief End-to-end and phase-level benchmarks of the combigrid performance suite.
 *
 * PROTECTED FILE (see combigrid/perf/README.md). Uses the public API of the module only, so that
 * it stays valid across internal optimizations.
 *
 * Every case runs a complete user pipeline and times its phases:
 * - @c setup:      source function and generation instruction (and inputs such as points/MIs),
 * - @c generation: construction of the (deltas) sparse grid,
 * - @c operator:   quadrature / interpolation at all query points,
 * - @c total:      wall time of the whole pipeline (recorded by the harness).
 *
 * Case names: <operator>/<grid>/<nodes>[-<integrand>]/b<boundary level offset>/d<dim>/L<level>[/...]
 * - operator: quad, interp (global), interplin (multilinear), mivec (MIVecSGGenInstr + quadrature)
 * - grid:     sg (SparseGrid), dsg (DeltasSparseGrid)
 * - nodes:    equi, cc (Clenshaw-Curtis), cheb1; integrand: exp (expSum), uq (thesis forward-UQ
 *             integrand), sin (sinProd)
 * All grids use the doubling level-to-grid-point-count function. Sizes are chosen such that one
 * pipeline takes about 0.1-4 s with 16 threads on the benchmarking machine (Ryzen 7 5825U).
 *
 * Group expensive/ (expensive source functions, perf::expensive): the same pipelines with
 * integrands that burn a fixed amount of work per evaluation (nominal 1 us or 100 us at 2.0 GHz)
 * beside the exact value of a cheap function, so that evaluation counts, the load balance of the
 * evaluation loops and caching dominate. Names:
 * expensive/<operator>/<grid>/<nodes>-<integrand>/b<b>/d<dim>/<L<level> | S<sum>/n<MIs>>
 * [/p<points>]/c<cost>[-ramp | -cached] with integrand exp (perf::expSum on the unit cube; all
 * operators), cost c1us / c100us, -ramp: cost factor 0.1-2.8 rising with x_0 (mean 1), -cached:
 * CachedSourceFunc with the default configuration (new cache per pipeline run).
 *
 * Usage: see perf_harness.hpp, normally driven by combigrid/perf/scripts/perf.py.
 */

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/node_storage/node_storage.hpp>
#include <sgpp/combigrid/node_storage/node_storage_getter.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

#include "perf_harness.hpp"
#include "perf_problems.hpp"

using sgpp::combigrid::CachedSourceFunc;
using sgpp::combigrid::CachedVectorSourceFunc;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::DimAdaptRefNewPointsIndicator;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefStatistics;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::HyperCubeArea;
using sgpp::combigrid::LvlMIVec;
using sgpp::combigrid::LvlType;
using sgpp::combigrid::MIVecSGGenInstr;
using sgpp::combigrid::SourceFunc;
using sgpp::combigrid::SparseGrid;
using sgpp::combigrid::VectorSourceFunc;
using sgpp::combigrid::perf::DataVector;
using sgpp::combigrid::perf::PipelineRun;
using sgpp::combigrid::perf::Suite;

namespace perf = sgpp::combigrid::perf;

namespace {

struct Integrand {
  const char* name;
  double (*func)(const DataVector&);
  double (*exact)(size_t nDim);  // over [0, 1]^d
};

double expSumExact(const size_t nDim) { return perf::expSumIntegral(perf::unitDomain(nDim)); }
double sinProdExact(const size_t nDim) { return perf::sinProdIntegral(perf::unitDomain(nDim)); }

const Integrand EXP{"exp", perf::expSum, expSumExact};
const Integrand UQ{"uq", perf::uqIntegrand, perf::uqIntegral};
const Integrand SIN{"sin", perf::sinProd, sinProdExact};

template <typename Grid>
size_t sumOfGridPoints(const Grid& grid) {
  size_t sum = 0;
  for (const auto& tgData : grid.domainTensorGrids()) sum += tgData.tensorGrid.nGP();
  return sum;
}

std::string caseName(const std::string& op, const std::string& grid, const std::string& nodes,
                     const LvlType boundary, const size_t nDim, const std::string& level) {
  return op + "/" + grid + "/" + nodes + "/b" + std::to_string(boundary) + "/d" +
         std::to_string(nDim) + "/" + level;
}

/// Quadrature of an integrand over [0, 1]^d on a complete (deltas) sparse grid.
template <typename Grid>
void addQuadrature(Suite& suite, const std::string& gridName, const std::string& nodes,
                   const Integrand& integrand, const LvlType boundary, const size_t nDim,
                   const LvlType maxLvl) {
  suite.addPipeline(
      caseName("quad", gridName, nodes + "-" + integrand.name, boundary, nDim,
               "L" + std::to_string(maxLvl)),
      [=](PipelineRun& run) {
        std::optional<SourceFunc> sourceFunc;
        std::optional<CompleteSGGenInstr> genInstr;
        std::optional<Grid> grid;
        double result = 0.0;

        run.phase("setup", [&]() {
          sourceFunc.emplace(integrand.func);
          genInstr.emplace(maxLvl, nDim);
          perf::configure(*genInstr, nodes, boundary, perf::unitDomain(nDim));
        });
        run.phase("generation", [&]() { grid.emplace(*genInstr); });
        run.phase("operator", [&]() { result = quadrature(*sourceFunc, *grid); });

        run.setResult(result, integrand.exact(nDim));
        run.setCounter("nTG", static_cast<double>(grid->nTG()));
        run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
      });
}

/// Global (or multilinear) interpolation of perf::cosProd on the shifted domain at fixed points.
void addInterpolation(Suite& suite, const bool linear, const std::string& nodes,
                      const LvlType boundary, const size_t nDim, const LvlType maxLvl,
                      const size_t nPoints) {
  suite.addPipeline(
      caseName(linear ? "interplin" : "interp", "sg", nodes, boundary, nDim,
               "L" + std::to_string(maxLvl) + "/p" + std::to_string(nPoints)),
      [=](PipelineRun& run) {
        const HyperCubeArea domain = perf::shiftedDomain(nDim);
        std::optional<SourceFunc> sourceFunc;
        std::optional<CompleteSGGenInstr> genInstr;
        std::optional<SparseGrid> grid;
        std::vector<DataVector> points;
        double sum = 0.0;

        run.phase("setup", [&]() {
          sourceFunc.emplace(perf::cosProd);
          genInstr.emplace(maxLvl, nDim);
          perf::configure(*genInstr, nodes, boundary, domain);
          points = perf::randomPoints(domain, nPoints, 1000 + nDim);
        });
        run.phase("generation", [&]() { grid.emplace(*genInstr); });
        run.phase("operator", [&]() {
          for (const DataVector& point : points) {
            sum += linear ? interpolateLinear(*sourceFunc, point, *grid)
                          : interpolate(*sourceFunc, point, *grid);
          }
        });

        double exact = 0.0;
        for (const DataVector& point : points) exact += perf::cosProd(point);
        run.setResult(sum, exact);
        run.setCounter("nTG", static_cast<double>(grid->nTG()));
        run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
      });
}

/// Global (or multilinear) interpolation on a deltas sparse grid (global: every grid point
/// evaluated once per call; multilinear: every distinct corner evaluated once per call): the
/// problems, points and sizes of the interp/sg (interplin/sg) cases (addInterpolation).
void addInterpolationDSG(Suite& suite, const bool linear, const std::string& nodes,
                         const LvlType boundary, const size_t nDim, const LvlType maxLvl,
                         const size_t nPoints) {
  suite.addPipeline(
      caseName(linear ? "interplin" : "interp", "dsg", nodes, boundary, nDim,
               "L" + std::to_string(maxLvl) + "/p" + std::to_string(nPoints)),
      [=](PipelineRun& run) {
        const HyperCubeArea domain = perf::shiftedDomain(nDim);
        std::optional<SourceFunc> sourceFunc;
        std::optional<CompleteSGGenInstr> genInstr;
        std::optional<DeltasSparseGrid> grid;
        std::vector<DataVector> points;
        double sum = 0.0;

        run.phase("setup", [&]() {
          sourceFunc.emplace(perf::cosProd);
          genInstr.emplace(maxLvl, nDim);
          perf::configure(*genInstr, nodes, boundary, domain);
          points = perf::randomPoints(domain, nPoints, 1000 + nDim);
        });
        run.phase("generation", [&]() { grid.emplace(*genInstr); });
        run.phase("operator", [&]() {
          for (const DataVector& point : points) {
            sum += linear ? interpolateLinear(*sourceFunc, point, *grid)
                          : interpolate(*sourceFunc, point, *grid);
          }
        });

        double exact = 0.0;
        for (const DataVector& point : points) exact += perf::cosProd(point);
        run.setResult(sum, exact);
        run.setCounter("nTG", static_cast<double>(grid->nTG()));
        run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
      });
}

/// MIVecSGGenInstr from an anisotropic, not downwards-closed MI set (closure, coefficients,
/// tensor grids), followed by a quadrature of perf::expSum.
void addMIVec(Suite& suite, const std::string& nodes, const LvlType boundary, const size_t nDim,
              const LvlType maxSum, const size_t nMI) {
  suite.addPipeline(caseName("mivec", "sg", nodes + "-exp", boundary, nDim,
                             "S" + std::to_string(maxSum) + "/n" + std::to_string(nMI)),
                    [=](PipelineRun& run) {
                      std::optional<SourceFunc> sourceFunc;
                      std::optional<LvlMIVec> mis;
                      std::optional<MIVecSGGenInstr> genInstr;
                      std::optional<SparseGrid> grid;
                      double result = 0.0;

                      run.phase("setup", [&]() {
                        sourceFunc.emplace(perf::expSum);
                        mis.emplace(perf::anisotropicMIs(nDim, nMI, maxSum, 2000 + nDim));
                        genInstr.emplace(*mis);
                        perf::configure(*genInstr, nodes, boundary, perf::unitDomain(nDim));
                      });
                      run.phase("generation", [&]() { grid.emplace(*genInstr); });
                      run.phase("operator",
                                [&]() { result = quadrature(*sourceFunc, *grid); });

                      run.setResult(result, perf::expSumIntegral(perf::unitDomain(nDim)));
                      run.setCounter("nTG", static_cast<double>(grid->nTG()));
                      run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
                    });
}

/*******************************************************************************
Group expensive/: expensive source functions
*******************************************************************************/

/// An expensive integrand: the cheap function's value plus burned work (perf::expensive).
struct ExpensiveFunc {
  const char* name;                   // value function: "exp" (perf::expSum)
  const char* cost;                   // "c1us", "c100us", optionally with "-ramp"
  double (*func)(const DataVector&);  // perf::expensive<...>
  bool cached;                        // wrap in a CachedSourceFunc (name suffix "-cached")
};

std::string expensiveName(const std::string& op, const std::string& grid, const std::string& nodes,
                          const ExpensiveFunc& f, const LvlType boundary, const size_t nDim,
                          const std::string& level) {
  return "expensive/" + caseName(op, grid, nodes + "-" + f.name, boundary, nDim, level) + "/" +
         f.cost + (f.cached ? "-cached" : "");
}

std::unique_ptr<SourceFunc> makeSourceFunc(const ExpensiveFunc& f) {
  if (f.cached) return std::make_unique<CachedSourceFunc>(f.func);
  return std::make_unique<SourceFunc>(f.func);
}

/// Quadrature of perf::expSum (expensive) over [0, 1]^d on a complete (deltas) sparse grid.
template <typename Grid>
void addExpensiveQuadrature(Suite& suite, const std::string& gridName, const std::string& nodes,
                            const ExpensiveFunc& f, const LvlType boundary, const size_t nDim,
                            const LvlType maxLvl) {
  suite.addPipeline(
      expensiveName("quad", gridName, nodes, f, boundary, nDim, "L" + std::to_string(maxLvl)),
      [=](PipelineRun& run) {
        std::unique_ptr<SourceFunc> sourceFunc;
        std::optional<CompleteSGGenInstr> genInstr;
        std::optional<Grid> grid;
        double result = 0.0;

        run.phase("setup", [&]() {
          sourceFunc = makeSourceFunc(f);
          genInstr.emplace(maxLvl, nDim);
          perf::configure(*genInstr, nodes, boundary, perf::unitDomain(nDim));
        });
        run.phase("generation", [&]() { grid.emplace(*genInstr); });
        run.phase("operator", [&]() { result = quadrature(*sourceFunc, *grid); });

        run.setResult(result, perf::expSumIntegral(perf::unitDomain(nDim)));
        run.setCounter("nTG", static_cast<double>(grid->nTG()));
        run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
      });
}

/// MIVecSGGenInstr from an anisotropic, not downwards-closed MI set, then a (deltas) sparse grid
/// and a quadrature of perf::expSum (expensive) over [0, 1]^d.
template <typename Grid>
void addExpensiveMIVec(Suite& suite, const std::string& gridName, const std::string& nodes,
                       const ExpensiveFunc& f, const LvlType boundary, const size_t nDim,
                       const LvlType maxSum, const size_t nMI) {
  suite.addPipeline(expensiveName("mivec", gridName, nodes, f, boundary, nDim,
                                  "S" + std::to_string(maxSum) + "/n" + std::to_string(nMI)),
                    [=](PipelineRun& run) {
                      std::unique_ptr<SourceFunc> sourceFunc;
                      std::optional<LvlMIVec> mis;
                      std::optional<MIVecSGGenInstr> genInstr;
                      std::optional<Grid> grid;
                      double result = 0.0;

                      run.phase("setup", [&]() {
                        sourceFunc = makeSourceFunc(f);
                        mis.emplace(perf::anisotropicMIs(nDim, nMI, maxSum, 2000 + nDim));
                        genInstr.emplace(*mis);
                        perf::configure(*genInstr, nodes, boundary, perf::unitDomain(nDim));
                      });
                      run.phase("generation", [&]() { grid.emplace(*genInstr); });
                      run.phase("operator", [&]() { result = quadrature(*sourceFunc, *grid); });

                      run.setResult(result, perf::expSumIntegral(perf::unitDomain(nDim)));
                      run.setCounter("nTG", static_cast<double>(grid->nTG()));
                      run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
                    });
}

/// Global (or multilinear) interpolation of perf::expSum (expensive) on [0, 1]^d at fixed points.
template <typename Grid>
void addExpensiveInterpolation(Suite& suite, const bool linear, const std::string& gridName,
                               const std::string& nodes, const ExpensiveFunc& f,
                               const LvlType boundary, const size_t nDim, const LvlType maxLvl,
                               const size_t nPoints) {
  suite.addPipeline(
      expensiveName(linear ? "interplin" : "interp", gridName, nodes, f, boundary, nDim,
                    "L" + std::to_string(maxLvl) + "/p" + std::to_string(nPoints)),
      [=](PipelineRun& run) {
        const HyperCubeArea domain = perf::unitDomain(nDim);
        std::unique_ptr<SourceFunc> sourceFunc;
        std::optional<CompleteSGGenInstr> genInstr;
        std::optional<Grid> grid;
        std::vector<DataVector> points;
        double sum = 0.0;

        run.phase("setup", [&]() {
          sourceFunc = makeSourceFunc(f);
          genInstr.emplace(maxLvl, nDim);
          perf::configure(*genInstr, nodes, boundary, domain);
          points = perf::randomPoints(domain, nPoints, 1000 + nDim);
        });
        run.phase("generation", [&]() { grid.emplace(*genInstr); });
        run.phase("operator", [&]() {
          for (const DataVector& point : points) {
            sum += linear ? interpolateLinear(*sourceFunc, point, *grid)
                          : interpolate(*sourceFunc, point, *grid);
          }
        });

        double exact = 0.0;
        for (const DataVector& point : points) exact += perf::expSum(point);
        run.setResult(sum, exact);
        run.setCounter("nTG", static_cast<double>(grid->nTG()));
        run.setCounter("sumGP", static_cast<double>(sumOfGridPoints(*grid)));
      });
}

using perf::CostShape;
constexpr uint64_t C1 = perf::COST_1US_ITERATIONS;
constexpr uint64_t C100 = perf::COST_100US_ITERATIONS;

const ExpensiveFunc EXP_1US{"exp", "c1us", perf::expensive<perf::expSum, C1, CostShape::uniform>,
                            false};
const ExpensiveFunc EXP_100US{"exp", "c100us",
                              perf::expensive<perf::expSum, C100, CostShape::uniform>, false};
const ExpensiveFunc EXP_100US_RAMP{"exp", "c100us-ramp",
                                   perf::expensive<perf::expSum, C100, CostShape::ramp>, false};

ExpensiveFunc cached(ExpensiveFunc f) {
  f.cached = true;
  return f;
}

void addExpensiveCases(Suite& suite) {
  // 100 us per evaluation: evaluation-bound (counts, load balance), SG / DSG pairs
  addExpensiveQuadrature<SparseGrid>(suite, "sg", "cc", EXP_100US, 1, 10, 4);
  addExpensiveQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", EXP_100US, 1, 10, 4);
  addExpensiveQuadrature<SparseGrid>(suite, "sg", "cc", EXP_100US, 1, 20, 3);
  addExpensiveQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", EXP_100US, 1, 20, 3);
  addExpensiveMIVec<SparseGrid>(suite, "sg", "cc", EXP_100US, 1, 15, 6, 300);
  addExpensiveMIVec<DeltasSparseGrid>(suite, "dsg", "cc", EXP_100US, 1, 15, 6, 300);
  addExpensiveInterpolation<SparseGrid>(suite, false, "sg", "cc", EXP_100US, 1, 10, 3, 8);
  addExpensiveInterpolation<DeltasSparseGrid>(suite, false, "dsg", "cc", EXP_100US, 1, 10, 3, 8);
  addExpensiveInterpolation<SparseGrid>(suite, true, "sg", "equi", EXP_100US, 1, 5, 5, 16);
  addExpensiveInterpolation<DeltasSparseGrid>(suite, true, "dsg", "equi", EXP_100US, 1, 5, 5, 16);
  // 100 us with a cost rising along x_0 (load balance of the scheduling)
  addExpensiveMIVec<SparseGrid>(suite, "sg", "cc", EXP_100US_RAMP, 1, 15, 6, 300);
  addExpensiveInterpolation<SparseGrid>(suite, false, "sg", "cc", EXP_100US_RAMP, 1, 7, 3, 8);
  addExpensiveInterpolation<SparseGrid>(suite, true, "sg", "equi", EXP_100US_RAMP, 1, 5, 5, 16);
  // 1 us per evaluation: evaluations and operator overhead both matter
  addExpensiveQuadrature<SparseGrid>(suite, "sg", "cc", EXP_1US, 1, 15, 5);
  addExpensiveQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", EXP_1US, 1, 15, 5);
  addExpensiveMIVec<SparseGrid>(suite, "sg", "cc", EXP_1US, 1, 20, 10, 300);
  addExpensiveMIVec<DeltasSparseGrid>(suite, "dsg", "cc", EXP_1US, 1, 20, 10, 300);
  addExpensiveInterpolation<SparseGrid>(suite, false, "sg", "cc", EXP_1US, 1, 10, 4, 16);
  addExpensiveInterpolation<DeltasSparseGrid>(suite, false, "dsg", "cc", EXP_1US, 1, 10, 4, 16);
  addExpensiveInterpolation<SparseGrid>(suite, true, "sg", "equi", EXP_1US, 1, 10, 4, 16);
  addExpensiveInterpolation<DeltasSparseGrid>(suite, true, "dsg", "equi", EXP_1US, 1, 10, 4, 16);
  // Cached source functions (CachedSourceFunc, default configuration; reported separately)
  addExpensiveQuadrature<SparseGrid>(suite, "sg", "cc", cached(EXP_100US), 1, 10, 4);
  addExpensiveInterpolation<SparseGrid>(suite, false, "sg", "cc", cached(EXP_100US), 1, 10, 3, 8);
  addExpensiveInterpolation<SparseGrid>(suite, true, "sg", "equi", cached(EXP_100US), 1, 5, 5, 16);
  addExpensiveInterpolation<SparseGrid>(suite, true, "sg", "equi", cached(EXP_1US), 1, 8, 4, 32);
}

/*******************************************************************************
Group refine/: dimension-adaptive refinement
*******************************************************************************/

/// A refinement pipeline: start grid, source function, indicator, refine calls.
struct RefineSpec {
  const char* genz;        // "gauss" (perf::genzGauss) or "osc" (perf::genzOsc)
  size_t nDim;             // dimension
  LvlType startLvl;        // start grid: complete grid of this level (0: the root)
  const char* indicator;   // "gain", "product" (gain x 1 / new points if cached, else 1 / TG points)
  size_t steps;            // refine calls (a user loop), each with budget / steps
  size_t budget;           // maxEvaluations (requested points) summed over the calls
  const char* cost;        // "cheap", "c1us", "c100us"
  bool cached;             // CachedSourceFunc / CachedVectorSourceFunc
  size_t nOutputs;         // 1: SourceFunc; > 1: VectorSourceFunc (perf::genzGaussVector)
  const char* nodes = "cc";
  LvlType boundary = 1;
};

/// Bulk size of every round: fixed (default: 4 x threads) for thread-count-independent sets.
constexpr size_t REFINE_MAX_BULK = 64;

std::string countName(const size_t n) {
  if (n % 1000000 == 0) return std::to_string(n / 1000000) + "M";
  if (n % 1000 == 0) return std::to_string(n / 1000) + "k";
  return std::to_string(n);
}

std::string refineName(const RefineSpec& s) {
  return std::string("refine/sg/") + s.nodes + "-" + s.genz +
         (s.nOutputs > 1 ? "-m" + std::to_string(s.nOutputs) : "") + "/b" +
         std::to_string(s.boundary) + "/d" +
         std::to_string(s.nDim) + "/" +
         (s.startLvl > 0 ? "L" + std::to_string(s.startLvl) : std::string("root")) + "/" +
         s.indicator + "/s" + std::to_string(s.steps) + "/n" + countName(s.budget) + "/" + s.cost +
         (s.cached ? "-cached" : "");
}

using ScalarFunc = double (*)(const DataVector&);

template <ScalarFunc F>
ScalarFunc withCost(const std::string& cost) {
  if (cost == "cheap") return F;
  if (cost == "c1us") return perf::expensive<F, C1, CostShape::uniform>;
  return perf::expensive<F, C100, CostShape::uniform>;
}

ScalarFunc refineScalarFunc(const RefineSpec& s) {
  const std::string g = s.genz;
  if (g == "osc") return withCost<perf::genzOsc>(s.cost);
  if (g == "ppeak") return withCost<perf::genzPPeak>(s.cost);
  if (g == "cont") return withCost<perf::genzCont>(s.cost);
  if (g == "exp") return withCost<perf::expSum>(s.cost);
  return withCost<perf::genzGauss>(s.cost);
}

/// perf::genzGaussVector with the cost of one evaluation (burned once for all outputs).
std::function<void(const DataVector&, std::span<double>)> refineVectorFunc(const RefineSpec& s) {
  const uint64_t iterations = std::string(s.cost) == "cheap" ? 0
                              : std::string(s.cost) == "c1us" ? C1
                                                              : C100;
  return [iterations](const DataVector& x, std::span<double> out) {
    if (iterations > 0) perf::burnChain(x[0], iterations);
    perf::genzGaussVector(x, out);
  };
}

double refineExact(const RefineSpec& s) {
  const std::string g = s.genz;
  if (g == "osc") return perf::genzOscIntegral(s.nDim);
  if (g == "ppeak") return perf::genzPPeakIntegral(s.nDim);
  if (g == "cont") return perf::genzContIntegral(s.nDim);
  if (g == "exp") return perf::expSumIntegral(perf::unitDomain(s.nDim));
  return perf::genzGaussIntegral(s.nDim);
}

/// Source function and indicators of a refinement pipeline (the indicators hold references).
struct RefineSetup {
  explicit RefineSetup(const RefineSpec& s) {
    if (s.nOutputs > 1) {
      auto func = refineVectorFunc(s);
      vectorFunc = s.cached ? std::make_unique<CachedVectorSourceFunc>(func, s.nOutputs)
                            : std::make_unique<VectorSourceFunc>(func, s.nOutputs);
      gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*vectorFunc);
    } else {
      scalarFunc = s.cached ? std::make_unique<CachedSourceFunc>(refineScalarFunc(s))
                            : std::make_unique<SourceFunc>(refineScalarFunc(s));
      gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*scalarFunc);
    }
    if (std::string(s.indicator) == "product") {
      cost = s.cached ? std::unique_ptr<DimAdaptRefIndicator>(
                            std::make_unique<DimAdaptRefNewPointsIndicator>())
                      : std::make_unique<DimAdaptRefTGPointCountIndicator>();
      product = std::make_unique<DimAdaptRefCompositeProductIndicator>(*gain, *cost);
    }
  }

  DimAdaptRefIndicator& indicator() {
    return product ? static_cast<DimAdaptRefIndicator&>(*product) : *gain;
  }

  std::unique_ptr<SourceFunc> scalarFunc;
  std::unique_ptr<VectorSourceFunc> vectorFunc;
  std::unique_ptr<DimAdaptRefQuadGainIndicator> gain;
  std::unique_ptr<DimAdaptRefIndicator> cost;
  std::unique_ptr<DimAdaptRefCompositeProductIndicator> product;
};

/// Wall-time split of the refine calls of one pipeline run (sums over the calls).
struct RefineTimes {
  double indicator = 0.0;  // the indicator's batches (evaluations of f and their combination)
  double engine = 0.0;     // the rest of the calls (bookkeeping of the refinement engine)
  double update = 0.0;     // the grid's update after each call (canonical order, metadata)
  size_t requested = 0;
  size_t rounds = 0;
};

void refineSteps(SparseGrid& grid, RefineSetup& setup, const RefineSpec& s, RefineTimes& times) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = REFINE_MAX_BULK;
  criteria.maxEvaluations = s.budget / s.steps;
  for (size_t step = 0; step < s.steps; step++) {
    const perf::Clock::time_point start = perf::Clock::now();
    const DimAdaptRefStatistics stats = grid.refine(setup.indicator(), criteria);
    const double wall = perf::secondsSince(start);
    times.indicator += stats.indicatorSeconds;
    times.engine += stats.seconds - stats.indicatorSeconds;
    times.update += wall - stats.seconds;
    times.requested += stats.requestedPoints;
    times.rounds += stats.rounds;
  }
}

void addRefinement(Suite& suite, const RefineSpec& s) {
  suite.addPipeline(refineName(s), [s](PipelineRun& run) {
    std::unique_ptr<RefineSetup> setup;
    std::optional<CompleteSGGenInstr> genInstr;
    std::optional<SparseGrid> grid;
    RefineTimes times;

    run.phase("setup", [&]() {
      setup = std::make_unique<RefineSetup>(s);
      genInstr.emplace(s.startLvl, s.nDim);
      perf::configure(*genInstr, s.nodes, s.boundary, perf::unitDomain(s.nDim));
    });
    run.phase("generation", [&]() { grid.emplace(*genInstr); });
    run.phase("refine", [&]() { refineSteps(*grid, *setup, s, times); });
    run.record("indicator", times.indicator);
    run.record("engine", times.engine);
    run.record("update", times.update);

    run.setResult(setup->gain->getIntegral()[0], refineExact(s));
    run.setCounter("nMI", static_cast<double>(grid->getCTCoeffMIClosure().size()));
    run.setCounter("nTG", static_cast<double>(grid->nTG()));
    run.setCounter("requested", static_cast<double>(times.requested));
    run.setCounter("rounds", static_cast<double>(times.rounds));
    {  // PROTOTYPE: shape of the set (max level, mean number of non-zero components)
      const auto& closure = grid->getCTCoeffMIClosure();
      double maxLvl = 0.0, nonZero = 0.0;
      for (size_t i = 0; i < closure.size(); i++) {
        for (const LvlType l : closure.getMI(i)) {
          maxLvl = std::max(maxLvl, static_cast<double>(l));
          nonZero += l > 0 ? 1.0 : 0.0;
        }
      }
      run.setCounter("maxLvl", maxLvl);
      run.setCounter("meanNonZero", nonZero / static_cast<double>(closure.size()));
      size_t sumGP = 0;
      for (const auto& tg : grid->domainTensorGrids()) sumGP += tg.tensorGrid.nGP();
      run.setCounter("sumGP", static_cast<double>(sumGP));
    }
    run.setCounter("retainedLines",
                   static_cast<double>(sgpp::combigrid::getGlobalNodeStorage().nRetainedLines()));
    if (std::getenv("WP95_TEARDOWN") != nullptr) {  // PROTOTYPE: split of the destruction
      run.phase("teardown_indicator", [&]() { setup->product.reset(); setup->cost.reset(); setup->gain.reset(); });
      run.phase("teardown_func", [&]() { setup.reset(); });
      run.phase("teardown_grid", [&]() { grid.reset(); });
    }
  });
}

RefineSpec variant(const char* nodes, LvlType b, RefineSpec s) {
  s.nodes = nodes;
  s.boundary = b;
  return s;
}

void addVariantCases(Suite& suite) {  // PROTOTYPE: nodes / offsets / integrand families
  for (const auto& [nodes, b] : std::vector<std::pair<const char*, LvlType>>{
           {"cc", 1}, {"equi", 1}, {"cheb1", 1}, {"cc", 2}, {"cc", 0}, {"equi", 0}}) {
    addRefinement(suite, variant(nodes, b, {"gauss", 10, 0, "product", 10, 1000000, "cheap", false, 1}));
    if (b != 0) {
      addRefinement(suite, variant(nodes, b, {"gauss", 100, 0, "product", 10, 2000000, "cheap", false, 1}));
      addRefinement(suite, variant(nodes, b, {"gauss", 50, 0, "product", 10, 1000000, "c1us", true, 1}));
    }
  }
  for (const char* genz : {"gauss", "osc", "ppeak", "cont", "exp"}) {
    addRefinement(suite, {genz, 100, 0, "product", 10, 2000000, "cheap", false, 1});
    addRefinement(suite, {genz, 10, 0, "product", 10, 1000000, "cheap", false, 1});
  }
}

void addRefinementCases(Suite& suite) {
  if (std::getenv("WP95_NOBOUND") != nullptr) {  // PROTOTYPE: no boundary nodes vs. b1 / b2
    for (const LvlType b : {LvlType{1}, LvlType{2}, std::numeric_limits<LvlType>::max()}) {
      addRefinement(suite, variant("cc", b, {"gauss", 100, 0, "product", 10, 2000000, "cheap", false, 1}));
      addRefinement(suite, variant("cc", b, {"gauss", 50, 0, "product", 10, 1000000, "c1us", true, 1}));
      addRefinement(suite, variant("cc", b, {"cont", 2, 0, "product", 10, 16000000, "cheap", false, 1}));
      addRefinement(suite, variant("cc", b, {"cont", 5, 0, "product", 10, 16000000, "cheap", false, 1}));
      addRefinement(suite, variant("equi", b, {"gauss", 100, 0, "product", 10, 2000000, "cheap", false, 1}));
      addRefinement(suite, variant("cc", b, {"gauss", 100, 0, "product", 10, 1000000, "cheap", false, 1}));
    }
    return;
  }
  if (std::getenv("WP95_LOWD") != nullptr) {  // PROTOTYPE: low d, deep levels
    for (const LvlType b : {0, 1}) {
      for (const char* genz : {"gauss", "cont"}) {
        for (const size_t d : {2, 3, 5}) {
          for (const size_t budget : {4000000, 16000000}) {
            addRefinement(suite, variant("cc", b, {genz, d, 0, "product", 10, budget, "cheap", false, 1}));
          }
        }
      }
      addRefinement(suite, variant("cc", b, {"gauss", 3, 0, "product", 10, 4000000, "c1us", true, 1}));
      addRefinement(suite, variant("equi", b, {"cont", 3, 0, "product", 10, 16000000, "cheap", false, 1}));
    }
    return;
  }
  if (std::getenv("WP95_VARIANTS") != nullptr) {
    addVariantCases(suite);
    return;
  }
  // PROTOTYPE candidate list (WP-95 exploration)
  // cheap: bookkeeping-bound
  for (const size_t steps : {1, 10}) {
    for (const size_t budget : {1000000, 2000000}) {
      addRefinement(suite, {"gauss", 100, 0, "product", steps, budget, "cheap", false, 1});
    }
  }
  addRefinement(suite, {"gauss", 50, 0, "product", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"osc", 50, 0, "gain", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"osc", 100, 0, "gain", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 10, 0, "product", 10, 1000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 10, 0, "product", 10, 4000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 100, 0, "product", 10, 2000000, "cheap", true, 1});
  // c1us
  addRefinement(suite, {"gauss", 50, 0, "product", 10, 1000000, "c1us", true, 1});
  addRefinement(suite, {"gauss", 100, 0, "product", 10, 1000000, "c1us", true, 1});
  addRefinement(suite, {"gauss", 100, 0, "product", 1, 1000000, "c1us", false, 1});
  addRefinement(suite, {"gauss", 10, 3, "product", 1, 1000000, "c1us", true, 1});
  addRefinement(suite, {"gauss", 10, 0, "product", 10, 1000000, "c1us", true, 1});
  // c100us
  addRefinement(suite, {"gauss", 10, 0, "product", 1, 10000, "c100us", false, 1});
  addRefinement(suite, {"gauss", 10, 0, "product", 1, 20000, "c100us", true, 1});
  addRefinement(suite, {"gauss", 50, 0, "product", 1, 20000, "c100us", true, 1});
  addRefinement(suite, {"gauss", 20, 0, "product", 5, 20000, "c100us", true, 1});
  // vector-valued
  addRefinement(suite, {"gauss", 50, 0, "product", 10, 1000000, "cheap", true, 16});
  addRefinement(suite, {"gauss", 50, 0, "product", 10, 1000000, "c1us", true, 4});
  addRefinement(suite, {"gauss", 10, 0, "product", 1, 20000, "c100us", true, 4});
}

}  // namespace

int main(int argc, char** argv) {
  Suite suite("e2e", 3, 1);
  // Every run starts with a cold node storage: no node line retained by an earlier run
  if (std::getenv("WP95_NO_CLEAR") == nullptr) {  // PROTOTYPE toggle (retention measurement)
    suite.setBeforePipelineRun([]() { sgpp::combigrid::getGlobalNodeStorage().clear(); });
  }

  // Complete sparse grid quadrature
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 0, 2, 20);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 0, 5, 10);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 0, 7, 7);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 0, 10, 4);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 1, 10, 7);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 1, 15, 6);
  addQuadrature<SparseGrid>(suite, "sg", "equi", EXP, 1, 20, 5);
  addQuadrature<SparseGrid>(suite, "sg", "equi", SIN, 0, 7, 7);
  addQuadrature<SparseGrid>(suite, "sg", "cc", UQ, 0, 2, 20);
  addQuadrature<SparseGrid>(suite, "sg", "cc", UQ, 0, 3, 14);
  addQuadrature<SparseGrid>(suite, "sg", "cc", UQ, 0, 5, 10);
  addQuadrature<SparseGrid>(suite, "sg", "cc", UQ, 0, 7, 7);
  addQuadrature<SparseGrid>(suite, "sg", "cc", UQ, 0, 10, 4);

  // Deltas sparse grid quadrature
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 0, 3, 16);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 0, 5, 12);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 0, 7, 10);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 0, 10, 7);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 1, 15, 7);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "equi", EXP, 1, 20, 6);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", UQ, 0, 5, 12);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", UQ, 0, 7, 10);
  addQuadrature<DeltasSparseGrid>(suite, "dsg", "cc", UQ, 0, 10, 7);

  // Global interpolation
  addInterpolation(suite, false, "cc", 0, 2, 12, 64);
  addInterpolation(suite, false, "cc", 0, 3, 9, 64);
  addInterpolation(suite, false, "cc", 0, 5, 6, 64);
  addInterpolation(suite, false, "cc", 0, 7, 4, 16);
  addInterpolation(suite, false, "cc", 0, 10, 2, 8);
  addInterpolation(suite, false, "cheb1", 0, 3, 6, 64);
  addInterpolation(suite, false, "cheb1", 0, 5, 4, 64);
  addInterpolation(suite, false, "equi", 0, 3, 5, 64);
  // Global interpolation on deltas sparse grids (nested nodes: the cc and equi problems)
  addInterpolationDSG(suite, false, "cc", 0, 2, 12, 64);
  addInterpolationDSG(suite, false, "cc", 0, 3, 9, 64);
  addInterpolationDSG(suite, false, "cc", 0, 5, 6, 64);
  addInterpolationDSG(suite, false, "cc", 0, 7, 4, 16);
  addInterpolationDSG(suite, false, "cc", 0, 10, 2, 8);
  addInterpolationDSG(suite, false, "equi", 0, 3, 5, 64);

  // Multilinear interpolation
  addInterpolation(suite, true, "equi", 1, 2, 16, 16384);
  addInterpolation(suite, true, "equi", 1, 5, 8, 1024);
  addInterpolation(suite, true, "equi", 1, 8, 5, 256);
  addInterpolation(suite, true, "equi", 1, 10, 5, 32);
  addInterpolationDSG(suite, true, "equi", 1, 2, 16, 16384);
  addInterpolationDSG(suite, true, "equi", 1, 5, 8, 1024);
  addInterpolationDSG(suite, true, "equi", 1, 8, 5, 256);
  addInterpolationDSG(suite, true, "equi", 1, 10, 5, 32);

  // Sparse grids from (adaptive-like) multi-index sets
  addMIVec(suite, "cc", 1, 5, 16, 1000);
  addMIVec(suite, "cc", 1, 10, 12, 1000);
  addMIVec(suite, "cc", 1, 15, 10, 300);
  addMIVec(suite, "cc", 1, 20, 7, 300);

  // Expensive source functions (group expensive/)
  addExpensiveCases(suite);

  // Dimension-adaptive refinement (group refine/)
  addRefinementCases(suite);

  return suite.main(argc, argv);
}
