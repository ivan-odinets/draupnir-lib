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

#include "draupnir/qt_settings_registry/serialization/values/QColorSerializer.h"

#include <QtTest>

#include "draupnir-test/helpers/QDebugHelpers.h"

using namespace Draupnir::Settings;

using ColorResult = std::expected<QColor, QString>;
Q_DECLARE_METATYPE(ColorResult);

/*! @class QColorSerializerTest tests/modules/qt_settings_registry/unit/QColorSerializerTest/QColorSerializerTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit tests for QColor serialization and deserialization. */

class QColorSerializerTest final : public QObject
{
    Q_OBJECT

private:
    using Serializer = ValueSerializerTemplate<QColor>;

    static ColorResult invalidColorString(const QString& source) {
        return std::unexpected<QString>(
            QString("Cannot parse '%1' as a color. Expected a predefined color token "
                    "or a hexadecimal color in '#RRGGBB' or '#AARRGGBB' format.")
                .arg(source));
    }

private slots:
    void test_color_serialization_data() {
        QTest::addColumn<QColor>("color");
        QTest::addColumn<QString>("string");

        // Predefined Qt colors.
        QTest::addRow("black")
            << QColor(Qt::black) << QString("black");
        QTest::addRow("white")
            << QColor(Qt::white) << QString("white");
        QTest::addRow("gray")
            << QColor(Qt::gray) << QString("gray");
        QTest::addRow("darkgray")
            << QColor(Qt::darkGray) << QString("darkgray");
        QTest::addRow("lightgray")
            << QColor(Qt::lightGray) << QString("lightgray");
        QTest::addRow("red")
            << QColor(Qt::red) << QString("red");
        QTest::addRow("darkred")
            << QColor(Qt::darkRed) << QString("darkred");
        QTest::addRow("green")
            << QColor(Qt::green) << QString("green");
        QTest::addRow("darkgreen")
            << QColor(Qt::darkGreen) << QString("darkgreen");
        QTest::addRow("blue")
            << QColor(Qt::blue) << QString("blue");
        QTest::addRow("darkblue")
            << QColor(Qt::darkBlue) << QString("darkblue");
        QTest::addRow("cyan")
            << QColor(Qt::cyan) << QString("cyan");
        QTest::addRow("darkcyan")
            << QColor(Qt::darkCyan) << QString("darkcyan");
        QTest::addRow("magenta")
            << QColor(Qt::magenta) << QString("magenta");
        QTest::addRow("darkmagenta")
            << QColor(Qt::darkMagenta) << QString("darkmagenta");
        QTest::addRow("yellow")
            << QColor(Qt::yellow) << QString("yellow");
        QTest::addRow("darkyellow")
            << QColor(Qt::darkYellow) << QString("darkyellow");
        QTest::addRow("transparent")
            << QColor(Qt::transparent) << QString("transparent");

        // Arbitrary opaque colors.
        QTest::addRow("rgb_1")
            << QColor(18, 52, 86) << QString("#123456");
        QTest::addRow("rgb_2")
            << QColor(171, 205, 239) << QString("#abcdef");

        // Arbitrary colors with an alpha channel.
        QTest::addRow("argb_1")
            << QColor(18, 52, 86, 128) << QString("#80123456");
        QTest::addRow("argb_2")
            << QColor(171, 205, 239, 64) << QString("#40abcdef");
        QTest::addRow("argb_low_alpha")
            << QColor(18, 52, 86, 1) << QString("#01123456");
        QTest::addRow("argb_high_alpha")
            << QColor(18, 52, 86, 254) << QString("#fe123456");

        // Fully transparent colors with non-zero RGB components.
        QTest::addRow("transparent_red")
            << QColor(255, 0, 0, 0) << QString("#00ff0000");
        QTest::addRow("transparent_custom")
            << QColor(18, 52, 86, 0) << QString("#00123456");

        // Opaque colors with explicitly specified alpha.
        QTest::addRow("opaque_custom")
            << QColor(18, 52, 86, 255) << QString("#123456");

        // Canonicalization of predefined colors.
        QTest::addRow("rgb_red")
            << QColor(255, 0, 0) << QString("red");
        QTest::addRow("rgb_green")
            << QColor(0, 255, 0) << QString("green");
        QTest::addRow("rgba_transparent")
            << QColor(0, 0, 0, 0) << QString("transparent");

        // Different color specifications.
        QTest::addRow("hsv_red")
            << QColor::fromHsv(0, 255, 255) << QString("red");
        QTest::addRow("hsl_green")
            << QColor::fromHslF(1.0 / 3.0, 1.0, 0.5) << QString("green");
    }

