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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_COMPONENTSETTINGSBUNDLERESOLVER_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_COMPONENTSETTINGSBUNDLERESOLVER_H

#include "draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h"

namespace Draupnir::Settings
{

/*! @struct ComponentSettingsBundleResolver draupnir/qt_settings_registry/utils/ComponentSettingsBundleResolver.h
 *  @ingroup QtSettingsRegistry
 *  @brief Resolves settings declarations into a uniform settings bundle type.
 *  @tparam Object Type whose settings declaration is to be normalized.
 *
 *  @details Provides the resolved settings bundle type through the nested `Result` alias.
 *
 *           Depending on the settings declaration exposed by `Object`, the resulting type is:
 *           - `SettingsBundleTemplate<>` if no settings declaration is exposed;
 *           - the declared settings bundle type if a valid `SettingsBundle` declaration is exposed;
 *           - `SettingsBundleTemplate<SettingTrait>` if a valid `SettingTrait` declaration is exposed.
 *
 *           Types exposing malformed or ambiguous settings declarations are rejected by the template constraints.
 *
 *           This utility allows generic infrastructure to handle settings requirements uniformly without distinguishing
 *           between individual setting trait declarations and settings bundle declarations.
 *
 * @note Normalization is performed entirely at compile time. No settings bundle instances are constructed, and no
 *       settings values are accessed. */

template<Draupnir::Settings::HasOptionalValidSettingsDeclaration Object>
struct ComponentSettingsBundleResolver
{
    static_assert(HasNoSettingsDeclaration<Object>,
        "Only types without settings declarations may use the primary ComponentSettingsBundleResolver template.");

    /*! @brief Empty settings bundle type representing the absence of a settings declaration. */
    using type = SettingsBundleTemplate<>;
};

/*! @brief Specialization of ComponentSettingsBundleResolver for types exposing a valid settings bundle declaration.
 *  @tparam Object Type exposing the settings bundle declaration.
 *
 *  @details Preserves the declared settings bundle type without modification. */

template<HasOptionalValidSettingsDeclaration Object>
    requires(HasSettingsBundle<Object> && !DeclaresSettingTrait<Object>)
struct ComponentSettingsBundleResolver<Object>
{
    /*! @brief Settings bundle type declared by `Object`. */
    using type = typename Object::SettingsBundle;
};

/*! @brief Specialization of ComponentSettingsBundleResolver for types exposing a valid setting trait declaration.
 *  @tparam Object Type exposing the setting trait declaration.
 *
 *  @details Wraps the declared setting trait into a settings bundle containing that trait. */

template<HasOptionalValidSettingsDeclaration Object>
    requires(HasSettingTrait<Object> && !DeclaresSettingsBundle<Object>)
struct ComponentSettingsBundleResolver<Object>
{
    /*! @brief Settings bundle type containing the setting trait declared by `Object`. */
    using type = SettingsBundleTemplate<typename Object::SettingTrait>;
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_COMPONENTSETTINGSBUNDLERESOLVER_H
