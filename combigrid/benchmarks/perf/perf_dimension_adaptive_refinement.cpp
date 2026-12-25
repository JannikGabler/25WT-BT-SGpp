// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file perf_dimension_adaptive_refinement.cpp
 * @brief Feature benchmarks of the dimension-adaptive refinement with the built-in quadrature
 * and interpolation indicators (Genz test functions, d = 10 / 50 / 100). NOT protected.
 *
 * Modes:
 * - Pipeline cases (perf_harness, @c --list / @c --filter / @c --json / @c --threads):
 *   @c dar/<indicator>/<genz>/<cost>/<cache>/d<d>/n<budget>: one SparseGrid::refine call from the
 *   root grid (CC nodes, doubling growth, boundary offset 1, unit cube) with maxEvaluations =
 *   budget (requested points) and the default bulk parameters. Indicator @c gain =
 *   DimAdaptRefQuadGainIndicator, @c product = DimAdaptRefCompositeProductIndicator(gain,
 *   DimAdaptRefNewPointsIndicator) with a cached and (gain, DimAdaptRefTGPointCountIndicator) with
 *   a plain function (gain times 1 / cost); integrand cost @c cheap (the Genz
 *   function alone), @c c1us / @c c100us (perf::expensive); @c plain SourceFunc or @c cached
 *   CachedSourceFunc (default configuration, new cache per sample). Phase @c refine = the call.
 *   Counters: real evaluations, requested points, multi-indices, rounds, shares of the call
 *   (indicator batches, the indicator's beginRefinement (Q of the unknown multi-indices of the
 *   start grid), state preparation, the grid's update afterwards = per-step sort + meta),
 *   per-thread load of the parallel batches (sum over the batches of the mean / the maximum
 *   evaluations per thread: 1 = balanced), duplicate evaluations of concurrent cache misses
 *   (evaluations - cache entries), indicator memory. Start grid: the root, or a complete grid of
 *   level L (@c /L<L>/ in the name; the first call computes its whole closure).
 * - @c trace <genz> <d> <cost> [threads] [maxEvaluations]: N(eps) curves, one JSON line per step:
 *   the complete CT (levels 0, 1, ...) and four refinement variants (gain / product, plain /
 *   cached) grown by refine calls with doubling budgets; cumulative real evaluations and wall
 *   time, |error| against the exact integral.
 * - @c trace-interp <genz | borehole | expc> <d> <cost> [threads] [maxEvaluations] [maxLevel]: the
 *   error of @c interpolate at 200 fixed random points along refinements (calls with doubling
 *   budgets) with the quadrature gain and the interpolation gain, alone and times 1 / new points,
 *   with a cached function; one JSON line per step. @c borehole: d = 8, @c expc:
 *   exp(sum_k a_k (x_k - 0.5) / 2), a_k as osc: effects the integral does not see.
 * - Pipeline cases @c dar/interp/...: as @c gain with DimAdaptRefInterpGainIndicator (result:
 *   @c interpolate at one point).
 * - Vector-valued pipeline cases @c dar/vec/... vs. @c dar/scalar_x_m/... (see addVectorCases).
 *
 * Genz functions on [0, 1]^d with decaying coefficients a_k (anisotropic, low effective
 * dimension) and shifts u_k in [0.2, 0.8]; exact integrals in long double:
 * - osc:   cos(2 pi u_0 + sum_k a_k x_k),                 a_k = 4 / (k + 1)^2
 * - gauss: exp(-sum_k a_k^2 (x_k - u_k)^2),               a_k = 4 / (k + 1)^1.5
 * - ppeak: prod_k 1 / (1 + a_k^2 (x_k - u_k)^2),          a_k = 6 / (k + 1)^2
 */

#include <omp.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <memory>
#include <optional>
#include <sgpp_combigrid.hpp>
#include <span>
#include <string>
#include <utility>
#include <vector>

#include "perf_harness.hpp"
#include "perf_problems.hpp"

