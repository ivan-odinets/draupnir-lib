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

#ifndef UISCENARIOBASE_H
#define UISCENARIOBASE_H

#include "draupnir-test/helpers/ui/scenarios/core/UiScenarioHelper.h"

/*! @class UiScenarioBase draupnir-test/helpers/ui/scenarios/core/UiScenarioBase.h
 *  @ingroup TestHelpers
 *  @brief Base class for fluent UI interaction scenarios.
 *  @tparam Implementation Concrete scenario type derived from this class.
 *  @tparam UiElement QWidget-derived type operated on by the scenario.
 *
 *  @details UiScenarioBase stores an ordered sequence of interaction steps for a particular UI element type and provides common
 *           scenario construction and scheduling logic.
 *
 *           The class uses CRTP: `Implementation` specifies the concrete scenario type returned by fluent methods, while `UiElement`
 *           specifies the Qt widget type the scenario operates on.
 *
 *           When scheduled, all registered steps are executed in order against the same UI element. Execution stops on the first
 *           failed step and the widget is closed to prevent a blocking UI operation from hanging the test. */

template<class Implementation, std::derived_from<QWidget> UiElement>
class UiScenarioBase
{
public:
    /*! @brief Safe pointer type used to reference the target UI element. */
    using UiElementPointer = QPointer<UiElement>;

    /*! @brief Callable representing a single scenario interaction step. */
    using Step = std::function<UiScenarioResult::StepResult(UiElementPointer)>;

    /*! @brief Creates a new empty concrete scenario. */
    static Implementation start() { return Implementation{}; }

    /*! @brief Appends an interaction step to the scenario.
     *  @param step Interaction step to append.
     *  @return Reference to the concrete scenario for fluent chaining.
     *  @details Steps are executed in the same order in which they are added. */
    Implementation& then(Step step) {
        m_steps.append(step);
        return implRef();
    };

    /*! @brief Schedules execution of the scenario.
     *  @return Shared result handle for the scheduled scenario.
     *  @details The target UI element is located asynchronously and all registered steps are executed sequentially against it.
     *           On the first failed step, execution stops and the target widget is closed. */
    UiScenarioResult schedule() {
        return UiScenarioHelper::scheduleForActiveTopLevelWidget<UiElement>(
            [steps = m_steps](UiElementPointer widget) -> std::expected<void, QString> {
                if (widget == nullptr) {
                    return std::unexpected<QString>(QString("Can not find active modal widget with class: %1")
                        .arg(QWidget::staticMetaObject.className()));
                }

                for (const Step& step : steps) {
                    auto stepResult = step(widget);
                    if (!stepResult) {
                        widget->close();
                        return stepResult;
                    }
                }

                return std::expected<void, QString>{};
            }
        );
    }

protected:
    /*! @brief Returns this object as the concrete CRTP implementation type. */
    Implementation& implRef() { return *static_cast<Implementation*>(this); }

private:
    QList<Step> m_steps;
};

#endif // UISCENARIOBASE_H
