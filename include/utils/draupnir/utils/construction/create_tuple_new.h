/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_UTILS_CONSTRUCTION_CREATE_TUPLE_NEW_H
#define DRAUPNIR_UTILS_CONSTRUCTION_CREATE_TUPLE_NEW_H

#include <type_traits>

#include "draupnir/utils/meta/detectors/collections/is_tuple_like_pointees_default_constructible.h"
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h"

namespace draupnir::utils
{

/*! @brief Creates a tuple of dynamically allocated default-initialized objects.
 *  @headerfile draupnir/utils/construction/create_tuple_new.h
 *  @ingroup Utils
 *  @tparam Tuple A tuple type whose elements are all pointer types.
 *  @return A tuple of dynamically allocated, default-initialized objects.
 *
 *  @details Given a tuple type where each element is a pointer type (e.g., `std::tuple<int*, double*>`), this function
 *           returns a tuple of pointers, where each pointer points to a new default-constructed instance of the pointed-to
 *           type.
 *
 *           Memory is allocated using `new`, and it is the caller's responsibility to delete the objects afterwards.
 * @todo Feature: Handle cases when one of the operators `new` is throwing exception. Two overloads: one for nothrow constructors
 *       and second - with cleanup of created objects and rethrowing exception further.
 * @todo User-friendliness: Provide type name when sth is wrong during compilation. */

template<tuple_of_pointers Tuple>
[[nodiscard]] inline Tuple create_tuple_new() {
    if constexpr (is_tuple_like_pointees_default_constructible_v<Tuple>) {
        return [&]<std::size_t... I>(std::index_sequence<I...>) {
            return Tuple{
                new std::remove_pointer_t<
                    std::tuple_element_t<I, Tuple>
                    >()...
            };
        }(std::make_index_sequence<std::tuple_size_v<Tuple>>{});
    } else {
        static_assert(is_tuple_like_pointees_default_constructible_v<Tuple>,
            "Provided tuple contains one or more pointers to objects which can not be dafult constructed (using new T).");
        return Tuple{};
    }
}

} // draupnir::utils

#endif // DRAUPNIR_UTILS_CONSTRUCTION_CREATE_TUPLE_NEW_H
