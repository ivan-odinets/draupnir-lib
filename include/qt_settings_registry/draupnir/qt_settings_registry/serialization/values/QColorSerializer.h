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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QCOLORSERIALIZER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QCOLORSERIALIZER_H

#include <QColor>

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/qt_settings_registry/utils/ValueTokenMappingTemplate.h"

namespace Draupnir::Settings
{

/*! @class ValueSerializerTemplate<QColor> draupnir/qt_settings_registry/serialization/values/QColorSerializer.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes QColor values using predefined color tokens or hexadecimal strings.
 *
 *  @details Colors matching one of the supported Qt::GlobalColor constants are serialized using their
 *           corresponding stable textual tokens.
 *
 *           Other colors are serialized using one of the following hexadecimal representations:
 *           - `#RRGGBB` for fully opaque colors;
 *           - `#AARRGGBB` for colors with a non-opaque alpha channel.
 *
 *           Deserialization accepts both these string representations and QVariant objects containing
 *           a valid QColor instance.
 *
 *           Predefined color tokens are case-sensitive and follow Qt::GlobalColor semantics rather
 *           than the SVG color naming conventions.
 *
 * @note Serialization converts colors into an 8-bit RGBA representation. The original color specification
 *       and additional component precision are not preserved.
 * @note Invalid QColor instances are not considered supported setting values. */

template<>
class ValueSerializerTemplate<QColor> : protected ValueSerializerBase
{
public:
    /*! @brief Mapping between predefined Qt colors and their stable textual representations.
     *  @details Bitmap-specific Qt::color0 and Qt::color1 constants are intentionally excluded. */
    using BuiltinColorSerializer = ValueTokenMappingTemplate<
        ValueTokenEntryTemplate<Qt::black,       "black">,
        ValueTokenEntryTemplate<Qt::white,       "white">,
        ValueTokenEntryTemplate<Qt::gray,        "gray">,
        ValueTokenEntryTemplate<Qt::darkGray,    "darkgray">,
        ValueTokenEntryTemplate<Qt::lightGray,   "lightgray">,
        ValueTokenEntryTemplate<Qt::red,         "red">,
        ValueTokenEntryTemplate<Qt::darkRed,     "darkred">,
        ValueTokenEntryTemplate<Qt::green,       "green">,
        ValueTokenEntryTemplate<Qt::darkGreen,   "darkgreen">,
        ValueTokenEntryTemplate<Qt::blue,        "blue">,
        ValueTokenEntryTemplate<Qt::darkBlue,    "darkblue">,
        ValueTokenEntryTemplate<Qt::cyan,        "cyan">,
        ValueTokenEntryTemplate<Qt::darkCyan,    "darkcyan">,
        ValueTokenEntryTemplate<Qt::magenta,     "magenta">,
        ValueTokenEntryTemplate<Qt::darkMagenta, "darkmagenta">,
        ValueTokenEntryTemplate<Qt::yellow,      "yellow">,
        ValueTokenEntryTemplate<Qt::darkYellow,  "darkyellow">,
        ValueTokenEntryTemplate<Qt::transparent, "transparent">
        >;

    /*! @brief Deserializes a color from its textual representation.
     *  @param source String containing a predefined color token or a hexadecimal color representation.
     *  @return The decoded QColor on success, or a localized diagnostic describing an invalid color representation.
     *  @details Predefined color tokens are resolved through @ref BuiltinColorSerializer.
     *           Otherwise, the supplied string must contain a hexadecimal color in `#RRGGBB` or
     *           `#AARRGGBB` format.
     *
     *           Hexadecimal representations are parsed using the QColor string constructor.
     *           Predefined color tokens are case-sensitive. Leading and trailing whitespace is not ignored.
     *           Arbitrary SVG color names and other color representations are not accepted. */
    [[nodiscard]] static std::expected<QColor, QString> fromString(const QString& source) {
        if (source.isEmpty())
            return std::unexpected<QString>(
                QObject::tr("Cannot parse an empty string as a color."));

        if (const auto builtinColor = BuiltinColorSerializer::fromToken(source))
            return QColor{builtinColor.value()};

        if (source.startsWith('#') && (source.size() == 7 || source.size() == 9)) {
            const QColor color = QColor(source);
            if (color.isValid())
                return color;
        }

        return std::unexpected<QString>(
            QObject::tr("Cannot parse '%1' as a color. Expected a predefined color token "
                        "or a hexadecimal color in '#RRGGBB' or '#AARRGGBB' format.")
                .arg(source));
    }

    /*! @brief Deserializes a color from its native Qt metatype or its textual representation.
     *  @param source Variant holding exactly a QColor or a QString containing a supported color representation.
     *  @return The decoded QColor on success, or a localized diagnostic describing an unexpected variant type
     *          or an invalid color representation.
     *  @details A variant containing a valid QColor is returned directly, preserving its original color
     *           specification and component precision.
     *
     *           String representations are deserialized using @ref fromString().
     *           Implicit conversions from other QVariant value types are not permitted. */
    [[nodiscard]] static std::expected<QColor, QString> fromVariant(const QVariant& source) {
        if (source.userType() == qMetaTypeId<QColor>()) {
            const QColor color = source.value<QColor>();
            if (!color.isValid())
                return std::unexpected<QString>(
                    QObject::tr("Cannot deserialize an invalid QColor value."));

            return color;
        }

        const auto maybeString = ValueSerializerBase::extractString(source,
            QObject::tr("a QColor value, a predefined color token or a hexadecimal color string"));

        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        return fromString(maybeString.value());
    }

    /*! @brief Serializes a color into its canonical textual representation.
     *  @param color Color to serialize.
     *  @return A predefined color token or a hexadecimal color string in `#RRGGBB` or `#AARRGGBB` format.
     *  @details The supplied color is converted into an 8-bit RGBA representation before serialization.
     *           If the resulting RGBA value matches a predefined color, its corresponding token is returned.
     *
     *           Otherwise, opaque colors are formatted using QColor::HexRgb and non-opaque colors
     *           are formatted using QColor::HexArgb.
     *
     * @pre The supplied color must be valid.
     * @warning The serialization result for an invalid color is not specified by this serializer's contract.
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] static QString toString(const QColor& color) {
        Q_ASSERT_X(color.isValid(), Q_FUNC_INFO, "Cannot serialize an invalid QColor.");

        const QColor rgbaColor = QColor::fromRgba(color.rgba());

        for (const Qt::GlobalColor builtinColor : BuiltinColorSerializer::supportedValues) {
            if (rgbaColor == QColor{builtinColor})
                return BuiltinColorSerializer::toToken(builtinColor).value();
        }

        return rgbaColor.name(rgbaColor.alpha() == 255 ? QColor::HexRgb : QColor::HexArgb);
    }

    /*! @brief Serializes a color into a QVariant containing its canonical textual representation.
     *  @param color Color to serialize.
     *  @return A QVariant of metatype QString containing the representation produced by @ref toString().
     * @pre The supplied color must be valid. */
    [[nodiscard]] static QVariant toVariant(const QColor& color) {
        return toString(color);
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_QCOLORSERIALIZER_H
