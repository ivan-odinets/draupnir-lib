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

#ifndef DRAUPNIR_UTILS_CONCEPTS_INTEGER_CONCEPT_H
#define DRAUPNIR_UTILS_CONCEPTS_INTEGER_CONCEPT_H

#include <type_traits>

namespace draupnir::utils
{

/*! @concept integer_concept draupnir/utils/concepts/integer_concept.h
 *  @ingroup Utils
 *  @brief Concept satisfied by supported built-in integer types.
 *  @tparam Candidate Type to check.
 *
 *  @details This concept accepts integral types recognised by `std::is_integral` after removal of cv- and reference qualifiers,
 *           except `bool`, `wchar_t`, `char8_t`, `char16_t`, and `char32_t`.
 *
 *           Ordinary character and integer types such as `char`, `signed char`, `unsigned char`, `short`, `int`, `long`, `long long`,
 *           and their unsigned counterparts are accepted. */

template<class Candidate>
concept integer_concept =
    std::is_integral_v<std::remove_cvref_t<Candidate>> &&
    !std::is_same_v<std::remove_cvref_t<Candidate>, bool> &&
    !std::is_same_v<std::remove_cvref_t<Candidate>, wchar_t> &&
    !std::is_same_v<std::remove_cvref_t<Candidate>, char8_t> &&
    !std::is_same_v<std::remove_cvref_t<Candidate>, char16_t> &&
    !std::is_same_v<std::remove_cvref_t<Candidate>, char32_t>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONCEPTS_INTEGER_CONCEPT_H
