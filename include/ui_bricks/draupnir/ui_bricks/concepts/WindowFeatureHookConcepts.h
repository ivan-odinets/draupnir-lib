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

#ifndef WINDOWFEATUREHOOKCONCEPTS_H
#define WINDOWFEATUREHOOKCONCEPTS_H

#include <concepts>

class QCloseEvent;
class QEvent;

#include "draupnir/ui_bricks/features/FeatureBase.h"

namespace Draupnir::Ui::Features
{

/*! @concept HasOnConstructionHook draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a feature provides an `onConstruction()` lifecycle hook.
 *  @tparam Candidate Feature type to inspect.
 *  @tparam Target Target window type passed to the hook.
 *
 *  @details Satisfied when `Candidate` provides a templated `onConstruction<Target>(Target*)` method returning `void`. */

template<class Candidate, class Target>
concept HasOnConstructionHook = requires(Candidate& obj, Target* target) {
    { obj.template onConstruction<Target>(target) } -> std::same_as<void>;
};

/*! @concept HasOnDestructionHook draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a feature provides an `onDestruction()` lifecycle hook.
 *  @tparam Candidate Feature type to inspect.
 *  @tparam Target Target window type passed to the hook.
 *
 *  @details Satisfied when `Candidate` provides a templated `onDestruction<Target>(Target*)` method returning `void`. */

template<class Candidate, class Target>
concept HasOnDestructionHook = requires(Candidate& obj, Target* target) {
    { obj.template onDestruction<Target>(target) } -> std::same_as<void>;
};

/*! @concept HasOnSettingsLoadedHook draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a feature provides an `onSettingsLoaded()` lifecycle hook.
 *  @tparam Candidate Feature type to inspect.
 *  @tparam Target Target window type passed to the hook.
 *
 *  @details Satisfied when `Candidate` provides a templated `onSettingsLoaded<Target>(Target*)` method returning `void`. */

template<class Candidate, class Target>
concept HasOnSettingsLoadedHook = requires(Candidate& obj, Target* target) {
    { obj.template onSettingsLoaded<Target>(target) } -> std::same_as<void>;
};

/*! @concept HasOnCloseEventHook draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a feature can intercept close events.
 *  @tparam Candidate Feature type to inspect.
 *  @tparam Target Target window type passed to the hook.
 *
 *  @details Satisfied when `Candidate` provides an `onCloseEvent(Target*, QCloseEvent*)` method returning @ref FeatureBase::HookResult. */

template<class Candidate, class Target>
concept HasOnCloseEventHook = requires(Candidate& obj, Target* target, QCloseEvent* event) {
    { obj.onCloseEvent(target, event) } -> std::same_as<FeatureBase::HookResult>;
};

/*! @concept HasOnChangeEventHook draupnir/ui_bricks/concepts/WindowFeatureHookConcepts.h
 *  @ingroup UiBricks
 *  @brief Checks whether a feature can intercept generic window change events.
 *  @tparam Candidate Feature type to inspect.
 *  @tparam Target Target window type passed to the hook.
 *
 *  @details Satisfied when `Candidate` provides an `onChangeEvent(Target*, QEvent*)` method returning
 *           @ref FeatureBase::HookResult. */

template<class Candidate, class Target>
concept HasOnChangeEventHook = requires(Candidate& obj, Target* target, QEvent* event) {
    { obj.onChangeEvent(target, event) } -> std::same_as<FeatureBase::HookResult>;
};

} // namespace Draupnir::Ui::Features

#endif // WINDOWFEATUREHOOKCONCEPTS_H
