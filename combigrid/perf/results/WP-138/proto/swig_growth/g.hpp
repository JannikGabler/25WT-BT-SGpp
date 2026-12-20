#pragma once
#include <concepts>
#include <memory>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>
namespace cg {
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
inline GPCntType doublingLvl2GPCntFunction(LvlType l) { return (2u << l) - 1; }
inline GPCntType linearLvl2GPCntFunction(LvlType l) { return l + 1; }
class Instr { public: void setLvl2GPCntFunc(const Growth& g) { g_.assign(2, g); }
  void setLvl2GPCntFuncs(const std::vector<Growth>& g) { g_ = g; }
  const std::vector<Growth>& getLvl2GPCntFuncs() const { return g_; }
  const Growth& getLvl2GPCntFuncForDim(size_t d) const { return g_[d]; }
 private: std::vector<Growth> g_ = std::vector<Growth>(2, Growth(doublingLvl2GPCntFunction)); };
}
