#pragma once
#include <concepts>
#include <memory>
#include <optional>
#include <utility>
#include <vector>
namespace cg {
template <typename Base> class Shared { public:
  template <std::derived_from<Base> T> Shared(T o) : o_(std::make_shared<const T>(std::move(o))) {}
  const Base* operator->() const noexcept { return o_.get(); }
  bool operator==(const Shared& r) const { return o_ == r.o_ || o_->equals(*r.o_); }
 private: std::shared_ptr<const Base> o_; };
class QuadRuleBase { public: virtual ~QuadRuleBase() = default; virtual double w() const = 0; };
using QuadRule = Shared<QuadRuleBase>;
struct QuadratureOptions { bool keep = false; std::optional<QuadRule> rule; };
class NodeFamilyBase { public: virtual ~NodeFamilyBase() = default; virtual double mid() const = 0;
  virtual bool equals(const NodeFamilyBase& o) const { return this == &o; } };
using NodeFamily = Shared<NodeFamilyBase>;
class CCNodes : public NodeFamilyBase { public: double mid() const override { return 0.25; }
  bool equals(const NodeFamilyBase& o) const override { return dynamic_cast<const CCNodes*>(&o) != nullptr; } };
class EquiNodes : public NodeFamilyBase { public: double mid() const override { return 0.5; } };
}
