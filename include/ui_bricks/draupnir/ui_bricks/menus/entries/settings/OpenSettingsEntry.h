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

#ifndef OPENSETTINGSENTRY_H
#define OPENSETTINGSENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class OpenSettingsEntry draupnir/ui_bricks/menus/entries/settings/OpenSettingsEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for "Open Settings" action. Provides a non-checkable action for opening the settings dialog or window. */

class OpenSettingsEntry
{
public:
    using Type = QAction;

    /*! @brief Creates a QAction for "Open Settings".
     *  @param parent Optional parent object.
     *  @return Pointer to the created QAction. */
    static QAction* createElement(QWidget* parent = nullptr) {
        return new QAction{displayName(), parent};
    }

    /*! @brief Returns the localized display name.
     *  @return QString ("Open Settings"). */
    static QString displayName() { return QObject::tr("Open Settings"); }
};

} // namespace Draupnir::Ui

#endif // OPENSETTINGSENTRY_H