namespace sgpp {
namespace combigrid {
namespace perf {
namespace dar {

/*******************************************************************************
Genz functions
*******************************************************************************/

/// Coefficients and shifts of the current case (set before the run).
struct GenzParams {
  std::vector<double> a, u;
};
GenzParams genzParams;

double genzOsc(const base::DataVector& x) {
  double sum = 2.0 * M_PI * genzParams.u[0];
  for (size_t k = 0; k < x.size(); k++) sum += genzParams.a[k] * x[k];
  return std::cos(sum);
}

double genzGauss(const base::DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = genzParams.a[k] * (x[k] - genzParams.u[k]);
    sum += t * t;
  }
  return std::exp(-sum);
}

double genzPPeak(const base::DataVector& x) {
  double product = 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = genzParams.a[k] * (x[k] - genzParams.u[k]);
    product /= 1.0 + t * t;
  }
  return product;
}

using Func = double (*)(const base::DataVector&);

double exactIntegral(const std::string& genz, const GenzParams& params);

/// Sets the parameters of @p genz for @p nDim dimensions; returns the exact integral.
double setGenz(const std::string& genz, const size_t nDim) {
  const double scale = genz == "ppeak" ? 6.0 : 4.0;
  const double power = genz == "gauss" ? 1.5 : 2.0;
  genzParams.a.resize(nDim);
  genzParams.u.resize(nDim);
  for (size_t k = 0; k < nDim; k++) {
    genzParams.a[k] = scale / std::pow(static_cast<double>(k + 1), power);
    const double frac = std::fmod(0.5 + 0.6180339887498949 * static_cast<double>(k), 1.0);
    genzParams.u[k] = 0.2 + 0.6 * frac;
  }

  return exactIntegral(genz, genzParams);
}

/// The exact integral of @p genz with the parameters @p params over the unit cube.
double exactIntegral(const std::string& genz, const GenzParams& params) {
  const size_t nDim = params.a.size();
  std::complex<long double> osc = std::polar(1.0L, 2.0L * M_PIl * params.u[0]);
  long double product = 1.0L;
  for (size_t k = 0; k < nDim; k++) {
    const long double a = params.a[k], u = params.u[k];
    const std::complex<long double> ia(0.0L, a);
    osc *= (std::exp(ia) - 1.0L) / ia;
    if (genz == "gauss") {
      product *= std::sqrt(M_PIl) / (2.0L * a) * (std::erf(a * (1.0L - u)) + std::erf(a * u));
    } else if (genz == "ppeak") {
      product *= (std::atan(a * (1.0L - u)) + std::atan(a * u)) / a;
    }
  }
  return static_cast<double>(genz == "osc" ? osc.real() : product);
}

/// The Genz function @p genz with the integrand cost @p cost.
Func genzFunc(const std::string& genz, const std::string& cost) {
  using perf::CostShape;
  constexpr uint64_t C1 = COST_1US_ITERATIONS, C100 = COST_100US_ITERATIONS;
  if (genz == "osc") {
    return cost == "cheap"  ? genzOsc
           : cost == "c1us" ? expensive<genzOsc, C1, CostShape::uniform>
                            : expensive<genzOsc, C100, CostShape::uniform>;
  }
  if (genz == "gauss") {
    return cost == "cheap"  ? genzGauss
           : cost == "c1us" ? expensive<genzGauss, C1, CostShape::uniform>
                            : expensive<genzGauss, C100, CostShape::uniform>;
  }
  return cost == "cheap"  ? genzPPeak
         : cost == "c1us" ? expensive<genzPPeak, C1, CostShape::uniform>
                          : expensive<genzPPeak, C100, CostShape::uniform>;
}

/*******************************************************************************
Evaluation counts per thread
*******************************************************************************/

constexpr size_t MAX_THREADS = 256;

/// Evaluations per OpenMP thread number (one cache line each).
struct alignas(64) PaddedCount {
  uint64_t value = 0;
};
std::array<PaddedCount, MAX_THREADS> evalCounts;

void resetCounts() {
  for (PaddedCount& c : evalCounts) c.value = 0;
}

std::vector<uint64_t> countsPerThread() {
  std::vector<uint64_t> counts(MAX_THREADS);
  for (size_t t = 0; t < MAX_THREADS; t++) counts[t] = evalCounts[t].value;
  return counts;
}

uint64_t totalCount() {
  uint64_t sum = 0;
  for (const PaddedCount& c : evalCounts) sum += c.value;
  return sum;
}

/// @p func, counting its evaluations per thread number (measurement only).
std::function<double(const base::DataVector&)> counted(const Func func) {
  return [func](const base::DataVector& x) {
    evalCounts[static_cast<size_t>(omp_get_thread_num()) % MAX_THREADS].value++;
    return func(x);
  };
}

/*******************************************************************************
Load probe: per-batch evaluations per thread
*******************************************************************************/

/// Forwards to an indicator and records, per batch, the mean and the maximum of the evaluations per
/// thread.
class LoadProbe : public DimAdaptRefIndicator {
 public:
  explicit LoadProbe(DimAdaptRefIndicator& inner) : inner_(inner) {}

