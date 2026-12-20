// WP-138: growth function as a value class: any callable; equality by value if the callable is comparable.
#include <concepts>
#include <cstdio>
#include <memory>
#include <typeinfo>
#include <utility>
using LvlType = unsigned; using GPCntType = unsigned;
class Growth {
  struct Base { virtual ~Base() = default; virtual GPCntType at(LvlType) const = 0; virtual bool equals(const Base&) const = 0; };
  template <typename F> struct Model final : Base {
    explicit Model(F f) : f(std::move(f)) {}
    GPCntType at(LvlType l) const override { return f(l); }
    bool equals(const Base& o) const override {
      if constexpr (std::equality_comparable<F>) { return typeid(o) == typeid(Model) && f == static_cast<const Model&>(o).f; }
      return this == &o;
    }
    F f;
  };
  std::shared_ptr<const Base> p_;
 public:
  template <typename F> requires(!std::same_as<std::decay_t<F>, Growth> && std::is_invocable_r_v<GPCntType, const std::decay_t<F>&, LvlType>)
  Growth(F&& f) : p_(std::make_shared<const Model<std::decay_t<F>>>(std::forward<F>(f))) {}
  GPCntType operator()(LvlType l) const { return p_->at(l); }
  bool operator==(const Growth& o) const { return p_ == o.p_ || p_->equals(*o.p_); }
};
GPCntType doubling(LvlType l) { return (2u << l) - 1; }
GPCntType linear(LvlType l) { return l + 1; }
struct LinearGrowth { GPCntType first, step; GPCntType operator()(LvlType l) const { return first + step * l; } bool operator==(const LinearGrowth&) const = default; };
int main() {
  const Growth a = doubling, b = LinearGrowth{1, 2}, c = [s = 2u](LvlType l) { return 1 + s * l; }, c2 = c;
  std::printf("%u %u %u | same function %d, other %d, equal parameters %d, other parameters %d, copy of a lambda %d, functor vs lambda %d\n", a(3), b(3), c(3),
              a == Growth(doubling), a == Growth(linear), b == Growth(LinearGrowth{1, 2}), b == Growth(LinearGrowth{1, 3}), c == c2, b == c);
}
