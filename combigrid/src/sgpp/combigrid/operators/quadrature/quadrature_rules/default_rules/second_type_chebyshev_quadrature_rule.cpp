// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <cassert>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/default_rules/second_type_chebyshev_quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/clenshaw_curtis_weights.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/quadrature_rules/fejer_second_weights.hpp>
#include <span>

namespace sgpp {
namespace combigrid {

namespace quadrature_rules {

void SecondTypeChebyshevQuadRule::genWeights(const NodeSet& set,
                                             const std::span<double> out) const {
  assert(out.size() == set.size());

  if (set.includesBoundary()) {
    tools::quadrature::genClenshawCurtisWeights(out);
  } else {
    tools::quadrature::genFejerSecondWeights(out);
  }
}

}  // namespace quadrature_rules

}  // namespace combigrid
}  // namespace sgpp
