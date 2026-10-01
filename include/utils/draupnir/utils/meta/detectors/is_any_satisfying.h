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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_IS_ANY_SATISFYING_H
#define DRAUPNIR_UTILS_META_DETECTORS_IS_ANY_SATISFYING_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_any_satisfying draupnir/utils/meta/detectors/is_any_satisfying.h
 *  @ingroup Utils
 *  @brief Checks whether at least one type in a type pack satisfies a compile-time predicate.
 *  @tparam Predicate Unary type predicate template. Must expose `Predicate<T>::value` usable as a boolean expression.
 *  @tparam Ts Types to inspect.
 *
 *  @details Evaluates to `std::true_type` if `Predicate` evaluates to `true` for at least one type in `Ts...`, and to `std::false_type`
 *           otherwise.
 *
 *           For an empty type pack, the logical OR fold evaluates to `std::false_type`. */

template<template<typename> typename Predicate, typename... Ts>
struct is_any_satisfying :
    std::bool_constant<(Predicate<Ts>::value || ...)> {};


/*! @var is_any_satisfying_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_any_satisfying.
 *  @tparam Predicate Unary type predicate template.
 *  @tparam Ts Types to inspect.
 *
 *  @details Evaluates to `true` if `Predicate` evaluates to `true` for at least one type in `Ts...`, and to `false` otherwise.
 *
 *           Equivalent to: `is_any_satisfying<Predicate, Ts...>::value`. */

template<template<typename> typename Predicate, typename... Ts>
inline constexpr bool is_any_satisfying_v =
    is_any_satisfying<Predicate, Ts...>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_IS_ANY_SATISFYING_H
