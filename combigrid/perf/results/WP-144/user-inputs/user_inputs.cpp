// WP-144: refinement calls as users typically write them (test functions from the literature on their usual domains, node families,
// tolerances, start grids, one or many calls). Built against the old and the new library (run.sh); compare.py compares and judges.
// Output: one line per call sequence, '|'-separated (see print at the end of runCase).
#include <omp.h>

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdio>
#include <functional>
#include <limits>
#include <memory>
#include <random>
#include <sgpp_combigrid.hpp>
#include <span>
#include <string>
#include <vector>

using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;
constexpr double NAN_ = std::numeric_limits<double>::quiet_NaN(), PI = M_PI;

// ---- Functions: value, integral divided by the volume (NaN: unknown), domain of every dimension ----
struct Func {
  std::string name;
  std::function<double(const DataVector&)> f;
  std::function<double(size_t)> mean;
  double lo, hi;
  std::vector<size_t> dims;
};
double prod(size_t d, const std::function<double(size_t)>& g) { double p = 1; for (size_t k = 0; k < d; k++) p *= g(k); return p; }
double sum(size_t d, const std::function<double(size_t)>& g) { double p = 0; for (size_t k = 0; k < d; k++) p += g(k); return p; }
double decay(size_t k) { return 1.0 / static_cast<double>((k + 1) * (k + 1)); }
double erfMean(double a, double w) { return std::sqrt(PI) / (2 * a) * (std::erf(a * (1 - w)) + std::erf(a * w)); }  // exp(-(a(x-w))^2) on [0,1]
double payoffMean(size_t d, double K) {  // E max(mean(x) - K, 0), x uniform (Irwin-Hall)
  const double a = d * (1 - K); double s = 0, c = 1, fact = 1;
  for (size_t j = 2; j <= d + 1; j++) fact *= j;
  for (size_t j = 0; j <= d; j++) { if (a > j) s += (j % 2 ? -1 : 1) * c * std::pow(a - j, d + 1.0); c = c * (d - j) / (j + 1); }
  return s / fact / d;
}
double SHIFT = 0, THETA = 0.5;  // options: f + SHIFT instead of f (control: root not 0), bulkThreshold
std::vector<Func> functions() {
  const std::vector<size_t> all{1, 2, 5, 10, 30}, low{1, 2, 5}, mid{2, 5, 10};
  std::vector<Func> F;
  // f = 0 at the center of the usual domain
  F.push_back({"ishigami", [](const DataVector& x) { const double s = std::sin(x[1]); return std::sin(x[0]) + 7 * s * s + 0.1 * std::pow(x[2], 4) * std::sin(x[0]); }, [](size_t) { return 3.5; }, -PI, PI, {3}});
  F.push_back({"sphere", [](const DataVector& x) { return sum(x.size(), [&](size_t k) { return x[k] * x[k]; }); }, [](size_t d) { return d * 25 / 3.0; }, -5, 5, all});
  F.push_back({"rastrigin", [](const DataVector& x) { return 10.0 * x.size() + sum(x.size(), [&](size_t k) { return x[k] * x[k] - 10 * std::cos(2 * PI * x[k]); }); },
               [](size_t d) { return d * (10 + 5.12 * 5.12 / 3 - 10 * std::sin(2 * PI * 5.12) / (2 * PI * 5.12)); }, -5.12, 5.12, low});
  F.push_back({"griewank", [](const DataVector& x) { return 1 + sum(x.size(), [&](size_t k) { return x[k] * x[k] / 4000; }) - prod(x.size(), [&](size_t k) { return std::cos(x[k] / std::sqrt(k + 1.0)); }); },
               [](size_t d) { return 1 + d * 25 / 12000.0 - prod(d, [](size_t k) { const double b = 5 / std::sqrt(k + 1.0); return std::sin(b) / b; }); }, -5, 5, mid});
  F.push_back({"ackley", [](const DataVector& x) { const double d = x.size(); return -20 * std::exp(-0.2 * std::sqrt(sum(x.size(), [&](size_t k) { return x[k] * x[k]; }) / d)) - std::exp(sum(x.size(), [&](size_t k) { return std::cos(2 * PI * x[k]); }) / d) + 20 + std::exp(1.0); },
               [](size_t) { return NAN_; }, -2, 2, low});
  F.push_back({"g-function a_k=k", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { return (std::abs(4 * x[k] - 2) + k) / (1.0 + k); }); }, [](size_t) { return 1.0; }, 0, 1, all});
  F.push_back({"deviation f-f(center)", [](const DataVector& x) { return std::expm1(sum(x.size(), [&](size_t k) { return decay(k) * (x[k] - 0.5); })); },
               [](size_t d) { return prod(d, [](size_t k) { const double c = decay(k); return 2 * std::sinh(c / 2) / c; }) - 1; }, 0, 1, all});
  F.push_back({"linear", [](const DataVector& x) { return sum(x.size(), [&](size_t k) { return decay(k) * x[k]; }); }, [](size_t) { return 0.0; }, -1, 1, all});
  F.push_back({"relu", [](const DataVector& x) { return std::max(sum(x.size(), [&](size_t k) { return decay(k) * x[k]; }), 0.0); }, [](size_t d) { return d == 1 ? 0.25 : NAN_; }, -1, 1, low});
  F.push_back({"payoff max(mean-0.6,0)", [](const DataVector& x) { return std::max(sum(x.size(), [&](size_t k) { return x[k]; }) / x.size() - 0.6, 0.0); }, [](size_t d) { return payoffMean(d, 0.6); }, 0, 1, {1, 2, 3}});
  F.push_back({"sin(2 pi x0) exp(x1..)", [](const DataVector& x) { return std::sin(2 * PI * x[0]) * std::exp(x[0] + sum(x.size() - 1, [&](size_t k) { return decay(k) * x[k + 1]; })); },
               [](size_t d) { return -2 * PI * (std::exp(1.0) - 1) / (1 + 4 * PI * PI) * prod(d - 1, [](size_t k) { return std::expm1(decay(k)) / decay(k); }); }, 0, 1, mid});
  F.push_back({"sum sin(2 pi x)", [](const DataVector& x) { return sum(x.size(), [&](size_t k) { return std::sin(2 * PI * x[k]); }); }, [](size_t) { return 0.0; }, 0, 1, mid});
  // f = 0 at the center and on all axes through it
  F.push_back({"prod x^2", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { return x[k] * x[k]; }); }, [](size_t d) { return std::pow(1.0 / 3, d); }, -1, 1, {1, 2, 3}});
  F.push_back({"prod sin(2 pi x)", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { return std::sin(2 * PI * x[k]); }); }, [](size_t) { return 0.0; }, 0, 1, {1, 2, 3}});
  F.push_back({"corner indicator x0,x1<0.4", [](const DataVector& x) { return x[0] < 0.4 && x[1] < 0.4 ? 1.0 : 0.0; }, [](size_t) { return 0.16; }, 0, 1, {2, 5}});
  // small, but not 0 at the center
  F.push_back({"off-centre peak", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { const double t = 7 * std::sqrt(decay(k)) * (x[k] - 0.1); return std::exp(-t * t); }); },
               [](size_t d) { return prod(d, [](size_t k) { return erfMean(7 * std::sqrt(decay(k)), 0.1); }); }, 0, 1, mid});
  // clearly not 0 at the center
  F.push_back({"genz gauss", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { const double t = 2.5 * decay(k) * (x[k] - 0.3); return std::exp(-t * t); }); },
               [](size_t d) { return prod(d, [](size_t k) { return erfMean(2.5 * decay(k), 0.3); }); }, 0, 1, all});
  F.push_back({"genz osc", [](const DataVector& x) { return std::cos(0.6 + sum(x.size(), [&](size_t k) { return 3 * decay(k) * x[k]; })); },
               [](size_t d) { const double c = 0.6 + sum(d, [](size_t k) { return 1.5 * decay(k); }); return std::cos(c) * prod(d, [](size_t k) { const double b = 1.5 * decay(k); return std::sin(b) / b; }); }, 0, 1, all});
  F.push_back({"genz cont", [](const DataVector& x) { return std::exp(-sum(x.size(), [&](size_t k) { return 2 * decay(k) * std::abs(x[k] - 0.4); })); },
               [](size_t d) { return prod(d, [](size_t k) { const double c = 2 * decay(k); return (2 - std::exp(-0.4 * c) - std::exp(-0.6 * c)) / c; }); }, 0, 1, mid});
  F.push_back({"genz product peak", [](const DataVector& x) { return prod(x.size(), [&](size_t k) { const double t = 2 * std::sqrt(decay(k)) * (x[k] - 0.4); return 1 / (1 + t * t); }); },
               [](size_t d) { return prod(d, [](size_t k) { const double c = 2 * std::sqrt(decay(k)); return (std::atan(0.6 * c) + std::atan(0.4 * c)) / c; }); }, 0, 1, mid});
  F.push_back({"rosenbrock", [](const DataVector& x) { return sum(x.size() - 1, [&](size_t k) { const double a = x[k + 1] - x[k] * x[k], b = 1 - x[k]; return 100 * a * a + b * b; }); },
               [](size_t d) { return (d - 1) * (100 * (4 / 3.0 + 16 / 5.0) + 1 + 4 / 3.0); }, -2, 2, mid});
  F.push_back({"constant 1", [](const DataVector&) { return 1.0; }, [](size_t) { return 1.0; }, 0, 1, all});
  F.push_back({"constant 0", [](const DataVector&) { return 0.0; }, [](size_t) { return 0.0; }, 0, 1, all});
  if (SHIFT != 0) for (Func& func : F) {
    func.f = [f = func.f](const DataVector& x) { return f(x) + SHIFT; };
    func.mean = [m = func.mean](size_t d) { return m(d) + SHIFT; };
  }
  return F;
}

