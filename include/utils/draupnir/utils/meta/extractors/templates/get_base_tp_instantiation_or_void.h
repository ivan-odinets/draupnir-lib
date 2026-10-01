/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_BASE_TP_INSTANTIATION_OR_VOID_H
#define DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_BASE_TP_INSTANTIATION_OR_VOID_H

#include <utility>

namespace draupnir::utils
{

/*! @struct get_base_tp_instantiation_or_void draupnir/utils/meta/extractors/templates/get_base_tp_instantiation_or_void.h
 *  @ingroup Utils
 *  @brief Extracts an instantiation of a variadic template used as a public base class, or yields `void` if no matching base
 *         can be resolved.
 *  @tparam TemplateBase Variadic class template whose instantiation is searched for among the base classes of `Derived`.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details The trait performs overload resolution for `getBase(std::declval<Derived*>())`.
 *
 *           When `Derived` publicly derives, directly or indirectly, from an instantiation `TemplateBase<Args...>`, the
 *           corresponding overload is selected and @ref type becomes that exact `TemplateBase<Args...>` instantiation.
 *
 *           If no matching base instantiation can be resolved, the fallback ellipsis overload is selected and @ref type
 *           becomes `void`.
 *
 * @note Detection relies on pointer conversion from `Derived*` to the matching `TemplateBase<Args...>*`, therefore inaccessible
 *       base classes are not detected as valid public bases.
 * @warning If `Derived` inherits from multiple distinct instantiations of `TemplateBase`, deduction or overload resolution may
 *          become ambiguous instead of yielding `void`.
 * @todo Question: Maybe it makes sense to support cv variants of Derived and non pointer types? */

template<template<typename...> class TemplateBase, class Derived>
struct get_base_tp_instantiation_or_void
{
private:
    template<class... Args>
    static TemplateBase<Args...> getBase(TemplateBase<Args...>*);
    static void getBase(...);
public:
    /*! @brief Extracted `TemplateBase<Args...>` instantiation if a matching public base exists; otherwise `void`. */
    using type = decltype(getBase(std::declval<Derived*>()));
};

/*! @ingroup Utils
 *  @brief Convenience alias for the extracted type of @ref draupnir::utils::get_base_tp_instantiation_or_void.
 *  @tparam TemplateBase Variadic class template whose instantiation is searched for.
 *  @tparam Derived Type whose inheritance hierarchy is inspected.
 *
 *  @details Resolves to the matching `TemplateBase<Args...>` instantiation when one can be extracted from `Derived`,
 *           and to `void` otherwise. */

template<template<typename...> class TemplateBase, class Derived>
using get_base_tp_instantiation_or_void_t = typename get_base_tp_instantiation_or_void<TemplateBase, Derived>::type;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_EXTRACTORS_TEMPLATES_GET_BASE_TP_INSTANTIATION_OR_VOID_H
