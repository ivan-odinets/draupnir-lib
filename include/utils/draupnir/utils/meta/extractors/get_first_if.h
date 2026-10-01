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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_IF_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_IF_H

namespace draupnir::utils
{

/*! @class get_first_if draupnir/utils/meta/extractors/get_first_if.h
 *  @ingroup Utils
 *  @brief Extracts the first type in a type pack satisfying a specified compile-time predicate.
 *  @tparam Predicate Unary type predicate template. Must expose `Predicate<T>::value` usable as a boolean expression.
 *  @tparam Args Types to inspect in declaration order.
 *
 *  @details Types in `Args...` are inspected from left to right.
 *
 *           The nested @ref type alias resolves to the first type `T` for which `Predicate<T>::value` evaluates to `true`.
 *
 *           If no type in `Args...` satisfies `Predicate`, including when `Args...` is empty, instantiation fails with a
 *           compile-time error. */

template<template<class> class Predicate, class... Args>
class get_first_if
{
private:
    template<class Unused, class... NestedArgs>
    struct get_first_if_impl;

    template<class Unused>
    struct get_first_if_impl<Unused> {
        static_assert(false, "No type satisfies the specified predicate.");
    };

    template<class Unused, class First, class... Rest>
        requires(Predicate<First>::value)
    struct get_first_if_impl<Unused, First, Rest...> {
        using type = First;
    };

    template<class Unused, class First, class... Rest>
        requires(!Predicate<First>::value)
    struct get_first_if_impl<Unused, First, Rest...> {
        using type = typename get_first_if_impl<Unused, Rest...>::type;
    };

public:
    /*! @brief First type in `Args...` satisfying `Predicate`.
     *  @details Instantiation fails with a compile-time error if no such type exists. */
    using type = typename get_first_if_impl<void, Args...>::type;
};

/*! @typedef get_first_if_t
 *  @ingroup Utils
 *  @brief Convenience alias for @ref draupnir::utils::get_first_if::type.
 *  @tparam Predicate Unary type predicate template.
 *  @tparam Args Types to inspect in declaration order.
 *
 *  @details Equivalent to: `typename get_first_if<Predicate, Args...>::type`.
 *
 *           Instantiation fails with a compile-time error if no type in `Args...` satisfies `Predicate`. */

template<template<class> class Predicate, class... Args>
using get_first_if_t = typename get_first_if<Predicate, Args...>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_GET_FIRST_IF_H
