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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_A1TP_INSTANTIATION_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_A1TP_INSTANTIATION_H

#include "draupnir/utils/meta/extractors/get_first_if.h"
#include "draupnir/utils/meta/predicates/is_a1tp_instantiated_as.h" // IWYU pragma: keep

namespace draupnir::utils
{

/*! @struct get_first_a1tp_instantiation draupnir/utils/meta/extractors/templates/get_first_a1tp_instantiation.h
 *  @ingroup Utils
 *  @brief Extracts the first type in a type pack that is an instantiation of a specified class template.
 *  @tparam Template Class template of the form `template<auto, typename...> class Template` to search for.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details This extractor delegates the search to @ref draupnir::utils::get_first_if using `is_a1tp<Template>::instantiated_as`
 *           as the predicate applied to each type in `Ts...`.
 *
 *           The inherited `type` alias resolves to the first type in `Ts...` that is an instantiation of `Template` with one
 *           non-type template argument followed by zero or more type arguments.
 *
 *           If no type in `Ts...` is an instantiation of `Template`, including when `Ts...` is empty, instantiation fails with a
 *           compile-time error. */

template<template<auto, typename...> class Template, class... Ts>
struct get_first_a1tp_instantiation : draupnir::utils::get_first_if<
    is_a1tp<Template>::template instantiated_as, Ts...
> {};

/*! @typedef get_first_a1tp_instantiation_t
 *  @ingroup Utils
 *  @brief Convenience alias for @ref draupnir::utils::get_first_a1tp_instantiation::type.
 *  @tparam Template Class template of the form `template<auto, typename...> class Template` to search for.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details Equivalent to: `typename get_first_a1tp_instantiation<Template, Ts...>::type`.
 *
 *           Instantiation fails with a compile-time error if no type in `Ts...` is an instantiation of `Template`. */

template<template<auto, typename...> class Template, class... Ts>
using get_first_a1tp_instantiation_t =
    typename get_first_a1tp_instantiation<Template, Ts...>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_A1TP_INSTANTIATION_H
