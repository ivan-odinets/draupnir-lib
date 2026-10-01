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

#include "draupnir/utils/meta/transformations/filter_if.h"

#include <QtTest>

#include "draupnir-test/helpers/TypeHelpers.h"

using namespace draupnir::utils;

/*! @class FilterIfTest tests/modules/utils/unit/filter_if_test/FilterIfTest.cpp
 *  @ingroup UtilsTests
 *  @brief Unit test the @ref draupnir::utils::filter_if / @ref draupnir::utils::filter_if_t (@ref draupnir/utils/filter_if.h). */

class FilterIfTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_filter_if() {
        {
            using actual_t = filter_if<std::is_floating_point, double, int, char, float>::to_container<std::tuple>;
            using expected_t = std::tuple<double, float>;
            TYPE_COMPARE(actual_t, expected_t); }

        {
            using actual_t = filter_if<std::is_floating_point, double, double, int, QString>::to_container<std::tuple>;
            using expected_t = std::tuple<double, double>;
            TYPE_COMPARE(actual_t, expected_t); }

        {
            using actual_t = filter_if<std::is_floating_point, double>::to_container<std::tuple>;
            using expected_t = std::tuple<double>;
            TYPE_COMPARE(actual_t, expected_t);
        }

        {
            using actual_t = filter_if<std::is_floating_point, int>::to_container<std::tuple>;
            using expected_t = std::tuple<>;
            TYPE_COMPARE(actual_t, expected_t);
        }

        {
            using actual_t = filter_if<std::is_floating_point, int, char, short, QString>::to_container<std::tuple>;
            using expected_t = std::tuple<>;
            TYPE_COMPARE(actual_t, expected_t);
        }

        {
            using actual_t = filter_if<std::is_floating_point>::to_container<std::tuple>;
            using expected_t = std::tuple<>;
            TYPE_COMPARE(actual_t, expected_t);
        }
    }
};

QTEST_APPLESS_MAIN(FilterIfTest)

#include "FilterIfTest.moc"
