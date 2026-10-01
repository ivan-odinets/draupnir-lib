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

#ifndef DRAUPNIR_UTILS_CONCEPTS_ENUM_CONCEPT_H
#define DRAUPNIR_UTILS_CONCEPTS_ENUM_CONCEPT_H

#include <type_traits>

namespace draupnir::utils
{

/*! @concept enum_concept draupnir/utils/concepts/enum_concept.h
 *  @ingroup Utils
 *  @brief Matches enumeration types.
 *  @tparam Candidate Type to check.
 *
 *  @details This concept is satisfied for any type for which `std::is_enum_v` is `true`. */

template<class Candidate>
concept enum_concept = std::is_enum_v<Candidate>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONCEPTS_ENUM_CONCEPT_H
