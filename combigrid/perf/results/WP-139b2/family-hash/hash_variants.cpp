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

struct ParamHash { size_t operator()(const NodeLineKey& k) const noexcept { auto* p = dynamic_cast<const PowerNodes*>(&*k.nodeFamily); return NodeLineKeyHash()(k) ^ (std::hash<double>()(p ? p->p_ : 0.0) * 0x9E3779B97F4A7C15ULL); } };
template <class H> void sweep(const char* name) { for (int n : {1, 10, 100, 1000, 10000}) { std::vector<NodeFamily> f; std::unordered_map<NodeLineKey, int, H> m; for (int i = 0; i < n; i++) { f.push_back(PowerNodes(1 + i * 1e-4)); for (int l = 0; l < 5; l++) m.emplace(key(f[i], l), l); }
  std::vector<NodeLineKey> ks; for (int i = 0; i < 100; i++) ks.push_back(key(f[size_t(i) * n / 100], i % 5)); long s = 0;
  double t = med(11, std::max(1, 2000 / n), [&] { for (auto& k : ks) s += m.find(k)->second; }) / 100; std::printf("  %-26s %5d parameters cached: %.0f ns per lookup%s\n", name, n, t, s ? "" : "!"); } }
int main() { sweep<NodeLineKeyHash>("counts+interval"); sweep<TypeHash>("+ type"); sweep<ParamHash>("+ parameter"); }
