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

#ifndef CENTRALWIDGETINDEXSETTING_H
#define CENTRALWIDGETINDEXSETTING_H

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Settings
{

/*! @struct CentralWidgetIndexSetting draupnir/qt_settings_registry/traits/settings/CentralWidgetIndexSetting.h
 *  @ingroup QtSettingsRegistry
 *  @brief Setting trait describing the index of currently active widget within the central widget of the main window
 *         (e.g. within QTabWidget or FixedCentralTabWidgetTemplate)
 *  @details This trait defines a setting that stores and retrieves the active widget index as int.
 *           Provides:
 *           - using Value = int (the stored C++ type);
 *           - static QString key() — returns the persistent key string ("central_widget/active_widget_index");
 *           - static int defaultValue() — returns the default index = 0.
 *
 * @todo Allow changing of the defaultValue behaviour using preprocessor and write test for this feature. */

struct CentralWidgetIndexSetting
{
    /*! @brief Underlying value type. */
    using Value = int;

    /*! @brief Return the persistent storage key ("central_widget/active_widget_index"). */
    static constexpr std::string_view settingKeyView() { return "central_widget/active_widget_index"; }

    /*! @brief Return the default value - 0. */
    static int defaultValue() { return 0; }
};

static_assert(Draupnir::Settings::SettingTraitConcept<CentralWidgetIndexSetting>);

}

#endif // CENTRALWIDGETINDEXSETTING_H
