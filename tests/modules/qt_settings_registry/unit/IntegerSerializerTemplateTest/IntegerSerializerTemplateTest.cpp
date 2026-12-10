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

#include "draupnir/qt_settings_registry/serialization/values/IntegerSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using ShortResult = std::expected<short, QString>;
Q_DECLARE_METATYPE(ShortResult);

using UnsignedIntegerResult = std::expected<unsigned int, QString>;
Q_DECLARE_METATYPE(UnsignedIntegerResult);

DRAUPNIR_DEFINE_WRAPPED_INTEGER(SignedByteWrapper, qint8)

Q_DECLARE_METATYPE(SignedByteWrapper);

using SignedByteWrapperResult = std::expected<SignedByteWrapper, QString>;
Q_DECLARE_METATYPE(SignedByteWrapperResult);

/*! @class IntegerSerializerTemplateTest tests/modules/qt_settings_registry/unit/IntegerSerializerTemplateTest/IntegerSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class IntegerSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_short_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<ShortResult>("result");

        QTest::addRow("QVariant::fromValue<short>(42)")
            << QVariant::fromValue<short>(short(42))
            << ShortResult(short(42));
        QTest::addRow("\"42\"")
            << QVariant("42")
            << ShortResult(short(42));
        QTest::addRow("empty_string")
            << QVariant("")
            << ShortResult(std::unexpected<QString>("Cannot parse an empty string as a decimal integer."));
        QTest::addRow("invalid")
            << QVariant()
            << ShortResult(std::unexpected<QString>("Unexpected value of type '<invalid>' (value: '<not representable as string>'). Expected: a 'short' value or a decimal integer string."));
        QTest::addRow("native_long_in_short_range")
            << QVariant::fromValue(42L)
            << ShortResult(std::unexpected<QString>("Unexpected value of type 'long' (value: '42'). Expected: a 'short' value or a decimal integer string."));
        QTest::addRow("Random Stuff")
            << QVariant("Random Stuff")
            << ShortResult(std::unexpected<QString>("Cannot parse 'Random Stuff' as a decimal integer."));
        QTest::addRow("1.2")
            << QVariant("1.2")
            << ShortResult(std::unexpected<QString>("Cannot parse '1.2' as a decimal integer."));
        QTest::addRow("\"1000000000000000\"")
            << QVariant("1000000000000000")
            << ShortResult(std::unexpected<QString>("Integer '1000000000000000' is outside the range [-32768, 32767]."));
        QTest::addRow("\"-1000000000000000\"")
            << QVariant("-1000000000000000")
            << ShortResult(std::unexpected<QString>("Integer '-1000000000000000' is outside the range [-32768, 32767]."));
    }

    void test_short_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(ShortResult, result);

        const auto actual = ValueSerializerTemplate<short>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual, result);
    }

    void test_short_to_variant_data() {
        QTest::addColumn<short>("number");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("short(42)")
            << short(42)
            << QVariant("42");
        QTest::addRow("short(-42)")
            << short(-42)
            << QVariant("-42");
    }

    void test_short_to_variant() {
        QFETCH(short, number);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<short>::toVariant(number);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_unsigned_int_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<UnsignedIntegerResult>("result");

        QTest::addRow("native_uint")
            << QVariant::fromValue(42u)
            << UnsignedIntegerResult(42u);
        QTest::addRow("decimal_string")
            << QVariant("42")
            << UnsignedIntegerResult(42u);
        QTest::addRow("zero")
            << QVariant("0")
            << UnsignedIntegerResult(0u);
        QTest::addRow("uint_max")
            << QVariant("4294967295")
            << UnsignedIntegerResult(std::numeric_limits<unsigned int>::max());
        QTest::addRow("empty_string")
            << QVariant("")
            << UnsignedIntegerResult(std::unexpected<QString>("Cannot parse an empty string as a decimal integer."));
        QTest::addRow("invalid_variant")
            << QVariant{}
            << UnsignedIntegerResult(std::unexpected<QString>("Unexpected value of type '<invalid>' (value: '<not representable as string>'). Expected: a 'uint' value or a decimal integer string."));
        QTest::addRow("signed_int_in_range")
            << QVariant(42)
            << UnsignedIntegerResult(std::unexpected<QString>("Unexpected value of type 'int' (value: '42'). Expected: a 'uint' value or a decimal integer string."));
        QTest::addRow("negative_string")
            << QVariant("-1")
            << UnsignedIntegerResult(std::unexpected<QString>("Cannot parse '-1' as a decimal integer."));
        QTest::addRow("fractional_string")
            << QVariant("1.2")
            << UnsignedIntegerResult(std::unexpected<QString>("Cannot parse '1.2' as a decimal integer."));
        QTest::addRow("above_uint_max")
            << QVariant("4294967296")
            << UnsignedIntegerResult(std::unexpected<QString>("Integer '4294967296' is outside the range [0, 4294967295]."));
        QTest::addRow("above_qulonglong_max")
            << QVariant("18446744073709551616")
            << UnsignedIntegerResult(std::unexpected<QString>("Cannot parse '18446744073709551616' as a decimal integer."));
    }

    void test_unsigned_int_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(UnsignedIntegerResult, result);

        const auto actual = ValueSerializerTemplate<unsigned int>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = " << result;
        QCOMPARE(actual, result);
    }

    void test_unsigned_int_to_variant_data() {
        QTest::addColumn<unsigned int>("number");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("zero")
            << 0u << QVariant("0");
        QTest::addRow("positive")
            << 42u << QVariant("42");
        QTest::addRow("uint_max")
            << std::numeric_limits<unsigned int>::max() << QVariant("4294967295");
    }

    void test_unsigned_int_to_variant() {
        QFETCH(unsigned int, number);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<unsigned int>::toVariant(number);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = " << result;
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_integer_wrapper_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<SignedByteWrapperResult>("result");

        QTest::addRow("native_wrapper")
            << QVariant::fromValue(SignedByteWrapper{qint8{-42}})
            << SignedByteWrapperResult(SignedByteWrapper{qint8{-42}});
        QTest::addRow("storage_min")
            << QVariant("-128")
            << SignedByteWrapperResult(SignedByteWrapper{qint8{-128}});
        QTest::addRow("storage_max")
            << QVariant("127")
            << SignedByteWrapperResult(SignedByteWrapper{qint8{127}});
        QTest::addRow("below_storage_min")
            << QVariant("-129")
            << SignedByteWrapperResult(std::unexpected<QString>("Integer '-129' is outside the range [-128, 127]."));
        QTest::addRow("above_storage_max")
            << QVariant("128")
            << SignedByteWrapperResult(std::unexpected<QString>("Integer '128' is outside the range [-128, 127]."));
    }

    void test_integer_wrapper_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(SignedByteWrapperResult, result);

        const auto actual = ValueSerializerTemplate<SignedByteWrapper>::fromVariant(qvariant);
        QCOMPARE(actual, result);
    }

    void test_integer_wrapper_to_variant_data() {
        QTest::addColumn<SignedByteWrapper>("number");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("negative")
            << SignedByteWrapper{qint8{-42}} << QVariant("-42");
        QTest::addRow("zero")
            << SignedByteWrapper{qint8{0}} << QVariant("0");
        QTest::addRow("decimal_byte")
            << SignedByteWrapper{qint8{65}} << QVariant("65");
    }

    void test_integer_wrapper_to_variant() {
        QFETCH(SignedByteWrapper, number);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<SignedByteWrapper>::toVariant(number);
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }
};

QTEST_APPLESS_MAIN(IntegerSerializerTemplateTest)

#include "IntegerSerializerTemplateTest.moc"
