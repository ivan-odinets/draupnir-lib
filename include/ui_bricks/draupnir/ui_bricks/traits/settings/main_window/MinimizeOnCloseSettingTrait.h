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

#ifndef MINIMIZEONCLOSESETTINGTRAIT_H
#define MINIMIZEONCLOSESETTINGTRAIT_H

#include <QObject>

#include "draupnir/qt_settings_registry/concepts/SettingTraitConcept.h"

namespace Draupnir::Ui::Settings::MainWindow
{

/*! @struct MinimizeOnCloseSettingTrait draupnir/ui_bricks/traits/settings/main_window/MinimizeOnCloseSettingTrait.h
 *  @ingroup UiBricks
 *  @brief Setting trait controlling whether the main window is minimized instead of being closed.
 *
 *  @details `MinimizeOnCloseSettingTrait` provides:
 *           - `using Value = bool`;
 *           - `static QString key()`;
 *           - `static bool defaultValue()`.
 *
 *           When enabled, a compatible window feature may intercept a close request and minimize the window instead
 *           of allowing it to close normally.
 *
 * @todo Feature: Allow changing the default value behaviour through preprocessor configuration and add tests for it. */

struct MinimizeOnCloseSettingTrait
{
    /*! @brief Underlying value type. */
    using Value = bool;

    /*! @brief Returns the persistent storage key (`"main_window/minimize_on_close"`). */
    static constexpr std::string_view settingKeyView() { return "main_window/minimize_on_close"; }

    /*! @brief Returns the default value (`false`). */
    static bool defaultValue() { return false; }

    static QString menuDisplayName() { return QObject::tr("Minimize on close"); }
};

static_assert(Draupnir::Settings::SettingTraitConcept<MinimizeOnCloseSettingTrait>);
static_assert(Draupnir::Settings::SettingTrait::HasMenuDisplayName<MinimizeOnCloseSettingTrait>);

} // namespace Draupnir::Ui::Settings::MainWindow

#include "draupnir/qt_settings_registry/serialization/values/BoolSerializer.h" // IWYU pragma: keep

#endif // MINIMIZEONCLOSESETTINGTRAIT_H
