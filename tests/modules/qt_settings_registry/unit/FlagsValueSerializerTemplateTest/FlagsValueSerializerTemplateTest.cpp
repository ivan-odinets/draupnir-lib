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

#include "draupnir/qt_settings_registry/serialization/values/FlagsValueSerializerTemplate.h"
#include "draupnir/qt_settings_registry/utils/FlagsConfigStringSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"
#include "draupnir-test/data_types/MyImportantEnumFlags.h"

using namespace Draupnir::Settings;

class NumericEnumFlags : public draupnir::utils::flags<
    MyImportantEnumFlag::Value,
    MyImportantEnumFlag::One,
    MyImportantEnumFlag::Two,
    MyImportantEnumFlag::Three,
    MyImportantEnumFlag::Four,
    MyImportantEnumFlag::Five>
{};

class CustomSerializableFlags : public draupnir::utils::flags<
    MyImportantEnumFlag::Value,
    MyImportantEnumFlag::One,
    MyImportantEnumFlag::Two,
    MyImportantEnumFlag::Three,
    MyImportantEnumFlag::Four,
    MyImportantEnumFlag::Five>
{
public:
    static inline constexpr auto all = MyImportantEnumFlags::all;

    using ConfigSerializer = FlagsConfigStringSerializerTemplate<
        CustomSerializableFlags,
        ValueTokenEntryTemplate<MyImportantEnumFlag::Value::One, "One">,
        ValueTokenEntryTemplate<MyImportantEnumFlag::Value::Two, "Two">,
        ValueTokenEntryTemplate<MyImportantEnumFlag::Value::Three, "Three">,
        ValueTokenEntryTemplate<MyImportantEnumFlag::Value::Four, "Four">,
        ValueTokenEntryTemplate<MyImportantEnumFlag::Value::Five, "Five">,
        FlagsMaskTokenEntryTemplate<0, "None">,
        FlagsMaskTokenEntryTemplate<all, "All">
    >;
};
Q_DECLARE_METATYPE(CustomSerializableFlags);

class SignedByteFlags final : public draupnir::utils::flags<signed char>
{
    using Base = draupnir::utils::flags<signed char>;
public:
    using Base::Base;
};
Q_DECLARE_METATYPE(SignedByteFlags)

using SignedByteFlagsResult = std::expected<SignedByteFlags, QString>;
Q_DECLARE_METATYPE(SignedByteFlagsResult)

using CustomSerializableFlagsResult = std::expected<CustomSerializableFlags, QString>;
Q_DECLARE_METATYPE(CustomSerializableFlagsResult);

