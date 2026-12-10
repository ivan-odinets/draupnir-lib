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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSAVAILABILITYCONCEPTS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSAVAILABILITYCONCEPTS_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/concepts/SettingsBundleConcept.h"
#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"

namespace Draupnir::Settings
{

/*! @namespace Availability draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Contains concepts describing settings declarations and settings-loading capabilities.
 *
 *  @details The concepts in this namespace inspect types for structural declarations and interfaces used to integrate
 *           them with the SettingsRegistry infrastructure.
 *
 *           A type may declare its settings requirements through:
 *           - a nested `SettingTrait` alias representing a single setting;
 *           - a nested `SettingsBundle` alias representing a settings bundle.
 *
 *           The concepts distinguish between declaration presence, declaration validity, ambiguous declarations, and
 *           availability of compatible settings-loading interfaces. */

namespace Availability
{

/*! @concept DeclaresSettingTrait draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingTrait` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify whether the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept DeclaresSettingTrait =
    requires { typename Candidate::SettingTrait; };

/*! @concept HasSettingTrait draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingTrait`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingTrait` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept HasSettingTrait =
    DeclaresSettingTrait<Candidate> &&
    Draupnir::Settings::SettingTraitConcept<typename Candidate::SettingTrait>;

/*! @concept HasInvalidSettingTraitDeclaration draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares an invalid `SettingTrait`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingTrait` alias whose aliased type does not satisfy
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept HasInvalidSettingTraitDeclaration =
    DeclaresSettingTrait<Candidate> &&
    !HasSettingTrait<Candidate>;

/*! @concept DeclaresSettingsBundle draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingsBundle` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify whether the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept. */

template<class Candidate>
concept DeclaresSettingsBundle =
    requires { typename Candidate::SettingsBundle; };

/*! @concept HasSettingsBundle draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingsBundle`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingsBundle` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept.
 *
 *  @note An empty settings bundle is currently considered a valid `SettingsBundle` declaration. Its loading semantics are
 *        intentionally handled separately. */

template<class Candidate>
concept HasSettingsBundle =
    DeclaresSettingsBundle<Candidate> &&
    Draupnir::Settings::SettingsBundleConcept<typename Candidate::SettingsBundle>;

/*! @concept HasInvalidSettingsBundleDeclaration draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares an invalid `SettingsBundle`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingsBundle` alias whose aliased type does not
 *           satisfy @ref Draupnir::Settings::SettingsBundleConcept. */

template<class Candidate>
concept HasInvalidSettingsBundleDeclaration =
    DeclaresSettingsBundle<Candidate> &&
    !HasSettingsBundle<Candidate>;

/*! @concept HasAmbiguousSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes both supported settings declaration forms simultaneously.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` exposes both a valid `SettingTrait` and a valid `SettingsBundle`.
 *
 *           The two declaration forms are mutually exclusive, therefore exposing both constitutes an ambiguous settings
 *           declaration.
 *
 * @note A malformed `SettingTrait` or `SettingsBundle` alias alone does not constitute ambiguity. Such declarations are
 *       classified as invalid by the corresponding invalid-declaration concepts. */

template<class Candidate>
concept HasAmbiguousSettingsDeclaration =
    HasSettingTrait<Candidate> &&
    HasSettingsBundle<Candidate>;

/*! @concept HasInvalidSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes an invalid or ambiguous settings declaration.
 *  @tparam Candidate Type to inspect.
 *
 *  @details A settings declaration is considered invalid when at least one of the following conditions is met:
 *           - `SettingTrait` is declared but does not satisfy @ref Draupnir::Settings::SettingTraitConcept;
 *           - `SettingsBundle` is declared but does not satisfy @ref Draupnir::Settings::SettingsBundleConcept;
 *           - both valid declaration forms are exposed simultaneously.
 *
 *           A type exposing neither settings declaration form is not considered invalid. */

template<class Candidate>
concept HasInvalidSettingsDeclaration =
    HasInvalidSettingsBundleDeclaration<Candidate> ||
    HasInvalidSettingTraitDeclaration<Candidate> ||
    HasAmbiguousSettingsDeclaration<Candidate>;

/*! @concept HasValidSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type has no invalid or ambiguous settings declarations.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` contains no malformed settings declarations and does not expose both
 *           supported declaration forms simultaneously.
 *
 *           A type exposing neither `SettingTrait` nor `SettingsBundle` also satisfies this concept, because declaring no
 *           settings is considered valid. */

template<class Candidate>
concept HasValidSettingsDeclaration =
    !HasInvalidSettingTraitDeclaration<Candidate> &&
    !HasInvalidSettingsBundleDeclaration<Candidate> &&
    !HasAmbiguousSettingsDeclaration<Candidate>;

/*! @concept HasLoadableSettings draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares non-empty settings and provides a compatible loading interface.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` has a valid settings declaration and provides a templated
 *           `loadSettings()` method capable of loading the declared settings from a minimal compatible settings source.
 *
 *           The source used for interface validation depends on the declaration form:
 *           - for `SettingTrait`, `SettingsBundleTemplate<SettingTrait>` is used;
 *           - for `SettingsBundle`, the declared bundle type itself is used.
 *
 *           A type declaring no settings does not satisfy this concept.
 *
 *           An empty `SettingsBundle` also does not satisfy this concept, because there are no settings to load. */

template<class Candidate>
concept HasLoadableSettings =
    HasValidSettingsDeclaration<Candidate> &&
    (
        (
            HasSettingTrait<Candidate> &&
            requires(Candidate& obj, Draupnir::Settings::SettingsBundleTemplate<typename Candidate::SettingTrait>* ptr) {
                { obj.template loadSettings<Draupnir::Settings::SettingsBundleTemplate<typename Candidate::SettingTrait>>(ptr) } -> std::same_as<void>;
            }
            ) ||
        (
            HasSettingsBundle<Candidate> && (!Candidate::SettingsBundle::isEmpty()) &&
            requires(Candidate& obj, typename Candidate::SettingsBundle* ptr) {
                { obj.template loadSettings<typename Candidate::SettingsBundle>(ptr) } -> std::same_as<void>;
            }
        )
    );

/*! @concept CanLoadSettingsFrom draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type provides a compatible loading interface for a specified settings source.
 *  @tparam Candidate Type whose settings-loading interface is checked.
 *  @tparam SettingsSource Settings source type to test.
 *
 *  @details The concept is satisfied when:
 *           - `SettingsSource` satisfies @ref Draupnir::Settings::SettingsSourceConcept;
 *           - `Candidate::loadSettings<SettingsSource>()` is a valid call;
 *           - the call returns `void`.
 *
 *           Constraints placed on `Candidate::loadSettings()` participate in this check and may therefore make the concept
 *           evaluate to `false` for an incompatible settings source.
 *
 * @note This concept checks only compatibility of the loading interface with the supplied source. It does not require
 *       `Candidate` to declare a nested `SettingTrait` or `SettingsBundle`. */

template<class Candidate, class SettingsSource>
concept CanLoadSettingsFrom =
    Draupnir::Settings::SettingsSourceConcept<SettingsSource> &&
    requires(Candidate& obj, SettingsSource* source) {
        { obj.template loadSettings<SettingsSource>(source) } -> std::same_as<void>;
    };

} // namespace Draupnir::Settings::Availability

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSAVAILABILITYCONCEPTS_H
