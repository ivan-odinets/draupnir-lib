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

#ifndef STARTWITHTRAYONLYSETTINGTRAIT_H
#define STARTWITHTRAYONLYSETTINGTRAIT_H

#include <QObject>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Ui::Settings::ViewManager
{

/*! @struct StartWithTrayOnlySettingTrait draupnir/ui_bricks/traits/settings/StartWithTrayOnlySettingTrait.h
 *  @ingroup UiBricks
 *  @brief Setting trait controlling whether the UI starts with only the system tray icon visible.
 *
 *  @details When enabled, the @ref Draupnir::Ui::ViewManagerTemplate shows the configured tray icon while leaving the main window hidden
 *           during the initial UI display.
 *
 *           `StartWithTrayOnlySettingTrait` provides:
 *           - `using Value = bool`;
 *           - `static QString key()`;
 *           - `static bool defaultValue()`.
 *
 * @todo Feature: Allow changing the default value behaviour through preprocessor configuration and add tests for it. */

struct StartWithTrayOnlySettingTrait
{
    /*! @brief Underlying value type. */
    using Value = bool;

    /*! @brief Returns the persistent storage key for this setting. */
    static constexpr std::string_view settingKeyView() { return "view_manager/start_hidden"; }

    /*! @brief Returns the default value (`false`). */
    static bool defaultValue() { return false; }

    static QString menuDisplayName() { return QObject::tr("Start Hidden"); }
};

static_assert(Draupnir::Settings::SettingTraitConcept<StartWithTrayOnlySettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMenuDisplayName<StartWithTrayOnlySettingTrait>);

} // namespace Draupnir::Ui::Settings::MainWindow

#include "draupnir/qt_settings_registry/serialization/values/BoolSerializer.h" // IWYU pragma: keep

#endif // STARTWITHTRAYONLYSETTINGTRAIT_H
