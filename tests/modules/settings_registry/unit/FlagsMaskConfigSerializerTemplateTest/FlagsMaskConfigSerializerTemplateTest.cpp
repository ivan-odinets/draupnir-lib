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

#include "draupnir/settings_registry/serialization/values/flags/FlagsMaskConfigSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/data_types/MyImportantEnumFlags.h"

/*! @class FlagsMaskConfigSerializerTemplateTest tests/modules/settings_registry/unit/FlagsMaskConfigSerializerTemplateTest/FlagsMaskConfigSerializerTemplateTest.cpp
 *  @ingroup SettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::FlagsMaskSerializerTemplate. */

class FlagsMaskConfigSerializerTemplateTest final : public QObject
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

    using ExplicitFlagsMaskSerializer = Draupnir::Settings::FlagsMaskConfigSerializerTemplate<
        MyImportantEnumFlags,
        ExplicitFlagSerializer,
        Draupnir::Settings::NoneFlagsMaskTemplate<MyImportantEnumFlags>,
        Draupnir::Settings::FlagsMaskWrapperTemplate<
            MyImportantEnumFlags::oneThree,
            []() { return MyImportantEnumFlags::oneThreeMaskToken(); }
        >,
        Draupnir::Settings::FlagsMaskWrapperTemplate<
            []() { return MyImportantEnumFlags::all; },
            []() { return MyImportantEnumFlags::allMaskToken(); }
        >
    >;

private slots:
    void test_to_config_string_data() {
        QTest::addColumn<MyImportantEnumFlags>("enumMask");
        QTest::addColumn<QString>("result");

        // Single flags
        QTest::addRow("1") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::One) <<
            QString(MyImportantEnumFlag::oneToken());
        QTest::addRow("2") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Two) <<
            QString(MyImportantEnumFlag::twoToken());
        QTest::addRow("3") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Three) <<
            QString(MyImportantEnumFlag::threeToken());
        QTest::addRow("4") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Four) <<
            QString(MyImportantEnumFlag::fourToken());
        QTest::addRow("5") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Five) <<
            QString(MyImportantEnumFlag::fiveToken());
        // Masks, predefined
        QTest::addRow("6") <<
            MyImportantEnumFlags(MyImportantEnumFlags::oneThree) <<
            QString(MyImportantEnumFlags::oneThreeMaskToken());
        QTest::addRow("7") <<
            MyImportantEnumFlags(MyImportantEnumFlags::all) <<
            QString(MyImportantEnumFlags::allMaskToken());
        QTest::addRow("8") <<
            MyImportantEnumFlags(MyImportantEnumFlags::none) <<
            QString("none");
        // Masks, custom
        QTest::addRow("9") <<
            MyImportantEnumFlags(
                MyImportantEnumFlag::Value::One | MyImportantEnumFlag::Value::Two |
                MyImportantEnumFlag::Value::Three | MyImportantEnumFlag::Value::Four |
                MyImportantEnumFlag::Value::Five
            ) <<
            QString(MyImportantEnumFlags::allMaskToken());
        QTest::addRow("10") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::One | MyImportantEnumFlag::Value::Five) <<
            QString(MyImportantEnumFlag::oneToken() + ',' + MyImportantEnumFlag::fiveToken());
        QTest::addRow("11") <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Three | MyImportantEnumFlag::Value::Five) <<
            QString(MyImportantEnumFlag::threeToken() + ',' + MyImportantEnumFlag::fiveToken());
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
            QString(MyImportantEnumFlag::oneToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::One);
        QTest::addRow("2") <<
            QString(MyImportantEnumFlag::twoToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Two);
        QTest::addRow("3") <<
            QString(MyImportantEnumFlag::threeToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Three);
        QTest::addRow("4") <<
            QString(MyImportantEnumFlag::fourToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Four);
        QTest::addRow("5") <<
            QString(MyImportantEnumFlag::fiveToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlag::Value::Five);
        // Masks, predefined
        QTest::addRow("6") <<
            QString(MyImportantEnumFlags::oneThreeMaskToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("7") <<
            QString(MyImportantEnumFlags::allMaskToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlags::all);
        QTest::addRow("8") <<
            QString("none") <<
            MyImportantEnumFlags(MyImportantEnumFlags::none);
        // Masks, custom
        QTest::addRow("9") <<
            QString(MyImportantEnumFlag::oneToken() + ',' + MyImportantEnumFlag::threeToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("10") <<
            QString(MyImportantEnumFlag::threeToken() + ',' + MyImportantEnumFlag::oneToken()) <<
            MyImportantEnumFlags(MyImportantEnumFlags::oneThree);
        QTest::addRow("11") <<
            QString(
                MyImportantEnumFlag::oneToken()   + ',' + MyImportantEnumFlag::twoToken() + ',' +
                MyImportantEnumFlag::threeToken() + ',' + MyImportantEnumFlag::fourToken() + ',' +
                MyImportantEnumFlag::fiveToken()
            ) <<
            MyImportantEnumFlags(MyImportantEnumFlags::all);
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

        QTest::addRow("1")  << QString();
        QTest::addRow("2")  << QString("some_randomStuff");
        QTest::addRow("3")  << QString(MyImportantEnumFlag::oneToken() + ",some_random");
        QTest::addRow("4")  << QString(MyImportantEnumFlag::oneToken() + ',' + MyImportantEnumFlags::allMaskToken());
        QTest::addRow("5")  << QString(MyImportantEnumFlag::oneToken() + ',' + MyImportantEnumFlag::oneToken());
        QTest::addRow("6")  << QString(",");
        QTest::addRow("7")  << QString(",,");
        QTest::addRow("8")  << QString(',' + MyImportantEnumFlag::oneToken());
        QTest::addRow("9")  << QString(MyImportantEnumFlag::oneToken() + ',');
        QTest::addRow("10") << QString(',' + MyImportantEnumFlag::oneToken() + ',');
        QTest::addRow("11") << QString(MyImportantEnumFlag::oneToken() + ",," + MyImportantEnumFlag::twoToken());
        QTest::addRow("11") << QString(MyImportantEnumFlags::allMaskToken() + ",none");
    }

    void test_from_config_string_failure() {
        QFETCH(QString, sourceString);

        const auto returnedResult = ExplicitFlagsMaskSerializer::fromConfigString(sourceString);
        QVERIFY(returnedResult.has_value() == false);
    }
};

QTEST_MAIN(FlagsMaskConfigSerializerTemplateTest)

#include "FlagsMaskConfigSerializerTemplateTest.moc"
