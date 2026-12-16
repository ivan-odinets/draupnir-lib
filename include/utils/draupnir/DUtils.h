/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2026 Ivan Odinets <i_odinets@protonmail.com>
 *
 * This file is part of draupnir-lib
 *
 * draupnir-lib is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 *
 * draupnir-lib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with draupnir-lib; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 *
 */

#ifndef DRAUPNIR_UTILS_DUTILS_H
#define DRAUPNIR_UTILS_DUTILS_H

/*! @file draupnir/DUtils.h
 *  @ingroup Utils
 *  @brief Stable public umbrella header for the Draupnir Utils module.
 *
 *  @details Re-exports the public concepts, metaprogramming utilities, type wrappers, flags, construction helpers,
 *           diagnostics, and other general-purpose facilities provided by @ref Utils.
 *
 *           External users should prefer including this header instead of individual `draupnir/utils/...` headers. */

// Global
#include "draupnir/DraupnirGlobal.h" // IWYU pragma: keep

// Concepts
#include "draupnir/utils/concepts/constructibility_concepts.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/enum_concept.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/enum_or_integer_concept.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/enum_or_integer_like_concept.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/integer_concept.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/integer_like_concept.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/operator_concepts.h" // IWYU pragma: keep
#include "draupnir/utils/concepts/std_array_of_concept.h" // IWYU pragma: keep

// Construction
#include "draupnir/utils/construction/create_tuple_new.h" // IWYU pragma: keep

// Diagnostics
#include "draupnir/utils/diagnostics/type_name.h" // IWYU pragma: keep

// Enum
#include "draupnir/utils/enum/advance_enum.h" // IWYU pragma: keep

// Flags
#include "draupnir/utils/flags/flags.h" // IWYU pragma: keep

// Mapping
#include "draupnir/utils/mappings/value_token_mapping_template.h" // IWYU pragma: keep

// Meta
#include "draupnir/utils/meta/type_list.h" // IWYU pragma: keep
#include "draupnir/utils/meta/type_qualifiers_helpers.h" // IWYU pragma: keep

// Meta -> Conditional
#include "draupnir/utils/meta/conditional/type_if.h" // IWYU pragma: keep
#include "draupnir/utils/meta/conditional/type_or_void.h" // IWYU pragma: keep

// Meta -> Detectors
#include "draupnir/utils/meta/detectors/is_any_satisfying.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/is_one_of.h" // IWYU pragma: keep

// Meta -> Detectors -> Collections
#include "draupnir/utils/meta/detectors/collections/is_collection_pointees_default_constructible.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/is_first_type_arg_pointee_default_constructible.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/is_tuple_like_pointees_default_constructible.h" // IWYU pragma: keep

// Meta -> Detectors -> Collections -> Pair
#include "draupnir/utils/meta/detectors/collections/pair/is_pair.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/pair/is_pair_of_pointer.h" // IWYU pragma: keep

// Meta -> Detectors -> Collections -> Tuple
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_any.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_only.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_tp_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/collections/tuple/is_type_in_tuple.h" // IWYU pragma: keep

// Meta -> Detectors -> Templates
#include "draupnir/utils/meta/detectors/templates/is_a1tp_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_a1tp_instantiation_present.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_a2_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_ap_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_std_array_of.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_t1a1_base_of.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_t1a1_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_t1ap_base_of.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_t1ap_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_tp_base_of.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation_present.h" // IWYU pragma: keep

// Meta -> Extractors
#include "draupnir/utils/meta/extractors/get_first.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/get_first_if.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/get_first_if_or_void.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/get_type_by_index.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/get_type_by_index_or_void.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/index_of.h" // IWYU pragma: keep

// Meta -> Extractors -> Templates
#include "draupnir/utils/meta/extractors/templates/get_first_a1tp_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/templates/get_first_tp_instantiation.h" // IWYU pragma: keep
#include "draupnir/utils/meta/extractors/templates/get_base_tp_instantiation_or_void.h" // IWYU pragma: keep

// Meta -> Macro
#include "draupnir/utils/meta/macro/compile_time_class.h" // IWYU pragma: keep
#include "draupnir/utils/meta/macro/concept_adapter.h" // IWYU pragma: keep
#include "draupnir/utils/meta/macro/expression_detection_macros.h" // IWYU pragma: keep
#include "draupnir/utils/meta/macro/sfinae_detector_macro.h" // IWYU pragma: keep

// Meta -> Predicates
#include "draupnir/utils/meta/predicates/is_a1tp_instantiated_as.h" // IWYU pragma: keep
#include "draupnir/utils/meta/predicates/is_a2_instantiated_as.h" // IWYU pragma: keep
#include "draupnir/utils/meta/predicates/is_ap_instantiated_as.h" // IWYU pragma: keep
#include "draupnir/utils/meta/predicates/is_tp_instantiated_as.h" // IWYU pragma: keep
#include "draupnir/utils/meta/predicates/the_same_as.h" // IWYU pragma: keep

// Meta -> Transformations
#include "draupnir/utils/meta/transformations/filter_if.h" // IWYU pragma: keep
#include "draupnir/utils/meta/transformations/remove_duplicates.h" // IWYU pragma: keep
#include "draupnir/utils/meta/transformations/tuple_like_merge.h" // IWYU pragma: keep
#include "draupnir/utils/meta/transformations/variadic_template_from_array.h" // IWYU pragma: keep

// RAII
#include "draupnir/utils/raii/tuple_pointer_guard.h" // IWYU pragma: keep

// Type Wrappers
#include "draupnir/utils/type_wrappers/fixed_string.h" // IWYU pragma: keep
#include "draupnir/utils/type_wrappers/integer_wrapper.h" // IWYU pragma: keep

#endif // DRAUPNIR_UTILS_DUTILS_H
