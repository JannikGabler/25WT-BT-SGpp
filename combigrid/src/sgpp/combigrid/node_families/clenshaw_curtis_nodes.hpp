// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file clenshaw_curtis_nodes.hpp
 * @brief Clenshaw-Curtis nodes, the common name of the second-type Chebyshev nodes.
 */
#pragma once

#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>

namespace sgpp {
namespace combigrid {

/// The nodes of the Clenshaw-Curtis quadrature: another name of @c SecondTypeChebyshevNodes.
using ClenshawCurtisNodes = SecondTypeChebyshevNodes;

}  // namespace combigrid
}  // namespace sgpp
