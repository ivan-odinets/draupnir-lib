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

#ifndef MESSAGEBOXSCENARIO_H
#define MESSAGEBOXSCENARIO_H

#include "draupnir-test/helpers/ui/scenarios/core/DialogScenarioBase.h"

#include <QMessageBox>

/*! @class MessageBoxScenario draupnir-test/helpers/ui/scenarios/MessageBoxScenario.h
 *  @ingroup TestHelpers
 *  @brief UI scenario for interacting with QMessageBox.
 *  @details MessageBoxScenario provides fluent steps for interacting with standard `QMessageBox` buttons. */

class MessageBoxScenario : public DialogScenarioBase<MessageBoxScenario, QMessageBox>
{
    using _DialogScenarioBase = DialogScenarioBase<MessageBoxScenario, QMessageBox>;

public:
    /*! @brief Safe pointer type used to reference the target message box. */
    using MessageBoxPointer = _DialogScenarioBase::DialogPointer;

    /*! @brief Appends a step that clicks a standard message box button.
     *  @param button Standard message box button to click.
     *  @return Reference to this scenario for fluent chaining.
     *  @details The step locates the button corresponding to `button` using `QMessageBox::button()` and clicks it.
     *
     *           The step fails if the requested standard button is not present in the message box. The button enum
     *           name is included in the resulting error message for easier test diagnostics. */
    MessageBoxScenario& clickStandartButton(QMessageBox::StandardButton button) {
        this->then([button](MessageBoxPointer messageBox) -> std::expected<void, QString> {
            QAbstractButton* buttonWidget = messageBox->button(button);
            if (!buttonWidget)
                return std::unexpected<QString>(QString("Button %1 not found").arg(button));

            buttonWidget->click();
            return std::expected<void, QString>();
        });
        return this->implRef();
    }

    MessageBoxScenario& verifyText(const QString& text) {
        this->then([text](MessageBoxPointer messageBox) -> std::expected<void, QString> {
            return (messageBox->text() == text) ?
                std::expected<void, QString>() :
                std::unexpected<QString>(
                    QString("Expected QMessageBox text: %1. Actual: %2").arg(text, messageBox->text())
                );
        });
        return this->implRef();
    }

    MessageBoxScenario& verifyIconPixmapImage(const QImage& expectedImage) {
        this->then([expectedImage](MessageBoxPointer messageBox) -> std::expected<void, QString> {
            return (messageBox->iconPixmap().toImage() == expectedImage) ?
                std::expected<void, QString>() :
                std::unexpected<QString>(QString("Unexpected value received for messageBox->iconPixmap().toImage()"));
        });
        return this->implRef();
    }
};

#endif // MESSAGEBOXSCENARIO_H
