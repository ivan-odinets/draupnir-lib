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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLAGSVALUESERIALIZERTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLAGSVALUESERIALIZERTEMPLATE_H

#include <limits>

#include "draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerBase.h"
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"
#include "draupnir/utils/flags/flags.h"
#include "draupnir/utils/meta/macro/expression_detection_macros.h"

namespace Draupnir::Settings
{

/*! @headerfile draupnir/qt_settings_registry/serialization/values/FlagsValueSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Serializes flags values as binary strings stored in `QVariant`.
 *  @tparam Flags Flags type satisfying `draupnir::utils::flags_based_concept`.
 *
 *  @details Used when `Flags` does not satisfy `HasCustomConfigSerialization`. The serializer writes the mask as a base-2
 *           `QString` using the unsigned counterpart of `Flags::primitive_integer`. For example, an 8-bit mask with all
 *           bits set is stored as `"11111111"`.
 *
 *           A variant holding exactly `Flags` is read directly when the Qt metatype is declared. For `QString` input, the
 *           parsed unsigned mask must fit the flags storage width. If `Flags` provides `is_valid_mask()`, the parsed mask
 *           must also pass that check.
 *
 * @note This specialization preserves the numeric flags mask rather than symbolic configuration names. */

template<draupnir::utils::flags_based_concept Flags>
    requires(!HasCustomConfigSerialization<Flags>)
class ValueSerializerTemplate<Flags> : protected ValueSerializerBase
{

    using Primitive = typename Flags::primitive_integer;
    using Unsigned = std::make_unsigned_t<Primitive>;

public:
    /*! @brief Reads a flags value from its native Qt metatype or a binary mask string.
     *  @param value Variant holding a serialized `QString` or, when `Flags` is declared as a Qt metatype, a value of exactly
     *         type `Flags`.
     *  @return The restored flags value, or a diagnostic if the variant type is unexpected, the string cannot be parsed as a
     *          base-2 unsigned integer, the value exceeds the storage width, or mask validation fails. */
    [[nodiscard]] static std::expected<Flags, QString> fromVariant(const QVariant& value) {
        if constexpr (QMetaTypeId2<Flags>::Defined) {
            if (value.userType() == qMetaTypeId<Flags>())
                return value.value<Flags>();
        }

        const auto maybeString = ValueSerializerBase::extractString(
            value, QObject::tr("a binary flags mask"));
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());

        const QString& string = maybeString.value();
        bool ok = false;
        const qulonglong bits = string.toULongLong(&ok, 2);

        if (!ok) {
            return std::unexpected<QString>(
                QObject::tr("Cannot parse '%1' as a binary flags mask.").arg(string));
        }

        if (bits > std::numeric_limits<Unsigned>::max()) {
            return std::unexpected<QString>(
                QObject::tr("Binary flags mask '%1' exceeds the flags storage width.").arg(string));
        }

        const auto mask = static_cast<Primitive>(static_cast<Unsigned>(bits));

        if constexpr (DRAUPNIR_STATIC_METHOD_CALLABLE(Flags, is_valid_mask, bool, Primitive)) {
            if (!Flags::is_valid_mask(mask)) {
                return std::unexpected<QString>(
                    QObject::tr("Binary flags mask '%1' contains unsupported flag bits.").arg(string));
            }
        }

        return Flags(mask);
    }

    /*! @brief Serializes a flags value as a binary string stored in `QVariant`.
     *  @param value Flags value to serialize.
     *  @return Variant containing the primitive numeric mask represented as a base-2 `QString`. */
    [[nodiscard]] static QVariant toVariant(const Flags& value) {
        const auto bits = static_cast<Unsigned>(value.value());
        return QVariant{QString::number(static_cast<qulonglong>(bits), 2)};
    }
};

/*! @headerfile draupnir/qt_settings_registry/serialization/values/FlagsValueSerializerTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @tparam Flags Flags type providing custom configuration serialization.
 *  @brief Serializes flags values using their custom configuration-string API.
 *
 *  @details This specialization is selected for flags types satisfying both `draupnir::utils::flags_based_concept` and
 *           `HasCustomConfigSerialization`.
 *
 *           Serialization uses `Flags::ConfigSerializer::toConfigString()`. During deserialization, a variant holding exactly
 *           `Flags` is read directly when the Qt metatype is declared. String input is passed to `Flags::ConfigSerializer::fromConfigString()`,
 *           and any parser error is propagated unchanged.
 *
 * @note The exact string format and validation rules are defined by `Flags`. */

template<draupnir::utils::flags_based_concept Flags>
    requires (HasCustomConfigSerialization<Flags>)
class ValueSerializerTemplate<Flags> : protected ValueSerializerBase
{
public:
    /*! @brief Individual flag type represented by the serialized flags value. */
    using FlagType = typename Flags::flag_type;

    /*! @brief Deserializes a flags value using its custom configuration format.
     *  @param value Variant holding a serialized `QString` or, when `Flags` is declared as a Qt metatype, a value of exactly type
     *         `Flags`.
     *  @return The stored or parsed flags value on success, or a diagnostic for an unexpected variant type or an invalid
     *          configuration string.
     *  @details Errors returned by `Flags::ConfigSerializer::fromConfigString()` are propagated unchanged. */
    [[nodiscard]] static std::expected<Flags, QString> fromVariant(const QVariant& value) {
        if constexpr (QMetaTypeId2<Flags>::Defined) {
            if (value.userType() == qMetaTypeId<Flags>())
                return value.value<Flags>();
        }

        const auto maybeString = ValueSerializerBase::extractString(value, QObject::tr("a flags configuration string"));
        if (!maybeString)
            return std::unexpected<QString>(maybeString.error());
        return Flags::ConfigSerializer::fromConfigString(maybeString.value());
    }

    /*! @brief Serializes a flags value using its custom configuration format.
     *  @param value Flags value to serialize.
     *  @return Variant containing the result of `Flags::ConfigSerializer::toConfigString()`. */
    [[nodiscard]] static QVariant toVariant(const Flags& value) {
        return QVariant(Flags::ConfigSerializer::toConfigString(value));
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_SERIALIZATION_VALUES_FLAGSVALUESERIALIZERTEMPLATE_H
