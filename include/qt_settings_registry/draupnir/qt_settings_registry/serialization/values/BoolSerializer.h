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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_BOOLSERIALIZER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_BOOLSERIALIZER_H

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

/*! @class ValueSerializerTemplate<bool> draupnir/qt_settings_registry/serialization/values/BoolSerializer.h
 *  @ingroup QtSettingsRegistry
 *  @brief Provides serialization and deserialization of boolean values.
 *
 *  @details Serializes boolean values into their canonical string representations: "true" and "false".
 *
 *           During deserialization, accepts both native boolean values and QString values containing one of the
 *           supported string representations.
 *
 *           String representations are case-sensitive and must match the supported values exactly. Alternative
 *           representations, such as "1", "0", "True" or "FALSE", are not supported.
 *
 *           Implicit conversions from other QVariant value types are not permitted.
 *
 *           Using a canonical string representation for serialization avoids reliance on the ability of a
 *           persistent settings backend to preserve the original boolean metatype. */

template<>
class ValueSerializerTemplate<bool> : protected ValueSerializerBase
{
public:
    /*! @brief Deserializes a boolean value from the given QVariant.
     *  @param value QVariant containing the serialized boolean value.
     *  @return An std::expected containing the deserialized boolean value on success, or a localized diagnostic
     *          message describing the unexpected value on failure.
     *
     *  @details Accepts QVariant objects containing either a native bool value or a QString with one of the
     *           following exact string representations:
     *           - "true" representing true;
     *           - "false" representing false.
     *
     *           String comparison is case-sensitive. Leading and trailing whitespace is not ignored.
     *
     *           All other value types and string representations are rejected, regardless of the implicit
     *           conversions supported by QVariant. */
    [[nodiscard]] static std::expected<bool, QString> fromVariant(const QVariant& value) {
        if (value.userType() == qMetaTypeId<bool>())
            return value.toBool();

        static const QString expected = QLatin1String("'true' or 'false'");
        const auto maybeString = ValueSerializerBase::extractString(value, expected);
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString string = maybeString.value();
        if (string == "true")
            return std::expected<bool, QString>(true);
        if (string == "false")
            return std::expected<bool, QString>(false);

        return std::unexpected<QString>(formatUnexpectedValueError(value, expected));
    }

    /*! @brief Serializes the given boolean value into a QVariant.
     *  @param value Boolean value to be serialized.
     *  @return A QVariant containing a QString with the canonical string representation of the given value:
     *          "true" for true or "false" for false.
     *
     *  @details Always produces a string representation rather than a native boolean QVariant value, providing
     *           a consistent serialized representation independently of the persistent settings backend. */
    [[nodiscard]] static QVariant toVariant(bool value) {
        return (value) ?
            QLatin1String{"true"} : QLatin1String{"false"};
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_BOOLSERIALIZER_H
