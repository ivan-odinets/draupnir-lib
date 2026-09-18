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

#ifndef ABOUTQTENTRY_H
#define ABOUTQTENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class AboutQtEntry draupnir/ui_bricks/menus/help/AboutQtEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for the "About Qt" menu action. Provides a QAction with localized name (for the standard Qt about dialog). */

class AboutQtEntry : public MenuEntryBaseTemplate<AboutQtEntry, QAction>
{
public:
    /*! @brief Creates a QAction for the "About Qt" action.
     *  @param parent Optional parent object.
     *  @return Newly allocated QAction pointer. */
    static QAction* createElement(QWidget* parent = nullptr);

    /*! @brief Returns the localized display name ("About Qt"). */
    static QString displayName() { return QObject::tr("About Qt"); }

    void onTriggered();
};

} // namespace Draupnir::Ui

#endif // ABOUTQTENTRY_H
