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

#ifndef USECENTRALWIDGET_H
#define USECENTRALWIDGET_H

#include "draupnir/qt_settings_registry/utils/SettingsTraitsConcatenator.h"
#include "draupnir/ui_bricks/concepts/ComponentConcepts.h"
#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class UseCentralWidget draupnir/ui_bricks/features/main_window/UseCentralWidget.h
 *  @ingroup UiBricks
 *  @brief Main-window feature that creates and installs a predefined central widget.
 *  @tparam _Widget `QWidget`-based type used as the main window's central widget.
 *
 *  @details `UseCentralWidget` creates one default-constructed instance of `_Widget` during the target window construction lifecycle
 *           and installs it using `setCentralWidget()`.
 *
 *           Settings required by `_Widget` are exposed through @ref SettingsBundle and therefore participate in the settings aggregation
 *           of the featured window.
 *
 * @pre The target window must not already have a central widget when the construction hook is invoked.
 * @note Ownership of the created central widget is transferred to the target window through `setCentralWidget()`. */

template<Draupnir::Ui::Components::WidgetConcept _Widget>
class UseCentralWidget : public FeatureBase
{
public:
    /*! @brief Central widget type created and installed by this feature. */
    using Widget = _Widget;

    using SettingsBundle = typename Draupnir::Settings::SettingsTraitsConcatenator<_Widget>::toSettingsBundle;

    template<class SettingsSource>
    void loadSettings(SettingsSource* source) {
        p_widget->template loadSettings<SettingsSource>(source);
    }

    /*! @brief Creates and installs the configured central widget.
     *  @tparam Target Target main-window type.
     *  @param target Pointer to the target window. */
    template<class Target>
    void onConstruction(Target* target) {
        Q_ASSERT(target);
        p_widget = new Widget;
        target->setCentralWidget(p_widget);
    }

private:
    Widget* p_widget;
};

} // namespace Draupnir::Ui::Features

#endif // USECENTRALWIDGET_H
