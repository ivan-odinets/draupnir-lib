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

#ifndef MINIMIZETOTRAYENTRY_H
#define MINIMIZETOTRAYENTRY_H

#include "draupnir/ui_bricks/menus/entries/settings/SettingsMenuEntryTemplate.h"
#include "draupnir/ui_bricks/traits/settings/main_window/MinimizeToTraySetting.h"

namespace Draupnir::Ui
{

#ifndef QT_NO_SYSTEMTRAYICON

/*! @class MinimizeToTrayEntry draupnir/ui_bricks/menus/entries/settings/MinimizeToTrayEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "Minimize to tray" checkable action. Provides a checkable action for toggling "minimize to tray" behavior.
 * @note Available only when building without the QT_NO_SYSTEMTRAYICON macro.
 * @todo Cleanup: Put this alias into better namespace / location. */

using MinimizeToTrayEntry = SettingsMenuEntryTemplate<
    Draupnir::Ui::Settings::MainWindow::MinimizeToTraySetting
>;

#endif // QT_NO_SYSTEMTRAYICON

} // namespace Draupnir::Ui

#endif // MINIMIZETOTRAYENTRY_H
