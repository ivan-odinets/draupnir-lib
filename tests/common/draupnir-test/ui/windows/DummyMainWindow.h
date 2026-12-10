/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef MAINWINDOWMOCK_H
#define MAINWINDOWMOCK_H

#include <QDebug>
#include <QMainWindow>

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"

#include "draupnir-test/ui/DummyTrayIcon.h"
#include "draupnir-test/traits/settings/DoubleSettingTraits.h"

/*! @class DummyMainWindow draupnir-test/ui/windows/DummyMainWindow.h
 *  @ingroup TestHelpers
 *  @brief Minimal `QMainWindow` test helper with settings and optional tray icon association.
 *
 *  @details Exposes a predefined @ref SettingsBundle and provides simple `setTrayIcon()` / `trayIcon()` methods used to
 *           verify ViewManager-related compile-time and runtime behaviour in tests. */

class DummyMainWindow : public QMainWindow
{
    Q_OBJECT
public:
    using SettingsBundle = Draupnir::Settings::SettingsBundleTemplate<
        DoubleSettingTrait
    >;

    ~DummyMainWindow() override = default;

    void setTrayIcon(DummyTrayIcon* trayIcon) {
        p_trayIcon = trayIcon;
    }

    DummyTrayIcon* trayIcon() { return p_trayIcon; }

private:
    DummyTrayIcon* p_trayIcon = nullptr;
};

#endif // MAINWINDOWMOCK_H
