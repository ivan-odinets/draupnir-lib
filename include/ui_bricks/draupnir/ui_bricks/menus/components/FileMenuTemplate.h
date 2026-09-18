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

#ifndef FILEMENUTEMPLATE_H
#define FILEMENUTEMPLATE_H

#include "draupnir/ui_bricks/menus/components/MenuTemplate.h"

namespace Draupnir::Ui
{

template<class Candidate, class Handler>
concept HasSetHandlerMethod = requires(Candidate& obj, Handler* ptr) {
    { obj.template setHandler<Handler>(ptr) } -> std::same_as<void>;
};

template<Draupnir::Ui::MenuEntryConcept... Entries>
class FileMenuTemplate : public MenuTemplate<Entries...>
{
public:
    explicit FileMenuTemplate(QWidget* parent = nullptr) :
        MenuTemplate<Entries...>{parent}
    {}

    explicit FileMenuTemplate(const QString& title, QWidget* parent = nullptr) :
        MenuTemplate<Entries...>{title, parent}
    {}

    template<class Handler>
    void setHandler(Handler* handler) { _setHandlerImpl<Handler, Entries...>(handler); };

private:
    template<class Handler, Draupnir::Ui::MenuEntryConcept First, Draupnir::Ui::MenuEntryConcept... Rest>
    void _setHandlerImpl(Handler* handler) {
        if constexpr (HasSetHandlerMethod<First, Handler>)
            MenuTemplate<Entries...>::template getUiElement<First>().template setHandler<Handler>(handler);

        if constexpr (sizeof...(Rest) > 0)
            _setHandlerImpl<Handler, Rest...>(handler);
    }
};

} // namespace Draupnir::Ui

#endif // FILEMENUTEMPLATE_H
