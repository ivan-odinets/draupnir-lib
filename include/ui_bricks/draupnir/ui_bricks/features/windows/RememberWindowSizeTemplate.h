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

#ifndef REMEMBERWINDOWSIZETEMPLATE_H
#define REMEMBERWINDOWSIZETEMPLATE_H

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class RememberWindowSizeTemplate draupnir/ui_bricks/features/windows/RememberWindowSizeTemplate.h
 *  @ingroup UiBricks
 *  @brief Window feature that restores and persists the size of its target window.
 *  @tparam WindowSizeSettingTrait Setting trait used to store the window size.
 *
 *  @details The feature restores the target window size when settings are loaded and writes the current window size back to the
 *           configured setting before the target window is destroyed.
 *
 *           `WindowSizeSettingTrait` must satisfy @ref Draupnir::Settings::SettingTraitConcept and provide a value type compatible
 *           with the target window's `resize()` and `size()` operations. */

template<Draupnir::Settings::SettingTraitConcept WindowSizeSettingTrait>
class RememberWindowSizeTemplate :
    public FeatureWithSettingsBaseTemplate<
        Draupnir::Settings::SettingsBundleTemplate<WindowSizeSettingTrait>
    >
{
public:
    /*! @brief Restores the target window size from the loaded setting.
     *  @tparam Target Window type using this feature.
     *  @param target Pointer to the target window.
     *  @details Called after the feature settings have been loaded. The stored size is applied to the target using `Target::resize()`. */
    template<class Target>
    void onSettingsLoaded(Target* target) {
        target->resize(this->template get<WindowSizeSettingTrait>());
    }

    /*! @brief Stores the current target window size before destruction.
     *  @tparam Target Window type using this feature.
     *  @param target Pointer to the target window.
     *  @details Writes the value returned by `Target::size()` to the configured window-size setting. */
    template<class Target>
    void onDestruction(Target* target) {
        this->template set<WindowSizeSettingTrait>(target->size());
    }
};

} // namespace Draupnir::Ui::Features

#endif // REMEMBERWINDOWSIZETEMPLATE_H
