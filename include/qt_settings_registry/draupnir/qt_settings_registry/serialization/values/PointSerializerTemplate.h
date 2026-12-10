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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_POINTSERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_POINTSERIALIZERTEMPLATE_H

#include <QObject>
#include <QPoint>
#include <QPointF>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/utils/meta/detectors/is_one_of.h"

namespace Draupnir::Settings
{

/*! @headerfile draupnir/qt_settings_registry/serialization/values/PointSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes `QPoint` and `QPointF` values as strings in `<x>:<y>` format.
 *  @tparam Point Either `QPoint` or `QPointF`.
 *
 *  @details The serialized `QVariant` holds a `QString` with a semicolon between the two coordinates. For example,
 *           `QPoint(1920, 1080)` produces `"1920:1080"`, and `QPointF{12.5, 8.25}` produces `"12.5:8.25"` at the default
 *           precision.
 *
 *           `QPoint` uses base-10 integer components. `QPointF` uses floating-point components of type `qreal`. Both
 *           specializations accept zero and negative coordinates.
 *
 * @todo Tests: Write a test for this class. */

template<class Point>
    requires draupnir::utils::is_one_of_v<Point, QPoint, QPointF>
class ValueSerializerTemplate<Point> : protected ValueSerializerBase
{
    using Component = decltype(std::declval<Point>().x());

    static Component componentFromString(const QString& string, bool* ok) {
        if constexpr (std::same_as<Component, int>)
            return string.toInt(ok, 10);
        else if constexpr (std::same_as<Component, float>)
            return string.toFloat(ok);
        else
            return string.toDouble(ok);
    }

    static const QString pointName() {
        if constexpr (std::same_as<Point, QPoint>)
            return QObject::tr("QPoint");
        else
            return QObject::tr("QPointF");
    }

    static QString expectedComponent() {
        if constexpr (std::same_as<Point, QPoint>)
            return QObject::tr("an integer");
        else
            return QObject::tr("a floating-point number");
    }

public:
    /*! @brief Reads a point from its native Qt metatype or its string representation.
     *  @param value Variant holding exactly `Point` or a `QString` in `<x>:<y>` format.
     *  @return The stored or parsed point on success, or a diagnostic describing an unexpected variant type, a malformed point
     *          string, or an invalid x or y coordinate.
     *  @details A stored `Point` is returned directly. String input must contain exactly one semicolon. Each component
     *           must be convertible to `int` for `QPoint` or to `qreal` for `QPointF`. */
    [[nodiscard]] static std::expected<Point, QString> fromVariant(const QVariant& value) {
        if (value.userType() == qMetaTypeId<Point>())
            return value.value<Point>();

        const auto maybeString = ValueSerializerBase::extractString(
            value, QObject::tr("a %1 value or a string in '<x>:<y>' format").arg(pointName()));
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString& pointString = maybeString.value();
        const QStringList parts = pointString.split(':');

        if (parts.size() != 2)
            return std::unexpected<QString>(
                QObject::tr("Invalid %1 representation '%2'. Expected format '<x>:<y>'.")
                    .arg(pointName(), pointString));

        bool ok = false;
        const Component x = componentFromString(parts.at(0), &ok);
        if (!ok)
            return std::unexpected<QString>(
                QObject::tr("Invalid x component '%1' in %2 representation '%3'. Expected %4.")
                    .arg(parts.at(0), pointName(), pointString, expectedComponent()));

        const Component y = componentFromString(parts.at(1), &ok);
        if (!ok)
            return std::unexpected<QString>(
                QObject::tr("Invalid y component '%1' in %2 representation '%3'. Expected %4.")
                    .arg(parts.at(1), pointName(), pointString, expectedComponent()));

        return Point{x, y};
    }

    /*! @brief Formats an integer point as decimal x and y coordinates separated by a semicolon.
     *  @param value Point to serialize.
     *  @return A `QVariant` of metatype `QString` containing the formatted point. */
    [[nodiscard]] static QVariant toVariant(const QPoint& value) requires(std::same_as<Point, QPoint>) {
        return QVariant(QString("%1:%2").arg(value.x()).arg(value.y()));
    }

    /*! @brief Formats a floating-point point using the given precision for each coordinate.
     *  @param value Point to serialize.
     *  @param precision Number of significant digits used for each component. Defaults to `std::numeric_limits<qreal>::max_digits10`.
     *  @return A `QVariant` of metatype `QString` in `<x>;<y>` format.
     *  @details Each component uses general floating-point formatting and may appear in decimal or scientific notation. A lower
     *           precision may round the stored coordinates. */
    [[nodiscard]] static QVariant toVariant(const QPointF& value, const int precision = std::numeric_limits<qreal>::max_digits10)
        requires(std::same_as<Point, QPointF>)
    {
        return QVariant(QString("%1:%2")
            .arg(QString::number(value.x(), 'g', precision), QString::number(value.y(), 'g', precision)));
    }
};

/*! @ingroup QtSettingsRegistry
 *  @brief Serializer for points with integer coordinates. */
using QPointSerializer = ValueSerializerTemplate<QPoint>;

/*! @ingroup QtSettingsRegistry
 *  @brief Serializer for points with floating-point coordinates. */
using QPointFSerializer = ValueSerializerTemplate<QPointF>;

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_POINTSERIALIZERTEMPLATE_H
