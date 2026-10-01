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

#include "draupnir/utils/meta/extractors/index_of.h"

#include <QtTest>

using namespace draupnir::utils;

/*! @class IndexOfTest tests/modules/utils/unit/index_of_test/IndexOfTest.cpp
 *  @ingroup UtilsTests
 *  @brief Test class for testing entities present within @ref draupnir/utils/index_of.h. */

class IndexOfTest final : public QObject
{
    Q_OBJECT
public:

private slots:
    void test_index_of() {
        QCOMPARE((index_of<int, int, double, QString>::value), 0u);
        QCOMPARE((index_of_v<int, int, double, QString>), 0u);

        QCOMPARE((index_of<double, int,double, QString>::value), 1u);
        QCOMPARE((index_of_v<double, int, double, QString>), 1u);

        QCOMPARE((index_of<QString, int, double, QString>::value), 2u);
        QCOMPARE((index_of_v<QString, int, double, QString>), 2u);
    }
};

QTEST_APPLESS_MAIN(IndexOfTest)

#include "IndexOfTest.moc"
