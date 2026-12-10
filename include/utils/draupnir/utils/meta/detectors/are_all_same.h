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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_ARE_ALL_SAME_H
#define DRAUPNIR_UTILS_META_DETECTORS_ARE_ALL_SAME_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct are_all_same draupnir/utils/meta/detectors/are_all_same.h
 *  @ingroup Utils
 *  @brief Checks whether all types in a type pack are identical.
 *  @tparam Ts Types to compare.
 *
 *  @details The trait evaluates to `true` when `Ts...` contains at least one type and every type in the pack is exactly the same
 *           as the first type.
 *
 *           An empty type pack evaluates to `false`. A pack containing exactly one type evaluates to `true`.
 *
 *           Examples:
 *           @code{.cpp}
 *           static_assert(!are_all_same_v<>);
 *           static_assert( are_all_same_v<int>);
 *           static_assert( are_all_same_v<int, int, int>);
 *           static_assert(!are_all_same_v<int, double, int>);
 *           @endcode
 *
 * @todo Tests: Add tests for this thing. */

template<class... Ts>
struct are_all_same : std::false_type {};

/*! @brief Non-empty specialization of @ref are_all_same.
 *  @tparam First First type in the pack.
 *  @tparam Rest Remaining types to compare with `First`. */

template<class First, class... Rest>
struct are_all_same<First, Rest...> :
    std::bool_constant<
        (std::is_same_v<First, Rest> && ...)
    > {};

/*! @var are_all_same_v
 *  @brief Convenience variable template exposing @ref are_all_same::value.
 *  @tparam Ts Types to compare. */

template<class... Ts>
inline constexpr bool are_all_same_v =
    are_all_same<Ts...>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_ARE_ALL_SAME_H
