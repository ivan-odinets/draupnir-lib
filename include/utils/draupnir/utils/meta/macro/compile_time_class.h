/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef DRAUPNIR_UTILS_META_MACRO_COMPILE_TIME_CLASS_H
#define DRAUPNIR_UTILS_META_MACRO_COMPILE_TIME_CLASS_H

/*! @def DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(Class)
 *  @ingroup Utils
 *  @brief Disable all runtime construction and assignment for `Class`.
 *  @param Class Name of the class for which all constructors, destructor and copy/move operations should be deleted.
 *
 *  @details Expands inside the class definition and:
 *           - deletes the default constructor;
 *           - deletes the destructor;
 *           - deletes the copy constructor;
 *           - deletes the move constructor;
 *           - deletes the copy-assignment operator.
 *
 *           As a result, `Class` can only be used as a compile-time type container (e.g. for nested aliases and `constexpr`
 *           values) and cannot be instantiated or assigned.
 *
 *           Example usage:
 *           @code
 *           struct MyMeta {
 *               DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(MyMeta)
 *               using type = int;
 *           };
 *           @endcode */

#define DRAUPNIR_DEFINE_COMPILE_TIME_CLASS(Class)     \
    Class() = delete;                                 \
    ~Class() = delete;                                \
    Class(const Class&) = delete;                     \
    Class(Class&&) = delete;                          \
    Class& operator=(const Class&) = delete;

#endif // DRAUPNIR_UTILS_META_MACRO_COMPILE_TIME_CLASS_H
