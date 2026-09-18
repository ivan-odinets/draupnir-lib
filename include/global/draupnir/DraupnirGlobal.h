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

/*! @file draupnir/DraupnirGlobal.h
 *  @ingroup Draupnir
 *  @brief Defines library-wide version information and compile-time requirements.
 *
 *  @details This header contains global definitions and compile-time requirements shared by draupnir-lib modules.
 *
 *           draupnir-lib requires compilation in C++23 mode or newer. */

#ifndef DRAUPNIR_GLOBAL_H
#define DRAUPNIR_GLOBAL_H

#if defined(_MSC_VER)
    #if !defined(_MSVC_LANG) || (_MSVC_LANG < 202302L)
        #error "draupnir-lib requires C++23 or newer."
    #endif
#else
    #if !defined(__cplusplus) || (__cplusplus < 202302L)
        #error "draupnir-lib requires C++23 or newer."
    #endif
#endif

/*! @def DRAUPNIR_LIB_MAJOR_VERSION
 *  @brief Major component of the draupnir-lib version. */
#ifndef DRAUPNIR_LIB_MAJOR_VERSION
    #define DRAUPNIR_LIB_MAJOR_VERSION 0
#endif

/*! @def DRAUPNIR_LIB_MINOR_VERSION
 *  @brief Minor component of the draupnir-lib version. */
#ifndef DRAUPNIR_LIB_MINOR_VERSION
    #define DRAUPNIR_LIB_MINOR_VERSION 0
#endif

/*! @def DRAUPNIR_LIB_PATCH_VERSION
 *  @brief Patch component of the draupnir-lib version. */
#ifndef DRAUPNIR_LIB_PATCH_VERSION
    #define DRAUPNIR_LIB_PATCH_VERSION 1
#endif

/*! @def DRAUPNIR_LIB_VERSION_SUFFIX
 *  @brief Optional textual suffix appended to the draupnir-lib version.
 *
 *  @details The suffix must be provided as a preprocessor token rather than
 *           a string literal, for example:
 *           @code
 *           #define DRAUPNIR_LIB_VERSION_SUFFIX alpha
 *           @endcode */
#ifndef DRAUPNIR_LIB_VERSION_SUFFIX
    #define DRAUPNIR_LIB_VERSION_SUFFIX
#endif

#define DRAUPNIR_STRINGIFY_IMPL(value) #value
#define DRAUPNIR_STRINGIFY(value) DRAUPNIR_STRINGIFY_IMPL(value)

/*! @def DRAUPNIR_LIB_VERSION
 *  @brief Complete draupnir-lib version string.
 *
 *  @details The version string is assembled at preprocessing time from @ref DRAUPNIR_LIB_MAJOR_VERSION, @ref DRAUPNIR_LIB_MINOR_VERSION,
 *           @ref DRAUPNIR_LIB_PATCH_VERSION, and @ref DRAUPNIR_LIB_VERSION_SUFFIX. */

#ifndef DRAUPNIR_LIB_VERSION
    #define DRAUPNIR_LIB_VERSION \
        DRAUPNIR_STRINGIFY(DRAUPNIR_LIB_MAJOR_VERSION) "." \
        DRAUPNIR_STRINGIFY(DRAUPNIR_LIB_MINOR_VERSION) "." \
        DRAUPNIR_STRINGIFY(DRAUPNIR_LIB_PATCH_VERSION) \
        DRAUPNIR_STRINGIFY(DRAUPNIR_LIB_VERSION_SUFFIX)
#endif

#endif // DRAUPNIR_GLOBAL_H
