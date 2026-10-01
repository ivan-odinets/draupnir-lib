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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_INTEGER_H
#define DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_INTEGER_H

#include "draupnir/utils/concepts/integer_concept.h"

namespace draupnir::utils
{

/*! @struct is_integer draupnir/utils/meta/detectors/type/is_integer.h
 *  @ingroup Utils
 *  @brief Type trait counterpart of @ref draupnir::utils::integer_concept.
 *  @tparam Candidate Type to check.
 *
 *  @details Inherits from `std::true_type` when `Candidate` satisfies @ref draupnir::utils::integer_concept and from `std::false_type`
 *           otherwise.
 *
 *           Supported integer types include `char`, `signed char`, `unsigned char`, `short`, `unsigned short`, `int`, `unsigned int`,
 *           `long`, `unsigned long`, `long long`, and `unsigned long long`.
 *
 *           `bool`, `wchar_t`, `char8_t`, `char16_t`, `char32_t`, floating-point types, enum types, and user-defined integer wrappers
 *           are not accepted.
 *
 * @note cv-qualification and reference qualifiers are ignored by @ref draupnir::utils::integer_concept. */

template<typename Candidate>
struct is_integer : std::bool_constant<integer_concept<Candidate>> {};

/*! @var is_integer_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_integer.
 *  @tparam T Type to check.
 *
 *  @details Evaluates to `true` when `Candidate` satisfies @ref draupnir::utils::integer_concept. Evaluates to `false` otherwise. */

template<typename Candidate>
inline constexpr bool is_integer_v = is_integer<Candidate>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TYPE_IS_INTEGER_H
