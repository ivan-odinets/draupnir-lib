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

#ifndef ABOUTDRAUPNIRLIBENTRY_H
#define ABOUTDRAUPNIRLIBENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

#include <QPointer>

class QMessageBox;

namespace Draupnir::Ui
{

/*! @class AboutDraupnirLibEntry draupnir/ui_bricks/menus/entries/help/AboutDraupnirLibEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for the "About DraupnirLib" menu action. Provides a QAction with localized name. */

class AboutDraupnirLibEntry : public MenuEntryBaseTemplate<AboutDraupnirLibEntry , QAction>
{
public:
    /*! @brief Creates a QAction for the "About DraupnirLib" action.
     *  @param parent Optional parent object.
     *  @return Newly allocated QAction pointer. */
    static QAction* createElement(QWidget* parent = nullptr);

    /*! @brief Returns the localized display name ("About Qt"). */
    static QString displayName() { return QObject::tr("About DraupnirLib"); }

    void onTriggered();

private:
    QPointer<QMessageBox> p_msgBox;
};

} // namespace Draupnir::Ui

#endif // ABOUTDRAUPNIRLIBENTRY_H
