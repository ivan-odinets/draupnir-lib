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

#include <QtTest>

#include "draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h"

#include "draupnir-test/mocks/SettingsBackendMockTemplate.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"
#include "draupnir-test/traits/settings/IntegerSettingTraits.h"
#include "draupnir-test/traits/settings/PointSettingTraits.h"
#include "draupnir-test/traits/settings/StringSettingTraits.h"
#include "draupnir-test/traits/settings/SizeSettingTraits.h"

using namespace Draupnir::Settings;

// Minimum-only trait
static_assert(std::is_same_v<MinimumRestrictedIntSettingTrait::Value, int>);
static_assert(MinimumRestrictedIntSettingTrait::settingKeyView() == "min_int_only");

static_assert(SettingTrait::HasMinimumValue<MinimumRestrictedIntSettingTrait>);
static_assert(!SettingTrait::HasMaximumValue<MinimumRestrictedIntSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<MinimumRestrictedIntSettingTrait>);

static_assert(MinimumRestrictedIntSettingTrait::defaultValue() == 42);
static_assert(MinimumRestrictedIntSettingTrait::minimumValue() == 10);

// Maximum-only trait
static_assert(std::is_same_v<MaximumRestrictedIntSettingTrait::Value, int>);
static_assert(MaximumRestrictedIntSettingTrait::settingKeyView() == "max_int_only");

static_assert(!SettingTrait::HasMinimumValue<MaximumRestrictedIntSettingTrait>);
static_assert(SettingTrait::HasMaximumValue<MaximumRestrictedIntSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<MaximumRestrictedIntSettingTrait>);

static_assert(MaximumRestrictedIntSettingTrait::defaultValue() == 42);
static_assert(MaximumRestrictedIntSettingTrait::maximumValue() == 100);

// Minimum and maximum trait
static_assert(std::is_same_v<RestrictedIntSettingTrait::Value, int>);
static_assert(RestrictedIntSettingTrait::settingKeyView() == "randomRestrictedInteger");

static_assert(SettingTrait::HasMinimumValue<RestrictedIntSettingTrait>);
static_assert(SettingTrait::HasMaximumValue<RestrictedIntSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<RestrictedIntSettingTrait>);

static_assert(RestrictedIntSettingTrait::defaultValue() == 42);
static_assert(RestrictedIntSettingTrait::minimumValue() == 10);
static_assert(RestrictedIntSettingTrait::maximumValue() == 100);

// Unrestricted short trait
static_assert(std::is_same_v<ShortSettingTrait::Value, short>);
static_assert(ShortSettingTrait::settingKeyView() == "randomShort");

static_assert(!SettingTrait::HasMinimumValue<ShortSettingTrait>);
static_assert(!SettingTrait::HasMaximumValue<ShortSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<ShortSettingTrait>);

static_assert(ShortSettingTrait::defaultValue() == 42);

// Restricted double trait
static_assert(std::is_same_v<RestrictedDoubleSettingTrait::Value, double>);
static_assert(RestrictedDoubleSettingTrait::settingKeyView() == "randomRestrictedDouble");

static_assert(RestrictedDoubleSettingTrait::defaultValue() == 3.142);
static_assert(SettingTrait::HasMinimumValue<RestrictedDoubleSettingTrait>);
static_assert(SettingTrait::HasMaximumValue<RestrictedDoubleSettingTrait>);
static_assert(SettingTrait::HasSignificantDigits<RestrictedDoubleSettingTrait>);

static_assert(RestrictedDoubleSettingTrait::minimumValue() == 0.0);
static_assert(RestrictedDoubleSettingTrait::maximumValue() == 100.0);
static_assert(RestrictedDoubleSettingTrait::significantDigits() == 4);

// Rounded QPointF trait
static_assert(std::is_same_v<RoundedQPointFSettingTrait::Value, QPointF>);
static_assert(RoundedQPointFSettingTrait::settingKeyView() == "RoundedQPointF");

static_assert(!SettingTrait::HasMinimumValue<RoundedQPointFSettingTrait>);
static_assert(!SettingTrait::HasMaximumValue<RoundedQPointFSettingTrait>);
static_assert(SettingTrait::HasSignificantDigits<RoundedQPointFSettingTrait>);

