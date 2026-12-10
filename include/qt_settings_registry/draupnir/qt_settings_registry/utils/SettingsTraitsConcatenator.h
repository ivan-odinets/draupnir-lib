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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCONCATENATOR_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCONCATENATOR_H

#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"
#include "draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation.h"
#include "draupnir/utils/meta/transformations/tuple_like_merge.h"

namespace Draupnir::Settings
{

/*! @class SettingsTraitsConcatenator draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h
 *  @ingroup QtSettingsRegistry
 *  @brief Normalizes and merges settings metadata exposed by a heterogeneous pack of types.
 *
 *  @details This utility accepts an arbitrary pack of types `Things...`. Each type may be:
 *           - A type exposing a nested `T::SettingsBundle`;
 *           - A type exposing a nested `T::SettingTrait`;
 *           - A direct instantiation of @ref Draupnir::Settings::SettingsBundleTemplate;
 *           - A setting trait satisfying @ref Draupnir::Settings::SettingTraitConcept;
 *           - Or an unrelated type exposing no recognized settings metadata.
 *
 *           Each type is normalized into a @ref Draupnir::Settings::SettingsBundleTemplate: nested bundles are used directly, nested
 *           or direct setting traits are wrapped into single-trait bundles, and unrelated types produce empty bundles. The resulting
 *           bundles are then merged into the requested output container.
 *
 *           Recognized settings declarations must satisfy their corresponding contracts. A malformed nested `T::SettingsBundle` or
 *           `T::SettingTrait` declaration is rejected at compile time rather than being treated as an unrelated type.
 *
 *           A type exposing both `T::SettingsBundle` and `T::SettingTrait` is considered ambiguous and is rejected at compile time.
 *
 *           The main entry points are:
 *           - @ref to - merges the normalized settings into an arbitrary compatible variadic output container;
 *           - @ref toSettingsRegistry - produces a unified @ref Draupnir::Settings::SettingsRegistryTemplate;
 *           - @ref toSettingsBundle - produces a unified @ref Draupnir::Settings::SettingsBundleTemplate.
 * @todo Tests: Add compilation failure tests. And improve diagnostic messages.
 * @todo Question: Maybe verify settings definitions here? */

template<class... Things>
class SettingsTraitsConcatenator
{
private:
    /*! @brief Fallback conversion for types not matched by one of the supported settings declaration forms.
     *  @details A type reaching this conversion path must still expose a valid settings declaration state. Malformed recognized
     *           declarations are rejected at compile time.
     *
     *           Unrelated types exposing no settings metadata are handled by the dedicated empty-bundle specialization below. */
    template<class T>
    struct convertToBundle {
        static_assert(Draupnir::Settings::Availability::HasValidSettingsDeclaration<T>,
            "SettingsTraitsConcatenator: type exposes an invalid settings declaration.");
        using type = Settings::SettingsBundleTemplate<>;
    };

    /*! @brief Specialization: `T` exposes a nested `T::SettingsBundle` which is a valid bundle. Uses `T::SettingsBundle`
     *         directly as the resulting bundle type. */
    template<class T> requires(
        (Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (!draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (!SettingTraitConcept<T>) &&
        (!HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> { using type = typename T::SettingsBundle; };

    /*! @brief Specialization for a type exposing a nested `T::SettingTrait`. Wraps `T::SettingTrait` into `SettingsBundleTemplate<T::SettingTrait>`. */
    template<class T> requires(
        (!Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (!draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (!SettingTraitConcept<T>) &&
        (HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> { using type = SettingsBundleTemplate<typename T::SettingTrait>; };

    /*! @brief Specialization: `T` itself is a @ref SettingsBundleTemplate instantiation. Uses `T` directly as the resulting bundle
     *         type. */
    template<class T> requires(
        (!Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (!SettingTraitConcept<T>) &&
        (!HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> { using type = T; };

    /*! @brief Specialization: `T` is a valid setting trait. Wraps the trait into a single-trait bundle @ref SettingsBundleTemplate. */
    template<class T> requires(
        (!Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (!draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (SettingTraitConcept<T>) &&
        (!HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> { using type = SettingsBundleTemplate<T>; };

    /*! @brief Specialization: `T` exposes no recognized settings metadata. Produces an empty @ref SettingsBundleTemplate. */
    template<class T> requires(
        (Draupnir::Settings::Availability::HasValidSettingsDeclaration<T>) &&
        (!Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (!draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (!SettingTraitConcept<T>) &&
        (!HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> { using type = SettingsBundleTemplate<>; };

    /*! @brief Rejects types exposing both `T::SettingsBundle` and `T::SettingTrait`. Such a type provides two competing sources
     *         of settings metadata and is therefore considered ambiguous. */
    template<class T> requires(
        (Draupnir::Settings::Availability::HasSettingsBundle<T>) &&
        (!draupnir::utils::is_tp_instantiation_v<SettingsBundleTemplate, T>) &&
        (!SettingTraitConcept<T>) &&
        (HasNestedSettingTrait<T>)
    )
    struct convertToBundle<T> {
        static_assert(false,
            "SettingsTraitsConcatenator: type must not expose both nested SettingsBundle and SettingTrait declarations.");
    };

public:
    /*! @brief Converts all `Things...` into settings bundles and merges them into a single container.
     *  @tparam OutputContainer Variadic class template used as the final merged container.
     *  @details Internally, each `Things` element is transformed via @ref convertToBundle into a concrete `SettingsBundleTemplate<...>`
     *           (possibly empty). All these bundles are then merged together using @ref draupnir::utils::tuple_like_merge_t, with @ref
     *           SettingsBundleTemplate acting as the "input tuple-like" container and `OutputContainer` as the resulting container type.
     *
     *           Malformed or ambiguous recognized settings declarations are rejected during this normalization step.
     *
     *           This allows the same normalized settings information to be materialized either as a `SettingsBundleTemplate`, a
     *           `SettingsRegistryTemplate`, or any other compatible container. */
    template<template <class...> class OutputContainer>
    using to = draupnir::utils::tuple_like_merge_t<SettingsBundleTemplate, OutputContainer, typename convertToBundle<Things>::type...>;

    /*! @brief Merges all detected settings bundles and traits into a single settings registry. */
    using toSettingsRegistry = to<SettingsRegistryTemplate>;

    /*! @brief Merges all detected settings bundles and traits into a single settings bundle. */
    using toSettingsBundle = to<SettingsBundleTemplate>;
};

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_UTILS_SETTINGSTRAITSCONCATENATOR_H
