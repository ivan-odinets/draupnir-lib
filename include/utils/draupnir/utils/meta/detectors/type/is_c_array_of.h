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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_C_ARRAY_OF_H
#define DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_C_ARRAY_OF_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_c_array_of draupnir/utils/meta/detectors/type/is_c_array_of.h
 *  @ingroup Utils
 *  @brief Type trait that detects whether a type is a C-style array with elements of the specified type.
 *  @tparam Candidate Type to check.
 *  @tparam Element Expected array element type.
 *
 *  @details Inherits from `std::true_type` when `Candidate`, after removal of cv- and reference qualifiers, is a C-style array
 *           whose element type, after removal of cv-qualification, is exactly `Element`. Otherwise inherits from `std::false_type`.
 *
 * @note The array extent is ignored. */

template<typename Candidate, typename Element>
struct is_c_array_of : public std::bool_constant<
    std::is_array_v<std::remove_cvref_t<Candidate>> &&
    std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_cvref_t<Candidate>>>,Element>
> {};

/*! @var is_c_array_of_v draupnir/utils/meta/detectors/type/is_c_array_of.h
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_c_array_of.
 *  @tparam Candidate Type to check.
 *  @tparam Element Expected array element type.
 *
 *  @details Evaluates to `true` when `Candidate` is a C-style array whose element type matches `Element` according to
 *           @ref draupnir::utils::is_c_array_of. Evaluates to `false` otherwise. */

template<typename Candidate, typename Element>
inline constexpr bool is_c_array_of_v = is_c_array_of<Candidate, Element>::value;

/*! @concept c_array_of_concept draupnir/utils/meta/detectors/type/is_c_array_of.h
 *  @ingroup Utils
 *  @brief Concept satisfied by C-style arrays with the specified element type.
 *  @tparam Candidate Type to check.
 *  @tparam Element Expected array element type.
 *
 *  @details This concept is satisfied when `Candidate` is a C-style array and its element type matches `Element` according
 *           to @ref draupnir::utils::is_c_array_of.
 *
 *           References and cv-qualification are handled by @ref is_c_array_of. */

template<class Candidate, class Element>
concept c_array_of_concept = is_c_array_of_v<Candidate, Element>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_C_ARRAY_OF_H
