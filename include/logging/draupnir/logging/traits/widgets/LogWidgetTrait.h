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

#ifndef LOGWIDGETTRAIT_H
#define LOGWIDGETTRAIT_H

#include "draupnir/ui_bricks/concepts/UiEntryConcepts.h"
#include "draupnir/logging/ui/widgets/LogWidget.h"

namespace Draupnir::Logging
{

class LogWidgetEntry
{
public:
    using ElementType = Draupnir::Logging::LogWidget;

    static Draupnir::Logging::LogWidget* createElement() {
        Q_ASSERT(p_model);
        LogWidget* result = new LogWidget;
        result->setMessageListModel(p_model);
        return result;
    }

    static QString displayName() { return QObject::tr("Log"); }

private:
    template<class,class,class>
    friend class MessageSystemTemplate;

    static inline MessageListModel* p_model = nullptr;
};

static_assert(Draupnir::Ui::UiEntryConcept<LogWidgetEntry>);

} // namespace Draupnir::Logging

#endif // LOGWIDGETTRAIT_H
