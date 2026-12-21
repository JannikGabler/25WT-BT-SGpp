// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/equidistant_quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/simpson_weights.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/trapezoidal_weights.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

void EquidistantQuadRule::genWeights(const NodeSet& set, const std::span<double> out) const {
  assert(out.size() == set.size());

  if (set.size() % 2 == 1) {
    tools::quadrature::genSimpsonWeights(out, set.includesBoundary());
  } else {
    tools::quadrature::genTrapezoidalWeights(out, set.includesBoundary());
  }
}

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
