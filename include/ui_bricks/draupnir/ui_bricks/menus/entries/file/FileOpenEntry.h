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

#ifndef FILEOPENENTRY_H
#define FILEOPENENTRY_H

#include "draupnir/ui_bricks/concepts/MenuEntryConcepts.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class FileOpenEntry draupnir/ui_bricks/menus/entries/file/FileOpenEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "File -> Open" menu action. Provides an action with standard icon, display name, and shortcut (Ctrl+O). */

class FileOpenEntry : public MenuEntryBaseTemplate<FileOpenEntry, QAction>
{
public:
    /*! @brief Creates a `QAction` for the "Open" file action.
     *  @param parent Optional parent `QObject`.
     *  @return Newly allocated `QAction` pointer. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{QIcon::fromTheme("document-open"), displayName(), parent};
        result->setShortcut(QObject::tr("Ctrl+O"));
        return result;
    }

    /*! @brief Returns the localized display name for the action.
     *  @return Localized QString ("Open"). */
    static QString displayName() { return QObject::tr("Open"); }
};

static_assert(MenuEntryConcept<FileOpenEntry>);

} // namespace Draupnir::Ui

#endif // FILEOPENENTRY_H
