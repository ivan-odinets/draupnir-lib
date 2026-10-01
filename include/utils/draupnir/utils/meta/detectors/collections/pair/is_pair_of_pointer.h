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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_OF_PTR_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_OF_PTR_H

#include <bits/stl_pair.h>

namespace draupnir::utils
{

/*! @struct is_pair_of_ptr draupnir/utils/meta/detectors/collections/pair/is_pair_of_ptr.h
 *  @ingroup Utils
 *  @brief Type trait that detects whether a type is a `std::pair` whose both element types are pointers.
 *  @tparam Candidate Type used for the primary template.
 *
 *  @details The primary template inherits from `std::false_type`. A specialization for `std::pair<First, Second>` performs
 *           the actual pointer check. */

template<typename Candidate>
struct is_pair_of_ptr : std::false_type {};

/*! @struct is_pair_of_ptr<std::pair<First, Second>>
 *  @ingroup Utils
 *  @brief Specialization of @ref draupnir::utils::is_pair_of_ptr for pairs containing two pointer types.
 *  @tparam First First element type of the pair.
 *  @tparam Second Second element type of the pair.
 *
 *  @details This specialization participates only when both `First` and `Second` are pointer types and inherits from
 *           `std::true_type`. Otherwise, the primary template is used and evaluates to `false`. */

template<typename First, typename Second>
    requires(std::is_pointer_v<First> && std::is_pointer_v<Second>)
struct is_pair_of_ptr<std::pair<First,Second>> : std::true_type {};

/*! @var is_pair_of_ptr_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_pair_of_ptr.
 *  @tparam T Type to check.
 *
 *  @details Evaluates to `true` when `T` is a `std::pair` whose two element types are pointers. Evaluates to `false` otherwise. */

template<typename Candidate>
inline constexpr bool is_pair_of_ptr_v = is_pair_of_ptr<Candidate>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_OF_PTR_H
