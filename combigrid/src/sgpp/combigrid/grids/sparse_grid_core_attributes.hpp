// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sparse_grid_core_attributes.hpp
 * @brief The grid-defining attributes of a combination-technique sparse grid besides its level
 * multi-indices: domain, node families, level-to-grid-point-count functions, boundary level
 * offset and the strategy of the combination coefficients.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <utility>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Grid-defining attributes of a sparse grid besides its level multi-indices.
 *
 * Together they define the tensor grid of every level multi-index @f$\vec{\ell}@f$: per dimension
 * @f$k@f$ the domain interval, the node family, the level-to-grid-point-count function (number of
 * nodes of level @f$\ell_k@f$) and whether level @f$\ell_k@f$ uses the boundary nodes (boundary
 * level offset). The strategy of the combination coefficients (@c CTCoeffStrategy, default
 * @c RegularCTCoeffStrategy) is part of it too: it decides the coefficients of the closure of
 * the level multi-indices (@c CTCoeffMIClosure). The set of level multi-indices and the
 * coefficients themselves are not part of it.
 *
 * Base class of the generation instructions (@c SGGenInstr), which add the recipe for the level
 * multi-indices. A sparse grid (@c SparseGrid, @c DeltasSparseGrid) stores a copy of the core
 * attributes of the instruction it was built from (@c SparseGridBase::getCoreAttributes), not the
 * instruction itself; it does not depend on the instruction after its construction.
 */
class SGCoreAttributes {
 public:
  /// @name Constructors
  /// @{

  /**
   * @brief Constructs the attributes of an @p nDim -dimensional sparse grid.
   *
   * Default state: domain @f$[0,1]^{\mathrm{nDim}}@f$, equidistant nodes and the doubling
   * level-to-grid-point-count function in every dimension, boundary level offset @c 0.
   *
   * @param nDim Spatial dimensionality.
   */
  explicit SGCoreAttributes(size_t nDim);

  SGCoreAttributes(const SGCoreAttributes&) = default;
  SGCoreAttributes(SGCoreAttributes&&) noexcept = default;
  SGCoreAttributes& operator=(const SGCoreAttributes&) = default;
  SGCoreAttributes& operator=(SGCoreAttributes&&) noexcept = default;

  /// @}

  /// @brief Virtual: generation instructions derive from this class.
  virtual ~SGCoreAttributes() = default;

  /// @name Getters
  /// @{

  /// @brief Returns the spatial dimensionality.
  size_t nDim() const;

  /**
   * @brief Returns the boundary level offset.
   *
   * Tensor grids whose level in some dimension is @c >= the offset use
   * boundary nodes in that dimension. A value of @c 0 means every level
   * uses the boundary; a very large value disables boundary use altogether.
   */
  LvlType getBoundaryLevelOffset() const;

  /// @brief Returns the per-dimension domain (one @c (min, max) interval per dim).
  const HyperCubeArea& getDomain() const;

  /// @brief Returns the @c (min, max) interval for dimension @p dim.
  std::pair<double, double> getDomainForDim(size_t dim) const;

  /// @brief Returns the per-dimension node families.
  const std::vector<NodeFamily>& getNodeFamilies() const;

  /// @brief Returns the node family for dimension @p dim.
  const NodeFamily& getNodeFamilyForDim(size_t dim) const;

  /// @brief Returns the per-dimension level-to-grid-point-count growth functions.
  const std::vector<Lvl2GPCntFunc>& getLvl2GPCntFuncs() const;

  /// @brief Returns the level-to-count growth function for dimension @p dim.
  Lvl2GPCntFunc getLvl2GPCntFuncForDim(size_t dim) const;

  /**
   * @brief Returns whether the regular nodes of level @p lvl in dimension @p dim include the
   * boundary nodes (see @ref getBoundaryLevelOffset).
   */
  bool includesBoundary(size_t dim, LvlType lvl) const;

  /**
   * @brief Returns the number of regular nodes of level @p lvl in dimension @p dim: the inner nodes
   * (@ref getLvl2GPCntFuncForDim) plus the two boundary nodes if the level includes them.
   */
  size_t nNodes(size_t dim, LvlType lvl) const;

  /// @brief Returns the strategy of the combination coefficients (a prototype: never used to
  /// compute, closures get clones of it, see @ref getNewCTCoeffStrategyInstance).
  const CTCoeffStrategy& getCTCoeffStrategy() const;

  /// @brief Returns a new strategy of the combination coefficients for a closure (a clone of
  /// @ref getCTCoeffStrategy, @c CTCoeffStrategy::clone).
  std::unique_ptr<CTCoeffStrategy> getNewCTCoeffStrategyInstance() const;

  /// @}

  /// @name Setters
  /// @{

