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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_FIRST_TYPE_ARG_POINTEE_DEFAULT_CONSTRUCTIBLE_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_FIRST_TYPE_ARG_POINTEE_DEFAULT_CONSTRUCTIBLE_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_first_type_arg_pointee_default_constructible
 *          draupnir/utils/meta/detectors/collections/is_first_type_arg_pointee_default_constructible.h
 *  @ingroup Utils
 *  @brief Type trait that checks whether the first type template argument is a pointer to a default-constructible type.
 *  @tparam Container Type to inspect.
 *
 *  @details The primary template inherits from `std::false_type`.
 *
 *           A partial specialization handles class-template instantiations of the form
 *           `ContainerTemplate<First, Ts...>` and checks whether `First` is a pointer type whose pointee is
 *           default-constructible.
 *
 *  @note This trait does not verify that `Container` is actually a container. It only interprets the first type template
 *        argument as the element or value type. */

template<class Container>
struct is_first_type_arg_pointee_default_constructible : std::false_type {};

/*! @struct is_first_type_arg_pointee_default_constructible<ContainerTemplate<First, Ts...>>
 *  @ingroup Utils
 *  @brief Partial specialization for class-template instantiations with at least one type template argument.
 *  @tparam ContainerTemplate Class template instantiated with type parameters.
 *  @tparam First First template type argument, interpreted as the element or value type.
 *  @tparam Ts Remaining template type arguments.
 *
 *  @details Inherits from `std::true_type` when `First` is a pointer type and
 *           `std::remove_pointer_t<First>` is default-constructible. Otherwise inherits from `std::false_type`.
 *
 *           Additional template arguments in `Ts...` are intentionally ignored.
 *
 * @note This detection strategy is suitable for types where the first type template argument represents the contained
 *       value type, such as `std::vector<T*>`, `std::list<T*>`, or `std::set<T*>`. */

template<template <class...> class ContainerTemplate,class First, class... Ts>
struct is_first_type_arg_pointee_default_constructible<ContainerTemplate<First,Ts...>> :
    std::bool_constant<
        (std::is_pointer_v<First> && std::is_default_constructible_v<std::remove_pointer_t<First>>)
    > {};

/*! @var is_first_type_arg_pointee_default_constructible_v
 *  @ingroup Utils
 *  @brief Convenience variable template for
 *         @ref draupnir::utils::is_first_type_arg_pointee_default_constructible.
 *  @tparam Container Type to inspect.
 *
 *  @details Evaluates to `true` when the first type template argument of `Container` is a pointer whose pointee type is
 *           default-constructible. Evaluates to `false` otherwise. */

template<class Container>
inline constexpr bool is_first_type_arg_pointee_default_constructible_v =
    is_first_type_arg_pointee_default_constructible<Container>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_FIRST_TYPE_ARG_POINTEE_DEFAULT_CONSTRUCTIBLE_H