// ---- Settings ----
struct GridKind { std::string name; NodeFamily family; LvlType offset; bool linear; };
struct CriteriaKind { std::string name; double rel, abs; size_t min; };
struct Usage { std::string name; LvlType start; int calls; };  // calls > 1: until the reason is not the budget

std::vector<GridKind> gridKinds() {
  constexpr LvlType none = std::numeric_limits<LvlType>::max();
  return {{"cc b1", ClenshawCurtisNodes(), 1, false}, {"cc b0", ClenshawCurtisNodes(), 0, false}, {"cc bnone", ClenshawCurtisNodes(), none, false},
          {"equi b1", EquidistantNodes(), 1, false}, {"cheb1 bnone", FirstTypeChebyshevNodes(), none, false}, {"cc b1 linear", ClenshawCurtisNodes(), 1, true}};
}
std::vector<CriteriaKind> criteriaKinds() {
  return {{"rel 1e-2", 1e-2, 0, 0}, {"rel 1e-4", 1e-4, 0, 0}, {"rel 1e-8", 1e-8, 0, 0}, {"abs 1e-4", 0, 1e-4, 0}, {"rel 1e-4 abs 1e-10", 1e-4, 1e-10, 0},
          {"rel 1e-4 abs 1e-10 min 1", 1e-4, 1e-10, 1}, {"budget only", 0, 0, 0}};
}
std::vector<Usage> usages() { return {{"root", 0, 1}, {"level 2", 2, 1}, {"root, 10 calls", 0, 10}}; }

