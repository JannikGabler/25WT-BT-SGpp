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
 * Group refine/ (dimension-adaptive refinement): refine (SparseGridBase::refine) of a SparseGrid
 * (sg) or a DeltasSparseGrid (dsg) with the built-in quadrature indicators from a complete start
 * grid (CC nodes, doubling growth, unit cube) in a loop of refine calls with a fixed bulk size
 * (results independent of the thread count) and budget stops only.
 * Names: refine/<sg | dsg>/cc-<genz>[-m<outputs>]/b<b | none>/d<dim>/<root | L<level>>/<indicator>/
 * s<calls>/n<budget>[/then-quad-osc]/<cost>[-cached] with the Genz functions gauss / osc / cont of
 * perf_problems.hpp (-m: vector-valued, perf::genzGaussVector), boundary offset none = no boundary
 * nodes, indicator gain (DimAdaptRefQuadGainIndicator) or product (gain x 1 / new points if cached,
 * gain x 1 / tensor grid points otherwise), budget = maxEvaluations (requested points) summed over
 * the calls, cost cheap (the function alone) / c1us / c100us (perf::expensive). Phases: setup,
 * generation (start grid), refine (all calls); recorded shares of refine (sums over the calls):
 * indicator (the indicator's batches: evaluations and their combination), engine (the rest of the
 * calls: the engine's bookkeeping), update (the grid's update after each call: canonical order,
 * metadata). then-quad-osc (the realistic use of a refined DeltasSparseGrid: a further quantity on
 * the adapted set): after the loop, phase operator = the quadrature of a second function (Genz osc
 * with the same cost, plain SourceFunc) on the refined grid; it rebuilds the operator's data
 * (cleared by the refinement) and evaluates every distinct point once.
 *
 * Every pipeline run (warm-up or sample) starts with cleared global caches (clearGlobalCaches), so
 * that data retained by an earlier run (e.g. node lines) does not make the run warm.
 *
 * Usage: see perf_harness.hpp, normally driven by combigrid/perf/scripts/perf.py.
 */

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <optional>
#include <sgpp/base/datatypes/DataVector.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_base.hpp>
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <string>
#include <vector>

#include "perf_harness.hpp"
#include "perf_problems.hpp"

using sgpp::combigrid::CachedSourceFunc;
using sgpp::combigrid::CachedVectorSourceFunc;
using sgpp::combigrid::CompleteSGGenInstr;
using sgpp::combigrid::DeltasSparseGrid;
using sgpp::combigrid::DimAdaptRefCompositeProductIndicator;
using sgpp::combigrid::DimAdaptRefCriteria;
using sgpp::combigrid::DimAdaptRefIndicator;
using sgpp::combigrid::DimAdaptRefInterpGainIndicator;
using sgpp::combigrid::DimAdaptRefNewPointsIndicator;
using sgpp::combigrid::DimAdaptRefQuadGainIndicator;
using sgpp::combigrid::DimAdaptRefStatistics;
using sgpp::combigrid::DimAdaptRefTGPointCountIndicator;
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

/// Boundary level offset "none": no boundary nodes on any level.
constexpr LvlType NO_BOUNDARY = std::numeric_limits<LvlType>::max();

/// Bulk size of every round: fixed (the default is 4 x threads) for thread-independent results.
constexpr size_t REFINE_MAX_BULK = 64;

/// A refinement pipeline: start grid, source function, indicator, a loop of refine calls.
struct RefineSpec {
  const char* genz;       // "gauss", "osc" or "cont" (perf::genzGauss, genzOsc, genzCont)
  size_t nDim;            // dimension
  LvlType boundary;       // boundary level offset (NO_BOUNDARY: none)
  LvlType startLvl;       // start grid: the complete grid of this level (0: the root)
  const char* indicator;  // "gain", "product" or "interp" (interpolation gain, scalar functions)
  size_t calls;           // refine calls (a user loop), each with budget / calls
  size_t budget;          // maxEvaluations (requested points) summed over the calls
  const char* cost;       // "cheap", "c1us" or "c100us"
  bool cached;            // CachedSourceFunc / CachedVectorSourceFunc
  size_t nOutputs;        // 1: SourceFunc; > 1: VectorSourceFunc (perf::genzGaussVector)
  const char* grid = "sg";  // "sg" (SparseGrid) or "dsg" (DeltasSparseGrid)
  bool thenQuad = false;    // then the quadrature of Genz osc (same cost) on the refined grid
};

