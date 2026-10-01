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

#ifndef SETTINGSSOURCECONCEPTS_H
#define SETTINGSSOURCECONCEPTS_H

#include "draupnir/settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_base_of.h"

namespace Draupnir::Settings
{

template<class, SettingTraitConcept...>
class SettingsSourceTemplate;

/*! @concept SettingsSourceConcept draupnir/settings_registry/concepts/SettingsSourceConcept.h
 *  @ingroup SettingsRegistry
 *  @brief Checks whether a type belongs to the @ref Draupnir::Settings::SettingsSourceTemplate hierarchy.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` is either an instantiation of @ref Draupnir::Settings::SettingsSourceTemplate
 *           or derives from any @ref Draupnir::Settings::SettingsSourceTemplate  specialization.
 *
 *           The concept identifies types participating in the common settings source interface, including settings registries,
 *           settings bundles and other @ref Draupnir::Settings::SettingsSourceTemplate -derived implementations.
 *
 *  @note This concept checks only whether `Candidate` belongs to the @ref Draupnir::Settings::SettingsSourceTemplate hierarchy.
 *        It does not verify correctness of the CRTP implementation type or any additional semantic invariants of a particular
 *        settings source. */

template<class Candidate>
concept SettingsSourceConcept =
    draupnir::utils::is_tp_base_of_v<SettingsSourceTemplate, Candidate>;

} // namespace Draupnir::Settings

#endif // SETTINGSSOURCECONCEPTS_H
