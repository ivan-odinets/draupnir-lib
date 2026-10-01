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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_TP_INSTANTIATION_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_TP_INSTANTIATION_H

#include "draupnir/utils/meta/extractors/get_first_if.h"
#include "draupnir/utils/meta/predicates/is_tp_instantiated_as.h" // IWYU pragma: keep

namespace draupnir::utils
{

/*! @struct get_first_tp_instantiation draupnir/utils/meta/extractors/templates/get_first_tp_instantiation.h
 *  @ingroup Utils
 *  @brief Extracts the first type in a type pack that is an instantiation of a specified variadic class template.
 *  @tparam Template Class template of the form `template<typename...> class Template` to search for.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details This extractor delegates the search to @ref draupnir::utils::get_first_if using `is_tp<Template>::instantiated_as`
 *           as the predicate applied to each type in `Ts...`.
 *
 *           The inherited `type` alias resolves to the first type in `Ts...` that is an instantiation of `Template`.
 *
 *           If no type in `Ts...` is an instantiation of `Template`, including when `Ts...` is empty, instantiation fails with
 *           a compile-time error. */

template<template<typename...> class Template, typename... Ts>
struct get_first_tp_instantiation : draupnir::utils::get_first_if<
    draupnir::utils::is_tp<Template>::template instantiated_as, Ts...
> {};


/*! @typedef get_first_tp_instantiation_t
 *  @ingroup Utils
 *  @brief Convenience alias for @ref draupnir::utils::get_first_tp_instantiation::type.
 *  @tparam Template Class template of the form `template<typename...> class Template` to search for.
 *  @tparam Ts Types to inspect in declaration order.
 *
 *  @details Equivalent to: `typename get_first_tp_instantiation<Template, Ts...>::type`.
 *
 *           Instantiation fails with a compile-time error if no type in `Ts...` is an instantiation of `Template.` */

template<template<typename...> typename Template, typename... Ts>
using get_first_tp_instantiation_t =
    typename get_first_tp_instantiation<Template, Ts...>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_FIRST_TP_INSTANTIATION_H
