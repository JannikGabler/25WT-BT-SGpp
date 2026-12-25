// WP-144 prototype (not library code): stopping rules for f = 0 at the root, emulated with the public API.
//  - "tolerance counts only once the root is refined" == minTensorGrids >= 1 while the grid is only the root;
//  - another reference R of relTolerance == absTolerance = max(abs, rel * R).
// Prints, per case and rule: evaluations (distinct points) / worst relative error / stop reason. Build and run: run.sh.
#include <algorithm>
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

size_t D = 6, CASE = 0;
bool INTERP = false;
constexpr size_t BUDGET = 200000;

// ---- Test functions ----
// mag * prod_k exp(-(a_k (x_k - centre))^2) * (x_k - 1/2 for k < odd), a_k = sharp / rank^2; minus shift
struct Output {
  double mag, centre, sharp;
  size_t first = 0, odd = 0;
  double shift = 0;
  double a(size_t k) const { const double r = 1.0 + (k + D - first) % D; return sharp / (r * r); }
  double factor(size_t k, double x) const {
    const double t = a(k) * (x - centre);
    return std::exp(-t * t) * (k < odd ? x - 0.5 : 1.0);
  }
  [[gnu::noinline]] double raw(const DataVector& x) const {
    double p = mag;
    for (size_t k = 0; k < D; k++) p *= factor(k, x[k]);
    return p;
  }
  double at(const DataVector& x) const { return raw(x) - shift; }
  double exact() const {  // 1D composite Simpson per factor
    double p = mag;
    for (size_t k = 0; k < D; k++) {
      const size_t n = 4000;
      double s = factor(k, 0) + factor(k, 1);
      for (size_t i = 1; i < n; i++) s += (i % 2 ? 4 : 2) * factor(k, static_cast<double>(i) / n);
      p *= s / (3.0 * n);
    }
    return p - shift;
  }
};
struct Case { std::string name; std::vector<Output> outs; };

std::vector<Case> cases() {
  const DataVector mid(D, 0.5);
  const auto shifted = [&](Output o, double extra) { o.shift = o.raw(mid) + extra; return o; };
  const Output g{1, 0.3, 2.5}, h{1e-3, 0.7, 3.0, 2}, zero{0, 0.5, 1};
  Output constant = zero;
  constant.shift = -1;
  return {{"f nonzero at root", {g}},
          {"**f = 0 at root**", {shifted(g, 0)}},
          {"**2 outputs, both 0 at root**", {shifted(g, 0), shifted(h, 0)}},
          {"2 outputs, one 0 at root", {g, shifted(h, 0)}},
          {"f = 1e-16 at root (round-off)", {shifted(g, 1e-16)}},
          {"f also 0 at the first neighbours", {Output{1, 0.3, 2.5, 0, 2}}},
          {"f small at root (off-centre peak)", {Output{1, 0.02, 7.0}}},
          {"f == 0", {zero}},
          {"f == 1", {constant}}};
}

// ---- Rules ----
enum class Delay { None, MinDefault, Refined, RefinedIfZero };
enum class Ref { Root, SumIfZero, MaxIfZero, SumIfRoundOff, Larger };
struct Rule { std::string name; Delay delay; Ref ref; };
const std::vector<Rule> RULES = {{"today", Delay::None, Ref::Root},
                                 {"(a) root refined", Delay::Refined, Ref::Root},
                                 {"(b) minTensorGrids = 1", Delay::MinDefault, Ref::Root},
                                 {"(c) if root = 0", Delay::RefinedIfZero, Ref::Root},
                                 {"(c + d1) first estimate if root = 0", Delay::RefinedIfZero, Ref::SumIfZero},
                                 {"(a + d1)", Delay::Refined, Ref::SumIfZero},
                                 {"(a + d2) largest neighbour if root = 0", Delay::Refined, Ref::MaxIfZero},
                                 {"(a + d3) d1 also if round-off", Delay::Refined, Ref::SumIfRoundOff},
                                 {"(a + d4) max(root, first estimate)", Delay::Refined, Ref::Larger}};

CompleteSGGenInstr instruction(LvlType lvl) {
  CompleteSGGenInstr instr(lvl, D);
  instr.setDomain({0.0, 1.0});
  instr.setNodeFamily(ClenshawCurtisNodes());
  instr.setGrowthFunction(DoublingGrowth());
  instr.setBoundaryLevelOffset(1);
  return instr;
}

struct Outcome { size_t evals = 0, added = 0; double err = 0; char stop = '?'; };

class Problem {
 public:
  explicit Problem(const Case& c)
      : c_(c), f_([this](const DataVector& x, std::span<double> o) {
          for (size_t k = 0; k < o.size(); k++) o[k] = c_.outs[k].at(x); }, c.outs.size()),
        quad_(f_), interp_(f_), profit_(quad_, cost_) {}

