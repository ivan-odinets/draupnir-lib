/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef SETTINGTRAITSERIALIZERTEMPLATE_H
#define SETTINGTRAITSERIALIZERTEMPLATE_H

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/settings_registry/concepts/SettingsBackendConcepts.h"
#include "draupnir/settings_registry/serialization/ValueSerializerTemplate.h"

namespace Draupnir::Settings
{

/*! @class SettingTraitSerializer draupnir/settings_registry/serialization/SettingTraitSerializer.h
 *  @ingroup SettingsRegistry
 *  @brief Type-safe bridge for serializing and deserializing a specific `SettingTrait` using a specific backend.
 *  @tparam Backend Backend type used for persistence (e.g., `AppSettings`, `QSettings` wrapper).
 *  @tparam SettingTrait Trait that describes a setting (at minimum provides `Value` and `defaultValue()`).
 *
 *  @details This template is intentionally forward-declared to allow custom specializations for non-primitive or multi-key
 *           settings.
 *
 *           ## Default implementation
 *           A default implementation is provided only when `SettingTrait` satisfies @ref PrimitiveSettingTraitConcept, i.e.
 *           it defines:
 *           - `using Value`
 *           - `static QString key()`
 *           - `static Value defaultValue()`
 *
 *           The default implementation:
 *           - `get()` reads value from backend by `SettingTrait::key()`. If missing or invalid, returns `defaultValue()`.
 *           - `set()` writes value to backend under `SettingTrait::key()`.
 *
 *           ## Customization
 *           For complex types (e.g. multi-key settings, custom validation, non-QVariant-storable values), provide a full
 *           specialization:
 *           - `static Value get(Backend* settings);`
 *           - `static void set(Backend* settings, const Value& value);`
 *
 * @todo Documentation: Write reasonable documentation page when this class needs to be specialized. And write a manual how to do so. */

template<SettingsBackendConcept Backend, SettingTraitConcept SettingTrait>
class SettingTraitSerializerTemplate;

template<SettingsBackendConcept Backend, PrimitiveSettingTraitConcept SettingTrait>
class SettingTraitSerializerTemplate<Backend, SettingTrait>
{
public:
    using Value = typename SettingTrait::Value;

    /*! @brief Loads the setting value from the backend.
     *  @param settings Pointer to the backend (must not be nullptr).
     *  @return The stored value if present and valid, otherwise the trait's default.
     * @todo Feature: Add proper logging of the invalid values parsed. Question: Simple qWarning() vs Logger ?
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
    [[nodiscard]] inline static Value get(const Backend* const settings) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        if (!settings->contains(SettingTrait::key()))
            return SettingTrait::defaultValue();

        const auto maybeValue = ValueSerializerTemplate<Value>::fromQVariant(settings->value(SettingTrait::key()));
        return (maybeValue) ? maybeValue.value() : SettingTrait::defaultValue();
    }

    /*! @brief Stores the setting value into the backend.
     *  @param settings Pointer to the backend (must not be nullptr).
     *  @param value The value to persist.
     * @todo Question: Maybe add some validation like "if ValueSerializerTemplate<Value>::toQVariant works"?
     * @todo Feature: Allow choosing behaviour for handling wrong arguments. Q_ASSERT / UB / fallback. For example by using
     *       DRAUPNIR_ENABLE_SAFE_RELEASE macro. */
     inline static void set(Backend* settings, const Value& value) {
        Q_ASSERT_X(settings, Q_FUNC_INFO, "Provided settings pointer is nullptr.");

        settings->setValue(SettingTrait::key(), ValueSerializerTemplate<Value>::toQVariant(value));
    }
};

} // namespace Draupnir::Settings

#endif // SETTINGTRAITSERIALIZERTEMPLATE_H
