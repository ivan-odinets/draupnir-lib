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

#ifndef DRAUPNIR_UTILS_RAII_TUPLE_POINTER_GUARD_H
#define DRAUPNIR_UTILS_RAII_TUPLE_POINTER_GUARD_H

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h"

namespace draupnir::utils
{

/*! @class tuple_pointer_guard draupnir/utils/raii/tuple_pointer_guard.h
 *  @ingroup Utils
 *  @brief RAII guard that deletes all pointers stored in a tuple when the guard leaves scope.
 *
 *  @tparam Tuple Tuple type containing pointer elements only. Must satisfy @ref draupnir::utils::tuple_of_ptr.
 *
 *  @details `tuple_pointer_guard` provides scope-bound cleanup for a tuple of owning raw pointers. The guard stores a reference
 *           to an existing tuple and, upon destruction, applies `delete` to every pointer contained in that tuple.
 *
 *           The tuple itself is not owned by the guard and must outlive it.
 *
 *           Typical usage:
 *           @code
 *           auto objects = create_tuple_new<std::tuple<Foo*, Bar*>>();
 *           {
 *               tuple_pointer_guard guard{objects};
 *               // Use objects...
 *           } // Foo* and Bar* are deleted here.
 *           @endcode
 *
 * @note The guard does not reset tuple elements to `nullptr` after deletion. Consequently, after the guard is destroyed, the tuple
 *       still contains dangling pointer values.
 * @note The guard is non-copyable and is intended to be used as a local scope guard.
 * @warning The pointers stored in the guarded tuple are treated as owning pointers. They must refer to objects that may be safely
 *          destroyed using `delete`.
 * @warning The same non-null pointer must not occur more than once in the tuple, otherwise destruction of the guard would attempt to
 *          delete the same object multiple times. */

template<tuple_of_pointers Tuple>
class tuple_pointer_guard
{
public:
    /*! @brief Creates a guard for the supplied tuple of owning pointers.
     *  @param tuple Tuple whose pointer elements will be deleted when this guard is destroyed. */
    explicit tuple_pointer_guard(Tuple& tuple) : m_tuple(tuple) {}

    /*! @brief Deletes every pointer stored in the guarded tuple.
     *  @details Each tuple element is passed to `delete`. The tuple object itself is not modified and remains alive after destruction
     *           of the guard. */
    ~tuple_pointer_guard() {
        std::apply([](auto*... elements){
            (delete elements, ...);
        }, m_tuple);
    }

    /*! @brief Copy construction is disabled to prevent multiple guards from owning the same cleanup operation. */
    tuple_pointer_guard(const tuple_pointer_guard&) = delete;

    /*! @brief Copy assignment is disabled to prevent reassignment of the guarded tuple. */
    tuple_pointer_guard& operator=(const tuple_pointer_guard&) = delete;

private:
    /*! @brief Reference to the tuple whose pointer elements are managed by this guard. */
    Tuple& m_tuple;
};

} // namespace draupnir::utils

#endif // DRAUPNIR_UTILS_RAII_TUPLE_POINTER_GUARD_H
