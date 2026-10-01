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

#include "draupnir/utils/construction/create_tuple_new.h"
#include "draupnir/utils/raii/tuple_pointer_guard.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class CreateTupleNewTest tests/modules/utils/unit/template_detectors_test/TemplateConstructorsTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for the @ref draupnir::utils::create_tuple_new */

class CreateTupleNewTest final : public QObject
{
    Q_OBJECT
private:
    using TupleOne = std::tuple<int*,int*,int*>;
    using TupleTwo = std::tuple<QString*,QString*,QString*>;

private slots:
    void test_create_tuple_new() {
        TupleOne one = create_tuple_new<TupleOne>();
        tuple_pointer_guard<TupleOne> oneGuard{one};
        // Check first
        QVERIFY(std::get<0>(one) != nullptr);
        QCOMPARE((*std::get<0>(one)), 0);
        // Check second
        QVERIFY(std::get<1>(one) != nullptr);
        QCOMPARE((*std::get<1>(one)), 0);
        // Check third
        QVERIFY(std::get<2>(one) != nullptr);
        QCOMPARE((*std::get<2>(one)), 0);

        TupleTwo two = create_tuple_new<TupleTwo>();
        tuple_pointer_guard<TupleTwo> twoGuard{two};
        // Check first
        QVERIFY(std::get<0>(two) != nullptr);
        QCOMPARE((*std::get<0>(two)), QString{});
        // Check second
        QVERIFY(std::get<1>(two) != nullptr);
        QCOMPARE((*std::get<1>(two)), QString{});
        // Check third
        QVERIFY(std::get<2>(two) != nullptr);
        QCOMPARE((*std::get<2>(two)), QString{});
    }
};

QTEST_APPLESS_MAIN(CreateTupleNewTest)

#include "CreateTupleNewTest.moc"
