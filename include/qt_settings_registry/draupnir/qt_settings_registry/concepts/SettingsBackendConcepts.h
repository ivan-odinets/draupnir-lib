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

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBACKENDCONCEPTS_H
#define DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBACKENDCONCEPTS_H

#include <QVariant>

namespace Draupnir::Settings
{

/*! @concept SettingsBackendConcept draupnir/qt_settings_registry/concepts/SettingsBackendConcepts.h
 *  @ingroup QtSettingsRegistry
 *  @brief Describes a settings backend providing basic key-value access.
 *
 *  @details A type satisfying this concept must support checking for a key, reading a QVariant value, and storing a QVariant
 *           value. */

template<class Candidate>
concept SettingsBackendConcept = requires(const Candidate& constObj, Candidate& obj, QString key, QVariant value) {
    { constObj.contains(key) } -> std::same_as<bool>;
    { constObj.value(key) } -> std::same_as<QVariant>;
    { obj.setValue(key, value) } -> std::same_as<void>;
};

/*! @namespace SettingsBackend
 *  @ingroup QtSettingsRegistry
 *  @brief Contains concepts describing optional settings backend capabilities. */

namespace SettingsBackend
{

/*! @concept SupportsWriteControl
 *  @ingroup QtSettingsRegistry
 *  @brief Describes a settings backend supporting runtime control over write operations.
 *  @tparam Candidate Settings backend type to inspect.
 *
 *  @details The backend must satisfy @ref Draupnir::Settings::SettingsBackendConcept and provide
 *           the following member functions:
 *           - `setWritesEnabled(bool)` for enabling or disabling write operations;
 *           - `writesEnabled()` for querying whether write operations are enabled.
 *
 * @note This concept verifies the presence and compatibility of the required member functions.
 *       It does not verify their runtime behavior or thread-safety guarantees. */

template<class Candidate>
concept SupportsWriteControl =
    SettingsBackendConcept<Candidate> &&
    requires(const Candidate& constObj, Candidate& obj, bool arg) {
        { obj.setWritesEnabled(arg) } -> std::same_as<void>;
        { constObj.writesEnabled() } -> std::same_as<bool>;
    };

} // namespace Draupnir::Settings::SettingsBackend

} // namespace Draupnir::Settings

#endif // DRAUPNIR_QT_SETTINGS_REGISTRY_CONCEPTS_SETTINGSBACKENDCONCEPTS_H
