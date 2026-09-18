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

#include "draupnir/ui_bricks/menus/entries/help/AboutDraupnirLibEntry.h"

#include <QApplication>
#include <QMessageBox>

#include "draupnir/utils/ResourceHelper.h"

namespace Draupnir::Ui
{

QAction* AboutDraupnirLibEntry::createElement(QWidget* parent)
{
    QAction* result = new QAction{displayName(), parent};
    result->setIcon(Resources::ResourceHelper::get().draupnirIcon());
    return result;
}

void AboutDraupnirLibEntry::onTriggered()
{
    if (!p_msgBox.isNull()) {
        p_msgBox->raise();
        p_msgBox->activateWindow();
        p_msgBox->showNormal();
        return;
    }

    p_msgBox = new QMessageBox;

    p_msgBox->setWindowModality(   Qt::NonModal);
    p_msgBox->setAttribute(        Qt::WA_DeleteOnClose);

    p_msgBox->setWindowTitle( QObject::tr("About draupnir-lib - ").append(qApp->applicationName()));
    p_msgBox->setIconPixmap(  Resources::ResourceHelper::get().draupnirIcon().pixmap(128,128));
    p_msgBox->setWindowIcon(  qApp->windowIcon());
    p_msgBox->setSizePolicy(  QSizePolicy::Expanding,QSizePolicy::Minimum);
    p_msgBox->setTextFormat(  Qt::RichText);
    p_msgBox->setText(        Resources::ResourceHelper::get().aboutDraupnirLibText());

    p_msgBox->show();
}

} // namespace Draupnir::Ui
