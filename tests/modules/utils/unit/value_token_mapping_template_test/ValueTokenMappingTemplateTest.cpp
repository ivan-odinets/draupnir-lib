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

#include "draupnir/utils/mappings/value_token_mapping_template.h"

#include <QtTest>

#include "draupnir-test/data_types/MyImportantEnumFlags.h"

using namespace draupnir::utils;

using Flag = MyImportantEnumFlag::Value;

using ToQStringTokenResult = std::optional<QString>;
Q_DECLARE_METATYPE(ToQStringTokenResult);

using ToFlagResult = std::optional<Flag>;
Q_DECLARE_METATYPE(ToFlagResult);

/*! @class ValueTokenMappingTemplateTest tests/modules/utils/unit/value_token_mapping_template_test/ValueTokenMappingTemplateTest.cpp
 *  @ingroup UtilsTests */

class ValueTokenMappingTemplateTest final : public QObject
{
    Q_OBJECT

private:
    using ExplicitFlagSerializer = value_token_mapping_template<
        value_token_entry_template<Flag::One,    "One">,
        value_token_entry_template<Flag::Two,    []() { return MyImportantEnumFlag::twoToken(); } >,
        value_token_entry_template<Flag::Three,  []() { return MyImportantEnumFlag::threeToken(); } >,
        value_token_entry_template<Flag::Four,   []() { return MyImportantEnumFlag::fourToken(); } >,
        value_token_entry_template<Flag::Five,   []() { return MyImportantEnumFlag::fiveToken().data(); } >
        >;

    using Utf16Mapping = value_token_mapping_template<
        value_token_entry_template<1, u"\u041E\u0434\u0438\u043D">,
        value_token_entry_template<2, u"\u0414\u0432\u0430">
    >;

    using SingleEntryMapping = value_token_mapping_template<
        value_token_entry_template<42, "answer">
    >;

private slots:
    void test_to_token_data() {
        QTest::addColumn<Flag>("value");
        QTest::addColumn<ToQStringTokenResult>("result");

        // Successful lookups
        QTest::addRow("One")
            << Flag::One << ToQStringTokenResult(QString("One"));
        QTest::addRow("Two")
            << Flag::Two << ToQStringTokenResult(QString("Two"));
        QTest::addRow("Three")
            << Flag::Three << ToQStringTokenResult(QString("Three"));
        QTest::addRow("Four")
            << Flag::Four << ToQStringTokenResult(QString("Four"));
        QTest::addRow("Five")
            << Flag::Five << ToQStringTokenResult(QString("Five"));

        // Unknown values
        QTest::addRow("zero")
            << static_cast<Flag>(0) << ToQStringTokenResult(std::nullopt);
        QTest::addRow("unknown_flag")
            << static_cast<Flag>(32) << ToQStringTokenResult(std::nullopt);
    }

    void test_to_token() {
        QFETCH(Flag, value);
        QFETCH(ToQStringTokenResult, result);

        const auto qstringResult  = ExplicitFlagSerializer::to_token<QString>(value);
        const auto stringResult   = ExplicitFlagSerializer::to_token<std::string>(value);
        const auto viewResult     = ExplicitFlagSerializer::to_token<std::string_view>(value);

        QCOMPARE(qstringResult.has_value(), result.has_value());
        QCOMPARE(stringResult.has_value(), result.has_value());
        QCOMPARE(viewResult.has_value(), result.has_value());

        if (!result)
            return;

        const std::string expectedString = result->toStdString();

        QCOMPARE(qstringResult.value(), result.value());
        QCOMPARE(stringResult.value(),  expectedString);
        QCOMPARE(viewResult.value(),    std::string_view{expectedString});
    }

    void test_from_token_data() {
        QTest::addColumn<QString>("string");
        QTest::addColumn<ToFlagResult>("result");

        // Success
        QTest::addRow("One")
            << QString("One") << ToFlagResult(Flag::One);
        QTest::addRow("Two")
            << QString("Two") << ToFlagResult(Flag::Two);
        QTest::addRow("Three")
            << QString("Three") << ToFlagResult(Flag::Three);
        QTest::addRow("Four")
            << QString("Four") << ToFlagResult(Flag::Four);
        QTest::addRow("Five")
            << QString("Five") << ToFlagResult(Flag::Five);

        // Failure
        QTest::addRow("empty")
            << QString() << ToFlagResult(std::nullopt);
        QTest::addRow("unknown")
            << QString("SomethingAbsolutelyWrong")  << ToFlagResult(std::nullopt);
        QTest::addRow("comma")
            << QString(",") << ToFlagResult(std::nullopt);
        QTest::addRow("multiple_tokens")
            << QString("One,Two") << ToFlagResult(std::nullopt);
        QTest::addRow("lowercase")
            << QString("one") << ToFlagResult(std::nullopt);
        QTest::addRow("uppercase")
            << QString("ONE") << ToFlagResult(std::nullopt);
        QTest::addRow("leading_space")
            << QString(" One") << ToFlagResult(std::nullopt);
        QTest::addRow("trailing_space")
            << QString("One ") << ToFlagResult(std::nullopt);
        QTest::addRow("partial_token")
            << QString("On") << ToFlagResult(std::nullopt);
    }

