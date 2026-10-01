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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_IS_ONE_OF_H
#define DRAUPNIR_UTILS_META_DETECTORS_IS_ONE_OF_H

#include "draupnir/utils/meta/detectors/is_any_satisfying.h"
#include "draupnir/utils/meta/predicates/the_same_as.h"         // IWYU pragma: keep

namespace draupnir::utils
{

/*! @struct is_one_of draupnir/utils/meta/detectors/is_one_of.h
 *  @ingroup Utils
 *  @brief Compile‑time check whether a type appears in a variadic type list.
 *  @tparam T      The type to test.
 *  @tparam Args...  The types to check against.
 *
 *  @details `is_one_of<T, Args...>` inherits from `std::true_type` if `T` matches any of the types in `Args...`, and from
 *           `std::false_type` otherwise. This is useful for SFINAE, static_asserts and other compile‑time constraints. */

template<typename T, typename... Args>
struct is_one_of : draupnir::utils::is_any_satisfying<
    draupnir::utils::the_same<T>::template as, Args...
> {};

/*! @var is_one_of_v draupnir/utils/meta/detectors/is_one_of.h
 *  @ingroup Utils
 *  @brief Convenience constexpr variable template for @ref draupnir::utils::is_one_of. Evaluates to `true` if `T` is present
 *         in `Args...`, `false` otherwise. */

template<typename T, typename... Args>
inline constexpr bool is_one_of_v = is_one_of<T, Args...>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_IS_ONE_OF_H
