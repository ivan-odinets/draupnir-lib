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

#ifndef MINIMIZEONCLOSEENTRY_H
#define MINIMIZEONCLOSEENTRY_H

#include "draupnir/ui_bricks/menus/entries/settings/SettingsMenuEntryTemplate.h"
#include "draupnir/ui_bricks/traits/settings/main_window/MinimizeOnCloseSettingTrait.h"

namespace Draupnir::Ui
{

/*! @class MinimizeOnCloseEntry draupnir/ui_bricks/menus/entries/settings/MinimizeOnCloseEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "Minimize on close" checkable action. Provides a checkable action for toggling "minimize on close"
 *         behavior.
 * @todo Cleanup: Put this alias into better namespace / location. */

using MinimizeOnCloseEntry = SettingsMenuEntryTemplate<
    Draupnir::Ui::Settings::MainWindow::MinimizeOnCloseSettingTrait
>;

} // namespace Draupnir::Ui

#endif // MINIMIZEONCLOSEENTRY_H
