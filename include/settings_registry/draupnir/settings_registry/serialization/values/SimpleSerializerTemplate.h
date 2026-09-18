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

#ifndef SIMPLESERIALIZERTEMPLATE_H
#define SIMPLESERIALIZERTEMPLATE_H

#include "draupnir/settings_registry/serialization/ValueSerializerTemplate.h"

#include "draupnir/settings_registry/concepts/SettingsSerializationConcepts.h"

namespace Draupnir::Settings
{

/*! @class ValueSerializerTemplate draupnir/settings_registry/serialization/values/SimpleSerializerTemplate
 *  @brief QVariant serializer specialization for simply serializable values.
 *  @tparam Value Value type that satisfies @ref Draupnir::Settings::SimplySerializableValue.
 *
 *  @details This specialization converts values to and from `QVariant` using Qt's built-in `QVariant` conversion facilities.
 *
 *           Deserialization succeeds only when the provided `QVariant` can be converted to `Value`. Failed conversions are
 *           represented by `std::nullopt`.
 *
 *           Serialization always stores the supplied value using `QVariant::fromValue()`. */

template<SimplySerializableValue Value>
class ValueSerializerTemplate<Value>
{
public:
    /*! @brief Attempts to deserialize a value from QVariant.
     *  @param value `QVariant` containing the serialized value.
     *  @return `std::optional` containing the converted Value on success; `std::nullopt` if the `QVariant` cannot be converted
     *          to `Value`. */
    [[nodiscard]] static std::optional<Value> fromQVariant(const QVariant& value) {
        return value.canConvert<Value>() ?
            std::optional<Value>{value.value<Value>()} :
            std::nullopt;
    }

    /*! @brief Serializes a value into `QVariant`.
     *  @param value `Value` to serialize.
     *  @return `QVariant` containing the supplied value. */
    [[nodiscard]] static QVariant toQVariant(const Value& value) {
        return QVariant::fromValue<Value>(value);
    }
};

} // namespace Draupnir::Settings

#endif // SIMPLESERIALIZERTEMPLATE_H
