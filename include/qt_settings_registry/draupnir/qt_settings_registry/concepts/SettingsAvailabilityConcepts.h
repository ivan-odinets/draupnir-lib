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

#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"
#include "draupnir/qt_settings_registry/utils/ComponentSettingsBundleResolver.h"

namespace Draupnir::Settings
{

/*! @concept HasSettableSettings draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type declares non-empty settings requirements and exposes a compatible settings bundle setter.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when:
 *           - `Candidate` satisfies @ref HasValidSettingsDeclaration;
 *           - the settings bundle type obtained through @ref ComponentSettingsBundleResolver is not empty;
 *           - `setSettingsBundle()` can be invoked on a non-const lvalue of `Candidate` with a non-const lvalue of the
 *             resolved settings bundle type.
 *
 *           The concept does not impose any restrictions on the return type of `setSettingsBundle()`.
 *
 * @note A type declaring an empty settings bundle does not satisfy this concept, even if it exposes a compatible
 *       settings bundle setter.
 * @note This concept checks only whether the corresponding call expression is well-formed. It does not impose an exact
 *       method signature or verify the runtime behavior of the setter.
 * @note A setter accepting the settings bundle exclusively as an rvalue does not satisfy this concept. */

template<class Candidate>
concept HasSettableSettings =
    HasValidSettingsDeclaration<Candidate> &&
    (!ComponentSettingsBundleResolver<Candidate>::type::isEmpty()) &&
    requires(Candidate& target, ComponentSettingsBundleResolver<Candidate>::type bundle)
        { target.setSettingsBundle(bundle); };

/*! @concept CanSetSettingsFrom draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type can receive its declared settings from a specific settings source.
 *  @tparam Candidate Type whose settings integration capabilities are to be inspected.
 *  @tparam SettingsSource Type of the settings source.
 *
 *  @details The concept is satisfied when:
 *           - `Candidate` satisfies @ref HasSettableSettings;
 *           - `SettingsSource` satisfies @ref Draupnir::Settings::SettingsSourceConcept;
 *           - all setting traits contained in the normalized settings bundle of `Candidate` are available in
 *             `SettingsSource`.
 *
 *           The settings bundle type is obtained through @ref ComponentSettingsBundleResolver, allowing both individual
 *           setting trait declarations and settings bundle declarations to be handled uniformly.
 *
 * @note This concept verifies compile-time compatibility only. It does not verify the runtime validity of a settings
 *       source or settings bundle instance, nor does it perform any settings injection. */

template<class Candidate, class SettingsSource>
concept CanSetSettingsFrom =
    HasSettableSettings<Candidate> &&
    Draupnir::Settings::SettingsSourceConcept<SettingsSource> &&
    ComponentSettingsBundleResolver<Candidate>::type::template allTraitsAvailableIn<SettingsSource>();

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSAVAILABILITYCONCEPTS_H
