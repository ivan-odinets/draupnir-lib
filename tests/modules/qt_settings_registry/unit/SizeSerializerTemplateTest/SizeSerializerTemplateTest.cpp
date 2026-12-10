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

#include "draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using QSizeResult = std::expected<QSize, QString>;
Q_DECLARE_METATYPE(QSizeResult);

using QSizeFResult = std::expected<QSizeF, QString>;
Q_DECLARE_METATYPE(QSizeFResult);

/*! @class SizeSerializerTemplateTest tests/modules/qt_settings_registry/unit/SizeSerializerTemplateTest/SizeSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests */

class SizeSerializerTemplateTest final : public QObject
{
    Q_OBJECT

private slots:
    void test_qsize_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<QSizeResult>("result");

        // Successfull
        QTest::addRow("42x42")
            << QVariant("42x42")
            << QSizeResult(QSize(42,42));
        QTest::addRow("0x0")
            << QVariant("0x0")
            << QSizeResult(QSize(0,0));
        QTest::addRow("3s")
            << QVariant("-42x-42")
            << QSizeResult(QSize(-42, -42));
        QTest::addRow("4s")
            << QVariant(QSize(42,42))
            << QSizeResult(QSize(42,42));
        QTest::addRow("mixed_signs")
            << QVariant("-12x8")
            << QSizeResult(QSize(-12, 8));

        // Wrong
        QTest::addRow("empty_string")
            << QVariant("")
            << QSizeResult(std::unexpected<QString>("Invalid QSize representation ''. Expected format '<width>x<height>'."));
        QTest::addRow("missing_separator")
            << QVariant("10-10")
            << QSizeResult(std::unexpected<QString>("Invalid QSize representation '10-10'. Expected format '<width>x<height>'."));
        QTest::addRow("uppercase_separator")
            << QVariant("10X10")
            << QSizeResult(std::unexpected<QString>("Invalid QSize representation '10X10'. Expected format '<width>x<height>'."));
        QTest::addRow("extra_separator")
            << QVariant("10xx10")
            << QSizeResult(std::unexpected<QString>("Invalid QSize representation '10xx10'. Expected format '<width>x<height>'."));
        QTest::addRow("empty_width")
            << QVariant("x10")
            << QSizeResult(std::unexpected<QString>("Invalid width component '' in QSize representation 'x10'. Expected an integer."));
        QTest::addRow("empty_height")
            << QVariant("10x")
            << QSizeResult(std::unexpected<QString>("Invalid height component '' in QSize representation '10x'. Expected an integer."));
        QTest::addRow("width_overflow")
            << QVariant("2147483648x10")
            << QSizeResult(std::unexpected<QString>("Invalid width component '2147483648' in QSize representation '2147483648x10'. Expected an integer."));
        QTest::addRow("height_overflow")
            << QVariant("10x2147483648")
            << QSizeResult(std::unexpected<QString>("Invalid height component '2147483648' in QSize representation '10x2147483648'. Expected an integer."));
        QTest::addRow("fractional_width")
            << QVariant("12.5x8.25")
            << QSizeResult(std::unexpected<QString>("Invalid width component '12.5' in QSize representation '12.5x8.25'. Expected an integer."));
        QTest::addRow("fractional_height")
            << QVariant("12x8.25")
            << QSizeResult(std::unexpected<QString>("Invalid height component '8.25' in QSize representation '12x8.25'. Expected an integer."));
        QTest::addRow("wrong_metatype")
            << QVariant(42)
            << QSizeResult(std::unexpected<QString>("Unexpected value of type 'int' (value: '42'). Expected: a QSize value or a string in '<width>x<height>' format."));
    }

    void test_qsize_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(QSizeResult, result);

        const auto actual = ValueSerializerTemplate<QSize>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual, result);
    }

    void test_qsize_to_variant_data() {
        QTest::addColumn<QSize>("size");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("1s")
            << QSize(42,42)
            << QVariant("42x42");
        QTest::addRow("2s")
            << QSize(0,0)
            << QVariant("0x0");
        QTest::addRow("3s")
            << QSize(-42,-42)
            << QVariant("-42x-42");
        QTest::addRow("mixed_signs")
            << QSize(-12, 8)
            << QVariant("-12x8");
    }

    void test_qsize_to_variant() {
        QFETCH(QSize, size);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<QSize>::toVariant(size);
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }

    void test_qsizef_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<QSizeFResult>("result");

        QTest::addRow("1s")
            << QVariant("42.42x42.12")
            << QSizeFResult(QSizeF(42.42,42.12));
        QTest::addRow("native_qsizef")
            << QVariant::fromValue(QSizeF(12.5, 8.25))
            << QSizeFResult(QSizeF(12.5, 8.25));
        QTest::addRow("fractional_components")
            << QVariant("12.5x8.25")
            << QSizeFResult(QSizeF(12.5, 8.25));
        QTest::addRow("fractional_height")
            << QVariant("12x8.25")
            << QSizeFResult(QSizeF(12, 8.25));
        QTest::addRow("zero_and_negative")
            << QVariant("0x-0.5")
            << QSizeFResult(QSizeF(0, -0.5));
        QTest::addRow("scientific_notation")
            << QVariant("1.25e2x-2.5e-1")
            << QSizeFResult(QSizeF(125, -0.25));
        QTest::addRow("extra_separator")
            << QVariant("1x2x3")
            << QSizeFResult(std::unexpected<QString>("Invalid QSizeF representation '1x2x3'. Expected format '<width>x<height>'."));
        QTest::addRow("invalid_width")
            << QVariant("abcx8.25")
            << QSizeFResult(std::unexpected<QString>("Invalid width component 'abc' in QSizeF representation 'abcx8.25'. Expected a floating-point number."));
        QTest::addRow("invalid_height")
            << QVariant("12.5xabc")
            << QSizeFResult(std::unexpected<QString>("Invalid height component 'abc' in QSizeF representation '12.5xabc'. Expected a floating-point number."));
        QTest::addRow("wrong_metatype")
            << QVariant(42)
            << QSizeFResult(std::unexpected<QString>("Unexpected value of type 'int' (value: '42'). Expected: a QSizeF value or a string in '<width>x<height>' format."));
    }

    void test_qsizef_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(QSizeFResult, result);

        const auto actual = ValueSerializerTemplate<QSizeF>::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual = " << actual << "; result = "<<result;
        QCOMPARE(actual, result);
    }

    void test_qsizef_to_variant_data() {
        QTest::addColumn<QSizeF>("size");
        QTest::addColumn<int>("precision");
        QTest::addColumn<QVariant>("result");

        QTest::addRow("fractional_components")
            << QSizeF(12.5, 8.25)
            << std::numeric_limits<qreal>::max_digits10
            << QVariant("12.5x8.25");

        QTest::addRow("zero_and_negative")
            << QSizeF(0, -0.5)
            << std::numeric_limits<qreal>::max_digits10
            << QVariant("0x-0.5");

        QTest::addRow("three_significant_digits")
            << QSizeF(12.375, 0.15625)
            << 3
            << QVariant("12.4x0.156");
    }

    void test_qsizef_to_variant() {
        QFETCH(QSizeF, size);
        QFETCH(int, precision);
        QFETCH(QVariant, result);

        const auto actual = ValueSerializerTemplate<QSizeF>::toVariant(size, precision);
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual, result);
    }
};

QTEST_APPLESS_MAIN(SizeSerializerTemplateTest)

#include "SizeSerializerTemplateTest.moc"
