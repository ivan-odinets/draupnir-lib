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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_TUPLE_LIKE_POINTEES_DEFAULT_CONSTRUCTIBLE_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_TUPLE_LIKE_POINTEES_DEFAULT_CONSTRUCTIBLE_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_tuple_like_pointees_default_constructible
 *          draupnir/utils/meta/detectors/collections/is_tuple_like_pointees_default_constructible.h
 *  @ingroup Utils
 *  @brief Type trait that checks whether all type template arguments are pointers to default-constructible types.
 *  @tparam Container Type to inspect.
 *
 *  @details The primary template inherits from `std::false_type`.
 *
 *           A partial specialization handles class-template instantiations of the form `ContainerTemplate<Ts...>` and checks
 *           whether every type in `Ts...` is a pointer whose pointee type is default-constructible.
 *
 * @note This trait does not verify that `Container` satisfies any tuple protocol. It only interprets all type template
 *       arguments as tuple-like element types. */

template<class Container>
struct is_tuple_like_pointees_default_constructible : std::false_type {};

/*! @struct is_tuple_like_pointees_default_constructible<ContainerTemplate<Ts...>>
 *  @ingroup Utils
 *  @brief Partial specialization for class-template instantiations whose type arguments are treated as tuple-like elements.
 *  @tparam ContainerTemplate Class template instantiated with type parameters.
 *  @tparam Ts Template argument types of `ContainerTemplate`.
 *
 *  @details Inherits from `std::true_type` when every type in `Ts...` is a pointer and each corresponding pointee type
 *           `std::remove_pointer_t<Ts>` is default-constructible. Otherwise inherits from `std::false_type`.
 *
 * @note This detection strategy is suitable for tuple-like types such as `std::tuple<...>` and `std::pair<...>`, but it also
 *       applies to any class template whose type arguments satisfy the same requirements. */

template<template <class...> class ContainerTemplate,class... Ts>
struct is_tuple_like_pointees_default_constructible<ContainerTemplate<Ts...>> :
    std::bool_constant<
        ((std::is_pointer_v<Ts> && std::is_default_constructible_v<std::remove_pointer_t<Ts>>) && ...)
    > {};

/*! @var is_tuple_like_pointees_default_constructible_v
 *  @ingroup Utils
 *  @brief Convenience variable template for
 *         @ref draupnir::utils::is_tuple_like_pointees_default_constructible.
 *  @tparam Container Type to inspect.
 *
 *  @details Evaluates to `true` when `Container` is a class-template instantiation whose type arguments are all pointers to
 *           default-constructible types. Evaluates to `false` otherwise. */

template<typename Container>
inline constexpr bool is_tuple_like_pointees_default_constructible_v =
    is_tuple_like_pointees_default_constructible<Container>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_TUPLE_LIKE_POINTEES_DEFAULT_CONSTRUCTIBLE_H
