// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_mi_closure.hpp
 * @brief A downwards closure of level multi-indices with combination coefficients of its
 * multi-indices, kept in sync on every insertion.
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <sgpp/combigrid/multiindices/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/regular_ct_coeff_strategy.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief A @c MIDownwardsClosure that owns the combination coefficients of its multi-indices.
 *
 * - The coefficients are computed by its @c CTCoeffStrategy (default:
 *   @c RegularCTCoeffStrategy, the standard combination technique, updated incrementally).
 * - Every insertion informs the strategy, also one through a reference to the base class (the
 *   insertion primitive is virtual), so the coefficients always belong to the current set.
 * - Coefficients are read only through this class (@ref coefficients, @ref coefficient). A lazy
 *   strategy computes them at the first read after a change.
 * - The storage of the sparse grids (@c SparseGridBase): @ref sortTensorGrids puts the
 *   multi-indices with a non-zero coefficient first, each part in the canonical order.
 *
 * @warning After an exception from an insertion (e.g. @c std::length_error of the regular
 * strategy for a multi-index with 63 or more non-zero components) the object may only be
 * destroyed or re-assigned.
 *
 * Copies are deep: the strategy is cloned (@c CTCoeffStrategy::clone).
 *
 * @code
 * CTCoeffMIClosure closure(LvlMIVec{{2, 0}, {0, 1}});        // closure of a set: 5 MIs
 * closure.insertNeighbour(idx, dim, closure[idx][dim] + 1);  // coefficients updated
 * const CTCoeffType c = closure.coefficient(idx);
 * @endcode
 */
// TODO: Add operator[](idx) that returns std::pair<LvlMIView, CTCoeffType> similar to
// MIDownwardsClosure::operator[](idx)?
class CTCoeffMIClosure : public MIDownwardsClosure {
 public:
  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit CTCoeffMIClosure(size_t nDim,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Constructs the downwards closure of @p mis (see
   * @c MIDownwardsClosure::MIDownwardsClosure(LvlMIVec, bool)) and computes all coefficients
   * (@c CTCoeffStrategy::compute).
   * @param mis                   Any multi-index set without duplicates (its storage is taken).
   * @param assumeDownwardsClosed Whether @p mis is downwards closed already (asserted).
   * @param strategy              The strategy.
   */
  explicit CTCoeffMIClosure(LvlMIVec mis, bool assumeDownwardsClosed = false,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Takes over the downwards-closed set @p closedMIs with known coefficients of all its
   * multi-indices (e.g. the closed forms of a complete sparse grid): no lookups, the index stays
   * unbuilt (see @c MIDownwardsClosure).
   * @param closedMIs    A downwards-closed set without duplicates (asserted; its storage is taken).
   * @param coefficients One coefficient per multi-index of @p closedMIs, by index: those the
   *                     strategy would compute (@c CTCoeffStrategy::initialize).
   * @param strategy     The strategy (initialized with these coefficients).
   */
  CTCoeffMIClosure(LvlMIVec closedMIs, std::vector<CTCoeffType> coefficients,
                   std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  // TODO: Add two constructors that take a MIDownwardsClosure instead of a MIVec

  /// @brief Copies the set and a clone of the strategy.
  CTCoeffMIClosure(const CTCoeffMIClosure& other);
  CTCoeffMIClosure(CTCoeffMIClosure&&) noexcept = default;
  /// @brief Copies the set and a clone of the strategy.
  CTCoeffMIClosure& operator=(const CTCoeffMIClosure& other);
  CTCoeffMIClosure& operator=(CTCoeffMIClosure&&) noexcept = default;
  ~CTCoeffMIClosure() override = default;

  /// @name Coefficients
  /// @{

  /// @brief Returns the coefficients of all multi-indices, by index (valid until the next
  /// insertion; a lazy strategy computes them here if outdated).
  std::span<const CTCoeffType> coefficients() const { return strategy_->coefficients(*this); }

  /// @brief Returns the coefficient of multi-index @p idx.
  CTCoeffType coefficient(const size_t idx) const { return coefficients()[idx]; }

  /**
   * @brief Sorts the multi-indices into the storage order of the sparse grids: those with a
   * non-zero coefficient first, then those with coefficient 0, each part in the canonical order
   * (largest first, then sum-lex; @c tools::sparse_grid::canonicalOrder, with the part's own
   * total of grid points). Equal sets with equal coefficients and point counts get the same
   * sequence.
   * @param nGP     Grid points of the tensor grid of every multi-index, by index.
   * @param lvlSums @f$|\vec{\ell}|_1@f$ of every multi-index, by index.
   * @return The number of multi-indices with a non-zero coefficient (the length of the prefix).
   */
  size_t sortTensorGrids(std::span<const size_t> nGP, std::span<const size_t> lvlSums);

  /// @}

  /// @brief Inserts as @c MIDownwardsClosure::insert, then informs the strategy.
  size_t insert(std::span<const LvlType> mi, uint64_t hash) override;
  using MIDownwardsClosure::insert;

  /// @brief Permutes as @c MIDownwardsClosure::permute, then the strategy's coefficients.
  void permute(std::span<const size_t> order) override;

  /// @brief Equality of the sequences of multi-indices and their coefficients (see
  /// @c MIDownwardsClosure::operator==).
  bool operator==(const CTCoeffMIClosure& other) const;

  /// @brief Returns the memory held in bytes (incl. the strategy's).
  size_t memoryBytes() const noexcept override;

  /// @brief Returns a new @c RegularCTCoeffStrategy (the default strategy).
  static std::unique_ptr<CTCoeffStrategy> defaultStrategy() {
    return std::make_unique<RegularCTCoeffStrategy>();
  }

 private:
  std::unique_ptr<CTCoeffStrategy> strategy_;  ///< Computes and holds the coefficients.
};

}  // namespace combigrid
}  // namespace sgpp
