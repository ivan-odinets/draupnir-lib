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

#include "draupnir/qt_settings_registry/serialization/values/FloatingPointSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using FloatResult = std::expected<float, QString>;
Q_DECLARE_METATYPE(FloatResult);

using DoubleResult = std::expected<double, QString>;
Q_DECLARE_METATYPE(DoubleResult);

Q_DECLARE_METATYPE(long double);

using LongDoubleResult = std::expected<long double, QString>;
Q_DECLARE_METATYPE(LongDoubleResult);

/*! @class FloatSerializerTemplateTest tests/modules/qt_settings_registry/unit/FloatSerializerTemplateTest/FloatSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistry */

class FloatSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private slots:
    void test_float_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<FloatResult>("result");

        QTest::addRow("float(1.2)")
            << QVariant(float(1.2))
            << FloatResult(float(1.2));
        QTest::addRow("1.2")
            << QVariant("1.2")
            << FloatResult(float(1.2));
        QTest::addRow("double(1.2)")
            << QVariant(double(1.2))
            << FloatResult(std::unexpected<QString>("Unexpected value of type 'double' (value: '1.2'). Expected: a 'float' value or a numeric string."));
        QTest::addRow("random stuff")
            << QVariant("random stuff")
            << FloatResult(std::unexpected<QString>("Cannot parse 'random stuff' as float."));
        QTest::addRow("negative_exponent")
            << QVariant("-1.25e-1")
            << FloatResult(-0.125f);
        QTest::addRow("float_overflow")
            << QVariant("1e39")
            << FloatResult(std::unexpected<QString>("Cannot parse '1e39' as float."));
    }

    void test_float_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(FloatResult, result);

        const auto actual = ValueSerializerTemplate<float>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual, result);
    }

    void test_float_to_variant_data() {
        QTest::addColumn<float>("number");
        QTest::addColumn<int>("precision");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("-1.2f")
            << -1.2f
            << 3
            << QVariant("-1.2");
        QTest::addRow("3.14...")
            << float(M_PI)
            << 4
            << QVariant("3.142");
        QTest::addRow("1.23456789...")
            << float(1.23456789)
            << 4
            << QVariant("1.235");
    }

    void test_float_to_variant() {
        QFETCH(float, number);
        QFETCH(int, precision);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<float>::toVariant(number, precision);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_double_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<DoubleResult>("result");

        QTest::addRow("double(1.2)")
            << QVariant(double(1.2))
            << DoubleResult(double(1.2));
        QTest::addRow("1.2")
            << QVariant("1.2")
            << DoubleResult(double(1.2));
        QTest::addRow("float(1.2)")
            << QVariant(1.2f)
            << DoubleResult(std::unexpected<QString>("Unexpected value of type 'float' (value: '1.2'). Expected: a 'double' value or a numeric string."));
        QTest::addRow("random stuff")
            << QVariant("random stuff")
            << DoubleResult(std::unexpected<QString>("Cannot parse 'random stuff' as double."));
        QTest::addRow("double_precision")
            << QVariant("1.2345678901234567")
            << DoubleResult(1.2345678901234567);
        QTest::addRow("double_overflow")
            << QVariant("1e309")
            << DoubleResult(std::unexpected<QString>("Cannot parse '1e309' as double."));
    }

    void test_double_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(DoubleResult, result);

        const auto actual = ValueSerializerTemplate<double>::fromVariant(qvariant);
        if (actual != result) {
            qWarning()
            << "actual = " << actual << "; result = "<<result;
        }
        QCOMPARE(actual, result);
    }

    void test_double_to_variant_data() {
        QTest::addColumn<double>("number");
        QTest::addColumn<int>("precision");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("double(-1.2)")
            << double(-1.2)
            << 3
            << QVariant("-1.2");
        QTest::addRow("3.14...")
            << double(M_PI)
            << 3
            << QVariant("3.14");
    }

    void test_double_to_variant() {
        QFETCH(double, number);
        QFETCH(int, precision);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<double>::toVariant(number, precision);
        if (actual != result) {
            qWarning()
            << "actual = " << actual << "; result = "<<result;
        }
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_long_double_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<LongDoubleResult>("result");

        QTest::addRow("1.2L")
            << QVariant::fromValue(1.2L)
            << LongDoubleResult(1.2L);
        QTest::addRow("1.2")
            << QVariant("1.2")
            << LongDoubleResult(1.2L);
        QTest::addRow("float(1.2)")
            << QVariant::fromValue<float>(1.2f)
            << LongDoubleResult(std::unexpected<QString>("Unexpected value of type 'float' (value: '1.2'). Expected: a 'long double' value or a numeric string."));
        QTest::addRow("random stuff")
            << QVariant("random stuff")
            << LongDoubleResult(std::unexpected<QString>("Cannot parse 'random stuff' as long double."));
        QTest::addRow("trailing_characters")
            << QVariant("1.25abc")
            << LongDoubleResult(std::unexpected<QString>(
                   "Cannot parse '1.25abc' as long double."));
        QTest::addRow("long_double_overflow")
            << QVariant("1e99999")
            << LongDoubleResult(std::unexpected<QString>(
                   "Cannot parse '1e99999' as long double."));
    }

    void test_long_double_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(LongDoubleResult, result);

        const auto actual = ValueSerializerTemplate<long double>::fromVariant(qvariant);
        if (actual != result) {
            qWarning()
            << "actual = " << actual << "; result = "<<result;
        }
        QCOMPARE(actual, result);
    }

    void test_long_double_to_variant_data() {
        QTest::addColumn<long double>("number");
        QTest::addColumn<int>("precision");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("double(-1.2)")
            << (long double)(-1.2)
            << 3
            << QVariant("-1.2");
        QTest::addRow("3.14...")
            << (long double)(M_PI)
            << 3
            << QVariant("3.14");
    }

    void test_long_double_to_variant() {
        QFETCH(long double, number);
        QFETCH(int, precision);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<long double>::toVariant(number, precision);
        if (actual != result) {
            qWarning()
            << "actual = " << actual << "; result = "<<result;
        }
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_default_precision_roundtrip() {
        const auto verify = []<typename Float>(Float expected) {
            using Serializer = ValueSerializerTemplate<Float>;

            const QVariant stored = Serializer::toVariant(expected);
            QCOMPARE(stored.userType(), int(QMetaType::QString));

            const auto actual = Serializer::fromVariant(stored);
            QVERIFY2(actual.has_value(), actual.has_value() ? "" : qPrintable(actual.error()));
            QVERIFY(actual.value() == expected);
        };

        verify(std::nextafter(1.0f, 2.0f));
        verify(std::nextafter(1.0, 2.0));
        verify(std::nextafter(1.0L, 2.0L));
    }
};

QTEST_APPLESS_MAIN(FloatSerializerTemplateTest)

#include "FloatSerializerTemplateTest.moc"
