// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <functional>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <utility>

namespace sgpp {
namespace combigrid {

SourceFunc::SourceFunc(std::function<double(const base::DataVector&)> func)
    : func(std::move(func)) {}

double SourceFunc::evaluate(const base::DataVector& point) const { return func(point); }

// Intentionally empty
void SourceFunc::finishOperatorCall() const {}

}  // namespace combigrid

}  // namespace sgpp
