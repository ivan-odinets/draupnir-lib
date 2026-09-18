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

#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuFactory.h"

#include <QtGlobal>

#include "draupnir/logging/ui/menus/factories/MessageCategoriesSelectorMenuCreatorInterface.h"

namespace Draupnir::Logging
{

std::unique_ptr<MessageCategoriesSelectorMenuCreatorInterface> MessageCategoriesSelectorMenuFactory::p_creator = nullptr;

AbstractMessageCategoriesSelectorMenu* MessageCategoriesSelectorMenuFactory::create(QWidget* parent)
{
    Q_ASSERT(p_creator);
    return p_creator->create(parent);
}

AbstractMessageCategoriesSelectorMenu* MessageCategoriesSelectorMenuFactory::create(const QString& title, QWidget* parent)
{
    Q_ASSERT(p_creator);
    return p_creator->create(title, parent);
}

void MessageCategoriesSelectorMenuFactory::registerCreator(MessageCategoriesSelectorMenuCreatorInterface* creator)
{
    Q_ASSERT(creator);
    Q_ASSERT(p_creator == nullptr);
    p_creator.reset(creator);
}

} // namespace Draupnir::Logging
