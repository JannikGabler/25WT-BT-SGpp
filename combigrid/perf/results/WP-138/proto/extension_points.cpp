// WP-138: two extension points. (1) Weight caching added later as a decorator of a rule, on the existing misc::SharedCache, with
// no change to table or operators. (2) A growth function value class: function pointers, lambdas and functors with parameters.
#include <atomic>
#include <chrono>
#include <concepts>
#include <cstdio>
#include <functional>
#include <memory>
#include <sgpp/combigrid/miscellaneous/shared_cache/shared_cache.hpp>
#include <sgpp_combigrid.hpp>
#include <span>
#include <thread>
#include <utility>
#include <vector>
using namespace sgpp::combigrid;
template <typename Base> class Shared {
 public:
  template <std::derived_from<Base> T> Shared(T o) : o_(std::make_shared<const T>(std::move(o))) {}
  const Base* operator->() const noexcept { return o_.get(); }
  bool operator==(const Shared& r) const { return o_ == r.o_ || o_->equals(*r.o_); }
 private:
  std::shared_ptr<const Base> o_;
};
struct FamilyBase { virtual ~FamilyBase() = default; virtual bool equals(const FamilyBase& o) const { return this == &o; } };
using Family = Shared<FamilyBase>;
struct Equi : FamilyBase { bool equals(const FamilyBase& o) const override { return typeid(o) == typeid(Equi); } };

struct NodeSet {  // identifiable: family (kept alive), counts, boundary. nodes() left out here
  Family family; GPCntType nInner; bool boundary;
  size_t size() const { return nInner + (boundary ? 2 : 0); }
  bool operator==(const NodeSet&) const = default;
};
struct RuleBase { virtual ~RuleBase() = default; virtual void genWeights(const NodeSet&, std::span<double>) const = 0; };
using Rule = Shared<RuleBase>;

// ---- (1) added later: a rule that caches the weights of another rule -------------------------------------------------
struct SetHash { size_t operator()(const NodeSet& s) const noexcept { return (size_t{s.nInner} * 2 + s.boundary) * 0x9E3779B97F4A7C15ull; } };
struct KeepAll {
  static constexpr size_t MIN_COST_FOR_CONCURRENCY = SIZE_MAX;
  static size_t cost(const NodeSet& s) noexcept { return s.size(); }
  static size_t valueBytes(const NodeSet& s) noexcept { return s.size() * 8; }
  bool isRetained(const NodeSet&) const { return true; }
};
class CachedRule : public RuleBase {
 public:
  explicit CachedRule(Rule rule) : rule_(std::move(rule)), cache_(std::make_shared<Cache>(KeepAll{})) {}
  void genWeights(const NodeSet& set, std::span<double> out) const override {
    const auto item = cache_->getOrGenerate(std::span(&set, 1), [&](const NodeSet& s, size_t) {
      std::vector<double> w(s.size()); rule_->genWeights(s, w); return w; })[0];
    std::ranges::copy(item->value, out.begin());
  }
 private:
  using Cache = misc::SharedCache<NodeSet, std::vector<double>, SetHash, KeepAll>;
  Rule rule_;
  std::shared_ptr<Cache> cache_;
};
std::atomic<int> nComputed = 0;
struct ExpensiveRule : RuleBase {
  void genWeights(const NodeSet&, std::span<double> out) const override {
    nComputed++; std::this_thread::sleep_for(std::chrono::milliseconds(50)); std::ranges::fill(out, 1.0 / double(out.size())); }
};
// ---- (2) growth functions ---------------------------------------------------------------------------------------------
class Growth {
 public:
  using Pointer = GPCntType (*)(LvlType);
  template <typename F> requires(!std::same_as<std::remove_cvref_t<F>, Growth> && std::is_invocable_r_v<GPCntType, const std::decay_t<F>&, LvlType>)
  Growth(F&& f) : func_(std::make_shared<const std::function<GPCntType(LvlType)>>(std::forward<F>(f))) {}
  GPCntType operator()(LvlType l) const { return (*func_)(l); }
  bool operator==(const Growth& o) const {  // same object, or the same plain function
    if (func_ == o.func_) return true;
    const Pointer *a = func_->target<Pointer>(), *b = o.func_->target<Pointer>();
    return a && b && *a == *b;
  }
 private:
  std::shared_ptr<const std::function<GPCntType(LvlType)>> func_;
};
double ns(const auto& f) {
  const auto t0 = std::chrono::steady_clock::now(); unsigned s = 0;
  for (int i = 0; i < 20000000; i++) { LvlType l = i & 15; asm volatile("" : "+r"(l)); s += f(l); }
  asm volatile("" : : "r"(s));
  return std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t0).count() / 2e7;
}
int main() {
  const Rule plain = ExpensiveRule(), cached = CachedRule(ExpensiveRule());
  for (const auto& [name, rule] : {std::pair<const char*, const Rule&>{"plain", plain}, {"cached", cached}}) {
    nComputed = 0;
#pragma omp parallel for num_threads(8)
    for (int grid = 0; grid < 8; grid++) {  // 8 "grids" at once, each with its own Equi() object, 3 node sets
      for (const GPCntType n : {1u, 3u, 7u}) { const NodeSet s{Equi(), n, true}; std::vector<double> w(s.size()); rule->genWeights(s, w); }
    }
    std::printf("%-7s weights computed %d times for 8 x 3 requests\n", name, nComputed.load());
  }
  const Growth doubling = doublingLvl2GPCntFunction, again = doublingLvl2GPCntFunction, linear = linearLvl2GPCntFunction;
  const auto linearGrowth = [](GPCntType first, GPCntType step) { return Growth([=](LvlType l) { return first + step * l; }); };
  const Growth odd = linearGrowth(1, 2), copy = odd;
  std::printf("growth: doubling(3)=%u odd(3)=%u | equal: same function %d, other %d, copy of lambda %d, new lambda %d\n", doubling(3), odd(3),
              doubling == again, doubling == linear, odd == copy, odd == linearGrowth(1, 2));
  volatile Growth::Pointer p = linearLvl2GPCntFunction;
  std::printf("call: pointer %.1f ns, value class %.1f ns\n", ns([&](LvlType l) { return p(l); }), ns([&](LvlType l) { return linear(l); }));
}
