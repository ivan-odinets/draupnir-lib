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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGLISTSERIALIZER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGLISTSERIALIZER_H

#include <QObject>
#include <QSize>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

template<>
class ValueSerializerTemplate<QStringList>
{
public:
    [[nodiscard]] static std::expected<QStringList, QString> fromVariant(const QVariant& value) {
        return (value.canConvert<QStringList>()) ?
            std::expected<QStringList, QString>(value.toStringList()) :
            std::unexpected<QString>("");
    }

    [[nodiscard]] static QVariant toVariant(const QStringList& value) {
        return QVariant(value);
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QSTRINGLISTSERIALIZER_H
