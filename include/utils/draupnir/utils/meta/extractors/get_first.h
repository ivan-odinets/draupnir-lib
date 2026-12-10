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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_H

namespace draupnir::utils
{

/*! @struct get_first draupnir/utils/meta/extractors/get_first.h
 *  @ingroup Utils
 *  @brief Extracts the first type from a type pack.
 *  @tparam Ts Types from which the first type should be extracted.
 *
 *  @details For a non-empty type pack, the nested @ref type alias resolves to the first type in `Ts...`.
 *
 *           Instantiating this extractor with an empty type pack is a compile-time error.
 *
 *           Example:
 *           @code{.cpp}
 *           static_assert(std::same_as<get_first_t<int, double, float>, int>);
 *           @endcode
 *
 * @todo Tests: Add tests for this thing. */

template<class... Ts>
struct get_first
{
    static_assert(sizeof...(Ts) > 0, "get_first requires at least one type");
};

/*! @brief Non-empty specialization of @ref get_first.
 *  @tparam First First type in the pack.
 *  @tparam Rest Remaining types in the pack.
 *
 *  @details Exposes `First` through the nested @ref type alias. */

template<class First, class... Rest>
struct get_first<First, Rest...>
{
    using type = First;
};

/*! @typedef get_first_t
 *  @brief Convenience alias for the type extracted by @ref get_first.
 *  @tparam Ts Types from which the first type should be extracted. */

template<class... Ts>
using get_first_t = get_first<Ts...>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_H
