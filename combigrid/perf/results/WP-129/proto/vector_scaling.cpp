// WP-129 prototype (not library code): per-output scaling of the gain indicators by a wrapper on the public
// indicator interface. Prints evaluations and the relative error per output. Build and run: run.sh.
#include <atomic>
#include <cmath>
#include <cstdio>
#include <functional>
#include <random>
#include <sgpp_combigrid.hpp>
#include <span>
#include <string>
#include <vector>

using namespace sgpp::combigrid;  // NOLINT
using sgpp::base::DataVector;
using Vec = std::vector<double>;

size_t D = 6;  // argument 2

// ---- Test functions: sums of product Gaussians with known integrals ----
struct Gauss {
  double mag, centre, sharp;  // mag * exp(-sum (a_k (x_k - centre))^2), a_k = sharp / rank^2
  size_t first;               // most important dimension
  double a(size_t k) const { const double r = 1.0 + (k + D - first) % D; return sharp / (r * r); }
  // noinline: the same rounding everywhere, so a shift g(centre) gives exactly 0 there
  [[gnu::noinline]] double operator()(const DataVector& x) const {
    double s = 0;
    for (size_t k = 0; k < D; k++) { const double t = a(k) * (x[k] - centre); s += t * t; }
    return mag * std::exp(-s);
  }
  double integral() const {
    double p = mag;
    for (size_t k = 0; k < D; k++)
      p *= std::sqrt(M_PI) / (2 * a(k)) * (std::erf(a(k) * (1 - centre)) + std::erf(a(k) * centre));
    return p;
  }
};
// output = gauss(x) - shift, or (noise) round-off: values without structure of size 1e-17
struct Output {
  Gauss g;
  double shift;
  bool noise = false;
  double at(const DataVector& x) const {
    if (!noise) return g(x) - shift;
    double s = 0;
    for (size_t k = 0; k < D; k++) s = s * 31.0 + x[k];
    return 1e-17 * std::sin(1e6 * s);
  }
  double exact() const { return noise ? 0 : g.integral() - shift; }
  bool zero() const { return noise || g.mag == 0; }
};
struct Case { std::string name; std::vector<Output> outs; };

std::vector<Case> cases() {
  const auto ex = [](size_t j, double mag) { return Gauss{mag, 0.2 + 0.25 * j, 4.0, 2 * j}; };
  const DataVector mid(D, 0.5);
  std::vector<Case> c;
  c.push_back({"example (1, 1e-2, 1e-4)", {{ex(0, 1), 0}, {ex(1, 1e-2), 0}, {ex(2, 1e-4), 0}}});
  c.push_back({"equal magnitudes", {{ex(0, 1), 0}, {ex(1, 1), 0}, {ex(2, 1), 0}}});
  c.push_back({"spread 9 decades", {{ex(0, 1), 0}, {ex(1, 1e-3), 0}, {ex(2, 1e-6), 0}, {Gauss{1e-9, 0.6, 3, 3}, 0}}});
  c.push_back({"moments u, u^2, u^4 (u ~ 1e-3)",
               {{Gauss{1e-3, 0.3, 2.5, 0}, 0}, {Gauss{1e-6, 0.3, 2.5 * std::sqrt(2.0), 0}, 0}, {Gauss{1e-12, 0.3, 5.0, 0}, 0}}});
  c.push_back({"one output == 0", {{ex(0, 1), 0}, {ex(1, 1e-3), 0}, {Gauss{0, 0.5, 1, 0}, 0}}});
  c.push_back({"one output only round-off (1e-17)", {{ex(0, 1), 0}, {ex(1, 1e-3), 0}, {Gauss{0, 0.5, 1, 0}, 0, true}}});
  const Gauss z = ex(1, 1e-3), t = ex(2, 1);
  c.push_back({"small output 0 at root", {{ex(0, 1), 0}, {z, z(mid)}}});
  c.push_back({"output 1e-17 at root (round-off)", {{ex(0, 1), 0}, {t, t(mid) - 1e-17 - 1e-16}}});
  c.push_back({"integral 0, values 1e-3", {{ex(0, 1), 0}, {z, z.integral()}}});
  c.push_back({"small output peaked off-centre", {{ex(0, 1), 0}, {Gauss{1e-3, 0.05, 7.0, 3}, 0}}});
  c.push_back({"all outputs 0 at root", {{t, t(mid)}, {z, z(mid)}}});
  return c;
}

