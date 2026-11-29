// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/node_families/getter/second_type_chebyshev_nodes_getter.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>

namespace sgpp {
namespace combigrid {

NodeFamily* getSecondTypeChebyshevNodes() {
  static node_families::SecondTypeChebyshevNodes instance;

  return &instance;
}

}  // namespace combigrid
}  // namespace sgpp
