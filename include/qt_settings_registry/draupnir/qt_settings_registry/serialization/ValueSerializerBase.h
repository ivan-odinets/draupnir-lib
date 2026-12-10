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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUESERIALIZERBASE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUESERIALIZERBASE_H

#include <expected>

#include <QMetaType>
#include <QObject>
#include <QString>
#include <QVariant>

namespace Draupnir::Settings
{

/*! @class ValueSerializerBase draupnir/qt_settings_registry/serialization/ValueSerializerBase.h
 *  @ingroup QtSettingsRegistry
 *  @brief Provides common utility functions for QVariant-based value serializers.
 *
 *  @details Provides reusable functionality for strict extraction of string values from QVariant objects, formatting
 *           stored values for diagnostic purposes and generating consistent diagnostic messages for unexpected values.
 *
 *           Intended to be used as a protected base class for ValueSerializerTemplate specializations.
 *
 *           Does not define a serialization policy or perform implicit type conversions during value extraction.
 *           The supported value representations, conversion rules and descriptions of expected values are determined
 *           by the respective serializer implementations.
 *
 *           Type conversions performed for diagnostic purposes do not affect the original QVariant object or the
 *           deserialization behavior. */

class ValueSerializerBase
{
protected:
    /*! @brief Formats the value stored in the given QVariant for diagnostic purposes.
     *  @param value QVariant containing the value to be formatted.
     *  @return A string representation of the stored value, or a localized placeholder if no supported string
     *          conversion is available.
     *
     *  @details Provides explicit formatting for long and unsigned long values, independently of the conversions
     *           supported by QVariant. For other value types, uses the string conversion facilities provided by QVariant.
     *
     *           The resulting string is intended exclusively for diagnostic purposes and is not guaranteed to provide
     *           a lossless or reversible representation of the stored value. */
    [[nodiscard]] static QString formatVariantValue(const QVariant& value) {
        switch (value.userType()) {
        case QMetaType::Long:
            return QString::number(static_cast<qlonglong>(value.value<long>()));
        case QMetaType::ULong:
            return QString::number(static_cast<qulonglong>(value.value<unsigned long>()));
        case QMetaType::Float:
            return QString::number(value.toFloat());
        case QMetaType::Double:
            return QString::number(value.toDouble());
        default:
            return value.canConvert<QString>() ?
                value.toString() :
                QObject::tr("<not representable as string>");
        }
    }

    /*! @brief Generates a diagnostic message describing an unexpected value.
     *  @param value QVariant containing the unexpected value.
     *  @param expected Human-readable description of the expected value type, format or supported values.
     *  @return A localized diagnostic message containing the actual value type, its string representation and the
     *          provided description of the expected value.
     *
     *  @details Can be used to report both unexpected value types and invalid value representations.
     *
     *           Invalid QVariant objects and values without a supported string conversion are represented using
     *           corresponding diagnostic placeholders.
     *
     *           The description of the expected value is provided by the caller and is included in the generated
     *           message without modification.
     *  @see formatVariantValue() */
    [[nodiscard]] static QString formatUnexpectedValueError(const QVariant& value, const QString& expected) {
        const QString actualType = value.isValid() ?
            QString::fromLatin1(value.typeName()) :
            QObject::tr("<invalid>");

        return QObject::tr("Unexpected value of type '%1' (value: '%2'). Expected: %3.")
            .arg(actualType, formatVariantValue(value), expected);
    }

    /*! @brief Extracts a QString value from the given QVariant.
     *  @param value QVariant from which the string value is to be extracted.
     *  @param expected Human-readable description of the expected value representation, used for diagnostic purposes
     *                  if the extraction fails.
     *  @return An std::expected containing the extracted QString on success, or a localized diagnostic message
     *          describing the unexpected value on failure.
     *
     *  @details Performs strict type checking and accepts only QVariant objects whose stored value type is
     *           QMetaType::QString.
     *
     *           Implicit conversions from other value types to QString are not permitted, even if QVariant supports
     *           such conversions.
     *
     *           Does not perform validation of the extracted string contents. Empty and null strings are accepted.
     *           Validation of the extracted value is the responsibility of the caller.
     *
     *           The expected parameter affects only the generated diagnostic message and does not influence the
     *           extraction or validation behavior.
     *  @see formatUnexpectedValueError() */
    [[nodiscard]] static std::expected<QString, QString> extractString(const QVariant& value, const QString& expected) {
        return (value.userType() == QMetaType::QString) ?
            std::expected<QString, QString>(value.toString()) :
            std::unexpected<QString>(formatUnexpectedValueError(value, expected));
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUESERIALIZERBASE_H
