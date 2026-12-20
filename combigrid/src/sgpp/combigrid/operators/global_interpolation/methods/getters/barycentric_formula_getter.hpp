// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file barycentric_formula_getter.hpp
 * @brief Accessors for the generic barycentric formula: for any nodes and for a given node set.
 */
#pragma once

#include <memory>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/type_defs.hpp>

namespace sgpp {
namespace combigrid {

/**
 * @brief Returns a pointer to the (process-wide) generic barycentric Lagrange
 * formula. The formula computes its weights (@f$O(n^2)@f$) in every call from the nodes it is
 * given, so one instance serves every node set.
 * @return Non-owning pointer to a singleton method instance.
 */
InterpolationMethod* getBarycentricFormula();

/**
 * @brief Returns the generic barycentric Lagrange formula for the @p nNodes nodes of @p nodeFamily
 * with or without the boundary nodes (@c NodeFamily::genNodes): with precomputed weights (from the
 * global @c BarycentricWeightCache), i.e. @f$O(n)@f$ per evaluation, and bitwise the results of
 * @ref getBarycentricFormula(). To be called by the @c NodeFamily::getInterpolationMethod of
 * families without an optimized formula.
 *
 * @warning The formula is valid for exactly these nodes. @p nodeFamily must outlive every use of
 * its cached data (@c BarycentricWeightKey).
 *
 * @param nodeFamily      Node family.
 * @param nNodes          Number of nodes.
 * @param includeBoundary Whether the nodes include the boundary nodes 0 and 1.
 * @return The formula; may outlive a clearing of the cache.
 */
std::shared_ptr<const InterpolationMethod> getBarycentricFormula(const NodeFamily& nodeFamily,
                                                                 GPCntType nNodes,
                                                                 bool includeBoundary);

}  // namespace combigrid
}  // namespace sgpp
