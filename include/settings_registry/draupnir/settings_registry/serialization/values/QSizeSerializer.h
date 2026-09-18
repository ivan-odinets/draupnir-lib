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

#ifndef QSIZESERIALIZER_H
#define QSIZESERIALIZER_H

#include "draupnir/settings_registry/serialization/ValueSerializerTemplate.h"

#include <QSize>

namespace Draupnir::Settings
{

/*! @class ValueSerializerTemplate<QSize> draupnir/settings_registry/serialization/values/QSizeSerializer.h
 *  @brief Serializes QSize values to and from a compact string representation.
 *
 *  @details QSize values are stored in QVariant as QString values using the format:
 *
 *           @code
 *           <width>x<height>
 *           @endcode
 *
 *           For example, `QSize{1920, 1080}` is serialized as `"1920x1080"`.
 *
 *           Deserialization fails and returns `std::nullopt` when:
 *           - the `QVariant` cannot be converted to `QString`;
 *           - the string does not contain exactly two components separated by `'x'`;
 *           - either component cannot be converted to an integer.
 *
 * @note This serializer does not impose additional semantic restrictions on the resulting `QSize`. Negative width or height
 *       values are therefore accepted if they are represented by valid integer strings. */

template<>
class ValueSerializerTemplate<QSize>
{
public:
    /*! @brief Attempts to deserialize a `QSize` from `QVariant`.
     *  @param value QVariant containing a string in `<width>x<height>` format.
     *  @return Deserialized `QSize` on success; `std::nullopt` if the value does not contain a valid `QSize` representation. */
    [[nodiscard]] static std::optional<QSize> fromQVariant(const QVariant& value) {
        if (!value.canConvert<QString>())
            return std::nullopt;

        // Split the string
        const QString sizeString = value.toString();
        const QStringList parts = sizeString.split('x');
        if (parts.count() != 2) return std::nullopt;

        bool ok = false;
        // Width
        const int width = parts.at(0).toInt(&ok);
        if (!ok) return std::nullopt;
        // Height
        const int height = parts.at(1).toInt(&ok);
        if (!ok) return std::nullopt;

        return std::optional{QSize{width, height}};
    }

    /*! @brief Serializes a `QSize` into `QVariant`.
     *  @param value `QSize` to serialize.
     *  @return `QVariant` containing the size as a `QString` in `<width>x<height>` format. */
    [[nodiscard]] static QVariant toQVariant(const QSize& value) {
        return QVariant{QString{"%1x%2"}.arg(value.width()).arg(value.height())};
    }
};

} // namespace Draupnir::Settings

#endif // QSIZESERIALIZER_H
