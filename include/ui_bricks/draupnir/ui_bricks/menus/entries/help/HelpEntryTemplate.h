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

#ifndef HELPENTRYTEMPLATE_H
#define HELPENTRYTEMPLATE_H

#include <QApplication>
#include <QPointer>
#include <QDialog>

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @brief Checks whether candidate provides static `createHelpDialog()` returning a QDialog pointer. */
template<class Candidate>
concept HasCreateHelpDialog = requires {
    { Candidate::createHelpDialog() } -> std::convertible_to<QDialog*>;
};

/*! @class HelpEntryTemplate draupnir/ui_bricks/menus/entries/help/HelpEntryTemplate.h
 *  @ingroup UiBricks
 *  @brief Trait for the "Help" menu action (application help). Provides a QAction with the main application icon and
 *         localized name.
 * @todo Compilation optimization: Get rid of heavy QApplication include and move it to cpp file. */

template<HasCreateHelpDialog HelpSource>
class HelpEntryTemplate : public MenuEntryBaseTemplate<HelpEntryTemplate<HelpSource>, QAction>
{
public:
    /*! @brief Creates a QAction for the "About" action, with app icon.
     *  @param parent Optional parent object.
     *  @return Newly allocated QAction pointer. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{displayName(), parent};
        return result;
    }

    /*! @brief Returns the localized display name ("Help"). */
    static QString displayName() { return QObject::tr("Help"); }

    /*! @brief Slot called when the help menu entry is triggered. Shows the dialog provided by HelpContext::createHelpDialog().
     *         If the dialog has already been created, it will be shown again. Uses QPointer to ensure safe dialog management.
     * @todo Question: Who is responsible for dialog configuration? (Title, icon, etc). This method or the HelpContext? */
    void onTriggered() {
        if (p_helpDialog) {
            p_helpDialog->show();
            return;
        }

        p_helpDialog = HelpSource::createHelpDialog();
        p_helpDialog->setParent(qApp->activeWindow());
        p_helpDialog->setAttribute(Qt::WA_DeleteOnClose);
        p_helpDialog->show();
    }

private:
    QPointer<QDialog> p_helpDialog;
};

} // namespace Draupnir::Ui

#endif // HELPENTRYTEMPLATE_H