  // The rule, built from calls of the library.
  template <typename Grid>
  DimAdaptRefStatistics refine(Grid& grid, const Rule& rule, DimAdaptRefCriteria cr) {
    DimAdaptRefCriteria one;  // refines only the root of a root grid
    one.absTolerance = std::numeric_limits<double>::infinity();
    one.minTensorGrids = 1;
    one.outputNorm = cr.outputNorm;
    SparseGrid rootGrid(instruction(0));
    Problem helper(c_);  // its evaluations are not counted: an engine has these values from its own first round
    const auto first = rootGrid.refine(helper.ind(), one);
    const double root = first.rootErrorNorm, sum = first.errorEstimateNorm;

    const bool onlyRoot = grid.nTG(TGSelection::All) == 1;
    if (rule.delay == Delay::MinDefault || (onlyRoot && (rule.delay == Delay::Refined || (rule.delay == Delay::RefinedIfZero && root == 0))))
      cr.minTensorGrids = std::max<size_t>(cr.minTensorGrids, 1);
    double ref = root;
    if (rule.ref == Ref::SumIfZero && root == 0) ref = sum;
    if (rule.ref == Ref::MaxIfZero && root == 0) ref = sum == 0 ? 0 : first.maxRankingValue / costOfNeighbour();
    if (rule.ref == Ref::SumIfRoundOff && root <= 1e-14 * sum) ref = sum;
    if (rule.ref == Ref::Larger) ref = std::max(root, sum);
    if (rule.ref != Ref::Root && cr.relTolerance > 0) {
      cr.absTolerance = std::max(cr.absTolerance, cr.relTolerance * ref);
      if (cr.absTolerance > 0) cr.relTolerance = 0;
    }
    return grid.refine(ind(), cr);
  }

  DimAdaptRefIndicator& ind() { return INTERP ? static_cast<DimAdaptRefIndicator&>(interp_) : profit_; }
  size_t evals() const { return f_.statistics().inserts; }
  const CachedVectorSourceFunc& f() const { return f_; }

  template <typename Grid>
  double error(const Grid& grid) const {
    double worst = 0;
    const size_t m = c_.outs.size();
    if (!INTERP) {
      const DataVector q = quadrature(f_, grid);
      for (size_t k = 0; k < m; k++) {
        const double e = c_.outs[k].exact();
        worst = std::max(worst, std::abs(q[k] - e) / (std::abs(e) > 0 ? std::abs(e) : 1.0));
      }
      return worst;
    }
    std::mt19937_64 gen(4242);
    std::uniform_real_distribution<double> u;
    Vec e(m, 0.0), top(m, 1e-300);
    for (int i = 0; i < 25; i++) {
      DataVector x(D);
      for (size_t k = 0; k < D; k++) x[k] = u(gen);
      const DataVector y = interpolate(f_, x, grid);
      for (size_t k = 0; k < m; k++) {
        const double t = c_.outs[k].at(x);
        e[k] = std::max(e[k], std::abs(y[k] - t)); top[k] = std::max(top[k], std::abs(t));
      }
    }
    for (size_t k = 0; k < m; k++) worst = std::max(worst, top[k] > 1e-300 ? e[k] / top[k] : e[k]);
    return worst;
  }

 private:
  // The composite ranks by gain / new points: 4 new points per first neighbour (CC, offset 1, doubling growth).
  double costOfNeighbour() const { return INTERP ? 1.0 : 0.25; }
  Case c_;
  CachedVectorSourceFunc f_;
  DimAdaptRefQuadGainIndicator quad_;
  DimAdaptRefInterpGainIndicator interp_;
  DimAdaptRefNewPointsIndicator cost_;
  DimAdaptRefCompositeProductIndicator profit_;
};

char letter(DimAdaptRefStopReason r) {
  return r == DimAdaptRefStopReason::Tolerance ? 't' : r == DimAdaptRefStopReason::NoCandidates ? 'n' : 'b';
}

DimAdaptRefCriteria criteria(double rel, double abs, size_t budget = BUDGET) {
  DimAdaptRefCriteria cr;
  cr.relTolerance = rel;
  cr.absTolerance = abs;
  cr.maxEvaluations = budget;
  cr.maxBulk = 16;
  cr.maxLevel = {10};
  return cr;
}

std::string cell(const Outcome& o) {
  char buffer[64];
  std::snprintf(buffer, sizeof buffer, "%zu / %.0e %c", o.evals, o.err, o.stop);
  return buffer;
}

