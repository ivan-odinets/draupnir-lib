/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_TP_INSTANTIATION_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_TP_INSTANTIATION_H

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_any.h"
#include "draupnir/utils/meta/predicates/is_tp_instantiated_as.h" // IWYU pragma: keep

namespace draupnir::utils
{

/*! @struct is_tuple_containing_tp_instantiation draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_tp_instantiation.h
 *  @ingroup Utils
 *  @brief Checks whether a `std::tuple` contains at least one instantiation of a specified variadic class template.
 *  @tparam Template Class template of the form `template<typename...> class Template` to search for.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details This trait delegates the check to @ref draupnir::utils::is_tuple_containing_any using `is_tp<Template>::instantiated_as`
 *           as the predicate applied to each tuple element type.
 *
 *           It evaluates to `std::true_type` if at least one element type in `Tuple` is an instantiation of `Template`, and to
 *           `std::false_type` otherwise.
 *
 *           An empty tuple evaluates to `std::false_type`.
 *
 *           Passing a type other than `std::tuple` as `Tuple` violates the contract and produces a compile-time error.
 *
 *  @todo Tests: Add compile-fail tests for this thing. */

template<template<typename...> typename Template, typename Tuple>
struct is_tuple_containing_tp_instantiation : draupnir::utils::is_tuple_containing_any<
    is_tp<Template>::template instantiated_as, Tuple
> {
    static_assert(draupnir::utils::is_tuple_v<Tuple>);
};

/*! @var is_tuple_containing_tp_instantiation_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_tuple_containing_tp_instantiation.
 *  @tparam Template Class template of the form `template<typename...> class Template` to search for.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details Evaluates to `true` if `Tuple` contains at least one element type that is an instantiation of `Template`, and to
 *           `false` otherwise.
 *
 *           Passing a type other than `std::tuple` as `Tuple` produces a compile-time error.
 *
 *           Equivalent to: `is_tuple_containing_tp_instantiation<Template, Tuple>::value`. */

template<template<typename...> typename Template, typename Tuple>
inline constexpr bool is_tuple_containing_tp_instantiation_v =
    is_tuple_containing_tp_instantiation<Template, Tuple>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_TP_INSTANTIATION_H