    void test_from_token() {
        QFETCH(QString, string);
        QFETCH(ToFlagResult, result);

        const std::string stdString = string.toStdString();
        const std::string_view stdView = stdString;

        const auto qstringResult = ExplicitFlagSerializer::from_token(string);
        const auto stringResult = ExplicitFlagSerializer::from_token(stdString);
        const auto viewResult = ExplicitFlagSerializer::from_token(stdView);

        QCOMPARE(qstringResult, result);
        QCOMPARE(stringResult, result);
        QCOMPARE(viewResult, result);
    }

    void test_supported_values() {
        constexpr std::array expected{ Flag::One, Flag::Two, Flag::Three, Flag::Four, Flag::Five };
        QCOMPARE(ExplicitFlagSerializer::supported_values, expected);
    }

    void test_supported_tokens() {
        constexpr std::array<std::string_view, 5> expectedViews{ "One", "Two", "Three", "Four", "Five" };
        QCOMPARE(ExplicitFlagSerializer::supported_token_views, expectedViews);

        const QStringList expectedStrings{ QString("One"), QString("Two"), QString("Three"), QString("Four"), QString("Five") };
        QCOMPARE(ExplicitFlagSerializer::supported_token_qstring_list(), expectedStrings);
    }

    void test_for_each_entry() {
        std::size_t index = 0;

        ExplicitFlagSerializer::for_each_entry([&]<class Entry>() {
            QVERIFY(index < ExplicitFlagSerializer::supported_values.size());
            QCOMPARE(Entry::value(), ExplicitFlagSerializer::supported_values[index] );
            QCOMPARE(Entry::token_view(), ExplicitFlagSerializer::supported_token_views[index]);
            ++index;
        });

        QCOMPARE(index, std::size_t{5});
    }

    void test_utf16_mapping() {
        const std::u16string_view first = u"\u041E\u0434\u0438\u043D";
        const std::u16string second = u"\u0414\u0432\u0430";

        const QString firstQString = QString::fromUtf16(u"\u041E\u0434\u0438\u043D");

        const QString secondQString = QString::fromUtf16(u"\u0414\u0432\u0430");

        QVERIFY(Utf16Mapping::from_token(first) == 1);
        QVERIFY(Utf16Mapping::from_token(second) == 2);
        QVERIFY(Utf16Mapping::from_token(firstQString) == 1);
        QVERIFY(Utf16Mapping::from_token(secondQString) == 2);

        QVERIFY(Utf16Mapping::to_token<std::u16string_view>(1) == first);
        QVERIFY(Utf16Mapping::to_token<std::u16string>(2) == second);
        QVERIFY(Utf16Mapping::to_token<QString>(1) == firstQString);
        QVERIFY(Utf16Mapping::to_token<QString>(2) == secondQString);
    }

    void test_single_entry_mapping() {
        QCOMPARE(SingleEntryMapping::supported_values.size(), std::size_t{1});
        QCOMPARE(SingleEntryMapping::supported_token_views.size(), std::size_t{1});

        QCOMPARE(SingleEntryMapping::from_token(std::string_view{"answer"}), 42);
        QCOMPARE(SingleEntryMapping::to_token<std::string_view>(42), "answer");

        QVERIFY(!SingleEntryMapping::from_token(std::string_view{"unknown"}));
        QVERIFY(!SingleEntryMapping::to_token<std::string_view>(43));
    }

    void test_constexpr_lookup() {
        static_assert(ExplicitFlagSerializer::from_token(std::string_view{"One"}) == Flag::One);
        static_assert(ExplicitFlagSerializer::from_token(std::string_view{"Five"}) == Flag::Five);
        static_assert(!ExplicitFlagSerializer::from_token(std::string_view{"unknown"}));
        static_assert(ExplicitFlagSerializer::to_token<std::string_view>(Flag::Three) == "Three");
        static_assert(!ExplicitFlagSerializer::to_token<std::string_view>(static_cast<Flag>(0)));
        static_assert(Utf16Mapping::from_token(std::u16string_view{u"\u041E\u0434\u0438\u043D"}) == 1);
    }
};

QTEST_MAIN(ValueTokenMappingTemplateTest)

#include "ValueTokenMappingTemplateTest.moc"
