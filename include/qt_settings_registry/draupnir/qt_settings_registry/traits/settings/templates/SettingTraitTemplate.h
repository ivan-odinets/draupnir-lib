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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SETTINGTRAITTEMPLATE_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SETTINGTRAITTEMPLATE_H

#include "draupnir/utils/adapters/string_source.h"

namespace Draupnir::Settings
{

/*! @struct SettingTraitTemplate draupnir/qt_settings_registry/traits/settings/templates/SettingTraitTemplate.h
 *  @ingroup QtSettingsRegistry
 *  @brief Generic template for defining a setting trait.
 *  @tparam ValueClass Value type represented by the setting.
 *  @tparam SettingsKey Compile-time string source providing the persistent setting key.
 *  @tparam DefaultValue Default value represented by the setting, or a nullary callable returning that value.
 *
 *  @details This template provides a concise way to declare setting traits using compile-time metadata.
 *           A trait defined through @ref SettingTraitTemplate exposes:
 *           - `Value` — the represented C++ value type;
 *           - @ref settingKeyView() — the persistent setting key as `std::string_view`;
 *           - @ref defaultValue() — the default setting value.
 *
 *           `SettingsKey` may be provided either directly as a string literal or through any source supported by
 *           @ref draupnir::utils::string_source.
 *
 *           `DefaultValue` may either contain the default value directly or be a nullary callable returning it.
 *
 *           Example:
 *           @code{.cpp}
 *           using DarkMode = SettingTraitTemplate<bool, "darkMode", false>;
 *           @endcode */

template<class ValueClass, draupnir::utils::string_source SettingsKey, auto DefaultValue>
struct SettingTraitTemplate
{
    /*! @typedef Value
     *  @brief Value type represented by this setting trait. */
    using Value = ValueClass;

    /*! @brief Returns the persistent setting key.
     *  @return Compile-time string view containing the setting key. */
    [[nodiscard]] static constexpr std::string_view settingKeyView() {
        return SettingsKey.to_string_view();
    }

    /*! @brief Returns the default setting value.
     *  @return Default value produced by calling `DefaultValue`. */
    [[nodiscard]] static Value defaultValue() requires(requires { DefaultValue(); }) {
        static_assert(std::is_same_v<Value, decltype(DefaultValue())>);
        return DefaultValue();
    }

    /*! @brief Returns the default setting value.
     *  @return Default value provided directly through `DefaultValue`. */
    [[nodiscard]] static Value defaultValue() requires(!requires { DefaultValue(); }) {
        static_assert(std::is_same_v<Value, decltype(DefaultValue)>);
        return DefaultValue;
    }
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_TRAITS_SETTINGS_TEMPLATES_SETTINGTRAITTEMPLATE_H
