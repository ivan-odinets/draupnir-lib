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

#ifndef DRAUPNIR_QT_SETTINGSREGISTRY_H
#define DRAUPNIR_QT_SETTINGSREGISTRY_H

/*! @file draupnir/QtSettingsRegistry.h
 *  @ingroup QtSettingsRegistry
 *  @brief Umbrella-header for the @ref QtSettingsRegistry module. */

// Global
#include "draupnir/DraupnirGlobal.h" // IWYU pragma: keep

// Concepts
#include "draupnir/qt_settings_registry/concepts/SettingsAvailabilityConcepts.h"  // IWYU pragma: keep
#include "draupnir/qt_settings_registry/concepts/SettingsBackendConcepts.h"       // IWYU pragma: keep
#include "draupnir/qt_settings_registry/concepts/SettingsBundleConcept.h"         // IWYU pragma: keep
#include "draupnir/qt_settings_registry/concepts/SettingsSerializationConcepts.h" // IWYU pragma: keep
#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"           // IWYU pragma: keep

// Core
#include "draupnir/qt_settings_registry/core/AbstractSettingsBackend.h"   // IWYU pragma: keep
#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"    // IWYU pragma: keep
#include "draupnir/qt_settings_registry/core/SettingsRegistryTemplate.h"  // IWYU pragma: keep
#include "draupnir/qt_settings_registry/core/SettingsSourceTemplate.h"    // IWYU pragma: keep

#ifndef DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND
    #include "draupnir/qt_settings_registry/core/AppSettings.h"    // IWYU pragma: keep
#endif // !DRAUPNIR_QT_SETTINGS_REGISTRY_CUSTOM_BACKEND

// Serialization
#include "draupnir/qt_settings_registry/serialization/SettingTraitSerializerTemplate.h"          // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/ValueSerializerTemplate.h"                 // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/FlagsValueSerializerTemplate.h"     // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/IntegerSerializerTemplate.h"         // IWYU pragma: keep
#include "draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h"                  // IWYU pragma: keep

// Utils
#include "draupnir/qt_settings_registry/utils/ConditionalSettingsBundleBase.h"    // IWYU pragma: keep
#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"       // IWYU pragma: keep

#endif // DRAUPNIR_QT_SETTINGSREGISTRY_H
