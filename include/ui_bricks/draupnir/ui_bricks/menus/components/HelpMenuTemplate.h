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

#ifndef HELPMENUTEMPLATE_H
#define HELPMENUTEMPLATE_H

#include "draupnir/ui_bricks/menus/components/MenuTemplate.h"

namespace Draupnir::Ui
{

/*! @class HelpMenuTemplate draupnir/ui_bricks/menus/components/HelpMenuTemplate.h
 *  @ingroup UiBricks
 *  @brief This is a class.
 * @todo Documentation: Write reasonable documentation for this class. */

template<Draupnir::Ui::MenuEntryConcept... Entries>
class HelpMenuTemplate : public MenuTemplate<Entries...>
{
public:
    explicit HelpMenuTemplate(QWidget* parent = nullptr) :
        MenuTemplate<Entries...>{parent}
    {}

    explicit HelpMenuTemplate(const QString& title, QWidget* parent = nullptr) :
        MenuTemplate<Entries...>{title, parent}
    {}
};

} // namespace Draupnir::Ui

#endif // HELPMENUTEMPLATE_H