template <typename Grid>
void table(const std::string& title, LvlType start, const std::function<DimAdaptRefCriteria(const Case&)>& make, int calls = 1) {
  if (CASE == 0) {
    std::printf("\n### %s\n\n| case |", title.c_str());
    for (const Rule& r : RULES) std::printf(" %s |", r.name.c_str());
    std::printf("\n|---|"); for (size_t i = 0; i < RULES.size(); i++) std::printf("---|");
    std::printf("\n");
  }
  {
    const Case c = cases().at(CASE);
    std::printf("| %s |", c.name.c_str());
    for (const Rule& rule : RULES) {
      Problem p(c);
      Grid grid(instruction(start));
      std::string text;
      for (int i = 0; i < calls; i++) {
        const auto s = p.refine(grid, rule, make(c));
        const Outcome o{p.evals(), s.addedTensorGrids, p.error(grid), letter(s.stopReason)};
        text += (i ? " → +" + std::to_string(o.added) + " TG, " : "") + cell(o);
      }
      std::printf(" %s |", text.c_str());
      std::fflush(stdout);
    }
    std::printf("\n");
  }
}

// The user's way today: absTolerance = tol * magnitude (64 points), root skipped by minTensorGrids.
void userWay(double tol) {
  if (CASE == 0) std::printf("\n### %s, d = %zu. Today, by the user: absTolerance = tol x estimateOutputMagnitudes, minTensorGrids = 1; start: root\n\n| case | result |\n|---|---|\n", INTERP ? "interpolation gain" : "quadrature gain x 1/new points", D);
  {
    const Case c = cases().at(CASE);
    Problem p(c);
    SparseGrid grid(instruction(0));
    const Vec mags = estimateOutputMagnitudes(p.f(), instruction(0).getDomain());
    DimAdaptRefCriteria cr = criteria(0, tol * std::ranges::max(mags));
    cr.minTensorGrids = 1;
    const auto s = grid.refine(p.ind(), cr);
    std::printf("| %s | %s |\n", c.name.c_str(), cell({p.evals(), s.addedTensorGrids, p.error(grid), letter(s.stopReason)}).c_str());
  }
}

// Only relTolerance, no budget: does the call end? (stopped after 5 s)
void noBudget(double tol) {
  if (CASE == 0) std::printf("\n### %s, d = %zu. Only relTolerance %.0e, no budget, stopped after 5 s; start: root\n\n| case | today | (a), (b), (c) | (a + d1) |\n|---|---|---|---|\n", INTERP ? "interpolation gain" : "quadrature gain x 1/new points", D, tol);
  const Case c = cases().at(CASE);
  std::printf("| %s |", c.name.c_str());
  for (const size_t i : {0, 1, 5}) {
    Problem p(c);
    SparseGrid grid(instruction(0));
    DimAdaptRefCriteria cr;
    cr.relTolerance = tol;
    cr.maxSeconds = 5;
    cr.maxBulk = 16;
    const auto s = p.refine(grid, RULES[i], cr);
    std::printf(" %zu evaluations, %s |", p.evals(), s.stopReason == DimAdaptRefStopReason::Tolerance ? "tolerance" : "**still running after 5 s**");
  }
  std::printf("\n");
}

int main(int argc, char** argv) {  // quad | interp, dimension, table, case
  INTERP = std::string(argv[1]) == "interp";
  D = std::stoul(argv[2]);
  const std::string what = argc > 3 ? argv[3] : "rel";
  CASE = argc > 4 ? std::stoul(argv[4]) : 0;
  const double tol = INTERP ? 1e-3 : 1e-6;
  const std::string head = std::string(INTERP ? "interpolation gain" : "quadrature gain x 1/new points") + ", d = " + argv[2] + ", ";
  char t[32]; std::snprintf(t, sizeof t, "%.0e", tol);
  const auto rel = [=](const Case&) { return criteria(tol, 0); };
  if (what == "rel") table<SparseGrid>(head + "relTolerance " + t + ", start: root", 0, rel);
  if (what == "abs") table<SparseGrid>(head + "absTolerance " + t + ", start: root", 0, [=](const Case&) { return criteria(0, tol); });
  if (what == "big") table<SparseGrid>(head + "absTolerance 10 (larger than the root's contribution), start: root", 0, [=](const Case&) { return criteria(0, 10); });
  if (what == "l2") table<SparseGrid>(head + "relTolerance " + t + ", start: complete grid of level 2", 2, rel);
  if (what == "twice") table<SparseGrid>(head + "relTolerance " + t + ", start: root, the same call twice", 0, rel, 2);
  if (what == "small") table<SparseGrid>(head + "relTolerance " + t + ", maxEvaluations 5 d - 1 (below the root's candidates)", 0, [=](const Case&) { return criteria(tol, 0, 5 * D - 1); });
  if (what == "dsg") table<DeltasSparseGrid>(head + "relTolerance " + t + ", start: root, DeltasSparseGrid", 0, rel);
  if (what == "user") userWay(tol);
  if (what == "nobudget") noBudget(tol);
}
