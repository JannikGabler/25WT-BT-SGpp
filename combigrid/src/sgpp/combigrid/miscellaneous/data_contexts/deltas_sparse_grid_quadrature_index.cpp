// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/miscellaneous/data_contexts/deltas_sparse_grid_quadrature_index.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/tools/operators/quadrature/deltas_sparse_grid_quadrature_tools.hpp>

namespace sgpp {
namespace combigrid {
namespace misc {

DSGQuadIndex::DSGQuadIndex(const DeltasSparseGrid& deltasSparseGrid,
                           const DimOverrides<QuadRule>& rule)
    : weights1D_(tools::dsg_quadrature::comp1DWeights(deltasSparseGrid, rule)),
      coeffTrie_(deltasSparseGrid.getTensorGridMIs(TGSelection::NonZeroCoeff),
                 deltasSparseGrid.getCoefficients(TGSelection::NonZeroCoeff)) {}

}  // namespace misc
}  // namespace combigrid
}  // namespace sgpp
