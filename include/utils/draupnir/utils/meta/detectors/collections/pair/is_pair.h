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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_H

#include <utility>

namespace draupnir::utils
{

/*! @struct is_pair draupnir/utils/meta/detectors/collections/pair/is_pair.h
 *  @ingroup Utils
 *  @brief Type trait that detects whether a type is a `std::pair`.
 *  @tparam Candidate Type to check.
 *
 *  @details The primary template inherits from `std::false_type`. A specialization for `std::pair<First, Second>` inherits
 *           from `std::true_type`. */

template<typename Candidate>
struct is_pair : std::false_type {};

/*! @struct is_pair<std::pair<First, Second>>
 *  @ingroup Utils
 *  @brief Specialization of @ref draupnir::utils::is_pair for `std::pair`.
 *  @tparam First First element type of the pair.
 *  @tparam Second Second element type of the pair.
 *
 *  @details Matches any `std::pair<First, Second>` and inherits from `std::true_type`. */

template<typename First, typename Second>
struct is_pair<std::pair<First, Second>> : std::true_type {};

/*! @var is_pair_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_pair.
 *  @tparam Candidate Type to check.
 *
 *  @details Evaluates to `true` when `T` is a specialization of `std::pair`. Evaluates to `false` otherwise. */

template<typename Candidate>
inline constexpr bool is_pair_v = is_pair<Candidate>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_PAIR_IS_PAIR_H
