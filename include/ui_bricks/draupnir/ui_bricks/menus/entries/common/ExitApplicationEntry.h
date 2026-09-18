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

#ifndef EXITAPPLICATIONENTRY_H
#define EXITAPPLICATIONENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class ExitApplicationEntry draupnir/ui_bricks/menus/entries/common/FileMenuEntries.h
 *  @ingroup UiBricks
 *  @brief Entry for "Exit" menu action, which commonly is used as "File" -> "Exit" action. */

class ExitApplicationEntry : public MenuEntryBaseTemplate<ExitApplicationEntry, QAction>
{
public:
    /*! @brief Creates a QAction for the "Exit" file action.
     *  @param parent Optional parent QObject.
     *  @return Newly allocated QAction pointer. */
    static QAction* createElement(QWidget* parent = nullptr) {
        return new QAction{QIcon::fromTheme("application-exit"), displayName(), parent};
    }

    /*! @brief Returns the localized display name for the action.
     *  @return Localized QString ("Exit"). */
    static QString displayName() { return QObject::tr("Exit"); }

    /*! @brief Calls `QCoreApplication::quit` method when invoked.
     * @todo Feature: This needs to be verified to work, when dealing with "hooking" of the app closure in case of the unsaved
     *       files. */
    void onTriggered();
};

} // namespace Draupnir::Ui

#endif // EXITAPPLICATIONENTRY_H
