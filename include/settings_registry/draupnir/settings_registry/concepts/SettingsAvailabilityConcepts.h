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

#ifndef SETTINGSAVAILABILITYCONCEPTS_H
#define SETTINGSAVAILABILITYCONCEPTS_H

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/settings_registry/concepts/SettingsBundleConcept.h"
#include "draupnir/settings_registry/concepts/SettingsSourceConcepts.h"

namespace Draupnir::Settings
{

/*! @namespace Availability draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Contains concepts describing settings declarations and loading support.
 *
 *  @details The concepts in this namespace inspect types for structural declarations and interfaces used to integrate
 *           them with the @ref SettingsRegistry infrastructure.
 *
 *           A type may expose its settings requirements either through a nested `SettingTrait` alias representing a
 *           single setting or through a nested `SettingsBundle` alias representing a settings bundle.
 *
 *           The concepts distinguish between declaration presence, declaration validity, ambiguous declarations and
 *           availability of a settings loading interface.
 *
 * @todo Architecture: Define how we handle empty SettingsBundle alias and loadSettings method. Fail? Ok? Sth else? */

namespace Availability
{

/*! @concept DeclaresSettingTrait draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingTrait` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify that the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept DeclaresSettingTrait =
    requires { typename Candidate::SettingTrait; };

/*! @concept HasSettingTrait draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingTrait`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingTrait` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept HasSettingTrait =
    DeclaresSettingTrait<Candidate> &&
    Draupnir::Settings::SettingTraitConcept<typename Candidate::SettingTrait>;

/*! @concept HasInvalidSettingTraitDeclaration draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type declares an invalid `SettingTrait` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingTrait` alias whose aliased type does not satisfy
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept HasInvalidSettingTraitDeclaration =
    DeclaresSettingTrait<Candidate> &&
    !HasSettingTrait<Candidate>;

/*! @concept DeclaresSettingsBundle draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingsBundle` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify that the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept. */

template<class Candidate>
concept DeclaresSettingsBundle =
    requires { typename Candidate::SettingsBundle; };

/*! @concept HasSettingsBundle draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingsBundle`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingsBundle` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept.
 *
 *  @note An empty settings bundle is currently considered a valid `SettingsBundle` declaration. Its loading semantics are
 *        intentionally left unspecified for now. */

template<class Candidate>
concept HasSettingsBundle =
    DeclaresSettingsBundle<Candidate> &&
    Draupnir::Settings::SettingsBundleConcept<typename Candidate::SettingsBundle>;

/*! @concept HasInvalidSettingsBundleDeclaration draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type declares an invalid `SettingsBundle` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingsBundle` alias whose aliased type does not
 *           satisfy @ref Draupnir::Settings::SettingsBundleConcept. */

template<class Candidate>
concept HasInvalidSettingsBundleDeclaration =
    DeclaresSettingsBundle<Candidate> &&
    !HasSettingsBundle<Candidate>;

/*! @concept HasAmbiguousSettingsDeclaration draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type exposes both supported settings declaration forms.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` exposes both a valid `SettingTrait` and a valid `SettingsBundle`.
 *
 *           The two declaration forms are considered mutually exclusive, therefore exposing both constitutes an ambiguous
 *           settings declaration.
 *
 * @note A malformed `SettingTrait` or `SettingsBundle` alias alone does not constitute ambiguity. Such declarations are
 *       classified as invalid by the corresponding invalid-declaration concepts. */

template<class Candidate>
concept HasAmbiguousSettingsDeclaration =
    HasSettingTrait<Candidate> &&
    HasSettingsBundle<Candidate>;

/*! @concept HasInvalidSettingsDeclaration draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type exposes an invalid settings declaration.
 *  @tparam Candidate Type to inspect.
 *
 *  @details A settings declaration is considered invalid when at least one
 *           of the following conditions is met:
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

/*! @concept HasValidSettingsDeclaration draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type has no invalid or ambiguous settings declarations.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` contains no malformed settings declarations and does not expose both
 *           supported declaration forms simultaneously.
 *
 *           A type exposing neither `SettingTrait` nor `SettingsBundle` satisfies this concept, as having no settings is a
 *           valid configuration. */

template<class Candidate>
concept HasValidSettingsDeclaration =
    !HasInvalidSettingTraitDeclaration<Candidate> &&
    !HasInvalidSettingsBundleDeclaration<Candidate> &&
    !HasAmbiguousSettingsDeclaration<Candidate>;

/*! @concept HasLoadableSettings draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type declares settings and provides a compatible loading interface.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` has a valid settings declaration and provides a templated `loadSettings()`
 *           method capable of loading those settings from a minimal compatible settings source.
 *
 *           - For a type exposing `SettingTrait`, the minimal source is `SettingsBundleTemplate<SettingTrait>`.
 *           - For a type exposing `SettingsBundle`, the declared bundle itself is used as the minimal source.
 *           - A type exposing no settings does not satisfy this concept.
 *
 * @note The semantics of a declared empty `SettingsBundle` are currently unspecified. Depending on the final policy, such
 *       a type may later require special handling here. */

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
            HasSettingsBundle<Candidate> &&
            requires(Candidate& obj, typename Candidate::SettingsBundle* ptr) {
                { obj.template loadSettings<typename Candidate::SettingsBundle>(ptr) } -> std::same_as<void>;
            }                                                                                   )
    );

/*! @concept CanLoadSettingsFrom draupnir/settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type can load its settings from the specified settings source.
 *  @tparam Candidate Type whose settings loading interface is checked.
 *  @tparam SettingsSource Settings source type to test.
 *
 *  @details The concept is satisfied when:
 *           - `SettingsSource` satisfies @ref Draupnir::Settings::SettingsSourceConcept;
 *           - `Candidate` has a valid settings declaration;
 *           - `Candidate::loadSettings()` can be instantiated with `SettingsSource` and returns `void`.
 *
 *           This concept checks compatibility between a bundle-based settings declaration and a particular settings source.
 *           Constraints placed on `Candidate::loadSettings()` participate in the check and may therefore make the concept
 *           evaluate to `false` for an incompatible source. */

template<class Candidate, class SettingsSource>
concept CanLoadSettingsFrom =
    Draupnir::Settings::SettingsSourceConcept<SettingsSource> &&
    Draupnir::Settings::Availability::HasValidSettingsDeclaration<Candidate> &&
    requires(Candidate& obj, SettingsSource* source) {
        { obj.template loadSettings<SettingsSource>(source) } -> std::same_as<void>;
    };

} // namespace Draupnir::Settings::Availability

} // namespace Draupnir::Settings

#endif // SETTINGSAVAILABILITYCONCEPTS_H
