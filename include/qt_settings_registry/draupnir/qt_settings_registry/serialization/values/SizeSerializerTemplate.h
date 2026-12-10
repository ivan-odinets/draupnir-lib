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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_SIZESERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_SIZESERIALIZERTEMPLATE_H

#include <QObject>
#include <QSize>
#include <QSizeF>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/utils/meta/detectors/is_one_of.h"

namespace Draupnir::Settings
{

/*! @headerfile draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes `QSize` and `QSizeF` values as strings in `<width>x<height>` format.
 *  @tparam Size Either `QSize` or `QSizeF`.
 *
 *  @details The serialized `QVariant` holds a `QString` with a lowercase `x` between the two dimensions. For example,
 *           `QSize(1920, 1080)` produces `"1920x1080"`, and `QSizeF{12.5, 8.25}` produces `"12.5x8.25"` at the default
 *           precision.
 *
 *           `QSize` uses base-10 integer components. `QSizeF` uses floating-point components of type `qreal`. Both
 *           specializations accept zero and negative dimensions. */

template<class Size>
    requires draupnir::utils::is_one_of_v<Size, QSize, QSizeF>
class ValueSerializerTemplate<Size> : protected ValueSerializerBase
{
    using Component = decltype(std::declval<Size>().width());

    static Component componentFromString(const QString& string, bool* ok) {
        if constexpr (std::same_as<Component, int>)
            return string.toInt(ok, 10);
        else if constexpr (std::same_as<Component, float>)
            return string.toFloat(ok);
        else
            return string.toDouble(ok);
    }

    static const QString sizeName() {
        if constexpr (std::same_as<Size, QSize>)
            return QObject::tr("QSize");
        else
            return QObject::tr("QSizeF");
    }

    static const QString sizeName() requires(std::same_as<Size, QSizeF>) {
        static QString name("QSizeF");
        return name;
    }

    static QString expectedComponent() {
        if constexpr (std::same_as<Size, QSize>)
            return QObject::tr("an integer");
        else
            return QObject::tr("a floating-point number");
    }

public:
    /*! @brief Reads a size from its native Qt metatype or its string representation.
     *  @param value Variant holding exactly `Size` or a `QString` in `<width>x<height>` format.
     *  @return The stored or parsed size on success, or a diagnostic describing an unexpected variant type, a malformed size
     *          string, or an invalid width or height.
     *  @details A stored `Size` is returned directly. String input must contain exactly one lowercase `x`. Each component
     *           must be convertible to `int` for `QSize` or to `qreal` for `QSizeF`. */
    [[nodiscard]] static std::expected<Size, QString> fromVariant(const QVariant& value) {
        if (value.userType() == qMetaTypeId<Size>())
            return value.value<Size>();

        const auto maybeString = ValueSerializerBase::extractString(
            value, QObject::tr("a %1 value or a string in '<width>x<height>' format").arg(sizeName()));
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString& sizeString = maybeString.value();
        const QStringList parts = sizeString.split('x');

        if (parts.size() != 2)
            return std::unexpected<QString>(
                QObject::tr("Invalid %1 representation '%2'. Expected format '<width>x<height>'.")
                    .arg(sizeName(), sizeString));

        bool ok = false;
        const Component width = componentFromString(parts.at(0), &ok);
        if (!ok)
            return std::unexpected<QString>(
                QObject::tr("Invalid width component '%1' in %2 representation '%3'. Expected %4.")
                    .arg(parts.at(0), sizeName(), sizeString, expectedComponent()));

        const Component height = componentFromString(parts.at(1), &ok);
        if (!ok)
            return std::unexpected<QString>(
                QObject::tr("Invalid height component '%1' in %2 representation '%3'. Expected %4.")
                    .arg(parts.at(1), sizeName(), sizeString, expectedComponent()));

        return Size{width, height};
    }

    /*! @brief Formats an integer size as a decimal width and height separated by `x`.
     *  @param value Size to serialize.
     *  @return A `QVariant` of metatype `QString` containing the formatted size. */
    [[nodiscard]] static QVariant toVariant(const QSize& value) requires(std::same_as<Size, QSize>) {
        return QVariant(QString("%1x%2").arg(value.width()).arg(value.height()));
    }

    /*! @brief Formats a floating-point size using the given precision for each dimension.
     *  @param value Size to serialize.
     *  @param precision Number of significant digits used for each component. Defaults to `std::numeric_limits<qreal>::max_digits10`.
     *  @return A `QVariant` of metatype `QString` in `<width>x<height>` format.
     *  @details Each component uses general floating-point formatting and may appear in decimal or scientific notation. A lower
     *           precision may round the stored dimensions. */
    [[nodiscard]] static QVariant toVariant(const QSizeF& value, const int precision = std::numeric_limits<qreal>::max_digits10)
        requires(std::same_as<Size, QSizeF>)
    {
        return QVariant(QString("%1x%2")
            .arg(QString::number(value.width(), 'g', precision), QString::number(value.height(), 'g', precision)));
    }
};

/*! @ingroup QtSettingsRegistry
 *  @brief Serializer for sizes with integer dimensions. */
using QSizeSerializer = ValueSerializerTemplate<QSize>;

/*! @ingroup QtSettingsRegistry
 *  @brief Serializer for sizes with floating-point dimensions. */
using QSizeFSerializer = ValueSerializerTemplate<QSizeF>;

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_SIZESERIALIZERTEMPLATE_H