std::string countName(const size_t n) {
  if (n % 1000000 == 0) return std::to_string(n / 1000000) + "M";
  if (n % 1000 == 0) return std::to_string(n / 1000) + "k";
  return std::to_string(n);
}

std::string refineName(const RefineSpec& s) {
  const std::string outputs = s.nOutputs > 1 ? "-m" + std::to_string(s.nOutputs) : "";
  const std::string boundary = s.boundary == NO_BOUNDARY ? "none" : std::to_string(s.boundary);
  const std::string start = s.startLvl > 0 ? "L" + std::to_string(s.startLvl) : "root";
  return std::string("refine/") + s.grid + "/cc-" + s.genz + outputs + "/b" + boundary + "/d" +
         std::to_string(s.nDim) + "/" + start + "/" + s.indicator + "/s" + std::to_string(s.calls) +
         "/n" + countName(s.budget) + (s.thenQuad ? "/then-quad-osc" : "") + "/" + s.cost +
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
  const std::string genz = s.genz;
  if (genz == "osc") return withCost<perf::genzOsc>(s.cost);
  if (genz == "cont") return withCost<perf::genzCont>(s.cost);
  return withCost<perf::genzGauss>(s.cost);
}

/// perf::genzGaussVector with the cost of one evaluation (burned once for all outputs).
std::function<void(const DataVector&, std::span<double>)> refineVectorFunc(const RefineSpec& s) {
  const std::string cost = s.cost;
  const uint64_t iterations = cost == "cheap" ? 0 : cost == "c1us" ? C1 : C100;
  return [iterations](const DataVector& x, std::span<double> out) {
    if (iterations > 0) perf::burnChain(x[0], iterations);
    perf::genzGaussVector(x, out);
  };
}

double refineExact(const RefineSpec& s) {
  const std::string genz = s.genz;
  if (genz == "osc") return perf::genzOscIntegral(s.nDim);
  if (genz == "cont") return perf::genzContIntegral(s.nDim);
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
    if (std::string(s.indicator) == "interp") {
      interp = std::make_unique<DimAdaptRefInterpGainIndicator>(*scalarFunc);
    }
    if (std::string(s.indicator) == "product") {
      if (s.cached) {
        cost = std::make_unique<DimAdaptRefNewPointsIndicator>();
      } else {
        cost = std::make_unique<DimAdaptRefTGPointCountIndicator>();
      }
      product = std::make_unique<DimAdaptRefCompositeProductIndicator>(*gain, *cost);
    }
  }

  DimAdaptRefIndicator& indicator() {
    if (interp) return *interp;
    return product ? static_cast<DimAdaptRefIndicator&>(*product) : *gain;
  }

  std::unique_ptr<SourceFunc> scalarFunc;
  std::unique_ptr<VectorSourceFunc> vectorFunc;
  std::unique_ptr<DimAdaptRefQuadGainIndicator> gain;
  std::unique_ptr<DimAdaptRefInterpGainIndicator> interp;
  std::unique_ptr<DimAdaptRefIndicator> cost;
  std::unique_ptr<DimAdaptRefCompositeProductIndicator> product;
};

/// Shares of the refine calls of one pipeline run (sums over the calls) and statistics.
struct RefineTimes {
  double indicator = 0.0;  // the indicator's batches (evaluations of f and their combination)
  double engine = 0.0;     // the rest of the calls (bookkeeping of the refinement engine)
  double update = 0.0;     // the grid's update after each call (canonical order, metadata)
  size_t requested = 0;
  size_t rounds = 0;
};