    void test_color_serialization() {
        QFETCH(QColor, color);
        QFETCH(QString, string);

        // Canonical string representation.
        QCOMPARE(Serializer::toString(color), string);

        // Serialized variants must contain exactly a QString.
        const QVariant actual = Serializer::toVariant(color);
        QCOMPARE(actual.userType(), int(QMetaType::QString));
        QCOMPARE(actual.toString(), string);

        // Deserialization from the canonical string.
        const auto fromString = Serializer::fromString(string);
        QVERIFY(fromString.has_value());

        // Serialization preserves the 8-bit RGBA representation rather
        // than the original QColor specification.
        QCOMPARE(fromString.value().spec(), QColor::Rgb);
        QCOMPARE(fromString.value().rgba(), color.rgba());

        // Complete QVariant round-trip.
        const auto fromVariant = Serializer::fromVariant(actual);
        QVERIFY(fromVariant.has_value());
        QCOMPARE(fromVariant.value().rgba(), color.rgba());

        // Canonical representation must remain stable.
        QCOMPARE(Serializer::toString(fromVariant.value()), string);
    }

    void test_color_from_string_data() {
        QTest::addColumn<QString>("string");
        QTest::addColumn<ColorResult>("result");

        // Qt color semantics rather than SVG color semantics.
        QTest::addRow("qt_green")
            << QString("green")
            << ColorResult(QColor(0, 255, 0));
        QTest::addRow("qt_darkgreen")
            << QString("darkgreen")
            << ColorResult(QColor(0, 128, 0));
        QTest::addRow("qt_gray")
            << QString("gray")
            << ColorResult(QColor(160, 160, 164));

        // Hexadecimal representations.
        QTest::addRow("rgb_lowercase")
            << QString("#abcdef")
            << ColorResult(QColor(171, 205, 239));
        QTest::addRow("rgb_uppercase")
            << QString("#ABCDEF")
            << ColorResult(QColor(171, 205, 239));
        QTest::addRow("rgb_mixed_case")
            << QString("#AbCdEf")
            << ColorResult(QColor(171, 205, 239));
        QTest::addRow("argb_uppercase")
            << QString("#80ABCDEF")
            << ColorResult(QColor(171, 205, 239, 128));
        QTest::addRow("argb_opaque")
            << QString("#ff123456")
            << ColorResult(QColor(18, 52, 86, 255));
        QTest::addRow("argb_transparent")
            << QString("#00123456")
            << ColorResult(QColor(18, 52, 86, 0));
        QTest::addRow("hex_predefined_color")
            << QString("#ff0000")
            << ColorResult(QColor(Qt::red));

        // Empty and null strings.
        QTest::addRow("empty")
            << QString("")
            << ColorResult(std::unexpected<QString>(
                   "Cannot parse an empty string as a color."));
        QTest::addRow("null")
            << QString()
            << ColorResult(std::unexpected<QString>(
                   "Cannot parse an empty string as a color."));

        // Unsupported color names.
        QTest::addRow("unknown_color")
            << QString("randomColor")
            << invalidColorString("randomColor");
        QTest::addRow("svg_color")
            << QString("steelblue")
            << invalidColorString("steelblue");
        QTest::addRow("bitmap_color0")
            << QString("color0")
            << invalidColorString("color0");
        QTest::addRow("bitmap_color1")
            << QString("color1")
            << invalidColorString("color1");

        // Color tokens are case-sensitive.
        QTest::addRow("uppercase_token")
            << QString("RED")
            << invalidColorString("RED");
        QTest::addRow("mixed_case_token")
            << QString("Red")
            << invalidColorString("Red");

        // Whitespace is not ignored.
        QTest::addRow("leading_space")
            << QString(" red")
            << invalidColorString(" red");
        QTest::addRow("trailing_space")
            << QString("red ")
            << invalidColorString("red ");
        QTest::addRow("hex_leading_space")
            << QString(" #123456")
            << invalidColorString(" #123456");
        QTest::addRow("hex_trailing_space")
            << QString("#123456 ")
            << invalidColorString("#123456 ");

        // Unsupported or malformed hexadecimal representations.
        QTest::addRow("missing_hash")
            << QString("123456")
            << invalidColorString("123456");
        QTest::addRow("short_rgb")
            << QString("#123")
            << invalidColorString("#123");
        QTest::addRow("short_argb")
            << QString("#1234")
            << invalidColorString("#1234");
        QTest::addRow("long_rgb")
            << QString("#123456789")
            << invalidColorString("#123456789");
        QTest::addRow("rgb_16bit")
            << QString("#123456789abc")
            << invalidColorString("#123456789abc");
        QTest::addRow("invalid_rgb_digit")
            << QString("#12345g")
            << invalidColorString("#12345g");
        QTest::addRow("invalid_argb_digit")
            << QString("#gg123456")
            << invalidColorString("#gg123456");
        QTest::addRow("invalid_hex_space")
            << QString("#12 456")
            << invalidColorString("#12 456");

        // Unsupported alternative representations.
        QTest::addRow("css_rgb")
            << QString("rgb(255,0,0)")
            << invalidColorString("rgb(255,0,0)");
        QTest::addRow("decimal")
            << QString("16711680")
            << invalidColorString("16711680");
        QTest::addRow("hex_integer")
            << QString("0xff0000")
            << invalidColorString("0xff0000");
    }

    void test_color_from_string() {
        QFETCH(QString, string);
        QFETCH(ColorResult, result);

        const auto actual = Serializer::fromString(string);
        if (actual != result)
            qWarning() << "actual =" << actual << "; result =" << result;
        QCOMPARE(actual, result);
    }

