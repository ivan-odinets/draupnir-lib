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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBUNDLECONCEPT_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBUNDLECONCEPT_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"
#include "draupnir/utils/meta/detectors/templates/is_tp_instantiation.h"

namespace Draupnir::Settings
{

template<SettingTraitConcept... Traits>
class SettingsBundleTemplate;

/*! @concept SettingsBundleConcept draupnir/qt_settings_registry/core/SettingsBundleConcept.h
 *  @ingroup QtSettingsRegistry
 *  @brief Checks whether a type is a settings-bundle specialization.
 *  @tparam Candidate Type to inspect.
 *
 *  @details The concept is satisfied when `Candidate` is an instantiation of @ref Draupnir::Settings::SettingsBundleTemplate. */

template<class Candidate>
concept SettingsBundleConcept =
    draupnir::utils::is_tp_instantiation_v<
        Draupnir::Settings::SettingsBundleTemplate,
        Candidate
    >;

}; // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBUNDLECONCEPT_H
