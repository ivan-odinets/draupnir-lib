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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCOLLECTOR_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCOLLECTOR_H

#include "draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h"
#include "draupnir/qt_settings_registry/utils/ComponentSettingsBundleResolver.h"
#include "draupnir/utils/meta/transformations/tuple_like_merge.h"

namespace Draupnir::Settings
{

/*! @class SettingsTraitsCollector draupnir/qt_settings_registry/utils/SettingsTraitsCollector.h
 *  @ingroup QtSettingsRegistry
 *  @brief Collects and merges setting traits exposed by a heterogeneous pack of types.
 *  @tparam Things Types from which setting traits are to be collected.
 *
 *  @details Each type in `Things...` may be:
 *           - A type exposing a valid nested `SettingsBundle` declaration;
 *           - A type exposing a valid nested `SettingTrait` declaration;
 *           - A settings bundle satisfying @ref Draupnir::Settings::SettingsBundleConcept;
 *           - A setting trait satisfying @ref Draupnir::Settings::SettingTraitConcept;
 *           - An unrelated type exposing no recognized settings metadata.
 *
 *           Direct setting traits are wrapped into single-trait settings bundles, while direct settings bundles are
 *           used without modification. All other types are processed by
 *           @ref Draupnir::Settings::ComponentSettingsBundleResolver.
 *
 *           Direct setting traits and settings bundles take precedence over nested settings declarations. However,
 *           any nested settings declarations exposed by the input types must still be valid.
 *
 *           Types exposing malformed or ambiguous settings declarations are rejected at compile time. Types satisfying
 *           both @ref Draupnir::Settings::SettingTraitConcept and @ref Draupnir::Settings::SettingsBundleConcept
 *           simultaneously are not supported.
 *
 *           The resulting settings bundles are merged into a single output container, with duplicate setting traits
 *           removed.
 *
 *           The main entry points are:
 *           - @ref to - merges the collected setting traits into an arbitrary compatible variadic output container;
 *           - @ref toSettingsRegistry - produces a unified @ref Draupnir::Settings::SettingsRegistryTemplate;
 *           - @ref toSettingsBundle - produces a unified @ref Draupnir::Settings::SettingsBundleTemplate.
 *
 *  @note All operations are performed entirely at compile time. No settings registries or settings bundle instances
 *        are constructed, and no settings values are accessed.
 *
 * @todo Tests: Add compilation failure tests. And improve diagnostic messages.
 * @todo Question: Maybe verify settings definitions here? */

template<class... Things>
class SettingsTraitsCollector
{
    static_assert((Draupnir::Settings::HasOptionalValidSettingsDeclaration<Things> && ...),
        "SettingsTraitsCollector: type exposes an invalid settings declaration.");

    /*! @brief Resolves the settings bundle type associated with the specified type.
     *  @tparam T Type whose settings declaration is to be resolved.
     *  @details Delegates settings declaration resolution to @ref Draupnir::Settings::ComponentSettingsBundleResolver.
     *           Types exposing no settings declaration are represented by an empty settings bundle. */
    template<class T>
    struct normalizeAsBundle      { using type = typename ComponentSettingsBundleResolver<T>::type; };

    /*! @brief Specialization for types satisfying @ref Draupnir::Settings::SettingTraitConcept.
     *  @tparam T Setting trait to be wrapped into a settings bundle.
     *  @details Produces a single-trait settings bundle containing `T`. Any nested settings declaration exposed by `T`
     *           is ignored during normalization but must still be valid. */
    template<class T>
        requires(SettingTraitConcept<T>)
    struct normalizeAsBundle<T>   { using type = SettingsBundleTemplate<T>; };

    /*! @brief Specialization for types satisfying @ref Draupnir::Settings::SettingsBundleConcept.
     *  @tparam T Settings bundle type.
     *  @details Preserves the supplied settings bundle type without modification. Any nested settings declaration exposed
     *           by `T` is ignored during normalization but must still be valid. */
    template<class T>
        requires(SettingsBundleConcept<T>)
    struct normalizeAsBundle<T>   { using type = T; };

public:
    /*! @brief Merges all collected setting traits into the specified output container.
     *  @tparam OutputContainer Variadic class template used as the resulting container.
     *  @details Each type in `Things...` is converted into a settings bundle through @ref normalizeAsBundle.
     *           The resulting bundles are then merged using @ref draupnir::utils::tuple_like_merge_t, with
     *           @ref Draupnir::Settings::SettingsBundleTemplate acting as the input tuple-like container and
     *           `OutputContainer` as the resulting container template.
     *
     *           Duplicate setting traits are removed during merging. The output container must support instantiation
     *           with the resulting pack of setting traits.
     *
     *  @note The resulting container type is subject to its own template constraints and compile-time validation rules. */
    template<template <class...> class OutputContainer>
    using to = draupnir::utils::tuple_like_merge_t<SettingsBundleTemplate, OutputContainer, typename normalizeAsBundle<Things>::type...>;

    /*! @brief Merges all collected setting traits into a single settings registry type.
     *  @details The resulting type is an instantiation of @ref Draupnir::Settings::SettingsRegistryTemplate
     *           containing all unique collected setting traits.
     * @note The resulting registry type is subject to the constraints and compile-time validation rules of
     *       @ref Draupnir::Settings::SettingsRegistryTemplate. */
    using toSettingsRegistry = to<SettingsRegistryTemplate>;

    /*! @brief Merges all collected setting traits into a single settings bundle type.
     *  @details The resulting type is an instantiation of @ref Draupnir::Settings::SettingsBundleTemplate
     *           containing all unique collected setting traits. If no setting traits are collected, the resulting
     *           type is `SettingsBundleTemplate<>`. */
    using toSettingsBundle = to<SettingsBundleTemplate>;
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCOLLECTOR_H
