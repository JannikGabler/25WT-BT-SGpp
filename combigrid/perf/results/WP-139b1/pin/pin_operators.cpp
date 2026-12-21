// WP-139b1: results of all operators in hexadecimal, one line per (configuration, operator), to compare two library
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

int main() {
  NodeFamily* const cc = getClenshawCurtisNodes();
  NodeFamily* const eq = getEquidistantNodes();
  NodeFamily* const c1 = getFirstTypeChebyshevNodes();
  struct Nodes { const char* name; std::vector<NodeFamily*> families; };
  const std::vector<Nodes> all = {{"cc", {cc}}, {"equi", {eq}}, {"cheb1", {c1}}, {"cc+equi", {cc, eq}},
                                  {"cc+cheb1+equi", {cc, c1, eq}}};
  for (const Nodes& nodes : all) {
    for (const auto& [d, L] : std::vector<std::pair<size_t, LvlType>>{{1, 0}, {1, 4}, {1, 9}, {2, 5}, {3, 4}, {5, 3}, {10, 2}}) {
      if (L == 9 && std::string(nodes.name).find("equi") != std::string::npos) continue;  // unstable interpolation
      for (const int offset : {0, 1, 2, 3, -1}) {
        for (const bool linearGrowth : {false, true}) {
          for (const bool unit : {true, false}) {
            CompleteSGGenInstr instr(L, d);
            std::vector<NodeFamily*> families(d);
            for (size_t i = 0; i < d; i++) families[i] = nodes.families[i % nodes.families.size()];
            instr.setNodeFamilies(families);
            instr.setLvl2GPCntFunc(linearGrowth ? linearLvl2GPCntFunction : doublingLvl2GPCntFunction);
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
            for (const NodeFamily* f : families) nested = nested && !(f == c1);
            if (nested) run("dsg/" + name, DeltasSparseGrid(instr), points);
          }
        }
      }
    }
  }
}
