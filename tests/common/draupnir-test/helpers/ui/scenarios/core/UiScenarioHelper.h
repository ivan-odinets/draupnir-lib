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

#ifndef UISCENARIOHELPER_H
#define UISCENARIOHELPER_H

#include <QTimer>

#include "draupnir-test/helpers/ui/UiTestHelper.h"
#include "draupnir-test/helpers/ui/scenarios/core/UiScenarioResult.h"

/*! @class UiScenarioHelper draupnir-test/helpers/ui/scenarios/core/UiScenarioHelper.h
 *  @ingroup TestHelpers
 *  @brief Provides helpers for scheduling UI scenario execution.
 *
 *  @details UiScenarioHelper schedules a task to be executed after a short delay against a matching Qt widget. The task result is
 *           propagated through @ref UiScenarioResult, allowing the caller to observe asynchronous completion and possible errors.
 *
 *           The helper is intended to drive widgets created by blocking or modal UI calls while their nested event loop is running. */

class UiScenarioHelper
{
public:
    /*! @brief Schedules a task for the active modal widget of the requested type.
     *  @tparam Widget Expected widget type.
     *  @tparam Task Callable accepting `Widget*` and returning UiScenarioResult::StepResult.
     *  @param task Task to execute for the widget.
     *  @param delay Delay before attempting execution, in milliseconds.
     *  @return Shared result handle for the scheduled operation.
     *  @details After `delay` milliseconds, attempts to find the active modal widget matching `Widget` and invokes `task` for it. The
     *           returned @ref UiScenarioResult is completed with the task result, or with an error if no matching widget is found. */
    template<class Widget, class Task>
    static UiScenarioResult scheduleForActiveModalWidget(Task&& task, int delay = 200) {
        UiScenarioResult result{};
        QTimer::singleShot(delay, [task = std::forward<Task>(task), result]() mutable {
            auto* widget = UiTestHelper::findActiveModalWidget<Widget>();
            if (!widget) {
                result.setError("");
                return result;
            }

            auto taskResult = task(widget);
            if (taskResult)
                result.setSuccess();
            else
                result.setError(taskResult.error());
        });
        return result;
    };

    /*! @brief Schedules a task for the matching top-level widget.
     *  @tparam Widget Expected widget type.
     *  @tparam Task Callable accepting `Widget*` and returning @ref UiScenarioResult::StepResult.
     *  @param task Task to execute for the widget.
     *  @param delay Delay before attempting execution, in milliseconds.
     *  @return Shared result handle for the scheduled operation.
     *  @details After `delay` milliseconds, searches for top-level widgets matching `Widget`. Execution proceeds only if exactly
     *           one matching widget is found.
     *
     *           The returned @ref UiScenarioResult is completed with the task result, or with an error if the number of matching
     *           widgets is not exactly one. */
    template<class Widget, class Task>
    static UiScenarioResult scheduleForActiveTopLevelWidget(Task&& task, int delay = 200) {
        UiScenarioResult result{};
        QTimer::singleShot(delay, [task = std::forward<Task>(task), result]() mutable {
            auto widgets = UiTestHelper::findTopLevelWidgets<Widget>();
            if (widgets.count() != 1) {
                result.setError(
                    QString("Expected 1 widget, found %1").arg(widgets.count())
                );
                return;
            }

            auto taskResult = task(widgets.first());
            if (taskResult)
                result.setSuccess();
            else
                result.setError(taskResult.error());
        });
        return result;
    };
};

#endif // UISCENARIOHELPER_H
