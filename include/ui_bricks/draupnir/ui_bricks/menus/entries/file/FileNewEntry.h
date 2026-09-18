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

#ifndef FILENEWENTRY_H
#define FILENEWENTRY_H

#include "draupnir/ui_bricks/concepts/MenuEntryConcepts.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class FileNewEntry draupnir/ui_bricks/menus/entries/file/FileNewEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "File -> New" menu action. Provides an action with standard icon, display name, and shortcut (Ctrl+N). */

class FileNewEntry : public MenuEntryBaseTemplate<FileNewEntry, QAction>
{
public:
    /*! @brief Creates a `QAction` for the "New" file action.
     *  @param parent Optional parent `QObject`.
     *  @return Newly allocated `QAction` pointer. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{QIcon::fromTheme("document-new"), displayName(), parent};
        result->setShortcut(QKeySequence{"Ctrl+N"});
        return result;
    }

    /*! @brief Returns the localized display name for the action.
     *  @return Localized QString ("New"). */
    static QString displayName() { return QObject::tr("New"); }
};

static_assert(MenuEntryConcept<FileNewEntry>);

} // namespace Draupnir::Ui

#endif // FILENEWENTRY_H
