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

#ifndef MAINWINDOWTEMPLATE_H
#define MAINWINDOWTEMPLATE_H

#include <QMainWindow>

#include "draupnir/ui_bricks/windows/FeaturedWindowTemplate.h"

#include "draupnir/ui_bricks/features/main_window/UseCentralWidget.h"
#include "draupnir/ui_bricks/features/main_window/UseMenuBar.h"

namespace Draupnir::Ui
{

/*! @class MainWindowTemplate draupnir/ui_bricks/ui/windows/MainWindowTemplate.h
 *  @ingroup UiBricks
 *  @brief This is a class.
 *
 * @todo Feature: Allow custom animations for other events, like window closure, window appearing, etc. */

template<class... Features>
class MainWindowTemplate :
    public FeaturedWindowTemplate<QMainWindow,Features...>
{
    using _Base = FeaturedWindowTemplate<QMainWindow,Features...>;

public:
    explicit MainWindowTemplate(QWidget* parent = nullptr) :
        FeaturedWindowTemplate<QMainWindow, Features...>{parent}
    {}

    ~MainWindowTemplate() override {};

    auto* customMenuBar() requires(draupnir::utils::is_template_instantiation_present_v<Draupnir::Ui::Features::UseMenuBar, Features...>) {
        using _MenuBarFeature = typename _Base::template getFeatureTemplateInstantiation<Draupnir::Ui::Features::UseMenuBar>;
        return static_cast<_MenuBarFeature::MenuBar*>(static_cast<QMainWindow*>(this)->menuBar());
    }

    auto* customCentralWidget() requires(draupnir::utils::is_template_instantiation_present_v<Draupnir::Ui::Features::UseCentralWidget, Features...>) {
        using _CentralWidgetFeature = typename _Base::template getFeatureTemplateInstantiation<Draupnir::Ui::Features::UseCentralWidget>;
        return static_cast<_CentralWidgetFeature::Widget*>(static_cast<QMainWindow*>(this)->centralWidget());
    }
};

}; // namespace Draupnir::Ui

#endif // MAINWINDOWTEMPLATE_H
