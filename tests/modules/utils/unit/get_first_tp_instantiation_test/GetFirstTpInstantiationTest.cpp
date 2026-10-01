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

#include "draupnir/utils/meta/extractors/templates/get_first_tp_instantiation.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"

using namespace draupnir::utils;

/*! @class GetFirstTpInstantiationTest tests/modules/utils/unit/get_first_tp_instantiation_test/GetFirstTpInstantiationTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for the @ref draupnir::utils::get_first_tp_instantiation */

using MyVector = std::vector<int>;
using MyTuple = std::tuple<int,double,QString>;
using MyPair = std::pair<std::tuple<int,double,float>,QString>;

class GetFirstTpInstantiationTest final : public QObject
{
    Q_OBJECT
private:
    using MyVector = std::vector<int>;
    using MyTuple = std::tuple<int,double,QString>;
    using MyPair = std::pair<std::tuple<int,double,float>,QString>;

private slots:
    void test_get_tp_instantiation() {
        // Extract std::tuple
        { using actual_t = typename get_first_tp_instantiation<std::tuple,
              int,double,MyTuple,float, MyVector, QString, MyPair, QList<int>>::type;
          using expected_t = MyTuple;
          TYPE_COMPARE(actual_t, expected_t); }

        // Extract std::vector
        { using actual_t = typename get_first_tp_instantiation<std::vector,
              int, double, float, MyTuple, QString, MyPair, QList<int>, MyVector>::type;
          using expected_t = MyVector;
          TYPE_COMPARE(actual_t, expected_t); }

        // Extract std::pair
        { using actual_t = typename get_first_tp_instantiation<std::pair,
              MyPair,int,double,float, MyVector, QString, QList<int>>::type;
          using expected_t = MyPair;
          TYPE_COMPARE(actual_t, expected_t); }
    }
};

QTEST_APPLESS_MAIN(GetFirstTpInstantiationTest)

#include "GetFirstTpInstantiationTest.moc"
