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

#ifndef MINIMIZABLETOTRAYBASE_H
#define MINIMIZABLETOTRAYBASE_H

#include <QEvent>

#include "draupnir/qt_settings_registry/core/SettingsBundleTemplate.h"
#include "draupnir/ui_bricks/features/FeatureWithSettingsBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class MinimizableToTrayBaseTemplate
 *  @brief This is a class.
 * @todo Documentation: Write documentation for this class. */

template<class Implementation, Draupnir::Settings::SettingTraitConcept MinimizableToTraySetting>
class MinimizableToTrayBaseTemplate :
    public FeatureWithSettingsBaseTemplate<
        Draupnir::Settings::SettingsBundleTemplate<MinimizableToTraySetting>
    >
{
public:
    void setMinimizeToTray(bool state) {
        this->template set<MinimizableToTraySetting>(state);
    }

    [[nodiscard]] bool minimizeToTray() {
        return this-> template get<MinimizableToTraySetting>();
    }

    template<class Target>
    [[nodiscard]] FeatureBase::HookResult onChangeEvent(Target* target, QEvent* event) {
        if (event->type() != QEvent::WindowStateChange)
            return FeatureBase::Continue;

        if ( target->isMinimized() && this-> template get<MinimizableToTraySetting>() ) {
            target->setWindowState(target->windowState() & ~Qt::WindowMinimized);
            static_cast<Implementation*>(this)->template minimizeTarget<Target>(target);
            event->ignore();
            return FeatureBase::Intercepted;
        }

        return FeatureBase::Continue;
    }
};

} // namespace Draupnir::Ui::MainWindow

#endif // MINIMIZABLETOTRAYBASE_H
