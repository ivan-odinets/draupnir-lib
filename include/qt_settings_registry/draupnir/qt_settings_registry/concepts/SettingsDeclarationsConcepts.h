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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSDECLARATIONCONCEPTS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSDECLARATIONCONCEPTS_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/qt_settings_registry/concepts/SettingsBundleConcept.h"

namespace Draupnir::Settings
{

/*! @concept DeclaresSettingTrait draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingTrait` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify whether the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept DeclaresSettingTrait =
    requires { typename Candidate::SettingTrait; };

/*! @concept HasSettingTrait draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingTrait`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingTrait` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingTraitConcept. */

template<class Candidate>
concept HasSettingTrait =
    DeclaresSettingTrait<Candidate> &&
    SettingTraitConcept<typename Candidate::SettingTrait>;

/*! @concept HasInvalidSettingTraitDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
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

/*! @concept DeclaresSettingsBundle draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares a nested `SettingsBundle` alias.
 *  @tparam Candidate Type to inspect.
 *
 *  @details This concept checks only for presence of the nested alias. It does not verify whether the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept. */

template<class Candidate>
concept DeclaresSettingsBundle =
    requires { typename Candidate::SettingsBundle; };

/*! @concept HasSettingsBundle draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes a valid nested `SettingsBundle`.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` declares a nested `SettingsBundle` alias and the aliased type satisfies
 *           @ref Draupnir::Settings::SettingsBundleConcept.
 *
 * @note An empty settings bundle is considered a valid `SettingsBundle` declaration. Declaration validity does not imply the
 *       presence of any actual settings requirements. */

template<class Candidate>
concept HasSettingsBundle =
    DeclaresSettingsBundle<Candidate> &&
    SettingsBundleConcept<typename Candidate::SettingsBundle>;

/*! @concept HasInvalidSettingsBundleDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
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

/*! @concept HasNoSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes neither of the supported settings declaration forms.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` exposes neither a nested `SettingTrait` nor a nested
 *           `SettingsBundle` type.
 *
 *           A type exposing a malformed settings declaration does not satisfy this concept.
 *
 *  @note A type declaring an empty settings bundle still exposes a settings declaration and therefore does not satisfy
 *        this concept. */

template<class Candidate>
concept HasNoSettingsDeclaration =
    !DeclaresSettingTrait<Candidate> &&
    !DeclaresSettingsBundle<Candidate>;

/*! @concept HasAmbiguousSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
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

/*! @concept HasInvalidSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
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

/*! @concept HasValidSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes exactly one valid settings declaration.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` exposes either a valid `SettingTrait` or a valid `SettingsBundle`
 *           declaration and does not expose the other declaration form.
 *
 *           Types exposing malformed or ambiguous settings declarations do not satisfy this concept.
 *
 * @note A type exposing neither settings declaration form does not satisfy this concept. To accept such types as well,
 *       use @ref HasOptionalValidSettingsDeclaration. */

template<class Candidate>
concept HasValidSettingsDeclaration =
    (HasSettingTrait<Candidate> || HasSettingsBundle<Candidate>) &&
    !HasInvalidSettingsDeclaration<Candidate>;

/*! @concept HasOptionalValidSettingsDeclaration draupnir/qt_settings_registry/concepts/SettingsDeclarationsConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type exposes a valid settings declaration or no settings declaration at all.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` satisfies either @ref HasNoSettingsDeclaration or
 *           @ref HasValidSettingsDeclaration.
 *
 *           This concept is intended for use in generic infrastructure accepting types both with and without declared
 *           settings requirements while rejecting malformed or ambiguous settings declarations. */

template<class Candidate>
concept HasOptionalValidSettingsDeclaration =
    HasNoSettingsDeclaration<Candidate> || HasValidSettingsDeclaration<Candidate>;

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSDECLARATIONCONCEPTS_H
