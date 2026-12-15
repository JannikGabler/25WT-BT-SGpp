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

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <sgpp/combigrid/miscellaneous/concurrency/copyable_once_flag.hpp>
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
 * @brief A @c MIDownwardsClosure with the combination coefficients of its multi-indices.
 *
 * - The closure owns the coefficients (one per multi-index, by index); its @c CTCoeffStrategy
 *   (default: @c RegularCTCoeffStrategy, the standard combination technique, updated
 *   incrementally) computes them. Every insertion informs the strategy, also one through a
 *   reference to the base class (the insertion primitive is virtual).
 * - <b>Lazy coefficients.</b> After an insertion the strategy did not handle incrementally (a
 *   lazy strategy), the coefficients are computed at the next read (@ref getCoefficients,
 *   @ref getCoefficient, @ref operator[]), once, thread-safe like the lazy index of the base
 *   class (concurrent readers wait for it).
 * - <b>Elements.</b> @ref operator[] returns a multi-index with its coefficient, @ref getMI only
 *   the multi-index (it never computes coefficients: use it where the coefficient is not needed,
 *   e.g. while the set grows).
 * - The storage of the sparse grids (@c SparseGridBase): @ref sortLargestFirst puts the
 *   multi-indices with a non-zero coefficient first (@ref nNonZeroPrefix of them), each part in
 *   the canonical order.
 *
 * @warning After an exception from an insertion (e.g. @c std::length_error of the regular
 * strategy for a multi-index with 63 or more non-zero components) the object may only be
 * destroyed or re-assigned.
 *
 * Copies are deep (the coefficients are copied, the strategy is cloned).
 *
 * @code
 * CTCoeffMIClosure closure(LvlMIVec{{2, 0}, {0, 1}});        // closure of a set: 5 MIs
 * closure.insertNeighbour(idx, dim, closure.getMI(idx)[dim] + 1);  // coefficients updated
 * const auto [mi, coeff] = closure[idx];
 * @endcode
 */
