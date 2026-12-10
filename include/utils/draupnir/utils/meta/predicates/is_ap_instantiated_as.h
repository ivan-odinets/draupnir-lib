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

#ifndef DRAUPNIR_UTILS_META_PREDICATES_IS_AP_INSTANTIATED_AS_H
#define DRAUPNIR_UTILS_META_PREDICATES_IS_AP_INSTANTIATED_AS_H

#include "draupnir/utils/meta/detectors/templates/is_ap_instantiation.h"

namespace draupnir::utils
{

/*! @struct is_ap draupnir/utils/meta/predicates/is_ap_instantiated_as.h
 *  @ingroup Utils
 *  @brief Adapts a class template into a unary type predicate that checks whether a type is an instantiation of that template.
 *  @tparam AutoTemplate Class template of the form `template<auto...> class AutoTemplate`.
 *
 *  @details This adapter is intended for APIs expecting a unary type predicate of the form `template<typename> class Predicate`.
 *
 *           For the specified `AutoTemplate`, the nested @ref instantiated_as predicate checks whether a candidate type is an
 *           instantiation of `AutoTemplate`.
 *
 *           `is_ap<AutoTemplate>::instantiated_as<T>` delegates directly to @ref draupnir::utils::is_ap_instantiation with
 *           `AutoTemplate` and `T`. */

template<template<auto...> class AutoTemplate>
struct is_ap
{
    /*! @struct instantiated_as
     *  @brief Unary type predicate that checks whether a type is an instantiation of the adapted template.
     *  @tparam T Type to inspect.
     *  @details Inherits from `is_ap_instantiation<AutoTemplate, T>` and therefore evaluates to `std::true_type` when `T` is
     *           an instantiation of `AutoTemplate`, and to `std::false_type` otherwise. */
    template<class T>
    struct instantiated_as : draupnir::utils::is_ap_instantiation<AutoTemplate, T> {};
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_PREDICATES_IS_AP_INSTANTIATED_AS_H
