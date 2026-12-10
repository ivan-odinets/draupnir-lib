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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLOATINGPOINTSERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLOATINGPOINTSERIALIZERTEMPLATE_H

#include <QObject>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/utils/meta/detectors/is_one_of.h"

namespace Draupnir::Settings
{

/*! @ingroup QtSettingsRegistry
 *  @brief Serializes floating-point settings as numeric strings stored in `QVariant`.
 *  @tparam Float One of `float`, `double`, or `long double`.
 *
 *  @details The serialized representation is a `QString` with a locale-independent decimal point.
 *           Deserialization accepts this string representation for all three types. If `Float` is
 *           declared as a Qt metatype, it also accepts a `QVariant` holding exactly `Float`.
 *
 *           `long double` values are formatted and parsed at their native precision.
 * @todo Feature: Add support for other possible floating point types. */

template<typename Float>
    requires draupnir::utils::is_one_of_v<Float, float, double, long double>
class ValueSerializerTemplate<Float> : protected ValueSerializerBase
{
public:
    /*! @brief Reads a floating-point value from a `QVariant`.
     *  @param value Variant containing a numeric `QString` or a value of the exact `Float` metatype.
     *  @return The extracted or parsed value on success, or a diagnostic describing an unexpected
     *          variant type or a failed numeric conversion.
     *  @details A stored `Float` is returned directly when its Qt metatype is available. String input is parsed directly into
     *           `Float` using `std::from_chars()`. Parsing is locale-independent and requires the entire string to be consumed.
     *           Leading or trailing whitespace and a leading plus sign cause parsing to fail. Values outside the representable
     *           range of `Float` cause parsing to fail. */
    [[nodiscard]] static std::expected<Float, QString> fromVariant(const QVariant& value) {
        if constexpr (QMetaTypeId2<Float>::Defined) {
            if (value.userType() == qMetaTypeId<Float>())
                return value.value<Float>();
        }

        static const auto typeName = [] {
            if constexpr (std::same_as<Float, float>)
                return QLatin1String("float");
            else if constexpr (std::same_as<Float, double>)
                return QLatin1String("double");
            else
                return QLatin1String("long double");
        }();

        const auto maybeString = ValueSerializerBase::extractString(
            value, QObject::tr("a '%1' value or a numeric string").arg(typeName));
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString& string = maybeString.value();
        Float result{};

        const QByteArray bytes = string.toLatin1();
        const char* first = bytes.constData();
        const char* last = first + bytes.size();
        const auto [end, error] = std::from_chars(first, last, result);

        return (error == std::errc{}) && (end == last) ?
            std::expected<Float, QString>(result) :
            std::unexpected<QString>(QObject::tr("Cannot parse '%1' as %2.").arg(string, typeName));
    }

    /*! @brief Formats a floating-point value as a numeric `QString` and wraps it in a `QVariant`.
     *  @param value Floating-point value to serialize.
     *  @param precision Number of significant digits used for formatting. Defaults to `std::numeric_limits<Float>::max_digits10`.
     *  @return A `QVariant` containing the formatted `QString`.
     *  @details Uses general formatting, which may produce decimal or scientific notation. The default precision provides enough
     *           significant digits to recover a finite value when parsing it back as `Float`. Choosing a lower precision may round
     *           the stored value. */
    [[nodiscard]] static QVariant toVariant(const Float& value, int precision = std::numeric_limits<Float>::max_digits10) {
        if constexpr (std::same_as<Float, long double>) {
            std::ostringstream stream;
            stream.imbue(std::locale::classic());
            stream << std::defaultfloat << std::setprecision(precision) << value;
            return QVariant(QString::fromStdString(stream.str()));
        } else {
            return QVariant(QString::number(value, 'g', precision));
        }
    }

};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLOATINGPOINTSERIALIZERTEMPLATE_H
