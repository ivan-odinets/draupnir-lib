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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_ENUM_OR_INTEGER_H
#define DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_ENUM_OR_INTEGER_H

#include "draupnir/utils/concepts/enum_or_integer_concept.h"

namespace draupnir::utils
{

/*! @struct is_enum_or_integer draupnir/utils/meta/detectors/type/is_enum_or_integer.h
 *  @ingroup Utils
 *  @brief Type trait that checks whether `Candidate` is either an integer type or an enum type.
 *  @tparam Candidate Type to check.
 *
 *  @details Evaluates to `std::true_type` if `Candidate` satisfies @ref draupnir::utils::enum_or_integer_concept, and to
 *           `std::false_type` otherwise.
 *
 *           Cv-qualifiers and references are handled according to the semantics of @ref draupnir::utils::enum_or_integer_concept. */

template<typename Candidate>
struct is_enum_or_integer : public std::bool_constant<
    enum_or_integer_concept<Candidate>
> {};

/*! @var is_enum_or_integer_v draupnir/utils/meta/detectors/type/is_enum_or_integer.h
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_enum_or_integer.
 *  @tparam Candidate Type to check.
 *
 *  @details Equivalent to `is_enum_or_integer<Candidate>::value`. */

template<typename T>
inline constexpr bool is_enum_or_integer_v = is_enum_or_integer<T>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_ENUM_OR_INTEGER_H
