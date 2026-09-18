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

#ifndef SETTINGSBACKENDCONCEPTS_H
#define SETTINGSBACKENDCONCEPTS_H

#include <QVariant>

namespace Draupnir::Settings
{

/*! @concept SettingsBackendConcept draupnir/settings_registry/concepts/SettingsBackendConcepts.h
 *  @ingroup SettingsRegistry
 *  @brief Describes a settings backend providing basic key-value access.
 *
 *  @details A type satisfying this concept must support checking for a key, reading a QVariant value, and storing a QVariant
 *           value. */

template<class Candidate>
concept SettingsBackendConcept = requires(Candidate& obj, QString key, QVariant value) {
    { obj.contains(key) } -> std::same_as<bool>;
    { obj.setValue(key, value) } -> std::same_as<void>;
    { obj.value(key) } -> std::same_as<QVariant>;
};

/*! @namespace SettingsBackend
 *  @ingroup SettingsRegistry
 *  @brief Contains concepts describing optional settings backend capabilities. */

namespace SettingsBackend
{

/*! @concept CanPreserveConfig
 *  @ingroup SettingsRegistry
 *  @brief Describes a settings backend supporting config-preservation mode.
 *
 *  @details The backend must satisfy @ref Draupnir::Settings::SettingsBackendConcept and provide methods for enabling and querying
 *           config preservation. */

template<class Candidate>
concept CanPreserveConfig =
    SettingsBackendConcept<Candidate> &&
    requires(Candidate& obj, bool arg) {
        { obj.setPreserveConfig(arg) } -> std::same_as<void>;
        { obj.preserveConfig() } -> std::same_as<bool>;
    };

} // namespace Draupnir::Settings::SettingsBackend

} // namespace Draupnir::Settings

#endif // SETTINGSBACKENDCONCEPTS_H