class CTCoeffMIClosure : public MIDownwardsClosure {
 public:
  /// @brief Constructs an empty set of @p nDim -dimensional multi-indices.
  explicit CTCoeffMIClosure(size_t nDim,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Constructs the downwards closure of @p mis (see
   * @c MIDownwardsClosure::MIDownwardsClosure(LvlMIVec, bool)) and computes all coefficients
   * (@c CTCoeffStrategy::compute).
   * @param mis                   Any multi-index set (its storage is taken; duplicates are dropped
   *                              unless @p assumeDownwardsClosed).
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
   *                     strategy would compute (taken as they are).
   * @param strategy     The strategy (for later insertions).
   */
  CTCoeffMIClosure(LvlMIVec closedMIs, std::vector<CTCoeffType> coefficients,
                   std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Takes over the set @p closure (its storage and, if built, its index: no rehash) and
   * computes all coefficients (@c CTCoeffStrategy::compute).
   * @param closure  The set (moved in; pass an rvalue to avoid a copy).
   * @param strategy The strategy.
   */
  explicit CTCoeffMIClosure(MIDownwardsClosure closure,
                            std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /**
   * @brief Takes over the set @p closure with known coefficients of all its multi-indices (see
   * @ref CTCoeffMIClosure(LvlMIVec, std::vector<CTCoeffType>, std::unique_ptr<CTCoeffStrategy>)).
   * @param closure      The set (moved in).
   * @param coefficients One coefficient per multi-index of @p closure, by index (taken as given).
   * @param strategy     The strategy (for later insertions).
   */
  CTCoeffMIClosure(MIDownwardsClosure closure, std::vector<CTCoeffType> coefficients,
                   std::unique_ptr<CTCoeffStrategy> strategy = defaultStrategy());

  /// @brief Copies the set, the coefficients and a clone of the strategy.
  CTCoeffMIClosure(const CTCoeffMIClosure& other);
  CTCoeffMIClosure(CTCoeffMIClosure&&) noexcept = default;
  /// @brief Copies the set, the coefficients and a clone of the strategy.
  CTCoeffMIClosure& operator=(const CTCoeffMIClosure& other);
  CTCoeffMIClosure& operator=(CTCoeffMIClosure&&) noexcept = default;
  ~CTCoeffMIClosure() override = default;

  /// @name Elements and coefficients
  /// @{

  /**
   * @brief Returns multi-index @p idx with its coefficient (the view is valid until the next
   * insertion or permutation). Use @ref getMI for the multi-index alone.
   */
  std::pair<LvlMIView, CTCoeffType> operator[](const size_t idx) const {
    return {getMI(idx), getCoefficient(idx)};
  }

  /**
   * @brief Returns the coefficients of all multi-indices, by index (valid until the next
   * insertion or permutation).
   *
   * Computes them first if they are outdated (see <b>Lazy coefficients</b>): thread-safe, and a
   * no-op apart from one atomic load otherwise.
   * @throws whatever the strategy's computation throws (then they stay outdated).
   */
  std::span<const CTCoeffType> getCoefficients() const {
    if (!coefficientsCurrent_.isSet()) computeCoefficients();
    return coefficients_;
  }

  /// @brief Returns the coefficient of multi-index @p idx (see @ref getCoefficients).
  CTCoeffType getCoefficient(const size_t idx) const { return getCoefficients()[idx]; }

  /**
   * @brief Returns the coefficients without the check of @ref getCoefficients: only while they are
   * up to date (asserted), e.g. in a sparse grid after its update (hot paths: no atomic load, no
   * branch).
   */
  std::span<const CTCoeffType> currentCoefficients() const noexcept {
    assert(coefficientsCurrent_.isSet());
    return coefficients_;
  }

  /**
   * @brief Sorts the multi-indices into the storage order of the sparse grids: those with a
   * non-zero coefficient first, then those with coefficient 0, each part in largest-first order
   * (@c tools::sparse_grid::largestFirstOrder, with the part's own total of grid points and the
   * level sums of the set). Equal sets with equal coefficients and point counts get the same
   * sequence.
   *
   * Incremental after insertions: the closure remembers the sum-lex tails of the order this
   * function last established (valid through insertions, which append; reset by @ref permute).
   * Their multi-indices keep their relative order, only the others (the former heads and the
   * inserted multi-indices) are sorted and merged in, whatever the new coefficients and point
   * counts (e.g. a sparse grid after a refinement step). A set in that order already is only
   * checked (no permutation).
   * @param nGP Grid points of the tensor grid of every multi-index, by index.
   * @return The number of multi-indices with a non-zero coefficient (@ref nNonZeroPrefix).
   */
  size_t sortLargestFirst(std::span<const size_t> nGP);

  /**
   * @brief Returns the number of multi-indices with a non-zero coefficient, which come first
   * since the last @ref sortLargestFirst; valid until the next insertion or permutation
   * (asserted).
   */
  size_t nNonZeroPrefix() const noexcept {
    assert(nNonZeroPrefix_ != UNSORTED);
    return nNonZeroPrefix_;
  }

  /// @}

  /// @brief Inserts as @c MIDownwardsClosure::insert, then informs the strategy.
  size_t insert(std::span<const LvlType> mi, uint64_t hash) override;
  using MIDownwardsClosure::insert;

  /// @brief Permutes as @c MIDownwardsClosure::permute, and the coefficients with it.
  void permute(std::span<const size_t> order) override;

  /// @brief Equality of the sequences of multi-indices and their coefficients (see
  /// @c MIDownwardsClosure::operator==).
  bool operator==(const CTCoeffMIClosure& other) const;

  /// @brief Returns the memory held in bytes (incl. the coefficients and the strategy's).
  size_t memoryBytes() const noexcept override;

  /// @brief Returns a new @c RegularCTCoeffStrategy (the default strategy).
  static std::unique_ptr<CTCoeffStrategy> defaultStrategy() {
    return std::make_unique<RegularCTCoeffStrategy>();
  }

 private:
  /// Value of @ref nNonZeroPrefix_ while the order is not that of @ref sortLargestFirst.
  static constexpr size_t UNSORTED = std::numeric_limits<size_t>::max();

  /// @brief Computes the coefficients with the strategy, once (see <b>Lazy coefficients</b>).
  void computeCoefficients() const;

  /// @brief Returns whether the multi-indices are in the order of @ref sortLargestFirst (with
  /// @p nNonZero non-zero coefficients) and then writes the number of heads of each part.
  bool isLargestFirst(std::span<const size_t> nGP, size_t nNonZero,
                      std::array<size_t, 2>& nHeads) const;

  /// @brief Permutes the multi-indices into the order of @ref sortLargestFirst (with @p nNonZero
  /// non-zero coefficients); returns the number of heads of each part.
  std::array<size_t, 2> permuteLargestFirst(std::span<const size_t> nGP, size_t nNonZero);

  std::unique_ptr<CTCoeffStrategy> strategy_;  ///< Computes the coefficients.
  /// Per multi-index: its coefficient (lazy: valid iff @ref coefficientsCurrent_ is set).
  mutable std::vector<CTCoeffType> coefficients_;
  /// Whether @ref coefficients_ belong to the current set.
  mutable misc::CopyableOnceFlag coefficientsCurrent_;
  size_t nNonZeroPrefix_ = UNSORTED;  ///< See @ref nNonZeroPrefix.
  /// The index ranges of the sum-lex tails of both parts as of the last @ref sortLargestFirst
  /// (empty if none or after a @ref permute; insertions append behind them).
  std::array<std::pair<size_t, size_t>, 2> sumLexRanges_{};
};

}  // namespace combigrid
}  // namespace sgpp
