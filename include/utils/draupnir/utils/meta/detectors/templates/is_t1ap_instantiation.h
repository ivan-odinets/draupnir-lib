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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_INSTANTIATION_H
#define DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_INSTANTIATION_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_t1ap_instantiation draupnir/utils/meta/detectors/templates/is_t1ap_instantiation.h
 *  @ingroup Utils
 *  @brief Type trait that determines whether a given type is an instantiation of a specified class template accepting one type
 *         argument followed by a pack of non-type template arguments.
 *  @tparam Template Class template of the form `template<typename, auto...> class Template` to search for.
 *  @tparam T Type to inspect.
 *
 *  @details The primary template evaluates to `std::false_type`.
 *
 *           A partial specialization matches when `T` is of the form `Template<Type, Args...>` for some type argument `Type` and
 *           zero or more non-type template arguments `Args...`, and evaluates to `std::true_type`.
 *
 * @todo Tests: Add tests for this thing. */

template<template<typename, auto...> class Template, typename T>
struct is_t1ap_instantiation : std::false_type {};


/*! @struct is_t1ap_instantiation draupnir/utils/meta/detectors/templates/is_t1ap_instantiation.h
 *  @ingroup Utils
 *  @brief Partial specialization of @ref draupnir::utils::is_t1ap_instantiation for matching template instantiations.
 *  @tparam Template Class template accepting one type argument followed by a pack of non-type template arguments.
 *  @tparam Type Type argument used to instantiate `Template`.
 *  @tparam Args Non-type template arguments used to instantiate `Template`.
 *
 *  @details This specialization matches when the inspected type is exactly an instantiation of `Template` in the form
 *           `Template<Type, Args...>` and evaluates to `std::true_type`. */

template<template<typename, auto...> class Template, typename Type, auto... Args>
struct is_t1ap_instantiation<Template, Template<Type, Args...>> :
    std::true_type {};


/*! @var is_t1ap_instantiation_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_t1ap_instantiation.
 *  @tparam Template Class template of the form `template<typename, auto...> class Template` to search for.
 *  @tparam T Type to inspect.
 *
 *  @details Evaluates to `true` if `T` is an instantiation of `Template` with one type argument followed by zero or more non-type
 *           template arguments, and to `false` otherwise.
 *
 *           Equivalent to: `is_t1ap_instantiation<Template, T>::value`. */

template<template<typename, auto...> class Template, typename T>
inline constexpr bool is_t1ap_instantiation_v =
    is_t1ap_instantiation<Template, T>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_INSTANTIATION_H
