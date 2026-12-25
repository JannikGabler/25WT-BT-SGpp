// Copyright (C) 2008-today The SG++ project
// This file is part of the SG++ project. For conditions of distribution and
// use, please see the copyright notice provided with SG++ or at
// sgpp.sparsegrids.org

/**
 * @file sgpp_combigrid.hpp
 * @brief Umbrella header of the @c combigrid module.
 *
 * Including this header pulls in the public interface of the combination
 * technique module. The combination technique constructs a sparse grid
 * approximation as a linear combination of (anisotropic) tensor grids and
 * thereby avoids the curse of dimensionality.
 *
 * The set of headers listed here is exactly the API surface exposed to
 * Python by @c combigrid/build/pysgpp/combigrid.i (the SWIG wrapper is
 * compiled against this header). Internal helpers (bounding boxes, lookups,
 * scratch buffers, the table of the source-function cache, concurrency,
 * per-operator internals) are intentionally not included. The classes of the
 * source-function cache are always declared; they work if SG++ was built with
 * Boost >= 1.81 and xxHash >= 0.8, otherwise their constructors throw
 * @c base::dependency_exception.
 */

#pragma once

// Type aliases
#include <sgpp/combigrid/type_defs.hpp>

// Multi-indices: single ones, lists and downwards-closed sets
#include <sgpp/combigrid/multiindices/ct_coeff_mi_closure.hpp>
#include <sgpp/combigrid/multiindices/mi_downwards_closure.hpp>
#include <sgpp/combigrid/multiindices/multiindex.hpp>
#include <sgpp/combigrid/multiindices/multiindex_vector.hpp>

// Strategies of the combination coefficients
#include <sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy.hpp>
#include <sgpp/combigrid/ct_coeff_strategies/ct_coeff_strategy_base.hpp>
#include <sgpp/combigrid/ct_coeff_strategies/regular_ct_coeff_strategy.hpp>

// Source functions
#include <sgpp/combigrid/functions/source_functions/caching/adaptive_cache_mode.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cache_policy.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cache_statistics.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/cached_vector_source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/source_function_cache.hpp>
#include <sgpp/combigrid/functions/source_functions/caching/source_function_cache_config.hpp>
#include <sgpp/combigrid/functions/source_functions/source_function.hpp>
#include <sgpp/combigrid/functions/source_functions/vector_source_function.hpp>

// Growth functions
#include <sgpp/combigrid/functions/growth_functions/doubling_growth.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function.hpp>
#include <sgpp/combigrid/functions/growth_functions/growth_function_base.hpp>
#include <sgpp/combigrid/functions/growth_functions/linear_growth.hpp>

// Vector norms
#include <sgpp/combigrid/functions/norms/default_norms.hpp>

// Node families
#include <sgpp/combigrid/node_families/clenshaw_curtis_nodes.hpp>
#include <sgpp/combigrid/node_families/equidistant_nodes.hpp>
#include <sgpp/combigrid/node_families/first_type_chebyshev_nodes.hpp>
#include <sgpp/combigrid/node_families/node_family.hpp>
#include <sgpp/combigrid/node_families/node_family_base.hpp>
#include <sgpp/combigrid/node_families/second_type_chebyshev_nodes.hpp>

// Interfaces of custom quadrature rules and interpolation methods (C++ only, not bound in Python):
// node sets, the rule / method base classes, their handles and the lists of them per dimension
#include <sgpp/combigrid/miscellaneous/dimension_overrides/dimension_overrides.hpp>
#include <sgpp/combigrid/miscellaneous/shared_object/shared_object.hpp>
#include <sgpp/combigrid/node_families/node_set.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method.hpp>
#include <sgpp/combigrid/operators/global_interpolation/methods/interpolation_method_base.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_rules/quadrature_rule_base.hpp>

// Node cache: lazy, shared 1D node lines (process-wide instance and custom caches)
#include <sgpp/combigrid/node_cache/node_cache.hpp>
#include <sgpp/combigrid/node_cache/node_cache_getter.hpp>
#include <sgpp/combigrid/node_cache/node_line.hpp>
#include <sgpp/combigrid/node_cache/node_line_key.hpp>

// Process-wide data caches
#include <sgpp/combigrid/global_caches/clear_global_caches.hpp>

// Sparse grid generation instructions
#include <sgpp/combigrid/sparse_grid_generation_instructions/complete_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/multiindex_vector_sparse_grid_generation_instruction.hpp>
#include <sgpp/combigrid/sparse_grid_generation_instructions/sparse_grid_generation_instruction.hpp>

// Grids
#include <sgpp/combigrid/grids/cross_call_operator_data_info.hpp>
#include <sgpp/combigrid/grids/deltas_sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid.hpp>
#include <sgpp/combigrid/grids/sparse_grid_core_attributes.hpp>
#include <sgpp/combigrid/grids/tensor_grid.hpp>
#include <sgpp/combigrid/grids/tensor_grid_selection.hpp>
#include <sgpp/combigrid/grids/tensor_grid_view.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data.hpp>
#include <sgpp/combigrid/miscellaneous/tensor_grid/tensor_grid_combination_technique_data_view.hpp>

// Dimension-adaptive refinement (SparseGrid::refine): indicator base class, built-in indicators,
// criteria, statistics. The indicator's view of a call (DimAdaptRefContext, DimAdaptRefBatch) is
// C++ only.
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_composite_product_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_criteria.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_interp_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_new_points_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_quad_gain_indicator.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_statistics.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_stop_reason.hpp>
#include <sgpp/combigrid/dimension_adaptive_refinement/dim_adapt_ref_tg_point_count_indicator.hpp>

// Operators (SparseGrid and DeltasSparseGrid overloads)
#include <sgpp/combigrid/operators/global_interpolation/deltas_sparse_grid_global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation.hpp>
#include <sgpp/combigrid/operators/global_interpolation/global_interpolation_options.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/deltas_sparse_grid_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation.hpp>
#include <sgpp/combigrid/operators/linear_interpolation/linear_interpolation_options.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/deltas_sparse_grid_quadrature_options.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature.hpp>
#include <sgpp/combigrid/operators/quadrature/quadrature_options.hpp>

// Operators without a grid
#include <sgpp/combigrid/operators/output_magnitudes/estimate_output_magnitudes.hpp>

// Textbook operators (SparseGrid only): plain per-tensor-grid reference implementations
#include <sgpp/combigrid/operators/textbook/textbook_global_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_linear_interpolation.hpp>
#include <sgpp/combigrid/operators/textbook/textbook_quadrature.hpp>

// Tools