void refineCalls(sgpp::combigrid::SparseGridBase& grid, RefineSetup& setup, const RefineSpec& s,
                 RefineTimes& times) {
  DimAdaptRefCriteria criteria;
  criteria.maxBulk = REFINE_MAX_BULK;
  criteria.maxEvaluations = s.budget / s.calls;
  for (size_t call = 0; call < s.calls; call++) {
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

template <typename Grid>
void addRefinement(Suite& suite, const RefineSpec& s) {
  suite.addPipeline(refineName(s), [s](PipelineRun& run) {
    std::unique_ptr<RefineSetup> setup;
    std::optional<CompleteSGGenInstr> genInstr;
    std::optional<Grid> grid;
    RefineTimes times;

    run.phase("setup", [&]() {
      setup = std::make_unique<RefineSetup>(s);
      genInstr.emplace(s.startLvl, s.nDim);
      perf::configure(*genInstr, "cc", s.boundary, perf::unitDomain(s.nDim));
    });
    run.phase("generation", [&]() { grid.emplace(*genInstr); });
    run.phase("refine", [&]() { refineCalls(*grid, *setup, s, times); });
    run.record("indicator", times.indicator);
    run.record("engine", times.engine);
    run.record("update", times.update);

    if (setup->interp) {  // The realistic use: the interpolant is evaluated on the refined grid
      const DataVector point(s.nDim, 0.4);
      double value = 0.0;
      run.phase("operator", [&]() {
        value = sgpp::combigrid::interpolate(*setup->scalarFunc, point, *grid);
      });
      run.setResult(value, setup->scalarFunc->evaluate(point));
    } else {
      run.setResult(setup->gain->getIntegral()[0], refineExact(s));
    }
    run.setCounter("nMI", static_cast<double>(grid->getCTCoeffMIClosure().size()));
    run.setCounter("nTG", static_cast<double>(grid->nTG()));
    run.setCounter("requested", static_cast<double>(times.requested));
    run.setCounter("rounds", static_cast<double>(times.rounds));

    if (s.thenQuad) {
      const SourceFunc second(withCost<perf::genzOsc>(s.cost));
      double q = 0.0;
      run.phase("operator", [&]() { q = sgpp::combigrid::quadrature(second, *grid); });
      run.setCounter("thenQuadError", std::abs(q - perf::genzOscIntegral(s.nDim)));
    }
  });
}

void addRefinement(Suite& suite, const RefineSpec& s) {
  if (std::string(s.grid) == "dsg") {
    addRefinement<DeltasSparseGrid>(suite, s);
  } else {
    addRefinement<SparseGrid>(suite, s);
  }
}

void addRefinementCases(Suite& suite) {
  // Cheap integrands (bookkeeping: engine, grid update, indicator walk)
  addRefinement(suite, {"gauss", 100, 1, 0, "product", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 100, 1, 0, "product", 1, 2000000, "cheap", false, 1});
  addRefinement(suite, {"osc", 50, 1, 0, "gain", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 100, NO_BOUNDARY, 0, "product", 10, 1000000, "cheap", false, 1});
  // Low dimension, deep levels (few large tensor grids per batch)
  addRefinement(suite, {"cont", 2, 0, 0, "product", 10, 16000000, "cheap", false, 1});
  addRefinement(suite, {"cont", 5, 1, 0, "product", 10, 16000000, "cheap", false, 1});
  // Expensive integrands (evaluations, load balance, caching, vector outputs)
  addRefinement(suite, {"gauss", 50, 1, 0, "product", 10, 1000000, "c1us", true, 1});
  addRefinement(suite, {"gauss", 100, 1, 0, "product", 1, 1000000, "c1us", false, 1});
  addRefinement(suite, {"gauss", 10, 1, 3, "product", 1, 1000000, "c1us", true, 1});
  addRefinement(suite, {"gauss", 10, 1, 0, "product", 1, 10000, "c100us", false, 1});
  addRefinement(suite, {"gauss", 20, 1, 0, "product", 5, 20000, "c100us", true, 1});
  addRefinement(suite, {"gauss", 50, 1, 0, "product", 10, 1000000, "c1us", true, 4});
  // Interpolation gain (increments at 64 points), then interpolate at one point
  addRefinement(suite, {"gauss", 100, 1, 0, "interp", 10, 2000000, "cheap", false, 1});
  addRefinement(suite, {"gauss", 50, 1, 0, "interp", 10, 1000000, "c1us", true, 1});
  // DeltasSparseGrid (same sets as the SparseGrid counterparts above), then a second quantity
  addRefinement(suite, {"gauss", 100, 1, 0, "product", 10, 2000000, "cheap", false, 1, "dsg", true});
  addRefinement(suite, {"gauss", 50, 1, 0, "product", 10, 1000000, "c1us", true, 1, "dsg", true});
  addRefinement(suite, {"gauss", 10, 1, 0, "product", 1, 10000, "c100us", false, 1, "dsg", true});
}

}  // namespace

int main(int argc, char** argv) {
  Suite suite("e2e", 3, 1);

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

  // Every run starts with cold global caches (outside of the timed region)
  suite.setBeforePipelineRun([]() { sgpp::combigrid::clearGlobalCaches(); });

  return suite.main(argc, argv);
}
