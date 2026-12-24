// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file growth_test_tools.hpp
 * @brief Custom growth functions for the tests.
 */
#pragma once

#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace growth_test_tools {

/// A growth given by a plain function: a custom growth whose parameter is the function.
class FuncGrowth : public sgpp::combigrid::GrowthFunctionBase {
 public:
  using Func = sgpp::combigrid::GPCntType (*)(sgpp::combigrid::LvlType);

  explicit FuncGrowth(const Func func) : func_(func) {}

  sgpp::combigrid::GPCntType nInnerNodes(const sgpp::combigrid::LvlType lvl) const override {
    return func_(lvl);
  }

  bool operator==(const sgpp::combigrid::GrowthFunctionBase& other) const override {
    const auto* const growth = dynamic_cast<const FuncGrowth*>(&other);
    return growth != nullptr && func_ == growth->func_;
  }

 private:
  Func func_;
};

}  // namespace growth_test_tools
