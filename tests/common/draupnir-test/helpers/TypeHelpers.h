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

#ifndef TYPE_HELPERS_H
#define TYPE_HELPERS_H

#include <QtTest>

#include "draupnir/utils/diagnostics/type_name.h"

#define TYPE_COMPARE(actual, expected) \
    do {\
        if (!QTest::qCompare(std::is_same_v<actual,expected>,true, \
            draupnir::utils::type_pretty_name<actual>().c_str(), \
            draupnir::utils::type_pretty_name<expected>().c_str(), \
            __FILE__,__LINE__)) \
        return;\
    } while (false);

#include "draupnir/utils/meta/macro/expression_detection_macros.h"

#define VERIFY_STATIC_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)      \
    QVERIFY2(                                                                  \
        (DRAUPNIR_STATIC_METHOD_CALLABLE( Class, MethodName, ReturnType        \
            __VA_OPT__(,) __VA_ARGS__ )),                                      \
        "Static method " #ReturnType " " #Class "::" #MethodName "("           \
            __VA_OPT__(#__VA_ARGS__) ") is expected to be callable."           \
    )

#define VERIFY_STATIC_METHOD_ANY_RETURN_CALLABLE(Class, MethodName, ...)       \
    QVERIFY2(                                                                  \
        (DRAUPNIR_STATIC_METHOD_CALLABLE_ANY_RETURN( Class, MethodName         \
            __VA_OPT__(,) __VA_ARGS__ )),                                      \
        "Static method (regardless of return type)" #Class "::" #MethodName "("\
            __VA_OPT__(#__VA_ARGS__) ") is expected to be absent, ."           \
    )


#define VERIFY_INSTANCE_METHOD_CALLABLE(Class, MethodName, ReturnType, ...)    \
    QVERIFY2(                                                                  \
        (DRAUPNIR_INSTANCE_METHOD_CALLABLE( Class, MethodName, ReturnType      \
            __VA_OPT__(,) __VA_ARGS__ )),                                      \
        "Instance method " #ReturnType " " #Class "::" #MethodName "("         \
            __VA_OPT__(#__VA_ARGS__) ") is expected to be not callable."       \
    )

#define VERIFY_STATIC_METHOD_NOT_CALLABLE(Class, MethodName, ReturnType, ...)  \
    QVERIFY2(                                                                  \
        !(DRAUPNIR_STATIC_METHOD_CALLABLE( Class, MethodName, ReturnType       \
            __VA_OPT__(,) __VA_ARGS__ )),                                      \
        "Static method " #ReturnType " " #Class "::" #MethodName "("           \
            __VA_OPT__(#__VA_ARGS__) ") is expected to be not callable."       \
    )

#define VERIFY_STATIC_METHOD_ANY_RETURN_NOT_CALLABLE(Class, MethodName, ...)   \
    QVERIFY2(                                                                  \
        !(DRAUPNIR_STATIC_METHOD_CALLABLE_ANY_RETURN( Class, MethodName        \
            __VA_OPT__(,) __VA_ARGS__ )),                                      \
        "Static method (regardless of return type)" #Class "::" #MethodName "("\
            __VA_OPT__(#__VA_ARGS__) ") is expected to be absent, ."           \
    )

#endif // TYPE_HELPERS_H
