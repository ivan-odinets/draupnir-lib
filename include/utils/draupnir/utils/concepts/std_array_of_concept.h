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

#ifndef DRAUPNIR_UTILS_CONCEPTS_STD_ARRAY_OF_CONCEPT_H
#define DRAUPNIR_UTILS_CONCEPTS_STD_ARRAY_OF_CONCEPT_H

#include <array>
#include <concepts>

#include "draupnir/utils/meta/detectors/templates/is_t1a1_instantiation.h"

namespace draupnir::utils
{

/*! @concept std_array_of_concept draupnir/utils/concepts/std_array_of_concept.h
 *  @ingroup Utils
 *  @brief Requires a type to be an instantiation of `std::array` containing elements of a specified type.
 *  @tparam Candidate Type to inspect.
 *  @tparam Type Required element type of the array.
 *
 *  @details This concept is satisfied when `Candidate` is an instantiation of `std::array<Type, N>` for any compile-time
 *           array size `N`.
 *
 *           The array size is intentionally not constrained; only the container template and its element type are checked.
 *
 *           Examples:
 *           @code{.cpp}
 *           static_assert(std_array_of_concept<std::array<int, 4>, int>);
 *           static_assert(std_array_of_concept<std::array<int, 128>, int>);
 *
 *           static_assert(!std_array_of_concept<std::array<float, 4>, int>);
 *           static_assert(!std_array_of_concept<int, int>);
 *           @endcode */

template<class Candidate, class Type>
concept std_array_of_concept =
    draupnir::utils::is_t1a1_instantiation_v<std::array, Candidate> &&
    std::same_as<typename Candidate::value_type, Type>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONCEPTS_STD_ARRAY_OF_CONCEPT_H
