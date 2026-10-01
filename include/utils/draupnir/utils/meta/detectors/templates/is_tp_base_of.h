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

#ifndef DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_TP_BASE_OF_H
#define DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_TP_BASE_OF_H

#include <type_traits>

namespace draupnir::utils
{

/*! @struct is_tp_base_of draupnir/utils/meta/detectors/templates/is_tp_base_of.h
 *  @ingroup Utils
 *  @brief Checks whether a type publicly derives from an instantiation of a specified variadic class template.
 *  @tparam TemplateBase Class template of the form `template<typename...> class TemplateBase` to search for.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details This trait evaluates to `true` if `Derived` can be implicitly converted through pointer conversion to an instantiation
 *           of `TemplateBase` in the form `TemplateBase<Args...>`.
 *
 *           Internally, the trait performs overload resolution using `test(std::declval<Derived*>())`.
 *
 *           One overload accepts `TemplateBase<Args...>*` and returns `std::true_type`, while an ellipsis fallback overload returns
 *           `std::false_type`.
 *
 *           If a matching public and unambiguous base instantiation can be resolved, the former overload is selected and @ref value
 *           evaluates to `true`. Otherwise, the fallback overload is selected and @ref value evaluates to `false`.
 *
 * @note Detection relies on pointer conversion from `Derived*` to `TemplateBase<Args...>*`; inaccessible base classes are therefore
 *       not detected as valid matching bases.
 * @warning If `Derived` inherits from multiple distinct instantiations of `TemplateBase`, template argument deduction or overload
 *          resolution may become ambiguous.
 * @todo Tests: Add tests for this thing. */

template<template<class...> class TemplateBase, class Derived>
struct is_tp_base_of
{
private:
    template<class... Args>
    static constexpr std::true_type test(TemplateBase<Args...>*);
    static constexpr std::false_type test(...);

public:
    /*! @brief `true` if `Derived` publicly and unambiguously derives from a matching `TemplateBase<Args...>` instantiation;
     *         otherwise `false`. */
    static constexpr bool value =
        decltype(test(std::declval<Derived*>()))::value;
};


/*! @var is_tp_base_of_v
 *  @ingroup Utils
 *  @brief Convenience variable template for @ref draupnir::utils::is_tp_base_of.
 *  @tparam TemplateBase Class template of the form `template<typename...> class TemplateBase` to search for.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details Evaluates to `true` if `Derived` publicly and unambiguously derives from a matching instantiation of `TemplateBase`,
 *           and to `false` otherwise.
 *
 *           Equivalent to: `is_tp_base_of<TemplateBase, Derived>::value`. */

template<template<class...> class TemplateBase, class Derived>
inline constexpr bool is_tp_base_of_v =
    is_tp_base_of<TemplateBase, Derived>::value;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_DETECTORS_TEMPLATES_IS_TP_BASE_OF_H