// ---- The wrapper: contributions and ranking of a gain indicator, scaled per output ----
class Scaled : public DimAdaptRefIndicator {
 public:
  Scaled(DimAdaptRefIndicator& inner, Vec scale, bool rank, bool stop)
      : inner_(inner), s_(std::move(scale)), rank_(rank), stop_(stop) {}
  size_t nErrorContributions() const override { return s_.size(); }
  void beginRefinement(const DimAdaptRefContext& c) override {
    inner_.adoptCoreAttributes(c.coreAttributes);
    inner_.beginRefinement(c);
  }
  void computeBatch(const DimAdaptRefContext& c, const DimAdaptRefBatch& b) override {
    inner_.computeBatch(c, b);
    const size_t m = s_.size();
    for (size_t p = 0; p < b.mis.size(); p++) {
      double r = 0;
      for (size_t k = 0; k < m; k++) {
        double& e = b.errorContributions[p * m + k];
        const double rel = e / s_[k];
        r = std::max(r, rel);
        if (stop_) e = rel;
      }
      if (rank_) b.rankingValues[p] = r;
    }
  }
  void markedOld(const DimAdaptRefContext& c, std::span<const size_t> mis) override { inner_.markedOld(c, mis); }
  void endRefinement(const DimAdaptRefContext& c) override { inner_.endRefinement(c); }

 private:
  DimAdaptRefIndicator& inner_;
  Vec s_;
  bool rank_, stop_;
};

// ---- Reference magnitudes ----
Vec absAt(const Case& c, const DataVector& x) {
  Vec v;
  for (const Output& o : c.outs) v.push_back(std::abs(o.at(x)));
  return v;
}
// Outputs with reference 0: judged at the scale of the largest output (1 if all are 0).
Vec withFallback(Vec s) {
  const double top = std::ranges::max(s);
  for (double& v : s) if (v == 0) v = top > 0 ? top : 1.0;
  return s;
}
Vec maxOver(const Case& c, const std::vector<DataVector>& pts) {
  Vec s(c.outs.size(), 0.0);
  for (const DataVector& x : pts) { const Vec v = absAt(c, x); for (size_t k = 0; k < s.size(); k++) s[k] = std::max(s[k], v[k]); }
  return s;
}
std::vector<DataVector> randomPoints(size_t n, unsigned seed) {
  std::mt19937_64 g(seed);
  std::uniform_real_distribution<double> u;
  std::vector<DataVector> p(n, DataVector(D));
  for (DataVector& x : p) for (size_t k = 0; k < D; k++) x[k] = u(g);
  return p;
}
Vec meanOver(const Case& c, const std::vector<DataVector>& pts) {
  Vec s(c.outs.size(), 0.0);
  for (const DataVector& x : pts) { const Vec v = absAt(c, x); for (size_t k = 0; k < s.size(); k++) s[k] += v[k] / pts.size(); }
  return s;
}
std::vector<DataVector> levelOnePoints() {  // root and its forward neighbours, CC, boundary offset 1
  std::vector<DataVector> p{DataVector(D, 0.5)};
  for (size_t k = 0; k < D; k++) for (double v : {0.0, 1.0}) { p.push_back(DataVector(D, 0.5)); p.back()[k] = v; }
  return p;
}

enum class Mode { Fixed, Pilot, Repeated, Norms, ApiRel, ApiAbs, ApiPilot };
struct Variant { std::string name; bool rank, stop; Mode mode; std::function<Vec(const Case&, bool)> scale; };

std::vector<Variant> variants() {
  const auto root = [](const Case& c, bool) { return withFallback(absAt(c, DataVector(D, 0.5))); };
  const auto lvl1 = [](const Case& c, bool) { return withFallback(maxOver(c, levelOnePoints())); };
  const auto probe = [](const Case& c, bool) {
    auto p = randomPoints(64, 7); p.push_back(DataVector(D, 0.5)); return withFallback(maxOver(c, p)); };
  const auto probeMean = [probe](const Case& c, bool interp) {
    if (interp) return probe(c, interp);
    return withFallback(meanOver(c, randomPoints(64, 7))); };
  const auto truth = [](const Case& c, bool interp) {
    if (interp) return withFallback(maxOver(c, randomPoints(2000, 99)));
    Vec s; for (const Output& o : c.outs) s.push_back(std::abs(o.exact()));
    for (double& v : s) if (v < 1e-15) v = 0;
    return withFallback(s); };
  const auto one = [](const Case& c, bool) { return Vec(c.outs.size(), 1.0); };
  return {{"today (max / max)", false, false, Mode::Fixed, one},
          {"root: stop only", false, true, Mode::Fixed, root},
          {"root: ranking only", true, false, Mode::Fixed, root},
          {"root: both", true, true, Mode::Fixed, root},
          {"level-1 max|f|: both", true, true, Mode::Fixed, lvl1},
          {"64 probes max|f|: both", true, true, Mode::Fixed, probe},
          {"64 probes mean|f| (interp: max): both", true, true, Mode::Fixed, probeMean},
          {"same by weightedMaxNorm twice, relTolerance", true, true, Mode::Norms, probeMean},
          {"64 probes max|f| by weightedMaxNorm twice, relTolerance", true, true, Mode::Norms, probe},
          {"pilot call, then 1/|Q|", true, true, Mode::Pilot, one},
          {"current |Q| (10 calls)", true, true, Mode::Repeated, one},
          {"library API, relTolerance", true, true, Mode::ApiRel, one},
          {"library API, absTolerance", true, true, Mode::ApiAbs, one},
          {"library API, magnitudes of a pilot call", true, true, Mode::ApiPilot, one},
          {"true magnitudes", true, true, Mode::Fixed, truth}};
}

