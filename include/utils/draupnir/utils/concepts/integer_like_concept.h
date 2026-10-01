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

#ifndef DRAUPNIR_UTILS_CONCEPTS_INTEGER_LIKE_CONCEPT_H
#define DRAUPNIR_UTILS_CONCEPTS_INTEGER_LIKE_CONCEPT_H

#include "draupnir/utils/type_wrappers/integer_wrapper.h"

namespace draupnir::utils
{

/*! @concept integer_like_concept draupnir/utils/concepts/integer_like_concept.h
 *  @ingroup Utils
 *  @brief Concept satisfied by supported integer types and integer-wrapper types.
 *  @tparam Candidate Type to check.
 *
 *  @details This concept is satisfied when either @ref draupnir::utils::integer_concept or @ref draupnir::utils::integer_wrapper_concept
 *           is satisfied for `Candidate`. */

template<class Candidate>
concept integer_like_concept =
    integer_concept<Candidate> ||
    integer_wrapper_concept<Candidate>;

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_CONCEPTS_INTEGER_LIKE_CONCEPT_H
