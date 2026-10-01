/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_INDEX_OF_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_INDEX_OF_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct index_of draupnir/utils/meta/extractors/index_of.h
 *  @ingroup Utils
 *  @brief Determines the zero-based index of a type in a type pack.
 *  @tparam T Type whose index is to be determined.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details Searches `Ts...` from left to right and exposes the zero-based index of the first occurrence of `T` through the
 *           inherited `std::integral_constant<std::size_t, N>::value`.
 *
 *           If `T` occurs multiple times in `Ts...`, the index of the first occurrence is returned.
 *
 *           If `T` is not present in `Ts...`, including when `Ts...` is empty, instantiation fails with a compile-time error. */

template<typename T, typename... Ts>
struct index_of;

/*! @struct index_of
 *  @ingroup Utils
 *  @brief Terminal specialization for an unsuccessful lookup.
 *  @tparam T Type being searched for.
 *
 *  @details Instantiation fails because the searched type is not present in the inspected type pack. */

template<typename T>
struct index_of<T> { static_assert(false, "The specified type is not present in the type pack."); };


/*! @struct index_of
 *  @ingroup Utils
 *  @brief Specialization for the case where the first inspected type matches the searched type.
 *  @tparam T Type being searched for.
 *  @tparam Ts Remaining types in the pack.
 *
 *  @details Evaluates to `std::integral_constant<std::size_t, 0>`. */

template<typename T, typename... Ts>
struct index_of<T, T, Ts...> : std::integral_constant<std::size_t, 0> {};


/*! @struct index_of
 *  @ingroup Utils
 *  @brief Recursive specialization for the case where the first inspected type does not match the searched type.
 *  @tparam T Type being searched for.
 *  @tparam U First inspected non-matching type.
 *  @tparam Ts Remaining types in the pack.
 *
 *  @details Continues the search in `Ts...` and increments the resulting index by one. */
template<typename T, typename U, typename... Ts>
struct index_of<T, U, Ts...> : std::integral_constant<
    std::size_t,
    1 + index_of<T, Ts...>::value
> {};

/*! @var index_of_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::index_of.
 *  @tparam T Type whose index is to be determined.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details Equivalent to: `index_of<T, Ts...>::value`.
 *
 *           Instantiation fails with a compile-time error if `T` is not present in `Ts...`. */

template<typename T, typename... Ts>
inline constexpr std::size_t index_of_v = index_of<T, Ts...>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_INDEX_OF_H