struct Result { size_t evals; std::string stop; Vec err; };

Result run(const Case& c, const Variant& v, bool interp, double tol, size_t budget) {
  const size_t m = c.outs.size();
  const CachedVectorSourceFunc f([&](const DataVector& x, std::span<double> o) {
    for (size_t k = 0; k < m; k++) o[k] = c.outs[k].at(x); }, m);
  DimAdaptRefQuadGainIndicator quad(f);
  DimAdaptRefInterpGainIndicator inter(f);
  DimAdaptRefIndicator& gain = interp ? static_cast<DimAdaptRefIndicator&>(inter) : quad;
  DimAdaptRefNewPointsIndicator cost;

  CompleteSGGenInstr instr(0, D);
  instr.setDomain({0.0, 1.0});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  SparseGrid grid(instr);

  const auto refine = [&](const Vec& s, bool rank, bool stop, size_t n, double t) {
    DimAdaptRefCriteria cr;
    // Scaled contributions: "eta_k <= tol * s_k for all k" is an absolute tolerance on them.
    (stop ? cr.absTolerance : cr.relTolerance) = t;
    cr.maxEvaluations = n;
    cr.maxBulk = 16;
    cr.maxLevel = {10};
    Scaled sc(gain, s, rank, stop);
    if (interp) return grid.refine(sc, cr);
    DimAdaptRefCompositeProductIndicator profit(sc, cost);
    return grid.refine(profit, cr);
  };
  const auto magnitudes = [&] {
    if (!interp) { const DataVector q = quad.getIntegral(); Vec s; for (double x : q) s.push_back(std::abs(x)); return withFallback(s); }
    Vec s(m, 0.0);
    for (const DataVector& x : randomPoints(64, 7)) { const DataVector y = interpolate(f, x, grid); for (size_t k = 0; k < m; k++) s[k] = std::max(s[k], std::abs(y[k])); }
    return withFallback(s);
  };

  DimAdaptRefStatistics st;
  if (v.mode == Mode::ApiRel || v.mode == Mode::ApiAbs || v.mode == Mode::ApiPilot) {  // the implemented functions
    DimAdaptRefCompositeProductIndicator profit(quad, cost);
    DimAdaptRefIndicator& ranking = interp ? static_cast<DimAdaptRefIndicator&>(inter) : profit;
    DimAdaptRefCriteria cr;
    cr.maxBulk = 16;
    cr.maxLevel = {10};
    cr.maxEvaluations = budget;
    if (v.mode == Mode::ApiPilot) {
      cr.maxEvaluations = 1000;
      cr.maxEvaluations = budget - grid.refine(profit, cr).requestedPoints;
    }
    cr.outputNorm = v.mode == Mode::ApiPilot ? relativeMaxNorm(quad.getIntegral()) : relativeMaxNorm(estimateOutputMagnitudes(f, instr.getDomain()));
    (v.mode == Mode::ApiRel ? cr.relTolerance : cr.absTolerance) = tol;
    quad.setOutputNorm(cr.outputNorm);
    inter.setOutputNorm(cr.outputNorm);
    st = grid.refine(ranking, cr);
  } else if (v.mode == Mode::Norms) {  // library code only: today's workaround with probed weights
    Vec w = v.scale(c, interp);
    for (double& x : w) x = 1 / x;
    DimAdaptRefCriteria cr;
    cr.relTolerance = tol;
    cr.maxEvaluations = budget;
    cr.maxBulk = 16;
    cr.maxLevel = {10};
    cr.outputNorm = weightedMaxNorm(w);
    quad.setOutputNorm(cr.outputNorm);
    inter.setOutputNorm(cr.outputNorm);
    DimAdaptRefCompositeProductIndicator profit(quad, cost);
    st = interp ? grid.refine(inter, cr) : grid.refine(profit, cr);
  } else if (v.mode == Mode::Fixed) {
    st = refine(v.scale(c, interp), v.rank, v.stop, budget, tol);
  } else {
    refine(Vec(m, 1.0), false, false, 1000, 0.0);
    size_t left = budget;
    const int calls = v.mode == Mode::Pilot ? 1 : 10;
    for (int i = 0; i < calls; i++) {
      const size_t n = i + 1 == calls ? left : std::min<size_t>(left, size_t{1000} << i);
      st = refine(magnitudes(), true, true, n, tol);
      left -= std::min(left, st.requestedPoints);
      if (st.stopReason == DimAdaptRefStopReason::Tolerance || left == 0) break;
    }
  }

  Result r{f.statistics().inserts, st.stopReason == DimAdaptRefStopReason::Tolerance ? "tol" : "budget", {}};
  if (!interp) {
    const DataVector q = quad.getIntegral();
    for (size_t k = 0; k < m; k++) {
      const Output& o = c.outs[k];
      const double exact = o.exact(), ref = std::abs(exact) > 1e-15 ? std::abs(exact) : 1e-3;
      r.err.push_back(o.zero() ? std::abs(q[k]) : std::abs(q[k] - exact) / ref);
    }
  } else {
    Vec e(m, 0.0), top(m, 1e-300);
    for (const DataVector& x : randomPoints(200, 4242)) {
      const DataVector y = interpolate(f, x, grid);
      for (size_t k = 0; k < m; k++) {
        const double t = c.outs[k].at(x);
        e[k] = std::max(e[k], std::abs(y[k] - t)); top[k] = std::max(top[k], std::abs(t));
      }
    }
    for (size_t k = 0; k < m; k++) r.err.push_back(c.outs[k].zero() ? e[k] : e[k] / top[k]);
  }
  return r;
}