struct Run {
  std::unique_ptr<CachedSourceFunc> f;
  std::unique_ptr<DimAdaptRefIndicator> gain, cost, product;
  DimAdaptRefStatistics stats, previous;
  size_t added = 0, calls = 0;
  double reference = 0;
};

uint64_t setHash(const SparseGridBase& grid) {
  uint64_t h = 0;
  const auto mis = grid.getTensorGridMIs(TGSelection::All);
  for (size_t i = 0; i < mis.size(); i++) {
    uint64_t m = 0x9e3779b97f4a7c15ULL;
    for (size_t k = 0; k < mis.nDim(); k++) m = (m ^ (mis[i][k] + 131 * k + 1)) * 0x100000001b3ULL, m ^= m >> 29;
    h += m;
  }
  return h;
}

template <typename Grid>
void refineAll(Grid& grid, Run& run, const std::string& gain, const CriteriaKind& ck, const Usage& u, bool notNested) {
  if (gain == "interp") run.gain = std::make_unique<DimAdaptRefInterpGainIndicator>(*run.f);
  else run.gain = std::make_unique<DimAdaptRefQuadGainIndicator>(*run.f);
  run.cost = std::make_unique<DimAdaptRefNewPointsIndicator>();
  run.product = std::make_unique<DimAdaptRefCompositeProductIndicator>(*run.gain, *run.cost);
  DimAdaptRefCriteria cr;
  cr.bulkThreshold = THETA; cr.relTolerance = ck.rel; cr.absTolerance = ck.abs; cr.minTensorGrids = ck.min;
  // Budget of the whole sequence; smaller where the weights of the interpolation gain are expensive (levels that are not nested)
  cr.maxEvaluations = (grid.nDim() <= 2 ? 3000 : notNested && gain == "interp" ? 4000 : 10000) / u.calls; cr.maxBulk = 16;
  do {
    run.stats = grid.refine(gain == "quad x new" ? *run.product : *run.gain, cr);
    run.added += run.stats.addedTensorGrids;
    cr.minTensorGrids = 0;  // as documented: only for the first call
  } while (++run.calls < static_cast<size_t>(u.calls) && run.stats.stopReason == DimAdaptRefStopReason::MaxEvaluations);
#ifdef NEW_LIBRARY
  run.reference = run.stats.relToleranceReference;
#else
  run.reference = run.stats.rootErrorNorm;
#endif
}

