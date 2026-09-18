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

#ifndef ANIMATEDMINIMIZABLETOTRAYTEMPLATE_H
#define ANIMATEDMINIMIZABLETOTRAYTEMPLATE_H

#include <QEvent>

#include "draupnir/ui_bricks/animations/AnimationBuilder.h"
#include "draupnir/ui_bricks/features/windows/MinimizableToTrayBaseTemplate.h"

namespace Draupnir::Ui::Features
{

/*! @class AnimatedMinimizableToTray draupnir/ui_bricks/traits/features/AnimatedMinimizableToTray.h
 *  @ingroup UiBricks
 *  @brief This is a class. */

template<class _Animation, Draupnir::Settings::SettingTraitConcept MinimizableToTraySetting>
class AnimatedMinimizableToTrayTemplate :
    public MinimizableToTrayBaseTemplate<
        AnimatedMinimizableToTrayTemplate<_Animation, MinimizableToTraySetting>,
        MinimizableToTraySetting
    >
{
public:
    template<class Target>
    void minimizeTarget(Target* target) {
        Draupnir::Ui::AnimationBuilder::begin()
            .createAnimation<_Animation,true>(target)
            .onStarted([target](){ target->hide(); })
            .start();
    }
};

}; // namespace Draiupnir::Ui::MainWindow

#endif // ANIMATEDMINIMIZABLETOTRAYTEMPLATE_H
