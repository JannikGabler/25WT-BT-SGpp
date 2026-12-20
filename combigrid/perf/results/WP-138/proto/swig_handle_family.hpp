#pragma once
#include <concepts>
#include <memory>
#include <utility>
#include <vector>
namespace cg {
class NodeFamilyBase { public: virtual ~NodeFamilyBase() = default; virtual double mid() const = 0;
  virtual bool equals(const NodeFamilyBase& o) const { return this == &o; } };
class CCNodes : public NodeFamilyBase { public: double mid() const override { return 0.25; }
  bool equals(const NodeFamilyBase& o) const override { return dynamic_cast<const CCNodes*>(&o) != nullptr; } };
class EquiNodes : public NodeFamilyBase { public: double mid() const override { return 0.5; } };
class NodeFamily { public:
  template <std::derived_from<NodeFamilyBase> F> NodeFamily(F family) : f_(std::make_shared<const F>(std::move(family))) {}
  const NodeFamilyBase* operator->() const noexcept { return f_.get(); }
  bool operator==(const NodeFamily& o) const { return f_ == o.f_ || f_->equals(*o.f_); }
 private: std::shared_ptr<const NodeFamilyBase> f_; };
}
