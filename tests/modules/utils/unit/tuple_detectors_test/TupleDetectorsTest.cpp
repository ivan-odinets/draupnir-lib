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

#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple.h"
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_pointer_only.h"
#include "draupnir/utils/meta/detectors/collections/tuple/is_type_in_tuple.h"
#include "draupnir/utils/meta/detectors/collections/tuple/is_tuple_containing_tp_instantiation.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class TupleDetectorsTest tests/modules/utils/unit/tuple_detectors/TupleDetectorsTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test for @ref draupnir::utils::is_type_in_tuple. */

class TupleDetectorsTest final : public QObject
{
    Q_OBJECT
private:
    using EmptyTuple            = std::tuple<>;
    using SingleElementTuple    = std::tuple<int>;
    using SinglePtrElementTuple = std::tuple<int*>;
    using MyTuple               = std::tuple<std::tuple<int, double>, int, double, QString>;
    using MyFirstPtrTuple       = std::tuple<int*, double, std::vector<int>, QString>;
    using MyPtrOnlyTuple        = std::tuple<int*, double*, QString*>;
    using Pair                  = std::pair<std::tuple<>, std::tuple<int>>;

private slots:
    void test_is_tp_instantiation_in_tuple() {
        QVERIFY((draupnir::utils::is_tuple_containing_tp_instantiation<std::tuple, MyTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_containing_tp_instantiation_v<std::tuple, MyTuple>));
        QVERIFY((draupnir::utils::is_tuple_containing_tp_instantiation<std::vector, MyFirstPtrTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_containing_tp_instantiation_v<std::vector, MyFirstPtrTuple>));

        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation<std::list, MyTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation_v<std::list, MyTuple>));
        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation<std::pair, MyFirstPtrTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation_v<std::pair, MyFirstPtrTuple>));
        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation<std::tuple, MyFirstPtrTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_containing_tp_instantiation_v<std::tuple, MyFirstPtrTuple>));
    }

    void test_is_tuple() {
        QVERIFY((draupnir::utils::is_tuple<EmptyTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_v<EmptyTuple>));
        QVERIFY((draupnir::utils::is_tuple<SingleElementTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_v<SingleElementTuple>));
        QVERIFY((draupnir::utils::is_tuple<MyTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_v<MyTuple>));

        QVERIFY(!(draupnir::utils::is_tuple<int>::value));
        QVERIFY(!(draupnir::utils::is_tuple_v<int>));
        QVERIFY(!(draupnir::utils::is_tuple<Pair>::value));
        QVERIFY(!(draupnir::utils::is_tuple_v<Pair>));
    }

    void test_is_tuple_pointer_only() {
        QVERIFY((draupnir::utils::is_tuple_pointer_only<SinglePtrElementTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_pointer_only_v<SinglePtrElementTuple>));
        QVERIFY((draupnir::utils::is_tuple_pointer_only<MyPtrOnlyTuple>::value));
        QVERIFY((draupnir::utils::is_tuple_pointer_only_v<MyPtrOnlyTuple>));

        QVERIFY(!(draupnir::utils::is_tuple_pointer_only<EmptyTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_pointer_only_v<EmptyTuple>));
        QVERIFY(!(draupnir::utils::is_tuple_pointer_only<SingleElementTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_pointer_only_v<SingleElementTuple>));
        QVERIFY(!(draupnir::utils::is_tuple_pointer_only<MyTuple>::value));
        QVERIFY(!(draupnir::utils::is_tuple_pointer_only_v<MyTuple>));
    }

    void test_is_type_in_tuple() {
        // Check if type is present
        QVERIFY((is_type_in_tuple<int, SingleElementTuple>::value));
        QVERIFY((is_type_in_tuple_v<int, SingleElementTuple>));
        QVERIFY((is_type_in_tuple<int, MyTuple>::value));
        QVERIFY((is_type_in_tuple_v<int, MyTuple>));

        // Check if type is absent
        QVERIFY(!(is_type_in_tuple<char, EmptyTuple>::value));
        QVERIFY(!(is_type_in_tuple_v<char, EmptyTuple>));
        QVERIFY(!(is_type_in_tuple<char, SingleElementTuple>::value));
        QVERIFY(!(is_type_in_tuple_v<char, SingleElementTuple>));
        QVERIFY(!(is_type_in_tuple<char, MyTuple>::value));
        QVERIFY(!(is_type_in_tuple_v<char, MyTuple>));
    }
};

QTEST_APPLESS_MAIN(TupleDetectorsTest)

#include "TupleDetectorsTest.moc"
