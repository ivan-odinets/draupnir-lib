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

#include "draupnir/settings_registry/serialization/values/flags/FlagConfigSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/data_types/MyImportantEnumFlags.h"

/*! @class FlagConfigSerializerTemplateTest tests/modules/settings_registry/unit/FlagConfigSerializerTemplateTest/FlagConfigSerializerTemplateTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::FlagConfigSerializerTemplate. */

class FlagConfigSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using ExplicitFlagSerializer = Draupnir::Settings::FlagConfigSerializerTemplate<
        MyImportantEnumFlag::Value,
        Draupnir::Settings::FlagWrapperTemplate<
            MyImportantEnumFlag::Value::One,
            []() { return MyImportantEnumFlag::oneToken(); }
        >,
        Draupnir::Settings::FlagWrapperTemplate<
            MyImportantEnumFlag::Value::Two,
            []() { return MyImportantEnumFlag::twoToken(); }
        >,
        Draupnir::Settings::FlagWrapperTemplate<
            MyImportantEnumFlag::Value::Three,
            []() { return MyImportantEnumFlag::threeToken(); }
        >,
        Draupnir::Settings::FlagWrapperTemplate<
            MyImportantEnumFlag::Value::Four,
            []() { return MyImportantEnumFlag::fourToken(); }
        >,
        Draupnir::Settings::FlagWrapperTemplate<
            MyImportantEnumFlag::Value::Five,
            []() { return MyImportantEnumFlag::fiveToken(); }
        >
    >;

private slots:
    void test_to_config_string_data() {
        QTest::addColumn<MyImportantEnumFlag::Value>("enumKey");
        QTest::addColumn<QString>("result");

        QTest::addRow("1") <<
            MyImportantEnumFlag::Value::One <<
            QString(MyImportantEnumFlag::oneToken());
        QTest::addRow("2") <<
            MyImportantEnumFlag::Value::Two <<
            QString(MyImportantEnumFlag::twoToken());
        QTest::addRow("3") <<
            MyImportantEnumFlag::Value::Three <<
            QString(MyImportantEnumFlag::threeToken());
        QTest::addRow("4") <<
            MyImportantEnumFlag::Value::Four <<
            QString(MyImportantEnumFlag::fourToken());
        QTest::addRow("5") <<
            MyImportantEnumFlag::Value::Five <<
            QString(MyImportantEnumFlag::fiveToken());
    }

    void test_to_config_string() {
        QFETCH(MyImportantEnumFlag::Value, enumKey);
        QFETCH(QString, result);

        QCOMPARE(ExplicitFlagSerializer::toConfigString(enumKey), result);
    }

    void test_from_config_string_success_data() {
        QTest::addColumn<QString>("sourceString");
        QTest::addColumn<MyImportantEnumFlag::Value>("result");

        QTest::addRow("1") <<
            QString(MyImportantEnumFlag::oneToken()) <<
            MyImportantEnumFlag::Value::One;
        QTest::addRow("2") <<
            QString(MyImportantEnumFlag::twoToken()) <<
            MyImportantEnumFlag::Value::Two;
        QTest::addRow("3") <<
            QString(MyImportantEnumFlag::threeToken()) <<
            MyImportantEnumFlag::Value::Three;
        QTest::addRow("4") <<
            QString(MyImportantEnumFlag::fourToken()) <<
            MyImportantEnumFlag::Value::Four;
        QTest::addRow("5") <<
            QString(MyImportantEnumFlag::fiveToken()) <<
            MyImportantEnumFlag::Value::Five;
    }

    void test_from_config_string_success() {
        QFETCH(QString, sourceString);
        QFETCH(MyImportantEnumFlag::Value, result);

        const auto returnedValue = ExplicitFlagSerializer::fromConfigString(sourceString);
        QVERIFY(returnedValue.has_value());
        QCOMPARE(returnedValue.value(), result);
    }

    void test_from_config_string_failure_data() {
        QTest::addColumn<QString>("sourceString");
        QTest::addRow("1") << QString();
        QTest::addRow("2") << QString("SomethingAbsolutelyWrong");
        QTest::addRow("3") << QString(",");
        QTest::addRow("4") << QString(
            MyImportantEnumFlag::oneToken() + "," + MyImportantEnumFlag::twoToken()
        );
    }

    void test_from_config_string_failure() {
        QFETCH(QString, sourceString);

        const auto returnedValue = ExplicitFlagSerializer::fromConfigString(sourceString);
        QVERIFY(returnedValue.has_value() == false);
    }
};

QTEST_MAIN(FlagConfigSerializerTemplateTest)

#include "FlagConfigSerializerTemplateTest.moc"
