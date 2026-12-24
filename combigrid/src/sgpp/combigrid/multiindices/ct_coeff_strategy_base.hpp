// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file ct_coeff_strategy_base.hpp
 * @brief Interface of the ways a @c CTCoeffMIClosure computes the combination coefficients of
 * its multi-indices.
 */
#pragma once

#include <cstddef>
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
 * Strategies are passed and stored as @c CTCoeffStrategy, a handle used like a value:
 * @c genInstr.setCTCoeffStrategy(MyStrategy()). A strategy is immutable and shared by all closures
 * that use it, so its functions may be called concurrently (for different closures). It holds
 * parameters at most: the closure owns the coefficients, passes the set and the coefficients to
 * every call and keeps them in step with its own changes (insertions, permutations, copies).
 *
 * Two kinds fit this interface:
 * - incremental (eager) strategies update the coefficients in @ref inserted and return @c true
 *   (@c RegularCTCoeffStrategy: the standard combination technique, O(2^nnz) lookups per
 *   insertion);
 * - lazy strategies return @c false from @ref inserted: the closure then computes all
 *   coefficients with @ref compute at the next read (e.g. coefficients that must be recomputed
 *   globally after every change, as in Opticom), once per burst of reads, not once per insertion.
 *   A strategy may also decide per insertion.
 *
 * The calls for one closure are serialized (a lazy computation runs once, also when several threads
 * read the coefficients concurrently).
 */
class CTCoeffStrategyBase {
 public:
  virtual ~CTCoeffStrategyBase() = default;

  /**
   * @brief Computes the coefficients of all multi-indices of @p closure from scratch.
   * @param closure      The set.
   * @param coefficients Receives one coefficient per multi-index of @p closure, by index
   *                     (resized by the strategy; its previous content is meaningless).
   */
  virtual void compute(const MIDownwardsClosure& closure,
                       std::vector<CTCoeffType>& coefficients) const = 0;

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
                        std::span<CTCoeffType> coefficients) const = 0;

  /**
   * @brief Whether both strategies give the same coefficients on every closure (used by @c == of
   * @c CTCoeffStrategy, e.g. to compare the core attributes of grids).
   *
   * An implementation has to compare the class of @p other and every parameter. A subclass of a
   * concrete strategy has to override it, unless only copies of one handle are to be equal.
   */
  virtual bool operator==(const CTCoeffStrategyBase& other) const = 0;
};

}  // namespace combigrid
}  // namespace sgpp
