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

#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation_present.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class IsTpInstantiationPresentTest tests/modules/utils/unit/is_tp_instantiation_present_test/IsTpInstantiationPresentTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for the @ref draupnir::utils::is_tp_instantiation_present. */

class IsTpInstantiationPresentTest final : public QObject
{
    Q_OBJECT
private:
    using MyVector = std::vector<int>;
    using MyTuple = std::tuple<int,double,float>;

private slots:
    void test_when_present() {
        // Confirm that proper templates are present within the pack
        QCOMPARE((is_tp_instantiation_present<std::tuple, int, float, MyTuple, QString>::value), true);
        QCOMPARE((is_tp_instantiation_present_v<std::tuple, int, float, MyTuple, QString>), true);
        QCOMPARE((is_tp_instantiation_present<std::vector, int, float, MyVector, QString>::value), true);
        QCOMPARE((is_tp_instantiation_present_v<std::vector, int, float, MyVector, QString>), true);
    }

    void test_when_absent() {
        // Confirm that proper templates are absent within the pack
        QCOMPARE((is_tp_instantiation_present<std::vector, int, float, MyTuple, QString>::value), false);
        QCOMPARE((is_tp_instantiation_present_v<std::vector, int, float, MyTuple, QString>), false);
        QCOMPARE((is_tp_instantiation_present<std::vector, int, float, MyTuple, QString>::value), false);
        QCOMPARE((is_tp_instantiation_present_v<std::vector, int, float, MyTuple, QString>), false);
    }
};

QTEST_APPLESS_MAIN(IsTpInstantiationPresentTest)

#include "IsTpInstantiationPresentTest.moc"
