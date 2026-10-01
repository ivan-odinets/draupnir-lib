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

#ifndef DRAUPNIR_UTILS_META_CONDITIONAL_TYPE_OR_VOID_H
#define DRAUPNIR_UTILS_META_CONDITIONAL_TYPE_OR_VOID_H

namespace draupnir::utils
{

/*! @struct type_or_void draupnir/utils/meta/conditional/type_or_void.h
 *  @brief Returns `Type` if the boolean condition is `true`, otherwise returns `void`. The selected type is exposed through
 *         the nested alias `result`
 *  @tparam GetOrNot Compile-time boolean controlling the resulting type.
 *  @tparam Type Type to return when `GetOrNot == true`. */

template<bool GetOrNot, class Type>
struct type_or_void;

/*! @brief Specialization of `type_or_void` returning `Type`. */
template<class Type>
struct type_or_void<true, Type> { using result = Type; };

/*! @brief Specialization of `type_or_void` returning `void`. */
template<class Type>
struct type_or_void<false, Type> { using result = void; };

/*! @brief Convenience alias for `type_or_void::result`.
 *  @tparam GetOrNot Compile-time boolean controlling the resulting type.
 *  @tparam Type Type to return when `GetOrNot == true`. */
template<bool GetOrNot, class Type>
using type_or_void_t = type_or_void<GetOrNot,Type>::result;

}; // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_CONDITIONAL_TYPE_OR_VOID_H
