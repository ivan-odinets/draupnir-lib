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

#include "draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/data_types/MyImportantEnumFlags.h"

/*! @class FlagsConfigStringSerializerTemplateTest tests/modules/settings_registry/unit/FlagsConfigStringSerializerTemplateTest/FlagsConfigStringSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::FlagsMaskSerializerTemplate.
 * @todo Tests: Add validation of the error messages being returned. */

class FlagsConfigStringSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using ExplicitFlagsMaskSerializer = Draupnir::Settings::FlagsConfigStringSerializerTemplate<
        MyImportantEnumFlags,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::One, "One">,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Two, "Two">,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Three, "Three">,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Four, "Four">,
        Draupnir::Settings::ValueTokenEntryTemplate<
            MyImportantEnumFlag::Value::Five, "Five">,
        Draupnir::Settings::NoneFlagsMaskTemplate<MyImportantEnumFlags>,
        Draupnir::Settings::FlagsMaskTokenEntryTemplate<
            MyImportantEnumFlags::oneThree, "one_three">,
        Draupnir::Settings::FlagsMaskTokenEntryTemplate<
            []() { return MyImportantEnumFlags(MyImportantEnumFlags::all); },
            []() { return "all"; }
        >
    >;

private slots:
    void test_static_members() {
        MyImportantEnumFlags expected(static_cast<typename MyImportantEnumFlags::primitive_integer>(
            MyImportantEnumFlag::Value::One | MyImportantEnumFlag::Value::Two |
            MyImportantEnumFlag::Value::Three | MyImportantEnumFlag::Value::Four |
            MyImportantEnumFlag::Value::Five
        ));
        QCOMPARE(ExplicitFlagsMaskSerializer::allKnownFlags, expected);
    }
    void test_to_config_string_data() {
        QTest::addColumn<MyImportantEnumFlags>("enumMask");
        QTest::addColumn<QString>("result");

        // Single flags
        QTest::addRow("1") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::One) << QString("One");
        QTest::addRow("2") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Two) << QString("Two");
        QTest::addRow("3") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Three) <<
            QString("Three");
        QTest::addRow("4") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Four) << QString("Four");
        QTest::addRow("5") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Five) << QString("Five");
        // Masks, predefined
        QTest::addRow("6") <<
            MyImportantEnumFlags(MyImportantEnumFlags::oneThree) << QString("one_three");
        QTest::addRow("7") <<
            MyImportantEnumFlags(MyImportantEnumFlags::all) << QString("all");
        QTest::addRow("8") <<
            MyImportantEnumFlags(MyImportantEnumFlags::none) << QString("none");
        // Masks, custom
        QTest::addRow("9") <<
            MyImportantEnumFlags(
                MyImportantEnumFlag::Value::One | MyImportantEnumFlag::Value::Two |
                MyImportantEnumFlag::Value::Three | MyImportantEnumFlag::Value::Four |
                MyImportantEnumFlag::Value::Five
            ) << QString("all");
        QTest::addRow("10") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::One | MyImportantEnumFlag::Value::Five) << QString("One,Five");
        QTest::addRow("11") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Three | MyImportantEnumFlag::Value::Five) << QString("Three,Five");
    }

    void test_to_config_string() {
        QFETCH(MyImportantEnumFlags, enumMask);
        QFETCH(QString, result);

        QCOMPARE(ExplicitFlagsMaskSerializer::toConfigString(enumMask), result);
    }

    void test_from_config_string_success_data() {
        QTest::addColumn<QString>("sourceString");
        QTest::addColumn<MyImportantEnumFlags>("result");

        // Single flags
        QTest::addRow("1") <<
            QString("One") << MyImportantEnumFlags(MyImportantEnumFlag::Value::One);
        QTest::addRow("2") <<
            QString("Two") << MyImportantEnumFlags(MyImportantEnumFlag::Value::Two);
        QTest::addRow("3") <<
            QString("Three") << MyImportantEnumFlags(MyImportantEnumFlag::Value::Three);
        QTest::addRow("4") <<
            QString("Four") << MyImportantEnumFlags(MyImportantEnumFlag::Value::Four);
        QTest::addRow("5") <<
            QString("Five") << MyImportantEnumFlags(MyImportantEnumFlag::Value::Five);
        // Masks, predefined
        QTest::addRow("6") <<
            QString("one_three") << MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("7") <<
            QString("all") << MyImportantEnumFlags(MyImportantEnumFlags::all);
        QTest::addRow("8") <<
            QString("none") << MyImportantEnumFlags(MyImportantEnumFlags::none);
        // Masks, custom
        QTest::addRow("9") <<
            QString("One,Three") << MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("10") <<
            QString("Three,One") << MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("11") <<
            QString("One,Two,Three,Four,Five") << MyImportantEnumFlags(MyImportantEnumFlags::all);
    }

    void test_from_config_string_success() {
        QFETCH(QString, sourceString);
        QFETCH(MyImportantEnumFlags, result);

        const auto returnedResult = ExplicitFlagsMaskSerializer::fromConfigString(sourceString);
        QVERIFY(returnedResult.has_value());
        QCOMPARE(returnedResult.value(), result);
    }

    void test_from_config_string_failure_data() {
        QTest::addColumn<QString>("sourceString");

        QTest::addRow("1")
            << QString();
        QTest::addRow("2")
            << QString("some_randomStuff");
        QTest::addRow("3")
            << QString("One,some_random");
        QTest::addRow("4")
            << QString("One,all");
        QTest::addRow("5")
            << QString("One,One");
        QTest::addRow("6")
            << QString(",");
        QTest::addRow("7")
            << QString(",,");
        QTest::addRow("8")
            << QString(",One");
        QTest::addRow("9")
            << QString("One,");
        QTest::addRow("10")
            << QString(",One,");
        QTest::addRow("11")
            << QString("One,,Two");
        QTest::addRow("11")
            << QString("all,none");
    }

    void test_from_config_string_failure() {
        QFETCH(QString, sourceString);

        const auto returnedResult = ExplicitFlagsMaskSerializer::fromConfigString(sourceString);
        QVERIFY(returnedResult.has_value() == false);
        qDebug() << "Input = " << sourceString;
        qDebug() << "Error = " << returnedResult.error();
    }
};

QTEST_MAIN(FlagsConfigStringSerializerTemplateTest)

#include "FlagsConfigStringSerializerTemplateTest.moc"
