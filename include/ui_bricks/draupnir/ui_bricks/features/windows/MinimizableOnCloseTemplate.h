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

#ifndef MINIMIZABLEONCLOSETEMPLATE_H
#define MINIMIZABLEONCLOSETEMPLATE_H

#include <QCloseEvent>
#include <QDebug>

#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class MinimizableOnCloseTemplate draupnir/ui_bricks/features/window/MinimizableOnClose.h
 *  @ingroup UiBricks
 *  @brief Window feature that minimizes the target instead of allowing it to close.
 *  @tparam MinimizableOnCloseSetting Setting trait controlling whether close requests should be intercepted and converted into window
 *          minimization.
 *
 *  @details `MinimizableOnCloseTemplate` intercepts close events when the configured setting is enabled. Instead of allowing the target
 *           window to close normally, the feature minimizes the window, ignores the corresponding `QCloseEvent`, and reports the hook
 *           as intercepted.
 *
 *           The current setting value can be queried and modified through @ref minimizeOnClose and @ref setMinimizeOnClose. */

template<Draupnir::Settings::SettingTraitConcept MinimizableOnCloseSetting>
class MinimizableOnCloseTemplate :
    public FeatureWithSettingsBaseTemplate<
        Draupnir::Settings::SettingsBundleTemplate<MinimizableOnCloseSetting>
    >
{
public:
    /*! @brief Handles a close event according to the configured minimize-on-close setting.
     *  @tparam Target Target window type.
     *  @param target Pointer to the target window.
     *  @param event Close event being processed.
     *  @return @ref FeatureBase::Intercepted if the close request was converted into minimization; otherwise @ref FeatureBase::Continue. */
    template<class Target>
    [[nodiscard]] FeatureBase::HookResult onCloseEvent(Target* target, QCloseEvent* event) {
        if (this->template get<MinimizableOnCloseSetting>()) {
            target->setWindowState(Qt::WindowMinimized);
            event->ignore();
            return FeatureBase::Intercepted;
        }

        return FeatureBase::Continue;
    }

    /*! @brief Enables or disables minimization when the target window receives a close request.
     *  @param state `true` to minimize instead of closing; `false` to allow normal close processing. */
    void setMinimizeOnClose(bool state) {
        this->template set<MinimizableOnCloseSetting>(state);
    }

    /*! @brief Returns whether close requests are currently converted into window minimization.
     *  @return `true` if minimize-on-close behaviour is enabled; otherwise `false`. */
    [[nodiscard]] bool minimizeOnClose() {
        return this->template get<MinimizableOnCloseSetting>();
    }
};

} // Draupnir::Ui::Features

#endif // MINIMIZABLEONCLOSETEMPLATE_H
