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

#ifndef RECENTFILESENTRY_H
#define RECENTFILESENTRY_H

#include "draupnir/ui_bricks/concepts/MenuEntryConcepts.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"
#include "draupnir/ui_bricks/menus/components/RecentFilesMenu.h"

namespace Draupnir::Ui
{

/*! @typedef RecentFileEntry draupnir/ui_bricks/menus/entries/file/RecentFileEntry.h
 *  @ingroup UiBricks
 *  @brief Trait type for the "Recent Files" submenu entry, using a custom menu class. */

class RecentFilesEntry : public MenuEntryBaseTemplate<RecentFilesEntry, RecentFilesMenu>
{
public:
    static RecentFilesMenu* createElement(QWidget* parent = nullptr) {
        return new RecentFilesMenu{displayName(), parent};
    }

    static QString displayName() {
        return QObject::tr("Recent");
    }

};

static_assert(MenuEntryConcept<RecentFilesEntry>);

} // namespace Draupnir::Ui

#endif // RECENTFILESENTRY_H
