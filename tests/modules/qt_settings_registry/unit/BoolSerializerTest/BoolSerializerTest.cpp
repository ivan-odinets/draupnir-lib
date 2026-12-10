/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2026 Ivan Odinets <i_odinets@protonmail.com>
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

#include "draupnir/qt_settings_registry/serialization/values/BoolSerializer.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using BoolResult = std::expected<bool, QString>;
Q_DECLARE_METATYPE(BoolResult);

/*! @class BoolSerializerTest tests/modules/qt_settings_registry/unit/BoolSerializerTest/BoolSerializerTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class BoolSerializerTest final : public QObject
{
    Q_OBJECT

private slots:
    void test_bool_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<BoolResult>("result");

        // Successfull
        QTest::addRow("1s")
            << QVariant(true) << BoolResult(true);
        QTest::addRow("2s")
            << QVariant(false) << BoolResult(false);
        QTest::addRow("3s")
            << QVariant("true") << BoolResult(true);
        QTest::addRow("4s")
            << QVariant("false") << BoolResult(false);

        // Errors
        QTest::addRow("1e")
            << QVariant(double(42))
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'double' (value: '42'). Expected: 'true' or 'false'."));
        QTest::addRow("2e")
            << QVariant("randomString")
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QString' (value: 'randomString'). Expected: 'true' or 'false'."));
        QTest::addRow("3e")
            << QVariant(QJsonObject{{"blah", "1"}})
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QJsonObject' (value: '<not representable as string>'). Expected: 'true' or 'false'."));
        QTest::addRow("4e")
            << QVariant()
            << BoolResult(std::unexpected<QString>("Unexpected value of type '<invalid>' (value: '<not representable as string>'). Expected: 'true' or 'false'."));
        QTest::addRow("5e")
            << QVariant::fromValue(42L)
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'long' (value: '42'). Expected: 'true' or 'false'."));
        QTest::addRow("6e")
            << QVariant("42")
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QString' (value: '42'). Expected: 'true' or 'false'."));
        QTest::addRow("7e")
            << QVariant("TRUE")
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QString' (value: 'TRUE'). Expected: 'true' or 'false'."));
        QTest::addRow("8e")
            << QVariant("FALSE")
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QString' (value: 'FALSE'). Expected: 'true' or 'false'."));
        QTest::addRow("trailing_space")
            << QVariant("true ")
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QString' (value: 'true '). Expected: 'true' or 'false'."));
        QTest::addRow("byte_array_true")
            << QVariant(QByteArray("true"))
            << BoolResult(std::unexpected<QString>("Unexpected value of type 'QByteArray' (value: 'true'). Expected: 'true' or 'false'."));
    }

    void test_bool_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(BoolResult, result);

        const auto actual = ValueSerializerTemplate<bool>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual, result);
    }

    void test_bool_to_variant() {
        const auto on = ValueSerializerTemplate<bool>::toVariant(true);
        QCOMPARE(on.userType(), int(QMetaType::QString));
        QCOMPARE(on.toString(), QStringLiteral("true"));

        const auto off = ValueSerializerTemplate<bool>::toVariant(false);
        QCOMPARE(off.userType(), int(QMetaType::QString));
        QCOMPARE(off.toString(), QStringLiteral("false"));
    }
};

QTEST_MAIN(BoolSerializerTest)

#include "BoolSerializerTest.moc"
