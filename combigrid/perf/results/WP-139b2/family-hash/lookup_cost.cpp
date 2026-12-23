#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <typeinfo>
#include <unordered_map>
#include <vector>
#include <sgpp_combigrid.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>
#include <sgpp/combigrid/node_cache/node_line_key_hash.hpp>
using namespace sgpp::combigrid;
using Clk = std::chrono::steady_clock;
class PowerNodes : public EquidistantNodes {
 public:
  explicit PowerNodes(double p) : p_(p) {}
  using EquidistantNodes::genNodesWithoutBoundary;
  void genNodesWithoutBoundary(GPCntType n, std::span<double> out) const override { for (GPCntType i = 0; i < n; i++) out[i] = std::pow((i + 1.0) / (n + 1.0), p_); }
  double p_;
};
struct TypeHash { size_t operator()(const NodeLineKey& k) const noexcept { return NodeLineKeyHash()(k) ^ (typeid(*k.nodeFamily).hash_code() * 0x9E3779B97F4A7C15ULL); } };
template <class F> double med(int reps, int inner, F f) { std::vector<double> t; for (int r = 0; r < reps; r++) { auto a = Clk::now(); for (int i = 0; i < inner; i++) f(); t.push_back(std::chrono::duration<double, std::nano>(Clk::now() - a).count() / inner); } std::nth_element(t.begin(), t.begin() + reps / 2, t.end()); return t[reps / 2]; }
NodeLineKey key(const NodeFamily& f, int l) { return {f, GPCntType((2u << l) - 1), 0, {0.0, 1.0}}; }
template <class H> void raw(const char* name) {
  const std::vector<NodeFamily> fams{EquidistantNodes(), FirstTypeChebyshevNodes(), ClenshawCurtisNodes()};
  for (int n = 1; n <= 3; n++) { std::unordered_map<NodeLineKey, int, H> m; for (int f = 0; f < n; f++) for (int l = 0; l < 12; l++) m.emplace(key(fams[f], l), l);
    const NodeFamily other = EquidistantNodes(); std::vector<NodeLineKey> ks; for (int l = 0; l < 12; l++) ks.push_back(key(other, l));
    long s = 0; double t = med(201, 2000, [&] { for (auto& k : ks) s += m.find(k)->second; }) / 12; std::printf("  %-22s %d built-in families cached: %.1f ns per lookup%s\n", name, n, t, s ? "" : "!"); } }
int main() {
  std::puts("bare map lookups (first-inserted family, other handle):"); raw<NodeLineKeyHash>("counts+interval"); raw<TypeHash>("+ type of the family");
  std::puts("SparseGrid construction d5 L4 cc, warm global cache:");
  CompleteSGGenInstr cc(4, 5); cc.setNodeFamily(ClenshawCurtisNodes());
  for (int n = 1; n <= 3; n++) { clearGlobalCaches(); { SparseGrid g(cc); }
    if (n > 1) { CompleteSGGenInstr e(4, 5); e.setNodeFamily(EquidistantNodes()); SparseGrid g(e); }
    if (n > 2) { CompleteSGGenInstr e(4, 5); e.setNodeFamily(FirstTypeChebyshevNodes()); SparseGrid g(e); }
    std::printf("  %d families cached: %.2f us\n", n, med(201, 100, [&] { SparseGrid g(cc); }) / 1000); }
  std::puts("a new PowerNodes object per grid, d5 L4 (each leaves its lines in the global cache):");
  clearGlobalCaches(); int made = 0; size_t mk = 0;
  for (int target : {1, 10, 100, 1000, 10000, 30000}) {
    for (; made < target; made++) { CompleteSGGenInstr p(4, 5); p.setNodeFamily(PowerNodes(1.0 + made * 1e-4)); SparseGrid g(p); }
    std::vector<double> t; for (int r = 0; r < 51; r++, made++) { CompleteSGGenInstr p(4, 5); p.setNodeFamily(PowerNodes(3.0 + made * 1e-4)); auto a = Clk::now(); { SparseGrid g(p); } t.push_back(std::chrono::duration<double, std::micro>(Clk::now() - a).count()); }
    std::nth_element(t.begin(), t.begin() + 25, t.end()); mk = getGlobalNodeCache().memoryBytes();
    std::printf("  %5d earlier families: %.1f us per grid, cache %zu lines, %.2f MiB\n", target, t[25], getGlobalNodeCache().nLines(), mk / 1048576.0); }
  std::vector<double> t; for (int r = 0; r < 51; r++) { clearGlobalCaches(); CompleteSGGenInstr p(4, 5); p.setNodeFamily(PowerNodes(3.0)); auto a = Clk::now(); { SparseGrid g(p); } t.push_back(std::chrono::duration<double, std::micro>(Clk::now() - a).count()); }
  std::nth_element(t.begin(), t.begin() + 25, t.end()); std::printf("  cache cleared before each grid: %.1f us\n", t[25]);
}
