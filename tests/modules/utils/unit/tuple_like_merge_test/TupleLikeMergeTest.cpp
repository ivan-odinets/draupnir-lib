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

#include "draupnir/utils/meta/transformations/tuple_like_merge.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"

using namespace draupnir::utils;

/*! @class TupleLikeMergeTest tests/modules/utils/unit/TupleLikeMergeTest.cpp
 *  @ingroup UtilsTests
 *  @brief This is a unit test for the @ref draupnir::utils::tuple_like_merge / @ref draupnir::utils::tuple_like_merge_t */

class TupleLikeMergeTest final : public QObject
{
    Q_OBJECT
private:
    template<class... Things>
    struct SomeTupleLikeThing {};

private slots:
    void test_simple_type_merging_into_tuple() {
        // Simple case, merging unique types into tuple
        using actual_t = tuple_like_merge_t<std::tuple, std::tuple, int, char, double, QString, std::vector<int>>;
        using expected_t = std::tuple<int, char, double, QString, std::vector<int>>;
        TYPE_COMPARE(actual_t, expected_t);
    }

    void test_simple_type_merging_with_duplicates_into_tuple() {
        // Simple case, merging typelist with duplicates into tuple
        using actual_t = tuple_like_merge_t<std::tuple, std::tuple, int, char, double, double, QString, int, QString>;
        using expected_t = std::tuple<int, char, double, QString>;
        TYPE_COMPARE(actual_t, expected_t);
    }

    void test_types_and_tuples_merge_into_tuple() {
        // Merging nested std::tuples when having one of them empty
        using actual_t = tuple_like_merge_t<
            std::tuple, std::tuple,
            std::tuple<int,double>, std::tuple<double, QString, QString>, int, QString, std::tuple<>
        >;
        using expected_t = std::tuple<int, double, QString>;
        TYPE_COMPARE(actual_t, expected_t);
    }

    void test_types_and_tuples_nested_merge_into_tuple() {
        // Merging nested std::tuples with multiple levels of nesting
        using actual_t = tuple_like_merge_t<
            std::tuple, std::tuple,
            std::tuple<int,double>, int,
            std::tuple<std::tuple<char, std::tuple<long, std::tuple<QString>>>, QString, QString>,
            QString, std::tuple<>
        >;
        using expected_t = std::tuple<int, double, char, long, QString>;
        TYPE_COMPARE(actual_t, expected_t);
    }

    void test_tuple_like_merge() {
        // Merging nested std::tuples with multiple levels of nesting into custom structure
        using actual_t = tuple_like_merge_t<
            std::tuple, SomeTupleLikeThing,
            std::tuple<int, double>, int,
            std::tuple<std::tuple<char, std::tuple<long, std::tuple<QString>>>, QString, QString>,
            QString, std::tuple<>
        >;
        using expected_t = SomeTupleLikeThing<int, double, char, long, QString>;
        TYPE_COMPARE(actual_t, expected_t);
    }
};

QTEST_APPLESS_MAIN(TupleLikeMergeTest)

#include "TupleLikeMergeTest.moc"
