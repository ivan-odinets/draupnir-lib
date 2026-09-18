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

#ifndef MENUENTRYBASETEMPLATE_H
#define MENUENTRYBASETEMPLATE_H

#include "draupnir/ui_bricks/core/UiEntryBaseTemplate.h"

#include <QAction>

#include "draupnir/ui_bricks/concepts/MenuEntryConcepts.h"

namespace Draupnir::Ui
{

/*! @class MenuEntryBaseTemplate draupnir/ui_bricks/menus/entries/MenuEntryBaseTemplate.h
 *  @ingroup UiBricks
 *  @brief CRTP base for menu entries backed by a Qt UI element.
 *  @tparam Implementation CRTP-derived menu entry implementation.
 *  @tparam UiElement Type of Qt UI element represented by the entry.
 *
 *  @details MenuEntryBaseTemplate creates and stores the UI element provided by the derived implementation and automatically
 *           connects `QAction::triggered()` to a compatible `onTriggered()` handler exposed by the implementation.
 *
 *           The base also provides access to the underlying UI element and forwards settings loading to implementations that
 *           support it. */

template<class Implementation, class UiElement>
class MenuEntryBaseTemplate : public UiEntryBaseTemplate<Implementation, UiElement>
{
public:
    /*! @brief Creates the UI element and connects its trigger handler when available. */
    MenuEntryBaseTemplate() {
        if constexpr (MenuEntry::HasOnTriggeredWithBoolMethod<Implementation>) {
            QObject::connect(this->uiElement(), &QAction::triggered, [this](bool arg){
                static_cast<Implementation*>(this)->onTriggered(arg);
            });
        } else if constexpr (MenuEntry::HasOnTriggeredMethod<Implementation>){
            QObject::connect(this->uiElement(), &QAction::triggered, [this](){
                static_cast<Implementation*>(this)->onTriggered();
            });
        }
    }

    /*! @brief Destroys the owned QAction UI element. QAction-based elements are explicitly deleted by the menu entry.
     * @todo Question: Maybe use deleteLater? */
    ~MenuEntryBaseTemplate() {
        if constexpr (std::is_base_of_v<QAction, UiElement>) {
            delete this->uiElement();
        }
    }
};

} // namespace Draupnir::Ui

#endif // MENUENTRYBASETEMPLATE_H
