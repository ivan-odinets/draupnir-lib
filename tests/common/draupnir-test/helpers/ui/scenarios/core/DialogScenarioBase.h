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

#ifndef DIALOGSCENARIOBASE_H
#define DIALOGSCENARIOBASE_H

#include "draupnir-test/helpers/ui/scenarios/core/UiScenarioBase.h"

#include <QDialog>

/*! @class DialogScenarioBase draupnir-test/helpers/ui/scenarios/core/DialogScenarioBase.h
 *  @ingroup TestHelpers
 *  @brief Base class for UI scenarios operating on QDialog-derived widgets.
 *  @tparam Implementation Concrete dialog scenario type.
 *  @tparam Dialog QDialog-derived widget type operated on by the scenario.
 *
 *  @details DialogScenarioBase extends UiScenarioBase with common dialog interactions, such as accepting, rejecting, and verifying
 *           the window title.
 *
 *           The class uses CRTP and returns the concrete `Implementation` type from fluent methods, allowing derived dialog scenarios
 *           to freely combine common dialog steps with their own specialized interactions. */

template<class Implementation, std::derived_from<QDialog> Dialog>
class DialogScenarioBase : public UiScenarioBase<Implementation, Dialog>
{
protected:
    /*! @brief Safe pointer type used to reference the target dialog. */
    using _UiScenarioBase = UiScenarioBase<Implementation, Dialog>;

public:
    /*! @brief Safe pointer type used to reference the target dialog. */
    using DialogPointer = _UiScenarioBase::UiElementPointer;

    /*! @brief Callable representing a single dialog scenario step. */
    using Step = typename _UiScenarioBase::Step;

    Implementation& verifyTitle(const QString& expectedTitle) {
        this->then([expectedTitle](DialogPointer dialog) -> std::expected<void, QString> {
            const QString actualTitle = static_cast<QDialog*>(dialog)->windowTitle();
            if (actualTitle == expectedTitle) {
                return std::expected<void, QString>();
            } else {
                return std::unexpected<QString>{
                    QString("QDialog::windowTitle expected to be: %1, but it was: %2")
                    .arg(expectedTitle).arg(actualTitle)
                };
            }
        });
        return this->implRef();
    }

    /*! @brief Appends either an accept or reject step.
     *  @param arg If `true`, the dialog is accepted; otherwise it is rejected.
     *  @return Reference to the concrete scenario for fluent chaining. */
    Implementation& accept(bool arg) {
        return (arg) ?
            accept() :
            reject();
    }

    /*! @brief Appends a step that accepts the dialog.
     *  @return Reference to the concrete scenario for fluent chaining. */
    Implementation& accept() {
        this->then([](DialogPointer dialog){
            static_cast<QDialog*>(dialog)->accept();
            return std::expected<void, QString>{};
        });
        return this->implRef();
    }

    /*! @brief Appends a step that rejects the dialog.
     *  @return Reference to the concrete scenario for fluent chaining. */
    Implementation& reject() {
        this->then([](DialogPointer dialog){
            static_cast<QDialog*>(dialog)->reject();
            return std::expected<void, QString>();
        });
        return this->implRef();
    }

    Implementation& verifyDialogDeletion(int timeoutMs = 1000) {
        return this->then([timeoutMs](DialogPointer dialog) {
            return (QTest::qWaitFor([dialog](){ return dialog.isNull(); }, 1000)) ?
                std::expected<void, QString>() :
                std::unexpected<QString>(QString("Dialog was not deleted within timeout: %1 mS").arg(timeoutMs));
        });
    }
};

#endif // DIALOGSCENARIOBASE_H