  size_t nErrorContributions() const override { return inner_.nErrorContributions(); }
  void beginRefinement(const DimAdaptRefContext& context) override {
    const auto start = std::chrono::steady_clock::now();
    inner_.adoptCoreAttributes(context.coreAttributes);
    inner_.beginRefinement(context);
    beginSeconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  }
  void computeBatch(const DimAdaptRefContext& context, const DimAdaptRefBatch& batch) override {
    const std::vector<uint64_t> before = countsPerThread();
    inner_.computeBatch(context, batch);
    record(before, batch.mis.size());
  }
  void markedOld(const DimAdaptRefContext& context, std::span<const size_t> mis) override {
    inner_.markedOld(context, mis);
  }
  void endRefinement(const DimAdaptRefContext& context) override { inner_.endRefinement(context); }
  size_t memoryBytes() const override { return inner_.memoryBytes(); }

  double sumMean = 0.0, sumMax = 0.0;    ///< Over the batches: mean / max evaluations per thread.
  size_t batches = 0, smallBatches = 0;  ///< Batches; of which with fewer MIs than threads.
  double beginSeconds = 0.0;             ///< Time in beginRefinement (not in indicatorSeconds).

 private:
  void record(const std::vector<uint64_t>& before, const size_t nMI) {
    const auto nThreads = static_cast<size_t>(omp_get_max_threads());
    const std::vector<uint64_t> after = countsPerThread();
    uint64_t sum = 0, max = 0;
    for (size_t t = 0; t < nThreads; t++) {
      sum += after[t] - before[t];
      max = std::max(max, after[t] - before[t]);
    }
    if (sum == 0) return;
    batches++;
    smallBatches += nMI < nThreads ? 1 : 0;
    sumMean += static_cast<double>(sum) / static_cast<double>(nThreads);
    sumMax += static_cast<double>(max);
  }

  DimAdaptRefIndicator& inner_;
};

/*******************************************************************************
Pipeline cases
*******************************************************************************/

struct CaseSpec {
  std::string indicator, genz, cost, cache;
  size_t nDim, budget;
  LvlType startLvl = 0;  ///< Start grid: the complete grid of this level (0: the root).
};

SparseGrid startGrid(const size_t nDim, const LvlType startLvl = 0) {
  CompleteSGGenInstr genInstr(startLvl, nDim);
  configure(genInstr, "cc", 1, unitDomain(nDim));
  return SparseGrid(genInstr);
}

/// The source function of a case (plain or cached) and its indicators.
struct Setup {
  explicit Setup(const CaseSpec& spec)
      : plain(counted(genzFunc(spec.genz, spec.cost))),
        cached(spec.cache == "cached"
                   ? std::make_optional<CachedSourceFunc>(counted(genzFunc(spec.genz, spec.cost)))
                   : std::nullopt),
        gain(cached ? static_cast<const SourceFunc&>(*cached) : plain),
        interp(cached ? static_cast<const SourceFunc&>(*cached) : plain),
        productNew(gain, newPoints),
        productAll(gain, allPoints),
        interpNew(interp, newPoints) {}

  DimAdaptRefIndicator& indicator(const CaseSpec& spec) {
    if (spec.indicator == "gain") return gain;
    if (spec.indicator == "interp") return interp;
    if (spec.indicator == "interpnew") return interpNew;
    return cached ? static_cast<DimAdaptRefIndicator&>(productNew) : productAll;
  }

