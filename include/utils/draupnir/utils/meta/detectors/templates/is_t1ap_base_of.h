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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_BASE_OF_H
#define DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_BASE_OF_H

#include <type_traits>
#include <utility>

namespace draupnir::utils
{

/*! @struct is_t1ap_base_of draupnir/utils/meta/detectors/templates/is_t1ap_base_of.h
 *  @ingroup Utils
 *  @brief Checks whether a type publicly derives from an instantiation of a specified class template accepting one type argument
 *         followed by zero or more non-type template arguments.
 *  @tparam TemplateBase Class template of the form `template<typename, auto...> class TemplateBase` to search for.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details The trait performs overload resolution using a pointer to `Derived`.
 *
 *           If `Derived*` can be converted to a pointer to an instantiation of the form `TemplateBase<T, Values...>`, the corresponding
 *           overload is selected and @ref value evaluates to `true`.
 *
 *           If no matching base instantiation can be resolved, the fallback ellipsis overload is selected and @ref value evaluates
 *           to `false`.
 *
 * @note Detection relies on pointer conversion from `Derived*` to a matching `TemplateBase<T, Values...>*`. Inaccessible base classes
 *       are therefore not detected as valid matching bases.
 * @warning If `Derived` inherits from multiple distinct matching instantiations of @p TemplateBase, template argument deduction or
 *          overload resolution may become ambiguous.
 * @todo Tests: Add tests for this thing. */

template<template<class, auto...> class TemplateBase, class Derived>
struct is_t1ap_base_of
{
private:
    template<class T, auto... Values>
    static constexpr std::true_type test(TemplateBase<T, Values...>*);
    static constexpr std::false_type test(...);

public:
    /*! @brief `true` if `Derived` derives from a matching instantiation of `TemplateBase`; otherwise `false`. */
    static constexpr bool value = decltype(test(std::declval<Derived*>()))::value;
};


/*! @var is_t1ap_base_of_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_t1ap_base_of.
 *  @tparam TemplateBase Class template of the form `template<typename, auto...> class TemplateBase` to search for.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details Evaluates to `true` if `Derived` derives from a matching instantiation of `TemplateBase`, and to `false` otherwise.
 *
 *           Equivalent to: `is_t1ap_base_of<TemplateBase, Derived>::value`. */

template<template<class, auto...> class TemplateBase, class Derived>
inline constexpr bool is_t1ap_base_of_v = is_t1ap_base_of<TemplateBase, Derived>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_T1AP_BASE_OF_H
