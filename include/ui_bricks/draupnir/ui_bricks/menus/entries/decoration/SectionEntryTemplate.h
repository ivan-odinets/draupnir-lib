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

#ifndef SECTIONENTRYTEMPLATE_H
#define SECTIONENTRYTEMPLATE_H

#include "draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h"

namespace Draupnir::Ui
{

/*! @class SectionEntryTemplate draupnir/ui_bricks/menus/entries/decoration/SectionEntryTemplate.h
 *  @ingroup UiBricks
 *  @brief Named section separator entry.
 *  @tparam _DisplayNameImpl - a callable returning `QString`. */

template<auto _DisplayNameImpl>
class SectionEntryTemplate :
    public MenuEntryBaseTemplate<
        SectionEntryTemplate<_DisplayNameImpl>,
        QAction
    >
{
public:
    /*! @brief Creates a `QAction` with section name and separator property.
     *  @param parent Optional parent object.
     *  @return Newly created `QAction` pointer as a named section separator. */
    static QAction* createElement(QWidget* parent = nullptr) {
        QAction* result = new QAction{displayName(), parent};
        result->setSeparator(true);
        return result;
    }

    /*! @brief Returns display name for section (from _DisplayNameImpl).
     *  @return Section title (QString). */
    static QString displayName() { return _DisplayNameImpl(); }
};

} // nameserver Derupnir::Ui

#endif // SECTIONENTRYTEMPLATE_H
