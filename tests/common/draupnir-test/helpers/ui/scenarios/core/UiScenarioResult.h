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

#ifndef UISCENARIORESULT_H
#define UISCENARIORESULT_H

#include <expected>

#include <QString>
#include <QSharedPointer>

/*! @class UiScenarioResult draupnir-test/helpers/ui/scenarios/core/UiScenarioResult.h
 *  @ingroup TestHelpers
 *  @brief Represents the asynchronously updated result of a UI test scenario.
 *
 *  @details UiScenarioResult is a shared result handle returned when a UI scenario is scheduled. Copies of the object refer to
 *           the same internal state, allowing the scenario executor to update the result while the test observes it.
 *
 *           A scenario is initially unfinished and becomes finished either with success or with an error reported by one of its
 *           steps.
 * @todo Feature: Call qFatal / abort / some failure when trying to set error / set success multiple times.
 * @todo Question: Do we need multithreading support here? */

class UiScenarioResult
{
public:
    /*! @brief Result type returned by an individual scenario step. */
    using StepResult = std::expected<void, QString>;

    /*! @brief Shared execution state of the scenario. */
    struct State {
        bool finished{false};
        StepResult result{};
    };

    /*! @brief Creates a new unfinished scenario result. */
    UiScenarioResult();

    /*! @brief Returns whether the scenario has finished executing. */
    bool finished() const;

    /*! @brief Waits until the scenario finishes or the timeout expires.
     *  @param timeoutMs Maximum waiting time in milliseconds.
     *  @return `true` if the scenario finished, otherwise `false`. */
    bool waitForFinished(int timeoutMs = 1000) const;

    /*! @brief Returns whether the scenario finished successfully. Returns `false` both for unfinished scenarios and failed
     *         scenarios. */
    bool success() const;

    /*! @brief Returns the scenario error message. Returns an empty string if the scenario has not finished or finished
     *         successfully. */
    QString error() const;

protected:
    friend class UiScenarioHelper;

    template<class, std::derived_from<QWidget>>
    friend class UiScenarioBase;

    /*! @brief Marks the scenario as successfully finished. */
    void setSuccess();

    /*! @brief Marks the scenario as failed and stores its error message. */
    void setError(QString error);

private:
    QSharedPointer<State> m_state;
};

#endif // UISCENARIORESULT_H
