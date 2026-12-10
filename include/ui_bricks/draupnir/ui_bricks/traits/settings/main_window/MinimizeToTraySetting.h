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

#ifndef MINIMIZETOTRAYSETTING_H
#define MINIMIZETOTRAYSETTING_H

#include <QObject>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Ui::Settings::MainWindow
{

/*! @struct MinimizeToTraySetting draupnir/qt_settings_registry/traits/settings/main_window/MinimizeToTraySetting.h
 *  @ingroup QtSettingsRegistry
 *  @brief Concrete setting trait describing the "Minimize to Tray" option for the application main window.
 *
 *  @details This struct provides MinimizeToTraySetting trait with:
 *           - using Value = bool;
 *           - static QString key();
 *           - static bool defaultValue();
 *
 * @todo Allow changing of the defaultValue behaviour using preprocessor and write test for this feature. */

struct MinimizeToTraySetting
{
    /*! @brief Underlying value type. */
    using Value = bool;

    /*! @brief Return the persistent storage key ("main_window/minimize_to_tray"). */
    static constexpr std::string_view settingKeyView() { return "main_window/minimize_to_tray"; }

    /*! @brief Return the default value - false. */
    static bool defaultValue() { return false; }

    static QString menuDisplayName() { return QObject::tr("Minimize to tray"); }
};

static_assert(Draupnir::Settings::SettingTrait::HasMenuDisplayName<MinimizeToTraySetting>);

} // namespace Draupnir::Ui::Settings::MainWindow

#include "draupnir/qt_settings_registry/serialization/values/BoolSerializer.h" // IWYU pragma: keep

#endif // MINIMIZETOTRAYSETTING_H
