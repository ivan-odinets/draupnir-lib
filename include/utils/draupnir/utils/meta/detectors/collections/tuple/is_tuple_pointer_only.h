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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_POINTER_ONLY_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_POINTER_ONLY_H

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_only.h"

namespace draupnir::utils
{

/*! @struct is_tuple_pointer_only draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h
 *  @ingroup Utils
 *  @brief Type trait that checks whether a non-empty `std::tuple` contains pointer types only.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details This trait delegates the check to @ref draupnir::utils::is_tuple_containing_only using `std::is_pointer` as the
 *           predicate.
 *
 *           It evaluates to `std::true_type` only if `Tuple` is non-empty and every element type is a pointer type.
 *
 *           An empty `std::tuple<>` evaluates to `std::false_type`.
 *
 *           Passing a type other than `std::tuple` as `Tuple` violates the trait contract and produces a compile-time error.
 *
 * @todo Tests: Add compile-fail tests for this thing. */

template<typename Tuple>
struct is_tuple_pointer_only :
    draupnir::utils::is_tuple_containing_only<std::is_pointer, Tuple>
{
    static_assert(draupnir::utils::is_tuple_v<Tuple>);
};


/*! @var is_tuple_pointer_only_v
 *  @ingroup Utils
 *  @headerfile draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h
 *  @brief Convenience variable template for @ref draupnir::utils::is_tuple_pointer_only.
 *  @tparam Tuple `std::tuple` type to inspect.
 *
 *  @details Evaluates to `true` if `Tuple` is non-empty and all of its element types are pointer types, and to `false`  otherwise.
 *
 *           Passing a type other than `std::tuple` causes a compile-time error through the underlying @ref draupnir::utils::is_tuple_pointer_only */

template<typename Tuple>
inline constexpr bool is_tuple_pointer_only_v =
    is_tuple_pointer_only<Tuple>::value;

/*! @concept tuple_of_pointers
 *  @headerfile draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h
 *  @ingroup Utils
 *  @brief Concept satisfied by non-empty `std::tuple` types containing pointer elements only.
 *  @tparam Candidate Type to inspect.
 *
 *  @details Evaluates to `true` only if `Candidate` is a `std::tuple` and @ref draupnir::utils::is_tuple_pointer_only_v evaluates
 *           to `true`.
 *
 *           Unlike the underlying trait, passing a non-`std::tuple` type does not produce a compile-time error; the concept
 *           simply evaluates to `false`. */

template<class Candidate>
concept tuple_of_pointers =
    is_tuple_v<Candidate> &&
    is_tuple_pointer_only_v<Candidate>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_TUPLE_IS_TUPLE_POINTER_ONLY_H