static_assert(RoundedQPointFSettingTrait::significantDigits() == 2);
static_assert(RoundedQPointFSettingTrait::defaultValue().x() == qreal(4.2));
static_assert(RoundedQPointFSettingTrait::defaultValue().y() == qreal(4.2));

// Rounded QSizeF trait
static_assert(std::is_same_v<RoundedFloatingSizeTrait::Value, QSizeF>);

static_assert(!SettingTrait::HasMinimumValue<RoundedFloatingSizeTrait>);
static_assert(!SettingTrait::HasMaximumValue<RoundedFloatingSizeTrait>);
static_assert(SettingTrait::HasSignificantDigits<RoundedFloatingSizeTrait>);

static_assert(RoundedFloatingSizeTrait::significantDigits() == 4);

// Unrestricted double trait
static_assert(std::is_same_v<DoubleSettingTrait::Value, double>);

static_assert(!SettingTrait::HasMinimumValue<DoubleSettingTrait>);
static_assert(!SettingTrait::HasMaximumValue<DoubleSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<DoubleSettingTrait>);

// Unrestricted QSize trait
static_assert(std::is_same_v<SizeSettingTrait::Value, QSize>);

static_assert(!SettingTrait::HasMinimumValue<SizeSettingTrait>);
static_assert(!SettingTrait::HasMaximumValue<SizeSettingTrait>);
static_assert(!SettingTrait::HasSignificantDigits<SizeSettingTrait>);

// Platform-specific
static_assert(std::numeric_limits<short>::min() == -32768);
static_assert(std::numeric_limits<short>::max() == 32767);

static_assert(std::numeric_limits<int>::min() == -2147483648LL);
static_assert(std::numeric_limits<int>::max() == 2147483647LL);

static_assert(std::numeric_limits<qint64>::digits == 63);

static_assert(std::numeric_limits<double>::is_iec559);
static_assert(std::numeric_limits<double>::digits == 53);
static_assert(std::numeric_limits<double>::max_exponent == 1024);

static_assert(std::is_same_v<qreal, double>);

/*! @class SettingTraitSerializerTemplateTest tests/modules/settings_registry/unit/SettingTraitSerializerTemplateTest/SettingTraitSerializerTemplateTest.cpp
 *  @ingroup QtSettingsRegistryTests
 *  @brief Unit test for @ref Draupnir::Settings::SettingTraitSerializerTemplateTest.
 * @todo Tests: Add custom complex setting trait test.
 * @todo Tests: Add test for qWarning() when writing sth out of supported range. */

class SettingTraitSerializerTemplateTest final : public QObject
{
    Q_OBJECT
private:
    using MockBackend = SettingsBackendMockTemplate<
        QStringSettingTrait,
        QStringListSettingTrait,
        SizeSettingTrait,
        DoubleSettingTrait,
        RestrictedDoubleSettingTrait,
        RoundedFloatingSizeTrait,
        RoundedQPointFSettingTrait,
        ShortSettingTrait,
        RestrictedIntSettingTrait,
        MinimumRestrictedIntSettingTrait,
        MaximumRestrictedIntSettingTrait
    >;

    using QStringSerializer = SettingTraitSerializerTemplate<QStringSettingTrait>;
    QString dummyString{"I Am The String"};

    using QStringListSerializer = SettingTraitSerializerTemplate<QStringListSettingTrait>;
    QStringList dummyStringList{ "/etc/passwd", "/dev/urandom", "/dev/ass"
    };

    using QSizeSerializer = SettingTraitSerializerTemplate<SizeSettingTrait>;
    using RoundedQSizeFSerializer = SettingTraitSerializerTemplate<RoundedFloatingSizeTrait>;

    using RoundedQPointFSerializer = SettingTraitSerializerTemplate<RoundedQPointFSettingTrait>;

    using DoubleSerializer = SettingTraitSerializerTemplate<DoubleSettingTrait>;
    using RestrictedDoubleSerializer = SettingTraitSerializerTemplate<RestrictedDoubleSettingTrait>;