    void test_color_from_variant_data() {
        QTest::addColumn<QVariant>("qvariant");
        QTest::addColumn<ColorResult>("result");

        // Native QColor values.
        QTest::addRow("native_red")
            << QVariant::fromValue(QColor(Qt::red))
            << ColorResult(QColor(Qt::red));
        QTest::addRow("native_rgb")
            << QVariant::fromValue(QColor(18, 52, 86))
            << ColorResult(QColor(18, 52, 86));
        QTest::addRow("native_argb")
            << QVariant::fromValue(QColor(18, 52, 86, 128))
            << ColorResult(QColor(18, 52, 86, 128));
        QTest::addRow("native_transparent")
            << QVariant::fromValue(QColor(Qt::transparent))
            << ColorResult(QColor(Qt::transparent));

        // Native colors with non-RGB specifications.
        const QColor hsvColor = QColor::fromHsv(120, 200, 150, 128);
        QTest::addRow("native_hsv")
            << QVariant::fromValue(hsvColor)
            << ColorResult(hsvColor);

        const QColor hslColor = QColor::fromHsl(120, 200, 150, 128);
        QTest::addRow("native_hsl")
            << QVariant::fromValue(hslColor)
            << ColorResult(hslColor);

        const QColor cmykColor = QColor::fromCmyk(20, 40, 60, 80, 128);
        QTest::addRow("native_cmyk")
            << QVariant::fromValue(cmykColor)
            << ColorResult(cmykColor);

        // Native colors with additional component precision.
        const QColor highPrecisionColor =
            QColor::fromRgba64(0x1234, 0x5678, 0x9abc, 0xdef0);
        QTest::addRow("native_high_precision")
            << QVariant::fromValue(highPrecisionColor)
            << ColorResult(highPrecisionColor);

        // String representations.
        QTest::addRow("string_token")
            << QVariant("red")
            << ColorResult(QColor(Qt::red));
        QTest::addRow("string_rgb")
            << QVariant("#123456")
            << ColorResult(QColor(18, 52, 86));
        QTest::addRow("string_argb")
            << QVariant("#80123456")
            << ColorResult(QColor(18, 52, 86, 128));

        // Invalid native colors.
        QTest::addRow("invalid_native_color")
            << QVariant::fromValue(QColor())
            << ColorResult(std::unexpected<QString>(
                   "Cannot deserialize an invalid QColor value."));

        // Invalid string representations.
        QTest::addRow("empty_string")
            << QVariant(QStringLiteral(""))
            << ColorResult(std::unexpected<QString>(
                   "Cannot parse an empty string as a color."));
        QTest::addRow("invalid_string")
            << QVariant("randomColor")
            << invalidColorString("randomColor");
        QTest::addRow("invalid_hex")
            << QVariant("#12345g")
            << invalidColorString("#12345g");

        // Unexpected variant types.
        QTest::addRow("invalid_variant")
            << QVariant()
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type '<invalid>' (value: '<not representable as string>'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));

        QTest::addRow("integer")
            << QVariant(42)
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type 'int' (value: '42'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));

        QTest::addRow("double")
            << QVariant(double(42))
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type 'double' (value: '42'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));

        QTest::addRow("byte_array_token")
            << QVariant(QByteArray("red"))
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type 'QByteArray' (value: 'red'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));

        QTest::addRow("byte_array_hex")
            << QVariant(QByteArray("#123456"))
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type 'QByteArray' (value: '#123456'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));

        QTest::addRow("json_object")
            << QVariant(QJsonObject{{"color", "red"}})
            << ColorResult(std::unexpected<QString>(
                   "Unexpected value of type 'QJsonObject' (value: '<not representable as string>'). "
                   "Expected: a QColor value, a predefined color token or a hexadecimal color string."));
    }

    void test_color_from_variant() {
        QFETCH(QVariant, qvariant);
        QFETCH(ColorResult, result);

        const auto actual = Serializer::fromVariant(qvariant);
        if (actual != result)
            qWarning() << "actual =" << actual << "; result =" << result;
        QCOMPARE(actual, result);

        // Native QColor values must retain their original specification
        // and additional component precision.
        if (actual.has_value() && qvariant.userType() == qMetaTypeId<QColor>()) {
            const QColor original = qvariant.value<QColor>();

            QCOMPARE(actual.value().spec(), original.spec());
            QVERIFY(actual.value().rgba64() == original.rgba64());
        }
    }

    void test_color_serialization_precision() {
        const QColor original =
            QColor::fromRgba64(0x1234, 0x5678, 0x9abc, 0xdef0);

        const auto serialized = Serializer::toVariant(original);
        const auto restored = Serializer::fromVariant(serialized);

        QVERIFY(restored.has_value());

        // The serialized representation preserves 8-bit RGBA channels.
        QCOMPARE(restored.value().rgba(), original.rgba());

        // Additional component precision is intentionally not preserved.
        QVERIFY(restored.value().rgba64() != original.rgba64());
    }
};

QTEST_MAIN(QColorSerializerTest)

#include "QColorSerializerTest.moc"
