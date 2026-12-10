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
#include <utility>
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
 * - Coefficients are read only through this class (@ref coefficients, @ref coefficient,
 *   @ref tensorGrids). A lazy strategy computes them at the first read after a change.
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
 * CTCoeffMIClosure closure = grid.getCTCoeffMIClosure();  // a copy of a grid's closure
 * closure.insertNeighbour(idx, dim, closure[idx][dim] + 1);  // coefficients updated
 * const auto [mis, coefficients] = closure.tensorGrids(true);           // the non-zero ones
 * @endcode
 */
// TODO: Add operator[](idx) that returns std::pair<LvlMIView, CTCoeffType> similar to
// MIDownwardsClosure::operator[](idx)?
class CTCoeffMIClosure : public MIDownwardsClosure {
 public:
  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit CTCoeffMIClosure(size_t nDim,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /// @brief Constructs the downwards closure of @p mis and computes all coefficients
  /// (@c CTCoeffStrategy::compute).
  explicit CTCoeffMIClosure(const LvlMIVec& mis,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Constructs the downwards closure of @p mis (see @c MIDownwardsClosure) with known
   * coefficients: those of @p mis for its multi-indices, 0 for the ones the closure adds (e.g. a
   * @c SparseGrid, which stores exactly its multi-indices with a non-zero coefficient).
   * @param mis          Any multi-index set (no duplicates).
   * @param coefficients One coefficient per multi-index of @p mis.
   * @param strategy     The strategy (initialized with these coefficients).
   */
  CTCoeffMIClosure(const LvlMIVec& mis, std::span<const CTCoeffType> coefficients,
                   std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /// @brief Takes over @p closure and computes all coefficients (@c CTCoeffStrategy::compute).
  explicit CTCoeffMIClosure(MIDownwardsClosure closure,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Takes over @p closure with known coefficients of all its multi-indices (e.g. the
   * closed forms of a complete sparse grid).
   * @param closure      The set.
   * @param coefficients One coefficient per multi-index of @p closure, by index.
   * @param strategy     The strategy (initialized with these coefficients).
   */
  CTCoeffMIClosure(MIDownwardsClosure closure, std::vector<CTCoeffType> coefficients,
                   std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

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

  // TODO: Rename tensorGrids() to misWithCoefficients() or similar?
  /// @brief Returns the multi-indices with their coefficients, by index: all, or only those with
  /// a non-zero coefficient (the tensor grids of a @c SparseGrid).
  std::pair<LvlMIVec, std::vector<CTCoeffType>> tensorGrids(bool nonZeroOnly) const;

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
