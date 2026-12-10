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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGSERIALIZER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGSERIALIZER_H

#include <QObject>
#include <QSize>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

/*! @ingroup QtSettingsRegistry
 *  @brief Stores and retrieves `QString` settings using the native `QString` metatype in `QVariant`.
 *  @details The serializer preserves the string contents, including whitespace. Empty and null `QString` values are both accepted. */

template<>
class ValueSerializerTemplate<QString> : protected ValueSerializerBase
{
public:
    /*! @brief Extracts a `QString` from a variant.
     *  @param value Variant expected to hold a `QString`.
     *  @return The stored string if the variant has the `QString` metatype, or a diagnostic for an invalid variant or a different
     *          stored type.
     * @see ValueSerializerBase::extractString() */
    [[nodiscard]] static std::expected<QString, QString> fromVariant(const QVariant& value) {
        return ValueSerializerBase::extractString(value, "a string");
    }

    /*! @brief Wraps a string in a `QVariant`.
     *  @param value String to store.
     *  @return A `QVariant` of metatype `QString` containing `value`. */
    [[nodiscard]] static QVariant toVariant(const QString& value) {
        return QVariant(value);
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGSERIALIZER_H
