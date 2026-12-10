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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_STD_ARRAY_OF_H
#define DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_STD_ARRAY_OF_H

#include "draupnir/utils/concepts/std_array_of_concept.h"

namespace draupnir::utils
{

/*! @struct is_std_array_of draupnir/utils/meta/detectors/templates/is_std_array_of.h
 *  @ingroup Utils
 *  @brief Type-trait adapter for @ref draupnir::utils::std_array_of_concept.
 *  @tparam Candidate Type to inspect.
 *  @tparam Type Required element type of the array.
 *
 *  @details Evaluates to `std::true_type` when `Candidate` satisfies
 *           @ref draupnir::utils::std_array_of_concept for `Type`, and to `std::false_type` otherwise.
 *
 *           In other words, the trait evaluates to `true` when `Candidate` is an instantiation of
 *           `std::array<Type, N>` for any compile-time array size `N`.
 *
 *           The semantic definition of the check is provided by @ref draupnir::utils::std_array_of_concept;
 *           this trait exists as a conventional type-trait interface for metaprogramming contexts requiring
 *           a `std::bool_constant`-compatible type. */

template<class Candidate, class Type>
struct is_std_array_of : std::bool_constant<
    draupnir::utils::std_array_of_concept<Candidate, Type>
>{};


/*! @var is_std_array_of_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_std_array_of.
 *  @tparam Candidate Type to inspect.
 *  @tparam Type Required element type of the array.
 *
 *  @details Evaluates to `true` when `Candidate` is an instantiation of `std::array<Type, N>` for any compile-time
 *           array size `N`, and to `false` otherwise.
 *
 *           Equivalent to: `is_std_array_of<Candidate, Type>::value`. */

template<class Candidate, class Type>
inline constexpr bool is_std_array_of_v =
    is_std_array_of<Candidate, Type>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_STD_ARRAY_OF_H