// Probe estimate / dense reference (max or mean of |f_k| over 200000 points): range over 20 seeds and all outputs.
void probeQuality() {
  std::printf("\n# Probe quality, d = %zu: estimate / reference, smallest ... largest over 20 seeds\n\n", D);
  std::printf("| case | statistic | 16 points | 64 points | 256 points |\n|---|---|---|---|---|\n");
  const auto dense = randomPoints(200000, 1234);
  for (const Case& c : cases()) for (const bool mean : {true, false}) {
    const auto est = [&](const std::vector<DataVector>& p) { return mean ? meanOver(c, p) : maxOver(c, p); };
    const Vec ref = est(dense);
    std::printf("| %s | %s |", c.name.c_str(), mean ? "mean" : "max");
    for (const size_t n : {16, 64, 256}) {
      double lo = 1e300, hi = 0;
      for (unsigned seed = 1; seed <= 20; seed++) {
        const Vec e = est(randomPoints(n, seed));
        for (size_t k = 0; k < e.size(); k++) if (ref[k] > 0) { lo = std::min(lo, e[k] / ref[k]); hi = std::max(hi, e[k] / ref[k]); }
      }
      std::printf(" %.2g ... %.2g |", lo, hi);
    }
    std::printf("\n");
  }
}

int main(int argc, char** argv) {  // quad | interp | probes, dimension
  const std::string what = argc > 1 ? argv[1] : "quad";
  D = argc > 2 ? std::stoul(argv[2]) : 6;
  if (what == "probes") { probeQuality(); return 0; }
  const bool interp = what == "interp";
  const double tol = interp ? 1e-3 : 1e-6;
  std::printf("\n# %s, d = %zu, tolerance %.0e, budget 200000 requested points\n", interp ? "Interpolation gain" : "Quadrature gain x 1/new points", D, tol);
  for (const Case& c : cases()) {
    std::printf("\n## %s\n\n| variant | evaluations | stop | relative error per output |\n|---|---|---|---|\n", c.name.c_str());
    for (const Variant& v : variants()) {
      const Result r = run(c, v, interp, tol, 200000);
      std::printf("| %s | %zu | %s |", v.name.c_str(), r.evals, r.stop.c_str());
      for (const double e : r.err) std::printf(" %.1e", e);
      std::printf(" |\n");
    }
  }
}
