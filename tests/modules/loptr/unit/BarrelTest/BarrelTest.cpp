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

#include <QCoreApplication>

#include "draupnir/loptr/utils/Barrel.h"

#include <QtTest/QTest>

/*! @class BarrelTest tests/modules/loptr/unit/BarrelTest/BarrelTest.cpp
 *  @ingroup LoptrTests
 *  @brief This class is testing if the barrel roll is done properly. */

class BarrelTest final : public QObject
{
    Q_OBJECT

private slots:
    void test_if_we_can_do_a_barrel_roll() {
        Draupnir::Loptr::Barrel::doABarrelRoll();
        QTest::qWait(Draupnir::Loptr::Barrel::defaultDuration + 500);
    }
};

QTEST_MAIN(BarrelTest)

#include "BarrelTest.moc"
