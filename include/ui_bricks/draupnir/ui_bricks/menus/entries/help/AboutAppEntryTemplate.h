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

#ifndef ABOUTAPPENTRYTEMPLATE_H
#define ABOUTAPPENTRYTEMPLATE_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

#include <QApplication>
#include <QMessageBox>
#include <QPointer>

namespace Draupnir::Ui
{

/*! @brief Checks whether candidate provides static `aboutAppText()` returning QString-compatible text. */
template<class Candidate>
concept HasAboutAppText = requires {
    { Candidate::aboutAppText() } -> std::convertible_to<QString>;
};

/*! @class AboutAppEntryTemplate draupnir/ui_bricks/menu_entries/help_menu/AboutAppEntryTemplate.h
 *  @ingroup UiBricks
 *  @brief Trait for the "About" menu action (application about box). Provides a QAction with the main application icon and
 *         localized name.
 * @todo Feature: Allow HelpSource to provide fully-configured dialog.
 * @todo Feature: Allow obtaining of application infostring from QApplication properties.
 * @todo Compilation optimization: Get rid of heavy QApplication include and move it to cpp file. */

template<HasAboutAppText HelpSource>
class AboutAppEntryTemplate : public MenuEntryBaseTemplate<AboutAppEntryTemplate<HelpSource>, QAction>
{
public:
    /*! @brief Creates a QAction for the "About" action, with app icon.
     *  @param parent Optional parent object.
     *  @return Newly allocated QAction pointer.
     * @note Uses the application's window icon as the action icon. Should only be called after QApplication is created. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{qApp->windowIcon(), displayName(), parent};
        return result;
    }

    /*! @brief Returns the localized display name ("About"). */
    static QString displayName() { return QObject::tr("About"); }

    /*! @brief Slot called when the "About" menu entry is triggered. Shows a QMessageBox with application info. The message text
     *         is taken from HelpContext::aboutAppText(). The dialog uses rich text formatting and adapts its size for readability. */
    void onTriggered() {
        if (p_dialog) {
            p_dialog->raise();
            p_dialog->activateWindow();
            p_dialog->showNormal();
            return;
        }

        QMessageBox* msgBox = new QMessageBox;
        msgBox->setWindowModality(Qt::NonModal);
        msgBox->setAttribute(Qt::WA_DeleteOnClose);

        msgBox->setWindowTitle(    QObject::tr("About %1").arg(qApp->applicationName()));
        msgBox->setIconPixmap(     qApp->windowIcon().pixmap(128,128));
        msgBox->setWindowIcon(     qApp->windowIcon());
        msgBox->setSizePolicy(     QSizePolicy::Expanding,QSizePolicy::Minimum);
        msgBox->setTextFormat(     Qt::RichText);
        msgBox->setText(           HelpSource::aboutAppText());

        p_dialog = msgBox;
        p_dialog->show();
    }

private:
    QPointer<QDialog> p_dialog;
};

}

#endif // ABOUTAPPENTRYTEMPLATE_H