/*! @class FlagsValueSerializerTemplateTest tests/modules/qt_settings_registry/unit/FlagsValueSerializerTemplateTest/FlagsValueSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class FlagsValueSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using SignedByteFlagsSerializer = Draupnir::Settings::ValueSerializerTemplate<SignedByteFlags>;

    using CustomFlagsSerializer = Draupnir::Settings::ValueSerializerTemplate<CustomSerializableFlags>;

private slots:
    void test_signed_byte_flags_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<SignedByteFlagsResult>("expected");

        QTest::addRow("QVariant(\"1000\")")
            << QVariant("1000")
            << SignedByteFlagsResult(SignedByteFlags(static_cast<signed char>(0b1000)));
        QTest::addRow("QVariant(\"0\")")
            << QVariant("0")
            << SignedByteFlagsResult(SignedByteFlags(static_cast<signed char>(0b0)));
        QTest::addRow("QVariant(\"11111111\")")
            << QVariant("11111111")
            << SignedByteFlagsResult(SignedByteFlags(static_cast<signed char>(-1)));
        QTest::addRow("QVariant(\"100000000\")")
            << QVariant("100000000")
            << SignedByteFlagsResult(std::unexpected<QString>("Binary flags mask '100000000' exceeds the flags storage width."));
        QTest::addRow("SignedByteFlags(static_cast<signed char>(11))")
            << QVariant::fromValue(SignedByteFlags(static_cast<signed char>(11)))
            << SignedByteFlagsResult(SignedByteFlags(static_cast<signed char>(11)));
        QTest::addRow("QVariant(\"102\")")
            << QVariant("102")
            << SignedByteFlagsResult(std::unexpected<QString>("Cannot parse '102' as a binary flags mask."));
    }

    void test_signed_byte_flags_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(SignedByteFlagsResult, expected);

        const SignedByteFlagsResult actual = SignedByteFlagsSerializer::fromVariant(qvariant);
        if (actual != expected)
            qWarning() << "actual = " << actual << "; expected = " << expected;
        QCOMPARE(actual, expected);
    }

    void test_signed_byte_flags_to_variant_data() {
        QTest::addColumn<SignedByteFlags>("flags");
        QTest::addColumn<QVariant>("expected");

        QTest::addRow("0")
            << SignedByteFlags(static_cast<signed char>(0b0))
            << QVariant("0");
        QTest::addRow("1010")
            << SignedByteFlags(static_cast<signed char>(0b1010))
            << QVariant("1010");
        QTest::addRow("-1")
            << SignedByteFlags(static_cast<signed char>(-1))
            << QVariant("11111111");
    }

    void test_signed_byte_flags_to_variant() {
        QFETCH(SignedByteFlags, flags);
        QFETCH(QVariant, expected);

        const QVariant actual = SignedByteFlagsSerializer::toVariant(flags);
        if (actual != expected)
            qWarning() << "actual = " << actual << "; expected = " << expected;
        QCOMPARE(actual, expected);
        QCOMPARE(actual.userType(), int(QMetaType::QString));
    }
    void test_custom_serializable_flags_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<CustomSerializableFlagsResult>("expected");

        QTest::addRow("One")
            << QVariant("One")
            << CustomSerializableFlagsResult(CustomSerializableFlags(MyImportantEnumFlag::One));
        QTest::addRow("One,Two")
            << QVariant("One,Two")
            << CustomSerializableFlagsResult(CustomSerializableFlags(MyImportantEnumFlag::One|MyImportantEnumFlag::Two));
        QTest::addRow("All")
            << QVariant("All")
            << CustomSerializableFlagsResult(CustomSerializableFlags(MyImportantEnumFlags::all));
        QTest::addRow("One,Two,Three,Four,Five")
            << QVariant("One,Two,Three,Four,Five")
            << CustomSerializableFlagsResult(CustomSerializableFlags(MyImportantEnumFlags::all));
        QTest::addRow("None")
            << QVariant("None")
            << CustomSerializableFlagsResult(CustomSerializableFlags());
        QTest::addRow("MyImportantEnumFlags::none")
            << QVariant::fromValue(CustomSerializableFlags(MyImportantEnumFlags::none))
            << CustomSerializableFlagsResult(CustomSerializableFlags());
        QTest::addRow("MyImportantEnumFlags::all")
            << QVariant::fromValue(CustomSerializableFlags(MyImportantEnumFlags::all))
            << CustomSerializableFlagsResult(CustomSerializableFlags(MyImportantEnumFlags::all));
        QTest::addRow("empty_string")
            << QVariant("")
            << CustomSerializableFlagsResult(std::unexpected<QString>("Flags config string must not be empty."));
        QTest::addRow("One,All")
            << QVariant("One,All")
            << CustomSerializableFlagsResult(std::unexpected<QString>("Preset mask token 'All' at position 2 cannot be combined with other tokens."));
        QTest::addRow("One,")
            << QVariant("One,")
            << CustomSerializableFlagsResult(std::unexpected<QString>("Empty flag token at position 2."));
        QTest::addRow(",One")
            << QVariant(",One")
            << CustomSerializableFlagsResult(std::unexpected<QString>("Empty flag token at position 1."));
    }

    void test_custom_serializable_flags_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(CustomSerializableFlagsResult, expected);

        const CustomSerializableFlagsResult actual = CustomFlagsSerializer::fromVariant(qvariant);
        if (actual != expected) {
            qWarning() << "actual = " << actual
                       << "; expected = " << expected;
        }
        QCOMPARE(actual, expected);
    }

    void test_numeric_flags_reject_unsupported_bits() {
        using Serializer = ValueSerializerTemplate<NumericEnumFlags>;

        const auto valid = Serializer::fromVariant(QVariant(QStringLiteral("11111")));
        QVERIFY2(valid.has_value(), valid.has_value() ? "" : qPrintable(valid.error()));
        QCOMPARE(valid->value(), MyImportantEnumFlags::all);

        const auto invalid = Serializer::fromVariant(QVariant(QStringLiteral("100001")));
        QVERIFY(!invalid.has_value());
        QCOMPARE(invalid.error(),
                 QStringLiteral("Binary flags mask '100001' contains unsupported flag bits."));
    }

    void test_custom_serializable_flags_to_variant_data() {
        QTest::addColumn<CustomSerializableFlags>("flags");
        QTest::addColumn<QVariant>("expected");

        QTest::addRow("One")
            << CustomSerializableFlags(MyImportantEnumFlag::One)
            << QVariant("One");
        QTest::addRow("One,Two")
            << CustomSerializableFlags(MyImportantEnumFlag::One|MyImportantEnumFlag::Two)
            << QVariant("One,Two");
        QTest::addRow("One,Two,Three,Four,Five")
            << CustomSerializableFlags(MyImportantEnumFlag::One   |MyImportantEnumFlag::Two   |
                                       MyImportantEnumFlag::Three | MyImportantEnumFlag::Four |
                                       MyImportantEnumFlag::Five)
            << QVariant("All");
        QTest::addRow("None")
            << CustomSerializableFlags()
            << QVariant("None");
    }

    void test_custom_serializable_flags_to_variant() {
        QFETCH(CustomSerializableFlags, flags);
        QFETCH(QVariant, expected);

        const QVariant actual = CustomFlagsSerializer::toVariant(flags);
        if (actual != expected) {
            qWarning() << "actual = " << actual
                       << "; expected = " << expected;
        }
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, expected);
    }
};

QTEST_MAIN(FlagsValueSerializerTemplateTest)

#include "FlagsValueSerializerTemplateTest.moc"
