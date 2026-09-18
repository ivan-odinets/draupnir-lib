/*
 **********************************************************************************************************************
 *
 * draupnir-lib
 * Copyright (C) 2025-2026 Ivan Odinets <i_odinets@protonmail.com>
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

#ifndef HELPSUBMENUENTRYTEMPLATE_H
#define HELPSUBMENUENTRYTEMPLATE_H

#include "draupnir/ui_bricks/menus/components/HelpMenuTemplate.h"
#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class HelpSubmenuEntryTemplate draupnir/ui_bricks/menus/entries/submenus/HelpSubmenuEntryTemplate.h
 *  @ingroup UiBricks
 *  @brief This is a class
 * @todo Documentation; Write reasonable documentation for this class. */

template<Draupnir::Ui::MenuEntryConcept... Entries>
class HelpSubmenuEntryTemplate :
    public MenuEntryBaseTemplate<
        HelpSubmenuEntryTemplate<Entries...>,
        HelpMenuTemplate<Entries...>
    >
{
public:
    static HelpMenuTemplate<Entries...>* createElement(QWidget* parent = nullptr) {
        return new HelpMenuTemplate<Entries...>(displayName(), parent);
    }

    /*! @brief Returns the display name for the menu template.
     *  @return Localized `QString`. */
    static QString displayName() {
        return QObject::tr("Help");
    }
};

}; // namespace Draupnir::Ui

#endif // HELPSUBMENUENTRYTEMPLATE_H
