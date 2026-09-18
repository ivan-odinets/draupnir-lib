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

#ifndef FILESAVEENTRY_H
#define FILESAVEENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class FileSaveEntry draupnir/ui_bricks/menus/entries/file/FileSaveEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "File -> Save" menu action. Provides an action with standard icon, display name, and shortcut (Ctrl+S). */

class FileSaveEntry : public MenuEntryBaseTemplate<FileSaveEntry, QAction>
{
public:
    /*! @brief Creates a QAction for the "Save" file action.
     *  @param parent Optional parent QObject.
     *  @return Newly allocated QAction pointer. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{QIcon::fromTheme("document-save"), displayName(), parent};
        result->setShortcut(QObject::tr("Ctrl+S"));
        return result;
    }

    /*! @brief Returns the localized display name for the action.
     *  @return Localized QString ("Save"). */
    static QString displayName() { return QObject::tr("Save"); }
};

} // namespace Draupnir::Ui

#endif // FILESAVEENTRY_H
