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

#ifndef SEPARATORENTRY_H
#define SEPARATORENTRY_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class SeparatorEntry draupnir/ui_bricks/menus/entries/decoration/SeparatorEntry.h
 *  @ingroup UiBricks
 *  @brief Trait for the separator menu entry. Provides a `QAction` marked as a separator. */

class SeparatorEntry : public MenuEntryBaseTemplate<SeparatorEntry, QAction>
{
public:
    /*! @brief Creates a separator `QAction`.
     *  @param parent Optional parent object.
     *  @return Newly created `QAction` pointer with separator property set. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{parent};
        result->setSeparator(true);
        return result;
    }
};

static_assert(Draupnir::Ui::MenuEntryConcept<SeparatorEntry>);

} // namespace Draupnir::Ui

#endif // SEPARATORENTRY_H
