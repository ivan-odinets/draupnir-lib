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

#include "draupnir-test/helpers/ui/scenarios/core/UiScenarioResult.h"

#include <QTest>

UiScenarioResult::UiScenarioResult() :
    m_state{QSharedPointer<State>::create()}
{}

bool UiScenarioResult::finished() const
{
    return m_state->finished;
}

bool UiScenarioResult::waitForFinished(int timeoutMs) const
{
    return QTest::qWaitFor([this](){
        return this->finished();
    }, timeoutMs);
}

bool UiScenarioResult::success() const
{
    return m_state->finished && m_state->result.has_value();
}

QString UiScenarioResult::error() const {
    return (!m_state->finished || m_state->result.has_value()) ?
        QString{} : m_state->result.error();
}

void UiScenarioResult::setSuccess()
{
    m_state->result = {};
    m_state->finished = true;
}

void UiScenarioResult::setError(QString error)
{
    m_state->result = std::unexpected{std::move(error)};
    m_state->finished = true;
}
