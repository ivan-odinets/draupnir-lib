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

#include "draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h"

#include <QtTest>

#include "draupnir-test/data_types/MyImportantEnumFlags.h"

/*! @class ValueTokenMappingTemplateTest tests/modules/settings_registry/unit/ValueTokenMappingTemplateTest/ValueTokenMappingTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::ValueTokenMappingTemplateTest. */

class ValueTokenMappingTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using ExplicitFlagSerializer = Draupnir::Settings::ValueTokenMappingTemplate<
        Draupnir::Settings::ValueTokenEntryTemplate<MyImportantEnumFlag::Value::One, "One">,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Two,
            []() { return MyImportantEnumFlag::twoToken(); }
        >,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Three,
            []() { return MyImportantEnumFlag::threeToken(); }
        >,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Four,
            []() { return MyImportantEnumFlag::fourToken(); }
        >,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Five,
            []() { return MyImportantEnumFlag::fiveToken().data(); }
        >
    >;

private slots:
    void test_to_config_string_data() {
        QTest::addColumn<MyImportantEnumFlag::Value>("enumKey");
        QTest::addColumn<QString>("result");

        QTest::addRow("1") <<
            MyImportantEnumFlag::Value::One << "One";
        QTest::addRow("2") <<
            MyImportantEnumFlag::Value::Two << "Two";
        QTest::addRow("3") <<
            MyImportantEnumFlag::Value::Three << "Three";
        QTest::addRow("4") <<
            MyImportantEnumFlag::Value::Four << "Four";
        QTest::addRow("5") <<
            MyImportantEnumFlag::Value::Five << "Five";
    }

    void test_to_config_string() {
        QFETCH(MyImportantEnumFlag::Value, enumKey);
        QFETCH(QString, result);

        QCOMPARE(ExplicitFlagSerializer::toToken(enumKey), result);
    }

    void test_from_config_string_success_data() {
        QTest::addColumn<QString>("sourceString");
        QTest::addColumn<MyImportantEnumFlag::Value>("result");

        QTest::addRow("1") <<
            "One" << MyImportantEnumFlag::Value::One;
        QTest::addRow("2") <<
            "Two" << MyImportantEnumFlag::Value::Two;
        QTest::addRow("3") <<
            "Three" << MyImportantEnumFlag::Value::Three;
        QTest::addRow("4") <<
            "Four" << MyImportantEnumFlag::Value::Four;
        QTest::addRow("5") <<
            "Five" << MyImportantEnumFlag::Value::Five;
    }

    void test_from_config_string_success() {
        QFETCH(QString, sourceString);
        QFETCH(MyImportantEnumFlag::Value, result);

        const auto returnedValue = ExplicitFlagSerializer::fromToken(sourceString);
        QVERIFY(returnedValue.has_value());
        QCOMPARE(returnedValue.value(), result);
    }

    void test_from_config_string_failure_data() {
        QTest::addColumn<QString>("sourceString");
        QTest::addRow("1") << QString();
        QTest::addRow("2") << QString("SomethingAbsolutelyWrong");
        QTest::addRow("3") << QString(",");
        QTest::addRow("4") << QString("Onw,Two");
    }

    void test_from_config_string_failure() {
        QFETCH(QString, sourceString);

        const auto returnedValue = ExplicitFlagSerializer::fromToken(sourceString);
        QVERIFY(returnedValue.has_value() == false);
    }
};

QTEST_MAIN(ValueTokenMappingTemplateTest)

#include "ValueTokenMappingTemplateTest.moc"
