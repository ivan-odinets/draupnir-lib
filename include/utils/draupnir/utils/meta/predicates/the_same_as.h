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

#ifndef DRAUPNIR_UTILS_META_PREDICATES_THE_SAME_AS_H
#define DRAUPNIR_UTILS_META_PREDICATES_THE_SAME_AS_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct the_same draupnir/utils/meta/predicates/the_same_as.h
 *  @ingroup Utils
 *  @brief Builds a unary predicate that checks for equality with a fixed type.
 *  @tparam Type Reference type to compare against.
 *  @details Given a `Type`, this helper defines a nested template `as<Other>` which is a `std::is_same<Type, Other>`. */

template<class Type>
struct the_same {
    template<class Other>
    struct as : std::is_same<Type,Other> {};
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_PREDICATES_THE_SAME_AS_H
