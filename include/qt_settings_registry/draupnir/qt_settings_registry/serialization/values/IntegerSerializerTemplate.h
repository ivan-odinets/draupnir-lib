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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_INTEGERSERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_INTEGERSERIALIZERTEMPLATE_H

#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"

#include "draupnir/utils/concepts/integer_like_concept.h"

namespace Draupnir::Settings
{

/*! @ingroup QtSettingsRegistry
 *  @brief Serializes integer settings as decimal strings stored in `QVariant`.
 *  @tparam Integer A built-in integer type or an integer wrapper satisfying `draupnir::utils::integer_like_concept`. A wrapper
 *          must be constructible from its underlying integer value.
 *
 *  @details The stored representation is a `QString` containing the base-10 value. For integer wrappers, the underlying integer
 *           type determines the signedness and range used for conversion. For example, `qint8{65}` is stored as `"65"`.
 *
 *           Deserialization accepts this string representation for all supported types. If `Integer` is declared as a Qt metatype,
 *           a `QVariant` holding exactly `Integer` is also accepted. */

template<draupnir::utils::integer_like_concept Integer>
class ValueSerializerTemplate<Integer> : protected ValueSerializerBase
{
    /*! @brief Returns the built-in integer value used for serialization.
     *  @param value Integer or integer wrapper to inspect.
     *  @return The integer itself, or the underlying value returned by the wrapper's `value()` method. */
    [[nodiscard]] static constexpr auto primitiveValue(const Integer& value) {
        if constexpr (draupnir::utils::integer_wrapper_concept<Integer>)
            return value.value();
        else
            return value;
    }

    /*! @brief Built-in integer type that determines the signedness and range of the stored value. */
    using Primitive = decltype(primitiveValue(std::declval<const Integer&>()));

public:
    /*! @brief Reads an integer setting from its exact Qt metatype or from a decimal string.
     *  @param value Variant holding a `QString` or, when its metatype is declared, an `Integer`.
     *  @return The decoded value on success, or a diagnostic describing an unexpected variant type, an empty string, a failed
     *          decimal conversion, or a value outside the target range.
     *  @details A variant holding exactly `Integer` is read directly. String input is parsed in base 10 using `QString::toLongLong()`
     *           for signed types and `QString::toULongLong()` for unsigned types. The parsed value must fit `Primitive` before
     *           it is used to construct `Integer`. */
    [[nodiscard]] static std::expected<Integer, QString> fromVariant(const QVariant& value) {
        if constexpr (QMetaTypeId2<Integer>::Defined) {
            if (value.userType() == qMetaTypeId<Integer>())
                return value.value<Integer>();
        }

        const auto expected = [] {
            if constexpr (QMetaTypeId2<Integer>::Defined) {
                return QObject::tr("a '%1' value or a decimal integer string")
                    .arg(QString::fromLatin1(QMetaType::typeName(qMetaTypeId<Integer>())));
            } else {
                return QObject::tr("a decimal integer string");
            }
        }();
        const auto maybeString = ValueSerializerBase::extractString(value, expected);
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString& string = maybeString.value();
        if (string.isEmpty())
            return std::unexpected<QString>(QObject::tr("Cannot parse an empty string as a decimal integer."));
        bool ok = false;

        const auto parsed = [&] {
            if constexpr (std::is_signed_v<Primitive>)
                return string.toLongLong(&ok, 10);
            else
                return string.toULongLong(&ok, 10);
        }();

        if (!ok)
            return std::unexpected<QString>(QObject::tr("Cannot parse '%1' as a decimal integer.").arg(string));
        if (parsed < std::numeric_limits<Primitive>::min() || parsed > std::numeric_limits<Primitive>::max()) {
            return std::unexpected<QString>(QObject::tr("Integer '%1' is outside the range [%2, %3].")
                .arg(string, QString::number(std::numeric_limits<Primitive>::min()), QString::number(std::numeric_limits<Primitive>::max())));
        }

        return Integer{static_cast<Primitive>(parsed)};
    }

    /*! @brief Stores an integer setting as a base-10 `QString` in a `QVariant`.
     *  @param value Integer or integer wrapper to serialize.
     *  @return A `QVariant` of metatype `QString` containing the decimal representation of the underlying integer value. */
    [[nodiscard]] static QVariant toVariant(const Integer& value) {
        return QString::number(primitiveValue(value));
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_INTEGERSERIALIZERTEMPLATE_H
