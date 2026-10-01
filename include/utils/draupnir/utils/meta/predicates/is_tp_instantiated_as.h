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

#ifndef DRAUPNIR_UTILS_META_PREDICATES_IS_TP_INSTANTIATED_AS_H
#define DRAUPNIR_UTILS_META_PREDICATES_IS_TP_INSTANTIATED_AS_H

#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation.h"

namespace draupnir::utils
{

/*! @struct is_tp draupnir/utils/meta/predicates/is_tp_instantiated_as.h
 *  @ingroup Utils
 *  @brief Helper-adapter that turns a class template into a unary predicate for @ref is_tp_instantiation.
 *  @tparam Template Class template of the form `template<class...> class Template`.
 *
 *  @details This helper is convenient when an API expects a unary type trait of the form `template<class> class Pred`, but you
 *           conceptually want to test "is this type an instantiation of this template?".
 *
 *           Given a template `Template`, the nested template @ref is_tp::instantiated_as defines a trait `instantiated_as<T>`
 *           which is simply an alias for @ref draupnir::utils::is_tp_instantiation<Template, T>. */

template<template<class...> class Template>
struct is_tp
{
    template<class T>
    struct instantiated_as : is_tp_instantiation<Template, T> {};
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_PREDICATES_IS_TP_INSTANTIATED_AS_H