  SourceFunc plain;
  std::optional<CachedSourceFunc> cached;
  DimAdaptRefQuadGainIndicator gain;
  DimAdaptRefInterpGainIndicator interp;
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefTGPointCountIndicator allPoints;
  DimAdaptRefCompositeProductIndicator productNew, productAll, interpNew;
};

void setCounters(PipelineRun& run, const DimAdaptRefStatistics& stats, const double wall,
                 const LoadProbe& probe, const Setup& setup) {
  const auto evals = static_cast<double>(totalCount());
  run.setCounter("evaluations", evals);
  run.setCounter("requested", static_cast<double>(stats.requestedPoints));
  run.setCounter("mis", static_cast<double>(stats.nMI));
  run.setCounter("rounds", static_cast<double>(stats.rounds));
  run.setCounter("indicator_share", stats.indicatorSeconds / wall);
  run.setCounter("begin_share", probe.beginSeconds / wall);
  run.setCounter("preparation_share", stats.preparationSeconds / wall);
  run.setCounter("update_share", (wall - stats.seconds) / wall);
  run.setCounter("load_balance", probe.sumMax > 0 ? probe.sumMean / probe.sumMax : 1.0);
  run.setCounter("par_batches", static_cast<double>(probe.batches));
  run.setCounter("small_batches", static_cast<double>(probe.smallBatches));
  run.setCounter("indicator_mib", static_cast<double>(stats.indicatorMemoryBytes) / 1048576.0);
  run.setCounter("error_estimate", stats.errorEstimate.empty() ? 0.0 : stats.errorEstimate[0]);
  if (setup.cached) {
    const CacheStatistics cache = setup.cached->statistics();
    run.setCounter("duplicates", evals - static_cast<double>(cache.entries));
    run.setCounter("cache_hits", static_cast<double>(cache.hits));
  }
}

void runCase(PipelineRun& run, const CaseSpec& spec) {
  const double exact = setGenz(spec.genz, spec.nDim);
  SparseGrid grid = startGrid(spec.nDim, spec.startLvl);
  Setup setup(spec);
  LoadProbe probe(setup.indicator(spec));
  DimAdaptRefCriteria criteria;
  criteria.maxEvaluations = spec.budget;
  resetCounts();

  DimAdaptRefStatistics stats;
  const auto start = std::chrono::steady_clock::now();
  run.phase("refine", [&]() { stats = grid.refine(probe, criteria); });
  const double wall =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

  setCounters(run, stats, wall, probe, setup);
  if (spec.indicator == "interp") {
    const base::DataVector point(spec.nDim, 0.4);
    run.setResult(interpolate(setup.plain, point, grid), setup.plain.evaluate(point));
  } else {
    run.setResult(setup.gain.getIntegral()[0], exact);
  }
}

std::string caseName(const CaseSpec& s) {
  return "dar/" + s.indicator + "/" + s.genz + "/" + s.cost + "/" + s.cache + "/d" +
         std::to_string(s.nDim) + (s.startLvl > 0 ? "/L" + std::to_string(s.startLvl) : "") + "/n" +
         std::to_string(s.budget);
}

void addCases(Suite& suite) {
  const std::vector<std::pair<size_t, size_t>> dims{{10, 100000}, {50, 200000}, {100, 200000}};
  for (const auto& [nDim, budget] : dims) {
    for (const std::string genz : {"gauss", "osc", "ppeak"}) {
      for (const std::string cost : {"cheap", "c1us"}) {
        for (const std::string cache : {"plain", "cached"}) {
          for (const std::string indicator : {"gain", "product", "interp"}) {
            const CaseSpec spec{indicator, genz, cost, cache, nDim, budget};
            suite.addPipeline(caseName(spec), [spec](PipelineRun& run) { runCase(run, spec); });
          }
        }
      }
    }
  }
  for (const std::string cache : {"plain", "cached"}) {  // expensive integrand, small budget
    const CaseSpec spec{"product", "gauss", "c100us", cache, 10, 10000};
    suite.addPipeline(caseName(spec), [spec](PipelineRun& run) { runCase(run, spec); });
  }
  // From a complete grid: the first call computes its whole closure (concurrent cache misses)
  for (const auto& [nDim, startLvl] : {std::pair<size_t, LvlType>{10, 3}, {50, 2}}) {
    const CaseSpec spec{"product", "gauss", "c1us", "cached", nDim, 100000, startLvl};
    suite.addPipeline(caseName(spec), [spec](PipelineRun& run) { runCase(run, spec); });
  }
}

/*******************************************************************************
Vector-valued cases: one refinement with m outputs vs. m scalar refinements
*******************************************************************************/

/**
 * @c dar/vec/<genz>/<cost>/<cache>/d<d>/m<m>/n<budget>: one refine call from the root with a
 * VectorSourceFunc of m outputs (output k: the Genz function with the shifts of the scalar cases
 * moved by 0.37 k, so the outputs peak at different points) and the indicator product (gain with
 * the default maximum norm times 1 / new points (cached) or 1 / TG points (plain)), maxEvaluations
 * = budget. An evaluation burns the integrand cost once for all m outputs (a simulation with m
 * quantities of interest). @c dar/scalar_x_m/... : m such refine calls, one per output, each with
 * a scalar function (cost per evaluation as above) and the same budget. Counters: evaluations,
 * requested points and multi-indices (summed over the m calls), max_rel_error = the largest
 * relative error of the m integrals.
 */
struct VecSpec {
  std::string genz, cost, cache;
  size_t nDim, m, budget;
  bool vector;
};

std::vector<GenzParams> outputParams;  ///< Per output of the current vector case.

/// Sets the parameters of the m outputs; returns their exact integrals.
std::vector<double> setGenzOutputs(const std::string& genz, const size_t nDim, const size_t m) {
  setGenz(genz, nDim);
  outputParams.assign(m, genzParams);
  std::vector<double> exact(m);
  for (size_t k = 0; k < m; k++) {
    for (size_t j = 0; j < nDim; j++) {
      const double frac = std::fmod(
          0.5 + 0.6180339887498949 * static_cast<double>(j) + 0.37 * static_cast<double>(k), 1.0);
      outputParams[k].u[j] = 0.2 + 0.6 * frac;
    }
    exact[k] = exactIntegral(genz, outputParams[k]);
  }
  return exact;
}

double genzWith(const std::string& genz, const GenzParams& p, const base::DataVector& x) {
  if (genz == "osc") {
    double sum = 2.0 * M_PI * p.u[0];
    for (size_t k = 0; k < x.size(); k++) sum += p.a[k] * x[k];
    return std::cos(sum);
  }
  double result = genz == "gauss" ? 0.0 : 1.0;
  for (size_t k = 0; k < x.size(); k++) {
    const double t = p.a[k] * (x[k] - p.u[k]);
    result = genz == "gauss" ? result + t * t : result / (1.0 + t * t);
  }
  return genz == "gauss" ? std::exp(-result) : result;
}

uint64_t costIterations(const std::string& cost) {
  return cost == "cheap" ? 0 : cost == "c1us" ? COST_1US_ITERATIONS : COST_100US_ITERATIONS;
}

/// Output k of the current vector case as a scalar function (counted, with the cost).
std::function<double(const base::DataVector&)> scalarOutput(const VecSpec& spec, const size_t k) {
  const uint64_t iterations = costIterations(spec.cost);
  const std::string genz = spec.genz;
  return [=](const base::DataVector& x) {
    evalCounts[static_cast<size_t>(omp_get_thread_num()) % MAX_THREADS].value++;
    if (iterations > 0) burnChain(x[0], iterations);
    return genzWith(genz, outputParams[k], x);
  };
}

/// All m outputs (counted, with the cost once per evaluation).
std::function<void(const base::DataVector&, std::span<double>)> vectorOutputs(const VecSpec& spec) {
  const uint64_t iterations = costIterations(spec.cost);
  const std::string genz = spec.genz;
  return [=](const base::DataVector& x, std::span<double> out) {
    evalCounts[static_cast<size_t>(omp_get_thread_num()) % MAX_THREADS].value++;
    if (iterations > 0) burnChain(x[0], iterations);
    for (size_t k = 0; k < out.size(); k++) out[k] = genzWith(genz, outputParams[k], x);
  };
}

/// One refinement of @p f (product indicator as in the scalar cases); returns the integrals.
template <typename Func>
std::vector<double> refineOnce(const Func& f, const VecSpec& spec, DimAdaptRefStatistics& stats) {
  SparseGrid grid = startGrid(spec.nDim);
  DimAdaptRefQuadGainIndicator gain(f);
  DimAdaptRefNewPointsIndicator newPoints;
  DimAdaptRefTGPointCountIndicator allPoints;
  DimAdaptRefCompositeProductIndicator productNew(gain, newPoints), productAll(gain, allPoints);
  DimAdaptRefCriteria criteria;
  criteria.maxEvaluations = spec.budget;
  stats = grid.refine(spec.cache == "cached" ? productNew : productAll, criteria);
  const base::DataVector integral = gain.getIntegral();
  return std::vector<double>(integral.begin(), integral.end());
}

void runVecCase(PipelineRun& run, const VecSpec& spec) {
  const std::vector<double> exact = setGenzOutputs(spec.genz, spec.nDim, spec.m);
  const bool cached = spec.cache == "cached";
  std::vector<double> integrals;
  size_t requested = 0, mis = 0;
  resetCounts();
  run.phase("refine", [&]() {
    DimAdaptRefStatistics stats;
    if (spec.vector) {
      const auto func = vectorOutputs(spec);
      integrals = cached ? refineOnce(CachedVectorSourceFunc(func, spec.m), spec, stats)
                         : refineOnce(VectorSourceFunc(func, spec.m), spec, stats);
      requested = stats.requestedPoints;
      mis = stats.nMI;
      return;
    }
    integrals.clear();
    requested = mis = 0;
    for (size_t k = 0; k < spec.m; k++) {
      const auto func = scalarOutput(spec, k);
      integrals.push_back(cached ? refineOnce(CachedSourceFunc(func), spec, stats)[0]
                                 : refineOnce(SourceFunc(func), spec, stats)[0]);
      requested += stats.requestedPoints;
      mis += stats.nMI;
    }
  });
  double maxRelError = 0.0;
  for (size_t k = 0; k < spec.m; k++) {
    maxRelError = std::max(maxRelError, std::abs(integrals[k] - exact[k]) / std::abs(exact[k]));
  }
  run.setCounter("evaluations", static_cast<double>(totalCount()));
  run.setCounter("requested", static_cast<double>(requested));
  run.setCounter("mis", static_cast<double>(mis));
  run.setCounter("max_rel_error", maxRelError);
  run.setResult(integrals[0], exact[0]);
}

void addVectorCases(Suite& suite) {
  for (const auto& [nDim, budget] : {std::pair<size_t, size_t>{10, 100000}, {50, 200000}}) {
    for (const std::string cost : {"cheap", "c1us"}) {
      for (const std::string cache : {"plain", "cached"}) {
        for (const size_t m : {1, 4, 16}) {
          for (const bool vector : {true, false}) {
            const VecSpec spec{"gauss", cost, cache, nDim, m, budget, vector};
            const std::string name = std::string("dar/") + (vector ? "vec" : "scalar_x_m") +
                                     "/gauss/" + cost + "/" + cache + "/d" + std::to_string(nDim) +
                                     "/m" + std::to_string(m) + "/n" + std::to_string(budget);
            suite.addPipeline(name, [spec](PipelineRun& run) { runVecCase(run, spec); });
          }
        }
      }
    }
  }
}

/*******************************************************************************
Trace mode: N(eps)
*******************************************************************************/

void printStep(const std::string& variant, const size_t step, const double evals,
               const double seconds, const double value, const double exact, const size_t nMI) {
  std::printf(
      "{\"variant\":\"%s\",\"step\":%zu,\"evaluations\":%.0f,\"seconds\":%.6g,"
      "\"value\":%.17g,\"exact\":%.17g,\"error\":%.6e,\"mis\":%zu}\n",
      variant.c_str(), step, evals, seconds, value, exact, std::abs(value - exact), nMI);
  std::fflush(stdout);
}

/// The complete CT of levels 0, 1, ... until @p maxEvaluations points (plain function).
void traceComplete(const std::string& genz, const std::string& cost, const size_t nDim,
                   const size_t maxEvaluations, const double exact) {
  const SourceFunc func(counted(genzFunc(genz, cost)));
  for (LvlType lvl = 0;; lvl++) {
    CompleteSGGenInstr genInstr(lvl, nDim);
    configure(genInstr, "cc", 1, unitDomain(nDim));
    resetCounts();
    const auto start = std::chrono::steady_clock::now();
    const SparseGrid grid(genInstr);
    const double value = quadrature(func, grid);
    const double seconds =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    printStep("complete", lvl, static_cast<double>(totalCount()), seconds, value, exact,
              grid.nTG());
    if (totalCount() >= maxEvaluations) break;
  }
}

/// Refinement grown by calls with doubling budgets (cumulative evaluations and time; steps that add
/// nothing are printed too).
void traceRefinement(const CaseSpec& spec, const size_t maxEvaluations, const double exact) {
  SparseGrid grid = startGrid(spec.nDim, spec.startLvl);
  Setup setup(spec);
  DimAdaptRefIndicator& indicator = setup.indicator(spec);
  const std::string variant = spec.indicator + "-" + spec.cache;
  resetCounts();
  double seconds = 0.0;
  size_t step = 0;
  for (size_t budget = 100; totalCount() < maxEvaluations; budget *= 2, step++) {
    DimAdaptRefCriteria criteria;
    criteria.maxEvaluations = budget;
    const auto start = std::chrono::steady_clock::now();
    const DimAdaptRefStatistics stats = grid.refine(indicator, criteria);
    seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    printStep(variant, step, static_cast<double>(totalCount()), seconds,
              setup.gain.getIntegral()[0], exact, stats.nMI);
    // A budget below the candidates of the best multi-index adds nothing: double it and go on
    if (stats.stopReason == DimAdaptRefStopReason::NoCandidates) break;
  }
}

int trace(const int argc, char** argv) {
  if (argc < 5) {
    std::fprintf(stderr, "usage: trace <genz> <d> <cost> [threads] [maxEvaluations]\n");
    return 2;
  }
  const std::string genz = argv[2], cost = argv[4];
  const size_t nDim = std::stoull(argv[3]);
  if (argc > 5) omp_set_num_threads(std::stoi(argv[5]));
  const size_t maxEvaluations = argc > 6 ? std::stoull(argv[6]) : 1000000;
  const double exact = setGenz(genz, nDim);

  traceComplete(genz, cost, nDim, maxEvaluations, exact);
  for (const std::string cache : {"plain", "cached"}) {
    for (const std::string indicator : {"gain", "product"}) {
      traceRefinement({indicator, genz, cost, cache, nDim, 0}, maxEvaluations, exact);
    }
  }
  return 0;
}

/*******************************************************************************
Trace mode: interpolation error
*******************************************************************************/

/// Borehole function on the unit hypercube (d = 8).
double borehole(const base::DataVector& u) {
  constexpr double LOWER[] = {0.05, 100, 63070, 990, 63.1, 700, 1120, 9855};
  constexpr double UPPER[] = {0.15, 50000, 115600, 1110, 116, 820, 1680, 12045};
  double x[8];
  for (size_t k = 0; k < 8; k++) x[k] = LOWER[k] + u[k] * (UPPER[k] - LOWER[k]);
  const double logRadii = std::log(x[1] / x[0]);
  const double leakage = 2.0 * x[6] * x[2] / (logRadii * x[0] * x[0] * x[7]);
  return 2.0 * M_PI * x[2] * (x[3] - x[5]) / (logRadii * (1.0 + leakage + x[2] / x[4]));
}

double centeredExp(const base::DataVector& x) {
  double sum = 0.0;
  for (size_t k = 0; k < x.size(); k++) sum += 0.5 * genzParams.a[k] * (x[k] - 0.5);
  return std::exp(sum);
}

/// Maximum and root mean square of the interpolation error at 200 fixed random points.
std::pair<double, double> interpolationErrors(const SourceFunc& func, const SparseGrid& grid) {
  Rng rng(4711);
  double max = 0.0, sum = 0.0;
  constexpr size_t N = 200;
  for (size_t p = 0; p < N; p++) {
    base::DataVector x(grid.nDim());
    for (double& coordinate : x) coordinate = rng.uniform();
    const double error = std::abs(interpolate(func, x, grid) - func.evaluate(x));
    max = std::max(max, error);
    sum += error * error;
  }
  return {max, std::sqrt(sum / static_cast<double>(N))};
}

int traceInterp(const int argc, char** argv) {
  if (argc < 5) {
    std::fprintf(stderr,
                 "usage: trace-interp <func> <d> <cost> [threads] [maxEvaluations] [maxLevel]\n");
    return 2;
  }
  const std::string name = argv[2], cost = argv[4];
  const size_t nDim = std::stoull(argv[3]);
  if (argc > 5) omp_set_num_threads(std::stoi(argv[5]));
  const size_t maxEvaluations = argc > 6 ? std::stoull(argv[6]) : 200000;
  setGenz(name, nDim);
  const Func func = name == "borehole" ? borehole
                    : name == "expc"   ? centeredExp
                                       : genzFunc(name, cost);

  for (const std::string variant : {"gain", "product", "interp", "interpnew"}) {
    const CachedSourceFunc cached(counted(func));
    DimAdaptRefQuadGainIndicator gain(cached);
    DimAdaptRefInterpGainIndicator interp(cached);
    DimAdaptRefNewPointsIndicator newPoints;
    DimAdaptRefCompositeProductIndicator gainNew(gain, newPoints), interpNew(interp, newPoints);
    DimAdaptRefIndicator* indicator = &interpNew;
    if (variant == "gain") indicator = &gain;
    if (variant == "product") indicator = &gainNew;
    if (variant == "interp") indicator = &interp;
    SparseGrid grid = startGrid(nDim);
    size_t requested = 1;
    double seconds = 0.0;
    resetCounts();
    for (size_t budget = std::max<size_t>(32, 5 * nDim); totalCount() < maxEvaluations;
         budget *= 2) {
      DimAdaptRefCriteria criteria;
      criteria.maxEvaluations = budget;
      criteria.maxBulk = 64;
      criteria.maxLevel = {argc > 7 ? static_cast<LvlType>(std::stoul(argv[7])) : 8};
      const auto start = std::chrono::steady_clock::now();
      const DimAdaptRefStatistics stats = grid.refine(*indicator, criteria);
      seconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
      requested += stats.requestedPoints;
      const uint64_t evals = totalCount();
      const auto [max, rms] = interpolationErrors(cached, grid);
      std::printf(
          "{\"func\":\"%s\",\"d\":%zu,\"variant\":\"%s\",\"evaluations\":%zu,\"requested\":%zu,"
          "\"mis\":%zu,\"max\":%.4e,\"rms\":%.4e,\"estimate\":%.4e,\"seconds\":%.4e,"
          "\"indicator_mib\":%.3f}\n",
          name.c_str(), nDim, variant.c_str(), static_cast<size_t>(evals), requested, stats.nMI,
          max, rms, stats.errorEstimate[0], seconds,
          static_cast<double>(stats.indicatorMemoryBytes) / 1048576.0);
      std::fflush(stdout);
      if (stats.stopReason == DimAdaptRefStopReason::NoCandidates) break;
    }
  }
  return 0;
}

}  // namespace dar
}  // namespace perf
}  // namespace combigrid
}  // namespace sgpp

int main(int argc, char** argv) {
  using namespace sgpp::combigrid::perf;  // NOLINT(build/namespaces)
  if (argc > 1 && std::string(argv[1]) == "trace") return dar::trace(argc, argv);
  if (argc > 1 && std::string(argv[1]) == "trace-interp") return dar::traceInterp(argc, argv);

  Suite suite("dimension_adaptive_refinement", /*defaultSamples=*/3, /*defaultWarmups=*/1);
  dar::addCases(suite);
  dar::addVectorCases(suite);
  return suite.main(argc, argv);
}
