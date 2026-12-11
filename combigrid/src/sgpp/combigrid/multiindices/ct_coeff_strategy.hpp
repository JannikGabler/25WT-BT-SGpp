// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_strategy.hpp
 * @brief Interface of the ways a @c CTCoeffMIClosure computes the combination coefficients of
 * its multi-indices.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/type_defs.hpp>
#include <span>
#include <vector>

namespace sgpp {
namespace combigrid {

/**
 * @brief Computes and holds the combination coefficients of the multi-indices of a downwards
 * closure (one per multi-index, by index); owned by a @c CTCoeffMIClosure, which calls it on every
 * change of the set and reads the coefficients only through @ref coefficients.
 *
 * Two kinds fit this interface:
 * - incremental strategies update the coefficients in @ref inserted (@c RegularCTCoeffStrategy:
 *   the standard combination technique, O(2^nnz) lookups per insertion);
 * - lazy strategies only mark themselves outdated in @ref inserted and recompute in
 *   @ref coefficients (e.g. coefficients that must be recomputed globally after every change, as
 *   in Opticom), so they compute once per burst of reads, not once per insertion.
 *
 * The closure is passed to every call (a strategy keeps no reference to it, so closures can be
 * moved). @ref coefficients is the only call that may compute; with a lazy strategy it must not
 * run concurrently (see @c CTCoeffMIClosure::coefficients).
 */
class CTCoeffStrategy {
 public:
  virtual ~CTCoeffStrategy() = default;

  /**
   * @brief Takes over known coefficients of all multi-indices of @p closure: those that
   * @ref compute would compute (e.g. the closed forms of a complete sparse grid for the
   * @c RegularCTCoeffStrategy). A strategy may recompute instead.
   * @param closure      The set.
   * @param coefficients One coefficient per multi-index of @p closure, by index.
   */
  virtual void initialize(const MIDownwardsClosure& closure,
                          std::vector<CTCoeffType> coefficients) = 0;

  /// @brief Computes the coefficients of all multi-indices of @p closure from scratch.
  virtual void compute(const MIDownwardsClosure& closure) = 0;

  /// @brief Called after multi-index @p idx (the last one) was inserted into @p closure.
  virtual void inserted(const MIDownwardsClosure& closure, size_t idx) = 0;

  /// @brief Called after the closure renumbered its multi-indices (@c
  /// MIDownwardsClosure::permute): multi-index @c i is the old multi-index @c order[i].
  virtual void permute(std::span<const size_t> order) = 0;

  // TODO: Update documentation: @param tag, @return tag and warn about concurrent calls to @ref
  // coefficients with a lazy strategy.
  /**
   * @brief Returns the coefficients of all multi-indices of @p closure, by index (valid until
   *the next change of the set); a lazy strategy computes them here if outdated.
   */
  virtual std::span<const CTCoeffType> coefficients(const MIDownwardsClosure& closure) = 0;

  /// @brief Returns the memory held in bytes.
  virtual size_t memoryBytes() const noexcept = 0;

  /// @brief Returns a copy of this strategy with its current state (for copies of the closure).
  virtual std::unique_ptr<CTCoeffStrategy> clone() const = 0;

  /**
   * @brief Returns a new strategy of the same kind and parameters as this one, without its state
   * (no coefficients, caches or flags of a closure): the strategy of a new closure (e.g.
   * @c SGCoreAttributes::getNewCTCoeffStrategyInstance).
   *
   * @warning A subclass of a concrete strategy must override it (and @ref clone): otherwise the
   * new strategy has the parent's type.
   */
  virtual std::unique_ptr<CTCoeffStrategy> cloneWithoutState() const = 0;
};

}  // namespace combigrid
}  // namespace sgpp
