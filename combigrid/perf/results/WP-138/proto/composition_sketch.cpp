// WP-138, draft 2: three small independent concepts with one shape (stateless, data as arguments), one generic
// value handle, one weight table that knows neither families nor formulas. Sketch in 1D: do custom rules, methods and
// families plug in without changes to the "library" part?
#include <algorithm>
#include <cmath>
#include <concepts>
#include <cstdio>
#include <functional>
#include <memory>
#include <span>
#include <utility>
#include <vector>
using Nodes = std::span<const double>;
using Out = std::span<double>;

// ---- library: handle ------------------------------------------------------------------------------------------------
template <typename Base>
class Shared {  // immutable polymorphic object used like a value (name open)
 public:
  template <std::derived_from<Base> T>
  Shared(T object) : object_(std::make_shared<const T>(std::move(object))) {}
  const Base* operator->() const noexcept { return object_.get(); }

 private:
  std::shared_ptr<const Base> object_;
};
// ---- library: concepts ----------------------------------------------------------------------------------------------
struct QuadRuleBase {
  virtual ~QuadRuleBase() = default;
  virtual void genWeights(Nodes nodes, bool includeBoundary, Out out) const = 0;
};
using QuadRule = Shared<QuadRuleBase>;
struct InterpolationMethodBase {
  virtual ~InterpolationMethodBase() = default;
  virtual void genWeights(Nodes nodes, bool includeBoundary, Out out) const = 0;
  virtual void basisValues(double x, Nodes nodes, Nodes weights, Out out) const = 0;
};
using InterpolationMethod = Shared<InterpolationMethodBase>;

struct BarycentricFormula : InterpolationMethodBase {  // generic weights; special nodes override genWeights only
  void genWeights(Nodes x, bool, Out w) const override {
    for (size_t i = 0; i < x.size(); i++) {
      w[i] = 1;
      for (size_t k = 0; k < x.size(); k++) if (k != i) w[i] /= x[i] - x[k];
    }
  }
  void basisValues(double pos, Nodes x, Nodes w, Out out) const override {
    double sum = 0;
    for (size_t i = 0; i < x.size(); i++) sum += out[i] = w[i] / (pos - x[i]);
    for (double& v : out) v /= sum;
  }
};
struct InterpolatoryQuadRule : QuadRuleBase {  // any nodes: Gauss points (here 3: degree <= 5) x Lagrange basis
  void genWeights(Nodes x, bool b, Out out) const override {
    const BarycentricFormula f;
    std::vector<double> w(x.size()), basis(x.size());
    f.genWeights(x, b, w);
    std::ranges::fill(out, 0.0);
    const double g = 0.5 * std::sqrt(0.6);
    for (const auto [pos, weight] : {std::pair{0.5 - g, 5. / 18}, {0.5 + 1e-9, 8. / 18}, {0.5 + g, 5. / 18}}) {
      f.basisValues(pos, x, w, basis);
      for (size_t i = 0; i < x.size(); i++) out[i] += weight * basis[i];
    }
  }
};
struct NodeFamilyBase {  // nodes + which rule / method fit them by default
  virtual ~NodeFamilyBase() = default;
  virtual void genInnerNodes(Out out) const = 0;
  virtual QuadRule getQuadRule() const { return InterpolatoryQuadRule(); }
  virtual InterpolationMethod getInterpolationMethod() const { return BarycentricFormula(); }
};
using NodeFamily = Shared<NodeFamilyBase>;
struct ChebyshevNodes : NodeFamilyBase {
  void genInnerNodes(Out o) const override {
    for (size_t i = 0; i < o.size(); i++) o[i] = 0.5 - 0.5 * std::cos(M_PI * double(i + 1) / double(o.size() + 1));
  }
};
// ---- library: operators ("one table row" each) ------------------------------------------------------------------------
std::vector<double> nodesOf(const NodeFamily& f, size_t n) { std::vector<double> x(n); f->genInnerNodes(x); return x; }
template <typename Concept>
std::vector<double> weightRow(const Concept& c, Nodes x) { std::vector<double> w(x.size()); c->genWeights(x, false, w); return w; }
double quadrature(const std::function<double(double)>& f, const NodeFamily& fam, size_t n, const QuadRule& rule) {
  const auto x = nodesOf(fam, n), w = weightRow(rule, x);
  double s = 0; for (size_t i = 0; i < n; i++) s += w[i] * f(x[i]); return s;
}
double interpolate(const std::function<double(double)>& f, double pos, const NodeFamily& fam, size_t n, const InterpolationMethod& m) {
  const auto x = nodesOf(fam, n), w = weightRow(m, x);
  std::vector<double> b(n); m->basisValues(pos, x, w, b);
  double s = 0; for (size_t i = 0; i < n; i++) s += b[i] * f(x[i]); return s;
}
// ---- user code --------------------------------------------------------------------------------------------------------
struct PowerNodes : NodeFamilyBase {  // custom family: nodes only, everything else by default
  explicit PowerNodes(double p) : p(p) {}
  void genInnerNodes(Out o) const override { for (size_t i = 0; i < o.size(); i++) o[i] = std::pow(double(i + 1) / double(o.size() + 1), p); }
  double p;
};
struct PiecewiseLinear : InterpolationMethodBase {  // custom method for any nodes; needs no weights
  void genWeights(Nodes, bool, Out) const override {}
  void basisValues(double pos, Nodes x, Nodes, Out o) const override {
    std::ranges::fill(o, 0.0);
    const size_t i = std::clamp<size_t>(std::ranges::upper_bound(x, pos) - x.begin(), 1, x.size() - 1);
    o[i] = (pos - x[i - 1]) / (x[i] - x[i - 1]); o[i - 1] = 1 - o[i];
  }
};
struct MidpointCells : QuadRuleBase {  // custom rule for any nodes: cell widths
  void genWeights(Nodes x, bool, Out o) const override {
    for (size_t i = 0; i < x.size(); i++) o[i] = (i + 1 < x.size() ? 0.5 * (x[i] + x[i + 1]) : 1) - (i ? 0.5 * (x[i - 1] + x[i]) : 0);
  }
};
int main() {
  const auto f = [](double x) { return x * x * x; };
  const NodeFamily cheb = ChebyshevNodes(), power = PowerNodes(1.5);
  for (const auto& [name, fam] : {std::pair{"chebyshev", cheb}, {"power(1.5)", power}}) {
    std::printf("%-10s  quad (0.25): default %.10f, cells %.6f | interp(0.3) (0.027): default %.10f, linear %.6f\n", name,
                quadrature(f, fam, 5, fam->getQuadRule()), quadrature(f, fam, 5, MidpointCells()),
                interpolate(f, 0.3, fam, 5, fam->getInterpolationMethod()), interpolate(f, 0.3, fam, 5, PiecewiseLinear()));
  }
}
