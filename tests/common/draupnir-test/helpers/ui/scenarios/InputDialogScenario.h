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

#ifndef INPUTDIALOGSCENARIO_H
#define INPUTDIALOGSCENARIO_H

#include "draupnir-test/helpers/ui/scenarios/core/DialogScenarioBase.h"

#include <QInputDialog>

/*! @class InputDialogScenario draupnir-test/helpers/ui/scenarios/InputDialogScenario.h
 *  @ingroup TestHelpers
 *  @brief UI scenario for interacting with `QInputDialog`.
 *
 *  @details InputDialogScenario provides fluent steps for setting and verifying values displayed by `QInputDialog`. Supported
 *           value types are floating-point types, integral types, `QString`, and `std::string`. The corresponding `QInputDialog`
 *           value API is selected at compile time based on the provided value type. */

class InputDialogScenario : public DialogScenarioBase<InputDialogScenario, QInputDialog>
{
public:
    /*! @brief Appends a step that sets the value displayed by the dialog.
     *  @tparam Value Type of the value to set.
     *  @param newValue Value to display in the input dialog.
     *  @return Reference to this scenario for fluent chaining.
     *  @details Floating-point values are passed to `QInputDialog::setDoubleValue()`, integral values to `QInputDialog::setIntValue()`,
     *           and string values to `QInputDialog::setTextValue()`. */
    template<class Value>
    InputDialogScenario& setValue(const Value& newValue) {
        return this->then([newValue](QInputDialog* dialog) -> UiScenarioResult::StepResult {
            if constexpr (std::is_floating_point_v<Value>) {
                dialog->setDoubleValue(newValue);
            } else if constexpr (std::is_integral_v<Value>) {
                dialog->setIntValue(newValue);
            } else if constexpr (std::is_same_v<QString,Value>) {
                dialog->setTextValue(newValue);
            } else if constexpr (std::is_same_v<std::string,Value>) {
                dialog->setTextValue(QString::fromStdString(newValue));
            } else {
                static_assert(false);
            }
            return std::expected<void, QString>{};
        });
    }

    /*! @brief Appends a step verifying the value displayed by the dialog.
     *  @tparam Value Type of the expected value.
     *  @param value Expected value displayed by the input dialog.
     *  @return Reference to this scenario for fluent chaining.
     *  @details The step reads the value using the QInputDialog API corresponding to `Value` and fails if the displayed value differs
     *           from `value`.
     * @todo Feature: Improve handling of float and double values (rounding). */
    template<class Value>
    InputDialogScenario& verifyValueDisplayed(const Value& value) {
        return this->then([value](QInputDialog* dialog) -> UiScenarioResult::StepResult {
            static const QString errorMessageTemplate("Expecting displayed value: %1, but it is: %2");
            if constexpr (std::is_floating_point_v<Value>) {
                return dialog->doubleValue() == value ?
                    std::expected<void, QString>() :
                    std::unexpected<QString>(errorMessageTemplate.arg(value).arg(dialog->doubleValue()));
            } else if constexpr (std::is_integral_v<Value>) {
                return dialog->intValue() == value ?
                    std::expected<void, QString>() :
                    std::unexpected<QString>(errorMessageTemplate.arg(value).arg(dialog->intValue()));
            } else if constexpr (std::is_same_v<QString,Value>) {
                return dialog->textValue() == value ?
                    std::expected<void, QString>() :
                    std::unexpected<QString>(errorMessageTemplate.arg(value).arg(dialog->textValue()));
            } else if constexpr (std::is_same_v<std::string,Value>) {
                return dialog->textValue() == QString::fromStdString(value) ?
                    std::expected<void, QString>() :
                    std::unexpected<QString>(errorMessageTemplate.arg(QString::fromStdString(value)).arg(dialog->textValue()));
            } else {
                static_assert(false);
            }
        });
    }
};

#endif // INPUTDIALOGSCENARIO_H
