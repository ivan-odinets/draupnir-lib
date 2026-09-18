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

#ifndef MESSAGEDISPLAYDIALOGSCENARIO_H
#define MESSAGEDISPLAYDIALOGSCENARIO_H

#include "draupnir-test/helpers/ui/scenarios/core/DialogScenarioBase.h"

#include "draupnir/logging/ui/widgets/MessageDisplayWidget.h"
#include "draupnir/logging/ui/windows/MessageDisplayDialog.h"

class MessageDisplayDialogScenario :
    public DialogScenarioBase<MessageDisplayDialogScenario, Draupnir::Logging::MessageDisplayDialog>
{
    using _DialogScenarioBase = DialogScenarioBase<MessageDisplayDialogScenario, Draupnir::Logging::MessageDisplayDialog>;

public:
    /*! @brief Safe pointer type used to reference the target dialog. */
    using MessageDisplayDialogPointer = _DialogScenarioBase::DialogPointer;

    MessageDisplayDialogScenario& verifyMessagesDisplayed(const Draupnir::Logging::MessageList& expectedMessages) {
        this->then([expectedMessages](MessageDisplayDialogPointer dialog) -> std::expected<void, QString> {
            const auto childWidgets = dialog->findChildren<Draupnir::Logging::MessageDisplayWidget*>();
            if (childWidgets.size() != expectedMessages.count())
                return std::unexpected{QString("MessageDisplayDialog is expected to show %1 messages. Found: %2 nested widgets.")
                    .arg(expectedMessages.count()).arg(childWidgets.size())};

            Draupnir::Logging::MessageList displayedMessages;
            // Lets check that all messages, from the dialog are expected
            for (int i = 0; i < childWidgets.size(); i++) {
                auto current = childWidgets.at(i)->message();
                if (!expectedMessages.contains(childWidgets.at(i)->message())) {
                    return std::unexpected{QString{"Message (brief=%1; what=%2; dateTime=%3) is expected to be displayed, but it is not."}
                        .arg(current->brief()).arg(current->what()).arg(current->dateTime().toString())};
                }
                displayedMessages.append(std::move(current));
            }

            // Lets check that all messages expected displayed
            for (int i = 0; i < expectedMessages.count(); i++) {
                const auto& current = expectedMessages.at(i);
                if (!displayedMessages.contains(current)) {
                    return std::unexpected{QString{"Message (brief=%1; what=%2; dateTime=%3) is displayed, but it is not expected to be displayed."}
                        .arg(current->brief()).arg(current->what()).arg(current->dateTime().toString())};
                }
            }

            return std::expected<void, QString>{};
        });
         return this->implRef();
    }
};

#endif // MESSAGEDISPLAYDIALOGSCENARIO_H
