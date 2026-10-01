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

#ifndef DRAUPNIR_UTILS_CONSTRUCTION_CREATE_ZERO_VALUE_H
#define DRAUPNIR_UTILS_CONSTRUCTION_CREATE_ZERO_VALUE_H

#include <type_traits>

namespace draupnir::utils
{

/*! @brief Constructs a zero/value-initialized value for type `T`.
 *  @headerfile draupnir/utils/construction/create_zero_value.h
 *  @ingroup Utils
 *  @tparam T Type to construct.
 *  @return A zero/value-initialized value of type `T`.
 *
 *  @details The returned value depends on the type category:
 *           - pointer types -> `nullptr`;
 *           - arithmetic types -> `T{0}`;
 *           - `std::pair` -> both elements are initialized recursively;
 *           - `std::tuple` -> all elements are initialized recursively;
 *           - other types -> value-initialized using `T{}`.
 * @todo Question: Do we need this function? Maybe return instead of nullptr new T for pointers? */

template<typename T>
[[nodiscard]] inline T create_zero_value() {
    static_assert(std::is_default_constructible_v<T>, "T must be default constructable.");
    return T{};
}

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONSTRUCTION_CREATE_ZERO_VALUE_H
