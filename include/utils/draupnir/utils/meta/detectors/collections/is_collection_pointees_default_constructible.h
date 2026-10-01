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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_COLLECTION_POINTEES_DEFAULT_CONSTRUCTIBLE_H
#define DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_COLLECTION_POINTEES_DEFAULT_CONSTRUCTIBLE_H

#include "draupnir/utils/meta/detectors/collections/is_tuple_like_pointees_default_constructible.h"
#include "draupnir/utils/meta/detectors/collections/is_first_type_arg_pointee_default_constructible.h"

namespace draupnir::utils
{

/*! @struct is_collection_pointees_default_constructible
 *          draupnir/utils/meta/detectors/collections/is_collection_pointees_default_constructible.h
 *  @ingroup Utils
 *  @brief Type trait that detects whether pointee types associated with a collection-like type are default-constructible.
 *  @tparam Container Type to inspect.
 *
 *  @details The primary template inherits from `std::false_type`.
 *
 *           A partial specialization for class-template instantiations combines two detection strategies:
 *           - @ref draupnir::utils::is_tuple_like_pointees_default_constructible checks pointees of tuple-like element types;
 *           - @ref draupnir::utils::is_first_type_arg_pointee_default_constructible checks the pointee represented by the
 *             first template type argument.
 *
 *           The trait evaluates to `true` when either strategy succeeds and to `false` otherwise. */

template<class Container>
struct is_collection_pointees_default_constructible : std::false_type {};

/*! @struct is_collection_pointees_default_constructible<ContainerTemplate<Ts...>>
 *  @ingroup Utils
 *  @brief Partial specialization for class-template instantiations.
 *  @tparam ContainerTemplate Class template instantiated with type parameters.
 *  @tparam Ts Template argument types of `ContainerTemplate`.
 *
 *  @details Inherits from `std::true_type` when either @ref draupnir::utils::is_tuple_like_pointees_default_constructible or
 *           @ref draupnir::utils::is_first_type_arg_pointee_default_constructible evaluates to `true` for `ContainerTemplate<Ts...>`.
 *           Otherwise inherits from `std::false_type`. */

template<template<class...> class ContainerTemplate, class... Ts>
struct is_collection_pointees_default_constructible<ContainerTemplate<Ts...>> :
    std::bool_constant<
        is_tuple_like_pointees_default_constructible_v<ContainerTemplate<Ts...>> ||
        is_first_type_arg_pointee_default_constructible_v<ContainerTemplate<Ts...>>
    > {};

/*! @var is_collection_pointees_default_constructible_v
 *  @ingroup Utils
 *  @brief Convenience variable template for
 *         @ref draupnir::utils::is_collection_pointees_default_constructible.
 *  @tparam Container Type to inspect.
 *
 *  @details Evaluates to `true` when pointee default-constructibility is detected by either the tuple-like or first-template-
 *           argument strategy used by @ref draupnir::utils::is_collection_pointees_default_constructible.
 *           Evaluates to `false` otherwise. */

template<class Container>
inline constexpr bool is_collection_pointees_default_constructible_v =
    is_collection_pointees_default_constructible<Container>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_COLLECTIONS_IS_COLLECTION_POINTEES_DEFAULT_CONSTRUCTIBLE_H
