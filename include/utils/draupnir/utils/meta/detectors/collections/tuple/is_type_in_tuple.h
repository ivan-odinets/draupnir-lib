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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TYPE_IN_TUPLE_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TYPE_IN_TUPLE_H

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple.h"
#include "draupnir/utils/meta/detectors/is_one_of.h"

namespace draupnir::utils
{

/*! @struct is_type_in_tuple draupnir/utils/meta/detectors/collections/tuple/is_type_in_tuple.h
 *  @ingroup Utils
 *  @brief Compile-time check whether a type appears in a `std::tuple`.
 *  @tparam T Type to search for.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details The primary template enforces that `Tuple` is a `std::tuple`. Passing any other type violates the trait contract
 *           and produces a compile-time error through `static_assert`.
 *
 *           A partial specialization for `std::tuple<Ts...>` checks whether `T` exactly matches at least one of the tuple
 *           element types.
 *
 * @todo Tests: Add compile-fail tests for this thing. */

template<typename T, typename Tuple>
struct is_type_in_tuple : std::false_type
{
    static_assert(draupnir::utils::is_tuple_v<Tuple>);
};


/*! @struct is_type_in_tuple draupnir/utils/meta/detectors/collections/tuple/is_type_in_tuple.h
 *  @ingroup Utils
 *  @brief Specialization of @ref is_type_in_tuple for `std::tuple`.
 *  @tparam T Type to search for.
 *  @tparam Ts Types contained in the inspected `std::tuple`.
 *
 *  @details For `std::tuple<Ts...>`, this specialization inherits from @ref draupnir::utils::is_one_of instantiated with
 *           `T` and all tuple element types.
 *
 *           It therefore evaluates to `std::true_type` if `T` exactly matches at least one type in `Ts...`, and to
 *           `std::false_type` otherwise. */

template<typename T, typename... Ts>
struct is_type_in_tuple<T, std::tuple<Ts...>> :
    draupnir::utils::is_one_of<T, Ts...> {};

/*! @var is_type_in_tuple_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref is_type_in_tuple.
 *  @tparam T Type to search for.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details Evaluates to `true` if `Tuple` contains `T` as one of its element types, and to `false` otherwise.
 *
 *           Passing a type other than `std::tuple` as `Tuple` causes a compile-time error through the underlying @ref
 *           draupnir::utils::is_type_in_tuple trait.
 *
 *           Equivalent to: `is_type_in_tuple<T, Tuple>::value`. */

template<typename T, typename Tuple>
inline constexpr bool is_type_in_tuple_v =
    is_type_in_tuple<T, Tuple>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TYPE_IN_TUPLE_H
