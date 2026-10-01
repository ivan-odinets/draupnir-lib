/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#include "draupnir/utils/meta/detectors/is_one_of.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class IsOneOfTest tests/modules/utils/unit/is_one_of/IsOneOfTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for @ref draupnir::utils::is_one_of */

class IsOneOfTest final : public QObject
{
    Q_OBJECT
private:
    using SomeQStringAlias = QString;
    using CustomInt = int;

private slots:
    void test_when_present() {
        // Check if type is present
        QCOMPARE((is_one_of<int, int, double, char>::value),  true);
        QCOMPARE((is_one_of_v<int, int, double, char>),       true);

        // Check alias if present
        QCOMPARE((is_one_of<CustomInt, int, QString, int>::value), true);
        QCOMPARE((is_one_of_v<CustomInt, int, QString, int>),      true);
    }

    void test_when_absent() {
        // Check if type is absent
        QCOMPARE((is_one_of<QString, int, double, char>::value),   false);
        QCOMPARE((is_one_of_v<QString, int, double, char>),        false);

        // Check alias if absent
        QCOMPARE((is_one_of<SomeQStringAlias, int, QStringList, int>::value),     false);
        QCOMPARE((is_one_of_v<SomeQStringAlias, int, QStringList, int>),          false);
    }
};

QTEST_APPLESS_MAIN(IsOneOfTest)

#include "IsOneOfTest.moc"
