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

#ifndef FILEDIALOGSCENARIO_H
#define FILEDIALOGSCENARIO_H

#include "draupnir-test/helpers/ui/scenarios/core/DialogScenarioBase.h"

#include <QFileDialog>
#include <QFileSystemModel>
#include <QTreeView>

/*! @class FileDialogScenario draupnir-test/helpers/ui/scenarios/FileDialogScenario.h
 *  @ingroup TestHelpers
 *  @brief UI scenario for interacting with QFileDialog.
 *
 *  @details FileDialogScenario provides fluent steps for selecting file-system entries in a `QFileDialog`. File selection is
 *           performed using the dialog's `QFileSystemModel` and item view to reproduce an actual visible selection in widget-based
 *           file dialogs. */

class FileDialogScenario : public DialogScenarioBase<FileDialogScenario, QFileDialog>
{
public:
    /*! @brief Appends a step that selects the specified file path.
     *  @param filePath File-system path to select.
     *  @return Reference to this scenario for fluent chaining.
     *  @details The step asks QFileDialog to select `filePath` and then explicitly selects the corresponding model index in the
     *           dialog's file view.
     *
     *           The step fails if the dialog's `QFileSystemModel` or `QTreeView` cannot be found, or if the requested path does not
     *           resolve to a valid model index. */
    FileDialogScenario& selectFilePath(QString filePath) {
        return this->then([filePath](QFileDialog* dialog) -> UiScenarioResult::StepResult {
            dialog->selectFile(filePath);
            auto* model = dialog->findChild<QFileSystemModel*>();
            if (!model)
                return std::unexpected<QString>("QFileSystemModel not found within QFileDialog.");

            auto* view = dialog->findChild<QTreeView*>();
            if (!view)
                return std::unexpected<QString>("QTreeView not found within QFileDialog.");

            const QModelIndex index = model->index(filePath);
            if (!index.isValid())
                return std::unexpected<QString>(QString("QModelIndex for filePath %1 is invalid").arg(filePath));

            view->setCurrentIndex(index);
            auto* selectionModel = view->selectionModel();
            if (!selectionModel)
                return std::unexpected<QString>("QItemSelectionModel not found within QFileDialog.");
            view->selectionModel()->select(index, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
            return std::expected<void, QString>{};
        });
    }
};

#endif // FILEDIALOGSCENARIO_H