  /// @brief Sets the boundary level offset (see @ref getBoundaryLevelOffset).
  void setBoundaryLevelOffset(LvlType boundaryLevelOffset);

  /// @brief Replaces the @p dim -th component of the domain.
  void setDomainForDim(std::pair<double, double> interval, size_t dim);
  /// @brief Sets every dimension to the same @p interval.
  void setDomain(std::pair<double, double> interval);
  /// @brief Replaces the entire domain.
  void setDomain(const HyperCubeArea& domain);

  /// @brief Sets the node family for dimension @p dim.
  void setNodeFamilyForDim(const NodeFamily& nodeFamily, size_t dim);
  /// @brief Uses the same node family for every dimension.
  void setNodeFamily(const NodeFamily& nodeFamily);
  /// @brief Replaces the per-dimension node families.
  void setNodeFamilies(const std::vector<NodeFamily>& nodeFamilies);

  /// @brief Sets the level-to-count growth function for dimension @p dim.
  void setLvl2GPCntFuncForDim(Lvl2GPCntFunc lvl2GPCntFunc, size_t dim);
  /// @brief Uses the same growth function for every dimension.
  void setLvl2GPCntFunc(Lvl2GPCntFunc lvl2GPCntFunc);
  /// @brief Replaces the per-dimension growth functions.
  void setLvl2GPCntFuncs(const std::vector<Lvl2GPCntFunc>& lvl2GPCntFuncs);

  /**
   * @brief Sets the strategy of the combination coefficients (default: @c RegularCTCoeffStrategy).
   *
   * The strategy is a prototype: it is never used to compute; every closure generated with these
   * attributes gets a clone (@c CTCoeffStrategy::clone; strategies hold no data of a closure).
   * Copies of the attributes (e.g. a grid's) share it: do not change it while they are in use.
   *
   * @param strategy The strategy (not null).
   * @throws std::invalid_argument if @p strategy is null.
   */
  void setCTCoeffStrategy(std::shared_ptr<const CTCoeffStrategy> strategy);

  /// @}

  /// @name Helper operations
  /// @{

  /**
   * @brief Resizes the attributes to a different dimensionality.
   *
   * Per-dimension settings (domain / node families / growth functions) are truncated to the new
   * length, or extended by entries that have to be set before the attributes are used (domain
   * interval @c (0, 0), equidistant nodes, no growth function).
   *
   * @param newDimCnt New dimensionality.
   */
  void resize(size_t newDimCnt);

  /// @brief Returns the volume of the domain.
  double getVolumeOfDomain() const;

  /// @brief Returns the unique node families used across all dimensions.
  std::vector<NodeFamily> getUniqueNodeFamilies() const;

  /**
   * @brief Returns whether the nodes are nested (see @c NodeFamilyBase::isNested) in every
   * dimension w.r.t. that dimension's level-to-grid-point-count function.
   *
   * @throws sgpp::base::not_implemented_exception if the nestedness of some node family
   * is unknown for its level-to-grid-point-count function.
   */
  bool areNodesOfAllDimsNested() const;

  /// @}

  /// @name Operators
  /// @{

  // TODO: Change strategy comparison to use CTCoeffStrategy::operator==
  /**
   * @brief Returns whether both describe the same discretization: the same dimensionality,
   * boundary level offset, domain intervals (compared with @c ==), node families and
   * level-to-grid-point-count functions in every dimension, and strategies of the same type.
   *
   * Strategies are compared by their dynamic type (<tt>typeid</tt>): every strategy so far has
   * no parameters.
   *
   * Node families are compared by @c NodeFamilyBase::operator==: built-in families are equal if
   * they have the same class (Clenshaw-Curtis and second-type Chebyshev nodes are the same class),
   * custom ones as they define it.
   *
   * @note Generation instructions (@c SGGenInstr) hide this operator with their own, which also
   * compares the multi-index recipe; to compare only the core attributes of instructions, compare
   * their @c SGCoreAttributes base-class parts (e.g. <tt>grid.getCoreAttributes() ==
   * genInstr</tt>).
   *
   * @param other Attributes to compare with.
   * @return @c true if equal.
   */
  bool operator==(const SGCoreAttributes& other) const;

  /// @}

 private:
  LvlType boundaryLevelOffset;  ///< See @ref getBoundaryLevelOffset.

  HyperCubeArea domain;                       ///< Per-dimension @c (min, max) intervals.
  std::vector<NodeFamily> nodeFamilies;       ///< Per-dimension node families.
  std::vector<Lvl2GPCntFunc> lvl2GPCntFuncs;  ///< Per-dimension growth functions.
  std::shared_ptr<const CTCoeffStrategy> ctCoeffStrategy;  ///< Prototype (shared by copies).
};

}  // namespace combigrid
}  // namespace sgpp
