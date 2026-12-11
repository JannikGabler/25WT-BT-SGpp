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
 * @brief Computes the combination coefficients of the multi-indices of a downwards closure (one
 * per multi-index, by index) into the coefficient vector a @c CTCoeffMIClosure owns; the closure
 * calls it on every change of the set.
 *
 * A strategy holds no data of a closure (at most scratch and parameters): the closure owns
 * the coefficients, passes the set and the coefficients to every call and keeps them in step
 * with its own changes (insertions, permutations, copies). Two kinds fit this interface:
 * - incremental (eager) strategies update the coefficients in @ref inserted and return @c true
 *   (@c RegularCTCoeffStrategy: the standard combination technique, O(2^nnz) lookups per
 *   insertion);
 * - lazy strategies return @c false from @ref inserted: the closure then computes all
 *   coefficients with @ref compute at the next read (e.g. coefficients that must be recomputed
 *   globally after every change, as in Opticom), once per burst of reads, not once per insertion.
 *   A strategy may also decide per insertion.
 *
 * The closure serializes the calls (a lazy computation runs once, also when several threads read
 * the coefficients concurrently), so a strategy needs no synchronization of its own.
 */
class CTCoeffStrategy {
 public:
  virtual ~CTCoeffStrategy() = default;

  /**
   * @brief Computes the coefficients of all multi-indices of @p closure from scratch.
   * @param closure      The set.
   * @param coefficients Receives one coefficient per multi-index of @p closure, by index
   *                     (resized by the strategy; its previous content is meaningless).
   */
  virtual void compute(const MIDownwardsClosure& closure,
                       std::vector<CTCoeffType>& coefficients) = 0;

  /**
   * @brief Called after multi-index @p idx (the last one) was inserted into @p closure, while the
   * coefficients of the other multi-indices are up to date.
   * @param closure      The set (with @p idx).
   * @param idx          The new multi-index.
   * @param coefficients The coefficients of the set by index, @c coefficients[idx] = 0.
   * @return @c true if the strategy updated @p coefficients to the new set, @c false if it left
   *         them (lazy: the closure calls @ref compute before the next read).
   */
  virtual bool inserted(const MIDownwardsClosure& closure, size_t idx,
                        std::span<CTCoeffType> coefficients) = 0;

  /// @brief Returns the memory held in bytes (scratch).
  virtual size_t memoryBytes() const noexcept = 0;

  /**
   * @brief Returns a new strategy of the same kind and parameters (for a new or copied closure;
   * scratch need not be copied).
   * @warning A subclass of a concrete strategy must override it: otherwise the new strategy has
   * the parent's type.
   */
  virtual std::unique_ptr<CTCoeffStrategy> clone() const = 0;
};

}  // namespace combigrid
}  // namespace sgpp
