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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ONLY_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ONLY_H

#include <tuple>
#include <type_traits>

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple.h"

namespace draupnir::utils
{

/*! @struct is_tuple_containing_only draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_only.h
 *  @ingroup Utils
 *  @brief Checks whether a non-empty `std::tuple` contains only types satisfying a compile-time predicate.
 *  @tparam Predicate Unary type predicate template. Must expose `Predicate<T>::value` usable as a boolean expression.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details The primary template enforces that `Tuple` is a `std::tuple`. Passing any other type violates the contract and
 *           produces a compile-time error through `static_assert`.
 *
 *           A partial specialization for `std::tuple<Ts...>` evaluates the predicate for every tuple element type.
 *
 *           The trait evaluates to `std::true_type` only if the tuple is non-empty and every element type satisfies `Predicate`.
 *
 *           An empty `std::tuple<>` evaluates to `std::false_type`.
 *
 * @todo Tests: Add compile-fail tests for this thing. */

template<template<typename> typename Predicate, typename Tuple>
struct is_tuple_containing_only
{
    static_assert(draupnir::utils::is_tuple_v<Tuple>);
};


/*! @struct is_tuple_containing_only draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_only.h
 *  @ingroup Utils
 *  @brief Specialization of @ref draupnir::utils::is_tuple_containing_only for `std::tuple`.
 *  @tparam Predicate Unary type predicate template.
 *  @tparam Ts Types stored in the inspected `std::tuple`.
 *
 *  @details For `std::tuple<Ts...>`, this specialization evaluates to `std::true_type` if the tuple contains at least one element
 *           and `Predicate<T>::value` evaluates to `true` for every element type.
 *
 *           It evaluates to `std::false_type` if at least one element type does not satisfy `Predicate`, or if the tuple is empty. */

template<template<typename> typename Predicate, typename... Ts>
struct is_tuple_containing_only<Predicate, std::tuple<Ts...>> :
    std::bool_constant<
        (sizeof...(Ts) > 0) &&
        (Predicate<Ts>::value && ...)
    > {};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_CONTAINING_ONLY_H
