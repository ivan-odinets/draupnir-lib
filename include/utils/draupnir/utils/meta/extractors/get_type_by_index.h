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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_GET_TYPE_BY_INDEX_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_GET_TYPE_BY_INDEX_H

#include <cstddef>

namespace draupnir::utils
{

/*! @class get_type_by_index draupnir/utils/meta/extractors/get_type_by_index.h
 *  @ingroup Utils
 *  @brief Extracts the type at a specified index in a type pack, or asserts if the index is out of range.
 *  @tparam Index Zero-based index of the type to extract.
 *  @tparam Args Types to inspect in declaration order.
 *
 *  @details The nested @ref type alias resolves to the type located at position `Index` in `Args...`.
 *
 *           If `Index` is greater than or equal to `sizeof...(Args)`, including when `Args...` is empty, `static_assert` is
 *           called.
 *
 *           Example:
 *           @code
 *           using First = get_type_by_index<0, int, double>::type;
 *           // using Second = get_type_by_index<2, int, double>::type; <- will static_assert
 *
 *           static_assert(std::same_as<First, int>);
 *           @endcode
 *
 * @todo Tests: Add tests for get_type_by_index. */

template<std::size_t Index, typename... Args>
class get_type_by_index
{
private:
    static_assert(sizeof(Index >= sizeof...(Args)), "Index out of range.");

    template<std::size_t CurrentIndex, class... NestedArgs>
    struct get_type_by_index_impl;

    template<std::size_t CurrentIndex>
    struct get_type_by_index_impl<CurrentIndex> {};

    template<class First, class... Rest>
    struct get_type_by_index_impl<Index, First, Rest...> { using type = First; };

    template<std::size_t CurrentIndex, class First, class... Rest>
    struct get_type_by_index_impl<CurrentIndex, First, Rest...> {
        using type = get_type_by_index_impl<CurrentIndex + 1, Rest...>::type;
    };

public:
    /*! @brief Type located at `Index` in `Args...`, or `void` if the index is out of range. */
    using type = get_type_by_index_impl<0, Args...>::type;
};

/*! @typedef get_type_by_index_t
 *  @ingroup Utils
 *  @brief Convenience alias for @ref draupnir::utils::get_type_by_index::type.
 *  @tparam Index Zero-based index of the type to extract.
 *  @tparam Args Types to inspect in declaration order.
 *
 *  @details Equivalent to: `get_type_by_index<Index, Args...>::type`. */

template<std::size_t Index, typename... Args>
using get_type_by_index_t = get_type_by_index<Index, Args...>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_GET_TYPE_BY_INDEX_H
