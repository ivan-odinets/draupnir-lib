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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSSERIALIZATIONCONCEPTS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSSERIALIZATIONCONCEPTS_H

#include <expected>

#include <QStringList>

#include "draupnir/utils/meta/detectors/type/is_integer.h"

namespace Draupnir::Settings
{

/*! @concept SimplySerializableValue draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Identifies value types supported by the default direct `QVariant` serialization strategy.
 *  @tparam Candidate Value type to inspect.
 *
 *  @details This concept is satisfied by the primitive and Qt value types that can be serialized directly without a custom
 *           persistent representation:
 *           - `bool`;
 *           - integer types recognized by @ref draupnir::utils::is_integer;
 *           - floating-point types;
 *           - `QString`;
 *           - `QStringList`.
 *
 *           Types satisfying this concept are handled by the default simple value serializer specialization. */

template<class Candidate>
concept SimplySerializableValue =
    draupnir::utils::is_integer_v<Candidate> ||
    std::is_floating_point_v<Candidate> ||
    std::is_same_v<Candidate, QString> ||
    std::is_same_v<Candidate, QStringList>;


/*! @concept SerializerFor draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a serializer provides the required config-string serialization interface for a value type.
 *  @tparam Serializer Serializer type to inspect.
 *  @tparam Value Value type expected to be handled by the serializer.
 *
 *  @details The concept is satisfied when `Serializer` provides the following public static interface:
 *           @code{.cpp}
 *           static QString toConfigString(const Value&);
 *           static std::expected<Value, QString> fromConfigString(const QString&);
 *           @endcode
 *
 *           Return types must match exactly. */

template<class Serializer, class Value>
concept SerializerFor =
    requires(const QString& string, const Value& value) {
        { Serializer::toConfigString(value) } -> std::same_as<QString>;
        { Serializer::fromConfigString(string) } -> std::same_as<std::expected<Value, QString>>;
    };

/*! @concept ValueSerializableBy draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a value type can be serialized by a specified config-string serializer.
 *  @tparam Value Value type to inspect.
 *  @tparam Serializer Serializer type expected to handle the value.
 *
 *  @details This concept is the value-oriented counterpart of @ref Draupnir::Settings::SerializerFor and provides the same
 *           semantic check with reversed template argument order.
 *
 *           Equivalent to:
 *           @code{.cpp}
 *           SerializerFor<Serializer, Value>
 *           @endcode */

template<class Value, class Serializer>
concept ValueSerializableBy =
    SerializerFor<Serializer, Value>;

/*! @concept HasCustomConfigSerialization draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a value type declares a compatible custom config-string serializer.
 *  @tparam Candidate Value type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` exposes a nested `ConfigSerializer` type and that serializer satisfies
 *           @ref Draupnir::Settings::SerializerFor for `Candidate`.
 *
 *           `ConfigSerializer` may be either a nested serializer class:
 *           @code{.cpp}
 *           struct Value
 *           {
 *               struct ConfigSerializer
 *               {
 *                   static QString toConfigString(const Value&);
 *                   static std::expected<Value, QString> fromConfigString(const QString&);
 *               };
 *           };
 *           @endcode
 *
 *           or an alias to an externally defined serializer:
 *           @code{.cpp}
 *           struct Value
 *           {
 *               using ConfigSerializer = ValueConfigSerializer;
 *           };
 *           @endcode */

template<class Candidate>
concept HasCustomConfigSerialization =
    requires { typename Candidate::ConfigSerializer; } &&
    SerializerFor<typename Candidate::ConfigSerializer, Candidate>;

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSSERIALIZATIONCONCEPTS_H
