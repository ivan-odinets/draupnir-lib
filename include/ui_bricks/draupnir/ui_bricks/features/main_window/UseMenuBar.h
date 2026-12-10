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

#ifndef USEMENUBAR_H
#define USEMENUBAR_H

#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/concepts/ComponentConcepts.h"
#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class UseMenuBar draupnir/ui_bricks/features/main_window/UseMenuBar.h
 *  @ingroup UiBricks
 *  @brief Main-window feature that creates and installs a predefined menu bar.
 *  @tparam _MenuBar `QMenuBar`-based type used as the target window's menu bar.
 *
 *  @details `UseMenuBar` creates one default-constructed instance of `_MenuBar` during the target window construction lifecycle and
 *           installs it using `setMenuBar()`.
 *
 *           Settings required by `_MenuBar` are aggregated through @ref Draupnir::Settings::SettingsTraitsConcatenator and exposed
 *           through @ref FeatureWithSettingsBaseTemplate.
 *
 * @pre The target window must not already have a menu bar when the construction hook is invoked.
 * @note Ownership of the created menu bar is transferred to the target window through `setMenuBar()`. */

template<Draupnir::Ui::Components::MenuBarConcept _MenuBar>
class UseMenuBar : public FeatureBase
{
    using _Base = FeatureWithSettingsBaseTemplate<
     >;

public:
    using SettingsBundle = typename Draupnir::Settings::SettingsTraitsConcatenator<_MenuBar>::toSettingsBundle;

    /*! @brief Menu bar type created and installed by this feature. */
    using MenuBar = _MenuBar;

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        p_menuBar->template loadSettings<SettingsSource>(source);
    }

    /*! @brief Creates and installs the configured menu bar.
     *  @tparam Target Target main-window type.
     *  @param target Pointer to the target window. */
    template<class Target>
    void onConstruction(Target* target) {
        Q_ASSERT(target);
        p_menuBar = new MenuBar;
        target->setMenuBar(p_menuBar);
    }

private:
    MenuBar* p_menuBar = nullptr;
};

} // namespace Draupnir::Ui::Features

#endif // USEMENUBAR_H