template <typename Grid>
void runCase(const Func& func, size_t d, const GridKind& gk, const std::string& gain, const CriteriaKind& ck, const Usage& u, const char* type) {
  CompleteSGGenInstr instr(u.start, d);
  instr.setDomain({func.lo, func.hi});
  instr.setNodeFamily(gk.family);
  if (gk.linear) instr.setGrowthFunction(LinearGrowth()); else instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(gk.offset);
  Grid grid(instr);
  Run run;
  const double begin = omp_get_wtime();
  run.f = std::make_unique<CachedSourceFunc>(func.f);
  refineAll(grid, run, gain, ck, u, gk.linear || gk.name == "cheb1 bnone");
  const size_t evals = run.f->statistics().inserts;
  const double volume = std::pow(func.hi - func.lo, d);
  // true error, and max |f| (times the volume for the integral) as the scale
  std::mt19937_64 gen(99);
  std::uniform_real_distribution<double> uniform(func.lo, func.hi);
  double error = 0, scale = 0;
  for (int i = 0; i < 100; i++) {
    DataVector x(d);
    for (size_t k = 0; k < d; k++) x[k] = uniform(gen);
    const double y = func.f(x);
    scale = std::max(scale, std::abs(y));
    if (gain == "interp" && i < 8) error = std::max(error, std::abs(interpolate(*run.f, x, grid) - y));
  }
  if (gain != "interp") { scale *= volume; error = std::abs(quadrature(*run.f, grid) - func.mean(d) * volume); }
  const char stop = "TNGES"[static_cast<int>(run.stats.stopReason)];
  std::printf("%s|%zu|%s|%s|%s|%s|%s|%c|%zu|%zu|%zu|%.6e|%.6e|%.6e|%.6e|%.6e|%016lx|%.1f\n", func.name.c_str(), d, gk.name.c_str(), gain.c_str(), ck.name.c_str(), u.name.c_str(), type,
              stop, run.calls, run.added, evals, run.stats.errorEstimateNorm, run.stats.rootErrorNorm, run.reference, error, scale, static_cast<unsigned long>(setHash(grid)), 1e3 * (omp_get_wtime() - begin));
}

#ifndef USAGE_PATTERNS  // usage_patterns.cpp includes this file for its functions
int main(int argc, char** argv) {  // part, number of parts, shift, theta
  const size_t part = std::stoul(argv[1]), parts = std::stoul(argv[2]);
  if (argc > 4) SHIFT = std::stod(argv[3]), THETA = std::stod(argv[4]);
  size_t n = 0;
  for (const Func& func : functions()) for (const size_t d : func.dims) for (const GridKind& gk : gridKinds()) {
    if (gk.name == "cc b0" && d > 5) continue;                       // 3^d points at the root
    if (gk.name != "cc b1" && d > 10) continue;
    for (const std::string gain : {"quad", "quad x new", "interp"}) for (const CriteriaKind& ck : criteriaKinds()) for (const Usage& u : usages()) {
      if (n++ % parts != part) continue;
      runCase<SparseGrid>(func, d, gk, gain, ck, u, "SG");
      if (gk.name == "cc b1" && u.name == "root" && d <= 10) runCase<DeltasSparseGrid>(func, d, gk, gain, ck, u, "DSG");
    }
  }
}
#endif
