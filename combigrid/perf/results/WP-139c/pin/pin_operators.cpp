// WP-139c: copy with the new growth functions, compared with the output of the WP-139b2 version on the old library. WP-139b2 (from WP-139b1, + refinement; -DOLD_API: node families as pointers): results of all operators in hexadecimal, one line per (configuration, operator), to compare two library
// versions bitwise: quadrature / interpolate / interpolateLinear, SG and DSG, scalar and vector-valued, boundary level
// offsets 0 - 3 and none, all built-in node families and mixed families per dimension, unit and shifted domain.
// Public API only; has to be compiled against the headers of each version (see pin.sh, compare.py).
#include <cmath>
#include <cstdio>
#include <limits>
#include <sgpp_combigrid.hpp>
#include <span>
#include <string>
#include <vector>
using namespace sgpp::combigrid;
using sgpp::base::DataVector;
#ifdef OLD_API
using Family = NodeFamily*;
const Family CC = getClenshawCurtisNodes(), EQ = getEquidistantNodes(), C1 = getFirstTypeChebyshevNodes();
#else
using Family = NodeFamily;
const Family CC = ClenshawCurtisNodes(), EQ = EquidistantNodes(), C1 = FirstTypeChebyshevNodes();
#endif

double g(const DataVector& x, const size_t k) {
  double s = 0.3 * k, p = 1.0;
  for (size_t i = 0; i < x.size(); i++) {
    s += (0.4 + 0.1 * i) * x[i];
    p *= 1.0 + 0.2 * std::cos(1.3 * x[i] + k);
  }
  return std::exp(-s) + p;
}
double scalar(const DataVector& x) { return g(x, 0); }
void vec(const DataVector& x, const std::span<double> out) {
  for (size_t k = 0; k < out.size(); k++) out[k] = g(x, k);
}
void print(const std::string& name, const std::vector<double>& v) {
  std::printf("%s", name.c_str());
  for (const double x : v) std::printf(" %a", x);
  std::printf("\n");
}
template <typename Grid>
void run(const std::string& name, const Grid& grid, const std::vector<DataVector>& points) {
  const SourceFunc f(scalar);
  const VectorSourceFunc fv(vec, 3);
  const auto toStd = [](const DataVector& v) { return std::vector<double>(v.begin(), v.end()); };
  print(name + "/quad", {quadrature(f, grid)});
  print(name + "/quadvec", toStd(quadrature(fv, grid)));
  for (size_t p = 0; p < points.size(); p++) {
    const std::string s = "/p" + std::to_string(p);
    print(name + "/interp" + s, {interpolate(f, points[p], grid)});
    print(name + "/interpvec" + s, toStd(interpolate(fv, points[p], grid)));
    print(name + "/lin" + s, {interpolateLinear(f, points[p], grid)});
  }
}

/// Refinement with the quadrature gain indicator (scalar and 3 outputs), several calls per indicator with growing levels.
template <typename Grid>
void runRefine(const std::string& name, const SGGenInstr& settings) {
  const SourceFunc f(scalar);
  const VectorSourceFunc fv(vec, 3);
  for (const bool vector : {false, true}) {
    CompleteSGGenInstr instr(1, settings.nDim());
    static_cast<SGCoreAttributes&>(instr) = settings;
    Grid grid(instr);
    DimAdaptRefQuadGainIndicator gain = vector ? DimAdaptRefQuadGainIndicator(fv) : DimAdaptRefQuadGainIndicator(f);
    DimAdaptRefCriteria criteria;
    criteria.maxBulk = 8;
    criteria.maxLevel.assign(settings.nDim(), 10);
    for (int call = 0; call < 3; call++) {
      criteria.maxEvaluations = 500 << call;
      const auto stats = grid.refine(gain, criteria);
      const DataVector q = gain.getIntegral();
      std::vector<double> v(q.begin(), q.end());
      v.push_back(static_cast<double>(stats.requestedPoints));
      v.push_back(static_cast<double>(grid.getCTCoeffMIClosure().size()));
      double hash = 0;
      for (size_t i = 0; i < grid.getCTCoeffMIClosure().size(); i++) {
        for (const LvlType l : grid.getCTCoeffMIClosure().getMI(i)) hash = std::fmod(hash * 31 + l, 1e15);
      }
      v.push_back(hash);
      print(name + (vector ? "/refinevec" : "/refine") + "/c" + std::to_string(call), v);
    }
  }
}

/// Argument: name of the node configuration (default: all).
int main(int argc, char** argv) {
  const Family cc = CC, eq = EQ, c1 = C1;
  struct Nodes { const char* name; std::vector<Family> families; };
  const std::vector<Nodes> all = {{"cc", {cc}}, {"equi", {eq}}, {"cheb1", {c1}}, {"cc+equi", {cc, eq}},
                                  {"cc+cheb1+equi", {cc, c1, eq}}};
  for (const Nodes& nodes : all) {
    if (argc > 1 && std::string(argv[1]) != nodes.name) continue;
    for (const auto& [d, L] : std::vector<std::pair<size_t, LvlType>>{{1, 0}, {1, 4}, {1, 9}, {2, 5}, {3, 4}, {5, 3}, {10, 2}}) {
      if (L == 9 && std::string(nodes.name).find("equi") != std::string::npos) continue;  // unstable interpolation
      for (const int offset : {0, 1, 2, 3, -1}) {
        for (const bool linearGrowth : {false, true}) {
          for (const bool unit : {true, false}) {
            CompleteSGGenInstr instr(L, d);
            std::vector<Family> families;
            for (size_t i = 0; i < d; i++) families.push_back(nodes.families[i % nodes.families.size()]);
            instr.setNodeFamilies(families);
            instr.setGrowthFunction(linearGrowth ? GrowthFunction(LinearGrowth()) : GrowthFunction(DoublingGrowth()));
            instr.setBoundaryLevelOffset(offset < 0 ? std::numeric_limits<LvlType>::max() : offset);
            if (!unit) instr.setDomain({-0.7, 1.9});
            std::vector<DataVector> points;
            for (const double t : {0.137, 0.5, 0.0, 1.0}) {
              DataVector p(d);
              for (size_t i = 0; i < d; i++) {
                const double u = (t == 0.0 || t == 1.0) ? t : std::fmod(t + 0.29 * i, 1.0);
                p[i] = unit ? u : -0.7 + 2.6 * u;
              }
              points.push_back(p);
            }
            const std::string name = std::string(nodes.name) + "/d" + std::to_string(d) + "/L" + std::to_string(L) +
                                     "/b" + (offset < 0 ? "none" : std::to_string(offset)) +
                                     (linearGrowth ? "/linear" : "/doubling") + (unit ? "/unit" : "/shifted");
            run("sg/" + name, SparseGrid(instr), points);
            bool nested = !linearGrowth;
            for (const Family& f : families) nested = nested && !(f == c1);
            if (nested) run("dsg/" + name, DeltasSparseGrid(instr), points);
            if (!linearGrowth && (L == 5 || L == 3)) {  // d = 2 and d = 5
              runRefine<SparseGrid>("sg/" + name, instr);
              if (nested) runRefine<DeltasSparseGrid>("dsg/" + name, instr);
            }
          }
        }
      }
    }
  }
}
