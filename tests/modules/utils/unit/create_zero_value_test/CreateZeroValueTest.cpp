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

#include "draupnir/utils/construction/create_zero_value.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class CreateZeroValueTest tests/modules/utils/unit/create_zero_value_test/CreateZeroValueTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for the @ref draupnir::utils::create_zero_value */

class CreateZeroValueTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_create_zero_value() {
        int integer = create_zero_value<int>();
        QCOMPARE(integer,0);

        QString string = create_zero_value<QString>();
        QCOMPARE(string, QString{});

        std::pair<int,int> pair = create_zero_value<std::pair<int, int>>();
        QCOMPARE(pair.first, 0);
        QCOMPARE(pair.second, 0);

        std::pair<int, int*> otherPair = create_zero_value<std::pair<int, int*>>();
        QCOMPARE(otherPair.first, 0);
        QCOMPARE(otherPair.second, nullptr);

        std::tuple<int, int, int> tuple = create_zero_value<std::tuple<int, int, int>>();
        QCOMPARE((std::get<0>(tuple)),0);
        QCOMPARE((std::get<1>(tuple)),0);
        QCOMPARE((std::get<2>(tuple)),0);

        std::tuple<int, int*, int> otherTuple = create_zero_value<std::tuple<int, int*, int>>();
        QCOMPARE((std::get<0>(otherTuple)),0);
        QCOMPARE((std::get<1>(otherTuple)),nullptr);
        QCOMPARE((std::get<2>(otherTuple)),0);
    }
};

QTEST_APPLESS_MAIN(CreateZeroValueTest)

#include "CreateZeroValueTest.moc"
