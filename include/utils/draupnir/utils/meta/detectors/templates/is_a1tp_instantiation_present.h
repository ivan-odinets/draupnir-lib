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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_A1TP_INSTANTIATION_PRESENT_H
#define DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_A1TP_INSTANTIATION_PRESENT_H

#include "draupnir/utils/meta/detectors/is_any_satisfying.h"
#include "draupnir/utils/meta/predicates/is_a1tp_instantiated_as.h"  // IWYU pragma: keep

namespace draupnir::utils
{

/*! @struct is_a1tp_instantiation_present draupnir/utils/meta/detectors/templates/is_a1tp_instantiation_present.h
 *  @ingroup Utils
 *  @brief Checks whether at least one type in a type pack is an instantiation of a specified class template.
 *  @tparam Template Class template of the form `template<auto, typename...> class Template` to search for.
 *  @tparam Args Types to inspect.
 *
 *  @details This trait delegates the check to @ref draupnir::utils::is_any_satisfying using `is_a1tp<Template>::instantiated_as`
 *           as the predicate applied to each type in `Args...`.
 *
 *           It evaluates to `std::true_type` if at least one type in `Args...` is an instantiation of `Template` with one non-type
 *           template argument followed by zero or more type arguments.
 *
 *           If no inspected type matches `Template`, the trait evaluates to `std::false_type`.
 *
 *           An empty type pack also evaluates to `std::false_type`. */

template<template<auto, class...> typename Template, typename... Args>
struct is_a1tp_instantiation_present : draupnir::utils::is_any_satisfying<
    draupnir::utils::is_a1tp<Template>::template instantiated_as, Args...
> {};


/*! @var is_a1tp_instantiation_present_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_a1tp_instantiation_present.
 *  @tparam Template Class template of the form `template<auto, typename...> class Template` to search for.
 *  @tparam Args Types to inspect.
 *
 *  @details Evaluates to `true` if at least one type in `Args...` is an instantiation of `Template`, and to `false` otherwise.
 *
 *           An empty type pack evaluates to `false`.
 *
 *           Equivalent to: `is_a1tp_instantiation_present<Template, Args...>::value`. */

template<template<auto, class...> typename Template, typename... Args>
inline constexpr bool is_a1tp_instantiation_present_v =
    is_a1tp_instantiation_present<Template, Args...>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_A1TP_INSTANTIATION_PRESENT_H
