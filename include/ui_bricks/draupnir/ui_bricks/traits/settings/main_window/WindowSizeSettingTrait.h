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

#ifndef WINDOWSIZESETTINGTRAIT_H
#define WINDOWSIZESETTINGTRAIT_H

#include <QSize>
#include <QString>

namespace Draupnir::Ui::Settings::MainWindow
{

/*! @struct WindowSizeSettingTrait draupnir/qt_settings_registry/traits/settings/main_window/WindowSizeSettingTrait.h
 *  @ingroup QtSettingsRegistry
 *  @brief Setting trait describing the main application window size.
 *
 *  @details This trait defines a setting that stores and retrieves the window size (width and height) as a `QSize`.
 *
 *           Provides:
 *           - `using Value = QSize` (the stored C++ type);
 *           - `static QString key()` — returns the persistent key string ("main_window/window_size");
 *           - `static Value defaultValue()` — returns the default `QSize` (empty size).
 *
 * @todo Feature: Allow changing of the defaultValue behaviour using preprocessor and write test for this feature. */

struct WindowSizeSettingTrait
{
    /*! @brief Underlying value type. */
    using Value = QSize;

    /*! @brief Return the persistent storage key ("main_window/window_size"). */
    static constexpr std::string_view settingKeyView() { return "main_window/window_size"; }

    /*! @brief Return the default value (empty QSize). */
    static QSize defaultValue() { return QSize{640,480}; }
};

} // namespace Draupnir::Ui::Settings::MainWindow

#include "draupnir/qt_settings_registry/serialization/values/SizeSerializerTemplate.h" // IWYU pragma: keep

#endif // WINDOWSIZESETTINGTRAIT_H
