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

#ifndef REMEMBERMAINWINDOWSIZE_H
#define REMEMBERMAINWINDOWSIZE_H

#include "draupnir/ui_bricks/features/windows/RememberWindowSizeTemplate.h"
#include "draupnir/ui_bricks/traits/settings/main_window/WindowSizeSettingTrait.h"

namespace Draupnir::Ui::Features
{

/*! @brief Preconfigured window-size persistence feature for the application main window.
 *
 *  @details Alias of @ref RememberWindowSizeTemplate using @ref Draupnir::Ui::Settings::MainWindow::WindowSizeSettingTrait as the
 *           persistent setting trait. */

using RememberMainWindowSize = RememberWindowSizeTemplate<
    Draupnir::Ui::Settings::MainWindow::WindowSizeSettingTrait
>;

} // namespace Draupnir::Ui::Features

#endif // REMEMBERMAINWINDOWSIZE_H
