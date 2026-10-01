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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ANY_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ANY_H

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple.h"

namespace draupnir::utils
{

/*! @struct is_tuple_containing_any draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_any.h
 *  @ingroup Utils
 *  @brief Checks whether a `std::tuple` contains at least one type satisfying a compile-time predicate.
 *  @tparam Predicate Unary type predicate template. Must expose `Predicate<T>::value` usable as a boolean expression.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details The primary template enforces that `Tuple` is a `std::tuple`. Passing any other type violates the trait contract
 *           and produces a compile-time error through `static_assert`.
 *
 *           A partial specialization for `std::tuple<Ts...>` evaluates `Predicate<T>::value` for every tuple element type and
 *           evaluates to `std::true_type` if at least one of them satisfies the predicate.
 *
 *           An empty `std::tuple<>` evaluates to `std::false_type`.
 *
 * @todo Tests: Add compile-fail tests for this thing. */

template<template<typename> typename Predicate, typename Tuple>
struct is_tuple_containing_any : std::false_type
{
    static_assert(draupnir::utils::is_tuple_v<Tuple>);
};


/*! @struct is_tuple_containing_any draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_any.h
 *  @ingroup Utils
 *  @brief Specialization of @ref draupnir::utils::is_tuple_containing_any for `std::tuple`.
 *  @tparam Predicate Unary type predicate template.
 *  @tparam Ts Types stored in the inspected `std::tuple`.
 *
 *  @details For `std::tuple<Ts...>`, this specialization evaluates to `std::true_type` if `Predicate<Ts>::value` evaluates
 *           to `true` for at least one type in `Ts...`, and to `std::false_type` otherwise.
 *
 *           For an empty tuple, the specialization evaluates to `std::false_type`. */

template<template<typename> typename Predicate, typename... Ts>
struct is_tuple_containing_any<Predicate, std::tuple<Ts...>> :
    std::bool_constant<
        (sizeof...(Ts) > 0) &&
        (Predicate<Ts>::value || ...)
    > {};


/*! @var is_tuple_containing_any_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref is_tuple_containing_any.
 *  @tparam Predicate Unary type predicate template.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details Evaluates to `true` if at least one element type of `Tuple` satisfies `Predicate`, and to `false` otherwise.
 *
 *           Passing a type other than `std::tuple` as `Tuple` causes a compile-time error through the underlying @ref
 *           draupnir::utils::is_tuple_containing_any.
 *
 *           Equivalent to: `is_tuple_containing_any<Predicate, Tuple>::value`. */

template<template<typename> typename Predicate, typename Tuple>
inline constexpr bool is_tuple_containing_any_v =
    is_tuple_containing_any<Predicate, Tuple>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ANY_H
