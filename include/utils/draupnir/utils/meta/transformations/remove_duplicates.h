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

#ifndef DRAUPNIR_UTILS_META_TRANSFORMATIONS_REMOVE_DUPLICATES_H
#define DRAUPNIR_UTILS_META_TRANSFORMATIONS_REMOVE_DUPLICATES_H

#include "draupnir/utils/meta/detectors/is_one_of.h"

namespace draupnir::utils
{

/*! @class remove_duplicates draupnir/utils/meta/transformations/remove_duplicates.h
 *  @ingroup Utils
 *  @brief Removes duplicate types from an ordered type pack.
 *  @tparam Ts Types to process.
 *
 *  @details This transformation preserves the first occurrence of every distinct type and keeps the original relative order of those
 *           occurrences.
 *
 *           For example:
 *           @code{.cpp}
 *           using deduplicated_tuple = remove_duplicates<int, double, int, float, double>::to_container<std::tuple>;
 *           static_assert(std::same_as<deduplicated_tuple, std::tuple<int, double, float>>;
 *           @endcode
 *
 *           An empty input pack produces an empty output container. The resulting type sequence can be instantiated into any variadic
 *           type-only template using @ref to_container.
 *
 * @todo Tests: Add tests for this thing. */

template<typename... Ts>
class remove_duplicates
{
private:
    template<class OutputAcc, class... Us>
    struct remove_duplicates_impl;

    template<class OutputAcc>
    struct remove_duplicates_impl<OutputAcc> {
        using type = OutputAcc;
    };

    template<template<typename...> class OutputContainer, class... OutputArgs, class First, class... Rest>
        requires(draupnir::utils::is_one_of_v<First, OutputArgs...>)
    struct remove_duplicates_impl<OutputContainer<OutputArgs...>, First, Rest...> {
        using type = remove_duplicates_impl<
            OutputContainer<OutputArgs...>,
            Rest...
            >::type;
    };

    template<template<typename...> class OutputContainer, class... OutputArgs, class First, class... Rest>
        requires(!draupnir::utils::is_one_of_v<First, OutputArgs...>)
    struct remove_duplicates_impl<OutputContainer<OutputArgs...>, First, Rest...> {
        using type = remove_duplicates_impl<
            OutputContainer<OutputArgs..., First>,
            Rest...
            >::type;
    };

public:
    /*! @typedef to_container
     *  @brief Instantiates an output container with the unique types from the input pack.
     *  @tparam Output Variadic type-only template used as the output container.
     *
     *  @details Duplicate types are omitted after their first occurrence. The relative order of retained types matches their first
     *           occurrence in `Ts...`.
     *
     *           When `Ts...` is empty, this alias resolves to `Output<>`. */
    template<template<typename...> class Output>
    using to_container = remove_duplicates_impl<Output<>, Ts...>::type;
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_META_TRANSFORMATIONS_REMOVE_DUPLICATES_H