    using ShortSerializer = SettingTraitSerializerTemplate<ShortSettingTrait>;
    using RestrictedIntSerializer = SettingTraitSerializerTemplate<RestrictedIntSettingTrait>;
    using MinimumRestrictedIntSerializer = SettingTraitSerializerTemplate<MinimumRestrictedIntSettingTrait>;
    using MaximumRestrictedIntSerializer = SettingTraitSerializerTemplate<MaximumRestrictedIntSettingTrait>;

    MockBackend mockBackend;

private slots:
    void init() { mockBackend.reset(); }

    void test_minimum_only_restricted_traits_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<qint64>("expected");
        QTest::addColumn<QString>("warning");

        QTest::addRow("empty_string")
            << QVariant("")
            << (qint64)MinimumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'min_int_only'. The default (42) will be used. Reason: Cannot parse an empty string as a decimal integer.");
        QTest::addRow("random_string")
            << QVariant("I AM RANDOM STUFF")
            << (qint64)MinimumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'min_int_only'. The default (42) will be used. Reason: Cannot parse 'I AM RANDOM STUFF' as a decimal integer.");
        QTest::addRow("below_limit")
            << QVariant(MinimumRestrictedIntSettingTrait::minimumValue() - 1)
            << (qint64)MinimumRestrictedIntSettingTrait::defaultValue()
            << QString("Value stored for setting 'min_int_only' (9) is below minimum allowed value (10). The default value (42) will be used.");
        QTest::addRow("minimum")
            << QVariant(QString::number(MinimumRestrictedIntSettingTrait::minimumValue()))
            << (qint64)MinimumRestrictedIntSettingTrait::minimumValue()
            << QString("");
        QTest::addRow("above_minimum")
            << QVariant("50")
            << (qint64)50
            << QString("");
        QTest::addRow("max_int")
            << QVariant(QString::number(std::numeric_limits<int>::max()))
            << (qint64)std::numeric_limits<int>::max()
            << QString("");
        QTest::addRow("above_max_int")
            << QVariant(QString::number(std::numeric_limits<qint64>::max()))
            << (qint64)MinimumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'min_int_only'. The default (42) will be used. Reason: Integer '9223372036854775807' is outside the range [-2147483648, 2147483647].");
    }

    void test_minimum_only_restricted_traits() {
        QFETCH(QVariant, value);
        // Will be converted to int
        QFETCH(qint64, expected);
        QFETCH(QString, warning);

        // Given
        mockBackend.setVariant<MinimumRestrictedIntSettingTrait>(value);
        // Than
        if (!warning.isEmpty())
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());
        QCOMPARE(MinimumRestrictedIntSerializer::load(&mockBackend), expected);
    }

    void test_maximum_only_restricted_traits_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<qint64>("expected");
        QTest::addColumn<QString>("warning");

        QTest::addRow("empty_string")
            << QVariant("")
            << (qint64)MaximumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'max_int_only'. The default (42) will be used. Reason: Cannot parse an empty string as a decimal integer.");
        QTest::addRow("random_string")
            << QVariant("I AM RANDOM STUFF")
            << (qint64)MaximumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'max_int_only'. The default (42) will be used. Reason: Cannot parse 'I AM RANDOM STUFF' as a decimal integer.");
        QTest::addRow("above_limit")
            << QVariant("101")
            << (qint64)MaximumRestrictedIntSettingTrait::defaultValue()
            << QString("Value stored for setting 'max_int_only' (101) is above maximum allowed value (100). The default value (42) will be used.");
        QTest::addRow("maximum")
            << QVariant("100")
            << (qint64)100
            << QString("");
        QTest::addRow("below_maximum")
            << QVariant("50")
            << (qint64)50
            << QString("");
        QTest::addRow("min_int")
            << QVariant(QString::number(std::numeric_limits<int>::min()))
            << (qint64)std::numeric_limits<int>::min()
            << QString("");
        QTest::addRow("below_max_int")
            << QVariant(QString::number(std::numeric_limits<qint64>::min()))
            << (qint64)MaximumRestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'max_int_only'. The default (42) will be used. Reason: Integer '-9223372036854775808' is outside the range [-2147483648, 2147483647].");
    }

    void test_maximum_only_restricted_traits() {
        QFETCH(QVariant, value);
        // Will be converted to int
        QFETCH(qint64, expected);
        QFETCH(QString, warning);

        // Given
        mockBackend.setVariant<MaximumRestrictedIntSettingTrait>(value);
        // Than
        if (!warning.isEmpty())
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());
        QCOMPARE(MaximumRestrictedIntSerializer::load(&mockBackend), expected);
    }

    void test_minimum_and_maximum_restricted_traits_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<qint64>("expected");
        QTest::addColumn<QString>("warning");

        QTest::addRow("empty_string")
            << QVariant("")
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomRestrictedInteger'. The default (42) will be used. Reason: Cannot parse an empty string as a decimal integer.");
        QTest::addRow("random_string")
            << QVariant("I AM RANDOM STUFF")
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomRestrictedInteger'. The default (42) will be used. Reason: Cannot parse 'I AM RANDOM STUFF' as a decimal integer.");
        QTest::addRow("below_limit")
            << QVariant(RestrictedIntSettingTrait::minimumValue() - 1)
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Value stored for setting 'randomRestrictedInteger' (9) is below minimum allowed value (10). The default value (42) will be used.");
        QTest::addRow("minimum")
            << QVariant(QString::number(RestrictedIntSettingTrait::minimumValue()))
            << (qint64)RestrictedIntSettingTrait::minimumValue()
            << QString("");
        QTest::addRow("above_minimum")
            << QVariant(QString::number(RestrictedIntSettingTrait::minimumValue()+1))
            << (qint64)RestrictedIntSettingTrait::minimumValue()+1
            << QString("");
        QTest::addRow("maximum")
            << QVariant(QString::number(RestrictedIntSettingTrait::maximumValue()))
            << (qint64)RestrictedIntSettingTrait::maximumValue()
            << QString("");
        QTest::addRow("below_maximum")
            << QVariant(QString::number(RestrictedIntSettingTrait::maximumValue()-1))
            << (qint64)RestrictedIntSettingTrait::maximumValue()-1
            << QString("");
        QTest::addRow("max_int")
            << QVariant(QString::number(std::numeric_limits<int>::max()))
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Value stored for setting 'randomRestrictedInteger' (2147483647) is above maximum allowed value (100). The default value (42) will be used.");
        QTest::addRow("above_max_int")
            << QVariant(QString::number(std::numeric_limits<qint64>::max()))
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomRestrictedInteger'. The default (42) will be used. Reason: Integer '9223372036854775807' is outside the range [-2147483648, 2147483647].");
        QTest::addRow("min_int")
            << QVariant(QString::number(std::numeric_limits<int>::min()))
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Value stored for setting 'randomRestrictedInteger' (-2147483648) is below minimum allowed value (10). The default value (42) will be used.");
        QTest::addRow("below_min_int")
            << QVariant(QString::number(std::numeric_limits<qint64>::min()))
            << (qint64)RestrictedIntSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomRestrictedInteger'. The default (42) will be used. Reason: Integer '-9223372036854775808' is outside the range [-2147483648, 2147483647].");
    }

    void test_minimum_and_maximum_restricted_traits() {
        QFETCH(QVariant, value);
        // Will be converted to int
        QFETCH(qint64, expected);
        QFETCH(QString, warning);

        // Given
        mockBackend.setVariant<RestrictedIntSettingTrait>(value);
        // Than
        if (!warning.isEmpty())
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());
        QCOMPARE(RestrictedIntSerializer::load(&mockBackend), expected);
    }

    void test_rounded_only_traits_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<QPointF>("expected");
        QTest::addColumn<QString>("warning");

        QTest::addRow("empty_string")
            << QVariant("")
            << RoundedQPointFSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'RoundedQPointF'. The default (4.2:4.2) will be used. Reason: Invalid QPointF representation ''. Expected format '<x>:<y>'.");
        QTest::addRow("random_string")
            << QVariant("Trust Me I Am Not A Point")
            << RoundedQPointFSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'RoundedQPointF'. The default (4.2:4.2) will be used. Reason: Invalid QPointF representation 'Trust Me I Am Not A Point'. Expected format '<x>:<y>'.");
        QTest::addRow("wrong_syntax")
            << QVariant("4.2:")
            << RoundedQPointFSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'RoundedQPointF'. The default (4.2:4.2) will be used. Reason: Invalid y component '' in QPointF representation '4.2:'. Expected a floating-point number.");
        QTest::addRow("no_rounding")
            << QVariant("4.1:2.1")
            << QPointF(4.1,2.1)
            << QString("");
        QTest::addRow("y_rounded_down")
            << QVariant("4.1:4.5317171717")
            << QPointF(4.1,4.5)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (4.1:4.5317171717) to 2 significant digits (4.1:4.5).");
        QTest::addRow("y_rounded_up")
            << QVariant("2.2317171717:4.16")
            << QPointF(2.2,4.2)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (2.2317171717:4.16) to 2 significant digits (2.2:4.2).");
        QTest::addRow("x_rounded_down")
            << QVariant("2.2317171717:4.1")
            << QPointF(2.2,4.1)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (2.2317171717:4.1) to 2 significant digits (2.2:4.1).");
        QTest::addRow("x_rounded_up")
            << QVariant("2.2717171717:4.1")
            << QPointF(2.3,4.1)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (2.2717171717:4.1) to 2 significant digits (2.3:4.1).");
        QTest::addRow("both_rounded_down")
            << QVariant("2.23:4.11")
            << QPointF(2.2,4.1)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (2.23:4.11) to 2 significant digits (2.2:4.1).");
        QTest::addRow("both_rounded_up")
            << QVariant("2.15:4.09")
            << QPointF(2.2,4.1)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (2.15:4.09) to 2 significant digits (2.2:4.1).");
        QTest::addRow("negative_components")
            << QVariant("-4.16:-2.23")
            << QPointF(-4.2,-2.2)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (-4.16:-2.23) to 2 significant digits (-4.2:-2.2).");
        QTest::addRow("zero_x")
            << QVariant("0:4.16")
            << QPointF(0,4.2)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (0:4.16) to 2 significant digits (0:4.2).");
        QTest::addRow("zero_y")
            << QVariant("4.16:0")
            << QPointF(4.2,0)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (4.16:0) to 2 significant digits (4.2:0).");
        QTest::addRow("both_zero")
            << QVariant("0:0")
            << QPointF(0,0)
            << QString("");
        QTest::addRow("different_orders_of_magnitude")
            << QVariant("12345:0.00012345")
            << QPointF(12000,0.00012)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (12345:0.00012345) to 2 significant digits (12000:0.00012).");
        QTest::addRow("exponent_change")
            << QVariant("9.99:99.9")
            << QPointF(10,100)
            << QString("Rounded stored value for setting 'RoundedQPointF' of type 'QPointF' (9.99:99.9) to 2 significant digits (10:100).");
        QTest::addRow("x_rounding_failure")
            << QVariant::fromValue(QPointF(std::numeric_limits<qreal>::max(),4.2))
            << RoundedQPointFSettingTrait::defaultValue()
            << QString("Failed to round stored value for setting 'RoundedQPointF' of type 'QPointF' (1.7976931348623157e+308:4.2) to 2 significant digits due to floating-point range limitations. The default value (4.2:4.2) will be used.");
        QTest::addRow("y_rounding_failure")
            << QVariant::fromValue(QPointF(4.2,std::numeric_limits<qreal>::max()))
            << RoundedQPointFSettingTrait::defaultValue()
            << QString("Failed to round stored value for setting 'RoundedQPointF' of type 'QPointF' (4.2:1.7976931348623157e+308) to 2 significant digits due to floating-point range limitations. The default value (4.2:4.2) will be used.");
    }

    void test_rounded_only_traits() {
        QFETCH(QVariant, value);
        QFETCH(QPointF, expected);
        QFETCH(QString, warning);

        // Given
        mockBackend.setVariant<RoundedQPointFSettingTrait>(value);
        // Than
        if (!warning.isEmpty())
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());
        QCOMPARE(RoundedQPointFSerializer::load(&mockBackend), expected);
    }

    void test_reading_values_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<short>("expected");
        QTest::addColumn<QString>("warning");

        QTest::addRow("valid_negative")
            << QVariant("-50")
            << short(-50)
            << QString("");
        QTest::addRow("valid_positive")
            << QVariant("50")
            << short(50)
            << QString("");
        QTest::addRow("empty_string")
            << QVariant("")
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Cannot parse an empty string as a decimal integer.");
        QTest::addRow("too_big_integer")
            << QVariant(QString::number(std::numeric_limits<int>::max()))
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Integer '2147483647' is outside the range [-32768, 32767].");
        QTest::addRow("too_small_integer")
            << QVariant(QString::number(std::numeric_limits<int>::min()))
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Integer '-2147483648' is outside the range [-32768, 32767].");
        QTest::addRow("double")
            << QVariant("1.2")
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Cannot parse '1.2' as a decimal integer.");
        QTest::addRow("QSize")
            << QVariant("42x42")
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Cannot parse '42x42' as a decimal integer.");
        QTest::addRow("random_string")
            << QVariant("Maybe an integer?")
            << ShortSettingTrait::defaultValue()
            << QString("Failed to parse stored value for setting 'randomShort'. The default (42) will be used. Reason: Cannot parse 'Maybe an integer?' as a decimal integer.");
    }

    void test_rounded_and_restricted_traits_data() {
        QTest::addColumn<QVariant>("value");
        QTest::addColumn<double>("expected");
        QTest::addColumn<QStringList>("warnings");

        QTest::addRow("no_rounding")
            << QVariant("42")
            << 42.0
            << QStringList{};
        QTest::addRow("rounded_down")
            << QVariant("42.421")
            << 42.42
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (42.421) to 4 significant digits (42.42)."
               };
        QTest::addRow("rounded_up")
            << QVariant("42.429")
            << 42.43
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (42.429) to 4 significant digits (42.43)."
               };
        QTest::addRow("small_value")
            << QVariant("0.000123456")
            << 0.0001235
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (0.000123456) to 4 significant digits (0.0001235)."
               };
        QTest::addRow("zero")
            << QVariant("0")
            << 0.0
            << QStringList{};
        QTest::addRow("rounded_to_maximum_from_below")
            << QVariant("99.999")
            << 100.0
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (99.999) to 4 significant digits (100)."
               };
        QTest::addRow("rounded_to_maximum_from_above")
            << QVariant("100.01")
            << 100.0
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (100.01) to 4 significant digits (100)."
               };
        QTest::addRow("above_maximum_after_rounding")
            << QVariant("100.09")
            << RestrictedDoubleSettingTrait::defaultValue()
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (100.09) to 4 significant digits (100.1).",
                   "Value stored for setting 'randomRestrictedDouble' (100.1) is above maximum allowed value (100). The default value (3.142) will be used."
               };
        QTest::addRow("below_minimum_after_rounding")
            << QVariant("-1.234567")
            << RestrictedDoubleSettingTrait::defaultValue()
            << QStringList{
                   "Rounded stored value for setting 'randomRestrictedDouble' of type 'double' (-1.234567) to 4 significant digits (-1.235).",
                   "Value stored for setting 'randomRestrictedDouble' (-1.235) is below minimum allowed value (0). The default value (3.142) will be used."
               };
        QTest::addRow("rounding_failure")
            << QVariant::fromValue(std::numeric_limits<double>::max())
            << RestrictedDoubleSettingTrait::defaultValue()
            << QStringList{
                    "Failed to round stored value for setting 'randomRestrictedDouble' of type 'double' (1.7976931348623157e+308) to 4 significant digits due to floating-point range limitations. The default value (3.142) will be used."
               };
    }

    void test_rounded_and_restricted_traits() {
        QFETCH(QVariant, value);
        QFETCH(double, expected);
        QFETCH(QStringList, warnings);

        // Given
        mockBackend.setVariant<RestrictedDoubleSettingTrait>(value);

        // When
        for (const QString& warning : warnings)
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());

        const double received = RestrictedDoubleSerializer::load(&mockBackend);

        // Then
        QCOMPARE(received, expected);
        QCOMPARE(mockBackend.getVariant<RestrictedDoubleSettingTrait>(), value);
    }

    void test_reading_values() {
        QFETCH(QVariant, value);
        QFETCH(short, expected);
        QFETCH(QString, warning);

        // Given
        mockBackend.setVariant<ShortSettingTrait>(value);
        // Then
        if (!warning.isEmpty())
            QTest::ignoreMessage(QtWarningMsg, warning.toLatin1());
        QCOMPARE(ShortSerializer::load(&mockBackend), expected);
    }

    void test_reading_default_value_when_nothing_present_in_backend() {
        QCOMPARE(DoubleSerializer::load(&mockBackend), DoubleSettingTrait::defaultValue());
        QCOMPARE(ShortSerializer::load(&mockBackend), ShortSettingTrait::defaultValue());
        QCOMPARE(RoundedQPointFSerializer::load(&mockBackend), RoundedQPointFSettingTrait::defaultValue());
        QCOMPARE(QSizeSerializer::load(&mockBackend), SizeSettingTrait::defaultValue());
    }

    void test_writing_values() {
        // When
        RestrictedDoubleSerializer::save(&mockBackend, 1.3456789);
        DoubleSerializer::save(&mockBackend, 1.2);
        QSizeSerializer::save(&mockBackend, QSize(4444, 4444));

        // Than
        QCOMPARE(mockBackend.getVariant<RestrictedDoubleSettingTrait>().toString(), "1.346");
        QCOMPARE(mockBackend.getVariant<DoubleSettingTrait>().toString(),           "1.2");
        QCOMPARE(mockBackend.getVariant<SizeSettingTrait>().toString(),             "4444x4444");
    }

    void test_writing_boundary_values() {
        MinimumRestrictedIntSerializer::save(&mockBackend, 10);
        QCOMPARE(mockBackend.getVariant<MinimumRestrictedIntSettingTrait>().toString(), "10");

        MaximumRestrictedIntSerializer::save(&mockBackend, 100);
        QCOMPARE(mockBackend.getVariant<MaximumRestrictedIntSettingTrait>().toString(), "100");

        RestrictedIntSerializer::save(&mockBackend, 10);
        QCOMPARE(mockBackend.getVariant<RestrictedIntSettingTrait>().toString(), "10");

        RestrictedIntSerializer::save(&mockBackend, 100);
        QCOMPARE(mockBackend.getVariant<RestrictedIntSettingTrait>().toString(), "100");
    }

    void test_circular_rounding_of_doubles() {
        QVERIFY(mockBackend.getVariant<RestrictedDoubleSettingTrait>().toString() != "3.457");
        QVERIFY(mockBackend.getVariant<RoundedQPointFSettingTrait>().toString() != "4.2:4.2");

        // When
        RestrictedDoubleSerializer::save(&mockBackend, 3.4567891234);
        RoundedQPointFSerializer::save(&mockBackend, QPointF(4.21,4.19));
        // Than
        QCOMPARE(mockBackend.getVariant<RestrictedDoubleSettingTrait>().toString(), "3.457");
        QCOMPARE(mockBackend.getVariant<RoundedQPointFSettingTrait>().toString(), "4.2:4.2");
        // And
        QCOMPARE(RestrictedDoubleSerializer::load(&mockBackend), 3.457);
        QCOMPARE(RoundedQPointFSerializer::load(&mockBackend), QPointF(4.2,4.2));
    }

    void test_circular_rounding_of_sizes() {
        // Given
        QVERIFY(mockBackend.getVariant<RoundedFloatingSizeTrait>().toString() != "4.1664727x2.2345212");
        // When
        RoundedQSizeFSerializer::save(&mockBackend, QSizeF(4.1664727,2.2345212));
        // Then
        QCOMPARE(mockBackend.getVariant<RoundedFloatingSizeTrait>().toString(), "4.166x2.235");
        QCOMPARE(RoundedQSizeFSerializer::load(&mockBackend), QSizeF(4.166, 2.235));
    }
};

QTEST_MAIN(SettingTraitSerializerTemplateTest)

#include "SettingTraitSerializerTemplateTest.moc"
